"""Run the unchanged emulator with its complete native menus, without netplay."""
from pathlib import Path
import hashlib,json,shutil,subprocess,time
from owned_job import OwnedJob
from controls import load,patch_cfg,read_profile,request,release

class LocalPlay:
 def __init__(self,root,lease_root=None):self.root=Path(root);self.lease_root=Path(lease_root) if lease_root else self.root;self.lease=None;self.proc=None;self.job=None;self.directory=self.root/'local/GenZero';self.events=[];self.has_controls=False
 def start(self,rom=None,bindings=None,hidden=False,mk=False):
  self.poll()
  if self.proc:raise ValueError('GenZero local ya está abierto. Usá su menú File para elegir otra ROM.')
  self.directory=self.root/('local/MortalKombat'if mk else'local/GenZero');self.has_controls=mk;self.error_reported=False
  ref=self.root/'assets/emulator';self.directory.mkdir(parents=True,exist_ok=True)
  for f in ref.iterdir():
   if f.is_file():
    target=self.directory/f.name
    if target.exists():
     if hashlib.sha256(target.read_bytes()).digest()!=hashlib.sha256(f.read_bytes()).digest():raise ValueError('Archivo local incompatible: '+f.name)
    else:shutil.copy2(f,target)
  cfg=self.directory/'Gens.cfg'
  text=cfg.read_text(errors='replace')if cfg.exists()else(self.root/'assets/Gens.cfg').read_text()
  # Stable private paths preserve native settings, SRAM and savestates across runs.
  text=text.replace('@SESSION@',self.directory.as_posix())
  if bindings:
   from controls import from_cfg
   profile_hash=hashlib.sha256(json.dumps(read_profile(bindings)).encode()).hexdigest();marker=self.directory/'PROFILE_IMPORTED.txt'
   if not marker.exists()or marker.read_text()!=profile_hash:
    text=patch_cfg(text,from_cfg(bindings));marker.write_text(profile_hash)
  elif not cfg.exists():text=patch_cfg(text,load(self.root))
  cfg.write_text(text)
  cmd=[str(self.directory/'Gens15MHZero.exe')]
  if rom:
   p=Path(rom).resolve();data=p.read_bytes()
   if len(data)<512 or data[0x100:0x104]!=b'SEGA':raise ValueError('Elegí una ROM Genesis BIN.')
   cmd.append(str(p))
  if True:
   if mk and not rom:raise ValueError('Elegí un juego del catálogo Mortal Kombat.')
   from launcher import lua
   codes=read_profile(bindings,'mk')if bindings else load(self.root,'mk')
   request(self.directory,codes);release(self.directory)
   for name in ['LOCAL_ERROR.txt','LOCAL_READY.txt']:
    old=self.directory/name
    if old.exists():old.unlink()
   conf={'mk':mk,'video_dll':(self.root/'genzero_video_v01.dll').as_posix(),'root':self.directory.as_posix()+'/', 'rom':str(Path(rom).resolve()).replace('\\','/')if rom else None,'controls_dll':(self.root/'genzero_controls_v10.dll').as_posix(),'controls_lua':(self.root/'controls.lua').as_posix(),'codes':codes}
   script=self.directory/'local_mk.lua';script.write_text((self.root/'local_mk.lua').read_text(encoding='utf-8').replace('LOCAL_CONFIG',lua(conf)),encoding='utf-8');cmd+=['-lua',str(script)]
  st=subprocess.STARTUPINFO();st.dwFlags|=subprocess.STARTF_USESHOWWINDOW;st.wShowWindow=0 if hidden else 1
  from game_lease import GameLease
  self.lease=GameLease(self.lease_root)
  try:
   self.job=OwnedJob()
   self.proc=subprocess.Popen(cmd,cwd=self.directory,startupinfo=st,creationflags=subprocess.CREATE_NO_WINDOW);self.job.assign(self.proc)
  except Exception:
   if self.proc and self.proc.poll()is None:self.proc.terminate();self.proc.wait(timeout=5)
   if self.job:self.job.close()
   self.lease.close();self.lease=None;self.job=None;self.proc=None;raise
  record={'pid':self.proc.pid,'command':cmd,'native_menus':True,'rollback':False,'network_required':False,'mortal_kombat_controls':mk,'started':time.time()}
  (self.directory/'PROCESS.json').write_text(json.dumps(record,indent=2));return record
 def poll(self):
  if self.proc and self.has_controls and not self.error_reported and(self.directory/'LOCAL_ERROR.txt').exists():
   self.error_reported=True;self.events.append({'type':'local_error','text':(self.directory/'LOCAL_ERROR.txt').read_text(encoding='utf-8',errors='replace').splitlines()[0]})
  if self.proc and self.proc.poll()is not None:
   self.events.append({'type':'local_closed','returncode':self.proc.returncode});self.proc=None;self.job.close();self.job=None
   if self.lease:self.lease.close();self.lease=None
 def close_owned(self):
  if self.job:self.job.close();self.proc.wait(timeout=5);self.proc=None;self.job=None
  if self.lease:self.lease.close();self.lease=None
