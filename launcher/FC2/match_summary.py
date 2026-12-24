"""Versioned, engine-neutral report for the last online match."""
from datetime import datetime, timezone
import json
from pathlib import Path
import os
import tempfile

SCHEMA = 'umk3.match_summary'
VERSION = 1
MODES = {
    'p2p': 'P2P', 'radmin': 'P2P con Radmin',
    'online_relay': 'Servidor propio', 'kaillera_p2p': 'Kaillera P2P',
    'kaillera_radmin': 'Kaillera P2P con Radmin',
    'kaillera_relay': 'Servidor Kaillera', 'fightcade': 'Fightcade 2',
}
OUTCOMES = {
    'finished': 'Terminó', 'paused': 'Pausada para retomar', 'cancelled': 'Cancelada',
    'disconnected': 'Se perdió la conexión con el rival',
    'stalled': 'La partida dejó de recibir entradas', 'closed': 'Cerrada',
    'error': 'Cerró por un error',
}
REASONS = {
    'finished': 'finished', 'agreed_stop': 'finished', 'ranked_complete': 'finished',
    'paused': 'paused', 'cancelled': 'cancelled', 'peer_closed': 'disconnected',
    'peer_disconnected': 'disconnected', 'network_stall': 'stalled',
    'local_stop': 'closed', 'closed': 'closed', 'escape': 'closed',
}
LATEST = Path('local/diagnostics/last_match.json')


def nonnegative(value):
    return value if type(value) is int and value >= 0 else None


def create(engine, mode, result, *, started, ending=None, fps=60, ping_ms=None, ping_scope=None):
    if engine not in ('genzero', 'port') or mode not in MODES:
        raise ValueError('Motor o modo de partida desconocido.')
    frames = nonnegative(result.get('frames')) if started else None
    outcome = ending or ('error' if result.get('error') else (
        'cancelled' if result.get('cancelled') else REASONS.get(result.get('reason'), 'closed')))
    if outcome not in OUTCOMES:
        raise ValueError('Motivo de cierre desconocido.')
    ping = nonnegative(ping_ms)
    if ping_scope not in ('server', 'peer') or ping is None:
        ping, ping_scope = None, None
    return {
        'schema': SCHEMA, 'version': VERSION, 'engine': engine, 'mode': mode,
        'ended_utc': datetime.now(timezone.utc).isoformat(), 'started': bool(started),
        'outcome': outcome, 'frames': frames,
        'emulated_ms': round(frames * 1000 / fps) if frames is not None and nonnegative(fps) else None,
        'rollback_frames': nonnegative(result.get('replayed')) if started else None,
        'ping_ms': ping, 'ping_scope': ping_scope,
    }


def _write(path, data):
    path.parent.mkdir(parents=True, exist_ok=True)
    with tempfile.NamedTemporaryFile('w', encoding='utf-8', dir=path.parent, delete=False) as file:
        temporary = Path(file.name)
        json.dump(data, file, ensure_ascii=True, indent=2)
    try:
        os.replace(temporary, path)
    finally:
        temporary.unlink(missing_ok=True)


def publish(root, session, data):
    """Diagnostics are best-effort and never interrupt match shutdown."""
    for path in (Path(session) / 'MATCH_SUMMARY.json', Path(root) / LATEST):
        try:
            _write(path, data)
        except OSError:
            continue


def read(path):
    data = json.loads(Path(path).read_text(encoding='utf-8'))
    if (not isinstance(data, dict) or data.get('schema') != SCHEMA or data.get('version') != VERSION
            or data.get('mode') not in MODES or data.get('outcome') not in OUTCOMES
            or type(data.get('started')) is not bool or data.get('engine') not in ('genzero', 'port')):
        raise ValueError('Formato de diagnóstico desconocido.')
    return data


def details(data):
    items = [MODES[data['mode']], OUTCOMES[data['outcome']]]
    if not data['started']:
        items.append('antes de empezar')
    duration = nonnegative(data.get('emulated_ms'))
    if duration is not None:
        minutes, seconds = divmod(duration // 1000, 60)
        items.append(f'{minutes}:{seconds:02d} de juego')
    rollback = nonnegative(data.get('rollback_frames'))
    if rollback is not None:
        items.append(f'{rollback} cuadros resimulados')
    ping = nonnegative(data.get('ping_ms'))
    scope = data.get('ping_scope')
    if ping is not None and scope in ('server', 'peer'):
        items.append(f'ping {"al servidor" if scope == "server" else "al rival"} {ping} ms')
    return ' · '.join(items)


def clipboard_text(data):
    engine = {'genzero': 'GenZero', 'port': 'Port UMK3'}[data['engine']]
    return f'{engine} · Diagnóstico de pelea\n{details(data)}'

