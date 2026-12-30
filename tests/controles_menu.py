"""Integration test of the shipped launch command and its message loop.
An isolated noninteractive desktop is used exclusively by this fixture.
Never switches desktops and never sends system keyboard or mouse input.
"""
import sys, ctypes as ct, os,subprocess
from ctypes import wintypes as wt
from pathlib import Path
from time import monotonic,sleep
from unittest.mock import patch
import psutil,shutil,json,uuid,hashlib
from PIL import Image
if len(sys.argv)!=3:raise SystemExit('Uso: python -B controles_menu.py <port> <carpeta_de_prueba_nueva>')
port=Path(sys.argv[1]).resolve()
root=Path(sys.argv[2]).resolve()
root.mkdir(parents=True,exist_ok=False)
final=root/'final'
(final/'qa').mkdir(parents=True)
tmp=root/'qa/ventana'
tmp.mkdir(parents=True)
assert os.environ['SDL_AUDIODRIVER']=='dummy' and os.environ['SDL_VIDEODRIVER']=='dummy'
for n in ('UMK3Controls.exe','SDL2.dll','settings.ini'):shutil.copyfile(port/n,tmp/n)
ini=tmp/'settings.ini'
tracking=[]
U=ct.WinDLL('user32',use_last_error=True);K=ct.WinDLL('kernel32',use_last_error=True);G=ct.WinDLL('gdi32',use_last_error=True)
V=ct.c_void_p;D=wt.DWORD;P=ct.c_wchar_p;I=ct.c_int;L=ct.c_ssize_t
def fn(d,name,ret,*params):
 f=getattr(d,name);f.argtypes=params;f.restype=ret;return f
def good(v):
 if not v:raise ct.WinError(ct.get_last_error())
 return v
def until(cb,limit=10):
 start=monotonic()
 while monotonic()-start<limit:
  r=cb()
  if r:return r
  sleep(.025)
 raise TimeoutError(str(cb))
class SI(ct.Structure):
 _fields_=[('cb',D),('res',P),('desktop',P),('title',P)]+[(n,D)for n in 'x y sx sy cx cy fill flags'.split()]+[('show',wt.WORD),('bytes',wt.WORD),('lp',V),('stdin',V),('stdout',V),('stderr',V)]
class PI(ct.Structure):
 _fields_=[('process',V),('thread',V),('pid',D),('tid',D)]
deskname='UMK3_Controls_QA_'+uuid.uuid4().hex
desk=good(fn(U,'CreateDesktopW',V,P,V,V,D,D,V)(deskname,None,None,0,0x01ff,None))
assert fn(U,'SetThreadDesktop',I,V)(desk),ct.get_last_error()
create=fn(K,'CreateProcessW',I,P,P,V,V,I,D,V,P,V,V)
close=fn(K,'CloseHandle',I,V)
find=fn(U,'FindWindowW',V,P,P)
pid=fn(U,'GetWindowThreadProcessId',D,V,V)
child=fn(U,'GetDlgItem',V,V,I)
msg=fn(U,'SendMessageW',L,V,D,L,L)
post=fn(U,'PostMessageW',I,V,D,L,L)
alive=fn(U,'IsWindow',I,V)
enabled=fn(U,'IsWindowEnabled',I,V)
def snapshot(hwnd,name):
 rect=wt.RECT()
 good(fn(U,'GetClientRect',I,V,V)(hwnd,ct.byref(rect)))
 w=rect.right;h=rect.bottom
 real=good(fn(U,'GetDC',V,V)(hwnd));dc=good(fn(G,'CreateCompatibleDC',V,V)(real))
 bitmap=good(fn(G,'CreateCompatibleBitmap',V,V,I,I)(real,w,h))
 select=fn(G,'SelectObject',V,V,V)
 prev=select(dc,bitmap)
 try:
  good(fn(U,'PrintWindow',I,V,V,D)(hwnd,dc,1))
  select(dc,prev)
  info=(D*12)();info[0]=40;info[1]=w;info[2]=-h;info[3]=1+32*65536
  buf=ct.create_string_buffer(w*h*4)
  good(fn(G,'GetDIBits',I,V,V,D,D,V,V,D)(dc,bitmap,0,h,buf,ct.byref(info),0))
  Image.frombytes('RGB',(w,h),buf.raw,'raw','BGRX').save(final/(name+'.png'))
 finally:
  fn(G,'DeleteObject',I,V)(bitmap);fn(G,'DeleteDC',I,V)(dc);fn(U,'ReleaseDC',I,V,V)(hwnd,real)
