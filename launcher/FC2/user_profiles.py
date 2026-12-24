"""Local identities and match history, independent from provider accounts.

SQLite transactions keep the UI and recorder processes consistent. IDs and schema
are exportable; these are local records, never an authenticated global ranking.
"""
from pathlib import Path
import hashlib,sqlite3,uuid,json,datetime
from contextlib import contextmanager

def now():return datetime.datetime.now(datetime.timezone.utc).isoformat()
def nick(value):
 if not isinstance(value,str)or not 1<=len(value.strip())<=24 or any(not c.isprintable()for c in value):raise ValueError('Nick: entre 1 y 24 caracteres imprimibles.')
 return value.strip()

RANKED_DETECTOR='FC2-peer-certified-set'

def ranked_score(session,meta):
 """Use a completed local FC2 certificate bound to this replay and player."""
 if (meta.get('transport')!='Fightcade' or not meta.get('complete') or
     meta.get('reason')!='ranked_complete' or meta.get('confirmation')!='peer-agreed-final-state-and-inputs'):
  return None
 try:
  def load(name):return json.loads((session/name).read_text(encoding='utf-8'))
  desc=load('descriptor.json')
  report=load('RANKED_RESULTS.json')
  if (desc['mode']!='fightcade-served' or desc['player']!=meta['local_player'] or
      load('PROFILE.json')['id']!=meta['local_profile_id'] or report.get('terminal') is not True or
      report.get('peer_send_receipt') is not True or report.get('official_send_attempted') is not True):
   return None
  frame,count,state,inputs,bus_hash=report['last_proof']
  if ((count,state,inputs)!=(meta['frames'],meta['final_state_sha256'],meta['inputs_sha256']) or
      not 0<count<=5184000 or type(frame)is not int or not 0<frame<=count or
      hashlib.sha256((session/'initial.gst').read_bytes()).hexdigest()!=meta['state_sha256']):
   return None
  bus=session/'rank_bus.bin'
  if bus.stat().st_size!=3*count:return None
  trace=bus.read_bytes()
  if hashlib.sha256(trace).hexdigest()!=bus_hash:return None
  from fc2_ranked import Timeline
  events=Timeline().update(trace)
  if not events or events!=report['events'] or max(events[-1]['scores'])!=desc['ranked']:return None
  return {'status':'verified','wins':events[-1]['scores'],'events':events,'frames':count,
          'detector':RANKED_DETECTOR}
 except (OSError,ValueError,KeyError,TypeError,IndexError):
  return None

def recover_ranked_history(c,root):
 records={}
 for ident,profile,path,meta_text,result_text in c.execute('SELECT id,profile,replay,meta,result FROM matches'):
  meta=json.loads(meta_text);old=json.loads(result_text)
  if meta.get('reason')=='ranked_complete' and meta.get('local_profile_id')==profile and old.get('detector')!=RANKED_DETECTOR:
   records[Path(path)]=(ident,meta,old)
 if not records:return
 for marker in (root/'fc2_data').glob('game_*/sessions/fightcade_*/RECORDING.json'):
  try:row=records.get(Path(json.loads(marker.read_text(encoding='utf-8'))['path']))
  except (OSError,ValueError,KeyError,TypeError):continue
  if row:
   ident,meta,old=row
   score=ranked_score(marker.parent,meta)
   if score:
    score['previous_result']=old
    c.execute('UPDATE matches SET result=? WHERE id=?',(json.dumps(score),ident))

