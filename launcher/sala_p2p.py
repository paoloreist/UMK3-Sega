"""P2P por código. Las reglas viajan en el código y se confirman con el motor de ambos lados."""
from hashlib import sha256
import json
from queue import Empty
import select
import time
import conexion as net
from formato_partida import FREE_PLAY, MatchFormat


def parse_code(text):
    try:
        data = net.decode("UMK3-", text.strip())
        rules = MatchFormat.from_packet(data.pop("f", FREE_PLAY.packet()))
        room = net.room_code(net.encode("UMK3-", data))
    except (KeyError, ValueError, TypeError, OverflowError, RecursionError):
        raise ValueError("Código inválido. Pegá el código completo de la sala.") from None
    if room["via"] not in ("directa", "radmin"):
        raise ValueError("Este código es de Kaillera. Abrí Vestíbulo Kaillera desde el menú.")
    return room, rules


def make_code(code, rules):
    # A normal Free Play room stays compatible with the previous launcher.
    if rules == FREE_PLAY:
        return code
    return net.encode("UMK3-", dict(net.room_code(code), f=rules.packet()))


def _read(sock, cancel, timeout=35):
    # Limit the read to a single line. A rematch vote may already follow a score.
    line = bytearray()
    end = time.monotonic() + timeout
    while len(line) < net.MAX_MESSAGE:
        net.check_cancelled(cancel)
        if time.monotonic() >= end:
            raise TimeoutError("El rival no confirmó la siguiente pelea a tiempo.")
        if not select.select([sock], [], [], .15)[0]:
            continue
        part = sock.recv(1)
        if not part:
            raise ConnectionError("El rival cerró la sala.")
        if part == b"\n":
            try:
                data = json.loads(line)
            except (ValueError, RecursionError):
                break
            if isinstance(data, dict):
                return data
            break
        line += part
    raise ValueError("Respuesta de sala inválida.")


def _rematch(sock, cancel, choices, notify, result):
    notify("rematch", result)
    end = time.monotonic() + 60
    local = remote = None
    while local is None or remote is None:
        net.check_cancelled(cancel)
        if local is None:
            try:
                local = choices.get_nowait()
            except Empty:
                pass
            if remote is False or time.monotonic() >= end:
                local = False
            if local is not None:
                net.send_message(sock, {"again": local})
                if local:
                    notify("status", result+" · Esperando al rival…")
                else:
                    end = min(end, time.monotonic() + 5)
        if remote is None and select.select([sock], [], [], .12)[0]:
            data = _read(sock, cancel, 4)
            if type(data.get("again")) is not bool:
                raise ValueError("No se pudo confirmar la revancha.")
            remote = data["again"]
            if remote and local is None:
                notify("status", result+" · El rival quiere otro FT.")
        if remote is not None and local is None and remote:
            cancel.wait(.1)
        if time.monotonic() > end + 1 and remote is None:
            return False
    if local and remote:
        return True
    # Both votes must be read before either side closes a Windows TCP socket.
    # Otherwise a pending vote can cause a connection reset.
    net.send_message(sock, {"closed": True})
    if _read(sock, cancel, 4) != {"closed": True}:
        raise ValueError("La sala se cerró sin confirmación.")
    return False


def play(host, mode, local_ip, invite, rom, owner, notify, cancel, *, network_name, rules, choices):
    def forward(kind, value):
        notify(kind, make_code(value, rules) if kind == "code" else value)

    if mode not in ("directa", "radmin") or (not host and (not invite or invite["via"] != mode)):
        raise ValueError("La conexión no coincide con la sala.")
    if not rules.target:
        net.play(host, mode, local_ip, invite, rom, owner, forward, cancel,
                 network_name=network_name, rules=rules)
        net.records.update(finished=not cancel.is_set())
        return "Partida terminada."

    if not net.valid_rom(rom):
        raise ValueError("Elegí la ROM original de UMK3 USA.")
    owner.mkdir(parents=True, exist_ok=True)
    binary = net.adaptive.VERSION + net.adaptive.engine(net.ROOT).read_bytes()
    build = sha256(binary + b"p2p-ft1" + bytes(rules.packet())).hexdigest()
    del binary
    vpn = mode == "radmin"
    room = (net.radmin_room(host, invite, owner, forward, cancel, network_name) if vpn
            else net.direct_room(host, local_ip, invite, forward, cancel))
    with room as channel:
        sock, origin = channel[:2]
        ip = "127.0.0.1" if vpn else local_ip
        peer = ip if vpn else sock.getpeername()[0]
        series, champion, number = {}, "", 0
        while True:
            net.check_cancelled(cancel)
            # A unique packet epoch, session ID and log for each bout on the same code.
            token = origin if not number else sha256(f"{origin}:{number}".encode()).hexdigest()[:32]
            udp = net.bind_udp(ip)
            other_port = net.negotiate(sock, host, token, build, udp)
            if vpn:
                other_port, worker = channel[2:]
                worker.send({"cmd":"attach", "port":udp, "epoch":token})
            results = []
            def progress(kind, value):
                if kind == "bout_complete":
                    results.append(value)
                else:
                    forward(kind, value)
            net.run_game(int(not host), ip, udp, peer, other_port, token, rom, owner, progress, cancel,
                         rules=rules, champion=champion, route=mode, series=series)
            net.check_cancelled(cancel)
            if not results:
                return "FT interrumpido. La pelea sin resultado no suma puntos."
            if len(results) != 1:
                raise RuntimeError("Se recibió más de un resultado para la misma pelea.")
            winner, champion = results[0]
            wins = series["wins"]
            score = [wins.count(1), wins.count(2)]
            number += 1
            record = {"bout":number, "score":score, "winner":winner, "lock":champion}
            # Let the guest report first. The server response cannot be merged
            # with the initial negotiation, even when a game finishes instantly.
            if not host:
                net.send_message(sock, record)
            other = _read(sock, cancel)
            if host:
                net.send_message(sock, record if other == record else {"mismatch":True})
            if other != record:
                raise ConnectionError("Los resultados de la pelea no coinciden. Se detuvo el FT.")
            label = f"FT{rules.target} · P1 {score[0]}–{score[1]} P2"
            net.records.update(finished=True,agreed=score.copy())
            notify("score", label)
            if max(score) == rules.target:
                result = f"{label} · Ganó P{winner}"
                try:
                    again = _rematch(sock, cancel, choices, notify, result)
                except (OSError, ValueError):
                    net.check_cancelled(cancel)
                    return result+" · Se cerró la conexión antes de la revancha."
                if not again:
                    return result
                series, champion = {}, ""
                net.records.next_series()
                notify("restart", "Nuevo FT · P1 0–0 P2")
            elif not champion or champion == "-":
                raise RuntimeError(label+" · No se pudo confirmar la selección del ganador.")
            else:
                notify("status", label+" · Abriendo la siguiente pelea…")

