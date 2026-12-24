"""Persistent local match checkpoints. No wall-clock expiry or awarded losses.

An interrupted native state may contain prediction. Resume reconstructs only an
input prefix agreed by both peers, then compares native state before releasing
the new rollback session. Snapshots and ROMs never travel in an invitation.
"""
from pathlib import Path
import hashlib,json,uuid,zipfile,datetime,re,shutil,time
from recordings import Player,ABI,STATE_SIZE,MAX_FRAMES,sha

def ident(value):
 if not isinstance(value,str)or not re.fullmatch('[0-9a-f]{32}',value):raise ValueError('Identificador de partida inválido.')
 return value
def atomic(path,data):
 temp=path.with_name(path.name+'.'+uuid.uuid4().hex+'.tmp');temp.write_text(json.dumps(data,ensure_ascii=False,indent=2),encoding='utf-8');until=time.monotonic()+1
 while True:
  try:temp.replace(path);return
  except PermissionError:
   if time.monotonic()>until:raise
   time.sleep(.01)
class Store:
 def __init__(self,root):self.root=Path(root);self.directory=self.root/'local/continuity';self.directory.mkdir(parents=True,exist_ok=True)
 def save(self,game_id,session,rom,*,role,players,profile,provider,status='paused'):
  ident(game_id)
  if role not in(1,2):raise ValueError('Rol inválido para reanudar.')
  if status not in('active','paused'):raise ValueError('Estado de guardado inválido.')
  session=Path(session);rom=Path(rom);initial=(session/'initial.gst').read_bytes();raw=(session/'record_inputs.bin').read_bytes()if(session/'record_inputs.bin').exists()else b''
  if len(initial)!=STATE_SIZE or initial[:4]!=b'GST@'or len(raw)%4:raise ValueError('No hay un registro válido para conservar.')
  stats=json.loads((session/'RESULT.json').read_text())if(session/'RESULT.json').exists()else{}
  frames=min(len(raw)//4,stats.get('record_executed_frames',stats.get('frames',max(0,len(raw)//4-1))),MAX_FRAMES)
  if type(frames)is not int or frames<0:raise ValueError('Progreso inválido.')
  raw=raw[:frames*4];revision=uuid.uuid4().hex;folder=self.directory/game_id/revision;folder.mkdir(parents=True)
  (folder/'initial.gst').write_bytes(initial);(folder/'inputs.bin').write_bytes(raw)
  meta={'version':1,'id':game_id,'revision':revision,'created_utc':datetime.datetime.now(datetime.timezone.utc).isoformat(),'status':status,'frames':frames,'state_sha256':sha(initial),'inputs_sha256':sha(raw),'rom_sha1':hashlib.sha1(rom.read_bytes()).hexdigest(),'exe_sha256':sha((self.root/'assets/emulator/Gens15MHZero.exe').read_bytes()),'role':role,'players':[str(p)[:24]for p in players],'profile':profile,'provider':provider,'rom_name':rom.name,'source':str(session.resolve())}
  from match_settings import read_session
  meta['match_settings']=read_session(session)
  from live_score import valid_score
  try:
   base=json.loads((session/'SCORE_BASE.json').read_text())
   if valid_score(base):meta['score_base']=base
  except (OSError,ValueError):pass
  if status=='active':
   try:meta['pid']=json.loads((session/'PROCESS.json').read_text())['pid']
   except (OSError,ValueError,KeyError):meta['pid']=None
  atomic(folder/'checkpoint.json',meta);atomic(self.directory/game_id/'latest.json',{'revision':revision});return meta
 def load(self,game_id):
  folder=self.directory/ident(game_id);revision=ident(json.loads((folder/'latest.json').read_bytes())['revision']);folder=folder/revision
  meta=json.loads((folder/'checkpoint.json').read_bytes());state=(folder/'initial.gst').read_bytes();raw=(folder/'inputs.bin').read_bytes()
  # Older Windows builds could write this label back after decoding UTF-8 as ANSI.
  settings=meta.get('match_settings')
  sprite_limit='Límite de sprites'
  legacy_label=sprite_limit.encode('utf-8').decode('cp1252')
  if isinstance(settings,dict) and legacy_label in settings and sprite_limit not in settings:
   settings[sprite_limit]=settings.pop(legacy_label)
  if meta.get('id')!=game_id or meta.get('revision')!=revision or meta.get('version')!=1 or len(state)!=STATE_SIZE or state[:4]!=b'GST@'or len(raw)!=meta['frames']*4 or sha(state)!=meta['state_sha256']or sha(raw)!=meta['inputs_sha256']:raise ValueError('La partida guardada está dañada.')
  return meta,folder,state,raw
 def list(self,profile=None):
  rows=[]
  for p in self.directory.iterdir():
   if not p.is_dir()or not re.fullmatch('[0-9a-f]{32}',p.name):continue
   try:m=self.load(p.name)[0]
   except (OSError,ValueError,KeyError):continue
   if profile is not None and m.get('profile')!=profile:continue
   if m.get('status')=='active':
    from observer_processes import matches
    pid=m.get('pid');source=Path(m['source']).resolve()
    if type(pid)is int and pid>0 and matches(pid,source/'gens/Gens15MHZero.exe'):continue
    # A crash can leave a valid confirmed-input log newer than the initial
    # ticket. Recover it only from this installation's own session directory.
    if source.is_relative_to(self.root.resolve()/'sessions')or source.is_relative_to(self.root.resolve()/'fc2_data'):
     try:
      rom=source/'game.bin'
      if hashlib.sha1(rom.read_bytes()).hexdigest()==m['rom_sha1']and sha((source/'initial.gst').read_bytes())==m['state_sha256']:
       m=self.save(m['id'],source,rom,role=m['role'],players=m['players'],profile=m['profile'],provider=m['provider'])
     except (OSError,ValueError,KeyError):pass
   if m.get('status')in('paused','active'):rows.append(m)
  return sorted(rows,key=lambda m:m['created_utc'],reverse=True)
 def offer(self,game_id):
  from match_settings import DEFAULT
  m=self.load(game_id)[0]
  return {**{k:m[k]for k in('version','id','frames','rom_sha1','exe_sha256','state_sha256')},
          'match_settings':m.get('match_settings',DEFAULT)}
 def done(self,game_id):
  try:m,folder,_,_=self.load(game_id)
  except FileNotFoundError:return
  m['status']='finished';atomic(folder/'checkpoint.json',m)
 def prefix(self,game_id,frames):
  m,_,_,raw=self.load(game_id)
  if type(frames)is not int or not 0<=frames<=m['frames']:raise ValueError('Cuadro de reanudación inválido.')
  return sha(raw[:frames*4])
 def agree(self,game_id,remote):
  local=self.offer(game_id)
  if type(remote)is not dict or set(remote)!=set(local)or any(remote[k]!=local[k]for k in('version','id','rom_sha1','exe_sha256','state_sha256','match_settings')):raise ValueError('No corresponde a la misma partida pausada.')
  if type(remote['frames'])is not int or not 0<=remote['frames']<=MAX_FRAMES:raise ValueError('Progreso remoto inválido.')
  frame=min(local['frames'],remote['frames']);return {'id':game_id,'frames':frame,'prefix_sha256':self.prefix(game_id,frame)}
 def validate_agreement(self,game_id,agreement):
  if type(agreement)is not dict or set(agreement)!={'id','frames','prefix_sha256'}or agreement['id']!=game_id or agreement['prefix_sha256']!=self.prefix(game_id,agreement['frames']):raise ValueError('Los historiales no coinciden. La partida guardada se conserva.')
  return agreement['frames']
class Preparation:
 def __init__(self,store,game_id,agreement,rom):
  self.store=store;self.game_id=game_id;self.frames=store.validate_agreement(game_id,agreement);m,folder,state,inputs=store.load(game_id);rom=Path(rom)
  if hashlib.sha1(rom.read_bytes()).hexdigest()!=m['rom_sha1']:raise ValueError('Elegí la misma ROM de la partida pausada.')
  self.directory=folder/('resume_'+uuid.uuid4().hex);self.directory.mkdir();self.path=self.directory/'ready.gst';self.player=None;self.result=None;self.error=None
  from live_score import STOCK_ROM, valid_score
  saved=m.get('score_base',[0,0])
  self.score_base=list(saved) if valid_score(saved) else [0,0]
  self.score_enabled=m['rom_sha1']==STOCK_ROM
  if self.frames==0:
   self.path.write_bytes(state);self.result={'sha256':sha(state),'frames':0}
   self.store_score(self.score_base);return
  raw=inputs[:self.frames*4];meta={'format':'GenZeroReplay','version':1,'abi':ABI,'frames':self.frames,'rom_sha1':m['rom_sha1'],'exe_sha256':m['exe_sha256'],'state_sha256':sha(state),'inputs_sha256':sha(raw),'final_state_sha256':None,'complete':False,'created_utc':m['created_utc'],'internal_checkpoint':True,'score_resume':self.score_enabled}
  if 'match_settings' in m:meta['match_settings']=m['match_settings']
  replay=self.directory/'prefix.ggr'
  with zipfile.ZipFile(replay,'w',zipfile.ZIP_DEFLATED)as z:z.writestr('meta.json',json.dumps(meta));z.writestr('start.gst',state);z.writestr('inputs.bin',raw)
  self.player=Player(store.root);self.player.start(replay,rom,hidden=True,fast=True)
 def store_score(self,wins):
  if self.score_enabled:atomic(self.directory/'SCORE_READY.json',{'sha256':self.result['sha256'],'wins':wins})
 def poll(self):
  if self.result or self.error:return self.result
  try:
   result=self.player.poll()
   if result:
    if not result.get('complete')or result.get('status')!='PASS':raise ValueError('No se pudo reconstruir la partida pausada.')
    shutil.copy2(self.player.directory/'end.gst',self.path);self.result={'frames':self.frames,'sha256':sha(self.path.read_bytes())}
    from live_score import valid_score
    wins=result.get('wins')
    if valid_score(wins):self.store_score([a+b for a,b in zip(self.score_base,wins)])
    self.close()
  except Exception as e:self.error=str(e);self.close()
  return self.result
 def close(self):
  if self.player:self.player.stop();self.player=None
