"""Room setup for the Windows UMK3 rollback port."""
from contextlib import contextmanager
from hashlib import sha1, sha256
from pathlib import Path
from queue import Empty, Queue
import base64
import ipaddress
import json
import msvcrt
import os
import re
import secrets
import shutil
import socket
import subprocess
import tempfile
import threading
import time
from formato_partida import FREE_PLAY
import ajuste_red as adaptive
import registro_online as records

ROOT = Path(__file__).resolve().parent
INSTALLED = ROOT
RADMIN = INSTALLED / "radmin"
ROM_SHA = "bf2da4a7ae7aa428b0b316581f65b280dc3ba356"
VERSION = "umk3-port-room-1"
DEFAULT_NETWORK = "Genszero"
NO_WINDOW = subprocess.CREATE_NO_WINDOW
ROOM_TIMEOUT = 150
MAX_MESSAGE = 2048
ADAPTER_SCRIPT = """
[Console]::OutputEncoding = [Text.UTF8Encoding]::new($false)
$ErrorActionPreference = 'Stop'
$rows = foreach ($item in Get-NetAdapter | Where-Object Status -eq 'Up') {
    $id = $item.InterfaceIndex
    foreach ($ip in Get-NetIPAddress -InterfaceIndex $id -AddressFamily IPv4 -ErrorAction SilentlyContinue |
             Where-Object AddressState -eq 'Preferred') {
        [pscustomobject]@{Name=$item.Name; Description=$item.InterfaceDescription; Address=$ip.IPAddress}
    }
}
ConvertTo-Json -InputObject @($rows) -Compress
"""

def get_ipv4(raw):
    if not isinstance(raw, str):
        raise ValueError("La sala no contiene una dirección IPv4 válida.")
    return str(ipaddress.IPv4Address(raw))

def adapters():
    win = Path(os.environ["WINDIR"]) / "System32/WindowsPowerShell/v1.0/powershell.exe"
    raw = subprocess.check_output([str(win), "-NoProfile", "-NonInteractive", "-Command", ADAPTER_SCRIPT],
                                  creationflags=NO_WINDOW, timeout=15, stderr=subprocess.DEVNULL)
    rows = json.loads(raw.decode("utf-8-sig"))
    return classify_adapters(rows)

def classify_adapters(rows):
    addresses = [("Esta PC", "127.0.0.1")]
    for row in rows:
        try:
            addr = ipaddress.IPv4Address(row["Address"])
        except (ValueError, KeyError):
            continue
        if addr.is_link_local or addr.is_loopback or addr.is_unspecified:
            continue
        label = row["Name"]
        device = (label + " " + row["Description"]).casefold()
        if not any(term in device for term in ("radmin", "famatech", "hamachi")):
            addresses.append((label, str(addr)))
    return addresses

def encode(prefix, payload):
    text = json.dumps(payload, separators=(",", ":")).encode("ascii")
    return prefix + base64.urlsafe_b64encode(text).decode().rstrip("=")

def decode(prefix, text):
    if not text.startswith(prefix) or len(text) > 2048:
        raise ValueError("El código de sala es inválido.")
    body = text[len(prefix):]
    try:
        result = json.loads(base64.b64decode(body + "=" * (-len(body) % 4), altchars=b"-_", validate=True))
    except (ValueError, UnicodeError):
        raise ValueError("El código de sala es inválido.") from None
    if not isinstance(result, dict):
        raise ValueError("El código de sala es inválido.")
    return result

def room_code(text):
    data = decode("UMK3-", text.strip())
    mode = data.get("via")
    token = data.get("token")
    if not isinstance(token, str) or not re.fullmatch("[0-9a-f]{32}", token):
        raise ValueError("El código de sala es inválido.")
    if mode == "directa" and set(data) == {"via","token","ip","port"}:
        get_ipv4(data["ip"])
        port(data["port"])
        return data
    if mode in ("kaillera","kaillera_p2p"):
        from kaillera_link import valid_invite
        if valid_invite(data):
            return data
    radmin_fields = {"via","token","network","host"}
    if mode == "radmin" and set(data) in (radmin_fields, radmin_fields | {"name"}):
        name = data.get("name", DEFAULT_NETWORK)
        from radmin.network_store import validate_name
        validate_name(name)
        if (isinstance(data["network"], str) and re.fullmatch("[0-9a-f]{32}", data["network"])
                and type(data["host"]) is int and 0 < data["host"] < 1 << 64):
            return data
    raise ValueError("El código de sala es inválido.")

