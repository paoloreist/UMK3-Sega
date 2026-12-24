"""One visible frontend per installation; reopening brings it to the front."""
from pathlib import Path
import ctypes,hashlib,time

def acquire(root):
 from ctypes import wintypes as W
 k=ctypes.WinDLL('kernel32',use_last_error=True);k.CreateMutexW.argtypes=[ctypes.c_void_p,W.BOOL,W.LPCWSTR];k.CreateMutexW.restype=W.HANDLE
 name='Local\\GenZero48-'+hashlib.sha256(str(Path(root).resolve()).casefold().encode()).hexdigest()
 handle=k.CreateMutexW(None,False,name)
 if not handle:raise ctypes.WinError(ctypes.get_last_error())
 if ctypes.get_last_error()==183:
  p=Path(root)/'local/RETURN_REQUEST.txt';p.parent.mkdir(exist_ok=True);p.write_text(str(time.time_ns()));k.CloseHandle.argtypes=[W.HANDLE];k.CloseHandle(handle);return None
 return handle
