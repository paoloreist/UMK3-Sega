"""Publish a match in an auxiliary observation room on the same Kaillera server."""
import time
from kaillera_watch_stream import PublisherPool
class Manager:
 def __init__(self,app,panel):self.app=app;self.panel=panel;self.endpoint=None;self.publisher=None;self.next_query=0;self.blocked_source=None;self.next_publish=0
 def reset(self):
  if self.publisher:self.publisher.close();self.publisher=None
  self.blocked_source=None
 def poll(self):
  if time.monotonic()>self.next_query:self.panel.client.command({'cmd':'server_endpoint'});self.next_query=time.monotonic()+1
  if self.endpoint and getattr(self.app,'kaillera_tv_pending',False):
   self.app.kaillera_tv_pending=False;self.app.root.after(0,self.app.open_kaillera_tv)
  if self.app.values['allow_kaillera_tv'].get()!='1':
   self.reset();self.app.kaillera_tv_status.set('Observación Kaillera desactivada');return
  source=rom=None
  relay=self.panel.relay
  if self.panel.role==1 and relay and relay.proc:source=relay.directory;rom=relay.rom
  elif self.app.p.proc and self.app.p.room.role==1 and self.app.p.record_context=='Kaillera':source=self.app.p.qa;rom=self.app.p.room.local_path
  if self.publisher:
   self.publisher.poll();self.app.kaillera_tv_status.set(self.publisher.status)
   if source and self.publisher.session!=source:self.reset()
  if not self.publisher and source and source!=self.blocked_source and self.endpoint and(source/'initial.gst').exists()and time.monotonic()>=self.next_publish:
   self.publisher=PublisherPool(self.app.home,self.endpoint,self.app.values['nick'].get(),source,rom)
 def close(self):self.reset()
