from pathlib import Path
import tkinter as tk
from tkinter import ttk
from inline_workspace import open_panel
import json,subprocess,shutil,uuid
from spectators import Host,Receiver,invitation
from owned_job import OwnedJob
class Panel:
 def __init__(self,app):
  self.app=app;self.host=None;self.receiver=None;self.proc=None;self.job=None;self.directory=None
  self.w=open_panel(app.root,'Espectadores');self.w.protocol('WM_DELETE_WINDOW',self.close)
  f=ttk.Frame(self.w,padding=16);f.pack(fill='both',expand=True)
  ttk.Label(f,text='Ver una partida sin ocupar un lugar de jugador',font=('Segoe UI',12,'bold')).pack(anchor='w')
  ttk.Label(f,text='Compartí una invitación para mirar por Internet. Hasta cuatro personas pueden entrar, salir y volver mientras la transmisión siga abierta. Para ver desde Kaillera o FC2 también podés usar la lista de partidas de ese modo.',wraplength=620).pack(anchor='w',pady=10)
  buttons=ttk.Frame(f);buttons.pack(anchor='w')
  for text,fn in [('Invitar a mirar mi partida',self.publish),('Ver una partida',self.watch),('Detener transmisión / vista',self.stop)]:ttk.Button(buttons,text=text,command=lambda fn=fn:app.action(fn)).pack(side='left',padx=(0,6))
  self.code=tk.StringVar();ttk.Entry(f,textvariable=self.code,state='readonly').pack(fill='x',pady=(14,6))
  ttk.Button(f,text='Copiar invitación de espectador',command=self.copy).pack(anchor='w')
  self.status=tk.StringVar(value='El anfitrión abre la partida, activa la transmisión y comparte la invitación.');ttk.Label(f,textvariable=self.status,wraplength=620).pack(anchor='w',pady=15)
  ttk.Button(f,text='Volver a la última partida observada',command=lambda:app.action(self.return_to_watch)).pack(anchor='w')
  self.roster=tk.StringVar(value='Espectadores: 0/4');ttk.Label(f,textvariable=self.roster,wraplength=660).pack(anchor='w',pady=8)
  ttk.Label(f,text='Invitación que recibiste:').pack(anchor='w',pady=(8,0))
  self.watch_invitation=tk.StringVar();ttk.Entry(f,textvariable=self.watch_invitation).pack(fill='x',pady=6)
  ttk.Button(f,text='Pegar y ver',command=lambda:app.action(self.paste_watch)).pack(anchor='w')
 def publish(self):
  if self.host:raise ValueError('Ya estás compartiendo esta partida.')
  relay=self.app.relay_game()
  if relay and relay.proc:session=relay.directory;rom=relay.rom
  elif self.app.p.proc:session=self.app.p.qa;rom=self.app.p.room.local_path
  else:
   import player_sessions
   active=player_sessions.active(self.app.home)
   if not active:raise ValueError('Iniciá primero una partida con grabación activa.')
   session=active[0][1];rom=session/'game.bin'
  if not(Path(session)/'initial.gst').exists():raise ValueError('Esperá a que la partida quede sincronizada.')
  from nat_observers import Host as AutomaticHost
  server=None
  room=self.app.p.room
  if getattr(room,'nat_signal',None)and room.nat_signal.code:server=tuple(room.nat_signal.code['server'])
  elif self.app.kaillera_panel and self.app.kaillera_panel.tv.endpoint:server=self.app.kaillera_panel.tv.endpoint
  self.host=AutomaticHost(self.app.home,session,rom,self.app.values['nick'].get(),server=server)
  self.status.set('Preparando la invitación para mirar…')
 def paste_watch(self):
  try:self.watch_invitation.set(self.w.clipboard_get().strip())
  except tk.TclError:raise ValueError('Copiá primero la invitación de espectador.')
  self.watch()
 def copy(self):
  if not self.code.get():self.status.set('Primero elegí Invitar a mirar mi partida.');return
  self.w.clipboard_clear();self.w.clipboard_append(self.code.get());self.status.set('Invitación copiada.')
 def watch(self):
  if self.app.is_playing()or self.receiver:raise ValueError('Cerrá la partida o vista actual antes de mirar otra.')
  code=self.watch_invitation.get().strip()
  if not code:raise ValueError('Pegá la invitación de espectador en el campo de abajo.')
  self.watch_code(code)
 def return_to_watch(self):
  import observer_bookmarks
  code=observer_bookmarks.last(self.app.home,self.app.profiles.active()['id'],self.app.values['rom'].get())
  if not code:raise ValueError('Todavía no hay una partida observada guardada en este perfil.')
  self.watch_code(code)
 def watch_code(self,code):
  if self.app.is_playing()or self.receiver:raise ValueError('Cerrá la partida o vista actual antes de volver.')
  self.directory=self.app.home/'local'/('spectator_'+uuid.uuid4().hex[:10]);rom=Path(self.app.values['rom'].get())
  self.receiver=Receiver(code,self.directory,rom,self.app.home/'assets/emulator/Gens15MHZero.exe',nick=self.app.values['nick'].get());self.status.set('Conectando como espectador… Podés salir y volver mientras siga disponible.')
  import observer_bookmarks
  observer_bookmarks.save(self.app.home,self.app.profiles.active()['id'],code,rom)
 def poll(self):
  if self.host:
   if self.host.code:self.code.set(self.host.code)
   self.status.set(self.host.status)
   names=self.host.names();self.roster.set('Espectadores: '+str(len(names))+'/4'+(' · '+', '.join(names)if names else''))
  if self.receiver:
   if self.receiver.error:self.status.set(self.receiver.error);self.stop(preserve_status=True);return
   if not self.proc and self.receiver.ready.is_set():self.launch()
   if self.proc:
    if self.proc.poll()is not None:self.stop();return
    self.status.set('Mirando · '+str(self.receiver.frames)+' cuadros recibidos. Podés salir y volver a esta transmisión.')
    if hasattr(self,'roster'):
     names=getattr(self.receiver,'watchers',[]);self.roster.set('Espectadores: '+str(len(names))+'/4'+(' · '+', '.join(names)if names else''))
 def launch(self):
  root=self.app.home;d=self.directory;gens=d/'gens';gens.mkdir()
  for p in(root/'assets/emulator').iterdir():
   if p.is_file():shutil.copy2(p,gens/p.name)
  rom=Path(self.app.values['rom'].get()).resolve();shutil.copy2(rom,d/'game.bin')
  (gens/'Gens.cfg').write_text((root/'assets/Gens.cfg').read_text().replace('@SESSION@',d.as_posix()))
  from launcher import lua
  cfg={'root':d.as_posix()+'/','rom':(d/'game.bin').as_posix(),'dll':(root/'genzero_ggpo_v08.dll').as_posix(),'video_dll':(root/'genzero_video_v01.dll').as_posix()}
  (d/'spectator.lua').write_text((root/'spectator.lua').read_text().replace('SPECTATOR_CONFIG',lua(cfg)),encoding='utf-8')
  self.job=OwnedJob();self.proc=subprocess.Popen([str(gens/'Gens15MHZero.exe'),str(d/'game.bin'),'-lua',str(d/'spectator.lua')],cwd=gens,creationflags=subprocess.CREATE_NO_WINDOW);self.job.assign(self.proc)
 def stop(self,preserve_status=False):
  if self.host:self.host.close();self.host=None;self.code.set('')
  if self.receiver:self.receiver.close();self.receiver=None
  if self.job:self.job.close();self.job=None
  if self.proc:self.proc.wait(timeout=5);self.proc=None
  if not preserve_status:self.status.set('Transmisión / vista detenida. La partida de los jugadores sigue por separado.')
 def close(self):self.stop();self.w.destroy();self.app.spectator_panel=None
