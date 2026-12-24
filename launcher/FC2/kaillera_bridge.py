"""Native Kaillera meeting point and explicit invitations to the existing GGPO room."""
from pathlib import Path
import os,configparser,ctypes,ipaddress,json,queue,shutil,socket,subprocess,tempfile,threading,time,tkinter as tk
from tkinter import ttk,messagebox
from kaillera_offer import Receiver,build_id,create,encode,validate
def prepare_profile(local,nick=None):
 """Select the Kaillera transport, preserving nick, servers and license choice."""
 p=Path(local)/'n02.ini';cfg=configparser.RawConfigParser(strict=False)
 if p.exists():cfg.read(p,encoding='cp1252')
 if not cfg.has_section('transport'):cfg.add_section('transport')
 cfg.set('transport','active','n02.kaillera')
 if nick:
  if not cfg.has_section('kaillera'):cfg.add_section('kaillera')
  cfg.set('kaillera','nick',''.join(c for c in nick if c.isprintable())[:24].encode('cp1252',errors='replace').decode('cp1252'))
 # User explicitly requested no repeat licence dialog. Attribution stays bundled.
 # n02 stores the accepted licence revision as0 (not a boolean).
 if not cfg.has_section('license'):cfg.add_section('license')
 cfg.set('license','accepted','0')
 with p.open('w',encoding='cp1252')as f:cfg.write(f,space_around_delimiters=False)
def profile_directory(local):
 """n02's legacy OpenFile(OF_EXIST) cannot read long profile paths."""
 local=Path(local).resolve();k=ctypes.WinDLL('kernel32',use_last_error=True);k.GetShortPathNameW.argtypes=[ctypes.c_wchar_p,ctypes.c_wchar_p,ctypes.c_uint];buf=ctypes.create_unicode_buffer(2048)
 if k.GetShortPathNameW(str(local),buf,2048)and len(buf.value+'\\n02.ini')<120:return buf.value,None
 if len(str(local/'n02.ini'))<120:return str(local),None
 temporary=tempfile.TemporaryDirectory(prefix='gzka_');workspace=Path(temporary.name)
 if len(str(workspace/'n02.ini'))>=120:temporary.cleanup();raise ValueError('Kaillera necesita una ruta de perfil más corta.')
 for f in local.iterdir():
  if f.is_file()and(f.name=='n02.ini'or f.name.startswith('localisation')):shutil.copy2(f,workspace/f.name)
 return str(workspace),temporary
class Client:
 def __init__(self,root,game,probe=False,local_name='kaillera',nick=None,servers_first=True,embed_parent=None):
  if local_name not in('kaillera','kaillera_qa_host','kaillera_qa_guest'):raise ValueError('Perfil Kaillera inválido.')
  root=Path(root);local=root/'local'/local_name;local.mkdir(parents=True,exist_ok=True);self.events=queue.Queue(maxsize=256);self.diagnostic=root/'logs/kaillera-startup.log';self.diagnostic.parent.mkdir(parents=True,exist_ok=True);self.stderr_tail=''
  prepare_profile(local,nick)
  self.profile=local;cwd,self.temporary=profile_directory(local);self.workspace=Path(cwd)
  self.proc=subprocess.Popen([str(root/'radmin_backend/python32/python.exe'),'-B',str(root/'native_relay38.py')],stdin=subprocess.PIPE,stdout=subprocess.PIPE,stderr=subprocess.PIPE,text=True,encoding='utf-8',cwd=cwd,creationflags=subprocess.CREATE_NO_WINDOW)
  with socket.socket(socket.AF_INET,socket.SOCK_DGRAM)as probe_socket:probe_socket.bind(('127.0.0.1',0));self.emulator_port=probe_socket.getsockname()[1]
  self.command({'dll':str(root/'assets/emulator/kailleraclient.dll'),'game':game,'probe':probe,'emulator_port':self.emulator_port,'servers_first':servers_first,'embed_parent':embed_parent,'embed_pid':os.getpid()if embed_parent else None})
  def reader():
   try:
    for line in self.proc.stdout:
     if len(line)>8192:raise ValueError('Respuesta Kaillera demasiado grande.')
     event=json.loads(line)
     if event.get('type')in('ready','servers_requested','servers_open','error'):
      with self.diagnostic.open('a',encoding='utf-8')as f:f.write(json.dumps(event,ensure_ascii=False)+'\n')
     self.events.put(event)
   except Exception as error:self.events.put({'type':'error','text':str(error)})
   finally:
    rc=self.proc.wait()
    if rc:self.events.put({'type':'error','text':'Kaillera se cerró (código '+str(rc)+'). Revisá logs/kaillera-startup.log.'})
    self.events.put({'type':'exit'})
  def stderr_reader():
   for line in self.proc.stderr:
    self.stderr_tail=(self.stderr_tail+line)[-8192:]
    with self.diagnostic.open('a',encoding='utf-8')as f:f.write(line[:2048])
  threading.Thread(target=reader,daemon=True).start();threading.Thread(target=stderr_reader,daemon=True).start()
 def command(self,value):
  if self.proc.poll()is not None:raise ValueError('Kaillera está cerrado.')
  self.proc.stdin.write(json.dumps(value)+'\n');self.proc.stdin.flush()
 def close(self):
  if self.proc.poll()is None:
   try:self.command({'cmd':'close'});self.proc.wait(timeout=4)
   except (OSError,ValueError,subprocess.TimeoutExpired):self.proc.terminate();self.proc.wait(timeout=3)
  for stream in(self.proc.stdin,self.proc.stdout,self.proc.stderr):
   try:stream.close()
   except OSError:pass
  if self.temporary:
   for f in self.workspace.iterdir():
    target=self.profile/f.name
    if f.is_dir():shutil.copytree(f,target,dirs_exist_ok=True)
    else:shutil.copy2(f,target)
   assert self.workspace.resolve().is_relative_to(Path(tempfile.gettempdir()).resolve())and self.workspace.name.startswith('gzka_')
   self.temporary.cleanup();self.temporary=None
