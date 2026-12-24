"""TestGame del cliente abre el GenZero original, local yconmenus completos."""
from pathlib import Path
import sys
sys.path.insert(0,str(Path(__file__).resolve().parent))
import sys,time,json,shutil,hashlib,traceback,uuid
LAB=Path(__file__).resolve().parent;ROOT=LAB
sys.path.insert(0,str(LAB))
from protocol_route import parse,local_kind
BASE=ROOT
sys.path.insert(0,str(BASE))
from local_play import LocalPlay
def main():
 ticket=Path(sys.argv[1]);uri=parse(ticket.read_text(encoding='utf-8'));kind=local_kind(uri)
 if not kind:raise ValueError('La orden no es una prueba local.')
 qa=len(sys.argv)==3 and sys.argv[2]=='--qa';assert len(sys.argv)==2 or qa
 app=ROOT/'fc2_data'/('local_'+time.strftime('%Y%m%d_%H%M%S_')+uuid.uuid4().hex[:6]);app.mkdir(parents=True)
 for name in('assets','controls.lua','local_mk.lua','genzero_controls_v10.dll','genzero_video_v01.dll'):
  if(BASE/name).is_dir():shutil.copytree(BASE/name,app/name)
  else:shutil.copy2(BASE/name,app/name)
 delivery=ROOT
 bindings=delivery/'config/Controles_mk.cfg'
 if not bindings.exists():bindings=BASE/'config/Controles_mk.cfg'
 rom=BASE/'games/mortal_kombat/UMK3-USA-Original.bin'
 assert hashlib.sha1(rom.read_bytes()).hexdigest()=='bf2da4a7ae7aa428b0b316581f65b280dc3ba356'
 marker=ROOT/'fc2_data'/('local_video_'+app.name+'.json')
 player=LocalPlay(app,lease_root=ROOT);report={'status':'FAIL','mode':kind,'rollback':False,'public_match_tested':False,'app':str(app),'training_tools_ported':False}
 try:
  r=player.start(rom,bindings=bindings if bindings.exists()else None,hidden=qa,mk=True)
  report['process']=r;end=time.monotonic()+15
  while time.monotonic()<end and player.proc and not(player.directory/'LOCAL_READY.txt').exists():player.poll();time.sleep(.02)
  assert player.proc and(player.directory/'LOCAL_READY.txt').exists(),'GenZero no llego a LOCAL_READY'
  assert not(player.directory/'LOCAL_ERROR.txt').exists(),'Error local de controles'
  from video_capture import publish_local_fightcade
  publish_local_fightcade(marker,player.proc.pid,player.directory)
  report['local_ready']=True;report['status']='PASS'
  if qa:time.sleep(.5);player.close_owned()
  else:
   while player.proc:player.poll();time.sleep(.1)
 except Exception:report.update(status='FAIL',error=traceback.format_exc())
 finally:
  # The next local game may start immediately after this one releases its lease.
  # A unique marker avoids retiring the new game's PID on a delayed shutdown.
  if player.proc:player.close_owned()
  marker.unlink(missing_ok=True)
  ticket.with_suffix('.result.json').write_text(json.dumps(report,indent=2))
 print(json.dumps({k:v for k,v in report.items()if k not in('process',)},indent=2),flush=True)
 return 0 if report['status']=='PASS'else 1
if __name__=='__main__':sys.exit(main())
