"""Entrada propia para quark:served; no login, catalogo ni desafios a terceros."""
from pathlib import Path
import sys
sys.path.insert(0,str(Path(__file__).resolve().parent))
import sys,re,json,time,traceback,hashlib
LAB=Path(__file__).resolve().parent;ROOT=LAB
BASE=ROOT
sys.path.insert(0,str(BASE))
from fightcade_session import Session
def request(argument,loopback):
 if not isinstance(argument,str)or len(argument)>512:raise ValueError('Orden demasiado larga.')
 fields=argument.split(',')
 if len(fields)!=6 or fields[:2]!=['quark:served','md_umk3u']:raise ValueError('Solo UMK3 Genesis USA, sesion served.')
 match,port,delay,ranked=fields[2:]
 if not re.fullmatch(r'[A-Za-z0-9_:-][A-Za-z0-9_.:-]{0,125}\.[01]',match):raise ValueError('Identificador Fightcade invalido.')
 from fc2_arguments import numeric_controls
 port,delay,ranked=numeric_controls(port,delay,ranked,ROOT)
 # Ranked results pass the peer-certified stock-ROM detector pipeline in Session.
 return {'version':1,'mode':'fightcade-loopback-handoff'if loopback else'fightcade-served','server_port':port,'player':int(match[-1])+1,'match_id':match,'frames':600 if loopback else None,'delay':delay,'ranked':ranked}
def main():
 config_path=Path(sys.argv[1]).resolve();cfg=json.loads(config_path.read_text());output=config_path.parent/'GENZERO_RESULT.json'
 report={'status':'FAIL','public_connection_tested':False};s=None
 try:
  d=request(sys.argv[2],cfg['loopback']);app=Path(cfg['app']);rom=BASE/'games/mortal_kombat/UMK3-USA-Original.bin'
  assert hashlib.sha1(rom.read_bytes()).hexdigest()=='bf2da4a7ae7aa428b0b316581f65b280dc3ba356'
  fixture=Path(cfg['fixture'])if cfg['loopback']else None
  owner=json.loads((app/'OWNER_ROOT.json').read_text())if(app/'OWNER_ROOT.json').exists()else{'root':str(app)}
  from user_profiles import Store
  from selected_checkpoint import prepare
  profile=owner.get('profile')or Store(owner['root']).active()['id'];resume_id,preparation=(None,None) if d.get('ranked') else prepare(owner['root'],profile,'Fightcade',d['player'],rom)
  if preparation:
   deadline=time.monotonic()+max(45,min(1800,preparation.frames/100))
   try:
    while not preparation.poll()and not preparation.error and time.monotonic()<deadline:time.sleep(.02)
    if not preparation.result:raise RuntimeError(preparation.error or'No se pudo recuperar la partida guardada.')
    fixture=preparation.path
   finally:preparation.close()
  s=Session(app);s.coordinator_log=cfg.get('coordinator_log');s.gameplay_route=cfg.get('route','fightcade');s.start(d,rom,fixture=fixture,scripted=cfg['loopback'],hidden=cfg['loopback'],bindings=BASE/'config/Controles_mk.cfg',continuity_id=resume_id)
  end=time.monotonic()+75 if cfg['loopback']else float('inf')
  while s.proc and time.monotonic()<end:
   s.poll()
   if s.error:raise RuntimeError(s.error)
   time.sleep(.005)
  assert s.result and not s.proc,'La sesion no termino'
  assert 'error'not in s.result,s.result
  report.update(status='PASS',directory=str(s.directory),result=s.result,mode=d['mode'])
 except Exception:report['error']=traceback.format_exc()
 finally:
  if s:s.close()
  output.write_text(json.dumps(report,indent=2));print(json.dumps(report,indent=2),flush=True)
 return 0 if report['status']=='PASS'else 1
if __name__=='__main__':sys.exit(main())