class Helper:
 def __init__(self,args,cwd,creationflags):
  assert Path(cwd)==tmp and Path(args[0])==tmp/'UMK3Controls.exe' and creationflags==subprocess.CREATE_NO_WINDOW
  self.si=SI();self.si.cb=ct.sizeof(SI);self.si.desktop=deskname
  self.pi=PI();cmd=ct.create_unicode_buffer(subprocess.list2cmdline(args))
  good(create(str(args[0]),cmd,None,None,0,creationflags,None,str(tmp),ct.byref(self.si),ct.byref(self.pi)))
  close(self.pi.thread)
  self.pid=self.pi.pid;self.rc=None;self.hwnd=None
  pp=psutil.Process(self.pid);self.ident=dict(pid=self.pid,exe=pp.exe(),start=pp.create_time(),mode=args[1])
  tracking.append(self);print('start',self.ident,flush=True)
 def window(self):
  self.hwnd=until(lambda:find('UMK3Controls',None))
  q=D();pid(self.hwnd,ct.byref(q))
  assert q.value==self.pid
  until(lambda:child(self.hwnd,113))
  return self
 def poll(self):
  if self.rc is None:
   if fn(K,'WaitForSingleObject',D,V,D)(self.pi.process,0):return None
   z=D();good(fn(K,'GetExitCodeProcess',I,V,V)(self.pi.process,ct.byref(z)))
   self.rc=z.value;close(self.pi.process);self.ident.update(code=self.rc)
  return self.rc
 def btn(self,id):
  hwnd=good(child(self.hwnd,id));assert enabled(hwnd),id
  msg(hwnd,0xf5,0,0)
 def key(self,v,repeat=False,up=True):
  good(post(self.hwnd,0x100,v,(1<<30 if repeat else 0)|1))
  if up:good(post(self.hwnd,0x101,v,0xc0000001))
  sleep(.045)
 def text(self,id):
  out=ct.create_unicode_buffer(200);msg(good(child(self.hwnd,id)),13,200,ct.addressof(out));return out.value
 def stop(self):
  if self.poll()!=None:return
  if self.hwnd and alive(self.hwnd):post(self.hwnd,16,0,0)
  try:until(lambda:self.poll()!=None,4)
  except TimeoutError:
   p=psutil.Process(self.pid)
   if p.exe()==self.ident['exe'] and p.create_time()==self.ident['start']:
    self.ident['forced']=True;p.terminate();p.wait(8);self.poll()
def test():
 sys.path.insert(0,str(port))
 import tkinter as tk
 import lanzador as app
 root=tk.Tk();root.withdraw()
 try:
  ui=app.Launcher(root,validating=True)
  root.update_idletasks()
  assert ui.pad_button.grid_info()['row']==7 and ui.pad_button.grid_info()['column']!=ui.history_button.grid_info()['column']
  assert app.net.ROOT==port
  with patch.object(app.net,'ROOT',tmp),patch.object(app.subprocess,'Popen',Helper):
   def home():
    root.update();return ui.active_mode is None
   def begin():
    ui.pad_button.invoke();assert ui.active_mode=='controls' and ui.local.instate(['disabled'])
    ui.open_controls()
    assert len([e for e in tracking if e.poll()==None])==1
    return tracking[-1].window()
   first=begin();sleep(.18)
   print('fields',first.text(10),first.text(11),first.text(12),first.text(13),flush=True)
   assert 'P1' in first.text(10) and '6 botones' in first.text(12)
   snapshot(first.hwnd,'editor')
   first.btn(5);until(lambda:'ahora' in first.text(100))
   for i,v in enumerate('WSAD'):
    first.key(ord(v));until(lambda:'ahora' in first.text(101+i))
   snapshot(first.hwnd,'paso')
   for i,v in enumerate('JKLQERUZM'):
    first.key(ord(v));until(lambda:'ahora' in first.text(105+i))
   first.key(13,up=False);first.key(13,True,True)
   assert first.poll()==None and enabled(child(first.hwnd,1)) and 'Enter' in first.text(113)
   first.btn(1);until(home)
   assert first.poll()==23 and 'guardados' in ui.status.get() and ui.local.instate(['!disabled'])
   saved=ini.read_bytes()
   second=begin()
   assert 'Tecla  W' in second.text(100) and 'Tecla  J' in second.text(104) and 'Enter' in second.text(113)
   second.btn(104);second.key(ord('Y'));assert 'Tecla  Y' in second.text(104)
   second.btn(2);until(home);assert second.poll()==0 and ini.read_bytes()==saved
   third=Helper([str(tmp/'UMK3Controls.exe'),'--online-settings',str(ini)],tmp,subprocess.CREATE_NO_WINDOW).window()
   assert not enabled(child(third.hwnd,12)) and not enabled(child(third.hwnd,14))
   third.btn(104);third.key(ord('O'));assert 'Tecla  O' in third.text(104)
   third.btn(1);until(lambda:third.poll()!=None)
   assert third.poll()==23 and ini.read_bytes()!=saved
   last=begin()
   assert 'Tecla  O' in last.text(104)
   last.btn(2);until(home)
   assert last.poll()==0
  with patch.object(app.subprocess,'Popen',side_effect=FileNotFoundError('QA')):
   ui.pad_button.invoke()
   assert ui.active_mode==None and 'No se pudo abrir' in ui.status.get()
  print('OK menu, guia, repeticion, guardado, reapertura, descarte, online, archivo ausente',flush=True)
 finally:root.destroy()
try:test()
finally:
 for item in tracking:item.stop()
 (final/'qa/ventanas.json').write_text(json.dumps([item.ident for item in tracking],indent=2),'utf8')
