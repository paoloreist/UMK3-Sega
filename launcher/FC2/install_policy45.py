"""Install only declared package files; preserve personal data and reused folders."""
from pathlib import Path
import ctypes as C,hashlib,json,os,shutil,sys,time,uuid
# Legacy installers accept any version of their own marker and then replace
# the entire manifest. A new marker format makes them stop before any writes.
LEGACY_PRODUCT='GenZero.Rollback'
PRODUCT='GenZero.Rollback.Installation.v2'
VERSION=72
MARKER='.genzero-installation.json'
PERSONAL={'local','config','sessions','fc2_data','replays','videos','recordings','logs','__pycache__'}

def atomic(path,data):
 path=Path(path);path.parent.mkdir(parents=True,exist_ok=True)
 temporary=path.with_name(path.name+'.'+uuid.uuid4().hex+'.tmp')
 try:temporary.write_bytes(data);os.replace(temporary,path)
 finally:temporary.unlink(missing_ok=True)

def safe(root,name):
 root=Path(root).absolute();rel=Path(name)
 if rel.is_absolute()or not rel.parts or '..'in rel.parts or ':'in name:raise ValueError('Ruta de paquete inválida.')
 result=root/rel
 for item in [root,*reversed(result.parents),result]:
  if item!=root and not item.is_relative_to(root):continue
  if item.exists()and(item.is_symlink()or bool(getattr(item.stat(),'st_file_attributes',0)&0x400)):raise ValueError('La carpeta contiene un enlace: '+str(item))
 if not result.resolve().is_relative_to(root.resolve()):raise ValueError('Ruta fuera de la instalación.')
 return result

USER_ROMS = {'games/mortal_kombat/UMK3-USA-Original.bin',
             'Fightcade/emulator/fbneo/roms/megadrive/umk3u.zip'}

def personal(name):
 p=Path(name)
 return p.parts[0]in PERSONAL or p.name=='preferencias.json' or p.as_posix() in USER_ROMS

def read_manifest(root):
 data=json.loads((Path(root)/'MANIFEST.json').read_text(encoding='utf-8-sig'))
 if not isinstance(data,dict)or not data:raise ValueError('Manifiesto vacío.')
 for name,h in data.items():
  safe(root,name)
  if not isinstance(h,str)or len(h)!=64 or any(c not in'0123456789abcdef'for c in h):raise ValueError('Hash de paquete inválido.')
 return data

def recognize(root):
 root=Path(root)
 if not root.exists()or not any(root.iterdir()):return 'empty'
 if (root/MARKER).is_file():
  m=json.loads((root/MARKER).read_text(encoding='utf-8-sig'))
  if m.get('product') not in (PRODUCT,LEGACY_PRODUCT):raise ValueError('La carpeta pertenece a otra aplicación.')
  revision=m.get('version',0 if m.get('product')==LEGACY_PRODUCT else None)
  if type(revision) is not int or revision>VERSION:
   raise ValueError('La instalación tiene una revisión posterior. Conservá esa versión o elegí otra carpeta.')
  return m.get('state','known')
 if (root/'MANIFEST.json').is_file():
  old=read_manifest(root)
  if {'gui.py','run_app.py','GenZero Rollback.exe'}.issubset(old):return 'legacy-installed'
 # Older uninstallers left only personal files and empty package directories.
 allowed=PERSONAL|{'Fightcade','runtime','assets','games','radmin_backend'}
 stack=[root]
 while stack:
  folder=stack.pop()
  for p in folder.iterdir():
   rel=p.relative_to(root);safe(root,rel.as_posix())
   if rel.parts[0]in PERSONAL:continue
   if p.is_dir():
    if rel.parts[0]not in allowed:raise ValueError('La carpeta contiene archivos ajenos a GenZero.')
    stack.append(p)
   elif rel.as_posix()not in {'preferencias.json','installer-log.txt'}|USER_ROMS:
    raise ValueError('La carpeta contiene archivos ajenos a GenZero: '+str(rel))
 return 'legacy-uninstalled'

def busy_processes(root):
 if os.name!='nt':return []
 from ctypes import wintypes as W
 k=C.WinDLL('kernel32',use_last_error=True)
 class Entry(C.Structure):_fields_=[('size',W.DWORD),('usage',W.DWORD),('pid',W.DWORD),('heap',C.c_size_t),('module',W.DWORD),('threads',W.DWORD),('parent',W.DWORD),('priority',W.LONG),('flags',W.DWORD),('exe',W.WCHAR*260)]
 k.CreateToolhelp32Snapshot.argtypes=[W.DWORD,W.DWORD];k.CreateToolhelp32Snapshot.restype=W.HANDLE
 k.Process32FirstW.argtypes=[W.HANDLE,C.POINTER(Entry)];k.Process32NextW.argtypes=k.Process32FirstW.argtypes
 k.OpenProcess.argtypes=[W.DWORD,W.BOOL,W.DWORD];k.OpenProcess.restype=W.HANDLE
 k.QueryFullProcessImageNameW.argtypes=[W.HANDLE,W.DWORD,W.LPWSTR,C.POINTER(W.DWORD)];k.CloseHandle.argtypes=[W.HANDLE]
 snap=k.CreateToolhelp32Snapshot(2,0);entry=Entry();entry.size=C.sizeof(entry);out=[]
 try:
  ok=k.Process32FirstW(snap,C.byref(entry))
  while ok:
   if entry.pid!=os.getpid():
    h=k.OpenProcess(0x1000,False,entry.pid)
    if h:
     try:
      b=C.create_unicode_buffer(32768);n=W.DWORD(len(b))
      if k.QueryFullProcessImageNameW(h,0,b,C.byref(n))and Path(b.value).resolve().is_relative_to(Path(root).resolve()):out.append(entry.pid)
     finally:k.CloseHandle(h)
   ok=k.Process32NextW(snap,C.byref(entry))
 finally:k.CloseHandle(snap)
 return out

