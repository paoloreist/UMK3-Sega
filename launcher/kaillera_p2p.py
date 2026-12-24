"""Use Kaillera for introductions and GenZero's UDP path for gameplay."""
from contextlib import contextmanager
from hashlib import sha256
from queue import Empty
from threading import Event, Thread
import secrets
import time

from kaillera_link import Client, find_match, server_address
from nat_peer import Peer, signed_descriptor


def wait_candidates(peer, cancel):
    deadline=time.monotonic()+10
    while not peer.gathered.wait(.1):
        if cancel.is_set():
            raise InterruptedError("Conexión cancelada.")
        if time.monotonic()>=deadline:
            raise TimeoutError("Se agotó el tiempo para detectar direcciones P2P.")
    if peer.error:
        raise ConnectionError(peer.error)
    value=peer.descriptor()
    if not value["candidates"]:
        raise ConnectionError("No se pudo detectar una dirección P2P. Podés usar Kaillera por servidor.")
    return value


def exchange(client, peer, engine, rom_hash, cancel):
    value=wait_candidates(peer,cancel)
    description={"kind":"umk3_p2p","build":engine,"rom":rom_hash,"endpoint":value}
    client.command({"cmd":"meta","message":{
        "description":description,"signature":signed_descriptor(description,peer.key),
    }})
    deadline=time.monotonic()+25
    while not cancel.is_set() and time.monotonic()<deadline:
        try:
            event=client.events.get(timeout=.15)
        except Empty:
            continue
        kind=event["type"]
        if kind in {"server_disconnected","match_error","error","exit","match_end"}:
            raise ConnectionError(event.get("text","Kaillera cerró la sala antes del encuentro."))
        if kind!="relay_meta":
            continue
        message=event["message"]
        remote=message.get("description")
        tag=message.get("signature")
        if not isinstance(remote,dict) or not isinstance(tag,str) or not secrets.compare_digest(
                signed_descriptor(remote,peer.key),tag):
            raise ValueError("La invitación P2P del rival no coincide.")
        if {k:remote.get(k) for k in ("kind","build","rom")}!={k:description[k] for k in ("kind","build","rom")}:
            raise ValueError("La ROM o la compilación del rival no coincide.")
        remote_address=remote.get("endpoint")
        peer.set_remote(remote_address,signed_descriptor(remote_address,peer.key))
        return
    if cancel.is_set():
        raise InterruptedError("Conexión cancelada.")
    raise TimeoutError("Kaillera no recibió las direcciones P2P del rival.")


def wait_direct(peer, cancel):
    deadline=time.monotonic()+20
    while not peer.ready.wait(.1):
        if cancel.is_set():
            raise InterruptedError("Conexión cancelada.")
        if peer.error:
            raise ConnectionError(peer.error)
        if time.monotonic()>=deadline:
            raise TimeoutError("No se pudo confirmar P2P. Podés reintentar por Kaillera servidor.")


def close_signal(client, notify):
    client.close()
    client.thread.join(9)
    if client.thread.is_alive():
        raise ConnectionError("Kaillera tardó en cerrar el punto de encuentro.")
    while not client.events.empty():
        event=client.events.get_nowait()
        if event["type"]=="relay_stats":
            notify("kaillera_stats",event["stats"])


@contextmanager
def room(host, address, invite, notify, cancel, encode, engine, rom_hash, negotiate):
    token=secrets.token_hex(16) if host else invite["token"]
    address=server_address(address) if host else f'{invite["ip"]}:{invite["port"]}'
    game="UMK3 Port - UMK3P2P1 "+token[:12]
    nick="UMK3-"+secrets.token_hex(5)
    key=sha256(b"UMK3-Port-Kaillera-P2P1"+bytes.fromhex(token)).hexdigest()
    with_peer=None
    client=Client(address,nick,game)
    try:
        try:
            notify("status","Conectando al punto de encuentro de Kaillera…")
            find_match(client,host,nick,game,token,invite,notify,cancel,encode,mode="kaillera_p2p")
            with_peer=Peer(1 if host else 2,token,key)
            exchange(client,with_peer,engine,rom_hash,cancel)
            notify("status","Comprobando conexión directa con el rival…")
            wait_direct(with_peer,cancel)
            udp=client.emulator_port
            with_peer.attach(udp,token)
            negotiate(with_peer.app_socket,host,token,engine,udp)
        finally:
            close_signal(client,notify)
        if cancel.is_set():
            raise InterruptedError("Conexión cancelada.")
        notify("status","P2P conectado. Punto de encuentro cerrado.")
        done,halt=Event(),Event()
        def watch():
            while not done.wait(.1):
                if cancel.is_set() or with_peer.error:
                    halt.set()
                    return
        thread=Thread(target=watch,daemon=True)
        thread.start()
        try:
            yield udp,with_peer.local_port,token,halt
        finally:
            done.set()
            thread.join()
        if with_peer.error and not cancel.is_set():
            raise ConnectionError(with_peer.error)
    finally:
        if with_peer:
            with_peer.close()
            notify("kaillera_p2p_stats",dict(with_peer.stats))
