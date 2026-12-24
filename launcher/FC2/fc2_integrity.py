"""Verify and restore the integration in this copy of Fightcade."""
from pathlib import Path
import hashlib
import os
import shutil
import tempfile

NAME = 'Fightcade/emulator/fcade.exe'
REPAIR_SOURCES = {
    NAME: 'assets/compat/fcade-route.exe',
    'Fightcade/fc2-electron/resources/app/lib/main.js': 'assets/compat/fc2-main.js',
    'Fightcade/fc2-electron/resources/app/lib/genzero-route.js': 'assets/compat/fc2-genzero-route.js',
    'Fightcade/fc2-electron/resources/app/nativefier.json': 'assets/compat/fc2-nativefier.json',
}

def digest(path):
    return hashlib.sha256(Path(path).read_bytes()).hexdigest()

def mismatches(root, manifest):
    return [name for name in REPAIR_SOURCES
            if not (root/name).is_file() or digest(root/name) != manifest[name]]

def repair(root, manifest):
    root = Path(root)
    damaged = mismatches(root, manifest)
    if not damaged:
        return False
    for name in damaged:
        source = root/REPAIR_SOURCES[name]
        if not source.is_file() or digest(source) != manifest[name]:
            raise ValueError('Falta una copia de reparación válida del Fightcade incluido.')
    repair_folder = root/'local'/'compat_repair'
    repair_folder.mkdir(parents=True, exist_ok=True)
    backup = Path(tempfile.mkdtemp(prefix='fightcade-', dir=repair_folder))
    for name in damaged:
        target = root/name
        previous = None
        if target.is_file():
            saved = backup/name
            saved.parent.mkdir(parents=True, exist_ok=True)
            shutil.copy2(target, saved)
            previous = digest(saved)
        target.parent.mkdir(parents=True, exist_ok=True)
        fd, stage_name = tempfile.mkstemp(prefix='fc2-repair-', suffix='.tmp', dir=target.parent)
        os.close(fd)
        staged = Path(stage_name)
        try:
            shutil.copyfile(root/REPAIR_SOURCES[name], staged)
            if digest(staged) != manifest[name]:
                raise ValueError('La copia de reparación no coincide con el paquete.')
            current = digest(target) if target.is_file() else None
            if current != previous:
                raise RuntimeError('Fightcade cambió mientras se reparaba. Cerrá la copia incluida y reintentá.')
            staged.replace(target)
        finally:
            staged.unlink(missing_ok=True)
    return True
