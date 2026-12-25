"""Registro exclusivamente local. No se guardan códigos, direcciones ni mensajes."""
from pathlib import Path
import json
import os
import secrets
import threading
import time

_state = threading.local()

def nickname(value):
    if not isinstance(value,str):
        return ""
    return " ".join("".join(c for c in value if c.isprintable()).split())[:32]

def save_json(path, data):
    path.parent.mkdir(parents=True,exist_ok=True)
    tmp=path.with_suffix("."+secrets.token_hex(6)+".tmp")
    try:
        tmp.write_text(json.dumps(data,ensure_ascii=False,separators=(",",":")),encoding="utf8")
        os.replace(tmp,path)
    finally:
        try:tmp.unlink(missing_ok=True)
        except OSError:pass

def begin(origin, local="", opponent="", key=""):
    _state.origin=origin
    _state.you=nickname(local)
    _state.rival=nickname(opponent)
    _state.session=key or secrets.token_hex(16)
    _state.last=None

def next_series():
    begin(_state.origin, _state.you, _state.rival)

def local_name():
    return getattr(_state,"you","") if getattr(_state,"origin",None)=="p2p" else ""

def peer_name(value):
    if getattr(_state,"origin",None)=="p2p":
        _state.rival=nickname(value)

def update(**changes):
    if not getattr(_state,"last",None):return
    path,entry=_state.last
    entry.update(changes)
    try:
        save_json(path,entry)
        if changes.get("finished"):
            from historial_data import cache_result
            cache_result(path.with_suffix("").with_suffix(".log"))
    except (ImportError,OSError,ValueError):pass

def start(path, seat, route, rules, profile):
    if not getattr(_state,"origin",None):
        begin("kaillera" if route.startswith("kaillera") else "p2p")
    players=[_state.you,_state.rival] if seat==0 else [_state.rival,_state.you]
    entry=dict(session=_state.session,origin=_state.origin,players=players,seat=seat,
               route=route,stamp=time.time(),rules=rules.packet(),mean_ms=profile.get("mean_ms"))
    _state.last=(Path(path).with_suffix(".historia.json"),entry)
    update()