def port(value):
    if type(value) is not int or not 1024 <= value <= 65535:
        raise ValueError("El puerto debe estar entre 1024 y 65535.")
    return value

def find_rom():
    ini = ROOT / "assets.ini"
    paths = sorted(ROOT.glob("*.bin"))
    if ini.is_file():
        text = ini.read_bytes()
        text = text.decode("utf-16" if text.startswith((b"\xff\xfe", b"\xfe\xff")) else "utf-8-sig")
        match = re.search(r"^\s*ROM\s*=\s*(.+?)\s*$", text, re.M | re.I)
        if match:
            paths.insert(0, ROOT / match[1].strip('"'))
    return next((file for file in paths if valid_rom(file)), None)

def valid_rom(file):
    return file.is_file() and file.stat().st_size == 0x400000 and sha1(file.read_bytes()).hexdigest() == ROM_SHA

def bundled_network():
    try:
        from radmin.default_network import config
    except ImportError:
        raise RuntimeError("Falta el conector de Radmin del port. Abrí el lanzador desde su carpeta completa.") from None
    network = config()
    if network["name"] != DEFAULT_NETWORK:
        raise RuntimeError("La configuración de la red Genszero no coincide.")
    return network

def saved_network_names(owner):
    from radmin import network_store
    return [row["name"] for row in network_store.load(owner)]

def save_network(owner, name, password):
    from radmin import network_store
    name = network_store.validate_name(name.strip())
    if name.casefold() == DEFAULT_NETWORK.casefold():
        raise ValueError("Genszero ya viene configurada con el acceso predeterminado.")
    with profile_lock(owner, "redes.lock"):
        network_store.save(owner, {"name":name, "password":password})
    return name

def saved_network(owner, name):
    if name == DEFAULT_NETWORK:
        return bundled_network()
    from radmin import network_store
    for row in network_store.load(owner):
        if row["name"] == name:
            return {"name":name, "password":row["password"], "create":False}
    raise ValueError(f"Guardá la red «{name}» con su contraseña para usarla.")

def check_cancelled(cancel):
    if cancel.is_set():
        raise InterruptedError("Conexión cancelada.")

def send_message(sock, data):
    content = json.dumps(data, separators=(",", ":")).encode()
    if len(content) >= MAX_MESSAGE:
        raise ValueError("El mensaje de sala es demasiado grande.")
    sock.sendall(content + b"\n")

def receive_message(sock):
    reply = bytearray()
    while b"\n" not in reply and len(reply) < MAX_MESSAGE:
        block = sock.recv(MAX_MESSAGE - len(reply))
        if not block:
            raise ConnectionError("El otro jugador salió de la sala.")
        reply.extend(block)
    try:
        return json.loads(reply.split(b"\n", 1)[0])
    except ValueError:
        raise ValueError("El otro jugador envió datos de sala inválidos.") from None

def negotiate(sock, host, token, engine, udp_port):
    sock.settimeout(15)
    sent = {"protocol": VERSION, "rom": ROM_SHA, "build": engine, "udp": udp_port}
    if records.local_name():
        sent["display"]=records.local_name()
    if host:
        reply = receive_message(sock)
        if not isinstance(reply, dict) or not secrets.compare_digest(str(reply.get("token")).encode(), token.encode()):
            raise ValueError("El código de sala no coincide.")
    else:
        send_message(sock, dict(sent, token=token))
        reply = receive_message(sock)
    if not isinstance(reply, dict) or any(reply.get(k) != value for k,value in sent.items() if k not in ("udp","display")):
        raise ValueError("La ROM o la compilación del rival no coincide.")
    peer_port = port(reply.get("udp"))
    records.peer_name(reply.get("display"))
    if host:
        send_message(sock, sent)
    return peer_port

def bind_udp(ip):
    with socket.socket(socket.AF_INET, socket.SOCK_DGRAM) as sock:
        sock.bind((ip, 0))
        return sock.getsockname()[1]

