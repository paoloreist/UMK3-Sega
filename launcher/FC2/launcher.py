"""Local Windows technical prototype. Never edits the user's emulator or ROM."""
from pathlib import Path
import sys
sys.path.insert(0,str(Path(__file__).resolve().parent))
import contextlib,select
import argparse,hashlib,ipaddress,json,re,shutil,socket,subprocess,time,sys
HERE=Path(__file__).resolve().parent;ROOT=HERE.parent
EXE_SHA='1fabd13fd01af572fd9b24d9c49d6fe5692bbeb3124e855b3f8c061a94560232'
ROM_SHA='2365d94791e4cc5ba3e9c732974166b652bf951b'
def sha(path,kind='sha256'):return hashlib.new(kind,Path(path).read_bytes()).hexdigest()
def lua(x):
 if x is None:return'nil'
 if isinstance(x,bool):return'true'if x else'false'
 if isinstance(x,(int,float)):return str(x)
 if isinstance(x,str):return json.dumps(x,ensure_ascii=True)
 if isinstance(x,list):return'{'+','.join(map(lua,x))+'}'
 return'{'+','.join('['+lua(k)+']='+lua(v)for k,v in x.items())+'}'
def exchange_identity(player,local_port,peer_ip,peer_port,identity,timeout=60,keep_open=False):
 """TCP control channel on the same numeric port used by GGPO UDP.
 Both validate before entering emulation; no game bytes are transferred.
 """
 if player==1:
  listener=socket.socket(socket.AF_INET,socket.SOCK_STREAM)
  try:
   listener.bind(('',local_port));listener.listen(1);listener.settimeout(timeout);conn,_=listener.accept()
  finally:listener.close()
 else:
  started=time.monotonic()
  while True:
   try:conn=socket.create_connection((peer_ip,peer_port),timeout=2);break
   except OSError:
    if time.monotonic()-started>=timeout:raise TimeoutError('No se pudo conectar con P1.')
    time.sleep(.2)
 with (contextlib.nullcontext(conn) if keep_open else conn):
  conn.settimeout(timeout);conn.sendall((json.dumps({'player':player,'identity':identity})+'\n').encode())
  buf=b''
  while b'\n'not in buf:
   part=conn.recv(4096)
   if not part:raise RuntimeError('El peer cerro la verificacion.')
   buf+=part
   if len(buf)>16384:raise RuntimeError('Respuesta de identidad demasiado grande.')
  line,tail=buf.split(b'\n',1);remote=json.loads(line)
  ok=remote.get('player')==3-player and remote.get('identity')==identity
  conn.sendall(b'OK\n'if ok else b'MISMATCH\n')
  ack=tail
  while b'\n'not in ack:
   part=conn.recv(256)
   if not part:break
   ack+=part
  if not ok or ack.split(b'\n')[0]!=b'OK':
   conn.close();raise RuntimeError('Identidad incompatible: ROM, estado, DLL, preset o jugador distintos.')
 return (remote,conn)if keep_open else remote
