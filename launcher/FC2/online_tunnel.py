"""Persistent network socket and transparent local GGPO bridge."""
import base64,collections,json,queue,secrets,select,socket,threading,time
from online_wire import MAX_PACKET,REGISTER,ADDRESS,PROBE,ACK,DATA,ReplayWindow,packet,unpack

class Tunnel:
 def __init__(self,welcome,server_ip,force_mode=None):
  self.room=welcome['room'];self.key=bytes.fromhex(welcome['key']);self.role=welcome['role'];self.server=(server_ip,welcome['udp_port']);self.force_mode=force_mode
  self.external=socket.socket(socket.AF_INET,socket.SOCK_DGRAM);self.external.bind(('',0));self.external.setblocking(False)
  self.local=socket.socket(socket.AF_INET,socket.SOCK_DGRAM);self.local.bind(('127.0.0.1',0));self.local.setblocking(False)
  self.local_port=self.local.getsockname()[1];self.native_port=None;self.epoch=None;self.pending=collections.deque(maxlen=64)
  self.sequence=0;self.peer=None;self.server_seen=0;self.direct_seen=0;self.probe_nonce=secrets.token_bytes(16);self.replay=ReplayWindow()
  self.outgoing=queue.Queue(maxsize=256);self.stop=threading.Event();self.lock=threading.Lock();self.error=None
  self.stats={'direct_sent':0,'relay_sent':0,'tcp_sent':0,'received':0,'invalid':0,'dropped':0}
  self.thread=threading.Thread(target=self.run,daemon=True);self.thread.start()
 def attach(self,port,epoch):
  with self.lock:
   self.native_port=port;self.epoch=bytes.fromhex(epoch)
   for data in list(self.pending):self.deliver(data)
   self.pending.clear()
 def detach(self):
  with self.lock:self.native_port=None;self.epoch=None;self.pending.clear()
 def route(self):
  now=time.monotonic()
  if self.force_mode=='tcp':return 'TCP_RELAY'
  if self.force_mode!='relay'and self.peer and now-self.direct_seen<1.5:return 'P2P_DIRECT'
  if now-self.server_seen<2:return 'UDP_RELAY'
  return 'TCP_RELAY'
 def send(self,kind,payload,dest):
  self.sequence+=1
  self.external.sendto(packet(self.room,self.key,self.role,kind,self.sequence,payload),dest)
 def deliver(self,payload):
  if len(payload)<16:return
  if self.epoch is None:
   self.pending.append(payload);return
  if payload[:16]!=self.epoch:return
  self.local.sendto(payload[16:],('127.0.0.1',self.native_port));self.stats['received']+=1
 def tcp_receive(self,epoch,body):
  try:
   if not isinstance(body,str)or len(body)>6000:return
   data=bytes.fromhex(epoch)+base64.b64decode(body,validate=True)
   with self.lock:self.deliver(data)
  except (ValueError,TypeError):self.stats['invalid']+=1
 def run(self):
  last_register=last_probe=0
  try:
   while not self.stop.is_set():
    now=time.monotonic()
    if self.force_mode!='tcp'and now-last_register>.3:
     self.send(REGISTER,b'',self.server);last_register=now
    if self.force_mode not in ('relay','tcp')and self.peer and now-last_probe>.1:
     self.send(PROBE,self.probe_nonce,self.peer);last_probe=now
    readable,_,_=select.select([self.external,self.local],[],[],.02)
    for sock in readable:
     # Windows reports ICMP port-unreachable from an earlier UDP send as a reset.
     # GGPO may still be loading/binding its local endpoint; allow retransmission.
     try:data,addr=sock.recvfrom(MAX_PACKET+1)
     except (ConnectionResetError,BlockingIOError):continue
     if sock is self.local:
      with self.lock:
       if addr!=('127.0.0.1',self.native_port)or self.epoch is None:continue
       route=self.route();payload=self.epoch+data
      if route=='TCP_RELAY':
       if len(data)>4400:self.stats['dropped']+=1;continue
       try:self.outgoing.put_nowait({'type':'tunnel_data','epoch':payload[:16].hex(),'body':base64.b64encode(data).decode()});self.stats['tcp_sent']+=1
       except queue.Full:raise RuntimeError('El relay TCP no alcanza a enviar los paquetes de la partida.')
      else:
       self.send(DATA,payload,self.peer if route=='P2P_DIRECT'else self.server)
       self.stats['direct_sent'if route=='P2P_DIRECT'else'relay_sent']+=1
     else:
      item=unpack(data,self.key)
      if not item or item[0]!=self.room:self.stats['invalid']+=1;continue
      _,role,kind,seq,payload=item
      if kind==ADDRESS and addr==self.server and role==self.role:
       info=json.loads(payload);candidate=info.get('peer')
       if candidate and isinstance(candidate,list)and len(candidate)==2:
        ip=socket.inet_ntoa(socket.inet_aton(candidate[0]));port=int(candidate[1])
        if not 1<=port<=65535:continue
        self.peer=(ip,port)
       self.server_seen=now;continue
      if role!=3-self.role or kind not in (PROBE,ACK,DATA):continue
      if kind in (PROBE,ACK)and addr==self.server:continue
      if not self.replay.accept(seq):continue
      if kind==PROBE and len(payload)==16:
       self.send(ACK,payload,addr)
      elif kind==ACK and payload==self.probe_nonce:self.peer=addr;self.direct_seen=now
      elif kind==DATA:
       with self.lock:self.deliver(payload)
  except (OSError,ValueError,RuntimeError,TypeError)as e:
   if not self.stop.is_set():self.error=str(e)
  finally:self.external.close();self.local.close()
 def close(self):self.stop.set();self.thread.join(timeout=2)
