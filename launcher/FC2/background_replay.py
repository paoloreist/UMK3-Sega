"""Run a background replay on a Windows desktop that is never activated."""
import ctypes as C
from ctypes import wintypes as W
import subprocess
import uuid


class Startup(C.Structure):
    _fields_ = [('size', W.DWORD), ('reserved', W.LPWSTR), ('desktop', W.LPWSTR),
                ('title', W.LPWSTR), ('x', W.DWORD), ('y', W.DWORD), ('width', W.DWORD),
                ('height', W.DWORD), ('cols', W.DWORD), ('rows', W.DWORD),
                ('attributes', W.DWORD), ('flags', W.DWORD), ('show', W.WORD),
                ('reserved_size', W.WORD), ('reserved_data', C.c_void_p),
                ('stdin', W.HANDLE), ('stdout', W.HANDLE), ('stderr', W.HANDLE)]


class ProcessInfo(C.Structure):
    _fields_ = [('process', W.HANDLE), ('thread', W.HANDLE),
                ('pid', W.DWORD), ('tid', W.DWORD)]


class BackgroundReplay:
    def __init__(self, command, directory, job):
        self._handle = None
        self.desktop = None
        self.name = 'GenZeroReplay-' + uuid.uuid4().hex
        self.user = C.WinDLL('user32', use_last_error=True)
        self.kernel = C.WinDLL('kernel32', use_last_error=True)
        self.user.CreateDesktopW.argtypes = [W.LPCWSTR, W.LPCWSTR, C.c_void_p, W.DWORD, W.DWORD, C.c_void_p]
        self.user.CreateDesktopW.restype = W.HANDLE
        self.user.CloseDesktop.argtypes = [W.HANDLE]
        self.kernel.CloseHandle.argtypes = [W.HANDLE]
        self.kernel.CreateProcessW.argtypes = [W.LPCWSTR, W.LPWSTR, C.c_void_p, C.c_void_p,
            W.BOOL, W.DWORD, C.c_void_p, W.LPCWSTR, C.POINTER(Startup), C.POINTER(ProcessInfo)]
        self.kernel.ResumeThread.argtypes = [W.HANDLE]
        self.kernel.ResumeThread.restype = W.DWORD
        self.kernel.TerminateProcess.argtypes = [W.HANDLE, W.UINT]
        self.kernel.WaitForSingleObject.argtypes = [W.HANDLE, W.DWORD]
        self.kernel.WaitForSingleObject.restype = W.DWORD
        self.kernel.GetExitCodeProcess.argtypes = [W.HANDLE, C.POINTER(W.DWORD)]
        # Read, create windows and menus, enumerate and write objects.
        self.desktop = self.user.CreateDesktopW(self.name, None, None, 0, 0xC7, None)
        if not self.desktop:
            raise C.WinError(C.get_last_error())
        startup = Startup(size=C.sizeof(Startup), desktop=self.name, flags=1, show=0)
        info = ProcessInfo()
        args = C.create_unicode_buffer(subprocess.list2cmdline(command))
        try:
            suspended = subprocess.CREATE_NO_WINDOW | 0x4
            if not self.kernel.CreateProcessW(command[0], args, None, None, False, suspended,
                                               None, str(directory), C.byref(startup), C.byref(info)):
                raise C.WinError(C.get_last_error())
            self._handle, self.pid = info.process, info.pid
            try:
                job.assign(self)
                if self.kernel.ResumeThread(info.thread) == 0xFFFFFFFF:
                    raise C.WinError(C.get_last_error())
            finally:
                self.kernel.CloseHandle(info.thread)
        except BaseException:
            if self._handle:
                self.kernel.TerminateProcess(self._handle, 1)
                self.kernel.WaitForSingleObject(self._handle, 5000)
            self.close()
            raise

    def poll(self):
        return self.wait(0, check_timeout=False)

    def wait(self, timeout, check_timeout=True):
        result = self.kernel.WaitForSingleObject(self._handle, int(timeout * 1000))
        if result == 0x102:
            if check_timeout:
                raise subprocess.TimeoutExpired('GenZero replay', timeout)
            return None
        code = W.DWORD()
        if result != 0 or not self.kernel.GetExitCodeProcess(self._handle, C.byref(code)):
            raise C.WinError(C.get_last_error())
        return code.value

    def close(self):
        if self._handle:
            self.kernel.CloseHandle(self._handle)
            self._handle = None
        if self.desktop:
            self.user.CloseDesktop(self.desktop)
            self.desktop = None
