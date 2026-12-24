"""Launch the private Fightcade coordinator from one path per installation."""
import hashlib
import os
from pathlib import Path
import shutil
import uuid


def _install_binary(source, destination):
    data = source.read_bytes()
    if destination.is_file() and hashlib.sha256(destination.read_bytes()).digest() == hashlib.sha256(data).digest():
        return
    temporary = destination.with_name(destination.name + '.' + uuid.uuid4().hex + '.tmp')
    try:
        temporary.write_bytes(data)
        os.replace(temporary, destination)
    finally:
        temporary.unlink(missing_ok=True)


def coordinator(root, evidence, backend_config, loopback, python):
    # The dispatcher holds the per-installation game lease until the process exits.
    work = root / 'fc2_data' / ('coordinator-test' if loopback else 'coordinator')
    shim_dir = work / 'fbneo'
    shim_dir.mkdir(parents=True, exist_ok=True)
    original = root / 'Fightcade/emulator/fcade-original.exe'
    if hashlib.sha256(original.read_bytes()).hexdigest() != '83cd1639904e75fc3e9fc869e89481b352c80d1cfc85ea542e453bdc3c8ea219':
        raise ValueError('La copia del coordinador de Fightcade cambió. Reinstalá el paquete.')
    _install_binary(original, work / 'fcade.exe')
    _install_binary(root / 'fc2_backend.exe', shim_dir / 'fcadefbneo.exe')
    (work / 'dbg.nokill').touch()
    if loopback:
        (work / 'dbg.localhost').touch()
    elif any((work / name).exists() for name in ('dbg.localhost', 'dbg.test')):
        raise ValueError('El coordinador del desafío está configurado para un servidor de prueba.')
    log = work / 'fcade.log'
    if log.exists():
        # Keep the previous log even after an interrupted test or an abrupt OS shutdown.
        log.replace(evidence / 'previous-fcade.log')
    (shim_dir / 'backend-paths.txt').write_text(
        '\n'.join([python, str(root / 'backend05.py'), str(backend_config)]) + '\n', encoding='utf-8')
    return work


def preserve_log(work, evidence):
    log = work / 'fcade.log'
    if log.is_file():
        shutil.copyfile(log, evidence / 'fcade.log')


def connection_evidence(log_path):
    """Read only fixed event markers from the current Fightcade coordinator."""
    try:
        with Path(log_path).open('rb') as log:
            # A burst of incoming packets can bury the startup failure at the
            # beginning of the log. Scan both ends, with bounded reads.
            start = log.read(65536)
            log.seek(0, os.SEEK_END)
            size = log.tell()
            log.seek(max(len(start), size - 65536))
            sample = start + log.read(65536)
    except (OSError, TypeError):
        sample = b''
    return {
        'port_busy': b"Can't bind to port" in sample,
        'udp_listen_error': b'Error listening on' in sample,
        'peer_address_timeout': b"Timeout waiting for peer's address" in sample,
        'direct_failed': b'Puncher failed. Using ports.' in sample,
    }


def peer_timeout(log_path):
    evidence = connection_evidence(log_path)
    if evidence['port_busy']:
        return ('Fightcade encontró un puerto ocupado y GGPO no alcanzó a sincronizar. '
                'Si ambos clientes están en la misma PC, probá con una computadora por jugador.')
    if evidence['udp_listen_error']:
        return ('Fightcade registró un error al abrir la conexión UDP. '
                'GGPO no llegó a enlazar con el rival.')
    if evidence['peer_address_timeout']:
        return ('Fightcade no recibió la dirección de la otra PC a tiempo y la conexión directa no alcanzó a iniciar el juego. '
                'Revisen en ambas PC el último aviso y que las dos hayan aceptado desde el port.')
    if evidence['direct_failed']:
        return ('Fightcade pasó a puertos directos y GGPO agotó la espera del rival. '
                'Si juegan en la misma red, ambos necesitan la versión con conexión LAN de Fightcade.')
    return 'GGPO no pudo enlazar los dos jugadores. Volvé al canal de Fightcade y reintentá con tu rival.'
