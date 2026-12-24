"""GenZero 70 coordinator hook for the dedicated native ranked client."""
from pathlib import Path
import json, os, subprocess, sys
from port_bridge_files import read, write

ROOT=Path(__file__).resolve().parent

class Session:
    def __init__(self,app):
        self.directory=app/"sessions/native"
        self.directory.mkdir(parents=True)
        self.proc=self.error=self.result=self.log=None

    def start(self,d,rom,*,fixture,scripted,hidden,bindings,continuity_id):
        local=d["mode"]=="fightcade-loopback-handoff"
        if local != (os.environ.get("GENZERO_QA_ISOLATED")=="1") or local!=scripted or local!=hidden or continuity_id:
            raise ValueError("La sesión no corresponde al entorno del desafío.")
        if d["ranked"] not in (0,2,3,5,10):
            raise ValueError("Elegí una casual o ranked FT2, FT3, FT5 o FT10 de UMK3 Genesis en ambos ports.")
        if not local and (fixture or d["frames"] is not None or d["mode"]!="fightcade-served"):
            raise ValueError("Se requiere una partida nueva desde Fightcade.")
        port=(ROOT/read(ROOT/"motor.json")["port"]).resolve(strict=True)
        if getattr(self,"gameplay_route","fightcade")=="lan":
            lane=getattr(self,"native_lane",None)
            if type(lane) is not int or not 1024<=lane<=65535:
                raise ValueError("La ruta local del desafío no está lista.")
            write(self.directory/"lan.json",{"loopback_port":lane})
        write(self.directory/"descriptor.json",d)
        self.log=(self.directory/"bridge.log").open("wb")
        self.proc=subprocess.Popen([str(port/"radmin/python32/python.exe"),"-B","-X","utf8",
                                    str(ROOT/"motor_ranked.py"),str(self.directory)],
                                    cwd=self.directory,stdout=self.log,stderr=subprocess.STDOUT,
                                    stdin=subprocess.DEVNULL,creationflags=subprocess.CREATE_NO_WINDOW)

    def poll(self):
        if self.proc.poll() is None:
            return
        self.log.close()
        if self.proc.returncode:
            lines=(self.directory/"bridge.log").read_text(encoding="utf-8",errors="replace").splitlines()
            self.error=lines[-1][:280] if lines else "Falló el arranque del port."
            write(ROOT/"fc2_data/STARTUP57.json",dict(stage="error",message=self.error))
            return
        self.result=read(self.directory/"resultado.json")
        self.proc=None

    def close(self):
        if self.proc and self.proc.poll() is None:
            self.proc.terminate()
            self.proc.wait(timeout=8)
        if self.log and not self.log.closed:
            self.log.close()
