"""Instala la copia local suministrada junto al asistente. Sin red."""
from pathlib import Path
import hashlib,sys,os,zipfile,tempfile,json
root=Path(__file__).resolve().parent
def install(src):
    folder=root/'FC2'
    rel='games/mortal_kombat/UMK3-USA-Original.bin'
    arc='Fightcade/emulator/fbneo/roms/megadrive/umk3u.zip'
    expected=json.loads((folder/'MANIFEST.json').read_bytes())
    data=src.read_bytes()
    if len(data)!=4194304 or hashlib.sha256(data).hexdigest()!=expected[rel]:raise ValueError('ROM incorrecta')
    with tempfile.TemporaryDirectory(dir=root) as d:
        rom=Path(d)/'game.bin'
        rom.write_bytes(data)
        archive=Path(d)/'umk3u.zip'
        with zipfile.ZipFile(archive,'w') as z:
            entry=zipfile.ZipInfo('ultimate mortal kombat 3 (usa).bin',(2000,1,1,0,0,0))
            entry.create_system=0
            z.writestr(entry,data,compress_type=zipfile.ZIP_STORED)
        if hashlib.sha256(archive.read_bytes()).hexdigest()!=expected[arc]:raise ValueError('ZIP local incorrecto')
        for path,t in ((rom,folder/rel),(archive,folder/arc)):
            t.parent.mkdir(exist_ok=True,parents=True)
            if t.exists() and t.read_bytes()==path.read_bytes():continue
            if t.exists() and t==folder/rel:raise ValueError('Archivo local modificado')
            os.replace(path,t)
if __name__=='__main__':install(Path(sys.argv[1]))
