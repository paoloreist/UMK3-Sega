"""Use the installed GenZero 70 client and verify its ranked results locally.

The launcher never supplies a match identifier to the coordinator and has no
endpoint for posting scores. Only Fightcade accepts a public challenge.
"""
from datetime import datetime
from hashlib import sha256
import json
import os
from pathlib import Path
import re
import subprocess
import sys
from urllib.parse import quote
import zipfile

BASE = Path(os.environ["LOCALAPPDATA"]) / "GenZero70"
MANIFEST = "c43464543c9122ae19fb815933e843007ce47b392d332f3f04a4dd698cab068d"
ROM = "75dd7e0c182a759a7e5beabbca7581ff11336c416fa4711804cf6f148fbc45c0"
GAME = "https://www.fightcade.com/game/md_umk3u"
REPLAYS = "https://replay.fightcade.com/fbneo/md_umk3u/"
CORE = ("fc2_ranked.py", "fc2_detector.py", "user_profiles.py")
CLIENT = ("runtime/pythonw.exe", "fc2_client.py", "fc2_integrity.py",
          "Fightcade/fc2-electron/fc2-electron.exe",
          "Fightcade/fc2-electron/resources/app/lib/main.js",
          "Fightcade/fc2-electron/resources/app/lib/genzero-route.js",
          "Fightcade/emulator/fcade.exe", "permanent_handler.py", "backend05.py",
          "fc2_transport.py", "fc2_backend.exe", "fightcade_session.py",
          "fightcade_session.lua", "fc2_ggponet_original.dll", "fc2_bridge.dll",
          "assets/emulator/Gens15MHZero.exe")


def require(condition, reason):
    if not condition:
        raise ValueError(reason)


def digest(path):
    with path.open('rb') as file:
        return sha256_stream(file)


def sha256_stream(file):
    h = sha256()
    for block in iter(lambda: file.read(1048576), b''):
        h.update(block)
    return h.hexdigest()


def check(root, launch=False):
    raw = (root/"MANIFEST.json").read_bytes()
    require(sha256(raw).hexdigest() == MANIFEST, "La instalación no corresponde a GenZero 70 verificado.")
    files = json.loads(raw)
    for name in CORE + (CLIENT if launch else ()):
        require(files.get(name) == digest(root/name), f"GenZero 70 cambió. Revisá {name}.")
    if launch:
        require(digest(root/"games/mortal_kombat/UMK3-USA-Original.bin") == ROM,
                "Ranked requiere la edición original de Genesis USA.")
    return files


def start(root=BASE):
    check(root, launch=True)
    env = {key:value for key,value in os.environ.items()
           if not key.startswith(("GENZERO_", "UMK3_", "GENESIS_", "LNG_", "RNET_", "PYTHON"))}
    env["PYTHONDONTWRITEBYTECODE"] = "1"
    return subprocess.Popen([str(root/"runtime/pythonw.exe"), "-B", "-X", "utf8",
                             str(root/"fc2_client.py")], cwd=root, env=env,
                            creationflags=subprocess.CREATE_NO_WINDOW)


def load(path):
    return json.loads(path.read_bytes())


def verified(session, root, files):
    desc = load(session/"descriptor.json")
    require(desc["mode"] == "fightcade-served" and desc["frames"] is None and
            type(desc["ranked"]) is int and 2 <= desc["ranked"] <= 99, "Sesión sin ranked.")
    match = re.fullmatch(r"(\d{13}-\d{1,10})\.([01])", desc["match_id"], flags=re.ASCII)
    require(match and int(match[2])+1 == desc["player"], "Identidad de partida inválida.")
    entry = load(session/"RECORDING.json")
    replay = Path(entry["path"]).resolve(strict=True)
    require(replay.parent == (root/"recordings").resolve() and replay.suffix == ".ggr", "Grabación ajena.")
    with zipfile.ZipFile(replay) as archive:
        require(archive.getinfo("meta.json").file_size <= 16384, "Metadatos inválidos.")
        m = json.loads(archive.read("meta.json"))
        require(m["segment_id"] == match[1] and m["format"] == "GenZeroReplay" and
                m["rom_sha1"] == "bf2da4a7ae7aa428b0b316581f65b280dc3ba356" and
                m["exe_sha256"] == files["assets/emulator/Gens15MHZero.exe"] and
                m["bridge_sha256"] == files["fc2_bridge.dll"], "La grabación pertenece a otro motor o juego.")
        for name, size, key in (("start.gst", 213889, "state_sha256"),
                                ("inputs.bin", 4*m["frames"], "inputs_sha256")):
            require(0 < size <= 4*5184000 and archive.getinfo(name).file_size == size,
                    "Longitud de grabación inválida.")
            with archive.open(name) as f:
                require(sha256_stream(f) == m[key], "Grabación modificada.")
    require(digest(session/"rank.gst") == m["final_state_sha256"], "Estado final distinto.")
    from user_profiles import ranked_score
    result = ranked_score(session, m)
    require(result and result["status"] == "verified", "Marcador sin certificar.")
    players = [name.split("#", 1)[0] for name in m["players"]]
    require(len(players)==2 and all(0<len(p)<=24 and p.isprintable() and p not in ('.','..') for p in players),
            "Faltan jugadores.")
    return dict(id=match[1], date=datetime.fromtimestamp(int(match[1][:13])/1000).strftime("%d/%m/%Y %H:%M"),
                players=players, local=players[desc["player"]-1], target=desc["ranked"],
                score=result["wins"], points=[e["scores"] for e in result["events"]],
                replay=REPLAYS+match[1], profile="https://www.fightcade.com/id/"+quote(players[desc["player"]-1],safe=''),
                official_listing=None, ranking_change=None)


def history(root=BASE):
    files = check(root)
    # Only GenZero's validated read-only scorer, never a module from a session.
    sys.path.insert(0, str(root))
    old = sys.dont_write_bytecode
    sys.dont_write_bytecode = True
    rows = {}
    try:
        for session in (root/"fc2_data").glob("game_*/sessions/fightcade_*"):
            if not (session/"RECORDING.json").exists() or not (session/"RANKED_RESULTS.json").exists():
                continue
            try:
                row = verified(session, root, files)
            except (KeyError, OSError, ValueError, IndexError, TypeError, zipfile.BadZipFile):
                continue
            rows[row["id"]] = row
    finally:
        sys.path.remove(str(root))
        sys.dont_write_bytecode = old
    return sorted(rows.values(), key=lambda r:r['id'], reverse=True)
