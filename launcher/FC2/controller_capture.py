"""Read-only DirectInput5 capture, using GenZero's own device order/code format.
No keyboard emulation, remapping driver, vibration or Windows settings changes.
"""
import ctypes as C
import time,uuid
U=C.c_uint32;I=C.c_int32;P=C.c_void_p;HR=C.c_int32
class GUID(C.Structure):
 _fields_=[('bytes',C.c_ubyte*16)]
 @classmethod
 def make(cls,s):return cls.from_buffer_copy(uuid.UUID(s).bytes_le)
 def key(self):return str(uuid.UUID(bytes_le=bytes(self)))
class Instance(C.Structure):
 _fields_=[('size',U),('instance',GUID),('product',GUID),('type',U),('name',C.c_char*260),('product_name',C.c_char*260),('ff',GUID),('usage_page',C.c_uint16),('usage',C.c_uint16)]
class ObjectFormat(C.Structure):
 _fields_=[('guid',C.POINTER(GUID)),('offset',U),('type',U),('flags',U)]
class DataFormat(C.Structure):
 _fields_=[('size',U),('object_size',U),('flags',U),('data_size',U),('count',U),('objects',C.POINTER(ObjectFormat))]
class Range(C.Structure):
 _fields_=[('size',U),('header_size',U),('object',U),('how',U),('low',I),('high',I)]
class State(C.Structure):
 _fields_=[('axes',I*8),('pov',U*4),('buttons',C.c_ubyte*32)]
class ObjectInstance(C.Structure):
 _fields_=[('size',U),('guid',GUID),('offset',U),('type',U),('flags',U),('name',C.c_char*260)]

def com(ptr,index,result,args,*values):
 table=C.cast(ptr,C.POINTER(C.POINTER(P))).contents
 fn=C.WINFUNCTYPE(result,P,*args)(table[index]);return fn(ptr,*values)
def check(hr,what):
 if hr<0:raise OSError(f'{what}: DirectInput 0x{hr&0xffffffff:08X}')

def decode(index,state,axes=frozenset(range(8))):
 """Same thresholds, POV sectors and codes as native Check_Key_Pressed."""
 base=0x1000+index*256;out=[]
 for b in range(32):
  if state.buttons[b]&0x80:out.append(base+0x10+b)
 for p,angle in enumerate(state.pov):
  if angle==0xffffffff:continue
  tests=[angle>=29250 or angle<=6750,2250<=angle<=15750,11250<=angle<=24750,20250<=angle<=33750]
  for n,on in enumerate(tests,1):
   if on:out.append(base+0x80+p*16+n)
 # Exact Zero: X/Y +-500; Rx/Ry/Z use the unscaled 0..65535 thresholds.
 for n,axis,positive in [(1,1,False),(2,1,True),(3,0,False),(4,0,True),(5,3,False),(6,3,True),(7,4,False),(8,4,True),(9,2,False),(10,2,True)]:
  if axis not in axes:continue
  threshold=500 if axis<2 and positive else -500 if axis<2 else 0xbfff if positive else 0x3fff
  if state.axes[axis]>threshold if positive else state.axes[axis]<threshold:out.append(base+n)
 return out

