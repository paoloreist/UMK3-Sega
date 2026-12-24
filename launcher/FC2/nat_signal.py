"""Small Kaillera rendezvous rooms for direct P2P, never game relay traffic."""
from pathlib import Path
import json,secrets,socket,struct,threading,time
from kaillera_watch_wire import Client,z
from kaillera_transport import Transport,FRAME
from nat_peer import endpoint,signed_descriptor

SERVERS=(('216.73.159.45',27888),('147.15.40.184',27888),('167.126.45.82',27888))
PREFIX='GZ46P2P '

def ticket(value,allow_loopback=False):
 if not isinstance(value,dict)or set(value)!= {'v','kind','server','room','key'}or value['v']!=1 or value['kind']!='nat':raise ValueError('Invitación P2P automática inválida.')
 endpoint(value['server'],allow_loopback)
 for name,size in(('room',32),('key',64)):
  if not isinstance(value[name],str)or len(value[name])!=size or any(c not in'0123456789abcdef'for c in value[name]):raise ValueError('Credenciales de invitación inválidas.')
 return value

def server_candidates(root):
 candidates=[]
 try:candidates.append(endpoint(json.loads((Path(root)/'local/nat_server.json').read_text())['server']))
 except (OSError,ValueError,KeyError,TypeError):pass
 return list(dict.fromkeys(candidates+list(SERVERS)))

def choose_server(root):
 measured=[]
 # Probe only the handshake; no nickname/chat/room is published by discovery.
 for address in server_candidates(root):
  with socket.socket(socket.AF_INET,socket.SOCK_DGRAM)as s:
   s.settimeout(.35);began=time.monotonic();s.sendto(b'HELLO0.83\0',address)
   try:
    data,source=s.recvfrom(256)
    if source==address and data.startswith(b'HELLOD00D'):measured.append((time.monotonic()-began,address))
   except OSError:pass
 if not measured:raise ConnectionError('No respondió el punto de encuentro P2P. Abrí Kaillera y conectá un servidor para usarlo también en P2P.')
 return min(measured)[1]

class SignalClient(Client):
 def create(self,name):
  if name!=PREFIX+self.room:raise ValueError('Sala de encuentro ajena.')
  self.send(10,b'\0'+z(name)+b'\0'+struct.pack('<I',0xffffffff))
 def join(self,game):
  if game not in self.games or self.games[game]['name']!=PREFIX+self.room:raise ValueError('La sala no coincide con tu invitación.')
  self.send(12,b'\0'+struct.pack('<I',game)+b'\0'+struct.pack('<IHB',0,65535,1));self.game_id=game

class Signal:
 def __init__(self,root,nick,peer,invite=None,server=None):
  self.root=Path(root);self.nick=nick;self.peer=peer;self.invite=invite;self.server=server;self.code=None;self.error=None;self.status='Buscando punto de encuentro P2P…';self.stop=threading.Event();self.established=False;self.client=None;self.bridge=None
  self.thread=threading.Thread(target=self.run,daemon=True);self.thread.start()
 def run(self):
  try:
   address=tuple(self.invite['server'])if self.invite else self.server or choose_server(self.root)
   address=endpoint(address,self.peer.allow_loopback)
   c=self.client=SignalClient(address,(self.nick[:16]+'[P2P'+secrets.token_hex(2)+']')[:31]);c.room=self.peer.room;c.app='GenZero46 P2P rendezvous';c.connect()
   if self.stop.is_set():return
   name=PREFIX+self.peer.room
   if self.peer.role==1:
    c.create(name);end=time.monotonic()+10
    while c.game_id is None and not self.stop.is_set()and time.monotonic()<end:c.poll()
    if c.game_id is None:raise TimeoutError('El servidor no creó el punto de encuentro.')
    self.code={'v':1,'kind':'nat','server':list(address),'room':self.peer.room,'key':self.peer.key.hex()};self.status='Sala P2P creada. Copiá la invitación para tu rival.'
   else:
    found=next((g for g,v in c.games.items()if v['name']==name),None)
    if found is None:raise ValueError('La sala de tu amigo ya no está disponible. Pedile una invitación nueva.')
    c.join(found);self.status='Intercambiando direcciones automáticamente…'
   started=False
   while not self.stop.is_set()and not c.active:
    c.poll()
    if self.peer.role==1 and not started and c.games.get(c.game_id,{}).get('current',1)>=2:c.start();started=True
   if self.stop.is_set():return
   if c.role!=self.peer.role or c.count!=2:raise ValueError('El punto de encuentro necesita exactamente los dos jugadores invitados.')
   with socket.socket(socket.AF_INET,socket.SOCK_DGRAM)as s:s.bind(('127.0.0.1',0));port=s.getsockname()[1]
   self.bridge=Transport(port,lambda m:self.peer.set_remote(m['value'],m['signature'])if m.get('kind')=='nat56'else None)
   c.on_values=lambda data:[self.bridge.receive(data[at+(2-c.role)*FRAME:at+(3-c.role)*FRAME])for at in range(0,len(data),FRAME*2)]if len(data)%(FRAME*2)==0 else None
   descriptor=None;end=time.monotonic()+25
   while not self.stop.is_set()and not self.established:
    if not c.active:
     if self.peer.ready.is_set():self.status='Direcciones intercambiadas; confirmando P2P directo.';return
     raise ConnectionError('El punto de encuentro se cerró antes de conectar P2P.')
    if self.peer.error:raise ConnectionError(self.peer.error)
    if time.monotonic()>end:raise TimeoutError('El intento P2P automático no obtuvo conexión. Probá Servidor Kaillera o Radmin.')
    if self.peer.gathered.is_set():
     value=self.peer.descriptor()
     if not value['candidates']:raise ConnectionError('No se pudo obtener una dirección P2P. Revisá la conexión o usá Servidor Kaillera.')
     if value!=descriptor:self.bridge.meta({'kind':'nat56','value':value,'signature':signed_descriptor(value,self.peer.key)});descriptor=value
    began=time.monotonic();c.values(self.bridge.outgoing());c.poll();self.stop.wait(max(0,1/30-(time.monotonic()-began)))
   if self.established:self.status='P2P directo conectado. Punto de encuentro liberado.'
  except Exception as e:
   if not self.stop.is_set()and not self.established:self.error=str(e)
  finally:
   if self.bridge:self.bridge.close()
   if self.client:self.client.close()
 def close(self):self.stop.set();self.thread.join(timeout=3)
