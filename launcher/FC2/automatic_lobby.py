"""Normal direct/relay room. Radmin requires a separate explicit user choice."""
import secrets,time
from lobby import Lobby,clean_text
from online_lobby import free_udp_port
from online_wire import encoded
from online_lobby import OnlineLobby,endpoint
from radmin_lobby import RadminLobby

class AutomaticLobby(RadminLobby):
 def __init__(self,identity,root):
  super().__init__(identity,root);self.root=root;self.auto_context=None;self.auto_phase='idle';self.nat_peer=None;self.nat_signal=None;self.nat_announced=False
 def open_nat(self,peer,nick):
  if self.sock or self.listener or self.service_active:raise ValueError('Primero salí de la sala actual.')
  self.nat_peer=peer;self.nat_announced=False;self.role=peer.role;self.nick=clean_text(nick,24)or'Jugador';self.local_port=free_udp_port();self.peer_ip='127.0.0.1';self.peer_port=peer.local_port
  self.buffer=self.out=b'';self.sent_hello=False;self.connected=False;self.connecting=False;self.peer_name='';self.peer_game=None;self.peer_ready=self.local_ready=False
  self.local_nat=self.peer_nat=None;self.connection_plan=None;self.started=self.last_rx=self.last_ping=time.monotonic();self.sock=peer.app_socket
  if self.role==2:self.proposal=None;self.revision=0
  else:self.proposal=dict(self.local_rom)if self.local_rom else None
  self.emit('connecting');self.emit('nat_status',text='Abriendo P2P automáticamente…')
 def open_nat_invite(self,role,nick,invite=None,**qa):
  from nat_peer import Peer
  from nat_signal import Signal,ticket
  if self.sock or self.listener or self.service_active:raise ValueError('Primero salí de la sala actual.')
  if invite:ticket(invite,qa.get('allow_loopback',False))
  room=invite['room']if invite else secrets.token_hex(16);key=invite['key']if invite else secrets.token_hex(32)
  self.nat_options=dict(qa)
  peer=Peer(role,room,key,**{k:v for k,v in qa.items()if k in('stun_servers','allow_loopback','timeout','lan_candidates')})
  self.open_nat(peer,nick);self.nat_signal=Signal(self.root,nick,peer,invite,qa.get('server'))
 def prepare_network_plan(self):
  if not self.nat_peer:return super().prepare_network_plan()
  self.nat_peer.attach(self.local_port,self.active)
  return {'mode':'P2P_NAT','target_ip':'127.0.0.1','target_port':self.nat_peer.local_port,'description':'P2P automático, sin Radmin ni relay de juego.'}
 def _message(self,m):
  super()._message(m)
  if m.get('type')=='start'and self.active and self.nat_peer:
   self.connection_plan=self.prepare_network_plan()
   for event in self.events:
    if event.get('type')=='start'and event.get('id')==self.active:event['plan']=self.connection_plan
  if m.get('type')=='ended'and self.nat_peer:self.nat_peer.detach()
 def finish_game(self,reason='Terminó la partida'):
  super().finish_game(reason)
  if self.nat_peer:self.nat_peer.detach()
 def close(self,reason='Saliste de la sala.'):
  peer,self.nat_peer=self.nat_peer,None;signal,self.nat_signal=self.nat_signal,None
  super().close(reason)
  if signal:signal.close()
  if peer:peer.close()
 def open_automatic(self,role,server,code,nick):
  if not server.strip():raise ValueError('Falta la dirección del servidor normal en Avanzado. Para jugar por Radmin elegí Redes Radmin… por separado.')
  endpoint(server)
  if self.sock or self.listener or self.service_active:raise ValueError('Primero salí de la sala actual.')
  code=secrets.token_hex(8).upper()if role==1 else code.strip().upper()
  if len(code)!=16 or any(c not in'0123456789ABCDEF'for c in code):raise ValueError('Pegá el código normal de 16 caracteres del anfitrión.')
  self.reconnect_service={'kind':'service','server':server,'code':code};self.auto_phase='normal'
  OnlineLobby.open_service(self,role,server,code,nick)
  self.code=code;self.progress='Conectando al servidor normal para la ruta directa o relay.'
  self.emit('room_code',code=code)
 def cancel_automatic(self):
  if self.auto_phase=='normal'and self.sock:
   try:self.sock.sendall(encoded({'type':'service_leave'}))
   except OSError:pass
  self.auto_context=None;self.auto_phase='idle';self.close()
 def poll(self):
  if self.nat_peer:
   peer=self.nat_peer;signal=self.nat_signal
   error=peer.error or(signal.error if signal else None)
   if error:self.emit('error',text=error);self.close();return
   if signal:self.progress=signal.status
   if not peer.ready.is_set():return
   if not self.nat_announced:self.nat_announced=True;self.last_rx=self.last_ping=time.monotonic();self._hello()
   Lobby.poll(self)
   if signal and self.connected:signal.established=True
   return
  before=len(self.events)
  super().poll()
  if self.auto_phase=='normal'and any(e.get('type')=='error'for e in self.events[before:]):
   self.auto_phase='failed'
