"""Resume negotiation over an existing two-peer lobby, independent of elapsed time."""
import base64,json,re,tempfile,time
from pathlib import Path
from types import SimpleNamespace
from continuity import Store,Preparation,ident,atomic
from checkpoint_transfer import CHUNK,Download,describe
class Resume:
 def __init__(self,participant):
  self.p=participant;self.store=Store(participant.root);self.game_id=None;self.preparation=None;self.agreement=None;self.remote_ready=None;self.sent_ready=False;self.waiting=False;self.status='';self.launched=False;self.auto_start=False;self.consent=False
  self.reset_transfer()
 def is_selected(self):
  return bool(self.game_id and not self.launched and (self.waiting or self.consent or self.agreement or self.preparation or self.share_prompt or self.share_deadline))
 def cancel(self,notify=True):
  selected=self.is_selected()
  if selected and self.p.room.connected:
   if notify:self.send('cancel')
   if self.p.room.local_ready:self.p.room.ready(False)
  self.reset()
  self.status=''
 def send(self,kind,**fields):self.p.room._send({'type':'continuity','message':{'kind':kind,**fields}})
 def request(self,game_id,local_request=True):
  if self.p.proc:raise ValueError('Pausá primero la partida en curso.')
  local=self.store.load(ident(game_id))[0]
  from user_profiles import Store as Profiles
  if local['profile']!=Profiles(self.p.root).active()['id']:raise ValueError('La partida pausada pertenece a otro perfil local.')
  if self.p.room.connected and local['role']!=self.p.room.role:raise ValueError('Conservá el mismo rol de anfitrión o invitado.')
  if not self.p.room.local_rom or self.p.room.local_rom['sha']!=local['rom_sha1']:raise ValueError('Elegí la misma ROM de la partida pausada.')
  if self.p.room.connected and self.p.room.local_ready:self.p.room.ready(False)
  self.reset();self.game_id=game_id;self.waiting=True;self.consent=bool(local_request);self.status='Esperando al mismo rival para retomar.'
 def reset_transfer(self):
  self.share_prompt=None;self.share_waiting=False;self.share_deadline=None
  self.share_offer=None;self.transfer_rom=None;self.transfer_settings=None
  self.download=None;self.upload=None;self.upload_offset=0;self.upload_done=False
  if getattr(self,'share_folder',None):self.share_folder.cleanup()
  self.share_folder=None
 def accept_transfer(self):
  if not self.share_prompt or not self.p.room.connected:raise ValueError('No hay un guardado ofrecido.')
  self.agreement={'id':self.game_id,'frames':self.share_prompt['frames']}
  self.share_prompt=None;self.share_waiting=True;self.consent=True
  self.share_deadline=time.monotonic()+120
  self.send('share_accept',id=self.game_id)
  self.status='Esperando a que el anfitrión prepare el guardado…'
 def transfer_event(self,kind,m):
  if not self.game_id or m.get('id')!=self.game_id or not self.p.room.connected:return
  if kind=='share_missing' and self.p.room.role==1:
   self.status='El invitado debe aceptar recibir el guardado.'
   self.share_deadline=time.monotonic()+90
  elif kind=='share_accept' and self.p.room.role==1 and self.share_deadline and not self.preparation:
   if not self.share_offer or self.store.offer(self.game_id)!=self.share_offer:raise ValueError('El guardado cambió. Volvé a elegirlo.')
   frames=self.share_offer['frames']
   self.agreement={'id':self.game_id,'frames':frames,'prefix_sha256':self.store.prefix(self.game_id,frames)}
   self.share_waiting=True;self.share_deadline=time.monotonic()+120;self.prepare()
  elif kind=='share_begin' and self.p.room.role==2 and self.share_waiting and not self.download:
   self.download=Download(m['header'])
   self.status='Recibiendo el guardado del anfitrión…'
  elif kind=='share_chunk' and self.p.room.role==2 and self.download:
   payload=self.download.add(m['offset'],m['data'])
   if payload is not None:
    header=self.download.header;self.download=None
    local=Path(self.p.root)/'local';local.mkdir(exist_ok=True)
    self.share_folder=tempfile.TemporaryDirectory(prefix='estado_recibido_',dir=local)
    path=Path(self.share_folder.name)/'ready.gst';path.write_bytes(payload)
    result={'sha256':header['sha256'],'frames':self.agreement['frames']}
    atomic(path.with_name('SCORE_READY.json'),{'sha256':header['sha256'],'wins':header['wins']})
    self.preparation=SimpleNamespace(path=path,result=result,error=None,poll=lambda:result,close=lambda:None)
    self.share_waiting=False;self.share_deadline=None
    self.status='Guardado recibido. Verificando que el estado coincida…'
 def reset(self):
  if self.preparation:self.preparation.close()
  self.reset_transfer()
  self.preparation=None;self.game_id=None;self.agreement=None;self.remote_ready=None;self.sent_ready=False;self.waiting=False;self.p.resume_state=None;self.launched=False;self.auto_start=False;self.consent=False
 def receive(self,m):
  if not isinstance(m,dict)or not isinstance(m.get('kind'),str):raise ValueError('Reanudación inválida.')
  kind=m['kind']
  if kind=='cancel':
   if not self.p.proc:self.cancel(notify=False)
  elif kind in ('share_missing','share_accept','share_begin','share_chunk'):
   if not self.p.proc and not self.launched:self.transfer_event(kind,m)
  elif kind=='request':
   if self.p.room.role!=1:raise ValueError('Reanudación solicitada al rol incorrecto.')
   requested=ident(m['id'])
   if requested==self.game_id and(self.consent or self.waiting or self.preparation or self.agreement):return
   self.request(requested,local_request=False)
  elif kind=='offer':
   if self.p.proc:raise ValueError('Ya hay una partida abierta.')
   from user_profiles import Store as Profiles
   self.store.list(Profiles(self.p.root).active()['id'])
   offer=m['offer'];game_id=ident(offer['id'])
   try:local=self.store.load(game_id)[0]
   except FileNotFoundError:
    view=self.p.room
    if (view.role!=2 or offer.get('rom_sha1')!=view.local_rom['sha']
        or offer.get('exe_sha256')!=view.identity.get('exe')
        or type(offer.get('frames')) is not int or not 0<=offer['frames']<=5184000):
     raise ValueError('El guardado del anfitrión requiere la misma ROM y emulador.')
    if view.local_ready:view.ready(False)
    self.reset();self.game_id=game_id;self.share_prompt=offer;self.transfer_rom=offer['rom_sha1']
    from match_settings import DEFAULT,validate
    self.transfer_settings=validate(offer.get('match_settings',DEFAULT))
    self.share_deadline=time.monotonic()+90
    self.send('share_missing',id=game_id)
    self.status='No tenés una copia. Podés aceptar el guardado del anfitrión o elegir Partida nueva.'
    return
   if local['role']!=self.p.room.role:raise ValueError('Para retomar, conservá el mismo lado de jugador.')
   from user_profiles import Store as Profiles
   if local['profile']!=Profiles(self.p.root).active()['id']:raise ValueError('Esta partida pausada pertenece a otro perfil local.')
   consent=self.consent if self.game_id==game_id else False
   if self.p.room.local_ready:self.p.room.ready(False)
   self.reset();self.consent=consent;self.game_id=game_id;self.agreement=self.store.agree(game_id,offer);self.send('choice',offer=self.store.offer(game_id),agreement=self.agreement);self.status='Comparando el historial guardado con el rival.'
  elif kind=='choice':
   if not self.game_id or self.p.room.role!=1:raise ValueError('No hay una reanudación propuesta.')
   agreement=self.store.agree(self.game_id,m['offer'])
   if agreement!=m['agreement']:raise ValueError('El rival eligió otro punto de reanudación.')
   self.store.validate_agreement(self.game_id,agreement);self.agreement=agreement;self.send('agreed',agreement=agreement);self.prepare()
  elif kind=='agreed':
   if not self.game_id or self.p.room.role!=2 or m['agreement']!=self.agreement:raise ValueError('No coincide el punto de reanudación.')
   self.prepare()
  elif kind=='ready':
   if m.get('id')!=self.game_id or m.get('frames')!=self.agreement['frames']or not isinstance(m.get('sha256'),str)or len(m['sha256'])!=64:raise ValueError('El rival preparó otro estado.')
   self.remote_ready=m['sha256']
  else:raise ValueError('Mensaje de reanudación desconocido.')
 def prepare(self):
  self.preparation=Preparation(self.store,self.game_id,self.agreement,self.p.room.local_path);self.status='Recuperando la pelea en el punto común…'
 def poll(self):
  if self.launched:return
  room=self.p.room
  if self.share_deadline and time.monotonic()>=self.share_deadline:
   raise ValueError('Venció la espera del guardado. Podés iniciar una partida nueva en esta sala.')
  if self.waiting and room.connected:
   if room.role!=1:self.send('request',id=self.game_id);self.status='Pidiendo al anfitrión retomar esta pelea.';self.waiting=False;return
   local=self.store.load(self.game_id)[0]
   if local['role']!=1:raise ValueError('Esta partida se creó con el otro rol.')
   self.share_offer=self.store.offer(self.game_id);self.share_deadline=time.monotonic()+120
   self.send('offer',offer=self.share_offer);self.waiting=False
  if not self.preparation:return
  result=self.preparation.poll()
  if self.preparation.error:raise ValueError(self.preparation.error)
  if not result:return
  if room.role==1 and self.share_waiting and not self.upload_done:
   if self.upload is None:
    self.upload=self.preparation.path.read_bytes()
    seed=self.preparation.path.with_name('SCORE_READY.json')
    data=json.loads(seed.read_text()) if seed.is_file() else {}
    self.send('share_begin',id=self.game_id,header=describe(self.upload,data.get('wins',[0,0])))
   if len(room.out)<8192:
    start=self.upload_offset
    piece=self.upload[start:start+CHUNK]
    self.send('share_chunk',id=self.game_id,offset=start,data=base64.b64encode(piece).decode('ascii'))
    self.upload_offset+=len(piece)
    if self.upload_offset==len(self.upload):
     self.upload_done=True;self.upload=None;self.share_waiting=False
   return
  if not self.sent_ready:self.send('ready',id=self.game_id,frames=self.agreement['frames'],sha256=result['sha256']);self.sent_ready=True
  if self.remote_ready:
   self.share_deadline=None
   if self.remote_ready!=result['sha256']:raise ValueError('Los estados reconstruidos difieren. Los guardados se conservan.')
   if self.p.resume_state is None and not self.p.proc:
    self.p.resume_state=self.preparation.path;self.status='Mismo estado verificado. Cada jugador confirma que volvió con Estoy listo; el anfitrión retoma.';self.p.emit('resume_ready',text=self.status)
   if room.local_ready!=self.consent:room.ready(self.consent)
  if self.auto_start and room.can_start():self.auto_start=False;room.start_game()
