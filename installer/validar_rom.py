"""Validación local previa a cualquier cambio en la carpeta de destino."""
from pathlib import Path
import hashlib
import sys

def valid(path):
    try:
        return (path.is_file() and path.stat().st_size == 4194304
                and hashlib.sha256(path.read_bytes()).hexdigest() == "75dd7e0c182a759a7e5beabbca7581ff11336c416fa4711804cf6f148fbc45c0")
    except (ValueError, OSError):
        return False

if __name__ == "__main__":
    raise SystemExit(0 if len(sys.argv) == 2 and valid(Path(sys.argv[1])) else 4)
