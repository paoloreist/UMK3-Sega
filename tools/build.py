"""Compila los motores de Windows y ejecuta las pruebas aisladas del chat."""
import argparse
import concurrent.futures
import hashlib
import json
import os
from pathlib import Path
import shutil
import subprocess

ROOT = Path(__file__).resolve().parents[1]
PLAN = json.loads((ROOT / "tools/sources.json").read_text(encoding="utf-8"))
SYSTEM = ["user32", "gdi32", "winmm", "imm32", "ole32", "oleaut32", "version",
          "uuid", "setupapi", "ws2_32", "kernel32", "winspool", "shell32",
          "comdlg32", "advapi32", "iphlpapi", "bcrypt"]


def run(*args):
    cmd=[str(x) for x in args]
    if cmd[1:2] in (["cc"], ["c++"]):
        cmd[2:2]=["-target","x86_64-windows-gnu","-mcpu=baseline"]
    subprocess.run(cmd, check=True, cwd=ROOT, creationflags=subprocess.CREATE_NO_WINDOW)


def main():
    cli = argparse.ArgumentParser(description=__doc__)
    cli.add_argument("target", choices=["test", "local", "online", "all"])
    cli.add_argument("--zig", default="zig", help="Zig 0.13.0 para Windows x64")
    cli.add_argument("--sdl", type=Path, required=True, help="SDL2-devel 2.28.5 (VC)")
    cli.add_argument("--out", type=Path, default=ROOT / "build")
    cli.add_argument("--icono",type=Path,help="Recurso de Windows .res ya compilado")
    cli.add_argument("-j", type=int, default=3)
    args = cli.parse_args()
    icono = [args.icono.resolve()] if args.icono else []
    zig = shutil.which(args.zig)
    if not zig or os.name != "nt":
        cli.error("Se necesita Windows x64 y Zig 0.13.0.")
    out = args.out.resolve()
    if out == ROOT or out in ROOT.parents:
        cli.error("Elegí una carpeta de compilación aparte.")
    inc = args.sdl.resolve() / "include"
    lib = args.sdl.resolve() / "lib/x64"
    if not all(p.is_file() for p in (inc / "SDL.h", lib / "SDL2.lib", lib / "SDL2.dll")):
        cli.error("Faltan las cabeceras o las bibliotecas x64 de SDL2.")
    out.mkdir(parents=True, exist_ok=True)
    # Algunos módulos incluyen SDL.h y otros SDL2/SDL.h.
    for header in inc.glob("*.h"):
        target = out / "include/SDL2" / header.name
        target.parent.mkdir(parents=True, exist_ok=True)
        shutil.copyfile(header, target)
    includes = ["-I" + str(p) for p in [*PLAN["includes"], inc, out / "include"]]
    os.environ.update(SDL_AUDIODRIVER="dummy", SDL_VIDEODRIVER="dummy")
    if args.target in ("test", "all"):
        for name in ["wire_test", "input_test"]:
            exe = out / (name + ".exe")
            extra = [lib / "SDL2.lib", "-lgdi32"] if name == "input_test" else []
            if extra:
                shutil.copyfile(lib / "SDL2.dll", out / "SDL2.dll")
            run(zig, "cc", "-O2", "-UNDEBUG", *PLAN["defines"], *includes,
                "src/online/" + name + ".c", *extra, "-o", exe)
            run(exe)
    if args.target == "test":
        return

    modes = ["local", "online"] if args.target == "all" else [args.target]
    obj = out / "obj"
    obj.mkdir(exist_ok=True)
    common = PLAN["common"] + PLAN["network"]
    units = common + [p for mode in modes for p in PLAN[mode]]

    def compile_one(path):
        stem = Path(path).name
        dest = obj / (hashlib.sha256(path.encode()).hexdigest()[:12] + "-" + stem + ".obj")
        cpp = path.endswith(".cpp")
        flags = ["-O3", "-DNDEBUG", "-std=gnu++17" if cpp else "-std=gnu11"]
        net = path.startswith(("src/online/", "src/match/genesis_", "src/local/main.",
                               "src/local/genesis_netplay_"))
        if stem.startswith(("rnet_", "rbe_")):
            flags += ["-D_CRT_SECURE_NO_WARNINGS"]
        elif stem != "cadence54.c":
            flags += [f.replace("HAS_RECOMP_NET=0", "HAS_RECOMP_NET=1") if net else f
                      for f in PLAN["defines"]]
        if stem.startswith("trap47_part"):
            flags.append("-Dg_split_sp_popped=g_trap47_fixture_sp_popped")
        run(zig, "c++" if cpp else "cc", *flags, *includes, "-c", path, "-o", dest)
        return path, dest

    with concurrent.futures.ThreadPoolExecutor(max_workers=args.j) as pool:
        objects = dict(pool.map(compile_one, units))
    if "local" in modes:
        run(zig, "cc", "-O3", "-s", "-DNDEBUG", "-std=gnu11", "-D_CRT_SECURE_NO_WARNINGS",
            *includes, "src/controls_standalone.c",
            *[o for name,o in objects.items() if name.endswith(("/app_config.c","/gamepad.c","/local_relay.c","/local/input_map.c"))],
            *icono, lib / "SDL2.lib", *["-l" + x for x in SYSTEM], "-mwindows", "-o", out / "UMK3Controls.exe")
    for mode in modes:
        folder = out / mode
        folder.mkdir(exist_ok=True)
        exe = folder / "UMK3Prototype.exe"
        rsp = out / (mode + ".rsp")
        rsp.write_text("".join(f'"{objects[p].as_posix()}"\n' for p in common + PLAN[mode]),
                       encoding="utf-8")
        run(zig, "c++", "-O3", "-s", "-DNDEBUG", "@" + str(rsp), *icono, lib / "SDL2.lib",
            lib / "SDL2main.lib", *["-l" + x for x in SYSTEM], "-o", exe,
            "-Wl,--major-image-version,0,--minor-image-version,0")
        shutil.copyfile(lib / "SDL2.dll", folder / "SDL2.dll")
        print(mode, exe.name, hashlib.sha256(exe.read_bytes()).hexdigest())


if __name__ == "__main__":
    main()
