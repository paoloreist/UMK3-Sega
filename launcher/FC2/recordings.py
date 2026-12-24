"""Transport-independent deterministic replays. Archives never include the ROM."""
from pathlib import Path
import datetime,hashlib,json,os,secrets,shutil,struct,subprocess,tempfile,zipfile
from owned_job import OwnedJob
ABI='GenZero-pad12-v1';STATE_SIZE=213889;MAX_FRAMES=5184000
def sha(data):return hashlib.sha256(data).hexdigest()
def read(path):
 with zipfile.ZipFile(path)as z:
  entries=z.infolist();assert len(entries)==3 and {i.filename for i in entries}=={'meta.json','start.gst','inputs.bin'},'Contenido de grabación inválido.'
  sizes={i.filename:i.file_size for i in entries}
  assert sizes['meta.json']<=16384 and sizes['start.gst']==STATE_SIZE and 4<=sizes['inputs.bin']<=4*MAX_FRAMES,'Tamaño de grabación inválido.'
  meta=json.loads(z.read('meta.json'));state=z.read('start.gst');inputs=z.read('inputs.bin')
 assert isinstance(meta,dict)and meta.get('format')=='GenZeroReplay'and meta.get('version')==1 and meta.get('abi')==ABI,'Formato incompatible.'
 frames=meta.get('frames');assert type(frames)is int and 0<frames<=MAX_FRAMES and len(inputs)==frames*4,'Cantidad de cuadros inválida.'
 assert state[:4]==b'GST@'and sha(state)==meta.get('state_sha256')and sha(inputs)==meta.get('inputs_sha256'),'Grabación dañada: checksum diferente.'
 assert isinstance(meta.get('rom_sha1'),str)and len(meta['rom_sha1'])==40,'Identidad ROM inválida.'
 assert isinstance(meta.get('exe_sha256'),str)and len(meta['exe_sha256'])==64,'Identidad de emulador inválida.'
 assert all(a<=4095 and b<=4095 for a,b in struct.iter_unpack('<HH',inputs)),'Mandos inválidos en grabación.'
 return meta,state,inputs
def finalize(root,session,rom,transport='P2P',players=('', '')):
 root=Path(root);session=Path(session);rom=Path(rom);rawfile=session/'record_inputs.bin';initial=session/'initial.gst'
 if not rawfile.exists()or not initial.exists():return None
 raw=rawfile.read_bytes();available=len(raw)//4
 if available==0:return None
 stats=json.loads((session/'RESULT.json').read_text())if(session/'RESULT.json').exists()else{}
 executed=stats.get('record_executed_frames',stats.get('frames',max(0,available-1)));assert type(executed)is int and executed>=0
 frames=min(available,executed,MAX_FRAMES)
 if not frames:return None
 raw=raw[:frames*4];state=initial.read_bytes();assert len(state)==STATE_SIZE and state[:4]==b'GST@','Estado inicial inválido.'
 complete=bool(stats and frames==executed and not stats.get('record_error',0)and len(rawfile.read_bytes())%4==0 and stats.get('record_certified',True))
 final=sha((session/'network.gst').read_bytes())if complete and(session/'network.gst').exists()else None
 now=datetime.datetime.now(datetime.timezone.utc)
 bridge=stats.get('record_bridge','genzero_ggpo_v08.dll');assert bridge in('genzero_ggpo_v08.dll','fc2_bridge.dll')
 meta={'format':'GenZeroReplay','version':1,'abi':ABI,'created_utc':now.isoformat(),'game':rom.name[:120],'rom_sha1':hashlib.sha1(rom.read_bytes()).hexdigest(),'exe_sha256':sha((root/'assets/emulator/Gens15MHZero.exe').read_bytes()),'bridge_sha256':sha((root/'genzero_ggpo_v08.dll').read_bytes()),'frames':frames,'nominal_hz':60,'duration_seconds':frames/60,'state_sha256':sha(state),'inputs_sha256':sha(raw),'final_state_sha256':final,'complete':complete,'tail_frames_not_recorded':max(0,executed-frames),'transport':str(transport)[:32],'players':[str(p)[:24]for p in players],'reason':stats.get('reason','interrupted')}
 from match_settings import DEFAULT,read_session
 settings=read_session(session)
 if settings!=DEFAULT:meta['match_settings']=settings
 meta['bridge_sha256']=sha((root/bridge).read_bytes());meta['confirmation']='peer-agreed-final-state-and-inputs'if complete and(bridge=='fc2_bridge.dll'or stats.get('record_peer_agreed'))else 'sdk-confirmed'if bridge=='genzero_ggpo_v08.dll'else'provisional'
 role_file=session/'CONTROL.json'if(session/'CONTROL.json').exists()else session/'descriptor.json'
 if role_file.exists():
  role=json.loads(role_file.read_text()).get('player')
  if type(role)is int and role in(1,2):meta['local_player']=role
 from user_profiles import Store,ranked_score
 owner=json.loads((root/'OWNER_ROOT.json').read_text())if(root/'OWNER_ROOT.json').exists()else{'root':str(root)}
 profile_store=Store(owner['root']);profile_id=owner.get('profile',profile_store.active()['id'])
 if(session/'PROFILE.json').exists():profile_id=json.loads((session/'PROFILE.json').read_text())['id']
 meta['local_profile_id']=profile_id
 if(session/'CONTINUITY.json').exists():
  continuity=json.loads((session/'CONTINUITY.json').read_text());meta['continuity_id']=continuity['id'];meta['segment_id']=continuity.get('segment',session.name)
 directory=Path(owner['root'])/'recordings';directory.mkdir(exist_ok=True);dest=directory/(now.strftime('%Y%m%d_%H%M%S_')+secrets.token_hex(5)+'.ggr');temp=dest.with_suffix('.tmp')
 try:
  with zipfile.ZipFile(temp,'w',zipfile.ZIP_DEFLATED)as z:
   z.writestr('meta.json',json.dumps(meta,ensure_ascii=False,indent=2));z.writestr('start.gst',state);z.writestr('inputs.bin',raw)
  read(temp);os.replace(temp,dest)
 finally:
  if temp.exists():temp.unlink()
 (session/'RECORDING.json').write_text(json.dumps({'path':str(dest),'frames':frames,'complete':complete,'tail_frames_not_recorded':meta['tail_frames_not_recorded']},indent=2),encoding='utf-8')
 profile_store.record(dest,meta,profile_id,certified=ranked_score(session,meta))
 return dest
