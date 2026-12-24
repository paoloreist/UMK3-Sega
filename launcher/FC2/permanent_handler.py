"""Ruta persistente: UMK3GenesisUSA nunca se reenvia aFBNeo.

No requiere panel, cuenta ni puertoIPC. Otras ROMs conservan el launcher deFC2
en una copia privada que no puede reescribir la asociacion. No lee tokens.
"""
from pathlib import Path
import sys
sys.path.insert(0,str(Path(__file__).resolve().parent))
import sys,subprocess,time,json,ctypes as C,uuid,traceback,hashlib
LAB=Path(__file__).resolve().parent;ROOT=LAB;OLD=LAB
sys.path.insert(0,str(OLD));from protocol_route import parse,local_kind
from urllib.parse import urlsplit,unquote
WORK=ROOT/'fc2_data'
GAME_COMMANDS = frozenset({'play', 'training', 'served', 'stream'})


def ours(uri):
    if not isinstance(uri, str) or len(uri) > 8192 or any(ord(c) < 32 for c in uri):
        raise ValueError('Orden inválida.')
    link = urlsplit(uri)
    if link.scheme != 'fcade':
        raise ValueError('Protocolo inválido.')
    if link.netloc.lower() not in GAME_COMMANDS:
        return False
    parts = link.path.split('/')
    return (len(parts) >= 3 and unquote(parts[1]).lower() == 'fbneo'
            and unquote(parts[2]).lower() == 'md_umk3u')


def canonical_game_uri(uri):
    # Sólo se normalizan los nombres públicos. El identificador del desafío es opaco.
    link = urlsplit(uri)
    parts = link.path.split('/')
    parts[1:3] = ['fbneo', 'md_umk3u']
    return link._replace(netloc=link.netloc.lower(), path='/'.join(parts)).geturl()


def status(stage, message):
    from continuity import atomic
    try:
        WORK.mkdir(parents=True, exist_ok=True)
        atomic(WORK/'STARTUP57.json', {'stage': stage, 'message': message})
    except OSError:
        pass


def dispatch_failure(ticket):
    # El controlador de la pelea ya da un motivo concreto si llegó al SDK.
    # Un fallo previo (Python, coordinador o backend) también debe llegar a la interfaz.
    try:
        previous = json.loads((WORK/'STARTUP57.json').read_text(encoding='utf-8'))
        if previous.get('stage') == 'error' and previous.get('message'):
            return
    except (OSError, ValueError):
        pass
    report_path = ticket.with_suffix('.result.json')
    message = 'El lanzador del desafío se cerró antes de iniciar GenZero.'
    try:
        report = json.loads(report_path.read_text(encoding='utf-8'))
    except (OSError, ValueError):
        pass
    else:
        if isinstance(report, dict) and 'El coordinador no inicio GenZero' in str(report.get('error', '')):
            message = 'Fightcade recibió el desafío, pero su coordinador no llegó a iniciar GenZero.'
        message += ' El detalle quedó en fc2_data/' + report_path.name + '.'
    status('error', message)


def local_processes():
 from ctypes import wintypes as W
 k=C.WinDLL('kernel32',use_last_error=True)
 class Entry(C.Structure):_fields_=[('size',W.DWORD),('usage',W.DWORD),('pid',W.DWORD),('heap',C.c_size_t),('module',W.DWORD),('threads',W.DWORD),('parent',W.DWORD),('priority',W.LONG),('flags',W.DWORD),('exe',W.WCHAR*260)]
 k.CreateToolhelp32Snapshot.argtypes=[W.DWORD,W.DWORD];k.CreateToolhelp32Snapshot.restype=W.HANDLE;k.Process32FirstW.argtypes=[W.HANDLE,C.POINTER(Entry)];k.Process32NextW.argtypes=k.Process32FirstW.argtypes
 k.OpenProcess.argtypes=[W.DWORD,W.BOOL,W.DWORD];k.OpenProcess.restype=W.HANDLE;k.CloseHandle.argtypes=[W.HANDLE];k.QueryFullProcessImageNameW.argtypes=[W.HANDLE,W.DWORD,W.LPWSTR,C.POINTER(W.DWORD)]
 snap=k.CreateToolhelp32Snapshot(2,0);entry=Entry();entry.size=C.sizeof(entry);result=[]
 try:
  ok=k.Process32FirstW(snap,C.byref(entry))
  while ok:
   if entry.exe.lower()=='gens15mhzero.exe':
    handle=k.OpenProcess(0x1000,False,entry.pid)
    if handle:
     try:
      buf=C.create_unicode_buffer(32768);n=W.DWORD(len(buf))
      if k.QueryFullProcessImageNameW(handle,0,buf,C.byref(n)):
       p=Path(buf.value);text=p.as_posix().lower()
       if p.is_relative_to(ROOT)and '/local/mortalkombat/'in text:result.append(entry.pid)
     finally:k.CloseHandle(handle)
   ok=k.Process32NextW(snap,C.byref(entry))
 finally:k.CloseHandle(snap)
 return result