@contextmanager
def direct_room(host, local_ip, invite, notify, cancel):
    local_ip = get_ipv4(local_ip)
    if not host:
        check_cancelled(cancel)
        with socket.create_connection((invite["ip"], invite["port"]), timeout=12,
                                      source_address=(local_ip, 0)) as sock:
            yield sock, invite["token"]
        return
    with socket.socket(socket.AF_INET, socket.SOCK_STREAM) as listener:
        listener.bind((local_ip, 0))
        listener.listen(1)
        listener.settimeout(.35)
        token = secrets.token_hex(16)
        notify("code", encode("UMK3-", {"via":"directa","ip":local_ip,"port":listener.getsockname()[1],"token":token}))
        end = time.monotonic() + ROOM_TIMEOUT
        while time.monotonic() < end:
            check_cancelled(cancel)
            try:
                sock, _ = listener.accept()
            except socket.timeout:
                continue
            with sock:
                yield sock, token
            return
        raise TimeoutError("Se agotó el tiempo de espera de la sala.")

def bridge_message(own_root, host, invite, network_name=DEFAULT_NETWORK):
    name = network_name if host else invite.get("name", DEFAULT_NETWORK)
    network = saved_network(own_root, name)
    config = {"role":1 if host else 2,"profile":str(own_root/"radmin_identity.dpapi")}
    if host:
        config["network_config"] = network
    else:
        stored = {"name":name, "password":network["password"],
                  "network_uuid_hex":invite["network"], "host_node":invite["host"]}
        config["invite"] = encode("GZ21-",stored)
    return config

def public_radmin_code(data):
    payload = {"via":"radmin", "token":secrets.token_hex(16),
               "network":data["network_uuid_hex"], "host":data["host_node"]}
    if data["name"] != DEFAULT_NETWORK:
        payload["name"] = data["name"]
    return encode("UMK3-",payload), payload["token"]

@contextmanager
def profile_lock(own_root, filename="radmin.lock"):
    own_root.mkdir(parents=True,exist_ok=True)
    with (own_root/filename).open("a+b") as handle:
        handle.seek(0)
        try:
            msvcrt.locking(handle.fileno(), msvcrt.LK_NBLCK, 1)
        except OSError:
            message = "Ya hay una sesión de Radmin abierta en el port." if filename == "radmin.lock" else "Otro lanzador está guardando las redes."
            raise RuntimeError(message) from None
        try:
            yield
        finally:
            handle.seek(0)
            msvcrt.locking(handle.fileno(), msvcrt.LK_UNLCK, 1)

class Worker:
    def __init__(self, cmd, cwd, config):
        env = {k:v for k,v in os.environ.items()
               if not k.startswith(("GENZERO_", "UMK3_", "RNET_", "GENESIS_", "PYTHON"))}
        self.proc = subprocess.Popen([str(x) for x in cmd], cwd=cwd, env=env, text=True, encoding="utf-8",
                                     stdin=subprocess.PIPE, stdout=subprocess.PIPE, stderr=subprocess.DEVNULL,
                                     creationflags=NO_WINDOW)
        self.events = Queue()
        self.reader = threading.Thread(target=self._read, daemon=True)
        self.reader.start()
        try:
            self.send(config)
        except BaseException:
            self.close()
            raise

    def _read(self):
        try:
            for line in self.proc.stdout:
                self.events.put(json.loads(line))
        except (ValueError, OSError):
            pass
        finally:
            self.events.put({"type": "exit"})

    def send(self, item):
        self.proc.stdin.write(json.dumps(item, ensure_ascii=True) + "\n")
        self.proc.stdin.flush()

    def event(self, cancel, deadline):
        while time.monotonic() < deadline:
            check_cancelled(cancel)
            try:
                data = self.events.get(timeout=.2)
            except Empty:
                continue
            if data.get("type") in ("error","room_error","exit"):
                raise ConnectionError(data.get("text","Se cerró el backend de Radmin."))
            return data
        raise TimeoutError("Radmin no confirmó la conexión con el rival.")

    def close(self):
        if self.proc.poll() is None:
            try:
                self.send({"cmd":"close"})
                self.proc.wait(timeout=3)
            except (OSError, subprocess.TimeoutExpired):
                self.proc.terminate()
                self.proc.wait(timeout=5)
        self.reader.join(timeout=1)
        self.proc.stdin.close()
        self.proc.stdout.close()

def radmin_error(error,stage):
    raw=str(error).casefold()
    if "relay closed" in raw or "relay" in raw and ("rejected" in raw or "disconnect" in raw):
        return "Radmin cerró la conexión de respaldo (relay). Volvé a crear la sala o elegí P2P directo."
    if "invalid direct" in raw:
        return "Radmin recibió una dirección inválida. Verifiquen el parche en ambas PC."
    if "password" in raw or "contraseña" in raw:
        return "Radmin rechazó el acceso. Revisen el nombre y la contraseña de la red."
    if "membership" in raw or "pertenencia" in raw:
        return "Se perdió el acceso a la red de Radmin. Volvé a conectar."
    if stage=="red":
        return "No se pudo entrar a la red de Radmin. Comprobá la red elegida y volvé a intentar."
    if stage=="ruta":
        return "Radmin no confirmó una ruta directa ni de respaldo. Probá P2P directo."
    return "Entraste a Radmin, pero el rival no se conectó. Verifiquen la red y usen un código nuevo."

