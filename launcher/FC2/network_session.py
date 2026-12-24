"""Authenticated network membership independent of P1/P2 and game lifecycle."""
import queue
from radmin_lobby import RadminProcess
import network_store

class NetworkSession:
 def __init__(self,root):
  self.root=root;self.backend=None;self.config=None;self.network_id=None;self.ready=False;self.status='Radmin desconectado';self.on_ready=None
 def connect(self,config,on_ready=None):
  if self.backend:raise ValueError('Desconectá la red actual antes de cambiar de red.')
  config=network_store.validate(config)
  self.config=config;self.ready=False;self.on_ready=on_ready;self.status='Conectando Radmin…'
  self.backend=RadminProcess(self.root,0,'',config)
 def poll(self,leased=False):
  if not self.backend:return
  if self.backend.proc.poll()is not None:
   self.disconnect();self.status='Radmin se desconectó. Volvé a Redes Radmin para conectar.';return
  if leased:return
  for _ in range(128):
   try:event=self.backend.events.get_nowait()
   except queue.Empty:break
   kind=event.get('type')
   if kind in('error','backend_exit'):
    self.disconnect();self.status=event.get('text','Radmin se desconectó.');return
   if kind=='status'and not self.ready:self.status=event['text']
   elif kind=='network_ready':
    self.network_id=event.get('network_uuid_hex')
    self.ready=True;self.status='Radmin conectado · '+event['name']
    callback,self.on_ready=self.on_ready,None
    if callback:callback()
    return # Room now owns subsequent backend events.
 def disconnect(self):
  backend,self.backend=self.backend,None;self.ready=False;self.config=None;self.network_id=None;self.on_ready=None;self.status='Radmin desconectado'
  if backend:backend.close()
