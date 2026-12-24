"""Private, profile-scoped spectator invitations. Never part of the installer."""
from pathlib import Path
import json,hashlib
from spectators import parse
from continuity import atomic
def path(root):return Path(root)/'local/observer_bookmarks.json'
def save(root,profile,code,rom):
 parse(code);p=path(root);p.parent.mkdir(parents=True,exist_ok=True)
 try:data=json.loads(p.read_text())
 except (OSError,ValueError):data={}
 data[str(profile)]={'code':code,'rom_sha1':hashlib.sha1(Path(rom).read_bytes()).hexdigest()};atomic(p,data)
def last(root,profile,rom):
 try:entry=json.loads(path(root).read_text())[str(profile)]
 except (OSError,ValueError,KeyError,TypeError):return None
 if entry.get('rom_sha1')!=hashlib.sha1(Path(rom).read_bytes()).hexdigest():raise ValueError('Elegí la misma ROM de la última partida observada.')
 parse(entry['code']);return entry['code']
def save_kaillera(root,profile,endpoint,game):
 p=Path(root)/'local/kaillera_bookmarks.json';p.parent.mkdir(parents=True,exist_ok=True)
 try:data=json.loads(p.read_text())
 except (OSError,ValueError):data={}
 data[str(profile)]={'endpoint':list(endpoint),'match':':'.join(game['name'].split()[:3])};atomic(p,data)
def kaillera(root,profile,endpoint):
 try:data=json.loads((Path(root)/'local/kaillera_bookmarks.json').read_text())[str(profile)]
 except (OSError,ValueError,KeyError,TypeError):return None
 return data.get('match')if data.get('endpoint')==list(endpoint)else None
