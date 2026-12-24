"""Local game catalogue and import of the exact UMK3 USA Genesis image."""
from pathlib import Path
import hashlib,json
from io import BytesIO
from zipfile import BadZipFile, ZipFile, ZIP_DEFLATED

FIGHTCADE_UMK3 = Path("Fightcade/emulator/fbneo/roms/megadrive/umk3u.zip")
class Catalog:
 def __init__(self,root):
  self.root=Path(root).resolve();data=json.loads((self.root/'games/catalog.json').read_text(encoding='utf-8'))
  if data.get('version')!=1 or not isinstance(data.get('games'),list):raise ValueError('Catálogo de juegos inválido.')
  self.games=data['games'];ids=set();titles=set()
  for g in self.games:
   if g['id']in ids or g['title']in titles:raise ValueError('Juego duplicado en el catálogo.')
   ids.add(g['id']);titles.add(g['title']);self.location(g)
 def location(self,game):
  p=(self.root/game['file']).resolve()
  if not p.is_relative_to(self.root/'games'):raise ValueError('Ruta fuera del catálogo.')
  return p
 def path(self,game):
  p=self.location(game)
  if not p.is_file():raise FileNotFoundError('Importá tu ROM de UMK3 USA para Sega Genesis.')
  data=p.read_bytes()
  if hashlib.sha1(data).hexdigest()!=game['sha1']:raise ValueError('La ROM de UMK3 USA no coincide. Volvé a importarla.')
  return p
 def named(self,title):return next((g for g in self.games if g['title']==title),self.games[0])

 def import_umk3(self, source):
  game=self.games[0]
  source=Path(source)
  rom_size=4*1024*1024
  if source.suffix.lower()=='.zip':
   try:
    with ZipFile(source) as archive:
     for entry in archive.infolist():
      if entry.file_size!=rom_size or entry.is_dir():continue
      data=archive.read(entry)
      if hashlib.sha1(data).hexdigest()==game['sha1']:break
     else:raise ValueError('El ZIP no contiene la ROM exacta de UMK3 USA para Sega Genesis.')
   except BadZipFile as error:raise ValueError('El ZIP de la ROM está dañado.') from error
  else:
   if source.stat().st_size!=rom_size:raise ValueError('Elegí el BIN de UMK3 USA para Sega Genesis.')
   data=source.read_bytes()
   if hashlib.sha1(data).hexdigest()!=game['sha1']:raise ValueError('La ROM no coincide con UMK3 USA original para Sega Genesis.')
  from install_policy45 import atomic
  target=self.location(game)
  atomic(target,data)
  self._prepare_fightcade_rom(data)
  return target

 def _prepare_fightcade_rom(self, data):
  target=self.root/FIGHTCADE_UMK3
  if target.exists():return
  archive=BytesIO()
  with ZipFile(archive,'w',compression=ZIP_DEFLATED) as output:
   output.writestr('ultimate mortal kombat 3 (usa).bin',data)
  from install_policy45 import atomic
  atomic(target,archive.getvalue())

 def recover_umk3(self, candidates=None):
  game=self.games[0]
  target=self.location(game)
  if target.exists():
   try:return self.path(game)
   except (OSError,ValueError):return None
  if candidates is None:
   from network_migration import previous_installations
   candidates=previous_installations()
  sources=[self.root/FIGHTCADE_UMK3]
  for folder in dict.fromkeys(candidates):
   sources.extend((Path(folder)/game['file'],Path(folder)/FIGHTCADE_UMK3))
  for source in sources:
   if not source.is_file():continue
   try:return self.import_umk3(source)
   except (OSError,ValueError,RuntimeError):continue
  return None
