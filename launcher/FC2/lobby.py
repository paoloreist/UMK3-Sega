"""Two-player direct-IP lobby. TCP carries lobby control and opt-in checkpoints; ROM stays local."""
from pathlib import Path
import errno,hashlib,ipaddress,json,select,socket,time,uuid
import network_diagnostics as netdiag
from hole_punch import execute_hole_punch, resolve_connection_hierarchy

def digest(path):return hashlib.sha256(Path(path).read_bytes()).hexdigest()
def identity(root):
 root=Path(root);assets=root/'assets'
 ref=assets/'emulator'if assets.exists()else root.parent/'investigacion_gens_rollback_2026-10-25_v01/genzero_referencia'
 cfg=assets/'Gens.cfg'if assets.exists()else root.parent/'usa_special_modern_v27/qa/gens/Gens.cfg'
 return {'protocol':34,'transport':hashlib.sha256(b''.join((root/n).read_bytes()for n in ['nat_peer.py','nat_signal.py','network_session.py','kaillera_offer.py','network_store.py','automatic_lobby.py','online_lobby.py','online_tunnel.py','online_wire.py','lobby.py','resume_room.py','checkpoint_transfer.py','radmin_lobby.py','radmin_backend/worker.py','radmin_backend/peer.py','radmin_backend/control_session.py','radmin_backend/messages.py','radmin_backend/relay_socket.py','radmin_backend/direct_route.py','radmin_backend/shelper.dll'])).hexdigest(),'exe':digest(ref/'Gens15MHZero.exe'),'dll':digest(root/'genzero_ggpo_v08.dll'),'preset':digest(cfg),'launcher':digest(root/'launcher.py'),'lua':digest(root/'session.lua'),'controls_dll':digest(root/'genzero_controls_v10.dll'),'controls_lua':digest(root/'controls.lua')}
def clean_text(value,limit):
 if not isinstance(value,str):raise ValueError('Texto inválido del peer.')
 return ''.join(c for c in value if c.isprintable()or c in '\n\t')[:limit].strip()
def hex_digest(value,length):return isinstance(value,str)and len(value)==length and all(c in '0123456789abcdef'for c in value)
def validate_port(value):
 if type(value)is not int or not 1024<=value<=65535:raise ValueError('Puerto fuera de1024–65535.')
 return value

