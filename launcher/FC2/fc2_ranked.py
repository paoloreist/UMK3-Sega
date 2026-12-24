"""Official detector predicates over a corrected native trace; peer-certified W.

No result is sent merely because a prediction announced a winner. Each score
requires a common stopped frame and equal state/input/detector trace hashes.
"""
from pathlib import Path
import hashlib,json,re,time
from fc2_detector import Detector

def digest(b):return hashlib.sha256(b).hexdigest()
def atomic(path,text):
 p=Path(path);tmp=p.with_suffix(p.suffix+'.tmp');tmp.write_text(text,encoding='ascii');tmp.replace(p)

class Timeline:
 def __init__(self):self.raw=b'';self.model=Detector();self.events=[];self.checkpoints={0:(self.model.snapshot(),0)}
 def update(self,raw):
  if len(raw)%3 or len(raw)>3*5184000:raise ValueError('Registro oficial de detector inválido.')
  common=min(len(self.raw),len(raw))
  if self.raw[:common]!=raw[:common]:
   lo,hi=0,common//3
   while lo<hi:
    middle=(lo+hi+1)//2
    if self.raw[:middle*3]==raw[:middle*3]:lo=middle
    else:hi=middle-1
   common=lo*3
  start=(common//3//60)*60
  if start not in self.checkpoints:start=max(n for n in self.checkpoints if n<=start)
  snapshot,count=self.checkpoints[start];self.model=Detector.restore(snapshot);self.events=self.events[:count]
  self.checkpoints={n:v for n,v in self.checkpoints.items()if n<=start}
  for at in range(start*3,len(raw),3):
   found=self.model.update(*raw[at:at+3])
   if len(found)>1:raise ValueError('El detector oficial dio un ganador ambiguo. No se publica el resultado.')
   self.events+=found
   if self.model.frame%60==0:self.checkpoints[self.model.frame]=(self.model.snapshot(),len(self.events))
  self.raw=raw;return list(self.events)

class Ranked:
 def __init__(self,session):
  self.s=session;self.q=session.directory;self.mode=session.request.get('ranked',0);self.timeline=Timeline();self.committed=[];self.index=None;self.target=None;self.next_scan=0;self.started=0;self.status='';self.done=False
  self.last_index=0;self.last_receipt=None;self.next_reply=0;self.sent={}
 def send(self,*args):self.s.send(*args)
 def repeat(self,kind,*parts,interval=1.25):
  now=time.monotonic()
  previous,deadline=self.sent.get(kind,(None,0))
  if previous!=parts or now>=deadline:
   self.send(kind,*parts);self.sent[kind]=(parts,now+interval)
 def begin(self,index,frame):
  if index!=self.last_index+1 or not 1<=frame<=5184000:raise ValueError('Verificación de score fuera de secuencia.')
  if self.index:
   if (index,frame)!=(self.index,self.target):raise ValueError('Dos puntos de verificación distintos.')
   return
  self.index=index;self.target=frame;self.started=time.monotonic();self.sent.clear()
  self.local=self.remote=self.agreed=self.peer_applied=self.certified=None
  self.report_queue=[];self.report_next=0;self.release_at=None;self.waiting_report=None
  for name in('RANK_RELEASE.txt','RANK_READY.json','RANK_SENT.txt'): (self.q/name).unlink(missing_ok=True)
  atomic(self.q/'RANK_AT.txt',str(frame));self.status='Verificando el resultado con el rival…'
 def handle(self,kind,parts):
  if not parts or not re.fullmatch(r'[0-9]{1,7}',parts[0]):raise ValueError('Índice de verificación inválido.')
  index=int(parts[0])
  if index<=self.last_index:
   # A peer can still be waiting for our last receipt after we have resumed.
   if index==self.last_index and self.last_receipt and kind in ('RANK_PROOF','RANK_AGREE') and time.monotonic()>=self.next_reply:
    self.send('RANK_APPLIED',index,self.last_receipt);self.next_reply=time.monotonic()+1.25
   return
  if kind=='RANK_HINT'and len(parts)==1 and parts[0].isdigit():
   if self.s.request['player']==1 and not self.index and index==self.last_index+1:self.start_check()
  elif kind=='RANK_AT'and len(parts)==2 and all(x.isdigit()for x in parts):
   if self.s.request['player']!=2:raise ValueError('Sólo P1 coordina la verificación.')
   self.begin(int(parts[0]),int(parts[1]))
  elif kind in ('RANK_PROOF','RANK_AGREE','RANK_APPLIED') and len(parts)==2:
   if not re.fullmatch('[0-9a-f]{64}',parts[1]):raise ValueError('Firma de verificación inválida.')
   if self.index!=index:
    if self.index is None and index==self.last_index+1:return
    raise ValueError('La confirmación pertenece a otra pelea.')
   if kind=='RANK_PROOF':self.remote=parts[1]
   elif kind=='RANK_AGREE':self.agreed=parts[1]
   else:self.peer_applied=parts[1]
  else:raise ValueError('Mensaje de ranked inválido.')
 def start_check(self):
  frame=max(self.s.progress,self.s.peer_progress)+90
  self.begin(self.last_index+1,frame);self.repeat('RANK_AT',self.index,frame,interval=.45)
 def snapshot(self):
  p=self.q/'RANK_READY.json'
  try:
   first=p.read_bytes();head=json.loads(first)
   if head.get('writing')or head.get('frame')!=self.target:return None
   state=(self.q/'rank.gst').read_bytes();inputs=(self.q/'rank_inputs.bin').read_bytes();raw=(self.q/'rank_bus.bin').read_bytes()
   if p.read_bytes()!=first:return None
  except (OSError,ValueError):return None
  count=head.get('executed')
  if type(count)is not int or count<1 or len(inputs)!=count*4 or len(raw)!=count*3 or len(state)!=213889:raise ValueError('Snapshot de ranked incompleto.')
  self.timeline.update(raw)
  if self.timeline.events[:len(self.committed)]!=self.committed:raise ValueError('Cambió un resultado ya confirmado. La partida se detiene sin publicar otro score.')
  return [self.target,count,digest(state),digest(inputs),digest(raw)]
 def poll(self):
  if not self.mode or self.done:return
  now=time.monotonic()
  if not self.index:
   if now<self.next_scan:return
   self.next_scan=now+.3
   try:raw=(self.q/'gens/RANKED_BUS.bin').read_bytes()
   except (FileNotFoundError,PermissionError):return
   events=self.timeline.update(raw)
   if events[:len(self.committed)]!=self.committed:raise ValueError('El score confirmado cambió durante un rollback.')
   if len(events)>len(self.committed):
    if self.s.request['player']==1:self.start_check()
    else:self.repeat('RANK_HINT',self.last_index+1)
   return
  if self.release_at is None and now-self.started>25:
   if not self.local:phase='faltó el estado local'
   elif not self.remote:phase='faltó la prueba del rival'
   elif self.remote!=self.local:phase='las pruebas no coincidieron'
   elif not self.certified:phase='faltó el acuerdo del rival'
   elif self.report_next<len(self.report_queue):phase='faltó confirmar el envío local a Fightcade'
   else:phase='faltó el recibo del rival'
   atomic(self.q/'RANK_TIMEOUT.json',json.dumps(dict(checkpoint=self.index,frame=self.target,reason=phase,
          local_proof=self.local,peer_proof=self.remote,peer_agreement=self.agreed,peer_receipt=self.peer_applied,
          local_events_sent=self.committed),ensure_ascii=True))
   raise TimeoutError('No se completó la verificación de ranked: '+phase+'.')
  if self.s.request['player']==1 and not self.remote:self.repeat('RANK_AT',self.index,self.target,interval=.45)
  proof=self.snapshot()
  if not proof:return
  signature=digest(json.dumps(proof,separators=(',',':')).encode())
  self.local=signature
  if self.certified is not None and self.certified!=signature:raise ValueError('Cambió el estado después de certificar el marcador.')
  # A single digest binds the stopped frame, executed count and all three full
  # hashes. A missing control packet may be retried; an official W must not be.
  peer_confirmed=signature in (self.agreed,self.peer_applied)
  if self.peer_applied!=signature or self.remote!=signature:self.repeat('RANK_PROOF',self.index,signature)
  if self.remote!=signature:return
  if self.peer_applied!=signature:self.repeat('RANK_AGREE',self.index,signature)
  if not peer_confirmed:return
  if self.certified is None:
   events=self.timeline.events[len(self.committed):]
   self.report_queue=[('W%d,%d,%d,-1,-1'%(e['winner'],*e['scores']),e)for e in events]
   # Keep a reproducible local certificate for each stopped timeline.
   atomic(self.q/('RANK_CERT_%06d.json'%self.index),json.dumps({'frame':self.target,'proof':proof,'events':events,'peer_agreed':True}))
   self.certified=signature
  if self.report_next<len(self.report_queue):
   message,event=self.report_queue[self.report_next]
   sent=self.q/'RANK_SENT.txt'
   try:ack=sent.read_text().strip()
   except OSError:ack=''
   if ack==message:
    self.committed.append(event);self.report_next+=1;self.waiting_report=None
   elif self.waiting_report!=message:
    terminal=self.mode>1 and max(event['scores'])>=self.mode
    if terminal:atomic(self.q/'RANK_TERMINAL.txt','1')
    atomic(self.q/'gens/RANKED_COMMIT.txt',message);atomic(self.q/'CMD_RANK.txt',message);self.waiting_report=message
   return
  self.repeat('RANK_APPLIED',self.index,signature,interval=.65)
  if self.peer_applied!=signature:return
  if self.release_at is None:self.release_at=now+2.25
  if now<self.release_at:return
  terminal=self.mode>1 and self.committed and max(self.committed[-1]['scores'])>=self.mode
  atomic(self.q/'RANK_RELEASE.txt','finished'if terminal else'resume')
  atomic(self.q/'RANKED_RESULTS.json',json.dumps({'events':self.committed,'last_proof':proof,'official_send_attempted':bool(self.committed),'peer_send_receipt':True,'official_server_acceptance_verified':False,'terminal':bool(terminal)}))
  self.status='Marcador confirmado: %d–%d'%tuple(self.committed[-1]['scores'])if self.committed else'La predicción fue corregida; sigue la pelea.'
  self.done=bool(terminal);self.last_index=self.index;self.last_receipt=signature;self.index=None;self.target=None