def writable_file(path):
 if os.name!='nt' or not Path(path).exists():return
 from ctypes import wintypes as W
 k=C.WinDLL('kernel32',use_last_error=True)
 k.CreateFileW.argtypes=[W.LPCWSTR,W.DWORD,W.DWORD,C.c_void_p,W.DWORD,W.DWORD,W.HANDLE];k.CreateFileW.restype=W.HANDLE;k.CloseHandle.argtypes=[W.HANDLE]
 h=k.CreateFileW(str(path),0x40000000,7,None,3,0,None)
 if h==W.HANDLE(-1).value:raise RuntimeError('Un archivo está en uso o no se puede actualizar: '+str(path)+'. Cerrá esa instalación y reintentá.')
 k.CloseHandle(h)

def apply(stage,root):
 from game_lease import GameLease
 with GameLease(root):return install_files(stage,root)

def install_files(stage,root):
 stage=Path(stage).resolve();root=Path(root).absolute()
 if stage==root or stage.is_relative_to(root.resolve())or root.resolve().is_relative_to(stage):raise ValueError('Origen y destino deben estar separados.')
 names=read_manifest(stage)
 for name,h in names.items():
  if hashlib.sha256(safe(stage,name).read_bytes()).hexdigest()!=h:raise ValueError('Paquete incompleto: '+name)
 state=recognize(root)
 if busy_processes(root):raise RuntimeError('Cerrá GenZero, Fightcade y sus partidas de esa carpeta antes de actualizar. No se cerró ninguna aplicación.')
 plan=[]
 for name in [*names,'MANIFEST.json','preferencias.json']:
  target=safe(root,name)
  if target.exists()and personal(name):continue
  if target.exists()and not target.is_file():raise ValueError('Se esperaba un archivo: '+name)
  content=safe(stage,name).read_bytes()
  if target.exists()and hashlib.sha256(target.read_bytes()).digest()==hashlib.sha256(content).digest():continue
  plan.append((name,target,content))
 for _,target,_ in plan:writable_file(target)
 ancestor=root
 while not ancestor.exists():ancestor=ancestor.parent
 if shutil.disk_usage(ancestor).free<sum(len(b)*2 for _,_,b in plan)+16*1024*1024:raise RuntimeError('No hay espacio suficiente para instalar y guardar el respaldo.')
 root.mkdir(parents=True,exist_ok=True)
 backup=root/'local/install_backups'/time.strftime('%Y%m%d-%H%M%S')
 if backup.exists():backup=backup.with_name(backup.name+'-'+uuid.uuid4().hex[:6])
 marker_before=(root/MARKER).read_bytes()if(root/MARKER).exists()else None
 changed=[]
 try:
  atomic(root/MARKER,json.dumps({'product':PRODUCT,'version':VERSION,'state':'installing'}).encode())
  for name,target,content in plan:
   previous=target.read_bytes()if target.exists()else None
   if previous is not None:atomic(safe(backup,name),previous)
   atomic(target,content);changed.append((target,previous))
  for name,h in names.items():
   if not personal(name)and hashlib.sha256(safe(root,name).read_bytes()).hexdigest()!=h:raise RuntimeError('No se pudo verificar: '+name)
  atomic(root/MARKER,json.dumps({'product':PRODUCT,'version':VERSION,'state':'installed','managed':list(names)},indent=2).encode())
 except BaseException:
  for target,previous in reversed(changed):
   if previous is None:target.unlink(missing_ok=True)
   else:atomic(target,previous)
  if marker_before is None:(root/MARKER).unlink(missing_ok=True)
  else:atomic(root/MARKER,marker_before)
  raise
 return {'status':'PASS','previous':state,'replaced':len(plan),'backup':str(backup)if backup.exists()else None,'personal_data_preserved':True}

def uninstall_plan(root):
 root=Path(root).resolve();names=read_manifest(root)
 return [n for n in names if not personal(n)]+['MANIFEST.json','INSTALL45.json']

def full_uninstall_plan(root):
 root=Path(root).resolve()
 if root==Path(root.anchor)or len(root.parts)<3:raise ValueError('Carpeta demasiado general para borrar todo.')
 for name in ('USERPROFILE','LOCALAPPDATA','APPDATA','SystemRoot','ProgramFiles'):
  if os.environ.get(name)and root==Path(os.environ[name]).resolve():raise ValueError('No se puede borrar una carpeta del sistema o de usuario.')
 if recognize(root)not in('installed','legacy-installed'):raise ValueError('No se reconoció esta instalación para borrarla por completo.')
 files=[];directories=[];stack=[root]
 while stack:
  folder=stack.pop()
  for path in folder.iterdir():
   relative=path.relative_to(root).as_posix();safe(root,relative)
   if path.is_dir():directories.append(relative);stack.append(path)
   elif path.is_file():files.append(relative)
 return {'files':files,'directories':sorted(directories,key=lambda n:len(Path(n).parts),reverse=True)}

if __name__=='__main__':
 try:print(json.dumps(apply(Path(__file__).resolve().parent,sys.argv[1]),indent=2))
 except Exception as e:print(str(e),file=sys.stderr);raise SystemExit(1)