def connect_offer(app,value,allow_loopback=False):
 app.p.record_context="Kaillera"
 room=app.p.room
 if room.sock or room.listener or room.service_active or app.p.proc or app.local.proc or getattr(getattr(app,'replay',None),'proc',None):raise ValueError('Salí de la sala actual antes de aceptar otra invitación.')
 offer=validate(value,room.local_rom['sha'],build_id(room.identity),allow_loopback)
 app.p.bindings=app.values['bindings'].get().strip()
 if offer['mode']=='radmin':
  if not app.network.ready or not app.network.config:
   raise ValueError('Conectate a la misma red Radmin que el anfitrión.')
  import base64
  network_id,host=offer['code'].split(':')
  if app.network.network_id!=network_id.lower():
   raise ValueError('La invitación pertenece a otra red Radmin.')
  config=app.network.config
  local_invite={'network_uuid_hex':network_id,'host_node':int(host),'name':config['name'],'password':config['password']}
  encoded=base64.urlsafe_b64encode(json.dumps(local_invite).encode()).decode().rstrip('=')
  room.open_radmin(2,'GZ21-'+encoded,app.values['nick'].get(),backend=app.network.backend)
 elif offer['mode']=='service':room.open_automatic(2,offer['address'],offer['code'],app.values['nick'].get())
 else:
  local=int(app.values['local_port'].get()or(19731 if ipaddress.IPv4Address(offer['address']).is_loopback else 19730))
  room.open(2,offer['address'],local,offer['port'],app.values['nick'].get())
 app.error_banner=None;app.refresh()