class Device:
 def __init__(self,parent,info,index,hwnd):
  self.ptr=P();self.index=index;self.guid=info.instance.key();self.name=bytes(info.name).decode('mbcs',errors='replace');self.connected=False
  old=P();check(com(parent,3,HR,[C.POINTER(GUID),C.POINTER(P),P],C.byref(info.instance),C.byref(old),None),'CreateDevice')
  try:
   iid=GUID.make('5944e682-c92e-11cf-bfc7-444553540000')
   check(com(old,0,HR,[C.POINTER(GUID),C.POINTER(P)],C.byref(iid),C.byref(self.ptr)),'QueryInterface Device2A')
  finally:com(old,2,U,[])
  try:
   ids=['a36d02e0','a36d02e1','a36d02e2','a36d02f4','a36d02f5','a36d02e3','a36d02e4','a36d02e4']+['a36d02f2']*4+['a36d02f0']*32
   self.guids=[GUID.make(s+'-c9f3-11cf-bfc7-444553540000')for s in ids]
   self.objects=(ObjectFormat*44)()
   for n,g in enumerate(self.guids):self.objects[n]=ObjectFormat(C.pointer(g)if n<12 else None,n*4 if n<12 else 48+n-12,0x80000000|0x00ffff00|(3 if n<8 else 0x10 if n<12 else 0x0c),0x100 if n<8 else 0)
   self.format=DataFormat(C.sizeof(DataFormat),C.sizeof(ObjectFormat),1,C.sizeof(State),44,self.objects)
   check(com(self.ptr,11,HR,[C.POINTER(DataFormat)],C.byref(self.format)),'SetDataFormat')
   check(com(self.ptr,13,HR,[P,U],hwnd,0x0a),'SetCooperativeLevel background/nonexclusive')
   self.axes=set();cbtype=C.WINFUNCTYPE(I,C.POINTER(ObjectInstance),P)
   @cbtype
   def axis_info(obj,context):
    for n,g in enumerate(self.guids[:8]):
     if bytes(obj.contents.guid)==bytes(g):self.axes.add(n)
    return 1
   check(com(self.ptr,4,HR,[cbtype,P,U],axis_info,None,3),'EnumObjects axes')
   for n in range(2):
    r=Range(C.sizeof(Range),16,n*4,1,-1000,1000)
    com(self.ptr,6,HR,[P,C.POINTER(Range)],P(4),C.byref(r))
   com(self.ptr,7,HR,[])
  except Exception:self.close();raise
 def read(self):
  if not self.ptr:return None
  com(self.ptr,25,HR,[]);s=State();hr=com(self.ptr,9,HR,[U,P],C.sizeof(s),C.byref(s))
  if hr<0:
   com(self.ptr,7,HR,[]);com(self.ptr,25,HR,[]);hr=com(self.ptr,9,HR,[U,P],C.sizeof(s),C.byref(s))
  self.connected=hr>=0;return s if self.connected else None
 def close(self):
  if self.ptr:com(self.ptr,8,HR,[]);com(self.ptr,2,U,[]);self.ptr=P()

class Reader:
 def __init__(self,hwnd):
  self.hwnd=hwnd;self.devices=[];self.errors=[];self.ptr=P()
  self.dll=C.WinDLL('dinput.dll');k=C.WinDLL('kernel32');k.GetModuleHandleW.argtypes=[C.c_wchar_p];k.GetModuleHandleW.restype=P
  self.dll.DirectInputCreateA.argtypes=[P,U,C.POINTER(P),P];self.dll.DirectInputCreateA.restype=HR
  check(self.dll.DirectInputCreateA(k.GetModuleHandleW(None),0x0500,C.byref(self.ptr),None),'DirectInputCreateA v5')
  try:self.rescan()
  except Exception:self.close();raise
 def enumerate_attached(self):
  found=[]
  callback=C.WINFUNCTYPE(I,C.POINTER(Instance),P)
  @callback
  def collect(info,context):found.append(Instance.from_buffer_copy(info.contents));return 1
  check(com(self.ptr,4,HR,[U,callback,P,U],4,collect,None,1),'EnumDevices attached joysticks')
  return found[:8]
 def rescan(self,found=None):
  if found is None:found=self.enumerate_attached()
  for d in self.devices:d.close()
  self.devices=[];self.errors=[]
  self.attached=tuple(info.instance.key() for info in found)
  for info in found:
   try:self.devices.append(Device(self.ptr,info,len(self.devices),self.hwnd))
   except OSError as e:self.errors.append(str(e))
 def refresh(self):
  found=self.enumerate_attached()
  if tuple(info.instance.key() for info in found)==self.attached and all(d.connected for d in self.devices):return False
  self.rescan(found)
  return True
 def snapshot(self):
  pressed=set()
  for d in self.devices:
   s=d.read()
   if s:pressed.update(decode(d.index,s,d.axes))
  return pressed
 def description(self):
  return ' · '.join(f'Joystick {d.index+1}: {d.name}'+(' (desconectado)'if not d.connected else'')for d in self.devices)or'No hay un mando detectado. Conectalo o probá con el teclado.'
 def close(self):
  for d in self.devices:d.close()
  self.devices=[]
  if self.ptr:com(self.ptr,2,U,[]);self.ptr=P()

class Capture:
 """Wait for neutral, then accept one new press; opening clicks/stick drift excluded."""
 def __init__(self,held,now=None,timeout=120):self.armed=not bool(held);self.deadline=(time.monotonic()if now is None else now)+timeout
 def update(self,held,now=None):
  if(time.monotonic()if now is None else now)>=self.deadline:return 'timeout',None
  if not self.armed:
   if not held:self.armed=True
   return 'release',None
  if held:return 'captured',sorted(held)[0]
  return 'waiting',None
