"""Single local engine used by the launcher and the private Fightcade client."""
from pathlib import Path
from hashlib import sha256
import os
import subprocess

CLIENT = Path(__file__).resolve().parent
HOME = CLIENT.parent
ENGINE = "d5c10c528a8ecec1cc2ea43425e452508ab807e0d3a22e01359c35787dd078e7"
ROM = "75dd7e0c182a759a7e5beabbca7581ff11336c416fa4711804cf6f148fbc45c0"

def original():
    return CLIENT / "games/mortal_kombat/UMK3-USA-Original.bin"

def start(rom):
    player = HOME / "UMK3Prototype.exe"
    if not player.is_file() or player.resolve() != player or sha256(player.read_bytes()).hexdigest() != ENGINE:
        raise ValueError("No se encontró el motor local del port o cambió. Reinstalá el port.")
    if not rom.is_file() or rom.stat().st_size != 4194304 or sha256(rom.read_bytes()).hexdigest() != ROM:
        raise ValueError("No se encontró la ROM de UMK3 USA del port. Revisá la instalación.")
    env = {k: v for k, v in os.environ.items() if not k.upper().startswith(
        ("GENESIS_NET", "GENESIS_RB", "RNET_", "UMK3_QA", "LNG_", "GENZERO_", "UMK3_FC2_"))}
    env.update(UMK3_NATIVE_ONLY="1", GENESIS_INTERLEAVE_IRQ="1", GENESIS_IRQ_ANY_YIELD="1")
    return subprocess.Popen([str(player), str(rom), "--no-launcher"], cwd=HOME,
                            env=env, creationflags=subprocess.CREATE_NO_WINDOW)

