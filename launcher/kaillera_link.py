"""Room selection and rollback handoff through GenZero's Kaillera connector."""
from contextlib import contextmanager
from queue import Empty
from threading import Event, Thread
import ipaddress
import re
import secrets
import time

from kaillera_room_wire import Client, room_name

ERROR_EVENTS = {"server_disconnected", "match_error", "error", "exit"}
DEFAULT_PORT = 27888
KAILLERA_MODES = ("kaillera", "kaillera_p2p")


def server_address(text):
    address = text.strip()
    host, sep, raw_port = address.partition(":")
    if not re.fullmatch(r"[a-zA-Z0-9.-]{1,253}", host):
        raise ValueError("IngresÃ¡ un servidor Kaillera con formato host:puerto.")
    port = DEFAULT_PORT if not sep else int(raw_port) if raw_port.isascii() and raw_port.isdecimal() else 0
    if not 1 <= port <= 65535:
        raise ValueError("El puerto del servidor Kaillera debe estar entre 1 y 65535.")
    return f"{host}:{port}"


def valid_invite(data):
    if set(data) != {"via", "token", "ip", "port", "game", "owner"}:
        return False
    if not isinstance(data["ip"], str):
        return False
    try:
        ipaddress.IPv4Address(data["ip"])
    except ValueError:
        return False
    return (type(data["port"]) is int and 1 <= data["port"] <= 65535
            and type(data["game"]) is int and 0 <= data["game"] < 2**32
            and isinstance(data["owner"], str) and re.fullmatch(r"UMK3-[0-9a-f]{10}", data["owner"]) is not None)


def room_events(client, cancel, timeout):
    deadline = time.monotonic() + timeout
    while time.monotonic() < deadline:
        if cancel.is_set():
            raise InterruptedError("ConexiÃ³n cancelada.")
        try:
            event = client.events.get(timeout=.15)
        except Empty:
            continue
        if event["type"] in ERROR_EVENTS:
            raise ConnectionError(event.get("text", "Kaillera cerrÃ³ la conexiÃ³n."))
        yield event
    raise TimeoutError("No se confirmÃ³ la partida en Kaillera.")


def find_match(client, host, nick, game, token, invite, notify, cancel, encode, *, mode="kaillera"):
    game_id = None if host else invite["game"]
    owner = nick if host else invite["owner"]
    wire_mode = "p2p" if mode == "kaillera_p2p" else "kaillera"
    advertised = room_name(game, wire_mode)
    joined = False
    started = False
    endpoint = None
    for event in room_events(client, cancel, 150):
        kind = event["type"]
        if kind == "server_connected":
            endpoint = event["ip"], event["port"]
            if host:
                client.command({"cmd": "create", "mode": wire_mode})
        elif kind == "lobby_view":
            match = next((row for row in event["games"]
                          if row["name"] == advertised and row["owner"] == owner
                          and (game_id is None or row["id"] == game_id)), None)
            if not match:
                continue
            if host and game_id is None and event["game_id"] == match["id"]:
                game_id = match["id"]
                payload = {"via":mode, "token":token, "ip":endpoint[0], "port":endpoint[1],
                           "game":game_id, "owner":owner}
                notify("code", encode("UMK3-", payload))
            if host and game_id is not None and not started and match.get("current") == 2:
                client.command({"cmd":"start"})
                started = True
            if not host and not joined:
                client.command({"cmd":"join", "game":game_id})
                joined = True
                notify("status", "Entrando a la sala de Kailleraâ€¦")
        elif kind == "match":
            if event["player"] != (1 if host else 2) or event["players"] != 2 or event["mode"] != wire_mode:
                raise ValueError("La sala Kaillera no coincide con la invitaciÃ³n de dos jugadores.")
            return event


def agree(client, host, token, engine, rom_hash, cancel, match):
    hello = {"type":"umk3", "protocol":7, "seat":0 if host else 1, "token":token,
             "build":engine, "rom":rom_hash}
    client.command({"cmd":"meta", "message":hello})
    for event in room_events(client, cancel, 25):
        if event["type"] == "match_end":
            raise ConnectionError("La sala de Kaillera se cerrÃ³ antes de iniciar.")
        if event["type"] == "relay_meta":
            expected = dict(hello, seat=1-hello["seat"])
            if event["message"] != expected:
                raise ValueError("La compilaciÃ³n, la ROM o el cÃ³digo de sala del rival no coincide.")
            client.command({"cmd":"relay_verified", "match_epoch":match["match_epoch"]})
            return


@contextmanager
def watch_match(client, cancel, notify):
    finished, halt = Event(), Event()
    failure = []

    def watch():
        while not finished.is_set():
            if cancel.is_set():
                halt.set()
                return
            try:
                event = client.events.get(timeout=.15)
            except Empty:
                continue
            if event["type"] == "relay_stats":
                notify("kaillera_stats",event["stats"])
            if event["type"] in ERROR_EVENTS or event["type"] == "match_end":
                if event["type"] == "match_end" and finished.wait(2):
                    return
                failure.append(event.get("text", "El rival saliÃ³ de Kaillera."))
                halt.set()
                return

    thread = Thread(target=watch, daemon=True)
    thread.start()
    try:
        yield halt
    finally:
        finished.set()
        thread.join()
    if failure:
        raise ConnectionError(failure[0])


@contextmanager
def room(host, address, invite, notify, cancel, encode, engine, rom_hash):
    token = secrets.token_hex(16) if host else invite["token"]
    address = server_address(address) if host else f'{invite["ip"]}:{invite["port"]}'
    game = "UMK3 Port - UMK3R7 " + token[:12]
    nick = "UMK3-" + secrets.token_hex(5)
    client = Client(address, nick, game)
    try:
        notify("status", "Conectando al servidor Kailleraâ€¦")
        match = find_match(client, host, nick, game, token, invite, notify, cancel, encode)
        agree(client, host, token, engine, rom_hash, cancel, match)
        with watch_match(client, cancel, notify) as halt:
            yield client.emulator_port, match["relay_port"], token, halt
        if not cancel.is_set() and not client.stop.is_set():
            client.command({"cmd":"end_after_flush", "match_epoch":match["match_epoch"]})
            try:
                for event in room_events(client, cancel, 9):
                    if event["type"] == "match_end":
                        break
                    if event["type"] == "relay_stats":
                        notify("kaillera_stats",event["stats"])
            except (ConnectionError, TimeoutError):
                # The game can finish after the other side has closed its lobby.
                pass
    finally:
        client.close()
        client.thread.join(9)
        while not client.events.empty():
            event=client.events.get_nowait()
            if event["type"]=="relay_stats":
                notify("kaillera_stats",event["stats"])

