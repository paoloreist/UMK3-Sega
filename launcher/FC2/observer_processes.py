"""Stop/focus only viewers spawned by this installation, including FC2 killemu."""
from pathlib import Path
import ctypes as C,json
from ctypes import wintypes as W
def matches(pid,exe):
 k=C.WinDLL('kernel32',use_last_error=True);k.OpenProcess.argtypes=[W.DWORD,W.BOOL,W.DWORD];k.OpenProcess.restype=W.HANDLE;k.QueryFullProcessImageNameW.argtypes=[W.HANDLE,W.DWORD,W.LPWSTR,C.POINTER(W.DWORD)];k.CloseHandle.argtypes=[W.HANDLE]
 h=k.OpenProcess(0x1000,False,pid)
 if not h:return False
 try:
  text=C.create_unicode_buffer(32768);size=W.DWORD(len(text))
  return bool(k.QueryFullProcessImageNameW(h,0,text,C.byref(size))and Path(text.value).resolve()==Path(exe).resolve())
 finally:k.CloseHandle(h)
def active(root):
 root=Path(root).resolve();found=[]
 for p in(root/'fc2_data').glob('observer_active_*.json'):
  try:
   data=json.loads(p.read_text());directory=Path(data['directory']).resolve();pid=data['pid']
   if type(pid)is not int or pid<=0 or not directory.is_relative_to(root/'sessions')or not directory.name.startswith('observer_fc2_'):continue
   if matches(pid,directory/'gens/Gens15MHZero.exe'):found.append((pid,directory))
  except (OSError,ValueError,KeyError,TypeError):continue
 return found
def stop(root):
 found=active(root)
 for _,directory in found:(directory/'STOP.txt').write_text('Fightcade requested closing its viewer')
 return len(found)

def terminate_owned(pid, exe):
    """Stop a known worker by its full executable path on one Windows handle."""
    kernel = C.WinDLL('kernel32', use_last_error=True)
    kernel.OpenProcess.argtypes = [W.DWORD, W.BOOL, W.DWORD]
    kernel.OpenProcess.restype = W.HANDLE
    kernel.QueryFullProcessImageNameW.argtypes = [W.HANDLE, W.DWORD, W.LPWSTR, C.POINTER(W.DWORD)]
    kernel.TerminateProcess.argtypes = [W.HANDLE, W.UINT]
    kernel.WaitForSingleObject.argtypes = [W.HANDLE, W.DWORD]
    kernel.WaitForSingleObject.restype = W.DWORD
    kernel.CloseHandle.argtypes = [W.HANDLE]
    process = kernel.OpenProcess(0x101001, False, pid)
    if not process:
        if C.get_last_error() == 87:
            return False
        raise C.WinError(C.get_last_error())
    try:
        path = C.create_unicode_buffer(32768)
        size = W.DWORD(len(path))
        if not kernel.QueryFullProcessImageNameW(process, 0, path, C.byref(size)):
            if kernel.WaitForSingleObject(process, 0) == 0:
                return False
            raise C.WinError(C.get_last_error())
        if Path(path.value).resolve() != Path(exe).resolve():
            return False
        if kernel.WaitForSingleObject(process, 0) == 0:
            return False
        if not kernel.TerminateProcess(process, 1) and kernel.WaitForSingleObject(process, 0) != 0:
            raise C.WinError(C.get_last_error())
        if kernel.WaitForSingleObject(process, 2000) != 0:
            raise TimeoutError('GenZero todavía está cerrando.')
        return True
    finally:
        kernel.CloseHandle(process)
