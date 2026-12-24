"""Count UMK3 match wins by replaying only inputs confirmed by GGPO."""
import hashlib
import json
from pathlib import Path
import time
import zipfile

from recordings import ABI, MAX_FRAMES, Player, STATE_SIZE, sha

STOCK_ROM = 'bf2da4a7ae7aa428b0b316581f65b280dc3ba356'
CHUNK = 120
MAX_BATCH = 480


def valid_score(value):
    return (isinstance(value, (list, tuple)) and len(value) == 2
            and all(type(n) is int and 0 <= n <= MAX_FRAMES for n in value))


class LiveScore:
    def __init__(self, root, directory, rom, base=(0, 0)):
        if not valid_score(base):
            raise ValueError('Marcador inicial inválido.')
        self.root = Path(root)
        self.directory = Path(directory)
        self.rom = Path(rom)
        self.wins = list(base)
        self.frames = 0
        self.pending = 0
        self.state = None
        self.next_poll = 0
        self.player = None
        self.disabled = False
        self.source = self.directory / 'record_inputs.bin'
        self.replay = self.directory / 'score_batch.ggr'
        self.exe_sha256 = sha((self.root / 'assets/emulator/Gens15MHZero.exe').read_bytes())

    def publish(self):
        from continuity import atomic
        atomic(self.directory / 'SCORE.json', {'frames': self.frames, 'wins': self.wins})
        temporary = self.directory / 'SCORE_TITLE.tmp'
        temporary.write_text(f'{self.wins[0]} {self.wins[1]}', encoding='ascii')
        temporary.replace(self.directory / 'SCORE_TITLE.txt')

    def poll(self):
        if self.disabled or time.monotonic() < self.next_poll:
            return
        self.next_poll = time.monotonic() + 0.2
        try:
            self.advance()
        except (ValueError, OSError, RuntimeError) as error:
            self.disabled = True
            self.close()
            (self.directory / 'SCORE_ERROR.txt').write_text(str(error), encoding='utf-8')

    def advance(self):
        if self.player:
            try:
                result = self.player.poll()
            except json.JSONDecodeError:
                return  # The worker is still writing its result.
            if not result:
                if self.player.proc is None:
                    raise RuntimeError('El lector de victorias se cerró antes de responder.')
                return
            if (result.get('status') != 'PASS' or not result.get('complete')
                    or result.get('frames') != self.pending or not valid_score(result.get('wins'))):
                raise ValueError('El lector de victorias devolvió un resultado incompleto.')
            self.state = (self.player.directory / 'end.gst').read_bytes()
            if len(self.state) != STATE_SIZE:
                raise ValueError('Estado del marcador incompleto.')
            self.wins = [old + new for old, new in zip(self.wins, result['wins'])]
            self.frames += self.pending
            self.close()
            self.publish()
        if not self.source.is_file():
            return
        executed = self.directory / 'progress.txt'
        if not executed.is_file():
            return
        sample = executed.read_text().strip().removeprefix('frames ')
        if not sample.isdecimal():
            return
        end = min(self.source.stat().st_size // 4, int(sample), self.frames + MAX_BATCH)
        count = end - self.frames
        if count < CHUNK:
            return
        state = self.state if self.state is not None else (self.directory / 'initial.gst').read_bytes()
        with self.source.open('rb') as inputs:
            inputs.seek(self.frames * 4)
            raw = inputs.read(count * 4)
        if len(raw) != count * 4:
            return
        meta = {'format': 'GenZeroReplay', 'version': 1, 'abi': ABI, 'frames': count,
                'rom_sha1': STOCK_ROM, 'exe_sha256': self.exe_sha256,
                'state_sha256': sha(state), 'inputs_sha256': hashlib.sha256(raw).hexdigest(),
                'final_state_sha256': None, 'complete': False, 'internal_analysis': True}
        with zipfile.ZipFile(self.replay, 'w') as archive:
            archive.writestr('meta.json', json.dumps(meta))
            archive.writestr('start.gst', state)
            archive.writestr('inputs.bin', raw)
        self.pending = count
        self.player = Player(self.root)
        self.player.start(self.replay, self.rom, hidden=True, fast=True)

    def close(self):
        if self.player:
            self.player.stop()
            self.player = None
        self.replay.unlink(missing_ok=True)
