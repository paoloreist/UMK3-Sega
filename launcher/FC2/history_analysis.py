"""Analyze queued confirmed-input replays when the user is outside a game."""
import time
from pathlib import Path
from recordings import Player

def analyzed_result(meta,result):
 if not result:return {'status':'error','wins':[0,0],'reason':'analysis timeout'}
 if result.get('status')=='ERROR':
  return {'status':'error','wins':[0,0],'reason':result.get('error','')[:300]}
 if not result.get('complete') or result.get('frames')!=meta['frames']:
  return {'status':'error','wins':[0,0],'reason':'El análisis se interrumpió antes del último cuadro.'}
 if meta.get('final_state_sha256') and not result.get('verified'):
  return {'status':'error','wins':[0,0],'reason':'El estado final no coincide con el registrado.'}
 return {'status':'verified' if result.get('verified') else 'observed',
         'wins':result['wins'],'events':result['events'],'frames':result['frames'],
         'detector':'UMK3-USA-native-postmatch-v2-ram44'}

class Analyzer:
 def __init__(self,root,store):self.root=Path(root);self.store=store;self.player=None;self.next_scan=0;self.current=None;self.deadline=0;self.error=None
 def poll(self,busy=False):
  if self.player:
   if busy:self.player.stop();self.player=None;self.current=None;return
   result=self.player.poll()
   if result or time.monotonic()>self.deadline:
    self.store.result(self.current['id'],analyzed_result(self.current['meta'],result),only_pending=True)
    self.player.stop();self.player=None;self.current=None
   return
  if busy or time.monotonic()<self.next_scan:return
  self.next_scan=time.monotonic()+3
  for profile in self.store.profiles():
   for record in reversed(self.store.history(profile['id'])):
    if record['result']['status']!='pending':continue
    if not record['meta'].get('complete'):self.store.result(record['id'],{'status':'incomplete','wins':[0,0]},only_pending=True);continue
    if record['meta']['rom_sha1']!='bf2da4a7ae7aa428b0b316581f65b280dc3ba356':self.store.result(record['id'],{'status':'unsupported','wins':[0,0]},only_pending=True);continue
    self.current=record;self.player=Player(self.root)
    try:
     meta=self.player.start(record['replay'],self.root/'games/mortal_kombat/UMK3-USA-Original.bin',hidden=True,fast=True)
     if meta!=record['meta']:raise ValueError('El archivo de replay cambió desde que se guardó la partida.')
     self.deadline=time.monotonic()+max(30,min(1800,meta['frames']/100))
    except Exception as e:
     self.error=str(e);self.store.result(record['id'],{'status':'error','wins':[0,0],'reason':str(e)[:300]},only_pending=True);self.player.stop();self.player=None
    return
 def close(self):
  if self.player:self.player.stop();self.player=None
