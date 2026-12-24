"""STUN discovery, consent checks and persistent UDP for lobby + GGPO.

The public socket is never rebound or handed off. A local socket pair carries
the existing room stream over an ordered, retransmitted control channel.
"""
import collections,hashlib,hmac,ipaddress,json,secrets,select,socket,struct,threading,time

COOKIE=0x2112A442
HEAD=struct.Struct('!4s16sBBQ')
PROBE,CONSENT,CONTROL,CONTROL_ACK,GAME,NATIVE=range(1,7)
DEFAULT_STUN=(('stun.cloudflare.com',3478),)

def endpoint(value,allow_loopback=False):
 if not isinstance(value,(list,tuple))or len(value)!=2 or type(value[1])is not int:raise ValueError('Candidato P2P inválido.')
 ip=ipaddress.IPv4Address(value[0]);port=value[1]
 if ip.is_unspecified or ip.is_multicast or ip.is_reserved or int(ip)==0xffffffff or ip.is_loopback and not allow_loopback or not 1<=port<=65535:raise ValueError('Dirección P2P inválida.')
 return str(ip),port

def binding_request(transaction):return struct.pack('!HHI12s',1,0,COOKIE,transaction)

def binding_response(data,transaction):
 if len(data)<20:return None
 kind,size,cookie,tx=struct.unpack_from('!HHI12s',data)
 if kind!=0x101 or cookie!=COOKIE or tx!=transaction or size%4 or size+20!=len(data):return None
 at=20
 while at<len(data):
  if at+4>len(data):return None
  typ,n=struct.unpack_from('!HH',data,at);at+=4
  if at+n>len(data):return None
  body=data[at:at+n];at+=(n+3)&~3
  if typ==0x20 and n==8 and body[:2]==b'\0\1':
   port=struct.unpack_from('!H',body,2)[0]^(COOKIE>>16)
   ip=socket.inet_ntoa(bytes(a^b for a,b in zip(body[4:],struct.pack('!I',COOKIE))))
   return ip,port
 return None

def signed_descriptor(value,key):
 raw=json.dumps(value,sort_keys=True,separators=(',',':')).encode()
 return hmac.new(key,raw,hashlib.sha256).hexdigest()

