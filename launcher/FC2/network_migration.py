"""Reuse this Windows user's encrypted saved networks; never auto-connect."""
from pathlib import Path
import json,os,winreg
import network_store

def previous_installations():
 if os.environ.get('GENZERO_QA_ISOLATED')=='1':return []
 paths=[]
 for version in range(69,36,-1):
  try:
   with winreg.OpenKey(winreg.HKEY_CURRENT_USER,r'Software\Microsoft\Windows\CurrentVersion\Uninstall\GenZeroFC'+str(version))as key:
    value=winreg.QueryValueEx(key,'InstallLocation')[0]
    if isinstance(value,str)and value:paths.append(Path(value))
  except OSError:pass
  local=os.environ.get('LOCALAPPDATA')
  if local:paths.append(Path(local)/('GenZero'+str(version)))
 return paths

def migrate(root,candidates=None):
 root=Path(root).resolve();target=root/'local/networks.dpapi'
 # Respect every existing destination, even one needing manual repair.
 if target.exists():return {'status':'kept-existing'}
 for source in previous_installations()if candidates is None else candidates:
  source=Path(source).resolve()
  if source==root:continue
  profile=source/'local/networks.dpapi'
  if not profile.is_file():continue
  try:
   records=network_store.load(source)
   if not records:continue
   data=profile.read_bytes()
  except (OSError,ValueError,RuntimeError):continue
  target.parent.mkdir(parents=True,exist_ok=True)
  try:
   with target.open('xb')as output:output.write(data)
  except FileExistsError:return {'status':'kept-existing'}
  result={'status':'recovered','source':str(source),'records':len(records),'auto_connect':False}
  (root/'local/network-migration.json').write_text(json.dumps(result,indent=2),encoding='utf-8')
  return result
 return {'status':'no-previous-networks'}
