"""Installation-local return tickets, protected by Windows DPAPI.

The ticket selects an existing checkpoint, never supplies remote game state.
Resume still checks the common confirmed input prefix and both native hashes.
"""
from pathlib import Path
import json,time,secrets,os
from radmin_backend.protect_profile import protect,unprotect

class Return:
 def __init__(self,p):
  self.p=p;self.ticket=None;self.wanted=False;self.next=0;self.deadline=0;self.prepared=False;self.status='';self.disabled=False;self.restore_network=None;self.entry_pending=False
  try:
   from user_profiles import Store
   self.path=p.root/'local'/('return48_'+Store(p.root).active()['id']+'.dpapi')
   if self.path.exists():
    d=json.loads(unprotect(self.path))
    if d.get('version')!=1 or d.get('role')not in(1,2):raise ValueError('Ticket de retorno inválido.')
    self.ticket=d;self.wanted=False;self.status=''
  except (OSError,ValueError,KeyError):self.ticket=None
 def save(self,d):
  self.path.parent.mkdir(parents=True,exist_ok=True);tmp=self.path.with_name('return-'+secrets.token_hex(8)+'.dpapi')
  try:protect(tmp,json.dumps(d).encode());os.replace(tmp,self.path)
  finally:
   if tmp.exists():tmp.unlink()
  self.ticket=d
 def capture(self):
  p=self.p;r=p.room;ctx=p.launch_context
  from user_profiles import Store
  self.path=p.root/'local'/('return48_'+Store(p.root).active()['id']+'.dpapi')
  route=None
  if ctx.get('nat_invite'):route={'kind':'nat','invite':ctx['nat_invite'],'options':ctx.get('nat_options',{})}
  elif r.radmin and (r.code or getattr(r,'reconnect_invite','')):route={'kind':'radmin','invite':r.code or r.reconnect_invite}
  elif r.nat_peer:
   try:
    endpoint=json.loads((p.root/'local/nat_server.json').read_text())['server'];route={'kind':'nat','invite':{'v':1,'kind':'nat','server':endpoint,'room':r.nat_peer.room,'key':r.nat_peer.key.hex()},'options':ctx.get('nat_options',{})}
   except (OSError,ValueError,KeyError):pass
  elif not r.service_active and not r.nat_peer:route={'kind':'ip','peer':r.peer_ip,'local':r.local_port,'remote':r.peer_port}
  elif getattr(r,'reconnect_service',None):route=dict(r.reconnect_service)
  if route:
   self.save({'version':1,'id':p.continuity_id,'role':r.role,'nick':r.nick,'rom':str(ctx['rom']),'provider':ctx['provider'],'route':route})
   self.wanted=False;self.prepared=False;self.entry_pending=False
 def paused(self):
  self.wanted=self.entry_pending;self.entry_pending=False;self.prepared=False;self.next=time.monotonic()+1
  self.status='Partida guardada. Ambos deben elegir Retomar partida para volver.'
  self.p.room.cancel_automatic()
 def enter(self):
  closing=self.p.suspend_wanted or bool(self.p.qa and(self.p.qa/'PAUSE_REQUEST.txt').exists())
  if self.ticket and(not self.p.proc or closing):
   self.entry_pending=bool(self.p.proc);self.disabled=False;self.wanted=True;self.prepared=False
   self.next=0;self.deadline=time.monotonic()+40
   self.status='Esperando al mismo rival. Los dos deben elegir Retomar partida.'
 def finish(self):
  self.ticket=None;self.wanted=False;self.prepared=False
  self.path.unlink(missing_ok=True)
 def stop(self):self.disabled=True;self.wanted=False;self.prepared=False;self.entry_pending=False
 def cancel_attempt(self):
  active=self.wanted
  self.stop()
  if active and not self.p.proc:
   try:self.p.resume.cancel()
   finally:self.p.room.cancel_automatic()
  self.status=''
 def poll(self):
  p=self.p;r=p.room
  if self.disabled or not self.wanted or not self.ticket or p.proc:return
  d=self.ticket;now=time.monotonic()
  if not r.connected and now>=self.deadline:
   self.cancel_attempt()
   self.status='El rival no volvió a tiempo. La partida sigue guardada.'
   return
  try:
   if not self.prepared:
    p.resume.store.list()
    m=p.resume.store.load(d['id'])[0]
    from user_profiles import Store
    if m['status']=='finished':self.finish();return
    if m['profile']!=Store(p.root).active()['id']:self.stop();return
    if not r.local_path or str(r.local_path)!=str(Path(d['rom']).resolve()):r.select_game(d['rom'])
    p.last_paused_id=d['id'];p.resume.request(d['id']);p.resume.auto_start=d['role']==1;self.prepared=True
   if r.connected:
    self.status=p.resume.status or'Comparando los guardados con el rival…'
    return
   if r.sock or r.listener or r.service_active:return
   if now<self.next:return
   self.next=now+5;route=d['route'];role=d['role'];nick=d['nick']
   # A lost handshake resets Resume in Participant; re-arm before each attempt.
   p.resume.request(d['id']);p.resume.auto_start=role==1
   if route['kind']=='nat':r.open_nat_invite(role,nick,route['invite'],**route.get('options',{}))
   elif route['kind']=='ip':r.open(role,route['peer']or'127.0.0.1',route['local'],route['remote'],nick)
   elif route['kind']=='radmin':
    if self.restore_network:self.restore_network(d)
    else:
     from room_invites import parse_radmin
     info,_=parse_radmin(route['invite']);r.open_radmin(role,route['invite']if role==2 else'',nick,network_config={'name':info['name'],'password':info['password'],'create':False}if role==1 else None)
   elif route['kind']=='service':r.open_automatic(role,route['server'],route['code'],nick)
   self.status='Buscando al mismo rival. Los dos deben elegir Retomar partida.'
  except (OSError,ValueError,KeyError,TypeError)as e:
   self.status='La partida sigue guardada. '+str(e)
   self.next=max(self.next,now+5)
   # A permanently incompatible checkpoint must never start a fresh game.
   if not self.prepared:self.status='No se pudo recuperar la partida: '+str(e);self.stop()

class Waiting:
 """Owns a completed, frozen renderer, independently of the next GGPO process."""
 def __init__(self):self.proc=self.job=self.log=self.directory=None
 def take(self,p):
  self.close();self.proc,self.job,self.log,self.directory=p.proc,p.job,p.log,p.qa
  p.proc=p.job=p.log=None
 def close(self):
  if self.directory:
   try:(self.directory/'RELEASE_WAIT.txt').write_text('return or close')
   except OSError:pass
  if self.proc:
   try:self.proc.wait(timeout=2)
   except Exception:pass
  if self.job:self.job.close()
  if self.proc:
   try:self.proc.wait(timeout=3)
   except Exception:pass
  if self.log:self.log.close()
  self.proc=self.job=self.log=self.directory=None
 def poll(self):
  if self.proc and self.proc.poll()is not None:
   user_closed=bool(self.directory and(self.directory/'CLOSE_WAITER.txt').exists());self.close();return user_closed
  return False
