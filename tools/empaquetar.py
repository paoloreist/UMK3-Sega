"""Empaqueta la beta 1.0.0.7 desde las dependencias privadas verificadas."""
import argparse
import hashlib
import json
from pathlib import Path
import shutil
import subprocess
import tempfile

ROOT = Path(__file__).resolve().parents[1]
NSIS = ROOT / "installer"


def sha256(file):
    return hashlib.sha256(file.read_bytes()).hexdigest()


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--trabajo", type=Path, required=True, help="Carpeta UMK3-Port-Trabajo")
    parser.add_argument("--salida", type=Path, required=True)
    parser.add_argument("--verificar", action="store_true", help="Validar insumos sin compilar")
    args = parser.parse_args()
    trabajo = args.trabajo.resolve()
    output = args.salida.resolve()
    payload = trabajo / "FullMonty_Beta1_2026-12-18/payload"
    nsis = trabajo / "UMK3_Port_Nativo_PC_Beta1_2026-12-18/insumos/nsis-3.11/makensis.exe"
    online = trabajo / "chat_online_2026-12-18/publicacion/nsis/red_fc/UMK3Prototype.exe"
    overrides = {
        "Manual.pdf": ROOT / "docs/Manual.pdf",
        "FC2/MANIFEST.json": NSIS / "FC2/MANIFEST.json",
        "red_fc/UMK3Prototype.exe": online,
        "LEEME.txt": NSIS / "LEEME.txt",
    }
    manifest = json.loads((NSIS / "PAQUETE.json").read_text(encoding="utf-8"))
    count = 0
    for key, expected in manifest["files"].items():
        source = ROOT / "launcher" / key
        file = overrides.get(key, source if source.is_file() else payload / key)
        if not file.is_file() or sha256(file) != expected:
            raise ValueError("Falta un insumo o cambió su contenido en " + key)
        count += 1
    if not nsis.is_file() or not (payload.parent / "MusicaInstalador.exe").is_file():
        raise FileNotFoundError("Se necesitan NSIS 3.11 y MusicaInstalador.exe.")
    print("Archivos verificados", count)
    if args.verificar:
        return
    if output.exists():
        raise FileExistsError(output)
    output.parent.mkdir(exist_ok=True, parents=True)
    with tempfile.TemporaryDirectory(prefix="port-sega-") as tmp:
        folder = Path(tmp)
        for name in ["Unico.nsi", "quitar-archivos.nsh", "LEEME.txt", "PAQUETE.json",
                     "FC2/MANIFEST.json", "red_fc/UMK3Prototype.exe", "ajuste_red.py",
                     "cliente_port.py", "FC2/motor_ranked.py", "lanzador.py", "panel_fc.py"]:
            dest = folder / name
            dest.parent.mkdir(parents=True, exist_ok=True)
            origin = overrides.get(name, NSIS / name if (NSIS / name).is_file()
                                   else ROOT / "launcher" / name)
            shutil.copyfile(origin, dest)
        include = (NSIS / "instalar-archivos.nsh").read_text(encoding="utf-8")
        include = include.replace(r"..\docs\Manual.pdf", str(overrides["Manual.pdf"]))
        # Formar las rutas de las fuentes del lanzador ya verificadas.
        for file in (ROOT / "launcher").rglob("*.py"):
            name = str(file.relative_to(ROOT / "launcher"))
            include = include.replace(chr(36) + "{STAGE}\\" + name + '"', str(file) + '"')
        (folder / "instalar-archivos.nsh").write_text(include, encoding="utf-8")
        definitions = dict(VERSION="1.0.0.7", FILEVERSION="1.0.0.7", BETA="1", STAGE=payload,
                           TOOL=payload.parent, OUTFILE=output)
        config = "".join(f'!define {key} "{val}"\n' for key, val in definitions.items())
        (folder / "config.nsh").write_text(config, encoding="utf-8")
        subprocess.run([nsis, "/V2", "/INPUTCHARSET", "UTF8", "Unico.nsi"],
                       cwd=folder, check=True)
    print(output.name, sha256(output))


if __name__ == "__main__":
    main()