def hide_replay_dialog(executable):
 # Gens shows dialog 149 with SWP_SHOWWINDOW during initialization.
 # Keep it initialized and remove only that flag on the private replay copy.
 image=bytearray(executable.read_bytes())
 if sha(image)!='1fabd13fd01af572fd9b24d9c49d6fe5692bbeb3124e855b3f8c061a94560232':
  return
 offset=0x320963
 assert image[offset:offset+3]==bytes.fromhex('6a456a')
 image[offset+1]=0x05
 executable.write_bytes(image)

class Player:
 def __init__(self,root):self.root=Path(root);self.proc=None;self.job=None;self.temporary=None;self.directory=None;self.result=None
 def start(self,path,rom,hidden=False,fast=False):
  if self.proc:raise ValueError('Cerrá la reproducción anterior.')
  meta,state,inputs=read(path);rom=Path(rom).resolve()
  if hashlib.sha1(rom.read_bytes()).hexdigest()!=meta['rom_sha1']:raise ValueError('Elegí arriba la misma ROM con la que se grabó esta partida.')
  if sha((self.root/'assets/emulator/Gens15MHZero.exe').read_bytes())!=meta['exe_sha256']:raise ValueError('Esta grabación requiere otro GenZero.')
  (self.root/'local').mkdir(exist_ok=True);self.expected=meta.get('final_state_sha256')
  self.temporary=tempfile.TemporaryDirectory(prefix='replay_',dir=self.root/'local');self.directory=Path(self.temporary.name);gens=self.directory/'gens';gens.mkdir()
  for p in(self.root/'assets/emulator').iterdir():
   if p.is_file():shutil.copy2(p,gens/p.name)
  shutil.copy2(rom,self.directory/'game.bin');(self.directory/'game.gs1').write_bytes(state);(self.directory/'inputs.bin').write_bytes(inputs)
  from match_settings import DEFAULT,apply
  preset=apply((self.root/'assets/Gens.cfg').read_text(),meta.get('match_settings',DEFAULT)).replace('@SESSION@',self.directory.as_posix());(gens/'Gens.cfg').write_text(preset)
  from launcher import lua
  config={'video_dll':(self.root/'genzero_video_v01.dll').as_posix(),'root':self.directory.as_posix()+'/','rom':(self.directory/'game.bin').as_posix(),'dll':(self.root/'genzero_ggpo_v08.dll').as_posix(),'frames':meta['frames'],'fast':fast,'expected':meta.get('final_state_sha256'),'win_detector':(self.root/'win_detector.lua').as_posix(),'observer_dll':(self.root/'genzero_observer44.dll').as_posix(),'detect_wins':meta['rom_sha1']=='bf2da4a7ae7aa428b0b316581f65b280dc3ba356'and (not meta.get('internal_checkpoint') or meta.get('score_resume'))}
  (self.directory/'playback.lua').write_text((self.root/'playback.lua').read_text().replace('REPLAY_CONFIG',lua(config)),encoding='utf-8')
  if not hidden:hide_replay_dialog(gens/'Gens15MHZero.exe')
  command=[str(gens/'Gens15MHZero.exe'),str(self.directory/'game.bin'),'-lua',str(self.directory/'playback.lua')]
  self.job=OwnedJob()
  try:
   if hidden:
    from background_replay import BackgroundReplay
    self.proc=BackgroundReplay(command,gens,self.job)
   else:
    self.proc=subprocess.Popen(command,cwd=gens,creationflags=subprocess.CREATE_NO_WINDOW)
    self.job.assign(self.proc)
  except BaseException:
   if self.proc and self.proc.poll() is None:self.proc.kill();self.proc.wait(timeout=5)
   self.stop()
   raise
  self.result=None;return meta
 def poll(self):
  if self.directory and(self.directory/'REPLAY_RESULT.json').exists()and self.result is None:
   self.result=json.loads((self.directory/'REPLAY_RESULT.json').read_text())
   if(self.directory/'end.gst').exists():
    self.result['sha256']=sha((self.directory/'end.gst').read_bytes())
    if self.expected and self.result.get('complete'):
     self.result['verified']=self.result['sha256']==self.expected
     if not self.result['verified']:self.result['status']='MISMATCH'
  if self.directory and(self.directory/'ERROR.txt').exists()and self.result is None:self.result={'status':'ERROR','error':(self.directory/'ERROR.txt').read_text(encoding='utf-8',errors='replace')}
  if self.proc and self.proc.poll()is not None:self.stop()
  return self.result
 def stop(self):
  if self.directory and self.directory.exists():(self.directory/'STOP_REPLAY.txt').write_text('stop')
  if self.job:self.job.close();self.job=None
  if self.proc:
   process,self.proc=self.proc,None
   try:process.wait(timeout=5)
   finally:
    if hasattr(process,'desktop'):process.close()
  if self.temporary:
   assert self.directory.resolve().is_relative_to((self.root/'local').resolve())and self.directory.name.startswith('replay_')
   self.temporary.cleanup();self.temporary=None