class Peer:
 def __init__(self,role,room,key,*,stun_servers=DEFAULT_STUN,allow_loopback=False,timeout=14,lan_candidates=True,local_port=0):
  if role not in(1,2)or len(bytes.fromhex(room))!=16 or len(bytes.fromhex(key))!=32:raise ValueError('Credenciales NAT inválidas.')
  self.role=role;self.room=room;self.key=bytes.fromhex(key);self.allow_loopback=allow_loopback;self.timeout=timeout
  self.external=socket.socket(socket.AF_INET,socket.SOCK_DGRAM);self.external.bind(('0.0.0.0',0));self.external.setblocking(False)
  if hasattr(socket,'SIO_UDP_CONNRESET'):self.external.ioctl(socket.SIO_UDP_CONNRESET,False)
  self.local=socket.socket(socket.AF_INET,socket.SOCK_DGRAM)
  try:self.local.bind(('127.0.0.1',local_port))
  except OSError:
   self.local.close();self.external.close();raise
  self.local.setblocking(False)
  if hasattr(socket,'SIO_UDP_CONNRESET'):self.local.ioctl(socket.SIO_UDP_CONNRESET,False)
  self.native_lane=None;self.native_target=None
  self.local_port=self.local.getsockname()[1];self.native_port=None;self.epoch=None;self.learn_client=False;self.pending_game=collections.deque(maxlen=64)
  self.app_socket,self.stream=socket.socketpair();self.app_socket.setblocking(False);self.stream.setblocking(False)
  self.stop=threading.Event();self.gathered=threading.Event();self.ready=threading.Event();self.lock=threading.RLock();self.error=None
  self.candidates=[];self.remote=[];self.peer=None;self.negotiation_started=None;self.last_rx=0;self.sequence=0;self.nonce=secrets.token_bytes(16);self.peer_nonce=None;self.data_key=None;self.consented=False
  self.control_next=0;self.control_expected=0;self.control_wait={};self.control_reorder={};self.control_output=bytearray();self.game_id=0;self.fragments={};self.game_seen=collections.deque(maxlen=512)
  self.stats={'probes':0,'consent':0,'control_sent':0,'control_retransmits':0,'game_sent':0,'game_received':0,'invalid':0,'stun_responses':0,'external_port':self.external.getsockname()[1]}
  self.lan_candidates=lan_candidates;self.stun_servers=stun_servers;self.thread=threading.Thread(target=self.run,daemon=True);self.thread.start()
 def descriptor(self):
  with self.lock:return {'v':56,'room':self.room,'role':self.role,'candidates':[list(c)for c in self.candidates]}
 def set_remote(self,value,signature):
  if not isinstance(value,dict)or set(value)!= {'v','room','role','candidates'}or value['v']!=56 or value['room']!=self.room or value['role']!=3-self.role or not isinstance(signature,str)or not hmac.compare_digest(signed_descriptor(value,self.key),signature):raise ValueError('Respuesta P2P no autenticada.')
  if not isinstance(value['candidates'],list)or not 1<=len(value['candidates'])<=8:raise ValueError('Lista de candidatos inválida.')
  candidates=list(dict.fromkeys(endpoint(c,self.allow_loopback)for c in value['candidates']))
  with self.lock:self.remote=candidates;self.negotiation_started=self.negotiation_started or time.monotonic()
 def send(self,kind,payload,destination):
  if kind not in(PROBE,CONSENT)and self.data_key is None:return
  self.sequence+=1;raw=HEAD.pack(b'GZN6',bytes.fromhex(self.room),self.role,kind,self.sequence)+payload
  try:self.external.sendto(raw+hmac.new(self.key if kind in(PROBE,CONSENT)else self.data_key,raw,hashlib.sha256).digest()[:16],destination)
  except (BlockingIOError,ConnectionResetError):pass
 def attach(self,port,epoch):
  if type(port)is not int or not 1<=port<=65535 or len(bytes.fromhex(epoch))!=16:raise ValueError('Sesión GGPO inválida.')
  with self.lock:
   self.native_port=port;self.epoch=bytes.fromhex(epoch)
   for data in self.pending_game:self.deliver(data)
   self.pending_game.clear()
 def accept_sdk_client(self,epoch):
  # The served SDK picks its own UDP source port at startup.
  if len(epoch)!=16:raise ValueError('Sesión GGPO inválida.')
  with self.lock:self.epoch=epoch;self.learn_client=True
 def open_native_lane(self):
  if not (self.learn_client and self.ready.is_set() and self.peer and self.data_key):
   raise RuntimeError('La conexión local no está confirmada.')
  if self.native_lane is not None:raise RuntimeError('El canal de juego ya está abierto.')
  lane=socket.socket(socket.AF_INET,socket.SOCK_DGRAM)
  try:
   lane.bind(('127.0.0.1',0))
   if hasattr(socket,'SIO_UDP_CONNRESET'):lane.ioctl(socket.SIO_UDP_CONNRESET,False)
   lane.setblocking(False)
   self.stats.update(native_sent=0,native_received=0)
   self.native_lane=lane
   return lane.getsockname()[1]
  except BaseException:
   lane.close()
   raise
 def forward_native(self):
  try:data,addr=self.native_lane.recvfrom(1201)
  except (BlockingIOError,ConnectionResetError):return
  if addr[0]!='127.0.0.1' or not self.ready.is_set() or self.peer is None:return
  if not HEAD.size+16<=len(data)<=1100 or not data.startswith(b'GZN6') or data[20]!=self.role:return
  if self.native_target is None:self.native_target=addr
  if self.native_target!=addr:return
  self.send(NATIVE,data,self.peer)
  self.stats['native_sent']+=1
 def detach(self):
  with self.lock:self.native_port=None;self.epoch=None;self.pending_game.clear()
 def route(self):return 'P2P_NAT'if self.ready.is_set()else'PROBING_DIRECT'
 def deliver(self,data):
  if self.epoch is None or self.native_port is None:self.pending_game.append(data);return
  if data[:16]==self.epoch:
   self.local.sendto(data[16:],('127.0.0.1',self.native_port));self.stats['game_received']+=1
 def receive(self,data,addr,now):
  if len(data)<HEAD.size+16 or len(data)>1200:return
  if self.learn_client and self.ready.is_set() and addr!=self.peer:return
  raw,tag=data[:-16],data[-16:]
  kind=raw[21];verification_key=self.key if kind in(PROBE,CONSENT)else self.data_key
  if verification_key is None:return
  if not hmac.compare_digest(tag,hmac.new(verification_key,raw,hashlib.sha256).digest()[:16]):self.stats['invalid']+=1;return
  magic,room,role,kind,seq=HEAD.unpack_from(raw)
  if magic!=b'GZN6'or room!=bytes.fromhex(self.room)or role!=3-self.role:return
  payload=raw[HEAD.size:]
  if kind==PROBE and len(payload)==16:
   if self.peer_nonce is not None and self.peer_nonce!=payload:return
   self.peer_nonce=payload;self.send(CONSENT,payload,addr)
   if self.consented:self.activate()
   return
  if kind==CONSENT and payload==self.nonce:
   self.peer=addr;self.last_rx=now;self.consented=True;self.stats['consent']+=1
   if self.peer_nonce:self.activate()
   return
  if not self.ready.is_set()or addr!=self.peer:return
  if kind==NATIVE:
   if (self.native_lane and self.native_target and self.learn_client
       and HEAD.size+16<=len(payload)<=1100 and payload.startswith(b'GZN6') and payload[20]==role):
    try:
     self.native_lane.sendto(payload,self.native_target)
     self.stats['native_received']+=1
    except (BlockingIOError,ConnectionResetError):pass
   return
  if kind not in(CONTROL,CONTROL_ACK,GAME):return
  self.last_rx=now
  if kind==CONTROL and 4<len(payload)<=904:
   index=struct.unpack_from('!I',payload)[0]
   if index<self.control_expected:self.send(CONTROL_ACK,payload[:4],addr);return
   if index>=self.control_expected+64:return
   self.control_reorder.setdefault(index,payload[4:]);self.send(CONTROL_ACK,payload[:4],addr)
   while self.control_expected in self.control_reorder:
    self.control_output+=self.control_reorder.pop(self.control_expected);self.control_expected+=1
   if len(self.control_output)>131072:raise ValueError('El control P2P excedió su cola.')
  elif kind==CONTROL_ACK and len(payload)==4:self.control_wait.pop(struct.unpack('!I',payload)[0],None)
  elif kind==GAME and 8<len(payload)<=1008:
   ident,index,count=struct.unpack_from('!IHH',payload)
   if not 1<=count<=32 or index>=count or ident in self.game_seen:return
   if ident not in self.fragments:
    if len(self.fragments)>=64:return
    self.fragments[ident]=[now,count,{}]
   entry=self.fragments[ident]
   if entry[1]!=count:return
   entry[2].setdefault(index,payload[8:])
   if len(entry[2])==count:
    packet=b''.join(entry[2][i]for i in range(count));del self.fragments[ident];self.game_seen.append(ident)
    if 16<len(packet)<=16400:
     with self.lock:self.deliver(packet)
 def activate(self):
  nonces=self.nonce+self.peer_nonce if self.role==1 else self.peer_nonce+self.nonce
  self.data_key=hmac.new(self.key,b'GenZero56-session'+nonces,hashlib.sha256).digest();self.ready.set()
 def run(self):
  requests={};gather_start=time.monotonic();last_stun=last_probe=0
  try:
   # LAN candidates are scoped interface addresses; Radmin isn't enabled here.
   port=self.external.getsockname()[1]
   if self.allow_loopback and self.lan_candidates:self.candidates.append(('127.0.0.1',port))
   for ip in socket.gethostbyname_ex(socket.gethostname())[2]:
    a=ipaddress.IPv4Address(ip)
    if self.lan_candidates and a.is_private and not a.is_loopback and not a.is_link_local:self.candidates.append((ip,port))
   for host,p in self.stun_servers:
    try:address=(socket.getaddrinfo(host,p,socket.AF_INET,socket.SOCK_DGRAM)[0][4][0],p)
    except OSError:continue
    requests[secrets.token_bytes(12)]=address
   self.candidates=list(dict.fromkeys(self.candidates))[:8];providers=list(requests.values())
   gather_start=time.monotonic();refresh_at=gather_start+8
   while not self.stop.is_set():
    now=time.monotonic()
    if now>=refresh_at:
     requests={secrets.token_bytes(12):address for address in providers}
     for tx,address in requests.items():self.external.sendto(binding_request(tx),address)
     refresh_at=now+8
    if now-gather_start<2 and now-last_stun>.4:
     for tx,address in requests.items():self.external.sendto(binding_request(tx),address)
     last_stun=now
    if now-gather_start>=2:self.gathered.set()
    if now-last_probe>.15:
     with self.lock:targets=[self.peer] if self.learn_client and self.ready.is_set() else list(self.remote)
     for address in targets:self.send(PROBE,self.nonce,address);self.stats['probes']+=1
     last_probe=now
    if self.negotiation_started and not self.ready.is_set()and now-self.negotiation_started>self.timeout:raise TimeoutError('No se pudo abrir la conexión P2P automática. Podés jugar por servidor Kaillera o activar Radmin antes de reintentar.')
    if self.ready.is_set()and now-self.last_rx>self.timeout:raise TimeoutError('Se perdió la conexión P2P automática.')
    readers=[self.external,self.local]
    if self.native_lane is not None:readers.append(self.native_lane)
    if len(self.control_wait)<32:readers.append(self.stream)
    readable,_,_=select.select(readers,[],[],.01)
    for sock in readable:
     if sock is self.external:
      try:data,addr=sock.recvfrom(16385)
      except (BlockingIOError,ConnectionResetError):continue
      if len(data)>=20 and data[:2]==b'\x01\x01':
       tx=data[8:20]
       if requests.get(tx)==addr:
        candidate=binding_response(data,tx)
        if candidate:
         candidate=endpoint(candidate,self.allow_loopback)
         with self.lock:
          if candidate not in self.candidates:self.candidates.insert(0,candidate);self.candidates=self.candidates[:8]
         self.stats['stun_responses']+=1
       continue
      self.receive(data,addr,now)
     elif sock is self.native_lane:self.forward_native()
     elif sock is self.stream:
      body=sock.recv(900)
      if not body:return
      self.control_wait[self.control_next]=[body,0,0];self.control_next+=1
     else:
      try:data,addr=sock.recvfrom(16385)
      except (BlockingIOError,ConnectionResetError):continue
      with self.lock:
       if self.learn_client and self.native_port is None and self.ready.is_set() and addr[0]=='127.0.0.1' and 0<len(data)<=16384:
        self.attach(addr[1],self.epoch.hex())
       if not self.ready.is_set()or addr!=('127.0.0.1',self.native_port)or self.epoch is None or len(data)>16384:continue
       data=self.epoch+data
      ident=self.game_id;self.game_id=(ident+1)&0xffffffff;count=(len(data)+999)//1000
      for at in range(count):self.send(GAME,struct.pack('!IHH',ident,at,count)+data[at*1000:(at+1)*1000],self.peer)
      self.stats['game_sent']+=1
    if self.control_output and select.select([],[self.stream],[],0)[1]:
     count=self.stream.send(self.control_output);del self.control_output[:count]
    if self.ready.is_set():
     for index,item in list(self.control_wait.items()):
      body,last,first=item
      if now-last>.08:
       if not first:item[2]=now;first=now
       if last:self.stats['control_retransmits']+=1
       self.send(CONTROL,struct.pack('!I',index)+body,self.peer);item[1]=now;self.stats['control_sent']+=1
       if now-first>self.timeout:raise TimeoutError('El rival no confirmó el control P2P.')
    self.fragments={i:v for i,v in self.fragments.items()if now-v[0]<2}
  except Exception as e:
   if not self.stop.is_set():self.error=str(e)
  finally:
   self.gathered.set()
   for sock in(self.external,self.local,self.stream):sock.close()
 def close(self):
  self.stop.set();self.app_socket.close();self.thread.join(timeout=3)
  if self.native_lane is not None:self.native_lane.close()
