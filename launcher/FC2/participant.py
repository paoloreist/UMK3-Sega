"""Shared frontend/controller for GUI and automated two-peer integration QA."""
from pathlib import Path
import json,subprocess,sys,time
from lobby import identity,digest
from automatic_lobby import AutomaticLobby
from owned_job import OwnedJob

class Participant:
 def __init__(self,root,bindings='',qa_options=None):
  self.record_enabled=True;self.record_context='';self.root=Path(root).resolve();self.room=AutomaticLobby(identity(self.root),self.root);self.bindings=bindings;self.qa_options=qa_options or{}
  self.proc=None;self.job=None;self.log=None;self.qa=None;self.last_qa=None;self.engine_notified=False;self.cancel_deadline=None;self.events=[];self.suspend_wanted=False;self.leave_after_pause=False;self.continuity_id=None;self.launch_context=None;self.resume_state=None
  from resume_room import Resume
  self.resume=Resume(self)
  self.last_paused_id=None;self.auto_relisten=False
  from reconnect48 import Return,Waiting
  self.waiting=Waiting();self.returner=Return(self);self.local_exit=False
  self.room.settings_provider=self.host_match_settings
 def host_match_settings(self):
  from match_settings import DEFAULT,host_settings,validate
  if self.resume_state:return validate(self.resume.store.load(self.resume.game_id)[0].get('match_settings',DEFAULT))
  return host_settings(self.root,self.bindings)
 def emit(self,kind,**data):self.events.append({'type':kind,**data})
 def drain(self):events=self.events;self.events=[];return events
 def _launch(self,game_id):
  if self.proc:raise ValueError('La partida anterior todavía está cerrando.')
  self.waiting.close();self.local_exit=False
  room=self.room;run='sala_'+time.strftime('%Y%m%d_%H%M%S')+'_'+game_id[:10]+'_p'+str(room.role)
  self.continuity_id=self.resume.game_id if self.resume_state else game_id
  if self.resume_state:
   expected_rom=self.resume.transfer_rom if self.resume.share_folder else self.resume.store.load(self.resume.game_id)[0]['rom_sha1']
   if expected_rom!=room.local_rom['sha']:raise ValueError('La ROM cambió después de preparar la reanudación.')
  via_kaillera=self.record_context=='Kaillera'
  self.diagnostic_mode=('kaillera_radmin' if room.radmin else 'kaillera_p2p') if via_kaillera else (
      'radmin' if room.radmin else 'online_relay' if room.service_active else 'p2p')
  self.launch_context={'role':room.role,'players':[room.nick,room.peer_name]if room.role==1 else[room.peer_name,room.nick],'rom':room.local_path,'provider':self.record_context or('Radmin'if room.radmin else'P2P')}
  self.launch_context['nat_options']=dict(getattr(room,'nat_options',{}))
  self.launch_context['nat_invite']=dict(room.nat_signal.code or room.nat_signal.invite)if getattr(room,'nat_signal',None)and(room.nat_signal.code or room.nat_signal.invite)else None
  self.launch_context['direct']=not(room.radmin or room.service_active)and(not getattr(room,'nat_peer',None)or bool(self.launch_context['nat_invite']));self.last_paused_id=None
  self.suspend_wanted=False;self.leave_after_pause=False
  self.returner.capture()
  self.qa=self.root/'sessions'/run;self.qa.mkdir(parents=True,exist_ok=False);self.last_qa=self.qa
  (self.qa/'CONTINUITY.json').write_text(json.dumps({'id':self.continuity_id,'segment':game_id}))
  target_ip = room.connection_plan['target_ip'] if room.connection_plan else room.peer_ip
  target_port = room.connection_plan['target_port'] if room.connection_plan else room.peer_port
  (self.qa/'CONTROL.json').write_text(json.dumps({'id':game_id,'rom':room.local_rom['sha'],'player':room.role,'peer':target_ip,'port':target_port,'plan':room.connection_plan}),encoding='utf-8')
  cmd=[sys.executable,str(self.root/'launcher.py'),'--keep-waiting','--scene','boot','--player',str(room.role),'--peer',target_ip,'--local-port',str(room.local_port),'--peer-port',str(target_port),'--rom',str(room.local_path),'--run',run,'--lobby-dir',str(self.qa)]
  if self.resume_state and room.role==2:
   from match_settings import DEFAULT
   own=self.resume.transfer_settings if self.resume.share_folder else self.resume.store.load(self.resume.game_id)[0].get('match_settings',DEFAULT)
   if room.match_settings!=own:raise ValueError('El anfitrión indicó otros ajustes para la partida guardada.')
  if room.match_settings is not None:
   cmd+=['--match-settings',json.dumps(room.match_settings,ensure_ascii=True,separators=(',',':'))]
  label=self.record_context or('Radmin'if room.radmin else'Normal con relay'if room.service_active else'P2P')
  cmd+=['--record-transport',label,'--record-p1',room.nick if room.role==1 else room.peer_name,'--record-p2',room.nick if room.role==2 else room.peer_name]
  resume_path=self.resume_state
  if resume_path:cmd+=['--state',str(resume_path)];self.resume_state=None;self.resume.launched=True
  if not self.record_enabled:cmd+=['--no-record']
  if self.bindings:cmd+=['--bindings',str(self.bindings)]
  for key,flag in [('frames','--frames'),('state','--state')]:
   if key=='state'and resume_path:continue
   if self.qa_options.get(key)is not None:cmd+=[flag,str(self.qa_options[key])]
  for key,flag in [('scripted','--scripted'),('hidden','--hidden')]:
   if self.qa_options.get(key):cmd+=[flag]
  self.log=open(self.qa/'LAUNCHER.log','w',encoding='utf-8');self.job=OwnedJob()
  try:
   self.proc=subprocess.Popen(cmd,cwd=self.root,stdout=self.log,stderr=subprocess.STDOUT,creationflags=subprocess.CREATE_NO_WINDOW);self.job.assign(self.proc)
  except Exception:
   if self.proc and self.proc.poll()is None:self.proc.terminate();self.proc.wait(timeout=5)
   self.job.close();self.job=None;self.log.close();self.log=None;self.proc=None;raise
  self.engine_notified=False;self.cancel_deadline=None;self.close_deadline=None;self.pause_peer_deadline=None;self.emit('emulator_launch',path=str(self.qa))
 def stop_game(self,peer=False):
  if self.proc and self.proc.poll()is None:
   (self.qa/('PEER_CLOSED.txt'if peer else'STOP.txt')).write_text('requested by lobby',encoding='utf-8');self.cancel_deadline=time.monotonic()+5
 def progress(self):
  try:return int((self.qa/'progress.txt').read_text().strip().removeprefix('frames '))
  except (OSError,ValueError,TypeError):return 0
 def suspend_game(self,leave=False):
  if not self.proc:return
  self.local_exit=True;self.suspend_wanted=True;self.leave_after_pause=leave
  if self.close_deadline is None:self.close_deadline=time.monotonic()+7
  if not(self.qa/'STARTGO.txt').exists():self.stop_game();return
  if self.room.connected:self.room.request_pause(self.progress());self.emit('pausing',text='Pausando la pelea para poder volver…')
  else:self.stop_game(peer=True)
 def close(self):self.returner.stop();self.waiting.close();self.auto_relisten=False;self.resume.reset();self.record_context='';self.stop_game();self.room.cancel_automatic()
 def force_close(self):
  self.waiting.close()
  if self.job:self.job.close()
 def poll(self):
  if self.waiting.poll():self.returner.wanted=False;self.room.cancel_automatic()
  self.room.poll()
  for event in self.room.drain():
   try:
    if event['type']=='game_changed'and self.resume.game_id:
     if self.resume.store.load(self.resume.game_id)[0]['rom_sha1']!=self.room.local_rom['sha']:self.resume.reset();self.last_paused_id=None
    elif event['type']=='continuity':
     if self.proc:continue
     try:self.resume.receive(event['message'])
     except (OSError,ValueError,KeyError,TypeError) as error:
      self.resume.cancel();self.emit('error',text=str(error))
    elif event['type']=='pause_requested'and self.proc:
     target=max(self.progress(),event['frame'])+90;self.suspend_wanted=True;(self.qa/'PAUSE_AT.txt').write_text(str(target));self.room._send({'type':'pause_at','id':self.room.active,'frame':target});self.emit('pausing',text='Pelea pausada al salir; se conservará para retomar.')
    elif event['type']=='pause_at'and self.proc:self.suspend_wanted=True;(self.qa/'PAUSE_AT.txt').write_text(str(event['frame']));self.emit('pausing',text='El rival se ausentó. La pelea queda guardada para retomar.')
    elif event['type']=='start':
     if self.room.connected and self.room.active==event['id']:self._launch(event['id'])
     else:continue # Leave/cancel may precede consumption of a queued start event.
    elif event['type']=='go'and self.proc and self.room.active==event['id']:(self.qa/'STARTGO.txt').write_text('lobby engines ready, full initial state identical',encoding='utf-8')
    elif event['type']in ['peer_ended','disconnected','game_ended']:
     pause_or_disconnect=event['type']=='disconnected' or 'pausada' in event.get('reason','').lower()
     if self.proc and pause_or_disconnect:self.suspend_wanted=True
     if event['type']=='disconnected':self.resume.reset()
     if self.qa and event['type']in('peer_ended','game_ended')and'pausada'not in event.get('reason','').lower():(self.qa/'PEER_FINISHED.txt').write_text('explicit match end')
     if self.proc and pause_or_disconnect and (self.qa/'PAUSE_AT.txt').is_file():
      # An early lobby departure must not interrupt GGPO before the agreed frame.
      if self.pause_peer_deadline is None:self.pause_peer_deadline=time.monotonic()+4
     else:self.stop_game(peer=True)
   except (OSError,ValueError,AssertionError,KeyError,TypeError)as e:self.emit('error',text=str(e));self.room.finish_game('Se canceló la partida por un error local.');self.stop_game()
   self.events.append(event)
  try:self.resume.poll()
  except (OSError,ValueError,KeyError,TypeError)as e:self.emit('error',text=str(e));self.resume.cancel()
  if self.auto_relisten and not self.proc and self.last_paused_id and self.room.role==1 and self.launch_context and self.launch_context.get('direct')and not(self.room.sock or self.room.listener or self.room.service_active):
   try:
    if self.launch_context.get('nat_invite'):self.room.open_nat_invite(1,self.room.nick,self.launch_context['nat_invite'],**self.launch_context.get('nat_options',{}))
    else:self.room.open(1,'127.0.0.1',self.room.local_port,self.room.peer_port,self.room.nick)
    self.resume.game_id=self.last_paused_id;self.resume.status='Partida pausada. La misma invitación sirve para volver; esperando al rival.'
   except OSError as e:self.emit('error',text='La pelea sigue guardada, pero no pude reabrir la sala: '+str(e));self.auto_relisten=False
  self.returner.poll()
  if not self.proc:return
  if (self.qa/'PAUSE_REQUEST.txt').exists() and self.close_deadline is None and not self.local_exit:
   if self.suspend_wanted:
    self.local_exit=True;self.leave_after_pause=True;self.close_deadline=time.monotonic()+7
   else:self.suspend_game(leave=True)
  now=time.monotonic()
  if self.pause_peer_deadline is not None and now>=self.pause_peer_deadline:
   self.pause_peer_deadline=None
   if not (self.qa/'DONE.txt').exists():self.stop_game(peer=True)
  if self.close_deadline is not None and now>=self.close_deadline:
   # A stuck native window must not survive the user's close. OwnedJob
   # terminates only the process tree launched for this match.
   self.job.close();self.close_deadline=None
  held=(self.qa/'WAIT_RECONNECT.txt').exists()and(self.qa/'DONE.txt').exists() and self.proc.poll() is None and not self.local_exit and not (self.qa/'STOP.txt').exists() and not (self.qa/'PEER_FINISHED.txt').exists()
  if self.cancel_deadline and now>self.cancel_deadline and not held:self.job.close();self.cancel_deadline=None
  if self.proc.poll()is not None or held:
   if held:
    rc=0;self.waiting.take(self)
    if self.leave_after_pause:self.waiting.close()
   else:
    rc=self.proc.returncode;self.proc=None;self.job.close();self.job=None;self.log.close();self.log=None
   error=(self.qa/'ERROR.txt').read_text(encoding='utf-8',errors='replace')if(self.qa/'ERROR.txt').exists()else None
   if rc!=0 and not error:error='No se pudo completar GenZero. Revisá el registro local de esta partida.'
   try:native_stats=json.loads((self.qa/'RESULT.json').read_text())
   except (OSError,ValueError):native_stats={}
   paused=self.suspend_wanted or native_stats.get('reason')in('peer_disconnected','network_stall')or bool(error)or(self.engine_notified and not native_stats)
   if paused and self.launch_context and (self.qa/'STARTGO.txt').exists():
    try:
     from continuity import Store
     from user_profiles import Store as Profiles
     ctx=self.launch_context;checkpoint=Store(self.root).save(self.continuity_id,self.qa,ctx['rom'],role=ctx['role'],players=ctx['players'],profile=json.loads((self.qa/'PROFILE.json').read_text())['id'],provider=ctx['provider']);self.last_paused_id=checkpoint['id'];self.resume.reset();self.resume.game_id=checkpoint['id'];self.resume.status='Partida pausada y guardada. Esperando al rival para retomar.';self.emit('paused_saved',id=checkpoint['id'],frames=checkpoint['frames'],text='Partida pausada guardada. Podés retomarla con el mismo rival, sin límite de media hora.')
    except (OSError,ValueError,KeyError)as e:self.emit('error',text='No se pudo conservar la partida: '+str(e))
   elif not paused and self.continuity_id:
    from continuity import Store
    Store(self.root).done(self.continuity_id)
    self.resume.reset();self.returner.finish()
   if error and not self.local_exit:
    message=error.splitlines()[0]
    if 'GGPO initial sync timeout' in message:message='GGPO agotó la espera del rival. Volvé a la sala y reintentá la conexión.'
    elif 'start barrier timeout' in message:message='GGPO conectó, pero el otro GenZero no confirmó el estado inicial.'
    self.emit('error',text=message)
   if(self.qa/'RECORDING.json').exists():self.emit('recording_saved',**json.loads((self.qa/'RECORDING.json').read_text(encoding='utf-8')))
   elif(self.qa/'RECORDING_ERROR.txt').exists():self.emit('recording_error',text=(self.qa/'RECORDING_ERROR.txt').read_text(encoding='utf-8',errors='replace'))
   self.room.finish_game('Partida pausada para retomar.'if paused else'La partida terminó por un error en el otro equipo.'if error else'Partida terminada')
   if paused and self.last_paused_id and self.returner.ticket:self.returner.paused()
   if self.leave_after_pause:self.room.cancel_automatic();self.leave_after_pause=False
   from match_summary import create,publish
   started=(self.qa/'STARTGO.txt').exists()
   ending='closed' if self.local_exit and not native_stats else 'error' if error and not native_stats else None
   diagnostic=create('genzero',self.diagnostic_mode,native_stats,started=started,ending=ending)
   publish(self.root,self.qa,diagnostic)
   self.emit('emulator_closed',returncode=rc,error=error,path=str(self.qa));return
  if not self.cancel_deadline and self.room.active and not self.engine_notified and(self.qa/'NETREADY.txt').exists():
   try:
    self.room.engine_ready(digest(self.qa/'initial.gst'));self.engine_notified=True;self.emit('engine_ready')
    from continuity import Store
    ctx=self.launch_context;Store(self.root).save(self.continuity_id,self.qa,ctx['rom'],role=ctx['role'],players=ctx['players'],profile=json.loads((self.qa/'PROFILE.json').read_text())['id'],provider=ctx['provider'],status='active')
   except (ValueError,OSError)as e:self.emit('error',text=str(e));self.stop_game()
