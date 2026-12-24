"""Windows job containing only this frontend's launcher and descendants."""
import ctypes,struct
class OwnedJob:
 def __init__(self):
  self.k=ctypes.WinDLL('kernel32',use_last_error=True)
  self.k.CreateJobObjectW.argtypes=[ctypes.c_void_p,ctypes.c_wchar_p];self.k.CreateJobObjectW.restype=ctypes.c_void_p
  self.k.SetInformationJobObject.argtypes=[ctypes.c_void_p,ctypes.c_int,ctypes.c_void_p,ctypes.c_uint]
  self.k.AssignProcessToJobObject.argtypes=[ctypes.c_void_p,ctypes.c_void_p];self.k.CloseHandle.argtypes=[ctypes.c_void_p]
  self.handle=self.k.CreateJobObjectW(None,None)
  if not self.handle:raise ctypes.WinError(ctypes.get_last_error())
  info=ctypes.create_string_buffer(144 if ctypes.sizeof(ctypes.c_void_p)==8 else 112)
  struct.pack_into('<I',info,16,0x2000) # JOB_OBJECT_LIMIT_KILL_ON_JOB_CLOSE
  if not self.k.SetInformationJobObject(self.handle,9,info,len(info)):
   e=ctypes.get_last_error();self.close();raise ctypes.WinError(e)
 def assign(self,proc):
  if not self.k.AssignProcessToJobObject(self.handle,int(proc._handle)):raise ctypes.WinError(ctypes.get_last_error())
 def close(self):
  if self.handle:self.k.CloseHandle(self.handle);self.handle=None
