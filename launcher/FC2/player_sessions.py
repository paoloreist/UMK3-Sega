"""Control only a running Fightcade player owned by this installation."""
from pathlib import Path
import json,time
_cache={}
from observer_processes import matches
def active(root,fresh=False,include_paused=True):
 root=Path(root).resolve();found=[];key=str(root)+str(include_paused);now=time.monotonic()
 if not fresh and key in _cache and now-_cache[key][0]<.3:return list(_cache[key][1])
 for p in(root/'fc2_data').glob('player_active_*.json'):
  try:
   data=json.loads(p.read_text());d=Path(data['directory']).resolve();pid=data['pid']
   if type(pid)is not int or pid<=0 or d.parent.name!='sessions'or not d.name.startswith('fightcade_'):continue
   if not(d.is_relative_to(root/'fc2_data')or d.is_relative_to(root/'sessions')):continue
   if matches(pid,d/'gens/Gens15MHZero.exe')and(include_paused or not(d/'PAUSED48.json').exists()):found.append((pid,d))
  except (OSError,ValueError,KeyError,TypeError):continue
 _cache[key]=(now,found);return found
def pause(root):
 found=active(root,True)
 for _,d in found:(d/'SOFT_PAUSE_REQUEST55.txt').write_text('pause and preserve')
 return len(found)

def return_active(root):
 found=active(root,True)
 requested=0
 from user_profiles import Store
 profile=Store(root).active()['id']
 for _,d in found:
  try:
   if json.loads((d/'PROFILE.json').read_text())['id']!=profile:continue
  except (OSError,ValueError,KeyError):continue
  if(d/'SOFT_STATE48.json').exists()or(d/'PAUSED48.json').exists()or(d/'PAUSE_REQUEST.txt').exists():
   (d/'RETURN_REQUEST48.txt').write_text('owner selected Resume')
   requested+=1
 return requested

def stop(root):
 found=active(root,True)
 for _,d in found:(d/'STOP_REQUEST48.txt').write_text('owner ended match')
 return len(found)

def force_close(root):
 from observer_processes import terminate_owned
 return sum(terminate_owned(pid,d/'gens/Gens15MHZero.exe') for pid,d in active(root,True))
