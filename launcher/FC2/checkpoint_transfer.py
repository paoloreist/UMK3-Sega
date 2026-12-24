"""Transfer an explicitly requested private P2P checkpoint in bounded messages."""
import base64
import binascii
import hashlib
import re

from recordings import STATE_SIZE

CHUNK = 3072


def describe(state, wins):
    if len(state) != STATE_SIZE or not state.startswith(b'GST@'):
        raise ValueError('El estado guardado no es compatible con GenZero.')
    return {'bytes': len(state), 'sha256': hashlib.sha256(state).hexdigest(), 'wins': wins}


class Download:
    def __init__(self, header):
        from live_score import valid_score
        if (not isinstance(header, dict) or set(header) != {'bytes', 'sha256', 'wins'}
                or header['bytes'] != STATE_SIZE or len(str(header['sha256'])) != 64
                or not re.fullmatch('[0-9a-f]{64}', str(header['sha256']))
                or not valid_score(header['wins'])):
            raise ValueError('La descripción del guardado no es válida.')
        self.header = header
        self.data = bytearray()

    def add(self, offset, encoded):
        remaining = STATE_SIZE - len(self.data)
        if (type(offset) is not int or offset != len(self.data) or remaining <= 0
                or not isinstance(encoded, str) or len(encoded) > CHUNK * 4 // 3):
            raise ValueError('Fragmento de guardado fuera de orden.')
        try:
            piece = base64.b64decode(encoded, validate=True)
        except (ValueError, binascii.Error) as error:
            raise ValueError('Fragmento de guardado inválido.') from error
        if len(piece) != min(CHUNK, remaining):
            raise ValueError('Tamaño inesperado del fragmento de guardado.')
        self.data.extend(piece)
        if len(self.data) == STATE_SIZE:
            state = bytes(self.data)
            if describe(state, self.header['wins']) != self.header:
                raise ValueError('El guardado recibido no coincide con el original.')
            return state
        return None
