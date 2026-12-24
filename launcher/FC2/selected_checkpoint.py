"""Explicit selection for providers which create a fresh external match ID."""
from pathlib import Path
import json,time,uuid
from continuity import Store,Preparation,atomic
def select(root,profile,game_id):
 store=Store(root);m=store.load(game_id)[0]
 if m['profile']!=profile:raise ValueError('La partida pertenece a otro perfil local.')
 atomic(Path(root)/'local/resume_selection.json',{'id':game_id,'profile':profile,'provider':m['provider'],'expires':time.time()+600})
def prepare(root,profile,provider,role,rom):
 p=Path(root)/'local/resume_selection.json'
 try:selection=json.loads(p.read_text())
 except FileNotFoundError:return None,None
 if selection.get('provider')!=provider or selection.get('profile')!=profile:return None,None
 if provider=='Fightcade':
  # Take the request once, even if starting this fight fails.
  request=p.with_name('resume_attempt_'+uuid.uuid4().hex+'.json')
  try:p.replace(request)
  except FileNotFoundError:return None,None
  try:selection=json.loads(request.read_text())
  finally:request.unlink(missing_ok=True)
  if selection.get('provider')!=provider or selection.get('profile')!=profile or selection.get('expires',0)<time.time():return None,None
 store=Store(root);m=store.load(selection['id'])[0]
 if m['profile']!=profile or m['role']!=role:raise ValueError('Para retomar, usá el mismo perfil y que cree la partida el mismo anfitrión.')
 agreement={'id':m['id'],'frames':m['frames'],'prefix_sha256':store.prefix(m['id'],m['frames'])}
 return m['id'],Preparation(store,m['id'],agreement,rom)
def consumed(root,game_id):
 p=Path(root)/'local/resume_selection.json'
 try:
  if json.loads(p.read_text()).get('id')==game_id:p.unlink()
 except FileNotFoundError:pass
def clear(root):
 p=Path(root)/'local/resume_selection.json'
 if p.exists():atomic(p,{})
