"""Receive-only legacy Fightcade stream in a hash-pinned private GenZero."""
from pathlib import Path
import hashlib,json,subprocess,shutil,time,uuid,re,os
from owned_job import OwnedJob
from launcher import lua
ORIGINAL_SDK='a7721eafb66fed1c0383b4dbc62ad61e9837acab9762586fe9fe39adbe1615a8'
LOOPBACK_SDK='0be1e5d1d3843e435c40774bd861dca2fb0ac49539bc1cff85c2498a55a70a7e'
EXE='1fabd13fd01af572fd9b24d9c49d6fe5692bbeb3124e855b3f8c061a94560232'
ROM='bf2da4a7ae7aa428b0b316581f65b280dc3ba356'
def sha(path,kind='sha256'):return hashlib.new(kind,Path(path).read_bytes()).hexdigest()
def validate(d):
 if not isinstance(d,dict)or d.get('version')!=1 or d.get('role')!='spectator'or d.get('provider')!='fightcade'or d.get('game')!='md_umk3u':raise ValueError('Descriptor de espectador inválido.')
 if d.get('may_submit_input')is not False or d.get('may_publish_results')is not False:raise ValueError('El espectador no puede mandar controles ni resultados.')
 if not isinstance(d.get('match_id'),str)or not re.fullmatch(r'[A-Za-z0-9_][A-Za-z0-9_.:-]{0,125}',d['match_id']):raise ValueError('Partida de espectador inválida.')
 if type(d.get('server_port'))is not int or not 1024<=d['server_port']<=65535:raise ValueError('Puerto de espectador inválido.')
 return d
class Session:
 def __init__(self,root):self.root=Path(root);self.proc=None;self.job=None;self.directory=None;self.result=None;self.error=None;self.ready=False
 def start(self,descriptor,*,hidden=False,qa_local=False,frames=None,target_frame=None):
  if self.proc:raise ValueError('Cerrá el espectador anterior.')
  d=validate(descriptor)
  if frames is not None and(type(frames)is not int or not 1<=frames<=100000):raise ValueError('Límite de prueba inválido.')
  if target_frame is not None and(not qa_local or type(target_frame)is not int or not 1<=target_frame<=100000):raise ValueError('Destino de prueba inválido.')
  if qa_local and not d['match_id'].startswith('GenZeroProbe-'):raise ValueError('La prueba local exige un identificador sintético.')
  rom=self.root/'games/mortal_kombat/UMK3-USA-Original.bin';ref=self.root/'assets/emulator'
  if sha(rom,'sha1')!=ROM or sha(ref/'Gens15MHZero.exe')!=EXE:raise ValueError('ROM o emulador incompatibles con este visor.')
  sdk=self.root/('fc2_ggponet_loopback.dll'if qa_local else'fc2_ggponet_original.dll')
  if sha(sdk)!=(LOOPBACK_SDK if qa_local else ORIGINAL_SDK):raise ValueError('SDK Fightcade inesperado.')
  self.directory=self.root/'sessions'/('observer_fc2_'+time.strftime('%Y%m%d_%H%M%S_')+uuid.uuid4().hex[:8]);gens=self.directory/'gens';gens.mkdir(parents=True)
  for p in ref.iterdir():
   if p.is_file():shutil.copy2(p,gens/p.name)
  shutil.copy2(rom,self.directory/'game.bin');(gens/'Gens.cfg').write_text((self.root/'assets/Gens.cfg').read_text().replace('@SESSION@',self.directory.as_posix()))
  cfg={'root':self.directory.as_posix()+'/','rom':(self.directory/'game.bin').as_posix(),'dll':(self.root/'fc2_stream42.dll').as_posix(),'video_dll':(self.root/'genzero_video_v01.dll').as_posix(),'port':d['server_port'],'match':d['match_id'],'frames':frames,'target_frame':target_frame}
  cfg['qa_guards']=qa_local
  (self.directory/'viewer.lua').write_text((self.root/'fc2_stream42.lua').read_text().replace('STREAM_CONFIG',lua(cfg)),encoding='utf-8')
  (self.directory/'DESCRIPTOR.json').write_text(json.dumps(d,indent=2))
  env=os.environ.copy();env['GENZERO_FC2_PUBLIC']='0'if qa_local else'1'
  st=subprocess.STARTUPINFO();st.dwFlags|=subprocess.STARTF_USESHOWWINDOW;st.wShowWindow=0 if hidden else 1
  self.job=OwnedJob()
  try:
   self.proc=subprocess.Popen([str(gens/'Gens15MHZero.exe'),str(self.directory/'game.bin'),'-lua',str(self.directory/'viewer.lua')],cwd=self.directory,env=env,startupinfo=st,creationflags=subprocess.CREATE_NO_WINDOW);self.job.assign(self.proc)
  except Exception:self.close();raise
  data=self.root/'fc2_data';data.mkdir(exist_ok=True);self.marker=data/('observer_active_'+self.directory.name+'.json');self.marker.write_text(json.dumps({'directory':str(self.directory),'pid':self.proc.pid}))
  self.began=time.monotonic();self.next_window_check=0;return str(self.directory)
 def poll(self):
  if not self.proc:return self.result
  if time.monotonic()>self.next_window_check:
   from stream_windows42 import hide_helpers
   hide_helpers(self.proc.pid);self.next_window_check=time.monotonic()+.5
  self.ready=(self.directory/'VIEWER_READY.txt').exists()
  if(self.directory/'ERROR.txt').exists():
   detail=(self.directory/'ERROR.txt').read_text(encoding='utf-8',errors='replace');self.error='La partida no entregó un estado GenZero compatible.'if'error -204'in detail.lower()or'error -244'in detail.lower()else detail.splitlines()[0];self.result={'status':'ERROR','error':self.error};self.close()
  elif(self.directory/'VIEWER_RESULT.json').exists():self.result=json.loads((self.directory/'VIEWER_RESULT.json').read_text());self.close()
  elif self.proc.poll()is not None:self.result={'status':'closed','spectator':True};self.close()
  elif not self.ready and time.monotonic()-self.began>50:self.error='No se pudo iniciar la vista de Fightcade.';self.result={'status':'ERROR','error':self.error};self.close()
  return self.result
 def close(self):
  if self.job:self.job.close();self.job=None
  if self.proc:
   try:self.proc.wait(timeout=5)
   finally:self.proc=None
  marker=getattr(self,'marker',None)
  if marker and marker.exists():marker.unlink();self.marker=None