class Store:
 def __init__(self,root,initial='Jugador'):
  self.path=Path(root)/'local/profiles.sqlite3';self.path.parent.mkdir(parents=True,exist_ok=True)
  with self.db()as c:
   c.executescript('''CREATE TABLE IF NOT EXISTS profiles(id TEXT PRIMARY KEY,nick TEXT NOT NULL UNIQUE COLLATE NOCASE,created TEXT NOT NULL);
CREATE TABLE IF NOT EXISTS settings(key TEXT PRIMARY KEY,value TEXT NOT NULL);
CREATE TABLE IF NOT EXISTS matches(id TEXT PRIMARY KEY,profile TEXT NOT NULL REFERENCES profiles(id),created TEXT NOT NULL,replay TEXT NOT NULL UNIQUE,meta TEXT NOT NULL,result TEXT NOT NULL);
PRAGMA user_version=1;''')
   c.execute('BEGIN IMMEDIATE')
   if not c.execute('SELECT 1 FROM profiles').fetchone():
    ident=str(uuid.uuid4());c.execute('INSERT INTO profiles VALUES(?,?,?)',(ident,nick(initial),now()));c.execute('INSERT OR REPLACE INTO settings VALUES(?,?)',('active',ident))
   if not c.execute("SELECT 1 FROM settings WHERE key='detector_revision44'").fetchone():
    for match_id,meta_text,result_text in c.execute('SELECT id,meta,result FROM matches').fetchall():
     meta=json.loads(meta_text);old=json.loads(result_text)
     if old.get('detector')=='UMK3-USA-native-postmatch-v1'and meta.get('complete')and meta.get('rom_sha1')=='bf2da4a7ae7aa428b0b316581f65b280dc3ba356':c.execute('UPDATE matches SET result=? WHERE id=?',(json.dumps({'status':'pending','wins':[0,0],'previous_result':old}),match_id))
    c.execute('INSERT INTO settings VALUES(?,?)',('detector_revision44','1'))
   if not c.execute("SELECT 1 FROM settings WHERE key='replay_attribution71'").fetchone():
    for match_id,profile,meta_text,result_text in c.execute('SELECT id,profile,meta,result FROM matches').fetchall():
     meta=json.loads(meta_text);old=json.loads(result_text)
     if meta.get('local_profile_id')!=profile:
      # Older viewers attributed imported games to the active profile, even when
      # the replay named someone else. Preserve the row and original evidence.
      status='unattributed'
     elif meta.get('complete') and old.get('status')=='incomplete':
      # The recorder closed a complete game; an interrupted viewing may have
      # overwritten its score. Recover only by replaying the registered inputs.
      status='pending'
     else:continue
     c.execute('UPDATE matches SET result=? WHERE id=?',(json.dumps({'status':status,'wins':[0,0],'previous_result':old}),match_id))
    c.execute('INSERT INTO settings VALUES(?,?)',('replay_attribution71','1'))
   if not c.execute("SELECT 1 FROM settings WHERE key='ranked_history71'").fetchone():
    recover_ranked_history(c,Path(root))
    c.execute('INSERT INTO settings VALUES(?,?)',('ranked_history71','1'))
 @contextmanager
 def db(self):
  c=sqlite3.connect(self.path,timeout=10);c.execute('PRAGMA foreign_keys=ON')
  try:
   with c:yield c
  finally:c.close()
 def profiles(self):
  with self.db()as c:return [dict(id=i,nick=n,created=d)for i,n,d in c.execute('SELECT id,nick,created FROM profiles ORDER BY created,id')]
 def active(self):
  with self.db()as c:
   row=c.execute("SELECT p.id,p.nick FROM profiles p JOIN settings s ON s.value=p.id WHERE s.key='active'").fetchone()
   if row is None:raise ValueError('Perfil activo inexistente.')
   return {'id':row[0],'nick':row[1]}
 def create(self,name):
  ident=str(uuid.uuid4())
  try:
   with self.db()as c:c.execute('INSERT INTO profiles VALUES(?,?,?)',(ident,nick(name),now()))
  except sqlite3.IntegrityError:raise ValueError('Ya existe un perfil con ese nick.')from None
  self.select(ident);return ident
 def select(self,ident):
  with self.db()as c:
   if not c.execute('SELECT 1 FROM profiles WHERE id=?',(ident,)).fetchone():raise ValueError('Perfil inexistente.')
   c.execute('INSERT OR REPLACE INTO settings VALUES(?,?)',('active',ident))
 def rename(self,ident,name):
  try:
   with self.db()as c:
    if c.execute('UPDATE profiles SET nick=? WHERE id=?',(nick(name),ident)).rowcount!=1:raise ValueError('Perfil inexistente.')
  except sqlite3.IntegrityError:raise ValueError('Ya existe un perfil con ese nick.')from None
 def record(self,replay,meta,profile=None,*,certified=None):
  profile=profile or meta.get('local_profile_id') or self.active()['id'];ident=str(uuid.uuid4())
  with self.db()as c:
   if meta.get('local_profile_id',profile)!=profile or not c.execute('SELECT 1 FROM profiles WHERE id=?',(profile,)).fetchone():
    raise ValueError('La pelea pertenece a otro perfil.')
   c.execute('INSERT OR IGNORE INTO matches VALUES(?,?,?,?,?,?)',(ident,profile,meta['created_utc'],str(Path(replay).resolve()),json.dumps(meta,ensure_ascii=False),json.dumps(certified or {'status':'pending','wins':[0,0]})))
   return c.execute('SELECT id FROM matches WHERE replay=?',(str(Path(replay).resolve()),)).fetchone()[0]
 def result(self,ident,result,*,only_pending=False):
  if result.get('status')not in ('pending','verified','observed','unsupported','incomplete','error'):raise ValueError('Resultado inválido.')
  wins=result.get('wins')
  if not isinstance(wins,list)or len(wins)!=2 or any(type(n)is not int or not 0<=n<=5184000 for n in wins):raise ValueError('Conteo de victorias inválido.')
  if result['status']not in('verified','observed')and wins!=[0,0]:raise ValueError('Una partida sin verificar no adjudica victorias ni derrotas.')
  if 'events'in result:
   events=result['events']
   if not isinstance(events,list)or len(events)>5184000 or any(not isinstance(e,dict)or type(e.get('frame'))is not int or not 0<=e['frame']<=0xffffffff or type(e.get('winner'))is not int or e['winner']not in(1,2)for e in events):raise ValueError('Eventos de victoria inválidos.')
   if [sum(e['winner']==side for e in events)for side in(1,2)]!=wins:raise ValueError('Los eventos no coinciden con el resultado.')
  with self.db()as c:
   c.execute('BEGIN IMMEDIATE')
   old=c.execute('SELECT result FROM matches WHERE id=?',(ident,)).fetchone()
   if not old:return
   old=json.loads(old[0])
   if old['status']=='unattributed' or old.get('detector')==RANKED_DETECTOR or (only_pending and old['status']!='pending'):return
   result=dict(result)
   if 'previous_result'in old:result['previous_result']=old['previous_result']
   c.execute('UPDATE matches SET result=? WHERE id=?',(json.dumps(result,ensure_ascii=False),ident))
 def history(self,profile=None):
  with self.db()as c:
   rows=c.execute('SELECT id,created,replay,meta,result FROM matches WHERE profile=? ORDER BY created DESC',(profile or self.active()['id'],)).fetchall()
  return [dict(id=i,created=d,replay=p,meta=json.loads(m),result=json.loads(r))for i,d,p,m,r in rows]
 def export(self,path):
  data={'schema':'GenZeroLocalProfiles','version':1,'exported_utc':now(),'profiles':[{**p,'matches':self.history(p['id'])}for p in self.profiles()]}
  Path(path).write_text(json.dumps(data,ensure_ascii=False,indent=2),encoding='utf-8')
 def statistics(self,profile=None):
  stats={'sessions':0,'wins':0,'losses':0,'observed_wins':0,'observed_losses':0,'pending':0,'incomplete':0,'unsupported':0}
  seen=set();sessions=set()
  for r in self.history(profile):
   status=r['result'].get('status');role=r['meta'].get('local_player');wins=r['result'].get('wins',[0,0])
   if status=='pending':stats['pending']+=1;continue
   if status=='incomplete':stats['incomplete']+=1;continue
   if status not in('verified','observed')or role not in(1,2)or len(wins)!=2:stats['unsupported']+=1;continue
   if any(type(n)is not int or n<0 for n in wins):stats['unsupported']+=1;continue
   prefix=''if status=='verified'else'observed_'
   group=r['meta'].get('continuity_id')or(r['meta'].get('created_utc'),r['meta'].get('inputs_sha256'),r['meta'].get('state_sha256'))
   if status=='verified'and group not in sessions:stats['sessions']+=1;sessions.add(group)
   events=r['result'].get('events')
   if events:
    for event in events:
     key=(group,event.get('frame'),event.get('winner'))
     if key in seen or type(event.get('frame'))is not int or event.get('winner')not in(1,2):continue
     seen.add(key);stats[prefix+('wins'if event['winner']==role else'losses')]+=1
   else:
    key=(group,r['meta'].get('segment_id',r['meta'].get('created_utc')),'legacy')
    if key not in seen:seen.add(key);stats[prefix+'wins']+=wins[role-1];stats[prefix+'losses']+=wins[2-role]
  return stats
