"""Exchange only bounded emulator options. Never send an INI or physical controls."""
import configparser
import json
from pathlib import Path
import re


FIELDS = {
    ('Graphics', 'Sprite limit'): ('Límite de sprites', 1),
    ('Sound', 'YM2612 Improvement'): ('Mejora YM2612', 0),
    ('Sound', 'DAC Improvement'): ('Mejora DAC', 0),
}
DEFAULT = {label: default for label, default in FIELDS.values()}


def validate(settings):
    if type(settings) is not dict or set(settings) != set(DEFAULT):
        raise ValueError('El rival envió ajustes de emulación incompatibles.')
    if any(type(value) is not int or value not in (0, 1) for value in settings.values()):
        raise ValueError('Valor inválido en los ajustes de emulación.')
    return dict(settings)


def host_settings(root, bindings=None):
    folder = 'MortalKombat' if bindings and Path(bindings).stem == 'Controles_mk' else 'GenZero'
    cfg = configparser.RawConfigParser(strict=False)
    cfg.read([root/'assets/Gens.cfg', root/'local'/folder/'Gens.cfg'], encoding='cp1252')
    settings = {}
    for (section, key), (label, default) in FIELDS.items():
        try:
            value = cfg.getint(section, key, fallback=default)
        except ValueError:
            value = default
        settings[label] = value if value in (0, 1) else default
    return settings


def apply(preset, settings):
    settings = validate(settings)
    section = None
    lines = []
    for line in preset.splitlines(keepends=True):
        match = re.fullmatch(r'\[([^\]]+)\]\s*', line)
        if match:
            section = match[1]
        key, separator, rest = line.partition('=')
        field = FIELDS.get((section, key))
        if field and separator:
            line = key + '=' + str(settings[field[0]]) + ('\n' if rest.endswith('\n') else '')
        lines.append(line)
    return ''.join(lines)


def read_session(session):
    path = session/'MATCH_SETTINGS.json'
    return validate(json.loads(path.read_text(encoding='utf-8'))) if path.exists() else dict(DEFAULT)
