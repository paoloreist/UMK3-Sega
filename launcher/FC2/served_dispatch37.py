"""Arranque aislado desde una URI legitima. --loopback es exclusivo de QA."""
from pathlib import Path
import sys
sys.path.insert(0,str(Path(__file__).resolve().parent))
import sys,json,time,uuid,subprocess,traceback
LAB=Path(__file__).resolve().parent;ROOT=LAB;PREV=LAB;BASE=LAB
sys.path.insert(0,str(LAB))
from protocol_route import parse
from owned_job import OwnedJob
def main():
 local=len(sys.argv)==4 and sys.argv[2] in ('--loopback','--loopback-lan');assert len(sys.argv)==2 or local
 ticket=Path(sys.argv[1]).resolve();uri=parse(ticket.read_text(encoding='utf-8-sig').strip())
 if local and not uri.split('/')[-1].startswith('GenZeroProbe-'):raise ValueError('QA requiere ID sintetico local')
 tag=time.strftime('%Y%m%d_%H%M%S_')+uuid.uuid4().hex[:6]
 box=LAB/'fc2_data'/('dispatch_'+tag);backend=box/'fbneo';backend.mkdir(parents=True)
 app=ROOT/'fc2_data'/('game_'+tag);app.mkdir(parents=True)
 from fc2_transport import coordinator, preserve_log
 cfg=backend/'backend.json'
 work=coordinator(ROOT,box,cfg,local,sys.executable)
 config={'app':str(app),'loopback':local,'fixture':sys.argv[3] if local else None,'coordinator_log':str(work/'fcade.log')}
 job=OwnedJob();p=None;result={'status':'FAIL','mode':'loopback'if local else'public','public_match_tested':False,'box':str(box)}
 lan=None
 try:
  from backend05 import request
  from fc2_lan import start
  command='quark:served,md_umk3u,'+uri.rsplit('/',1)[1]
  if not local or sys.argv[2]=='--loopback-lan':
   from port_bridge_files import write as atomic
   atomic(ROOT/'fc2_data/STARTUP57.json',{'stage':'connecting','message':'Buscando al rival en la red local para este desafío de Fightcade…'})
   lan=start(request(command,local),test=local,diagnostic=result)
  config['route']='lan' if lan else 'fightcade'
  if lan:
   config['native_lane']=lan.open_native_lane()
   atomic(ROOT/'fc2_data/STARTUP57.json',{'stage':'connecting','message':'Red local confirmada. Esperando la conexión de Fightcade…'})
  else:
   from port_bridge_files import write as atomic
   atomic(ROOT/'fc2_data/STARTUP57.json',{'stage':'connecting','message':'Buscando al rival por Internet con Fightcade…'})
  cfg.write_text(json.dumps(config))
  result['gameplay_route']=config['route']
  args=[sys.executable,str(ROOT/'backend05.py'),str(cfg),command] if lan else [str(work/'fcade.exe'),uri]
  p=subprocess.Popen(args,cwd=work,stdout=subprocess.DEVNULL,stderr=subprocess.DEVNULL,creationflags=subprocess.CREATE_NO_WINDOW);job.assign(p)
  warned=False
  while p.poll()is None:
   if not lan and not warned and (work/'fcade.log').is_file():
    from fc2_transport import connection_evidence
    if connection_evidence(work/'fcade.log')['peer_address_timeout']:
     warned=True
     if not (app/'sessions/native/pelea1').exists():
      atomic(ROOT/'fc2_data/STARTUP57.json',{'stage':'connecting','message':'Fightcade no recibió la dirección del rival. Intentando la conexión directa…'})
   time.sleep(.4)
  if not lan:
   from fc2_transport import connection_evidence
   result['coordinator']=connection_evidence(work/'fcade.log')
  output=backend/'GENZERO_RESULT.json'
  if not output.exists():raise RuntimeError('El coordinador de Fightcade no inició el port.')
  data=json.loads(output.read_text());assert data['status']=='PASS',data.get('error','Fallo de backend')
  result.update(status='PASS',backend=data)
 except Exception:
  result['error']=traceback.format_exc()
  if not lan and not (app/'sessions/native/pelea1').exists():
   from fc2_transport import connection_evidence,peer_timeout
   from port_bridge_files import write as atomic
   try:phase=json.loads((app/'sessions/native/enlace.json').read_bytes()).get('phase')
   except (OSError,ValueError):phase=None
   if phase in (None,'sdk') and any(connection_evidence(work/'fcade.log').values()):
    atomic(ROOT/'fc2_data/STARTUP57.json',{'stage':'error','message':peer_timeout(work/'fcade.log')})
 finally:
  if lan:
   result['lan_game_packets']={key:lan.stats[key] for key in ('game_sent','game_received')}
   result['lan_native_packets']={key:lan.stats.get(key,0) for key in ('native_sent','native_received')}
   lan.close()
  job.close()
  if p:p.wait(timeout=10)
  try:preserve_log(work,box)
  except OSError:pass
  result['launcher_registration_suppressed']=True
  (ticket.with_suffix('.result.json')).write_text(json.dumps(result,indent=2))
 print(json.dumps({'status':result['status'],'mode':result['mode']}),flush=True)
 return 0 if result['status']=='PASS'else 1
if __name__=='__main__':
 from game_lease import GameLease
 with GameLease(ROOT):sys.exit(main())
