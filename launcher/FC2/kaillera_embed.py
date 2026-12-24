"""Embed this helper's own native n02 windows in the GenZero-owned host frame."""
import ctypes as C,threading,time
from ctypes import wintypes as W
import kaillera_window as kw
_active=None

class Embedded:
 def __init__(self,parent,pid,stop,emit):
  self.parent=int(parent);self.pid=int(pid);self.stop=stop;self.emit=emit;self.last_size=None;self.connected_endpoint=None
  self.u=C.WinDLL('user32',use_last_error=True);u=self.u
  u.IsWindow.argtypes=[W.HWND];u.IsWindowVisible.argtypes=[W.HWND]
  u.GetWindowThreadProcessId.argtypes=[W.HWND,C.POINTER(W.DWORD)]
  u.GetParent.argtypes=[W.HWND];u.GetParent.restype=W.HWND
  u.SetParent.argtypes=[W.HWND,W.HWND];u.SetParent.restype=W.HWND
  u.GetWindowLongW.argtypes=[W.HWND,C.c_int];u.GetWindowLongW.restype=C.c_long
  u.SetWindowLongW.argtypes=[W.HWND,C.c_int,C.c_long];u.SetWindowLongW.restype=C.c_long
  u.GetClientRect.argtypes=[W.HWND,C.POINTER(W.RECT)]
  u.MoveWindow.argtypes=[W.HWND,C.c_int,C.c_int,C.c_int,C.c_int,W.BOOL]
  u.ShowWindow.argtypes=[W.HWND,C.c_int]
  owner=W.DWORD();u.GetWindowThreadProcessId(self.parent,C.byref(owner))
  if not u.IsWindow(self.parent)or not self.pid or owner.value!=self.pid:raise ValueError('El panel Kaillera no pertenece a esta ventana GenZero.')

 def snapshot(self):
  u=self.u;rect=W.RECT();u.GetClientRect(self.parent,C.byref(rect));out=[]
  for hwnd in list(kw._embedded):
   if not u.IsWindow(hwnd):kw._embedded.pop(hwnd,None);continue
   child=W.RECT();u.GetClientRect(hwnd,C.byref(child))
   out.append({'hwnd':hwnd,'parent':int(u.GetParent(hwnd)or 0),'width':child.right,'height':child.bottom,'child_style':bool(u.GetWindowLongW(hwnd,-16)&0x40000000)})
  return {'parent':self.parent,'width':rect.right,'height':rect.bottom,'windows':out}

 def run(self):
  u=self.u
  try:
   while not self.stop.wait(.04):
    if not u.IsWindow(self.parent):return
    rect=W.RECT();u.GetClientRect(self.parent,C.byref(rect));width,height=max(1,rect.right),max(1,rect.bottom)
    _,windows=kw.windows()
    from kaillera_server_context import endpoint
    connected=next((endpoint(title)for _,title in windows if endpoint(title)),None)
    if connected!=self.connected_endpoint:
     if connected:self.emit('server_connected',ip=connected[0],port=connected[1])
     elif self.connected_endpoint:self.emit('server_disconnected')
     self.connected_endpoint=connected
    for hwnd,title in windows:
     if not title.strip():continue
     if hwnd not in kw._embedded:
      u.ShowWindow(hwnd,0)
      style=u.GetWindowLongW(hwnd,-16)&0xffffffff
      style=(style&~(0x80000000|0x00c00000|0x00040000|0x00080000|0x00030000))|0x40000000|0x02000000|0x04000000
      u.SetWindowLongW(hwnd,-16,C.c_long(style).value)
      C.set_last_error(0);u.SetParent(hwnd,self.parent)
      if int(u.GetParent(hwnd)or 0)!=self.parent:raise OSError(C.get_last_error(),'Windows no pudo integrar Kaillera en GenZero.')
      kw._embedded[hwnd]=title;u.MoveWindow(hwnd,0,0,width,height,True);u.ShowWindow(hwnd,5)
      self.emit('embedded',title=title,hwnd=hwnd,parent=self.parent,width=width,height=height)
     elif self.last_size!=(width,height):u.MoveWindow(hwnd,0,0,width,height,True)
    self.last_size=(width,height)
  except Exception as error:self.emit('error',text=str(error))

def install(parent,pid,stop,emit):
 global _active
 _active=Embedded(parent,pid,stop,emit)
 thread=threading.Thread(target=_active.run,daemon=True);thread.start();return thread

def snapshot():return _active.snapshot()if _active else {'windows':[]}
