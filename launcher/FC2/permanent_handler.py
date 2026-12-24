"""Private client. Never change the system association or launch another engine for UMK3."""
from pathlib import Path
import ctypes as C
from hashlib import sha256
import json
import subprocess
import sys
import uuid
from urllib.parse import urlsplit, unquote

ROOT = Path(__file__).resolve().parent
sys.path.insert(0, str(ROOT))
from protocol_route import parse, local_kind
from game_lease import GameLease, busy, BUSY
from local_dispatch37 import original, start, ROM
from port_bridge_files import write

WORK = ROOT / "fc2_data"
GAME_COMMANDS = frozenset({"play", "training", "served", "stream"})

def ours(uri):
    if not isinstance(uri, str) or len(uri) > 8192 or any(ord(c) < 32 for c in uri):
        raise ValueError("Orden inválida.")
    link = urlsplit(uri)
    if link.scheme != "fcade":
        raise ValueError("Protocolo inválido.")
    parts = link.path.split("/")
    return (link.netloc.lower() in GAME_COMMANDS and len(parts) >= 3
            and unquote(parts[1]).lower() == "fbneo" and unquote(parts[2]).lower() == "md_umk3u")

def canonical_game_uri(uri):
    link = urlsplit(uri)
    parts = link.path.split("/")
    parts[1:3] = ["fbneo", "md_umk3u"]
    return link._replace(netloc=link.netloc.lower(),path="/".join(parts)).geturl()

def status(stage, message):
    try:
        WORK.mkdir(exist_ok=True)
        write(WORK/"STARTUP57.json", dict(stage=stage, message=message))
    except OSError:
        pass

def note(**values):
    write(WORK/"LAST_ROUTE.json", dict(engine="UMK3Prototype.exe", FBNeo_fallback=False, **values))

def local(kind):
    # One game per port installation. A separate emulator has its own lock and profile.
    with GameLease(ROOT):
        proc = start(original())
        try:
            note(mode=kind, route="local", pid=proc.pid, training_tools_ported=False)
            status("playing", "Test Game · Port nativo local" if kind == "play" else
                   "Práctica local del port. Sin herramientas de entrenamiento de Fightcade.")
            result = proc.wait()
        finally:
            if proc.poll() is None:
                proc.terminate()
                proc.wait(timeout=8)
        if result:
            raise RuntimeError("El juego local se cerró con código "+str(result)+".")
        status("finished", "Terminó la partida local del port.")
    return 0

def served(uri):
    if busy(ROOT):
        raise ValueError(BUSY)
    rom = original()
    if not rom.is_file() or sha256(rom.read_bytes()).hexdigest() != ROM:
        raise ValueError("No se encontró la ROM de UMK3 USA del port. Revisá la instalación.")
    ticket = WORK / ("launch_" + uuid.uuid4().hex + ".private.txt")
    ticket.write_text(uri, encoding="utf-8")
    status("opening", "Fightcade entregó el desafío. Abriendo el port…")
    try:
        proc = subprocess.Popen([sys.executable, "-B", "-X", "utf8", str(ROOT/"served_dispatch37.py"), str(ticket)],
                                cwd=ROOT, stdout=subprocess.DEVNULL, stderr=subprocess.DEVNULL,
                                creationflags=subprocess.CREATE_NO_WINDOW)
        try:
            note(mode="served", route="red_fc", dispatcher_PID=proc.pid)
        except OSError:
            pass
        code = proc.wait()
    finally:
        ticket.unlink(missing_ok=True)
    if code:
        try:
            previous = json.loads((WORK/"STARTUP57.json").read_bytes())
        except (OSError, ValueError):
            previous = {}
        message = previous.get("message") if previous.get("stage") == "error" else None
        if not message:
            message = "No se pudo iniciar el desafío. Revisá el registro "+ticket.with_suffix(".result.json").name
        # Propagate it to the existing top-level dialog. The launcher may be behind Fightcade.
        raise RuntimeError(str(message)[:320])
    return code

def main(uri):
    link = urlsplit(uri)
    if link.scheme == 'fcade' and link.netloc.lower() in ("autoupdate", "killemu"):
        # A generic close message has no match or owner. Never close an external client.
        return 0
    if not ours(uri):
        if link.netloc.lower() in GAME_COMMANDS and "md_umk3u" in unquote(link.path).lower():
            raise ValueError("Canal incorrecto. Elegí UMK3 USA de Mega Drive.")
        # Non-UMK3 vendor commands stay inside Fightcade's own directory.
        exe = ROOT / "Fightcade/emulator/fcade-original.exe"
        if sha256(exe.read_bytes()).hexdigest() != "83cd1639904e75fc3e9fc869e89481b352c80d1cfc85ea542e453bdc3c8ea219":
            raise ValueError("Revisá el cliente de Fightcade instalado con el port.")
        return subprocess.call([str(exe),uri],cwd=exe.parent,stdout=subprocess.DEVNULL,
                               stderr=subprocess.DEVNULL,creationflags=subprocess.CREATE_NO_WINDOW)
    uri = parse(canonical_game_uri(uri))
    WORK.mkdir(exist_ok=True)
    kind = local_kind(uri)
    if kind:
        return local(kind)
    if urlsplit(uri).netloc == "stream":
        raise ValueError("El port todavía no tiene visor nativo de espectadores de Fightcade.")
    return served(uri)

if __name__ == "__main__":
    try:
        sys.exit(main(sys.argv[1]))
    except Exception as exc:
        message = str(exc) if isinstance(exc, (ValueError, RuntimeError)) else "No se pudo iniciar el port. Revisá la instalación."
        status("error", message)
        if "--qa" not in sys.argv[2:]:
            C.windll.user32.MessageBoxW(None, message, "UMK3 · Port nativo", 0x10)
        sys.exit(1)

