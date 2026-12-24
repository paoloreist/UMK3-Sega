"""Start the private Electron profile. No system URL registration."""
from pathlib import Path
import ctypes
import json
import subprocess
import sys
from hashlib import sha256

HERE = Path(__file__).resolve().parent

def launch():
    manifest=json.loads((HERE/"MANIFEST.json").read_bytes())
    electron=HERE/"Fightcade/fc2-electron/fc2-electron.exe"
    for name in ("Fightcade/fc2-electron/fc2-electron.exe",
                 "Fightcade/fc2-electron/resources/app/lib/main.js",
                 "Fightcade/fc2-electron/resources/app/lib/port-route.js",
                 "Fightcade/fc2-electron/resources/app/nativefier.json",
                 "permanent_handler.py","local_dispatch37.py"):
        if sha256((HERE/name).read_bytes()).hexdigest()!=manifest[name]:
            raise ValueError("El cliente de Fightcade cambió. Reinstalá el port.")
    return subprocess.Popen([str(electron)],cwd=electron.parent,creationflags=subprocess.CREATE_NO_WINDOW)

if __name__=="__main__":
    if len(sys.argv)!=1:
        sys.exit(2)
    try:
        launch()
    except Exception as e:
        ctypes.windll.user32.MessageBoxW(None,str(e),"UMK3 · Fightcade",0x10)
        sys.exit(1)

