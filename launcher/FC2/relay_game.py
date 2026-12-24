"""One local GenZero, with all peer control and GGPO sent via Kaillera.
No TCP identity channel and no remote IP or Radmin are used by this controller.
"""
from pathlib import Path
import hashlib,json,subprocess,time,uuid
from owned_job import OwnedJob
import recordings
def sha(p):return hashlib.sha256(Path(p).read_bytes()).hexdigest()
def write(path,text):
 p=Path(path);tmp=p.with_suffix('.tmp');tmp.write_text(text,encoding='utf-8');deadline=time.monotonic()+.5
 while True:
  try:tmp.replace(p);break
  except PermissionError:
   if time.monotonic()>deadline:raise
   time.sleep(.005)
class Game:
 def __init__(self,root,send):
  self.root=Path(root);self.send=send;self.proc=None;self.job=None;self.directory=None;self.sent=set();self.remote={};self.result=None;self.error=None;self.recording=None;self.state='closed';self.finish_at=None;self.finished_at=None;self.last_progress=0;self.last_progress_sent=0;self.bindings=None
 def meta(self,kind,value):self.send({'kind':kind,'value':value});self.sent.add(kind)
 def start(self,role,local_port,relay_port,rom,bindings=None,*,frames=None,fixture=None,scripted=False,hidden=False,python=None,continuity_id=None,match_settings=None):
  if self.proc:raise ValueError('La partida anterior sigue abierta')
  if role not in(1,2):raise ValueError('Rol inválido')
  rom=Path(rom).resolve();assert rom.is_file()
  self.role=role;self.rom=rom;self.bindings=bindings;self.diagnostic_ping=None;self.sent=set();self.remote={};self.result=None;self.error=None;self.recording=None;self.finish_at=None;self.finished_at=None;self.began=time.monotonic();self.state='connecting';self.last_progress=0;self.last_progress_sent=0
  from continuity import Store,ident
  self.pausing=False;self.close_deadline=None;self.continuity_id=ident(continuity_id)if continuity_id else uuid.uuid4().hex if role==1 else None
  from user_profiles import Store as Profiles
  self.local_nick=Profiles(self.root).active()['nick']
  run='kaillera_'+time.strftime('%Y%m%d_%H%M%S_')+uuid.uuid4().hex[:6]+'_p'+str(role);self.directory=self.root/'sessions'/run;self.directory.mkdir(parents=True)
  if self.continuity_id:write(self.directory/'CONTINUITY.json',json.dumps({'id':self.continuity_id,'segment':run}))
  write(self.directory/'CONTROL.json',json.dumps({'id':run,'rom':hashlib.sha1(rom.read_bytes()).hexdigest(),'player':role,'peer':'127.0.0.1','port':relay_port}))
  exe=Path(python)if python else self.root/'runtime/python.exe'
  cmd=[str(exe),str(self.root/'launcher.py'),'--soft-hold','--scene','boot','--player',str(role),'--peer','127.0.0.1','--local-port',str(local_port),'--peer-port',str(relay_port),'--rom',str(rom),'--run',run,'--lobby-dir',str(self.directory),'--record-transport','Kaillera','--defer-record']
  if match_settings is not None:cmd+=['--match-settings',json.dumps(match_settings,separators=(',',':'))]
  if bindings:cmd+=['--bindings',str(bindings)]
  if frames is not None:cmd+=['--frames',str(frames)]
  if fixture:cmd+=['--state',str(fixture)]
  if scripted:cmd+=['--scripted']
  if hidden:cmd+=['--hidden']
  from soft_hold48 import Hold
  self.soft=Hold(self.directory,role,lambda m:self.meta('hold48',m),lambda:(self.last_progress,self.remote.get('progress',0)))
  self.log=open(self.directory/'LAUNCHER.log','wb')
  try:
   self.job=OwnedJob()
   self.proc=subprocess.Popen(cmd,cwd=self.root,stdout=self.log,stderr=subprocess.STDOUT,creationflags=subprocess.CREATE_NO_WINDOW)
   self.job.assign(self.proc)
  except Exception:
   if self.proc and self.proc.poll() is None:self.proc.kill();self.proc.wait(timeout=5)
   self.release()
   raise
 def receive(self,message):
  if not isinstance(message,dict)or set(message)!={'kind','value'}:raise ValueError('Control Kaillera inválido')
  kind,value=message['kind'],message['value']
  if kind=='hold48':self.soft.receive(value);return
  if kind=='close_saved':
   self.pausing=True;self.close_deadline=time.monotonic()+8;return
  if kind not in ('identity','ready','finish','finish_ack','progress','stop','pause'):raise ValueError('Control Kaillera desconocido')
  if kind=='pause':
   self.pausing=True;self.close_deadline=time.monotonic()+8;self.receive({'kind':'stop','value':value});write(self.directory/'PAUSE_AT.txt',str(self.finish_at));return
  if kind=='progress':
   if type(value)is not int or not 0<=value<=5184000:raise ValueError('Progreso remoto inválido')
   self.remote[kind]=value;return
  if kind=='stop':
   if type(value)is not int or not 1<=value<=5184000:raise ValueError('Cierre remoto inválido')
   if value<=self.last_progress:value=self.last_progress+90;self.meta('stop',value)
   self.finish_at=max(self.finish_at or 0,value);write(self.directory/'FINISH_AT.txt',str(self.finish_at));self.state='finishing';return
  if kind in self.remote and self.remote[kind]!=value:raise ValueError('El rival cambió una identidad ya anunciada')
  self.remote[kind]=value
 def stop(self):
  if not self.proc:return
  if self.soft.gen:self.soft.cancel();return
  if self.state in('playing','finishing'):
   if self.finish_at is None:
    self.finish_at=max(self.last_progress,self.remote.get('progress',0))+90;self.meta('stop',self.finish_at);write(self.directory/'FINISH_AT.txt',str(self.finish_at));self.state='finishing'
  else:write(self.directory/'STOP.txt','cancel before start')
 def suspend_checkpoint(self):
  if not self.proc or self.pausing:return
  if self.state not in('playing','finishing'):self.stop();return
  self.pausing=True;self.finish_at=max(self.last_progress,self.remote.get('progress',0))+90;self.meta('pause',self.finish_at);write(self.directory/'PAUSE_AT.txt',str(self.finish_at));write(self.directory/'FINISH_AT.txt',str(self.finish_at));self.state='finishing'
 def suspend(self):
  if self.proc:self.soft.leave()
 def request_close(self):
  if not self.proc or self.close_deadline:return
  self.close_deadline=time.monotonic()+8
  if self.soft.gen:
   self.pausing=True
   self.meta('close_saved',True)
   self.soft.cancel()
  else:self.suspend_checkpoint()
 def checkpoint(self,status='paused'):
  from continuity import Store
  profile=json.loads((self.directory/'PROFILE.json').read_text())['id']
  return Store(self.root).save(self.continuity_id,self.directory,self.rom,role=self.role,players=getattr(self,'players',['P1','P2']),profile=profile,provider='Kaillera relay',status=status)
 def poll(self):
  if not self.proc:return self.result
  q=self.directory;now=time.monotonic()
  try:
   if (q/'PAUSE_REQUEST.txt').exists():self.request_close()
   if self.close_deadline and now>=self.close_deadline:
    self.pausing=True
    self.close()
    self.state='complete'
    return self.result
   if(q/'ERROR.txt').exists():raise RuntimeError((q/'ERROR.txt').read_text(encoding='utf-8',errors='replace'))
   if(q/'IDENTITY.json').exists()and'identity'not in self.sent:self.meta('identity',json.loads((q/'IDENTITY.json').read_text(encoding='utf-8')))
   if'identity'in self.remote and'identity'in self.sent:
    if self.remote['identity']!=json.loads((q/'IDENTITY.json').read_text(encoding='utf-8')):raise ValueError('ROM, emulador o configuración diferentes entre los dos GenZero')
   if(q/'NETREADY.txt').exists()and'ready'not in self.sent:self.meta('ready',{'initial_sha256':sha(q/'initial.gst'),'continuity':self.continuity_id,'nick':self.local_nick})
   if'ready'in self.remote and'ready'in self.sent and not(q/'STARTGO.txt').exists()and'identity'in self.remote:
    from continuity import ident
    if self.remote['ready'].get('initial_sha256')!=sha(q/'initial.gst'):raise ValueError('Estado inicial diferente entre jugadores')
    remote_id=self.remote['ready'].get('continuity')
    from lobby import clean_text
    remote_nick=clean_text(self.remote['ready'].get('nick','Rival'),24);self.players=[self.local_nick,remote_nick]if self.role==1 else[remote_nick,self.local_nick]
    if self.role==2:
     ident(remote_id)
     if self.continuity_id and self.continuity_id!=remote_id:raise ValueError('El rival eligió otra partida pausada.')
     self.continuity_id=remote_id
    elif remote_id is not None and remote_id!=self.continuity_id:raise ValueError('El rival eligió otra partida pausada.')
    write(q/'CONTINUITY.json',json.dumps({'id':self.continuity_id,'segment':q.name}));self.checkpoint('active')
    from selected_checkpoint import consumed
    consumed(self.root,self.continuity_id)
    write(q/'STARTGO.txt','identity and initial state verified through Kaillera');self.state='playing'
   if(q/'progress.txt').exists():
    text=(q/'progress.txt').read_text().strip().removeprefix('frames ')
    if text.isdigit():self.last_progress=int(text)
   if self.last_progress!=self.last_progress_sent and self.state=='playing':self.last_progress_sent=self.last_progress;self.meta('progress',self.last_progress)
   self.soft.poll()
   if(q/'ASK_STOP.txt').exists()and self.finish_at is None:self.stop()
   if self.proc.poll()is not None and self.result is None:
    if self.proc.returncode!=0:raise RuntimeError('GenZero terminó antes de guardar la partida')
    self.result=json.loads((q/'RESULT.json').read_text());self.finished_at=now;self.state='certifying'
    self.meta('finish',{'frames':self.result['frames'],'state_sha256':sha(q/'network.gst'),'inputs_sha256':sha(q/'record_inputs.bin')})
   if self.result:
    expected={'frames':self.result['frames'],'state_sha256':sha(q/'network.gst'),'inputs_sha256':sha(q/'record_inputs.bin')}
    if'finish'in self.remote:
     if self.remote['finish']!=expected:raise ValueError('El estado final o las entradas difieren; replay parcial')
     if'finish_ack'not in self.sent:self.meta('finish_ack',self.remote['finish'])
     if'finish_ack'in self.remote:
      if self.remote['finish_ack']!=expected:raise ValueError('El rival no confirmó el mismo final')
      if self.pausing:self.checkpoint()
      else:
       from continuity import Store
       Store(self.root).done(self.continuity_id)
      self.finish_record(True);self.release();self.state='complete'
    if self.proc and now-self.finished_at>15:raise TimeoutError('No llegó la verificación final del rival; replay parcial')
   elif now-self.began>45 and not(q/'STARTGO.txt').exists():
    if (q/'NETREADY.txt').exists():raise TimeoutError('GGPO conectó por Kaillera, pero faltó confirmar el estado inicial.')
    raise TimeoutError('GGPO agotó la espera por el servidor Kaillera.')
  except Exception as e:
   self.error=str(e).splitlines()[0]
   if 'GGPO initial sync timeout' in self.error:self.error='GGPO agotó la espera por el servidor Kaillera.'
   elif 'start barrier timeout' in self.error:self.error='GGPO conectó por Kaillera, pero faltó confirmar el estado inicial.'
   self.state='error';self.close()
  return self.result
 def finish_record(self,certified):
  if self.recording:return
  p=self.directory/'RESULT.json'
  if not p.exists():return
  data=json.loads(p.read_text());data['record_certified']=bool(certified);data['record_peer_agreed']=bool(certified);write(p,json.dumps(data))
  self.recording=recordings.finalize(self.root,self.directory,self.rom,'Kaillera relay',getattr(self,'players',('P1','P2')))
 def release(self):
  if self.job:self.job.close();self.job=None
  if self.proc:
   self.proc.wait(timeout=5);self.proc=None
   from match_summary import create,publish
   result=self.result
   if result is None:
    try:result=json.loads((self.directory/'RESULT.json').read_text())
    except (OSError,ValueError):result={}
   ending='error' if self.error and not result else None
   diagnostic=create('genzero','kaillera_relay',result,started=(self.directory/'STARTGO.txt').exists(),
                     ending=ending,ping_ms=self.diagnostic_ping,ping_scope='server')
   publish(self.root,self.directory,diagnostic)
  if getattr(self,'log',None):self.log.close();self.log=None
 def close(self):
  if self.proc and self.proc.poll()is None:
   try:write(self.directory/'STOP.txt','local close')
   finally:self.release()
  if self.directory:
   if self.state!='complete' and self.continuity_id and (self.directory/'STARTGO.txt').exists():
    try:self.checkpoint()
    except (OSError,ValueError,KeyError):pass
   try:self.finish_record(False)
   except (ValueError,OSError,AssertionError):pass
  self.release()
 def pid(self):
  p=self.directory/'PROCESS.json'if self.directory else None
  if self.proc and p and p.exists():return json.loads(p.read_text())['pid']
  return None
