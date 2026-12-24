"""One foreground game per native port installation, even across launchers."""
import ctypes as C
from ctypes import wintypes as W
import hashlib
from pathlib import Path

BUSY = 'Cerrá la partida del port que está abierta en Fightcade y volvé a intentarlo.'


def mutex_name(root):
    path = str(Path(root).resolve()).casefold()
    return 'Local\\UMK3PortGame-' + hashlib.sha256(path.encode('utf-8')).hexdigest()


def api():
    k = C.WinDLL('kernel32', use_last_error=True)
    k.CreateMutexW.argtypes = [C.c_void_p, W.BOOL, W.LPCWSTR]
    k.CreateMutexW.restype = W.HANDLE
    k.OpenMutexW.argtypes = [W.DWORD, W.BOOL, W.LPCWSTR]
    k.OpenMutexW.restype = W.HANDLE
    k.CloseHandle.argtypes = [W.HANDLE]
    k.CloseHandle.restype = W.BOOL
    return k


def busy(root):
    k = api()
    existing = k.OpenMutexW(0x100000, False, mutex_name(root))
    if existing:
        k.CloseHandle(existing)
        return True
    error = C.get_last_error()
    if error != 2:
        raise C.WinError(error)
    return False


class GameLease:
    def __init__(self, root):
        self.k = api()
        # The lifetime of the named object is the lease. Nobody waits on it.
        C.set_last_error(0)
        self.handle = self.k.CreateMutexW(None, False, mutex_name(root))
        error = C.get_last_error()
        if not self.handle:
            raise C.WinError(error)
        if error == 183:
            self.close()
            raise ValueError(BUSY)

    def __enter__(self):
        return self

    def __exit__(self, *_):
        self.close()

    def close(self):
        if self.handle:
            self.k.CloseHandle(self.handle)
            self.handle = None
