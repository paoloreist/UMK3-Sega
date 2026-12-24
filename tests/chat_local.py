"""Prueba el chat con dos procesos locales, un perfil temporal y audio simulado."""
import argparse
import concurrent.futures
import os
from pathlib import Path
import re
import secrets
import socket
import subprocess
import sys
import tempfile

ROOT = Path(__file__).resolve().parents[1]


def free_pair():
    with socket.socket(socket.AF_INET, socket.SOCK_DGRAM) as a, \
            socket.socket(socket.AF_INET, socket.SOCK_DGRAM) as b:
        a.bind(("127.0.0.1", 0))
        b.bind(("127.0.0.1", 0))
        return a.getsockname()[1], b.getsockname()[1]


def main():
    cli = argparse.ArgumentParser(description=__doc__)
    cli.add_argument("rom", type=Path)
    cli.add_argument("--app", type=Path, required=True)
    args = cli.parse_args()
    app = args.app.resolve()
    if not (app / "conexion.py").exists():
        cli.error("Elegí la carpeta instalada de la beta con chat.")
    sys.path.insert(0, str(app))
    import conexion
    import ajuste_red
    rom = args.rom.resolve()
    if not conexion.valid_rom(rom):
        cli.error("Se requiere la ROM original de Genesis USA.")
    exe = ajuste_red.engine(app)
    ports = free_pair()
    token = secrets.token_hex(16)

    def player(slot):
        with tempfile.TemporaryDirectory(prefix="sega-chat-") as tmp:
            directory = Path(tmp)
            settings = directory / "settings.ini"
            settings.write_text("[audio]\nvolume=0\n[local]\nrelay_four_players=0\n")
            tape = directory / "pad.input"
            tape.write_text("WAIT 2000\n")
            env = conexion.game_env(slot, "127.0.0.1", ports[slot], "127.0.0.1",
                                    ports[1-slot], token, settings)
            env.update(ajuste_red.environment(dict(delay=2, preview=0, bundle=4, pred=8)))
            env.update(SDL_AUDIODRIVER="dummy", SDL_VIDEODRIVER="dummy",
                       SDL_RENDER_DRIVER="software", SDL_JOYSTICK_HIDAPI="0",
                       SDL_JOYSTICK_WGI="0", SDL_JOYSTICK_RAWINPUT="0",
                       SDL_XINPUT_ENABLED="0", SDL_DIRECTINPUT_ENABLED="0",
                       LOCALAPPDATA=tmp, APPDATA=tmp, LNG_SCRIPT="1", LNG_TEST_HIDDEN="1",
                       UMK3_QA_CHAT="1", UMK3_QA_LOOPBACK_TICKS="650")
            result = subprocess.run([exe, rom, "--no-launcher", "--max-frames", "1250",
                                     "--input-script", tape], env=env, cwd=directory,
                                    stdout=subprocess.PIPE, stderr=subprocess.STDOUT,
                                    timeout=90, creationflags=subprocess.CREATE_NO_WINDOW)
            log = result.stdout.decode(errors="replace")
            ok = (result.returncode == 0 and
                  len(re.findall(r"CHAT_QA received slot=\d valid=1 ", log)) == 2 and
                  len(re.findall(r"CHAT_QA ack slot=\d id=\d+ state=1", log)) == 2 and
                  log.count("CHAT_QA sent ") == 2 and "CHAT_QA overlay pixels=" in log and
                  "CHAT_QA input error" not in log and "PORT_NATIVE_MISS" not in log and
                  "desyncs=0 " in log and "valid=0" not in log and
                  re.search(r"PORT_Z80_EXECUTION total=\d+ native=\d+ interpreted=0 ", log) and
                  re.search(r"PORT_EXECUTION total=\d+ interpreted=0 ", log))
            if not ok:
                raise RuntimeError(f"P{slot+1} falló la prueba de chat. Código {result.returncode}.")
            return f"P{slot+1} · 2 enviados, 2 confirmados, 2 recibidos. Sin desincronización."

    with concurrent.futures.ThreadPoolExecutor(max_workers=2) as pool:
        for report in pool.map(player, (0, 1)):
            print(report)


if __name__ == "__main__":
    main()
