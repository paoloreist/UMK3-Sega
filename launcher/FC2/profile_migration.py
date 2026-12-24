"""Migrate only GenZero's own profiles; never open provider account files."""
from pathlib import Path
import json,sqlite3,uuid,os
from network_migration import previous_installations
from user_profiles import Store,nick
def migrate(root,candidates=None):
 root=Path(root);target=root/'local/profiles.sqlite3'
 if target.exists():return 'kept-existing'
 sources=list(previous_installations()if candidates is None else candidates);preferred=[];fallback=[]
 # A fresh QA/default installation must not hide an older human profile.
 for source in sources:
  meaningful=False;source=Path(source);db=source/'local/profiles.sqlite3'
  try:
   if db.is_file():
    c=sqlite3.connect(db.resolve().as_uri()+'?mode=ro',uri=True)
    try:meaningful=bool(c.execute('SELECT 1 FROM matches LIMIT 1').fetchone()or c.execute("SELECT 1 FROM profiles WHERE lower(nick)!='jugador' LIMIT 1").fetchone())
    finally:c.close()
   elif(source/'preferencias.json').is_file():meaningful=nick(json.loads((source/'preferencias.json').read_text(encoding='utf-8')).get('nick','')).casefold()!='jugador'
  except (OSError,ValueError,sqlite3.Error):pass
  (preferred if meaningful else fallback).append(source)
 for source in preferred+fallback:
  source=Path(source)
  if source.resolve()==root.resolve():continue
  old=source/'local/profiles.sqlite3'
  if old.is_file():
   # Read-only SQLite backup includes committed WAL data, unlike copying files.
   target.parent.mkdir(parents=True,exist_ok=True);tmp=target.with_name('profiles-migration-'+uuid.uuid4().hex+'.sqlite3')
   try:
    original=sqlite3.connect(old.resolve().as_uri()+'?mode=ro',uri=True)
    try:
     if original.execute('PRAGMA user_version').fetchone()[0]!=1:continue
     dest=sqlite3.connect(tmp)
     try:original.backup(dest);assert dest.execute('PRAGMA integrity_check').fetchone()[0]=='ok'
     finally:dest.close()
    finally:original.close()
    if target.exists():return 'kept-existing'
    os.rename(tmp,target);return 'profiles-recovered'
   finally:
    if tmp.exists():tmp.unlink()
  preferences=source/'preferencias.json'
  if preferences.is_file():
   try:value=nick(json.loads(preferences.read_text(encoding='utf-8')).get('nick',''))
   except (ValueError,OSError):continue
   Store(root,value);return 'nick-recovered'
 return 'no-previous-profile'
