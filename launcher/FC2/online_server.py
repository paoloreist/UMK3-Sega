"""Self-hosted room rendezvous + authenticated UDP relay; no game/ROM hosting."""
import argparse,collections,json,secrets,socket,socketserver,ssl,threading,time
from online_wire import HEADER,MAX_PACKET,REGISTER,ADDRESS,DATA,ReplayWindow,packet,unpack,encoded

class Room:
 def __init__(self):
  self.code=secrets.token_hex(8).upper();self.id=secrets.token_hex(16);self.key=secrets.token_bytes(32)
  self.clients={};self.endpoints={};self.pending={1:[],2:[]};self.sequence=0;self.replay={};self.rate={}

class Connection:
 def __init__(self,sock):self.sock=sock;self.lock=threading.Lock()
 def send(self,value):
  with self.lock:self.sock.sendall(encoded(value))
 def close(self):
  try:self.sock.shutdown(socket.SHUT_RDWR)
  except OSError:pass

class Coordinator:
 def __init__(self,host='127.0.0.1',tcp_port=19730,udp_port=19731,context=None,max_rooms=128):
  if host not in ('127.0.0.1','localhost','::1')and context is None:raise ValueError('Public control listener requires TLS certificate and key')
  self.lock=threading.RLock();self.rooms={};self.ids={};self.max_rooms=max_rooms;self.stop=threading.Event();self.context=context
  self.slots=threading.BoundedSemaphore(max_rooms*2+8);self.attempts=collections.defaultdict(collections.deque)
  outer=self
  class Server(socketserver.ThreadingTCPServer):
   allow_reuse_address=True;daemon_threads=True
   def get_request(self):
    sock,addr=super().get_request();sock.settimeout(4)
    if outer.context:
     try:sock=outer.context.wrap_socket(sock,server_side=True)
     except Exception:sock.close();raise
    return sock,addr
  class Handler(socketserver.BaseRequestHandler):
   def handle(self):outer.handle(self.request,self.client_address)
  self.tcp=Server((host,tcp_port),Handler);self.udp=socket.socket(socket.AF_INET,socket.SOCK_DGRAM)
  try:self.udp.bind((host,udp_port));self.udp.settimeout(.2)
  except Exception:self.tcp.server_close();self.udp.close();raise
  self.tcp_port=self.tcp.server_address[1];self.udp_port=self.udp.getsockname()[1]
  self.threads=[threading.Thread(target=self.tcp.serve_forever,daemon=True),threading.Thread(target=self.udp_loop,daemon=True)]
  for t in self.threads:t.start()
 def admit(self,address):
  now=time.monotonic()
  with self.lock:
   q=self.attempts[address]
   while q and now-q[0]>60:q.popleft()
   if len(q)>=30:return False
   q.append(now)
   if len(self.attempts)>4096:
    for ip in list(self.attempts):
     if not self.attempts[ip]or now-self.attempts[ip][-1]>60:del self.attempts[ip]
   return True
 def handle(self,sock,address):
  if not self.slots.acquire(False):return
  conn=Connection(sock);room=None;role=None;leaving=False
  try:
   if not self.admit(address[0]):raise ValueError('Demasiados intentos; esperá un minuto.')
   buf=b'';sock.settimeout(5)
   while b'\n'not in buf:
    part=sock.recv(4096)
    if not part:return
    buf+=part
    if len(buf)>8192:raise ValueError('Solicitud demasiado grande')
   line,buf=buf.split(b'\n',1);request=json.loads(line)
   if request.get('version')!=1 or request.get('action')not in ('create','join'):raise ValueError('Protocolo de sala incompatible')
   with self.lock:
    if request['action']=='create':
     if len(self.rooms)>=self.max_rooms:raise ValueError('Servidor completo')
     room=Room();requested=str(request.get('code','')).strip().upper()
     if requested:
      if len(requested)!=16 or any(c not in '0123456789ABCDEF'for c in requested):raise ValueError('Código de sala inválido')
      if requested in self.rooms:raise ValueError('Sala ya existente')
      room.code=requested
     role=1;self.rooms[room.code]=room;self.ids[room.id]=room
    else:
     room=self.rooms.get(str(request.get('code','')).strip().upper())
     if room is None or 2 in room.clients:raise ValueError('Sala inexistente o completa')
     role=2
    room.clients[role]=conn
    conn.send({'_service':'welcome','version':1,'role':role,'code':room.code,'room':room.id,'key':room.key.hex(),'udp_port':self.udp_port})
    # Queued hello/ROM proposal are flushed when the second peer arrives.
    for pending in room.pending[role]:conn.send(pending)
    room.pending[role]=[]
   sock.settimeout(.25);last_wait=0;last_activity=time.monotonic()
   while not self.stop.is_set():
    while b'\n'in buf:
     line,buf=buf.split(b'\n',1)
     if len(line)>8192:raise ValueError('Mensaje demasiado grande')
     msg=json.loads(line)
     if not isinstance(msg,dict)or '_service'in msg:raise ValueError('Mensaje inválido')
     if msg.get('type')=='service_leave':leaving=True;break
     if msg.get('type')=='service_ping':continue
     with self.lock:
      other=room.clients.get(3-role)
      if other:other.send(msg)
      else:
       if len(room.pending[3-role])>=32:raise ValueError('Cola de sala llena')
       room.pending[3-role].append(msg)
    if leaving:break
    try:
     part=sock.recv(4096)
     if not part:break
     buf+=part;last_activity=time.monotonic()
     if len(buf)>16384:raise ValueError('Mensaje demasiado grande')
    except socket.timeout:pass
    if time.monotonic()-last_activity>30:raise ValueError('La conexión de control dejó de responder')
    if time.monotonic()-last_wait>2:
     conn.send({'_service':'keepalive'});last_wait=time.monotonic()
  except (OSError,ValueError,TypeError,KeyError)as e:
   try:conn.send({'_service':'error','text':str(e)[:160]})
   except OSError:pass
  finally:
   with self.lock:
    if room and role in room.clients and room.clients[role]is conn:
     if leaving:
      for other_role,other in room.clients.items():
       if other_role!=role:
        try:other.send({'_service':'closed','text':'El otro jugador salió de la sala.'})
        except OSError:pass
     self.rooms.pop(room.code,None);self.ids.pop(room.id,None)
     for other in room.clients.values():other.close()
     room.clients.clear()
   self.slots.release()
 def udp_loop(self):
  while not self.stop.is_set():
   try:data,addr=self.udp.recvfrom(MAX_PACKET+1)
   except socket.timeout:continue
   except OSError:break
   if not HEADER.size+16<=len(data)<=MAX_PACKET:continue
   roomid=data[4:20].hex()
   with self.lock:
    room=self.ids.get(roomid)
    if not room:continue
    item=unpack(data,room.key)
    if not item:continue
    _,role,kind,seq,payload=item
    if role not in room.clients or kind not in (REGISTER,DATA):continue
    if not room.replay.setdefault(role,ReplayWindow()).accept(seq):continue
    now=time.monotonic();stamp,count=room.rate.get(role,(now,0))
    if now-stamp>=1:stamp,count=now,0
    if count>=600:continue
    room.rate[role]=(stamp,count+1)
    if kind==REGISTER:
     room.endpoints[role]=addr;other=room.endpoints.get(3-role)
     room.sequence+=1
     reply=packet(room.id,room.key,role,ADDRESS,room.sequence,json.dumps({'peer':other}).encode())
     self.udp.sendto(reply,addr)
    elif room.endpoints.get(role)==addr:
     other=room.endpoints.get(3-role)
     if other:self.udp.sendto(data,other)
 def close(self):
  self.stop.set();self.tcp.shutdown();self.tcp.server_close();self.udp.close()
  with self.lock:
   for room in list(self.rooms.values()):
    for conn in room.clients.values():conn.close()
  for t in self.threads:t.join(timeout=2)

def main():
 p=argparse.ArgumentParser(description=__doc__);p.add_argument('--bind',default='127.0.0.1');p.add_argument('--tcp-port',type=int,default=19730);p.add_argument('--udp-port',type=int,default=19731);p.add_argument('--cert');p.add_argument('--key');a=p.parse_args()
 context=None
 if a.cert and a.key:context=ssl.SSLContext(ssl.PROTOCOL_TLS_SERVER);context.minimum_version=ssl.TLSVersion.TLSv1_2;context.load_cert_chain(a.cert,a.key)
 service=Coordinator(a.bind,a.tcp_port,a.udp_port,context)
 print(f'GenZero room service: TCP {service.tcp_port}, UDP {service.udp_port}; TLS={bool(context)}',flush=True)
 try:
  while True:time.sleep(1)
 except KeyboardInterrupt:pass
 finally:service.close()
if __name__=='__main__':main()