@contextmanager
def radmin_room(host, invite, owner, notify, cancel, network_name=DEFAULT_NETWORK):
    config = bridge_message(owner, host, invite, network_name)
    python = RADMIN / "python32/python.exe"
    if not python.is_file():
        raise RuntimeError("Falta el runtime de Radmin del port. Abrí el lanzador desde su carpeta completa.")
    with profile_lock(owner), tempfile.TemporaryDirectory(prefix="umk3-radmin-") as temp:
        base = Path(temp)
        # The upstream worker writes its session state beside its code.
        # Stage it in a writable folder so the port can run from a read-only install.
        worker_root = base / "radmin_backend"
        shutil.copytree(RADMIN / "radmin_backend", worker_root, ignore=shutil.ignore_patterns("__pycache__"))
        for name in ("default_network.py", "network_store.py", "room_invites.py"):
            shutil.copy2(RADMIN / name, base / name)
        command = [python, "-B", worker_root / "worker.py"]
        worker = Worker(command,worker_root,config)
        try:
            end = time.monotonic() + 200
            token = None if host else invite["token"]
            udp = None
            stage="red"
            notify("status","Entrando a Radmin…")
            while not udp:
                try:
                    event=worker.event(cancel,end)
                except InterruptedError:
                    raise
                except (OSError,RuntimeError,ValueError) as error:
                    raise ConnectionError(radmin_error(error,stage)) from error
                kind = event.get("type")
                if kind == "room_code" and host:
                    data = decode("GZ21-",event["code"])
                    notice, token = public_radmin_code(data)
                    stage="rival"
                    notify("code",notice)
                elif kind == "connected":
                    udp = port(event["udp_port"])
                    tcp = port(event["tcp_port"])
                elif kind == "status":
                    text=event.get("text","")
                    if "ruta directa" in text or "UDP" in text:stage="ruta"
                    elif "anfitrión" in text or "rival" in text or "otro jugador" in text:stage="rival"
                    notify("status",text)
            if token is None:
                raise RuntimeError("Radmin conectó sin entregar el código de sala.")
            notify("status","Radmin conectado por "+("UDP directo." if event.get("route")=="P2P_DIRECT" else "relay de respaldo."))
            try:
                conn=socket.create_connection(("127.0.0.1",tcp),timeout=8)
            except OSError as error:
                raise ConnectionError("Radmin no pudo abrir el enlace local. Cerrá la sala y reintentá.") from error
            with conn as sock:
                try:
                    yield sock,token,udp,worker
                except OSError as error:
                    if cancel.is_set():raise
                    while True:
                        try:notice=worker.events.get_nowait()
                        except Empty:break
                        if notice.get("type") in ("error","room_error"):
                            raise ConnectionError(radmin_error(notice.get("text",""),stage)) from error
                    raise
        finally:
            worker.close()

def game_env(seat, local_ip, udp, peer_ip, peer_port, token, settings, *, kaillera=False,rules=FREE_PLAY,champion=""):
    env = {k:v for k,v in os.environ.items()
           if not k.startswith(("GENESIS_NET","GENESIS_RB","RNET_","UMK3_QA","LNG_"))
           and k!="UMK3_STARTUP_STOCK"}
    env.update(GENESIS_NETPLAY="1",GENESIS_NET_TRANSPORT="lan",GENESIS_NET_MODE="rollback",
               GENESIS_NET_SLOT=str(seat),GENESIS_NET_INPUT_PLAYER="0",GENESIS_NET_SLOTS="2",
               GENESIS_NET_SLOT_PORTS="0,1",GENESIS_NET_PAD_TYPES="1,1",
               GENESIS_NET_BIND=f"{get_ipv4(local_ip)}:{port(udp)}",
               GENESIS_NET_PEER=f"{get_ipv4(peer_ip)}:{port(peer_port)}",
               GENESIS_NET_SESSION_ID=str(int(sha256(bytes.fromhex(token)).hexdigest()[:8],16) % ((1<<31)-2)+2),
               GENESIS_FLOOR="1",GENESIS_INTERLEAVE_IRQ="1",GENESIS_IRQ_ANY_YIELD="1",
               UMK3_NATIVE_ONLY="1",UMK3_ONLINE_START_MENU="1",UMK3_TEST_SETTINGS=str(settings),
               UMK3_FLUIDEZ55="1" if rules.fluidez else "0",
               UMK3_ONLINE_TEAM_SIZE=str(rules.teams),UMK3_ONLINE_FT="1" if rules.target else "0",
               UMK3_ONLINE_FT_LOCK=champion)
    if not kaillera:
        # Direct peers already have an NTSC frame pacer and bounded prediction.
        # Do not wait twice for an in-flight input or for the display refresh.
        env.update(UMK3_P2P_PACER="1", RBE_RB_TIMESYNC="0", RBE_RB_GAP1_GRACE_MS="0", SDL_RENDER_VSYNC="0")
    return env

