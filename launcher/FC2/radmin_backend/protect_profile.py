"""Persist experimental server responses encrypted with the current user's DPAPI."""
from pathlib import Path
import ctypes as C
class Blob(C.Structure):
    _fields_=[('size',C.c_uint32),('data',C.c_void_p)]
def protect(path:Path,data:bytes):
    buf=C.create_string_buffer(data);src=Blob(len(data),C.cast(buf,C.c_void_p));out=Blob()
    crypt=C.WinDLL('crypt32',use_last_error=True)
    crypt.CryptProtectData.argtypes=[C.POINTER(Blob),C.c_wchar_p,C.c_void_p,C.c_void_p,C.c_void_p,C.c_uint32,C.POINTER(Blob)]
    crypt.CryptProtectData.restype=C.c_int
    kernel=C.WinDLL('kernel32');kernel.LocalFree.argtypes=[C.c_void_p];kernel.LocalFree.restype=C.c_void_p
    if not crypt.CryptProtectData(C.byref(src),'GenZero Radmin experimental profile',None,None,None,1,C.byref(out)):
        raise C.WinError(C.get_last_error())
    try:path.write_bytes(C.string_at(out.data,out.size))
    finally:kernel.LocalFree(out.data)

def unprotect(path:Path):
    raw=path.read_bytes();buf=C.create_string_buffer(raw)
    src=Blob(len(raw),C.cast(buf,C.c_void_p));out=Blob()
    crypt=C.WinDLL('crypt32',use_last_error=True)
    crypt.CryptUnprotectData.argtypes=[C.POINTER(Blob),C.c_void_p,C.c_void_p,C.c_void_p,C.c_void_p,C.c_uint32,C.POINTER(Blob)]
    crypt.CryptUnprotectData.restype=C.c_int
    kernel=C.WinDLL('kernel32');kernel.LocalFree.argtypes=[C.c_void_p];kernel.LocalFree.restype=C.c_void_p
    if not crypt.CryptUnprotectData(C.byref(src),None,None,None,None,1,C.byref(out)):
        raise C.WinError(C.get_last_error())
    try:return C.string_at(out.data,out.size)
    finally:kernel.LocalFree(out.data)
