"""Choose and negotiate a saved fight independently of the Kaillera connection."""
from continuity import Store, Preparation, ident


class RelayRestore:
    def __init__(self, root, profile, rom_sha1, rom):
        self.store = Store(root)
        self.profile = profile
        self.rom_sha1 = rom_sha1
        self.rom = rom

    def check(self, game_id, role):
        try:
            metadata = self.store.load(ident(game_id))[0]
        except (OSError, ValueError, KeyError, TypeError) as error:
            raise ValueError('No está disponible esa pelea guardada en esta PC.') from error
        if (metadata.get('provider') != 'Kaillera relay' or metadata.get('status') != 'paused'
                or metadata.get('profile') != self.profile or metadata.get('role') != role
                or metadata.get('rom_sha1') != self.rom_sha1):
            raise ValueError('El guardado requiere el mismo juego, perfil y lado.')

    def offer(self, game_id):
        self.check(game_id, 1)
        return self.store.offer(game_id)

    def answer(self, offer):
        if not isinstance(offer, dict):
            raise ValueError('Selección de guardado inválida.')
        game_id = ident(offer.get('id'))
        self.check(game_id, 2)
        return {'offer': self.store.offer(game_id), 'agreement': self.store.agree(game_id, offer)}

    def accept(self, game_id, value):
        if not isinstance(value, dict) or set(value) != {'offer', 'agreement'}:
            raise ValueError('La respuesta para retomar no es válida.')
        self.check(game_id, 1)
        agreement = self.store.agree(game_id, value['offer'])
        if agreement != value['agreement']:
            raise ValueError('El rival eligió otro punto de reanudación.')
        return agreement

    def prepare(self, agreement):
        return Preparation(self.store, agreement['id'], agreement, self.rom)