def run_game(seat, ip, udp, peer, peer_port, token, rom, owner, notify, cancel, *, kaillera=False,rules=FREE_PLAY,champion="",route="directa",series=None):
    exe=adaptive.engine(ROOT)
    env=game_env(seat,ip,udp,peer,peer_port,token,INSTALLED/"settings.ini",kaillera=kaillera,rules=rules,champion=champion)
    notify("status","Midiendo la conexión para el ajuste automático…")
    previous=series.get("delay") if series is not None and rules.target else None
    # Only a completed bout can supply the next boundary and its prior delay.
    boundary=""
    if rules.target:
        boundary=json.dumps([rules.packet(),champion,previous,(series or {}).get("wins",[])],separators=(",",":"))
    settings=adaptive.load(owner) if seat==0 else adaptive.AUTO
    if series is not None and rules.target:
        settings=series.setdefault("settings",settings)
    profile=adaptive.measure(seat,ip,udp,peer,peer_port,token,route,cancel,previous,settings,boundary)
    if series is not None and rules.target:
        series["delay"]=profile["delay"]
    env.update(adaptive.environment(profile))
    check_cancelled(cancel)
    change=f" · Delay anterior {previous}" if previous is not None and previous!=profile["delay"] else ""
    label=adaptive.label(route,profile)+change
    notify("playing","Medición lista. Esperando que arranquen ambos juegos…")
    path=owner/("partida-"+token[:8]+f"-p{seat+1}.log")
    path.with_suffix(".red.json").write_text(json.dumps(dict(route=route,profile=profile,format=rules.packet()),indent=2),encoding="utf8")
    records.start(path,seat,route,rules,profile)
    with path.open("wb") as log, path.open("rb") as monitor:
        score_pattern=re.compile(rb"UMK3_FT complete=\d+,\d+ target=1 winner=([12]) team=([0-9:\-]+)")

        completed=[]
        state="local"
        def forward_scores():
            nonlocal state
            while True:
                offset=monitor.tell()
                line=monitor.readline()
                if not line.endswith(b"\n"):
                    monitor.seek(offset)
                    return
                if state!="running":
                    if b"genesis_netplay: started transport=" in line:
                        state="link"
                    elif b"peer identity matches" in line:
                        state="boot"
                    elif (b"RB boot digest agreed" in line or b"BOOTCHECK pc=" in line or
                          re.search(rb"\bsim=[1-9][0-9]*\b",line)):
                        state="running"
                        notify("playing",label)
                score=score_pattern.match(line)
                if score:
                    completed.append((int(score[1]),score[2].decode("ascii")))

        proc=subprocess.Popen([str(exe),str(rom),"--no-launcher"],cwd=ROOT,env=env,
                              stdout=log,stderr=subprocess.STDOUT,creationflags=NO_WINDOW)
        def detail():
            return {"local":"Esta PC no terminó de abrir el motor.",
                    "link":"La red respondió, pero el motor no recibió el inicio del rival.",
                    "boot":"Los motores se conectaron, pero no pudieron iniciar el primer cuadro."}.get(state,"")
        def stop_child():
            if proc.poll() is None:
                proc.terminate()
                proc.wait(timeout=5)
        launched=time.monotonic()
        warned=False
        try:
            while proc.poll() is None:
                if rules.target or state!="running":
                    forward_scores()
                if cancel.wait(.20):
                    stop_child()
                    break
                if state!="running" and time.monotonic()-launched>=5:
                    if not warned:
                        notify("playing",detail()+" Esperando…")
                        warned=True
                    if time.monotonic()-launched>=25:
                        forward_scores()
                        if state!="running" and proc.poll() is None:
                            stop_child()
                            raise TimeoutError(detail()+" Se cerró la espera. Revisá el aviso en la otra PC.")
            if not cancel.is_set():
                if rules.target or state!="running":forward_scores()
                if proc.returncode not in (0,None):
                    code=proc.returncode & 0xffffffff
                    why={0xc000001d:"El procesador no pudo ejecutar una instrucción.",
                         0xc0000135:"Windows no encontró una biblioteca del motor.",
                         0xc000007b:"Windows rechazó el ejecutable o una biblioteca.",
                         0xc0000005:"El motor tuvo un error de acceso a memoria."}
                    hint=why.get(code,detail() or "El motor se cerró con un error.")
                    raise RuntimeError(f"{hint} Código local 0x{code:08X}.")
                if state!="running":
                    raise ConnectionError(detail()+" La partida no llegó a empezar.")
        finally:
            stop_child()
    if not cancel.is_set():
        with path.open("rb") as log:
            if any(b"genesis_netplay: peer gone" in line for line in log):
                raise ConnectionError("Se cortó la conexión con el rival. Revisá el registro de la partida.")

        if rules.target and completed:
            data=path.read_bytes()
            if (len(completed)!=1 or b"coordinated stop complete" not in data or
                not re.search(rb"UMK3_FT handoff tick=[0-9]+ scene=17\b",data) or
                not re.search(rb"NETPLAY_DRIVER .* desyncs=0 .*refusal=none",data)):
                raise ConnectionError("No se pudo confirmar la vuelta al selector.")
            if series is not None:
                series.setdefault("wins",[]).append(completed[0][0])
            notify("bout_complete",completed[0])

