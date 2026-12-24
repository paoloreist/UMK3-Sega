"""Arranque aislado desde una URI legitima. --loopback es exclusivo de QA."""
from pathlib import Path
import sys
sys.path.insert(0,str(Path(__file__).resolve().parent))
import sys,json,time,uuid,shutil,hashlib,socket,subprocess,traceback
LAB=Path(__file__).resolve().parent;ROOT=LAB;PREV=LAB;BASE=LAB
sys.path.insert(0,str(LAB))
from protocol_route import parse
from owned_job import OwnedJob
def main():
 local=len(sys.argv)==4 and sys.argv[2] in ('--loopback','--loopback-lan');assert len(sys.argv)==2 or local
 ticket=Path(sys.argv[1]).resolve();uri=parse(ticket.read_text(encoding='utf-8-sig').strip())
 if local and not uri.split('/')[-1].startswith('GenZeroProbe-'):raise ValueError('QA requiere ID sintetico local')
 build=BASE
 tag=time.strftime('%Y%m%d_%H%M%S_')+uuid.uuid4().hex[:6]
 box=LAB/'fc2_data'/('dispatch_'+tag);backend=box/'fbneo';backend.mkdir(parents=True)
 app=ROOT/'fc2_data'/('game_'+tag);app.mkdir(parents=True)
 baseapp=ROOT
 for name in('assets','fc2_bridge.dll','fc2_ggponet_loopback.dll','fc2_ggponet_original.dll','genzero_ggpo_v08.dll','genzero_controls_v10.dll','genzero_video_v01.dll','fightcade_session.lua','controls.lua','fc2_ranked.py','fc2_detector.py','soft_hold48.py','soft_hold48.lua'):
  if(baseapp/name).is_dir():shutil.copytree(baseapp/name,app/name)
  else:shutil.copy2(baseapp/name,app/name)
 from user_profiles import Store
 from profile_migration import migrate
 migrate(ROOT)
 (app/'OWNER_ROOT.json').write_text(json.dumps({'root':str(ROOT),'profile':Store(ROOT).active()['id']}))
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
   from continuity import atomic
   atomic(ROOT/'fc2_data/STARTUP57.json',{'stage':'connecting','message':'Buscando al rival en la red local para este desafío de Fightcade…'})
   lan=start(request(command,local),test=local,diagnostic=result)
  config['route']='lan' if lan else 'fightcade'
  cfg.write_text(json.dumps(config))
  result['gameplay_route']=config['route']
  args=[sys.executable,str(ROOT/'backend05.py'),str(cfg),command] if lan else [str(work/'fcade.exe'),uri]
  p=subprocess.Popen(args,cwd=work,stdout=subprocess.DEVNULL,stderr=subprocess.DEVNULL,creationflags=subprocess.CREATE_NO_WINDOW);job.assign(p)
  while p.poll()is None:
   time.sleep(.1)
  output=backend/'GENZERO_RESULT.json'
  if not output.exists():raise RuntimeError('El coordinador no inicio GenZero; diagnostico en la copia privada del launcher.')
  data=json.loads(output.read_text());assert data['status']=='PASS',data.get('error','Fallo de backend')
  result.update(status='PASS',backend=data)
 except Exception:result['error']=traceback.format_exc()
 finally:
  if lan:
   result['lan_game_packets']={key:lan.stats[key] for key in ('game_sent','game_received')}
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
