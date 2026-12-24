"""Existing game/chat protocol carried over a TLS rendezvous service."""
import ipaddress,json,queue,socket,ssl,threading,time
from urllib.parse import urlsplit
from lobby import Lobby
from online_tunnel import Tunnel
from online_wire import encoded

def endpoint(value):
 value=value.strip()
 if '://'not in value:value='tls://'+value
 u=urlsplit(value)
 if u.scheme not in ('tls','tcp')or not u.hostname or u.username or u.password or u.path not in ('','/')or u.query or u.fragment:raise ValueError('Servidor: tls://nombre:puerto')
 port=u.port or 19730
 if not 1<=port<=65535:raise ValueError('Puerto del servidor inválido')
 if u.scheme=='tcp':
  try:loop=ipaddress.ip_address(u.hostname).is_loopback
  except ValueError:loop=False
  if not loop:raise ValueError('TCP sin TLS sólo se permite en 127.0.0.1 para pruebas.')
 return u.hostname,port,u.scheme=='tls'
def free_udp_port():
 with socket.socket(socket.AF_INET,socket.SOCK_DGRAM)as s:s.bind(('127.0.0.1',0));return s.getsockname()[1]

class OnlineLobby(Lobby):
 def __init__(self,identity,force_mode=None,ssl_context=None):
  super().__init__(identity);self.service_active=False;self.tunnel=None;self.code='';self.service_queue=queue.Queue();self.cancel=None;self.worker=None;self.force_mode=force_mode;self.ssl_context=ssl_context;self.service_lock=threading.Lock()
 def open_service(self,role,server,code,nick):
  if self.service_active or self.sock or self.listener:raise ValueError('Primero salí de la sala actual.')
  host,port,tls=endpoint(server)
  if role not in (1,2):raise ValueError('Rol inválido')
  code=code.strip().upper()
  if (role==2 or code)and(len(code)!=16 or any(c not in '0123456789ABCDEF'for c in code)):raise ValueError('Pegá el código de sala de 16 caracteres.')
  self.role=role;self.nick=nick[:24]or'Jugador';self.local_port=free_udp_port();self.local_nat=None
  self.buffer=self.out=b'';self.sent_hello=False;self.code='';self.peer_nat=None;self.peer_name='';self.connection_plan=None
  self.service_active=True;self.connecting=True;self.started=self.last_rx=self.last_ping=time.monotonic();self.cancel=threading.Event()
  if role==2:self.proposal=None;self.revision=0
  cancel=self.cancel
  def worker():
   sock=None
   try:
    sock=socket.socket(socket.AF_INET,socket.SOCK_STREAM);sock.settimeout(5);sock.connect((host,port))
    if tls:
     context=self.ssl_context or ssl.create_default_context();context.minimum_version=ssl.TLSVersion.TLSv1_2;sock=context.wrap_socket(sock,server_hostname=host)
    sock.sendall(encoded({'version':1,'action':'create'if role==1 else'join','code':code}));buf=b''
    while b'\n'not in buf:
     chunk=sock.recv(4096)
     if not chunk:raise OSError('El servidor cerró la conexión')
     buf+=chunk
     if len(buf)>8192:raise ValueError('Respuesta del servidor demasiado grande')
    line,tail=buf.split(b'\n',1);welcome=json.loads(line)
    if welcome.get('_service')!='welcome':raise ValueError(welcome.get('text','Respuesta de servidor inválida'))
    if welcome.get('role')!=role or len(bytes.fromhex(welcome['key']))!=32 or len(bytes.fromhex(welcome['room']))!=16 or type(welcome['udp_port'])is not int or not 1<=welcome['udp_port']<=65535:raise ValueError('Credenciales de sala inválidas')
    with self.service_lock:
     if cancel.is_set():return
     sock.setblocking(False);self.service_queue.put(('connected',sock,welcome,tail));sock=None
   except (OSError,ValueError,KeyError,TypeError)as e:
    network=isinstance(e,OSError)and not isinstance(e,ssl.SSLError)
    if not cancel.is_set():self.service_queue.put(('error',str(e),network))
   finally:
    if sock:sock.close()
  self.worker=threading.Thread(target=worker,daemon=True);self.worker.start();self.emit('connecting')
 def prepare_network_plan(self):
  if not self.tunnel:return super().prepare_network_plan()
  self.tunnel.attach(self.local_port,self.active)
  return {'mode':'SERVICE_TUNNEL','target_ip':'127.0.0.1','target_port':self.tunnel.local_port,'description':'P2P directo con respaldo relay automático.'}
 def _message(self,m):
  if not isinstance(m,dict):raise ValueError('Mensaje de sala inválido')
  if '_service'in m:
   if m['_service']=='closed':self.emit('normal_closed',text=m.get('text','El otro jugador salió.'));self.close();return
   if m['_service']=='error':raise ValueError(m.get('text','Error de servidor'))
   if m['_service']=='keepalive':self._send({'type':'service_ping'});return
   raise ValueError('Mensaje de servidor inesperado')
  if m.get('type')=='tunnel_data':
   if not self.connected or not self.active or m.get('epoch')!=self.active:return
   self.tunnel.tcp_receive(m['epoch'],m.get('body'));return
  super()._message(m)
  if m.get('type')=='start'and self.active and self.tunnel:
   self.connection_plan=self.prepare_network_plan()
   for event in self.events:
    if event.get('type')=='start'and event.get('id')==self.active:event['plan']=self.connection_plan
  if m.get('type')=='ended'and self.tunnel:self.tunnel.detach()
 def finish_game(self,reason='Terminó la partida'):
  super().finish_game(reason)
  if self.tunnel:self.tunnel.detach()
 def poll(self):
  if not self.service_active:return super().poll()
  while not self.service_queue.empty():
   result=self.service_queue.get()
   if result[0]=='error':self.emit('error',text=result[1],network_failure=bool(len(result)>2 and result[2]));self.close();return
   _,sock,welcome,tail=result
   if not self.service_active:sock.close();continue
   self.sock=sock;self.connecting=False;self.code=welcome['code'];self.buffer=tail;self.peer_ip=sock.getpeername()[0]
   self.tunnel=Tunnel(welcome,self.peer_ip,self.force_mode);self.last_rx=time.monotonic();self._hello();self.emit('room_code',code=self.code)
  if self.connecting and not self.sock:
   if time.monotonic()-self.started>8:self.emit('error',text='El servidor normal no respondió en 8 segundos.',network_failure=True);self.close()
   return
  if self.tunnel:
   if self.tunnel.error:self.emit('error',text=self.tunnel.error);self.close();return
   for _ in range(64):
    try:msg=self.tunnel.outgoing.get_nowait()
    except queue.Empty:break
    try:self._send(msg)
    except ValueError as e:self.emit('error',text=str(e));self.close();return
  # TLS may have decrypted bytes buffered although select reports no new OS data.
  if isinstance(self.sock,ssl.SSLSocket)and self.sock.pending():
   try:
    data=self.sock.recv(4096);self.buffer+=data;self.last_rx=time.monotonic()
    while b'\n'in self.buffer:
     line,self.buffer=self.buffer.split(b'\n',1);self._message(json.loads(line))
   except (OSError,ValueError,TypeError,KeyError)as e:self.emit('error',text=str(e));self.close();return
  super().poll()
 def close(self,reason='Saliste de la sala.'):
  with self.service_lock:
   if self.cancel:self.cancel.set()
  if self.tunnel:self.tunnel.close();self.tunnel=None
  self.service_active=False
  super().close(reason)
  while not self.service_queue.empty():
   result=self.service_queue.get()
   if result[0]=='connected':result[1].close()
