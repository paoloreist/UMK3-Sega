"""Existing GenZero room UI/protocol carried by the portable 32-bit Radmin peer."""
from pathlib import Path
import json,os,queue,socket,subprocess,threading,time
from online_lobby import OnlineLobby,free_udp_port
from lobby import Lobby,clean_text

class RadminProcess:
 def __init__(self,root,role,invite,network_config=None):
  self.events=queue.Queue();self.error=None;self.stats={};self.local_port=None;self.proc=None;self.current_route='PROBING_DIRECT'
  backend=Path(root)/'radmin_backend'
  self.proc=subprocess.Popen([str(backend/'python32/python.exe'),'-B',str(backend/'worker.py')],stdin=subprocess.PIPE,stdout=subprocess.PIPE,stderr=subprocess.PIPE,text=True,encoding='utf-8',creationflags=subprocess.CREATE_NO_WINDOW,cwd=backend)
  config={'role':role,'invite':invite}
  if network_config:config['network_config']=network_config
  # QA explicitly supplies existing owned accounts; never copy them to a package.
  for env,key in [('GENZERO_RADMIN_QA_PROFILE','profile'),('GENZERO_RADMIN_QA_NETWORK','qa_network'),('GENZERO_RADMIN_QA_HOST_NODE','qa_host_node')]:
   if os.environ.get(env):config[key]=os.environ[env]
  self.command(config)
  def reader():
   try:
    for line in self.proc.stdout:
     if len(line)>16384:raise ValueError('Respuesta del backend demasiado grande.')
     self.events.put(json.loads(line))
   except Exception as error:self.events.put({'type':'error','text':str(error)})
   finally:self.events.put({'type':'backend_exit'})
  self.thread=threading.Thread(target=reader,daemon=True);self.thread.start()
  # Drain stderr without exposing raw protocol/identity data to the GUI.
  self.stderr_thread=threading.Thread(target=lambda:self.proc.stderr.read(),daemon=True);self.stderr_thread.start()
 def command(self,data):
  if self.proc.poll()is not None:raise ValueError('El backend Radmin terminó.')
  self.proc.stdin.write(json.dumps(data,separators=(',',':'))+'\n');self.proc.stdin.flush()
 def attach(self,port,epoch):self.command({'cmd':'attach','port':port,'epoch':epoch})
 def detach(self):
  if self.proc.poll()is None:self.command({'cmd':'detach'})
 def route(self):return self.current_route
 def close(self):
  if self.proc.poll()is None:
   try:self.command({'cmd':'close'})
   except (OSError,ValueError):pass
   try:self.proc.wait(timeout=2)
   except subprocess.TimeoutExpired:self.proc.terminate();self.proc.wait(timeout=3)
  for stream in (self.proc.stdin,self.proc.stdout,self.proc.stderr):
   try:stream.close()
   except OSError:pass

class RoomLease:
 """A match borrows a connected membership; leaving never closes the network."""
 def __init__(self,backend,role,invite):
  self.backend=backend;self.closed=False
  while not backend.events.empty():
   event=backend.events.get_nowait()
   if event.get('type')in('error','backend_exit'):raise ValueError(event.get('text','La red Radmin se desconectó.'))
  backend.local_port=None;backend.current_route='PROBING_DIRECT'
  backend.command({'cmd':'start_room','role':role,'invite':invite})
 def __getattr__(self,name):return getattr(self.backend,name)
 def __setattr__(self,name,value):
  if name in ('backend','closed'):object.__setattr__(self,name,value)
  else:setattr(self.backend,name,value)
 def close(self):
  if not self.closed:
   self.closed=True
   if self.backend.proc.poll()is None:self.backend.command({'cmd':'leave_room'})

class RadminLobby(OnlineLobby):
 def __init__(self,identity,root):
  super().__init__(identity);self.root=Path(root);self.radmin=None;self.progress=''
 def open_radmin(self,role,invite,nick,network_config=None,backend=None):
  if self.sock or self.listener or self.service_active:raise ValueError('Primero salí de la sala actual.')
  if role not in (1,2):raise ValueError('Rol inválido.')
  if role==2 and not network_config and not backend and not invite.strip().startswith('GZ21-'):raise ValueError('Pegá la invitación Radmin del anfitrión.')
  self.reconnect_invite=invite;self.role=role;self.nick=clean_text(nick,24)or'Jugador';self.local_port=free_udp_port()
  self.buffer=self.out=b'';self.sent_hello=False;self.code='';self.peer_name='';self.peer_game=None
  self.local_ready=self.peer_ready=False;self.connection_plan=None;self.local_nat=None;self.peer_nat=None
  if role==1:self.proposal=dict(self.local_rom)if self.local_rom else None
  else:self.proposal=None;self.revision=0
  self.started=self.last_rx=self.last_ping=time.monotonic();self.connecting=True;self.progress='Iniciando conexión con Radmin…'
  self.radmin=RoomLease(backend,role,invite)if backend else RadminProcess(self.root,role,invite,network_config);self.tunnel=self.radmin;self.service_active=True
  self.emit('connecting')
 def prepare_network_plan(self):
  if not self.radmin:return super().prepare_network_plan()
  self.radmin.attach(self.local_port,self.active)
  return {'mode':'SERVICE_TUNNEL','target_ip':'127.0.0.1','target_port':self.radmin.local_port,'description':'Relay TCP cifrado de Radmin, cliente integrado experimental.'}
 def poll(self):
  if not self.radmin:return super().poll()
  try:
   for _ in range(128):
    try:event=self.radmin.events.get_nowait()
    except queue.Empty:break
    kind=event.get('type')
    if kind in('error','room_error'):raise ValueError(event.get('text','Error de Radmin.'))
    if kind=='backend_exit':raise ValueError('Se cerró la conexión portátil de Radmin.')
    if kind=='room_code':self.code=event['code'];self.emit('room_code',code=self.code)
    elif kind=='status':self.progress=event['text'];self.emit('radmin_status',text=event['text'])
    elif kind=='stats':self.radmin.stats=event['stats']
    elif kind=='network_ready':self.emit('network_ready',name=event['name'])
    elif kind=='radmin_ip':self.emit('radmin_ip',ip=event['ip'],embedded=event.get('embedded',True))
    elif kind=='route':self.radmin.current_route=event['route']
    elif kind=='connected':
     self.radmin.current_route=event['route']
     self.radmin.local_port=event['udp_port']
     self.sock=socket.create_connection(('127.0.0.1',event['tcp_port']),timeout=2);self.sock.setblocking(False)
     self.peer_ip='127.0.0.1';self.connecting=False;self.last_rx=time.monotonic();self._hello()
   if self.sock:Lobby.poll(self)
  except (OSError,ValueError,TypeError,KeyError)as error:
   self.emit('error',text=str(error));self.close()
 def close(self,reason='Saliste de la sala.'):
  backend=self.radmin
  self.radmin=None
  super().close(reason)
  if backend and self.tunnel is not backend:
   # OnlineLobby already closes its tunnel when present.
   if backend.proc.poll()is None:backend.close()