def play(host, mode, local_ip, invite, rom, owner, notify, cancel, network_name=DEFAULT_NETWORK, kaillera_server="",
         rules=FREE_PLAY,champion="",series=None):
    if mode not in ("directa", "radmin", "kaillera", "kaillera_p2p"):
        raise ValueError("Elegí Radmin, Kaillera o conexión directa.")
    if not valid_rom(rom):
        raise ValueError("Elegí la ROM original de UMK3 USA.")
    binary=adaptive.VERSION+adaptive.engine(ROOT).read_bytes()
    engine=sha256(binary if rules==FREE_PLAY else binary+bytes(rules.packet())+champion.encode("ascii")).hexdigest()
    seat=0 if host else 1
    if not host and (not invite or invite["via"]!=mode):
        raise ValueError("La invitación usa otro tipo de conexión.")
    owner.mkdir(parents=True,exist_ok=True)
    if mode=="radmin":
        with radmin_room(host,invite,owner,notify,cancel,network_name) as (sock,token,relay,worker):
            ip="127.0.0.1"
            udp=bind_udp(ip)
            negotiate(sock,host,token,engine,udp)
            worker.send({"cmd":"attach","port":udp,"epoch":token})
            check_cancelled(cancel)
            run_game(seat,ip,udp,ip,relay,token,rom,owner,notify,cancel,rules=rules,champion=champion,route=mode,series=series)
        return
    if mode=="kaillera":
        from kaillera_link import room
        with room(host,kaillera_server,invite,notify,cancel,encode,engine,ROM_SHA) as (udp,relay,token,halt):
            check_cancelled(cancel)
            ip="127.0.0.1"
            run_game(seat,ip,udp,ip,relay,token,rom,owner,notify,halt,kaillera=True,rules=rules,champion=champion,route=mode,series=series)
        return
    if mode=="kaillera_p2p":
        from kaillera_p2p import room
        with room(host,kaillera_server,invite,notify,cancel,encode,engine,ROM_SHA,negotiate) as (udp,relay,token,halt):
            check_cancelled(cancel)
            ip="127.0.0.1"
            run_game(seat,ip,udp,ip,relay,token,rom,owner,notify,halt,rules=rules,champion=champion,route=mode,series=series)
        return
    with direct_room(host,local_ip,invite,notify,cancel) as (sock,token):
        udp=bind_udp(local_ip)
        peer_port=negotiate(sock,host,token,engine,udp)
        check_cancelled(cancel)
        run_game(seat,local_ip,udp,sock.getpeername()[0],peer_port,token,rom,owner,notify,cancel,rules=rules,champion=champion,route=mode,series=series)
