"""Presentation policy for this application's own game process only."""
import ctypes as C,time
from ctypes import wintypes as W
class Policy:
 def __init__(self,app):self.app=app;self.minimized=False;self.last=0;self.pid=None
 def poll(self):
  if time.monotonic()-self.last<.3:return
  self.last=time.monotonic();playing=self.app.is_playing()
  if playing:
   try:pid=self.app.game_pid()
   except (ValueError,OSError):return
   # Exclude any unrelated user window, even if its caption says Lua.
   u=C.WinDLL('user32');callback=C.WINFUNCTYPE(W.BOOL,W.HWND,W.LPARAM)
   u.GetWindowThreadProcessId.argtypes=[W.HWND,C.POINTER(W.DWORD)];u.GetWindowTextW.argtypes=[W.HWND,W.LPWSTR,C.c_int];u.ShowWindow.argtypes=[W.HWND,C.c_int];u.EnumWindows.argtypes=[callback,W.LPARAM]
   @callback
   def visit(hwnd,param):
    owner=W.DWORD();u.GetWindowThreadProcessId(hwnd,C.byref(owner))
    if owner.value==pid:
     title=C.create_unicode_buffer(512);u.GetWindowTextW(hwnd,title,512)
     if title.value.startswith(('Lua Script','Lua Console'))or title.value.lower().replace('\\','/').split('/')[-1]in('session.lua','spectator.lua','playback.lua','fc2_stream42.lua'):u.ShowWindow(hwnd,0)
    return True
   u.EnumWindows(visit,0)
   if pid!=self.pid:
    self.pid=pid
    if self.app.values['compact_windows'].get()=='1'and self.app.root.state()=='normal':self.app.root.iconify();self.minimized=True
  elif self.minimized:
   self.app.root.deiconify();self.minimized=False;self.pid=None
  else:self.pid=None
