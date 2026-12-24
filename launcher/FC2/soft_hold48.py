"""Keep a live server session frozen while its owner closes the game window."""
from pathlib import Path
import json,uuid,hashlib,re,time

def atomic(p,text):
 t=p.with_suffix('.tmp');t.write_text(text,encoding='ascii');t.replace(p)

class Hold:
 def __init__(self,q,role,send,progress,can_begin=lambda:True):
  self.q=Path(q);self.role=role;self.send=send;self.progress=progress;self.can_begin=can_begin
  self.here=self.remote_here=True;self.gen=None;self.target=None;self.mine=self.peer=None;self.agreed=self.peer_agreed=None;self.ready=self.peer_ready=None;self.pending=False;self.enter_pending=False;self.next_scan=0;self.paused=False;self.last_sent=None;self.last_gen=None
 def emit(self,op,**fields):self.send({'op':op,**fields})
 def leave(self):
  (self.q/'PAUSE_REQUEST.txt').unlink(missing_ok=True)
  self.here=False;self.pending=True;self.emit('away');atomic(self.q/'HIDE_LOCAL48.txt','hide')
  atomic(self.q/'SOFT_STATE48.json',json.dumps({'away':True,'held':bool(self.gen)}))
 def cancel(self):
  if self.gen:self.emit('cancel',id=self.gen)
  atomic(self.q/'STOP.txt','match ended by owner')
 def enter(self):
  self.here=True;self.enter_pending=True
  if self.gen:self.emit('here',id=self.gen)
 def begin(self,gen,frame):
  if not re.fullmatch('[0-9a-f]{32}',gen)or type(frame)is not int or not 1<=frame<=5184000:raise ValueError('Punto de reconexión inválido.')
  if self.gen:
   if (gen,frame)!=(self.gen,self.target):raise ValueError('Dos pausas diferentes.')
   return
  self.gen=gen;self.target=frame;self.mine=self.peer=None;self.agreed=self.peer_agreed=None;self.ready=self.peer_ready=None;self.paused=False;self.last_sent=None
  for n in ['SOFT_READY48.json','SOFT_RELEASE48.txt']:(self.q/n).unlink(missing_ok=True)
  atomic(self.q/'SOFT_AT48.txt',gen+' '+str(frame))
  if self.enter_pending:self.emit('here',id=gen)
 def receive(self,m):
  if not isinstance(m,dict)or len(json.dumps(m))>400:raise ValueError('Control de retorno inválido.')
  if m.get('id')and m.get('id')==self.last_gen:return
  op=m.get('op')
  if op=='away':self.remote_here=False;self.pending=True;return
  if op=='at':
   if self.role!=2:raise ValueError('Sólo P1 coordina la pausa.')
   self.begin(m.get('id',''),m.get('frame'));return
  if not self.gen or m.get('id')!=self.gen:raise ValueError('Retorno de otra sesión.')
  if op=='cancel':atomic(self.q/'STOP.txt','peer ended paused match');return
  if op=='here':self.remote_here=True
  elif op=='proof':
   v=m.get('value')
   if not isinstance(v,list)or len(v)!=3 or v[0]!=self.target or type(v[1])is not int or not re.fullmatch('[0-9a-f]{64}',str(v[2])):raise ValueError('Estado de retorno inválido.')
   self.peer=v
  elif op in('agree','ready','go'):
   sig=m.get('sha','')
   if not re.fullmatch('[0-9a-f]{64}',sig):raise ValueError('Confirmación de retorno inválida.')
   if op=='agree':self.peer_agreed=sig
   elif op=='ready':self.peer_ready=sig
   else:
    if self.role!=2 or self.ready!=sig or self.peer_ready!=sig:raise ValueError('El rival intentó continuar sin sincronización.')
    self.release(sig)
  else:raise ValueError('Mensaje de retorno desconocido.')
 def signature(self):return hashlib.sha256(json.dumps(self.mine,separators=(',',':')).encode()).hexdigest()
 def release(self,sig):
  atomic(self.q/('RETURN_CERT48_'+self.gen+'.json'),json.dumps({'proof':self.mine,'sha256':sig,'peer_agreed':True}))
  atomic(self.q/'SOFT_RELEASE48.txt',self.gen)
  for n in ['PAUSED48.json','SOFT_STATE48.json','RETURN_REQUEST48.txt']:(self.q/n).unlink(missing_ok=True)
  self.last_gen=self.gen;self.gen=None;self.pending=False;self.enter_pending=False;self.paused=False
 def poll(self):
  if (self.q/'RETURN_REQUEST48.txt').exists():(self.q/'RETURN_REQUEST48.txt').unlink();self.enter()
  if self.pending and not self.gen and self.role==1 and self.can_begin():
   frame=max(self.progress())+90;self.begin(uuid.uuid4().hex,frame);self.emit('at',id=self.gen,frame=frame)
  if not self.gen:return
  now=time.monotonic()
  if now<self.next_scan:return
  self.next_scan=now+.1
  try:
   p=self.q/'SOFT_READY48.json';first=p.read_bytes();d=json.loads(first)
   if d.get('writing')or d.get('id')!=self.gen or d.get('frame')!=self.target:return
   state=(self.q/'soft48.gst').read_bytes()
   if p.read_bytes()!=first:return
   if len(state)!=213889 or state[:4]!=b'GST@':raise ValueError('Estado de reconexión incompleto.')
  except (FileNotFoundError,json.JSONDecodeError):return
  self.mine=[self.target,d['native'],hashlib.sha256(state).hexdigest()];self.paused=True
  atomic(self.q/'PAUSED48.json',json.dumps({'id':self.gen,'frame':self.target,'away':not self.here}))
  if self.mine!=self.last_sent:self.emit('proof',id=self.gen,value=self.mine);self.last_sent=list(self.mine)
  if self.mine!=self.peer:return
  sig=self.signature()
  if self.agreed!=sig:self.emit('agree',id=self.gen,sha=sig);self.agreed=sig
  if self.peer_agreed!=sig or not self.here or not self.remote_here:return
  if self.ready!=sig:self.emit('ready',id=self.gen,sha=sig);self.ready=sig
  if self.role==1 and self.peer_ready==sig:self.emit('go',id=self.gen,sha=sig);self.release(sig)