def focus_existing(pid):
 user=C.WinDLL('user32');callback=C.WINFUNCTYPE(C.c_int,C.c_void_p,C.c_ssize_t)
 user.GetWindowThreadProcessId.argtypes=[C.c_void_p,C.POINTER(C.c_ulong)];user.IsWindowVisible.argtypes=[C.c_void_p];user.IsIconic.argtypes=[C.c_void_p]
 user.ShowWindow.argtypes=[C.c_void_p,C.c_int];user.SetForegroundWindow.argtypes=[C.c_void_p]
 @callback
 def visit(hwnd,unused):
  found=C.c_ulong();user.GetWindowThreadProcessId(hwnd,C.byref(found))
  if found.value==pid and user.IsWindowVisible(hwnd):
   if user.IsIconic(hwnd):user.ShowWindow(hwnd,9)
   user.SetForegroundWindow(hwnd);return 0
  return 1
 user.EnumWindows.argtypes=[callback,C.c_ssize_t];user.EnumWindows(visit,0)
def main():
 uri=sys.argv[1];quiet='--qa'in sys.argv[2:]
 if urlsplit(uri).scheme=='fcade' and urlsplit(uri).netloc.lower()=='autoupdate':
  return 0
 if urlsplit(uri).netloc=='killemu':
  from observer_processes import stop
  if stop(ROOT):return 0
  # killemu carries no match ID. Let the active SDK session finish its own match.
  from player_sessions import active
  if active(ROOT, fresh=True):return 0
 if not ours(uri):
  # Preserve normal vendor status/control commands; never log their arguments.
  exe=ROOT/'Fightcade/emulator/fcade-original.exe'
  assert hashlib.sha256(exe.read_bytes()).hexdigest()=='83cd1639904e75fc3e9fc869e89481b352c80d1cfc85ea542e453bdc3c8ea219'
  p=subprocess.Popen([str(exe),uri],cwd=exe.parent,stdout=subprocess.DEVNULL,stderr=subprocess.DEVNULL,creationflags=subprocess.CREATE_NO_WINDOW)
  return p.wait()
 uri=canonical_game_uri(uri)
 served=urlsplit(uri).netloc=='served'
 try:parse(uri)
 except ValueError as error:
  if served:status('error','Fightcade entregó un desafío inválido. '+str(error))
  raise
 from catalog import Catalog
 if Catalog(ROOT).recover_umk3() is None:
  message='Para jugar UMK3 USA de Sega Genesis, abrí GenZero y usá Importar ROM.'
  if served:status('error',message)
  raise ValueError(message)
 kind=local_kind(uri);WORK.mkdir(parents=True,exist_ok=True)
 if kind:
  kernel=C.WinDLL('kernel32',use_last_error=True);kernel.CreateMutexW.argtypes=[C.c_void_p,C.c_bool,C.c_wchar_p];kernel.CreateMutexW.restype=C.c_void_p
  # Un handler por proceso; el SO libera el mutex al salir, despues del juego.
  launch_mutex=kernel.CreateMutexW(None,True,'Local\\GenZeroFightcadeLocal37')
  if not launch_mutex:raise C.WinError(C.get_last_error())
  if C.get_last_error()==183:return 0
 if kind:
  existing=local_processes()
  if existing:
   if not quiet:focus_existing(existing[0])
   (WORK/'LAST_ROUTE.json').write_text(json.dumps({'mode':kind,'existing_GenZero_PID':existing[0],'new_emulator_started':False,'FBNeo_fallback':False},indent=2));return 0
 if urlsplit(uri).netloc in ('play','training','served'):
  from game_lease import BUSY,busy
  if busy(ROOT):raise ValueError(BUSY)
 ticket=WORK/('launch_'+uuid.uuid4().hex+'.private.txt');ticket.write_text(uri)
 script=LAB/'fc2_stream_dispatch42.py'if urlsplit(uri).netloc=='stream'else OLD/'local_dispatch37.py'if kind else LAB/'served_dispatch37.py'
 if served:status('opening','Fightcade entregó el desafío. Abriendo GenZero…')
 cmd=[sys.executable,str(script),str(ticket)]
 try:p=subprocess.Popen(cmd,stdout=subprocess.DEVNULL,stderr=subprocess.DEVNULL,creationflags=subprocess.CREATE_NO_WINDOW)
 except OSError as error:
  if served:status('error','Windows no pudo abrir el lanzador del desafío. '+str(error))
  raise
 (WORK/'LAST_ROUTE.json').write_text(json.dumps({'mode':kind or'served','dispatcher_PID':p.pid,'FBNeo_fallback':False},indent=2))
 code=p.wait()
 if served and code:
  dispatch_failure(ticket)
 return code
if __name__=='__main__':
 try:sys.exit(main())
 except Exception as e:
  WORK.mkdir(parents=True,exist_ok=True);(WORK/'LAST_ERROR.txt').write_text(traceback.format_exc())
  if '--qa'not in sys.argv:C.windll.user32.MessageBoxW(None,'No se pudo abrir GenZero. '+str(e),'GenZero',0x10)
  sys.exit(1)