def main():
 p=argparse.ArgumentParser(description='GenZero + GGPO experimental; P1 y P2 usan su mando local P1 de Gens.')
 p.add_argument('--soft-hold',action='store_true')
 p.add_argument('--keep-waiting',action='store_true')
 p.add_argument('--defer-record',action='store_true');p.add_argument('--no-record',action='store_true');p.add_argument('--record-transport',default='P2P',choices=['P2P','Radmin','Kaillera','Normal con relay']);p.add_argument('--record-p1',default='P1');p.add_argument('--record-p2',default='P2')
 p.add_argument('--player',type=int,choices=[1,2]);p.add_argument('--peer');p.add_argument('--local-port',type=int);p.add_argument('--peer-port',type=int);p.add_argument('--control-port',type=int)
 p.add_argument('--scene',choices=['boot','1vs1','2vs2','menu'],default='1vs1');p.add_argument('--run');p.add_argument('--frames',type=int);p.add_argument('--scripted',action='store_true');p.add_argument('--hidden',action='store_true');p.add_argument('--rom');p.add_argument('--bindings');p.add_argument('--lobby-dir');p.add_argument('--state',help='QA: estado exacto de la ROM elegida')
 p.add_argument('--match-settings')
 a=p.parse_args()
 if a.player is None:a.player=int(input('Jugador local (1 o 2): '))
 if not a.peer:a.peer=input('IPv4 del otro equipo (127.0.0.1 para misma PC): ').strip()
 if a.player not in [1,2]:raise ValueError('Jugador debe ser1o2.')
 ip=ipaddress.IPv4Address(a.peer)
 if a.local_port is None:a.local_port=19730+a.player-1 if ip.is_loopback else 19730
 if a.peer_port is None:a.peer_port=19732-a.player if ip.is_loopback else 19730
 if ip.is_multicast or ip.is_unspecified or int(ip)==0xffffffff:raise ValueError('Usar IPv4 unicast del peer.')
 if not(1024<=a.local_port<=65535 and 1024<=a.peer_port<=65535):raise ValueError('Puertos1024..65535.')
 if ip.is_loopback and a.local_port==a.peer_port:raise ValueError('En mismaPC usar dos puertosUDP distintos, intercambiados entreP1/P2.')
 if a.frames is not None and not(1<=a.frames<=100000):raise ValueError('Limite de frames invalido.')
 if a.scripted and a.frames is None:raise ValueError('Modo automatizado requiere --frames.')
 run=a.run or time.strftime('manual_%Y%m%d_%H%M%S')+'_p'+str(a.player)
 if not re.fullmatch(r'[A-Za-z0-9_]+',run):raise ValueError('Nombre de sesion invalido.')
 QA=HERE/'sessions'/run;GENS=QA/'gens'
 assets=HERE/'assets'
 ref=assets/'emulator'if assets.exists()else ROOT/'investigacion_gens_rollback_2026-10-25_v01/genzero_referencia'
 dll=HERE/'genzero_ggpo_v08.dll';rom=ROOT/'usa_special_modern_v27/Modern-Ultimate-Mortal-Kombat-3-v0.27.bin'
 if a.rom:rom=Path(a.rom).resolve()
 assert sha(ref/'Gens15MHZero.exe')==EXE_SHA,'GenZero incompatible'
 if a.scene!='boot'and not a.state:assert sha(rom,'sha1')==ROM_SHA,'Los fixtures requieren Modern27 exacta.'
 else:
  data=rom.read_bytes();assert len(data)>=512 and data[0x100:0x104]==b'SEGA','Elegir ROM Genesis BIN sin cabecera SMD.'
 slot={'boot':None,'1vs1':1,'2vs2':0,'menu':2}[a.scene];state=ROOT/'usa_special_modern_v27/estados'/('Modern-Ultimate-Mortal-Kombat-3-v0.gs'+str(slot))if slot is not None else None
 if a.state:state=Path(a.state).resolve();slot=1
 preset=(assets/'Gens.cfg'if assets.exists()else ROOT/'usa_special_modern_v27/qa/gens/Gens.cfg').read_text()
 from match_settings import DEFAULT, apply,validate
 settings=validate(json.loads(a.match_settings)) if a.match_settings is not None else dict(DEFAULT)
 preset=apply(preset,settings)
 identity={'protocol':'GenZero-GGPO-v06','exe':EXE_SHA,'rom':sha(rom,'sha1'),'state':sha(state)if state else 'power_on','dll':sha(dll),'preset':hashlib.sha256(preset.encode()).hexdigest(),'pad':'6button/6button','nominal_hz':60,'scripted':a.scripted,'frames':a.frames}
 GENS.mkdir(parents=True,exist_ok=False)
 from user_profiles import Store
 (QA/'MATCH_SETTINGS.json').write_text(json.dumps(settings),encoding='utf-8')
 (QA/'PROFILE.json').write_text(json.dumps(Store(HERE).active()))
 for f in ref.iterdir():
  if f.is_file():shutil.copy2(f,GENS/f.name)
 shutil.copy2(rom,QA/'game.bin')
 cfg=preset.replace('@SESSION@',QA.as_posix()).replace((ROOT/'usa_special_modern_v27/qa').as_posix(),QA.as_posix())
 # Only physical local P1 bindings are imported; simulation settings are shared separately.
 user_cfg=Path(a.bindings)if a.bindings else HERE/'config/Controles.cfg'if(HERE/'config/Controles.cfg').exists()else Path.home()/'Desktop/Gens15MHZero/Gens15MHZero/Gens.cfg'
 if user_cfg.exists():
  bindings=dict(re.findall(r'^(P1\.(?:Up|Down|Left|Right|A|B|C|X|Y|Z|Start|Mode))=(.*)$',user_cfg.read_text(errors='replace'),re.M))
  cfg=re.sub(r'^(P1\.[A-Za-z]+)=(.*)$',lambda m:m[1]+'='+bindings.get(m[1],m[2]),cfg,flags=re.M)
 (GENS/'Gens.cfg').write_text(cfg)
 if state:shutil.copy2(state,QA/('game.gs'+str(slot)))
 (QA/'IDENTITY.json').write_text(json.dumps(identity,indent=2))
 control=None
 print('Verificando identidad con el otro jugador...',flush=True)
 try:
  if a.lobby_dir:
   assert Path(a.lobby_dir).resolve()==QA.resolve(),'Control local fuera de la sesión.'
   room=json.loads((QA/'CONTROL.json').read_text(encoding='utf-8'))
   assert room['rom']==sha(rom,'sha1')and room['player']==a.player and room['peer']==a.peer,'Control de sala diferente.'
   remote={'via':'lobby','id':room['id']}
  else:remote,control=exchange_identity(a.player,a.local_port,a.peer,a.control_port or a.peer_port,identity,keep_open=True)
 except Exception as e:
  (QA/'HANDSHAKE_ERROR.txt').write_text(str(e));raise
 (QA/'HANDSHAKE.json').write_text(json.dumps({'status':'PASS','remote':remote},indent=2))
 conf={'observer_dll':(HERE/'genzero_observer44.dll').as_posix(),'video_dll':(HERE/'genzero_video_v01.dll').as_posix(),'root':QA.as_posix()+'/','rom':(QA/'game.bin').as_posix(),'dll':dll.as_posix(),'slot':slot,'local_port':a.local_port,'peer_port':a.peer_port,'player':a.player,'controls_codes':__import__('controls').read_profile(user_cfg)if user_cfg.exists()else None,'controls_dll':(HERE/'genzero_controls_v10.dll').as_posix(),'controls_lua':(HERE/'controls.lua').as_posix(),'ip':list(map(int,str(ip).split('.'))),'frames':a.frames,'scripted':a.scripted,'recording':True,'keep_waiting':a.keep_waiting,'managed':bool(a.lobby_dir),'soft_lua':(HERE/'soft_hold48.lua').as_posix()if a.soft_hold else None}
 from live_score import LiveScore, STOCK_ROM, valid_score
 scorer=None
 try:analyze=json.loads((HERE/'preferencias.json').read_text(encoding='utf-8')).get('replay_analysis','1')!='0'
 except (OSError,ValueError,AttributeError):analyze=True
 if analyze and identity['rom']==STOCK_ROM:
  try:
   base=[0,0]
   seed=state.with_name('SCORE_READY.json') if state else None
   if seed and seed.is_file():
    payload=json.loads(seed.read_text())
    if payload.get('sha256')==sha(state) and valid_score(payload.get('wins')):base=payload['wins']
   (QA/'SCORE_BASE.json').write_text(json.dumps(base))
   scorer=LiveScore(HERE,QA,rom,base)
   scorer.publish()
   conf['score_title']=True
  except (OSError,ValueError):scorer=None
 (QA/'session.lua').write_text((HERE/'session.lua').read_text().replace('SESSION_CONFIG',lua(conf)))
 st=subprocess.STARTUPINFO();st.dwFlags|=subprocess.STARTF_USESHOWWINDOW;st.wShowWindow=0 if a.hidden else 1
 env=__import__('os').environ.copy();env['GENZERO_REPLAY_FILE']=str(QA/'record_inputs.bin');env['GENZERO_PAUSE_REQUEST']=str(QA/'PAUSE_REQUEST.txt');env['GENZERO_WAIT_CLOSE']=str(QA/'CLOSE_WAITER.txt')
 exe=GENS/'Gens15MHZero.exe';child=subprocess.Popen([str(exe),str(QA/'game.bin'),'-lua',str(QA/'session.lua')],cwd=GENS,env=env,startupinfo=st,creationflags=subprocess.CREATE_NO_WINDOW)
 (QA/'PROCESS.json').write_text(json.dumps({'pid':child.pid,'exe':str(exe)},indent=2));print('GenZero propio PID',child.pid,flush=True)
 sent_ready=False;ready_buffer=b'';released=False;peer_closed=False;native_close_at=None
 try:
  while child.poll()is None:
   if (QA/'PAUSE_REQUEST.txt').exists():
    if native_close_at is None:native_close_at=time.monotonic()+8
    if time.monotonic()>=native_close_at:break
   if scorer:scorer.poll()
   if a.lobby_dir:
    if(QA/'DONE.txt').exists()or(QA/'ERROR.txt').exists():break
    time.sleep(.01);continue
   if(QA/'NETREADY.txt').exists()and not sent_ready:
    control.sendall(('READY '+sha(QA/'initial.gst')+'\n').encode());sent_ready=True
   if select.select([control],[],[],0)[0]and not peer_closed:
    part=control.recv(256)
    if not part:
     peer_closed=True;(QA/'PEER_CLOSED.txt').write_text('peer control channel closed')
    else:ready_buffer+=part
   if sent_ready and b'\n'in ready_buffer and not released:
    expected=('READY '+sha(QA/'initial.gst')).encode()
    if ready_buffer.split(b'\n')[0]!=expected:raise RuntimeError('Estado inicial diferente entre los dos GenZero.')
    (QA/'STARTGO.txt').write_text('both GGPO engines ready, full initial state identical');released=True
   if(QA/'DONE.txt').exists()or(QA/'ERROR.txt').exists():break
   time.sleep(.01)
 except KeyboardInterrupt:pass
 finally:
  if scorer:scorer.close()
  if control:control.close()
  if a.keep_waiting and native_close_at is None and(QA/'WAIT_RECONNECT.txt').exists()and(QA/'DONE.txt').exists():
   if not a.no_record and not a.defer_record:
    try:__import__('recordings').finalize(HERE,QA,rom,a.record_transport,(a.record_p1,a.record_p2))
    except Exception as e:(QA/'RECORDING_ERROR.txt').write_text(str(e))
   while child.poll()is None and not(QA/'RELEASE_WAIT.txt').exists()and not(QA/'CLOSE_WAITER.txt').exists():time.sleep(.05)
  if child.poll()is None:
   child.terminate()
   try:child.wait(timeout=5)
   except subprocess.TimeoutExpired:child.kill();child.wait(timeout=5)
  result={'pid':child.pid,'exit_code':child.returncode,'completed':(QA/'DONE.txt').exists(),'error':(QA/'ERROR.txt').read_text()if(QA/'ERROR.txt').exists()else None}
  (QA/'PROCESS_CLOSED.json').write_text(json.dumps(result,indent=2));print(json.dumps(result,indent=2),flush=True)
 if not a.no_record and not a.defer_record and not(QA/'RECORDING.json').exists():
  try:
   import recordings
   saved=recordings.finalize(HERE,QA,rom,a.record_transport,(a.record_p1,a.record_p2))
   if saved:print('RECORDING_SAVED',saved,flush=True)
  except Exception as error:(QA/'RECORDING_ERROR.txt').write_text(str(error),encoding='utf-8')
 if result['error']:raise RuntimeError(result['error'])
if __name__=='__main__':
 from game_lease import GameLease
 with GameLease(HERE):main()
