"""Open the server list inside our SDK host's exact n02 UI.

All window messages stay inside the current process. No global mouse/keyboard,
foreign windows, license acceptance, joining a server, or executable patches.
The adapter calls the original server-list action on its own JUCE thread.
"""
import ctypes as C,hashlib,threading,time
from ctypes import wintypes as W
DLL_SHA='3475316c1f1207d8e857497bf39c0af5a6e224a5cd45e36ad9f73b8eccefa567'
_adapters=[]
_embedded={}
def windows():
 u=C.WinDLL('user32',use_last_error=True);k=C.WinDLL('kernel32');pid=k.GetCurrentProcessId();out=[]
 callback=C.WINFUNCTYPE(W.BOOL,W.HWND,W.LPARAM)
 u.GetWindowThreadProcessId.argtypes=[W.HWND,C.POINTER(W.DWORD)];u.GetWindowTextW.argtypes=[W.HWND,W.LPWSTR,C.c_int];u.IsWindowVisible.argtypes=[W.HWND]
 def visit(hwnd,param):
  owner=W.DWORD();u.GetWindowThreadProcessId(hwnd,C.byref(owner))
  if owner.value==pid and u.IsWindowVisible(hwnd):
   name=C.create_unicode_buffer(256);u.GetWindowTextW(hwnd,name,256);out.append((hwnd,name.value))
  return True
 cb=callback(visit);u.EnumWindows.argtypes=[callback,W.LPARAM];u.EnumWindows(cb,0)
 for hwnd,title in list(_embedded.items()):
  if not u.IsWindow(hwnd):_embedded.pop(hwnd,None);continue
  name=C.create_unicode_buffer(512);u.GetWindowTextW(hwnd,name,512)
  if not any(item[0]==hwnd for item in out):out.append((hwnd,name.value or title))
 return u,out
def focus():
 u,items=windows()
 if items:
  hwnd,_=items[-1]if _embedded else items[0];u.ShowWindow.argtypes=[W.HWND,C.c_int];u.SetForegroundWindow.argtypes=[W.HWND];u.ShowWindow(hwnd,9);u.SetForegroundWindow(hwnd)
def request_close():
 # Close native modal list/game first, then its server-selection parent.
 def run():
  for _ in range(25):
   u,items=windows()
   if not items:return
   u.PostMessageW.argtypes=[W.HWND,W.UINT,W.WPARAM,W.LPARAM]
   for hwnd,_ in items:u.PostMessageW(hwnd,0x10,0,0)
   time.sleep(.1)
 threading.Thread(target=run,daemon=True).start()
def open_servers(dll,stop,emit):
 if hashlib.sha256(dll.read_bytes()).hexdigest()!=DLL_SHA:raise ValueError('Cliente n02 incompatible con apertura directa.')
 native=C.WinDLL(str(dll));adapter=C.CDLL(str(dll.parents[2]/'kaillera_list_v02.dll'));adapter.gz_open_servers.argtypes=[C.c_size_t];adapter.gz_open_servers.restype=C.c_int
 references=[]
 def run():
  u=C.WinDLL('user32',use_last_error=True);magic=0x83d2;hook=None;requested=False;deadline=time.monotonic()+20
  class Message(C.Structure):_fields_=[('hwnd',W.HWND),('message',W.UINT),('wParam',W.WPARAM),('lParam',W.LPARAM)]
  proc=C.WINFUNCTYPE(C.c_ssize_t,C.c_int,W.WPARAM,W.LPARAM)
  u.SetWindowsHookExW.argtypes=[C.c_int,proc,W.HINSTANCE,W.DWORD];u.SetWindowsHookExW.restype=C.c_void_p
  u.UnhookWindowsHookEx.argtypes=[C.c_void_p];u.CallNextHookEx.argtypes=[C.c_void_p,C.c_int,W.WPARAM,W.LPARAM];u.CallNextHookEx.restype=C.c_ssize_t
  target=None
  def dispatch(code,wparam,lparam):
   nonlocal hook,requested
   if code>=0 and lparam:
    message=C.cast(lparam,C.POINTER(Message)).contents
    if message.message==magic and message.hwnd==target:
     message.message=0
     if hook:u.UnhookWindowsHookEx(hook);hook=None
     rc=adapter.gz_open_servers(native._handle)
     emit('servers_action_completed',result=rc)
     if rc>=0:u.PostMessageW(target,0x10,0,0) # List closed: return to launcher.
     if rc<0:
      u.ShowWindow(target,9);emit('error',text='No se pudo abrir la lista de servidores (código '+str(rc)+').')
   return u.CallNextHookEx(None,code,wparam,lparam)
  callback=proc(dispatch);references.append(callback)
  try:
   while not stop.wait(.1)and time.monotonic()<deadline:
    _,items=windows()
    found=[(hwnd,title)for hwnd,title in items if('Master'in title and'List'in title)or'Server List'in title]
    if found:emit('servers_open',title=found[0][1]);return
    if requested:continue
    for hwnd,title in items:
     if title!='n02.kaillera v0rC':continue
     target=hwnd;thread=u.GetWindowThreadProcessId(hwnd,None)
     u.ShowWindow.argtypes=[W.HWND,C.c_int]
     hook=u.SetWindowsHookExW(3,callback,None,thread)
     if not hook:raise OSError(C.get_last_error(),'No se pudo abrir la lista de servidores. Volvé a intentar desde GenZero.')
     u.ShowWindow(hwnd,0)
     u.PostMessageW.argtypes=[W.HWND,W.UINT,W.WPARAM,W.LPARAM];u.PostMessageW(hwnd,magic,0,0);requested=True;emit('servers_requested',ui_thread=thread)
   if not stop.is_set():
    if target:u.ShowWindow(target,9)
    emit('error',text='La lista de servidores no respondió. Volvé a abrir Kaillera desde GenZero.')
  except Exception as error:
   if target:u.ShowWindow(target,9)
   emit('error',text=str(error))
  finally:
   if hook:u.UnhookWindowsHookEx(hook)
 # Keep callbacks alive even while the native modal loop executes.
 thread=threading.Thread(target=run,daemon=True);thread.references=references;_adapters.append((native,adapter,references,thread));thread.start();return thread