class Lobby:
 def __init__(self,build_identity):
  self.settings_provider=None;self.match_settings=None
  self.identity=build_identity;self.events=[];self.sock=None;self.listener=None;self.connecting=False;self.connected=False
  self.role=0;self.nick='';self.peer_name='';self.peer_ip='';self.local_port=0;self.peer_port=0
  self.buffer=b'';self.out=b'';self.started=0;self.last_rx=0;self.last_ping=0;self.sent_hello=False
  self.local_rom=None;self.local_path=None;self.proposal=None;self.revision=0
  self.local_ready=False;self.peer_ready=False;self.peer_game=None;self.active=None;self.local_engine=None;self.peer_engine=None;self.go=False;self.local_nat=None;self.peer_nat=None;self.connection_plan=None
 def emit(self,kind,**data):self.events.append({'type':kind,**data})
 def drain(self):events=self.events;self.events=[];return events
 def open(self,role,peer,local_port,remote_port,nick):
  if self.sock or self.listener:raise ValueError('Primero salí de la sala actual.')
  if role not in [1,2]:raise ValueError('Elegí crear sala o unirte.')
  self.role=role;self.nick=clean_text(nick,24)or'Jugador'+str(role);self.local_port=validate_port(local_port);validate_port(remote_port)
  if role==2:self.proposal=None;self.revision=0
  else:self.proposal=dict(self.local_rom)if self.local_rom else None
  self.started=self.last_rx=self.last_ping=time.monotonic();self.buffer=self.out=b'';self.sent_hello=False;self.peer_name='';self.peer_game=None;self.peer_ready=self.local_ready=False;self.local_nat={'p2p_viable':False,'radmin_detected':peer.startswith('26.')}
  if role==1:
   self.listener=socket.socket();self.listener.setsockopt(socket.SOL_SOCKET,socket.SO_REUSEADDR,1)
   try:self.listener.bind(('',local_port));self.listener.listen(1);self.listener.setblocking(False)
   except Exception:self.close();raise
   self.emit('listening',port=local_port)
  else:
   ip=ipaddress.IPv4Address(peer)
   if ip.is_multicast or ip.is_unspecified or int(ip)==0xffffffff:raise ValueError('Usá una IPv4 del anfitrión.')
   self.peer_ip=str(ip);self.sock=socket.socket();self.sock.setblocking(False)
   rc=self.sock.connect_ex((self.peer_ip,remote_port))
   if rc not in [0,errno.EINPROGRESS,errno.EWOULDBLOCK,10035,10036,10037]:self.close();raise OSError(rc,'No se pudo conectar con la sala.')
   self.connecting=True;self.emit('connecting')
 def _send(self,msg):
  if not self.sock:raise ValueError('El otro jugador no está conectado.')
  b=json.dumps(msg,ensure_ascii=False,separators=(',',':')).encode('utf-8')+b'\n'
  if len(b)>8192 or len(self.out)+len(b)>131072:raise ValueError('Cola de mensajes llena.')
  self.out+=b
 def _hello(self):
  if not self.sent_hello:self._send({'type':'hello','role':self.role,'nick':self.nick,'udp':self.local_port,'identity':self.identity});self.sent_hello=True
 def _state(self):
  if self.connected:self._send({'type':'state','round':self.revision,'sha':self.local_rom['sha']if self.local_rom else None,'ready':self.local_ready})
 def matches(self):return bool(self.local_rom and self.proposal and self.local_rom['sha']==self.proposal['sha'])
 def select_game(self,path):
  if self.active:raise ValueError('Terminá la partida antes de cambiar el juego.')
  p=Path(path).resolve();b=p.read_bytes()
  if not(512<=len(b)<=64*1024*1024)or b[0x100:0x104]!=b'SEGA':raise ValueError('Elegí una ROM Genesis BIN, sin cabecera SMD.')
  self.local_path=p;self.local_rom={'name':p.name[:120],'sha':hashlib.sha1(b).hexdigest(),'bytes':len(b)};self.local_ready=False
  if self.role==1:
   self.revision+=1;self.proposal=dict(self.local_rom);self.peer_ready=False
   if self.connected:self._send({'type':'proposal','round':self.revision,'game':self.proposal})
  self._state();self.emit('game_changed')
 def ready(self,value):
  if self.active:raise ValueError('Ya hay una partida abierta.')
  if not self.connected or not self.matches():raise ValueError('Primero elegí la misma ROM que el anfitrión.')
  self.local_ready=bool(value);self._state();self.emit('ready_changed')
 def can_start(self):return self.role==1 and self.connected and self.matches()and self.local_ready and self.peer_ready and not self.active
 def prepare_network_plan(self):
  plan=resolve_connection_hierarchy(self.local_nat or {},self.peer_nat or {},self.peer_ip,self.local_port,self.peer_port)
  if plan.get('mode')=='P2P_HOLE_PUNCH':
   ok,elapsed,detail=execute_hole_punch(self.local_port,plan['target_ip'],plan['target_port'],timeout=1.0)
   if not ok:
    plan=resolve_connection_hierarchy(self.local_nat or {},self.peer_nat or {},self.peer_ip,self.local_port,self.peer_port)
  return plan
 def start_game(self):
  if not self.can_start():raise ValueError('Los dos deben tener la misma ROM y marcar Listo.')
  from match_settings import DEFAULT,validate
  self.match_settings=validate(self.settings_provider() if self.settings_provider else DEFAULT)
  self.active=uuid.uuid4().hex;self.local_engine=self.peer_engine=None;self.go=False
  self.connection_plan=self.prepare_network_plan()
  self._send({'type':'start','id':self.active,'round':self.revision,'sha':self.proposal['sha'],'plan':self.connection_plan,'settings':self.match_settings})
  self.emit('start',id=self.active,plan=self.connection_plan)
 def chat(self,text):
  text=clean_text(text,512)
  if not self.connected:raise ValueError('Esperá a que se conecte el otro jugador.')
  if text:self._send({'type':'chat','text':text});self.emit('chat',nick=self.nick,text=text,local=True)
 def request_pause(self,frame):
  if not self.active:return
  self._send({'type':'pause_request','id':self.active,'frame':frame})
  if self.role==1:self.emit('pause_requested',frame=frame)
 def engine_ready(self,checksum):
  if not self.active or not hex_digest(checksum,64):raise ValueError('Estado inicial inválido.')
  self.local_engine=checksum;self._send({'type':'engine','id':self.active,'sha':checksum});self._check_engine()
 def _check_engine(self):
  if self.local_engine and self.peer_engine and not self.go:
   if self.local_engine!=self.peer_engine:self.finish_game('Los estados iniciales difieren.');self.emit('error',text='Los estados iniciales de GenZero difieren.');return
   self.go=True;self.emit('go',id=self.active)
 def finish_game(self,reason='Terminó la partida'):
  if self.active:
   game_id=self.active
   if self.connected:self._send({'type':'ended','id':game_id,'reason':clean_text(reason,160)})
   self.active=None;self.local_ready=self.peer_ready=False;self.local_engine=self.peer_engine=None;self.go=False;self._state();self.emit('game_ended',reason=reason)
 def _message(self,m):
  if not isinstance(m,dict)or not isinstance(m.get('type'),str):raise ValueError('Mensaje de sala inválido.')
  kind=m['type']
  if kind=='hello':
   if self.connected or m.get('role')!=3-self.role or m.get('identity')!=self.identity:raise ValueError('Versión o rol incompatible. Usen el mismo paquete y roles distintos.')
   self.peer_name=clean_text(m.get('nick'),24)or'Otro jugador';self.peer_port=validate_port(m.get('udp'));self.peer_nat=m.get('nat');self.connected=True
   if self.peer_ip.startswith('127.')and self.peer_port==self.local_port:raise ValueError('En una misma PC los puertos UDP deben ser distintos.')
   self.emit('connected',nick=self.peer_name,ip=self.peer_ip)
   if self.role==1 and self.local_rom:
    self.revision+=1;self.proposal=dict(self.local_rom);self._send({'type':'proposal','round':self.revision,'game':self.proposal})
   self._state();return
  if not self.connected:raise ValueError('Falta identificación del peer.')
  if kind=='chat':self.emit('chat',nick=self.peer_name,text=clean_text(m.get('text'),512),local=False)
  elif kind=='pause_request':
   if m.get('id')==self.active and type(m.get('frame'))is int and 0<=m['frame']<=5184000:
    if self.role==1:self.emit('pause_requested',frame=m['frame'])
  elif kind=='pause_at':
   if self.role!=2 or m.get('id')!=self.active or type(m.get('frame'))is not int or not 1<=m['frame']<=5184000:raise ValueError('Pausa remota inválida.')
   self.emit('pause_at',frame=m['frame'])
  elif kind=='continuity':
   self.emit('continuity',message=m.get('message'))
  elif kind=='ping':self._send({'type':'pong'})
  elif kind=='pong':pass
  elif kind=='proposal':
   g=m.get('game');r=m.get('round')
   if self.role!=2 or self.active or not isinstance(g,dict)or not hex_digest(g.get('sha'),40)or type(g.get('bytes'))is not int or not 512<=g['bytes']<=64*1024*1024 or type(r)is not int or r<=self.revision:raise ValueError('Propuesta de juego inválida.')
   self.revision=r;self.proposal={'name':clean_text(g.get('name'),120),'sha':g['sha'],'bytes':g['bytes']};self.local_ready=self.peer_ready=False;self._state();self.emit('proposal',game=self.proposal)
  elif kind=='state':
   if type(m.get('ready'))is not bool:raise ValueError('Estado Listo inválido.')
   self.peer_game=m.get('sha');self.peer_ready=bool(m.get('round')==self.revision and self.proposal and self.peer_game==self.proposal['sha']and m['ready']);self.emit('ready_changed')
  elif kind=='start':
   if self.role!=2 or self.active or not hex_digest(m.get('id'),32):raise ValueError('Inicio de partida inválido.')
   if not self.local_ready or not self.peer_ready or not self.matches()or m.get('sha')!=self.proposal['sha']or m.get('round')!=self.revision:
    self.local_ready=self.peer_ready=False;self._send({'type':'ended','id':m['id'],'reason':'Se cambió Listo o el juego antes del inicio.'});self._state();self.emit('game_ended',reason='Inicio cancelado: cambió Listo o el juego.');return
   from match_settings import validate
   self.match_settings=validate(m.get('settings'))
   self.active=m['id'];self.local_engine=self.peer_engine=None;self.go=False
   plan=m.get('plan')
   if plan and plan.get('mode')=='P2P_HOLE_PUNCH' and self.peer_nat:
    self.connection_plan={'mode':'P2P_HOLE_PUNCH','target_ip':self.peer_nat.get('public_ip'),'target_port':self.peer_nat.get('public_port'),'description':plan.get('description','P2P')}
    execute_hole_punch(self.local_port,self.connection_plan['target_ip'],self.connection_plan['target_port'],timeout=1.0)
   else:
    # The host's target describes P2. P2 must instead target the host endpoint.
    self.connection_plan=resolve_connection_hierarchy(self.local_nat or {},{},self.peer_ip,self.local_port,self.peer_port)
   self.emit('start',id=self.active,plan=self.connection_plan)
  elif kind=='engine':
   if not hex_digest(m.get('id'),32)or not hex_digest(m.get('sha'),64):raise ValueError('Aviso de motor inválido.')
   if m['id']!=self.active:return # A round may have been cancelled while the engine was loading.
   self.peer_engine=m['sha'];self._check_engine()
  elif kind=='ended':
   if m.get('id')==self.active:
    self.active=None;self.local_ready=self.peer_ready=False;self.local_engine=self.peer_engine=None;self.go=False;self._state();self.emit('peer_ended',reason=clean_text(m.get('reason','Terminó la partida'),160))
  else:raise ValueError('Mensaje desconocido de sala.')
 def poll(self):
  try:
   if self.listener:
    if select.select([self.listener],[],[],0)[0]:
     self.sock,addr=self.listener.accept();self.peer_ip=addr[0];self.sock.setblocking(False);self.listener.close();self.listener=None;self.last_rx=time.monotonic();self._hello()
    return
   if not self.sock:return
   if self.connecting:
    if time.monotonic()-self.started>20:raise TimeoutError('El anfitrión no respondió.')
    if not select.select([],[self.sock],[],0)[1]:return
    err=self.sock.getsockopt(socket.SOL_SOCKET,socket.SO_ERROR)
    if err:raise OSError(err,'No se pudo conectar con la sala.')
    self.connecting=False;self._hello()
   if self.out and select.select([],[self.sock],[],0)[1]:
    n=self.sock.send(self.out);self.out=self.out[n:]
   for _ in range(32):
    if not select.select([self.sock],[],[],0)[0]:break
    part=self.sock.recv(4096)
    if not part:self.close('El otro jugador salió de la sala.');return
    self.last_rx=time.monotonic();self.buffer+=part
    if len(self.buffer)>16384:raise ValueError('Mensaje de sala demasiado grande.')
    while b'\n'in self.buffer:
     line,self.buffer=self.buffer.split(b'\n',1);self._message(json.loads(line.decode('utf-8')))
     if not self.sock:return
   now=time.monotonic()
   if now-self.last_rx>15:raise TimeoutError('Se perdió la conexión con la sala.')
   if self.connected and now-self.last_ping>2:self._send({'type':'ping'});self.last_ping=now
  except (OSError,ValueError,TypeError,KeyError)as e:self.emit('error',text=str(e),network_failure=isinstance(e,OSError));self.close('Conexión cerrada.')
 def close(self,reason='Saliste de la sala.'):
  was_open=bool(self.sock or self.listener)
  for s in [self.sock,self.listener]:
   if s:
    try:s.close()
    except OSError:pass
  self.sock=self.listener=None;self.connecting=self.connected=False;self.local_ready=self.peer_ready=False;self.active=None;self.local_engine=self.peer_engine=None;self.go=False;self.peer_name='';self.peer_game=None
  if self.role==2:self.proposal=None;self.revision=0
  if was_open:self.emit('disconnected',text=reason)