class Panel:
 """Native servers first; the main room becomes rollback UI only after start."""
 def __init__(self,app):
  if not app.p.room.local_rom:raise ValueError('Elegí un juego antes de abrir Kaillera.')
  self.app=app;self.last_error=None;self.closed=False;self.role=None;self.offer=None;self.join_radmin_callback=None;self.prepared=False;self.pending_offer=None;self.after=None;self.receiver=Receiver();self.phase='servers';self.lookup_started=False;self.native_events=[]
  self.selected_restore=None;self.restore_wait=None;self.restore_candidate=None;self.restore_preparation=None;self.nat=None;self.nat_sent=False;self.selected_transport=None;self.server_connected=False;self.relay=None;self.relay_port=None;self.relay_done=False;self.options=getattr(app,'kaillera_options',{});self.transport=None;self.choice_window=None;self.rom_at_open=app.p.room.local_rom['sha'];self.status=tk.StringVar(master=app.root,value='Elegí un servidor; creá o uníte a una partida en Kaillera.')
  self.status_trace=self.status.trace_add('write',lambda *args:app.kaillera_note.set(self.status.get()));app.kaillera_note.set('Abriendo servidores Kaillera…')
  from kaillera_room_wire import Client as IntegratedClient
  view=app.kaillera_integrated
  address=view.selected_address()
  if not address or len(address)>253:raise ValueError('Elegí o escribí una dirección de servidor.')
  view.set_connecting()
  self.client=IntegratedClient(address,app.values['nick'].get(),'GenZero56 Relay GGPO - '+self.rom_at_open)
  self.status.set('Conectando al servidor Kaillera…')
  from kaillera_tv_manager import Manager
  self.tv=Manager(app,self)
  app.enter_kaillera(self);self.after=app.root.after(30,self.poll)
 def focus(self):
  if self.client.stop.is_set():raise ValueError('La conexión a Kaillera está cerrada.')
  self.app.tabs.select(self.app.kaillera_page);self.app.root.deiconify()
 def begin_match(self,event):
  self.clear_radmin_join()
  self.restore_response=None
  self.app.kaillera_integrated.show_restore_confirmation(False)
  self.tv.reset();self.last_error=None
  if event.get('player')not in(1,2)or event.get('players')!=2:raise ValueError('La sala necesita exactamente dos jugadores.')
  if self.app.p.proc or self.app.local.proc or getattr(getattr(self.app,'replay',None),'proc',None):raise ValueError('Terminá la partida actual antes de iniciar otra desde Kaillera.')
  if self.app.p.room.local_rom['sha']!=self.rom_at_open:raise ValueError('Cambiaste de ROM. Volvé a abrir Kaillera con el juego elegido.')
  workspace=getattr(self.client,'workspace',None)
  if workspace:
   cfg=configparser.RawConfigParser(strict=False);cfg.read(Path(workspace)/'n02.ini',encoding='cp1252')
   nick=cfg.get('kaillera','nick',fallback='').strip()
   if nick:self.app.values['nick'].set(nick[:24])
  if self.prepared:self.app.p.room.cancel_automatic()
  if self.nat:self.nat.close();self.nat=None
  if self.relay:self.relay.close();self.relay=None
  self.relay_port=event.get('relay_port');self.relay_done=False
  self.role=event['player'];self.offer=None;self.prepared=False;self.pending_offer=None;self.receiver=Receiver();self.phase='preparing';self.lookup_started=False
  self.app.show_kaillera_room(self.role)
  self.status.set('Sala rollback · Sos P'+str(self.role)+' · Preparando conexión…'if self.role==1 else'Sala rollback · Sos P2 · Esperando al anfitrión…')
  self.declared_mode=event['mode']
  self.pending_p2p_epoch=event.get('match_epoch') if self.declared_mode=='p2p' else None
  self.pending_relay_epoch=event.get('match_epoch') if self.declared_mode=='kaillera' else None
  self.relay_epoch=self.pending_relay_epoch
  self.selected_transport=self.declared_mode
  self.app.kaillera_selected.set(self.declared_mode)
  if self.role==1:
   try:
    if self.declared_mode=='p2p':
     self.select_transport('p2p')
    else:
     self.select_transport('kaillera')
     self.choose_transport('kaillera')
   except (ValueError, OSError, RuntimeError) as error:
    self.fail_match(str(error))
 def fail_match(self,text,notify=True):
  self.last_error=text
  self.app.error_banner=text
  self.status.set(text)
  self.app.append('Kaillera: '+text)
  self.log_event('match_error',text)
  if notify:self.client.command({'cmd':'end'})
 def log_event(self,kind,text):
  path=self.app.home/'logs'/'kaillera.jsonl'
  try:
   path.parent.mkdir(exist_ok=True)
   with path.open('a',encoding='utf-8') as log:
    log.write(json.dumps({'time':time.strftime('%Y-%m-%d %H:%M:%S'),
                          'event':kind,'mode':getattr(self,'declared_mode',None),
                          'detail':text[:300]},ensure_ascii=False)+'\n')
  except OSError:
   pass
 def show_transport_choices(self,expanded=False):
  app=self.app
  app.kaillera_options_button.grid()
  if not app.kaillera_connection.winfo_manager():app.kaillera_options_button.configure(text='Opciones')
  if not app.kaillera_setup.winfo_manager():
   app.kaillera_setup.pack(fill='x',before=app.kaillera_viewport)
  if expanded and not app.kaillera_connection.winfo_manager():app.toggle_kaillera_options()
 def select_transport(self,mode):
  if mode not in ('kaillera','p2p'):raise ValueError('Elegí Servidor Kaillera o P2P.')
  if self.role==2:raise ValueError('El anfitrión elige la conexión. Tu cliente seguirá esa elección.')
  if self.prepared:
   if mode==self.selected_transport:return
   raise ValueError('Volvé a la sala para cambiar cómo se conecta esta partida.')
  app=self.app
  if mode=='p2p'and app.network.backend and not app.network.ready:raise ValueError('Esperá a que Radmin esté conectado o desconectalo antes de elegir P2P.')
  self.selected_transport=mode
  if mode=='p2p':self.selected_restore=None;app.kaillera_kind.set('Partida nueva')
  app.kaillera_selected.set(mode)
  app.kaillera_mode_note.set('Servidor Kaillera: rollback por el servidor, sin usar Radmin.'if mode=='kaillera'else'P2P: usará Radmin, que ya está conectado.'if app.network.ready else'P2P automático. Radmin está apagado.')
  if self.role==1 and mode=='p2p':self.choose_transport('radmin' if app.network.ready else 'direct')
 def ask_transport(self):
  self.phase='choice';self.status.set('Elegí Partida nueva o Retomar guardada y pulsá Iniciar por servidor. Para conexión directa, elegí P2P.')
  self.show_transport_choices(expanded=True);self.app.tabs.select(self.app.kaillera_page)
 def choose_transport(self,mode):
  if mode not in ('direct','radmin','kaillera'):raise ValueError('Elegí servidor Kaillera, P2P o Radmin.')
  if self.choice_window and self.choice_window.winfo_exists():self.choice_window.destroy()
  self.choice_window=None;self.transport=mode;self.phase='preparing'
  if mode=='kaillera':
   if self.selected_restore:
    try:offer=self.restore_helper().offer(self.selected_restore)
    except (OSError,ValueError,KeyError,TypeError) as error:self.fail_restore(str(error));return
    self.prepared=True;self.phase='restore_wait'
    self.restore_wait=(self.selected_restore,time.monotonic()+60)
    self.send_meta('restore_offer',offer)
    self.status.set('Buscando la misma pelea guardada en la PC del rival…')
   else:
    from match_settings import host_settings
    settings=host_settings(self.app.home,self.app.values['bindings'].get())
    self.send_meta('mode',{'transport':'kaillera','settings':settings})
    self.start_relay(settings=settings)
   return
  if mode=='radmin':
   self.phase='network';self.status.set('Radmin: conectá una red para continuar con esta partida.')
   self.app.ensure_radmin(self.prepare_radmin)
  else:self.start_nat()
 def start_nat(self,offer=None):
  from nat_peer import Peer
  import secrets
  if self.nat:return
  self.app.kaillera_selected.set('p2p')
  if offer:
   if not isinstance(offer,dict)or set(offer)!={'room','key','value','signature'}:raise ValueError('Negociación NAT inválida.')
   room,key=offer['room'],offer['key']
  else:room,key=secrets.token_hex(16),secrets.token_hex(32)
  self.nat=Peer(self.role,room,key,**self.options.get('nat_qa',{}));self.nat_sent=False;self.prepared=True;self.phase='nat'
  if offer:self.nat.set_remote(offer['value'],offer['signature'])
  self.app.p.room.open_nat(self.nat,self.app.values['nick'].get());self.app.p.bindings=self.app.values['bindings'].get().strip();self.app.p.record_context='Kaillera'
  self.status.set('Abriendo P2P automáticamente, sin Radmin ni puertos manuales…')
 def poll_nat(self):
  if not self.nat:return
  from nat_peer import signed_descriptor
  if self.nat.error:
   self.fail_match(self.nat.error)
   self.app.p.room.cancel_automatic()
   self.nat=None
   return
  if self.nat.gathered.is_set()and not self.nat_sent:
   value=self.nat.descriptor()
   if not value['candidates']:self.nat.error='No se pudo detectar una dirección para P2P automático. Elegí Servidor Kaillera.';self.poll_nat();return
   offer={'value':value,'signature':signed_descriptor(value,self.nat.key)}
   if self.role==1:offer.update(room=self.nat.room,key=self.nat.key.hex())
   self.client.command({'cmd':'meta','message':{'kind':'nat56_offer'if self.role==1 else'nat56_answer','value':offer}});self.nat_sent=True
 def send_meta(self,kind,value):
  self.client.command({'cmd':'meta','message':{'kind':kind,'value':value}})
 def restore_helper(self):
  from relay_restore import RelayRestore
  return RelayRestore(self.app.home,self.app.profiles.active()['id'],self.rom_at_open,self.app.values['rom'].get())
 def select_saved(self,game_id):
  if self.role==2 or self.prepared or not self.server_connected:
   raise ValueError('El anfitrión elige el guardado antes de iniciar.')
  self.restore_helper().check(game_id,1)
  self.selected_restore=game_id
  self.app.kaillera_kind.set('Retomar guardada')
  self.status.set('Pelea guardada elegida. Cuando estén los dos, iniciá por Servidor Kaillera.')
 def select_new(self):
  if self.relay and self.relay.proc:raise ValueError('Terminá la pelea en curso primero.')
  self.selected_restore=None
  self.app.kaillera_kind.set('Partida nueva')
  if self.restore_wait or self.restore_preparation:self.fail_restore('Partida nueva seleccionada.')
  else:self.status.set('Partida nueva seleccionada. Los guardados se conservan.')
 def fail_restore(self,text,notify=True):
  self.restore_response=None
  self.app.kaillera_integrated.show_restore_confirmation(False)
  if self.restore_preparation:self.restore_preparation.close()
  if self.relay and self.relay.proc:self.relay.close()
  self.restore_id=None
  self.restore_preparation=None;self.restore_wait=None;self.restore_candidate=None;self.prepared=False
  self.selected_restore=None;self.phase='choice';self.relay=None;self.restore_messages=[]
  self.app.kaillera_kind.set('Partida nueva')
  self.status.set(text+' Podés iniciar una partida nueva en esta sala.')
  if notify:
   try:self.send_meta('restore_cancel',None)
   except (OSError,ValueError):pass
 def confirm_restore(self,accept):
  if self.role!=2 or not self.restore_response or not self.restore_wait:
   raise ValueError('Ya no hay una propuesta de reanudación.')
  if not accept:
   self.fail_restore('Elegiste jugar una partida nueva.')
   return
  response,self.restore_response=self.restore_response,None
  self.app.kaillera_integrated.show_restore_confirmation(False)
  self.restore_wait=(self.restore_wait[0],time.monotonic()+20)
  self.status.set('Retomar aceptado. Esperando al anfitrión…')
  self.send_meta('restore_answer',response)
 def start_relay(self,agreement=None,settings=None):
  if self.relay and self.relay.proc:return
  if getattr(self,'restore_preparation',None):return
  if not self.relay_port:raise ValueError('El cliente Kaillera no abrió su transporte de juego')
  from relay_game import Game
  self.app.kaillera_selected.set('kaillera')
  self.selected_transport='kaillera'
  self.transport='kaillera';self.prepared=True;self.phase='relay';self.relay_done=False
  self.relay=Game(self.app.home,lambda m:self.client.command({'cmd':'meta','message':m}))
  self.relay_options=dict(self.options.get('relay_qa',{}));self.restore_messages=[]
  from match_settings import DEFAULT,validate
  self.relay_options['match_settings']=validate(settings if settings is not None else DEFAULT)
  self.restore_id=None
  self.selected_restore=None
  if agreement:
   self.restore_id=agreement['id']
   from continuity import Store
   self.relay_options['match_settings']=validate(Store(self.app.home).load(self.restore_id)[0].get('match_settings',DEFAULT))
   self.restore_preparation=self.restore_helper().prepare(agreement)
   self.phase='restoring'
   self.app.kaillera_kind.set('Retomar guardada')
   self.status.set('Reconstruyendo el punto guardado que ambos tienen…')
   return
  self.app.kaillera_kind.set('Partida nueva')
  self.launch_relay()
 def launch_relay(self):
  self.phase='relay';self.relay.start(self.role,self.client.emulator_port,self.relay_port,self.app.values['rom'].get(),self.app.values['bindings'].get()or None,**self.relay_options)
  self.relay.diagnostic_ping=self.app.kaillera_integrated.server_ping
  for message in self.restore_messages:self.relay.receive(message)
  self.restore_messages=[]
  self.status.set('Validando ambos GenZero por el servidor Kaillera…')
 def receive_meta(self,message):
  kind=message.get('kind')
  if kind in ('restore_offer','restore_answer','restore_commit','restore_cancel'):
   if self.declared_mode!='kaillera':raise ValueError('La sala P2P no usa guardados por servidor.')
   if self.relay and self.relay.proc:
    if kind=='restore_cancel' and self.restore_id and self.relay.state=='connecting':
     self.fail_restore('La otra PC no pudo retomar esa pelea.',notify=False)
    return
   try:
    if kind=='restore_offer':
     if self.role!=2 or self.prepared:return
     answer=self.restore_helper().answer(message['value'])
     self.restore_candidate=answer['agreement']
     self.restore_wait=(self.restore_candidate['id'],time.monotonic()+60);self.prepared=True
     self.restore_response=answer
     self.status.set('El anfitrión propuso retomar una pelea. Elegí si querés continuarla.')
     self.app.kaillera_integrated.show_restore_confirmation(True)
    elif kind=='restore_answer':
     if self.role!=1 or self.restore_wait is None:return
     game_id=self.restore_wait[0]
     self.restore_wait=None
     agreement=self.restore_helper().accept(game_id,message['value'])
     self.start_relay(agreement)
     self.send_meta('restore_commit',agreement)
    elif kind=='restore_commit':
     if self.role!=2 or not self.restore_candidate or self.restore_response:return
     agreement=self.restore_candidate
     if message['value']!=agreement:raise ValueError('El anfitrión confirmó otro guardado.')
     self.restore_candidate=None;self.restore_wait=None
     self.start_relay(agreement)
    elif self.restore_wait or self.restore_preparation or (self.role==1 and self.selected_restore):
     self.fail_restore('La otra PC no pudo retomar esa pelea.',notify=False)
   except (OSError,ValueError,KeyError,TypeError) as error:
    self.fail_restore(str(error))
   return
  if kind=='nat56_offer':
   if self.declared_mode!='p2p':raise ValueError('La sala fue creada para jugar por servidor.')
   if self.role!=2:raise ValueError('Sólo el anfitrión inicia la conexión automática.')
   self.start_nat(message['value']);return
  if message.get('kind')=='nat56_answer':
   if self.role!=1 or not self.nat:raise ValueError('Respuesta NAT fuera de sesión.')
   self.nat.set_remote(message['value']['value'],message['value']['signature']);return
  if kind=='mode':
   if self.declared_mode!='kaillera':raise ValueError('La sala fue creada para jugar por P2P.')
   value=message.get('value')
   if self.role!=2 or type(value) is not dict or value.get('transport')!='kaillera':raise ValueError('Selección de transporte Kaillera inválida')
   if self.restore_preparation or self.restore_wait:self.fail_restore('El anfitrión eligió una pelea nueva.',notify=False)
   if self.nat:self.app.p.room.cancel_automatic();self.nat=None;self.prepared=False
   from match_settings import validate
   self.start_relay(settings=validate(value.get('settings')));return
  if getattr(self,'restore_preparation',None):
   if len(self.restore_messages)>=64:raise ValueError('Demasiados mensajes durante la recuperación.')
   self.restore_messages.append(message)
  elif self.relay:self.relay.receive(message)
  elif message.get('kind')not in('progress',):raise ValueError('Llegó control antes de elegir el transporte')
 def poll_relay(self):
  if self.restore_wait and time.monotonic()>=self.restore_wait[1]:
   self.fail_restore('El rival no confirmó el guardado a tiempo.');return
  preparation=getattr(self,'restore_preparation',None)
  if preparation:
   result=preparation.poll()
   if preparation.error:self.fail_restore(preparation.error);return
   if not result:return
   self.relay_options.update(fixture=preparation.path,continuity_id=self.restore_id);preparation.close();self.restore_preparation=None;self.launch_relay()
  if not self.relay or self.relay_done:return
  self.relay.poll()
  state=self.relay.state
  if self.relay.error:
   if self.restore_id and self.relay.directory and not (self.relay.directory/'STARTGO.txt').exists():
    self.fail_restore(self.relay.error.splitlines()[0]);return
   self.relay_done=True;self.fail_match(self.relay.error.splitlines()[0])
  elif state=='connecting':
   linked=(self.relay.directory/'NETREADY.txt').exists()
   self.status.set('GGPO conectado por Kaillera. Verificando el estado inicial…' if linked else 'GenZero abierto. Esperando al rival por el servidor Kaillera…')
  elif state=='playing':
   epoch=getattr(self,'pending_relay_epoch',None)
   if epoch is not None:
    self.client.command({'cmd':'relay_verified','match_epoch':epoch})
    self.pending_relay_epoch=None
   self.status.set('Pausada. Retomá o terminá la partida.' if self.relay.soft.paused else 'Rollback por servidor Kaillera · partida en curso')
  elif state in('finishing','certifying'):self.status.set('Terminando ambos GenZero y verificando replay…')
  elif state=='complete':
   self.relay_done=True;self.status.set('Partida pausada y guardada. Pueden salir y retomar más tarde.'if self.relay.pausing else'Partida terminada · replay verificado entre ambos jugadores.')
   if self.app.video.proc:self.app.video.stop()
   self.client.command({'cmd':'end_after_flush','match_epoch':self.relay_epoch})
  if getattr(self,'close_pending',False)and not self.relay.proc:self.close();return
  self.app.refresh()
 def prepare_radmin(self):
  if self.closed or self.role!=1:return
  room=self.app.p.room
  room.open_radmin(1,'',self.app.values['nick'].get(),backend=self.app.network.backend)
  self.phase='radmin';self.status.set('Radmin conectado. Preparando invitación automática para tu rival…')
 def prepare_host(self):
  if self.role!=1 or self.prepared or self.pending_offer:return
  app=self.app;room=app.p.room
  if room.sock or room.listener or room.service_active:raise ValueError('La sala anterior sigue abierta. Salí de ella antes de continuar.')
  port=int(self.options.get('port')or app.values['local_port'].get()or 19730)
  if app.values['connection'].get()=='Con servidor (P2P / relay)'and app.values['server'].get().strip():
   from online_lobby import endpoint
   url=app.values['server'].get().strip();_,service_port,tls=endpoint(url)
   if not tls:raise ValueError('El servidor de Avanzado necesita una dirección TLS válida.')
   room.open_automatic(1,url,'',app.values['nick'].get());self.pending_offer=create(self.rom_at_open,build_id(room.identity),'service',url,service_port,room.code);self.status.set('Sala rollback · Confirmando conexión con el servidor configurado…');return
  address=self.options.get('address')or app.public_ip
  if not address:
   if not self.lookup_started:self.lookup_started=True;app.discover_my_ip()
   self.status.set('Sala rollback · Detectando tu dirección de Internet…'if app.ip_busy else'No se pudo detectar tu IP de Internet. Pulsá Reintentar; la ruta se ajusta en Avanzado.');return
  offer=create(self.rom_at_open,build_id(room.identity),'direct',address,port);validate(offer,self.rom_at_open,build_id(room.identity),self.options.get('allow_loopback',False))
  room.open(1,'127.0.0.1',port,port,app.values['nick'].get());self.publish(offer)
 def publish(self,offer):
  app=self.app;app.p.bindings=app.values['bindings'].get().strip();app.p.record_context='Kaillera'
  try:
   for text in encode(offer):self.client.command({'cmd':'chat','text':text})
  except Exception:app.p.room.cancel_automatic();raise
  self.prepared=True;self.pending_offer=None;self.phase='connecting';self.status.set('Sala rollback · Esperando la conexión del rival…');app.refresh()
 def receive_offer(self,nick,text):
  if self.role!=2 or self.prepared or self.declared_mode!='p2p':return
  if self.client.active_game_owner!=nick:return
  value=self.receiver.receive(nick,text)
  if value:
   offer=validate(value,self.rom_at_open,build_id(self.app.p.room.identity),self.options.get('allow_loopback',False));self.offer=offer
   self.app.kaillera_selected.set('p2p')
   if offer['mode']=='radmin':
    self.radmin_game_id=self.client.active_game_id
    if self.app.network.ready and self.app.network.network_id==self.radmin_target()[0]:
     self.finish_radmin_join(offer)
    else:
     self.phase='radmin_wait'
     self.status.set('La sala usa Radmin. Conectá la red del anfitrión para entrar.')
     self.app.kaillera_integrated.show_radmin_join(self.saved_radmin_choices())
    return
   connect_offer(self.app,offer,self.options.get('allow_loopback',False));self.prepared=True;self.phase='connecting';self.status.set('Sala rollback · Conectando con '+nick+'…')
 def radmin_target(self):
  if (self.role!=2 or not self.offer or self.offer['mode']!='radmin'
      or self.radmin_game_id is None or self.radmin_game_id!=self.client.active_game_id):
   raise ValueError('Ya no hay una invitación Radmin pendiente.')
  network_id,node=self.offer['code'].split(':')
  return network_id.lower(),int(node)
 def saved_radmin_choices(self):
  import network_store
  network_id,_=self.radmin_target()
  rows=network_store.load(self.app.home)
  exact=[r for r in rows if r.get('network_uuid_hex')==network_id]
  return exact or [r for r in rows if not r.get('network_uuid_hex')]
 def connect_radmin_here(self,name='',private_code=''):
  import network_store
  network_id,host=self.radmin_target()
  offer=self.offer
  network=self.app.network
  if private_code:
   from room_invites import parse_radmin
   invited,_=parse_radmin(private_code)
   if (invited['network_uuid_hex'].lower(),invited['host_node'])!=(network_id,host):
    raise ValueError('La invitación privada pertenece a otra partida o a otra red Radmin.')
   config=invited
  elif network.ready and network.network_id==network_id:
   self.finish_radmin_join(offer)
   return
  else:
   config=next((r for r in self.saved_radmin_choices() if r['name']==name),None)
   if not config:
    raise ValueError('Elegí una red guardada o pegá la invitación privada del anfitrión.')
  if network.backend:
   if network.ready and network.network_id==network_id:
    self.finish_radmin_join(offer)
    return
   raise ValueError('Desconectá primero la otra red Radmin desde esta ventana.')
  config=network_store.validate(dict(config,network_uuid_hex=network_id,create=False))
  def connected():
   self.join_radmin_callback=None
   if (self.closed or self.offer is not offer or self.role!=2
       or self.radmin_game_id!=self.client.active_game_id):return
   try:
    self.app.current_network=network.config['name']
    self.finish_radmin_join(offer)
   except (OSError,ValueError,RuntimeError) as error:
    self.phase='radmin_wait';self.status.set(str(error));self.app.kaillera_integrated.set_radmin_connecting(False)
  network.connect(config,on_ready=connected)
  self.join_radmin_callback=connected
  self.phase='radmin_joining'
  self.status.set('Conectando Radmin. La partida se abrirá al conectar.')
  self.app.kaillera_integrated.set_radmin_connecting(True)
 def finish_radmin_join(self,offer):
  connect_offer(self.app,offer,self.options.get('allow_loopback',False))
  self.prepared=True;self.phase='connecting'
  self.app.kaillera_integrated.hide_radmin_controls()
  self.status.set('Conectando a la pelea por Radmin…')
 def clear_radmin_join(self):
  if self.join_radmin_callback and self.app.network.on_ready is self.join_radmin_callback:
   self.app.network.on_ready=None
  self.join_radmin_callback=None
  self.radmin_game_id=None
  self.app.kaillera_integrated.hide_radmin_controls()
 def copy_private_radmin(self):
  from room_invites import parse_radmin
  room=self.app.p.room
  if self.role!=1 or self.transport!='radmin' or not room.code:
   raise ValueError('La invitación privada sólo está disponible para el anfitrión de una sala Radmin.')
  _,code=parse_radmin(room.code)
  self.app.root.clipboard_clear()
  self.app.root.clipboard_append(code)
  self.status.set('Invitación privada copiada. Compartila por privado con tu rival.')
 def retry(self):
  if self.role==1 and not self.prepared:
   if not self.transport:self.choose_transport('kaillera' if self.declared_mode=='kaillera' else 'radmin' if self.app.network.ready else 'direct')
   elif self.transport=='radmin':self.app.ensure_radmin(self.prepare_radmin)
   else:self.phase='preparing';self.lookup_started=False;self.prepare_host()
  elif self.role==2 and self.offer and self.offer['mode']=='radmin'and not self.app.p.room.radmin:
   if self.phase!='radmin_joining':self.app.kaillera_integrated.show_radmin_join(self.saved_radmin_choices())
  else:self.focus()
 def poll(self):
  if self.closed:return
  try:
   for _ in range(100):
    try:event=self.client.events.get_nowait()
    except queue.Empty:break
    self.native_events.append(event);self.native_events=self.native_events[-100:];kind=event.get('type')
    if kind=='servers_open':self.status.set('Elegí un servidor; creá o uníte a una partida en Kaillera.')
    elif kind=='server_connected':
     local=app_local=self.app.home/'local';local.mkdir(exist_ok=True);(local/'nat_server.json').write_text(json.dumps({'server':[event['ip'],event['port']]}))
     self.server_connected=True;self.app.kaillera_integrated.set_connected(True);self.app.kaillera_integrated.show_server(event.get('ping'))
     self.selected_transport='kaillera';self.app.kaillera_selected.set('kaillera')
     self.show_transport_choices();self.status.set('Conectado. Creá una partida o unite a la de tu rival.')
    elif kind=='server_disconnected':
     prefix='Se perdió la conexión al servidor Kaillera.' if self.server_connected else 'No se pudo conectar con Kaillera.'
     self.last_error=prefix+' '+event['text']
     self.log_event('server_disconnected',event['text'])
     self.server_connected=False
     self.close(force=True)
     self.app.kaillera_integrated.offer_reconnect(self.last_error)
     self.app.kaillera_note.set('Podés reconectar al servidor con el mismo nick y juego.')
     self.app.error_banner=self.last_error;self.app.append(self.last_error);self.app.refresh()
     return
    elif kind=='match_error':
     self.fail_match(event['text'],notify=False)
    elif kind=='server_endpoint':
     self.tv.endpoint=(str(ipaddress.IPv4Address(event['ip'])),int(event['port']))
    elif kind=='match':self.begin_match(event)
    elif kind=='relay_meta' and self.role:
     try:self.receive_meta(event['message'])
     except (ValueError,OSError,TypeError,KeyError,RuntimeError,AssertionError) as error:self.fail_match(str(error))
    elif kind=='relay_stats' and self.relay and self.relay.directory:
     (self.relay.directory/'KAILLERA_TRANSPORT.json').write_text(json.dumps(event['stats'],indent=2),encoding='utf-8')
    elif kind=='lobby_view':
     self.app.kaillera_integrated.show(event)
     if self.phase=='servers' and not self.last_error:
      room=self.app.kaillera_integrated.current
      if room and event.get('game_id') is not None:
       if room['owner']!=event.get('nick'):hint='Esperá a que el anfitrión inicie la partida.'
       elif room.get('current')==2 or len(event.get('people',()))==2:hint='Ya están los dos. Pulsá Iniciar partida.'
       else:hint='Sala creada. Esperando a tu rival.'
      else:hint='Creá una sala o seleccioná una partida para unirte.'
      self.status.set(hint)
    elif kind=='chat':
     nick,text=event.get('nick',''),event.get('text','')
     if event.get('in_game') and text.startswith('GZRB34:'):self.receive_offer(nick,text)
     else:self.app.kaillera_integrated.append(nick,text,event.get('in_game',False))
    elif kind=='error':
     self.last_error=event.get('text','Kaillera no pudo continuar.');self.status.set(self.last_error);self.app.error_banner=self.last_error
    elif kind in('drop','match_end'):
     self.clear_radmin_join()
     self.restore_response=None
     self.app.kaillera_integrated.show_restore_confirmation(False)
     self.offer=None
     self.role=None;self.pending_offer=None;self.pending_p2p_epoch=None
     if self.restore_preparation:self.restore_preparation.close()
     self.restore_wait=None;self.restore_candidate=None;self.restore_preparation=None;self.selected_restore=None
     self.app.kaillera_kind.set('Partida nueva')
     if self.relay and self.relay.proc:
      # A final metadata event and the server's drop can share one GUI poll.
      if self.relay.state=='certifying':self.relay.poll()
      if self.relay.proc:self.relay.close()
      self.relay_done=True
     keep_p2p=self.app.p.record_context=='Kaillera' and self.app.p.room.connected
     if self.nat and not self.app.p.proc and not keep_p2p:
      self.nat.close();self.nat=None
     if not self.app.p.proc and not keep_p2p and self.prepared:self.app.p.room.cancel_automatic()
     self.prepared=False;self.transport=None;self.phase='servers'
     if getattr(self,'close_pending',False):self.close(force=True);return
     self.status.set(self.last_error or ('La sala Kaillera terminó. La partida P2P conserva su conexión.'if self.app.p.proc else 'Creá o elegí otra partida en Kaillera.'))
    elif kind=='exit':
     error=self.last_error
     self.close(force=True)
     if error:self.app.error_banner=error;self.app.append(error);self.app.refresh()
     return
   if getattr(self,'close_pending',False) and time.monotonic()>=self.close_deadline:
    self.close(force=True);return
   self.poll_nat();self.poll_relay();self.tv.poll()
   if self.phase=='radmin_joining' and not self.app.network.backend:
    self.phase='radmin_wait';self.join_radmin_callback=None
    self.status.set(self.app.network.status+' Podés probar con la invitación privada del anfitrión.')
    self.app.kaillera_integrated.set_radmin_connecting(False)
   if self.role==1 and not self.prepared and self.phase=='preparing'and(self.app.public_ip or not self.lookup_started):self.prepare_host()
   elif self.role==1 and not self.prepared and not self.pending_offer and self.phase=='preparing'and self.lookup_started and not self.app.ip_busy:self.status.set('No se pudo detectar tu IP de Internet. Pulsá Reintentar o revisá Avanzado.')
   if self.pending_offer:
    room=self.app.p.room
    if room.service_active and room.tunnel:self.publish(self.pending_offer)
    elif not room.service_active:self.pending_offer=None;self.status.set('No se pudo confirmar el servidor configurado. Revisá Avanzado y reintentá.')
   if self.role==1 and not self.prepared and self.phase=='radmin'and self.app.p.room.code:
    from room_invites import parse_radmin
    local_invite,_=parse_radmin(self.app.p.room.code)
    target=local_invite['network_uuid_hex']+':'+str(local_invite['host_node'])
    self.publish(create(self.rom_at_open,build_id(self.app.p.room.identity),'radmin','',19730,target))
    self.app.kaillera_integrated.show_radmin_host()
   room=self.app.p.room
   if room.connected and self.app.p.record_context=='Kaillera':
    epoch=getattr(self,'pending_p2p_epoch',None)
    if epoch is not None and room.peer_name and room.matches():
     self.client.command({'cmd':'p2p_connected','match_epoch':epoch})
     self.pending_p2p_epoch=None
    self.phase='joined'
    if self.app.p.proc:
     status='Partida rollback en curso · Kaillera conserva su chat.'
    elif not room.local_ready:
     status='Pulsá Estoy listo para confirmar.'
    elif not room.peer_ready:
     status='Estás listo. Esperando al rival.'
    else:
     status='Ambos listos. Pulsá Iniciar partida.' if room.role==1 else 'Ambos listos. Esperando que el anfitrión inicie.'
    self.status.set(status)
  except (ValueError,OSError,TypeError,KeyError,RuntimeError,AssertionError)as e:self.status.set(str(e));self.phase='error'
  finally:
   if not self.closed:self.after=self.app.root.after(30,self.poll)
 def close(self,force=False):
  if self.closed:return
  if self.relay and self.relay.proc and not self.relay.error and not force:
   if not getattr(self,'close_pending',False):
    self.close_pending=True;self.close_deadline=time.monotonic()+7
    self.relay.request_close();self.status.set('Guardando antes de salir de Kaillera…')
   return
  if getattr(self,'restore_preparation',None):self.restore_preparation.close();self.restore_preparation=None
  self.closed=True
  self.clear_radmin_join()
  self.app.kaillera_integrated.show_restore_confirmation(False)
  if getattr(self,'status_trace',None):self.status.trace_remove('write',self.status_trace);self.status_trace=None
  self.tv.close()
  self.app.network_callback=None;self.app.network.on_ready=None
  if self.choice_window and self.choice_window.winfo_exists():self.choice_window.destroy()
  if self.after:self.app.root.after_cancel(self.after)
  if self.relay:self.relay.close()
  self.client.close()
  if not self.app.p.proc and(self.prepared or self.pending_offer or self.app.p.room.radmin):self.app.p.room.cancel_automatic()
  self.app.exit_kaillera()
