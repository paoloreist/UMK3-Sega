"""Two-player room UI. Network/controller code is also exercised by headless QA."""
from pathlib import Path
import ipaddress,json,os,time,queue,threading,tkinter as tk
import my_ip
import invitations
from network_session import NetworkSession
from video_capture import VideoRecorder
import recordings
from fightcade_ui import Panel as FightcadePanel
import kaillera_bridge
import network_wizard,network_store
from tkinter import ttk, filedialog, scrolledtext
from inline_workspace import Workspace, open_panel, messagebox, simpledialog
import desktop_shell
import media_library
from participant import Participant
from local_play import LocalPlay
import controls
from catalog import Catalog
import network_diagnostics as netdiag
import radmin_updater
HERE=Path(__file__).resolve().parent
# El servidor propio conserva su transporte y sus invitaciones antiguas.
CONEXIONES_VISIBLES = ('P2P por IP',)
if(HERE/'runtime/tcl/tcl8.6').exists():
 os.environ['TCL_LIBRARY']=str(HERE/'runtime/tcl/tcl8.6');os.environ['TK_LIBRARY']=str(HERE/'runtime/tcl/tk8.6')

class App:
 def __init__(self):
  self.root=tk.Tk();self.root.iconbitmap(default=str(HERE/"assets/umk3.ico"));self.root.title('GenZero Rollback 0.72 · GenZero + Fightcade');desktop_shell.configure_window(self.root);self.workspace=Workspace(self.root);self.home=HERE;self.editor=None;self.network_wizard=None;self.kaillera_panel=None;self.local=LocalPlay(HERE);self.video=VideoRecorder(HERE);self.video_started=0;self.network=NetworkSession(HERE);self.network_callback=None;self.quick_network_pending=False;self.quick_network_resume=None
  self.values={k:tk.StringVar(value=v)for k,v in {'allow_kaillera_tv':'1','compact_windows':'1','replay_analysis':'1','nick':'Jugador','mode':'Crear sala (P1)','peer':'','rom':'','local_rom':'','local_port':'','host_port':'','bindings':'','game_mode':'Mortal Kombat','mk_game':'Ultimate Mortal Kombat 3 — Original USA','custom_rom':'','custom_local_rom':'','connection':'P2P por IP','server':'','room_code':''}.items()}
  if(HERE/'preferencias.json').exists():
   try:
    for k,v in json.loads((HERE/'preferencias.json').read_text(encoding='utf-8')).items():
     if k in self.values and isinstance(v,str):self.values[k].set(v)
   except (ValueError,OSError):pass
  from user_profiles import Store
  from profile_migration import migrate as migrate_profiles
  migrate_profiles(HERE)
  self.profiles=Store(HERE,self.values['nick'].get());self.values['nick'].set(self.profiles.active()['nick']);self.profile_panel=None
  from history_analysis import Analyzer
  self.history_analyzer=Analyzer(HERE,self.profiles)
  from window_policy import Policy
  self.window_policy=Policy(self);self.spectator_panel=None;self.kaillera_tv_pending=False;self.kaillera_tv_status=tk.StringVar(value="Elegí un servidor Kaillera para mirar partidas.")
  if self.values['connection'].get() not in CONEXIONES_VISIBLES:
   self.values['connection'].set('P2P por IP')
  self.p=Participant(HERE);self.replay=recordings.Player(HERE);self.closing=False;self.error_banner=None;self.message=tk.StringVar();self.status=tk.StringVar(value='Creá una sala o uníte a la de tu amigo.');self.game_caption=tk.StringVar(value='Juego de la sala: todavía no elegido.')
  saved_rom=self.values['rom'].get()
  if saved_rom and Path(saved_rom).is_file():
   try:self.p.room.select_game(saved_rom)
   except (OSError,ValueError):pass
  self.catalog=Catalog(HERE);self.mk_rom_ready=False;self.last_game_mode=None
  self.mk_art=tk.PhotoImage(master=self.root,file=str(HERE/'assets/umk3_classic.png'));self.mk_thumb=self.mk_art.subsample(4)
  self.blank_cover=tk.PhotoImage(master=self.root,width=self.mk_thumb.width(),height=self.mk_thumb.height())
  desktop_shell.build_header(self, self.workspace.home)
  self.tabs=ttk.Notebook(self.workspace.home);self.tabs.pack(fill='both',expand=True,padx=12,pady=(0,5))
  f = ttk.Frame(self.tabs, padding=(14, 10))
  self.tabs.add(f, text='P2P')
  f.columnconfigure(0, weight=1)
  f.rowconfigure(0, weight=1)
  self.build_local()
  self.build_kaillera_navigation()

  room_page = ttk.Frame(f)
  room_page.grid(row=0, column=0, sticky='nsew')
  room_page.columnconfigure(0, weight=1)
  room_page.rowconfigure(4, weight=1)
  connection = ttk.Frame(room_page)
  connection.grid(row=0, column=0, sticky='ew')
  connection.columnconfigure(0, weight=1)
  self.connection_panel = connection

  title = ttk.Frame(connection)
  title.grid(row=0, column=0, sticky='ew')
  title.columnconfigure(0, weight=1)
  ttk.Label(title, text='Sala entre jugadores', font=('Segoe UI', 16, 'bold'),
            foreground='#1a3240').grid(row=0, column=0, sticky='w')
  ttk.Button(title, text='Espectadores…', command=self.open_spectators).grid(row=0, column=1, sticky='e')

  room_tools = ttk.Frame(connection)
  room_tools.grid(row=1, column=0, sticky='ew', pady=(8, 2))
  self.create = ttk.Button(room_tools, text='Crear sala', style='Accent.TButton',
                           command=lambda: self.action(lambda: self.connect(1)))
  self.create.grid(row=0, column=0, sticky='w', padx=(0, 6))
  self.join = ttk.Button(room_tools, text='Unirse a sala', command=lambda: self.action(lambda: self.connect(2)))
  self.join.grid(row=0, column=1, sticky='w', padx=(0, 8))
  self.leave = ttk.Button(room_tools, text='Salir de sala', command=self.disconnect)
  self.leave.grid(row=0, column=2, sticky='w', padx=(0, 8))
  self.share_scope = tk.StringVar(value='Por Internet')
  self.scope_choice = ttk.Combobox(room_tools, textvariable=self.share_scope,
                                   values=['Por Internet', 'En la misma casa / LAN'], state='readonly', width=22)
  self.scope_choice.grid(row=0, column=3, sticky='w')
  self.p2p_show_invite = tk.BooleanVar(value=False)
  self.p2p_invite_toggle = ttk.Checkbutton(room_tools, text='Ver invitación', variable=self.p2p_show_invite,
                                            command=self.refresh_share)
  self.p2p_invite_toggle.grid(row=0, column=4, sticky='w', padx=(6, 0))

  self.ip_buttons = ttk.Frame(connection)
  self.copy_local_main = ttk.Button(self.ip_buttons, text='Copiar IP local', command=lambda: self.copy_my_ip('lan'))
  self.copy_internet_main = ttk.Button(self.ip_buttons, text='Copiar IP Internet', command=lambda: self.copy_my_ip('public'))
  self.copy_radmin_main = ttk.Button(self.ip_buttons, text='Copiar IP Radmin', command=lambda: self.copy_my_ip('radmin'))
  for column, button in enumerate((self.copy_local_main, self.copy_internet_main, self.copy_radmin_main)):
      button.grid(row=0, column=column, sticky='w', padx=(0, 6))
  ttk.Button(self.ip_buttons, text='Copiar datos de red', command=lambda: self.action(self.copy_network_details)).grid(row=0, column=3)
  self.room_code = ttk.Entry(connection, textvariable=self.values['room_code'])

  self.share_panel = ttk.LabelFrame(connection, text='Invitación de la sala', padding=(10, 4))
  self.share_panel.grid(row=2, column=0, sticky='ew', pady=(6, 0))
  self.share_panel.columnconfigure(0, weight=1)
  self.share_hint = tk.StringVar()
  self.share_preview = tk.StringVar()
  self.share_feedback = tk.StringVar()
  self._share_token = None
  ttk.Label(self.share_panel, textvariable=self.share_hint, foreground='#45625e', wraplength=570).grid(
      row=0, column=0, columnspan=2, sticky='w')
  self.share_entry = ttk.Entry(self.share_panel, textvariable=self.share_preview, state='readonly', width=18)
  self.share_entry.grid(row=1, column=0, sticky='ew', pady=(4, 0))
  self.share_button = ttk.Button(self.share_panel, text='Copiar invitación', style='Accent.TButton',
                                 command=lambda: self.action(self.copy_code))
  self.share_button.grid(row=1, column=1, sticky='w', padx=(8, 0), pady=(4, 0))
  self.share_retry = ttk.Button(self.share_panel, text='Buscar mi IP de nuevo', command=self.discover_my_ip)
  self.share_retry.grid(row=2, column=0, sticky='w', pady=(4, 0))
  self.network_copy = ttk.Button(self.share_panel, text='Copiar acceso a la red', command=lambda: self.action(self.copy_network_details))
  self.network_copy.grid(row=2, column=1, sticky='e', pady=(4, 0))
  self.share_feedback_label = ttk.Label(self.share_panel, textvariable=self.share_feedback, wraplength=570, foreground='#276044')
  self.share_feedback_label.grid(row=3, column=0, columnspan=2, sticky='w')

  self.kaillera_banner = ttk.Frame(room_page)
  self.kaillera_banner.grid(row=0, column=0, sticky='ew')
  self.kaillera_banner.columnconfigure(0, weight=1)
  ttk.Label(self.kaillera_banner, text='Sala de Kaillera', font=('Segoe UI', 15, 'bold')).grid(row=0, column=0, sticky='w')
  self.kaillera_status_label = ttk.Label(self.kaillera_banner, wraplength=580)
  self.kaillera_status_label.grid(row=1, column=0, sticky='w')
  banner_actions = ttk.Frame(self.kaillera_banner)
  banner_actions.grid(row=2, column=0, sticky='w')
  for index, (caption, callback) in enumerate((
      ('Partidas pausadas…', self.open_paused),
      ('Volver a Kaillera', lambda: self.action(self.open_kaillera)),
      ('Reintentar', lambda: self.action(lambda: self.kaillera_panel.retry())),
      ('Espectar…', lambda: self.action(self.open_kaillera_tv)),
      ('Cerrar encuentro', lambda: self.action(lambda: self.kaillera_panel.close())),
  )):
      ttk.Button(banner_actions, text=caption, command=callback).grid(
          row=index // 3, column=index % 3, sticky='w', padx=(0, 6), pady=2)
  self.kaillera_banner.grid_remove()

  match = ttk.Frame(room_page)
  match.grid(row=1, column=0, sticky='ew', pady=(7, 0))
  match.columnconfigure(0, weight=1)
  self.p2p_action_row = ttk.Frame(match)
  self.p2p_action_row.grid(row=0, column=0, sticky='ew', pady=(0, 5))
  self.ready_button = ttk.Button(self.p2p_action_row, text='Estoy listo', style='Accent.TButton',
                                 command=lambda: self.action(self.ready_network_game))
  self.ready_button.grid(row=0, column=0, sticky='w', padx=(0, 6))
  self.start_button = ttk.Button(self.p2p_action_row, text='Iniciar partida', command=lambda: self.action(self.start_network_game))
  self.start_button.grid(row=0, column=1, sticky='w', padx=(0, 6))
  self.stop_button = ttk.Button(self.p2p_action_row, text='Terminar partida', command=self.stop_current_game)
  self.stop_button.grid(row=0, column=2, sticky='w')
  ttk.Label(match, textvariable=self.status, wraplength=585).grid(row=1, column=0, sticky='w')
  self.p2p_game_label = ttk.Label(match, textvariable=self.game_caption, wraplength=585, foreground='#45625e')
  self.p2p_game_label.grid(row=2, column=0, sticky='w', pady=(2, 0))

  saved_actions = ttk.Frame(room_page)
  saved_actions.grid(row=2, column=0, sticky='ew', pady=(7, 5))
  self.p2p_kind = tk.StringVar(value='Partida nueva')
  self.p2p_return = ttk.Button(saved_actions, text='Retomar partida', command=lambda: self.action(self.begin_p2p_return))
  self.p2p_return.grid(row=0, column=0, sticky='w', padx=(0, 6))
  self.p2p_saved_button = ttk.Button(saved_actions, text='Elegir pelea guardada…', command=self.open_paused)
  self.p2p_saved_button.grid(row=0, column=1, sticky='w', padx=(0, 6))
  self.p2p_new_button = ttk.Button(saved_actions, text='Partida nueva', command=lambda: self.action(self.select_new_p2p))
  self.p2p_new_button.grid(row=0, column=2, sticky='w', padx=(0, 6))
  self.p2p_kind_label = ttk.Label(saved_actions, textvariable=self.p2p_kind, foreground='#45625e')
  self.p2p_kind_label.grid(row=0, column=3, sticky='w')

  self.p2p_details = ttk.Frame(room_page)
  self.p2p_details.grid(row=4, column=0, sticky='nsew', pady=(4, 0))
  self.p2p_details.rowconfigure(0, weight=1)
  self.p2p_details.columnconfigure(0, weight=3)
  self.p2p_details.columnconfigure(1, weight=2)
  chatbox = ttk.LabelFrame(self.p2p_details, text='Chat de sala', padding=5)
  chatbox.grid(row=0, column=0, sticky='nsew', padx=(0, 8))
  chatbox.columnconfigure(0, weight=1)
  chatbox.rowconfigure(0, weight=1)
  self.chat = scrolledtext.ScrolledText(chatbox, width=20, height=3, wrap='word', state='disabled',
                                        font=('Segoe UI', 10), background='white', foreground='#1a3240',
                                        borderwidth=1, relief='solid', padx=6, pady=4)
  self.chat.grid(row=0, column=0, columnspan=2, sticky='nsew')
  self.entry = ttk.Entry(chatbox, textvariable=self.message, width=10)
  self.entry.grid(row=1, column=0, sticky='ew', pady=(4, 0))
  self.entry.bind('<Return>', lambda event: self.send())
  self.send_button = ttk.Button(chatbox, text='Enviar', command=self.send)
  self.send_button.grid(row=1, column=1, sticky='e', padx=(5, 0), pady=(4, 0))
  users = ttk.LabelFrame(self.p2p_details, text='Jugadores', padding=5)
  users.grid(row=0, column=1, sticky='nsew')
  self.players = ttk.Treeview(users, columns=('name', 'status'), show='headings', height=2)
  for key, heading, width in (('name', 'Jugador', 95), ('status', 'Estado', 105)):
      self.players.heading(key, text=heading, anchor='w')
      self.players.column(key, width=width, minwidth=70, anchor='w')
  self.players.pack(fill='both', expand=True)
  for role in (1, 2):
      self.players.insert('', 'end', iid='p' + str(role), values=('P' + str(role), 'Sin conectar'))

  self.p2p_activity_visible = tk.BooleanVar(value=False)
  self.p2p_activity_button = ttk.Checkbutton(room_page, text='Ver actividad de la sala',
                                             variable=self.p2p_activity_visible, command=self.refresh_share)
  self.p2p_activity_button.grid(row=3, column=0, sticky='w', pady=(2, 0))

  # A saved-match list takes the room's full page. Closing returns to its previous state.
  self.p2p_saved = ttk.Frame(f)
  self.p2p_saved_panel = None
  self.p2p_saved.grid(row=0, column=0, sticky='nsew')
  self.p2p_saved.grid_remove()

  def show_saved_room(event):
      if event.widget is self.p2p_saved:
          room_page.grid_remove()
          if self.p2p_saved_panel:
              self.p2p_saved_panel.table.focus_set()

  def restore_room(event):
      if event.widget is self.p2p_saved and not self.p2p_saved.winfo_manager():
          room_page.grid()
          self.p2p_saved_button.focus_set()

  self.p2p_saved.bind('<Map>', show_saved_room)
  self.p2p_saved.bind('<Unmap>', restore_room)
  desktop_shell.build_footer(self, self.workspace.home)
  self.last_match_summary=None;self.summary_mtime=None;self.next_summary_check=0
  self.advanced=ttk.LabelFrame(self.root,text='Conexión avanzada',padding=10)
  self.advanced.columnconfigure(1,weight=1)
  ttk.Checkbutton(self.advanced,text='Minimizar la sala mientras juego y volver al terminar',variable=self.values['compact_windows'],onvalue='1',offvalue='0',command=self.save).grid(row=5,column=0,columnspan=2,sticky='w',pady=6)
  ttk.Checkbutton(self.advanced,text='Contar victorias con análisis de repeticiones',variable=self.values['replay_analysis'],onvalue='1',offvalue='0',command=self.save).grid(row=6,column=0,columnspan=2,sticky='w',pady=4)
  self.connection=ttk.Combobox(self.advanced,textvariable=self.values['connection'],values=CONEXIONES_VISIBLES,state='readonly')
  self.server=ttk.Entry(self.advanced,textvariable=self.values['server'])
  if 'Con servidor (P2P / relay)' in CONEXIONES_VISIBLES:
   ttk.Label(self.advanced,text='Conexión').grid(row=0,column=0,sticky='w')
   self.connection.grid(row=0,column=1,sticky='ew',padx=8)
   ttk.Label(self.advanced,text='Servidor propio').grid(row=2,column=0,sticky='w')
   self.server.grid(row=2,column=1,sticky='ew',padx=8)
  ttk.Label(self.advanced,text='IP del anfitrión').grid(row=1,column=0,sticky='w')
  self.peer=ttk.Entry(self.advanced,textvariable=self.values['peer']);self.peer.grid(row=1,column=1,sticky='ew',padx=8,pady=4)
  self.ip_results=queue.Queue();self.ip_busy=False;self.public_ip=None;self.radmin_ip=None;self.embedded_radmin=False
  self.my_public=tk.StringVar(value='Sin consultar');self.my_lan=tk.StringVar(value='');self.ip_note=tk.StringVar()
  self.my_ip_panel=ttk.LabelFrame(self.advanced,text='Tu IP para compartir si creás la sala',padding=8);self.my_ip_panel.columnconfigure(1,weight=1)
  ttk.Label(self.my_ip_panel,text='Por Internet').grid(row=0,column=0,sticky='w')
  ttk.Entry(self.my_ip_panel,textvariable=self.my_public,state='readonly').grid(row=0,column=1,sticky='ew',padx=8)
  self.copy_public=ttk.Button(self.my_ip_panel,text='Copiar IP',command=lambda:self.copy_my_ip('public'));self.copy_public.grid(row=0,column=2)
  ttk.Label(self.my_ip_panel,text='En tu casa / LAN').grid(row=1,column=0,sticky='w',pady=4)
  self.lan_choice=ttk.Combobox(self.my_ip_panel,textvariable=self.my_lan,state='readonly');self.lan_choice.grid(row=1,column=1,sticky='ew',padx=8)
  self.copy_lan=ttk.Button(self.my_ip_panel,text='Copiar IP local',command=lambda:self.copy_my_ip('lan'));self.copy_lan.grid(row=1,column=2)
  ttk.Label(self.my_ip_panel,textvariable=self.ip_note,wraplength=570).grid(row=2,column=0,columnspan=3,sticky='w',pady=(4,0))
  self.ip_refresh=ttk.Button(self.my_ip_panel,text='Actualizar mis IP',command=self.discover_my_ip);self.ip_refresh.grid(row=3,column=0,columnspan=3,sticky='w',pady=(6,0))
  self.values['connection'].trace_add('write',lambda *args:self.show_my_ip())
  tools=ttk.Frame(self.advanced);tools.grid(row=4,column=0,columnspan=2,sticky='w',pady=(8,0))
  ttk.Button(tools,text='Puertos y configuración…',command=self.options).pack(side='left',padx=(0,8))
  self.diag_button=ttk.Button(tools,text='Diagnóstico de red…',command=self.network_diag);self.diag_button.pack(side='left',padx=(0,8))
  ttk.Button(tools,text='Instrucciones',command=self.open_instructions).pack(side='left')
  ttk.Button(tools,text='Copiar IP Radmin',command=lambda:self.copy_my_ip('radmin')).pack(side='left',padx=(8,0))
  self.fightcade=FightcadePanel(self);self.tabs.insert("end",self.tabs.tabs()[1]);self.discover_my_ip();self.show_my_ip();self.select_game_mode(initial=True);self.root.protocol('WM_DELETE_WINDOW',self.close);self.p.returner.restore_network=self.restore_return_network;self.refresh();self.root.after(30,self.poll)
 def return_live_match(self,provider):
  if provider=='Fightcade':
   import player_sessions
   if not player_sessions.return_active(self.home):raise ValueError('No hay una sesión Fightcade pausada y conectada. Elegí una pelea guardada para el próximo desafío.')
   return
  relay=self.relay_game()
  if not (relay and relay.proc and getattr(relay,'soft',None) and relay.soft.paused):
   raise ValueError('La sesión Kaillera ya no está abierta. Elegí una pelea guardada desde la sala.')
  relay.soft.enter()
 def is_playing(self):
  relay=self.relay_game()
  import player_sessions
  return bool(self.local.proc or self.replay.proc or self.p.proc or self.p.waiting.proc or self.p.room.active or self.fightcade.active or(relay and relay.proc)or(self.spectator_panel and self.spectator_panel.receiver)or getattr(self.kaillera_panel,'restore_preparation',None)or(self.p.resume.preparation and not self.p.resume.preparation.result)or player_sessions.active(self.home))
 def open_spectators(self):
  if self.spectator_panel:self.spectator_panel.w.lift();return
  from spectator_ui import Panel
  self.spectator_panel=Panel(self)
 def open_kaillera_tv(self):
  from kaillera_tv_ui import Panel
  if isinstance(self.spectator_panel,Panel):self.spectator_panel.w.lift();return
  if self.is_playing():raise ValueError('Terminá tu partida o vista actual antes de mirar otra.')
  panel=self.kaillera_panel
  if not panel or panel.closed:
   self.kaillera_tv_pending=True;self.open_kaillera();return
  if not panel.tv.endpoint:
   self.kaillera_tv_pending=True;self.kaillera_tv_status.set('Conectate al servidor en Kaillera; la lista de observación se abrirá después.');return
  if self.spectator_panel:
   if self.spectator_panel.host:raise ValueError('Cerrá la transmisión directa antes de cambiar de vista.')
   self.spectator_panel.close()
  self.spectator_panel=Panel(self,panel.tv.endpoint)
 def open_profiles(self):
  from profile_ui import Panel
  if self.profile_panel and self.profile_panel.w.winfo_exists():self.profile_panel.refresh();self.profile_panel.w.lift();return
  self.profile_panel=Panel(self)
 def open_kaillera(self):
  if self.fightcade.active:raise ValueError("Terminá la demo Fightcade antes de cambiar de modo.")
  if self.kaillera_panel and not self.kaillera_panel.closed:self.kaillera_panel.focus();return
  if self.p.proc or self.local.proc or self.replay.proc or self.p.room.sock or self.p.room.listener or self.p.room.service_active:raise ValueError('Salí de la partida o sala actual antes de abrir Kaillera.')
  self.save();self.error_banner=None
  try:self.kaillera_panel=kaillera_bridge.Panel(self)
  except Exception as error:
   self.kaillera_panel=None;self.kaillera_integrated.set_connected(False);self.kaillera_note.set('No se pudo iniciar Kaillera: '+str(error))
   raise ValueError('No se pudo iniciar Kaillera: '+str(error))from error
 def build_kaillera_navigation(self):
  f=ttk.Frame(self.tabs,padding=10);self.kaillera_page=f;self.tabs.add(f,text='Kaillera')
  bar=ttk.Frame(f);bar.pack(fill='x',pady=(0,8))
  bar.columnconfigure(0,weight=1)
  self.kaillera_note=tk.StringVar(value='Elegí un servidor para entrar al lobby.')
  summary=ttk.Label(bar,textvariable=self.kaillera_note,wraplength=420,justify='left')
  summary.grid(row=0,column=0,sticky='w',padx=(0,8))
  ttk.Checkbutton(bar,text='Permitir espectadores',variable=self.values['allow_kaillera_tv'],onvalue='1',offvalue='0',command=self.save).grid(row=0,column=1,sticky='e')
  ttk.Button(bar,text='Espectar…',command=lambda:self.action(self.open_kaillera_tv)).grid(row=0,column=2,padx=(8,0))
  self.kaillera_setup=ttk.Frame(f)
  row=self.kaillera_setup
  self.kaillera_connection=ttk.LabelFrame(f,text='Opciones de partida',padding=5)
  self.kaillera_selected=tk.StringVar(value='')
  self.kaillera_options_button=ttk.Button(bar,text='Opciones',command=self.toggle_kaillera_options)
  self.kaillera_options_button.grid(row=0,column=3,padx=(6,0))
  self.kaillera_options_button.grid_remove()
  actions=ttk.Frame(self.kaillera_connection);actions.pack(fill='x')
  self.k_ready=ttk.Button(row,command=lambda:self.action(self.ready_network_game));self.k_ready.pack(side='left',padx=(0,6))
  self.k_start=ttk.Button(row,command=lambda:self.action(self.start_network_game));self.k_start.pack(side='left',padx=(0,6))
  ttk.Button(actions,text='Reintentar',command=lambda:self.action(lambda:self.kaillera_panel.retry())).pack(side='left',padx=(0,6))
  ttk.Button(actions,text='Terminar partida',command=self.stop_current_game).pack(side='left')
  ttk.Button(actions,text='Pausar para retomar',command=self.suspend_current_game).pack(side='left',padx=6)
  mode_row=ttk.Frame(self.kaillera_connection);mode_row.pack(fill='x',pady=(5,0))
  self.kaillera_kind=tk.StringVar(value='Partida nueva')
  ttk.Label(mode_row,textvariable=self.kaillera_kind).pack(side='left')
  self.k_new=ttk.Button(mode_row,text='Partida nueva',command=lambda:self.action(self.select_new_kaillera));self.k_new.pack(side='left',padx=8)
  ttk.Button(mode_row,text='Volver a sesión pausada',command=lambda:self.action(lambda:self.return_live_match('Kaillera'))).pack(side='right')
  self.k_server_start=ttk.Button(mode_row,text='Iniciar por servidor',command=lambda:self.action(self.start_kaillera_server));self.k_server_start.pack(side='left')
  ttk.Label(self.kaillera_connection,textvariable=self.status,wraplength=720).pack(fill='x',pady=(5,0))
  self.kaillera_mode_note=tk.StringVar(value='Elegí cómo jugar al crear la partida. Tu rival seguirá esa elección.')
  ttk.Label(self.kaillera_connection,textvariable=self.kaillera_mode_note,wraplength=720).pack(fill='x',pady=(6,0))
  self.kaillera_saved=ttk.Frame(f);self.kaillera_saved_panel=None
  self.kaillera_viewport=ttk.Frame(f)
  from kaillera_room_ui import View
  self.kaillera_integrated=View(self,self.kaillera_viewport,bar)
  self.kaillera_viewport.pack(fill='both',expand=True)
  self.kaillera_directory_requested=False
  def enter_tab(event):
   if event.widget is self.tabs and self.tabs.select()==str(self.kaillera_page) and not self.kaillera_directory_requested:
    self.kaillera_directory_requested=True
    self.kaillera_integrated.load_servers()
  self.tabs.bind('<<NotebookTabChanged>>',enter_tab,add='+')
 def toggle_kaillera_options(self):
  if self.kaillera_connection.winfo_manager():
   self.kaillera_connection.place_forget()
   self.kaillera_options_button.configure(text='Opciones')
  else:
   self.kaillera_connection.place(in_=self.kaillera_viewport,relwidth=1,relheight=1)
   self.kaillera_connection.lift()
   self.kaillera_options_button.configure(text='Volver a la sala')
 def close_kaillera(self):
  if self.kaillera_panel and not self.kaillera_panel.closed:self.kaillera_panel.close()
 def enter_kaillera(self,panel):
  self.tabs.select(self.kaillera_page)
  self.kaillera_note.set(panel.status.get())
 def show_kaillera_room(self,role):
  self.tabs.select(self.kaillera_page);self.root.deiconify();self.root.lift();self.error_banner=None
  self.append('Kaillera: sala preparada. Sos P'+str(role)+'. La conexión se configura automáticamente.')
 def exit_kaillera(self):
  if self.spectator_panel and getattr(self.spectator_panel,'kaillera_tv',False):self.spectator_panel.close()
  self.kaillera_note.set('Kaillera desconectado.');self.kaillera_mode_note.set('Elegí cómo jugar al crear la partida. Tu rival seguirá esa elección.')
  self.kaillera_selected.set('');self.kaillera_kind.set('Partida nueva')
  self.kaillera_saved.place_forget()
  self.kaillera_setup.pack_forget();self.kaillera_options_button.grid_remove();self.kaillera_connection.place_forget();self.kaillera_integrated.set_connected(False)
  self.kaillera_banner.grid_remove();self.connection_panel.grid();self.start_button.configure(text='Iniciar partida');self.refresh()
 def toggle_advanced(self):
  previous=getattr(self,'advanced_page',None)
  if previous is not None and previous.winfo_exists():
   previous.lift()
   return
  self.advanced_page=open_panel(self.root,'Avanzado')
  self.advanced.pack(in_=self.advanced_page, fill='x', padx=12, pady=8)
  self.advanced.lift()
 def show_my_ip(self):
  self.create.configure(text='Crear sala');self.join.configure(text='Unirse a sala')
  if self.values['connection'].get()=='P2P por IP':
   self.my_ip_panel.grid(row=3,column=0,columnspan=2,sticky='ew',pady=(8,0))
   self.join.configure(text='Unirse a sala')
   if not self.public_ip and not self.ip_busy:self.discover_my_ip()
  else:self.my_ip_panel.grid_remove()
 def discover_my_ip(self):
  if self.ip_busy:return
  self.ip_busy=True;self.my_public.set('Buscando…');self.copy_public.configure(state='disabled');self.ip_refresh.configure(state='disabled')
  def read():
   try:self.ip_results.put((my_ip.lan_addresses(),my_ip.public_address(),my_ip.radmin_addresses()))
   except Exception:self.ip_results.put(([],None,[]))
  threading.Thread(target=read,daemon=True).start()
 def poll_my_ip(self):
  try:addresses,public,radmin=self.ip_results.get_nowait()
  except queue.Empty:return
  self.ip_busy=False;self.public_ip=public
  if radmin and not self.radmin_ip:self.radmin_ip=radmin[0]
  self.my_public.set(public or 'No se pudo detectar');self.lan_choice.configure(values=addresses)
  if self.my_lan.get()not in addresses:self.my_lan.set(addresses[0]if addresses else'No disponible')
  self.copy_public.configure(state='normal'if public else'disabled');self.copy_lan.configure(state='normal'if addresses else'disabled');self.ip_refresh.configure(state='normal')
  self.ip_note.set('Pasale a tu amigo la IP de Internet. Para jugar por Internet puede hacer falta abrir el puerto TCP y UDP del anfitrión; detectar la IP no comprueba que esté abierto. 127.0.0.1 sólo sirve en esta PC.')
 def copy_my_ip(self,kind):
  value=self.public_ip if kind=='public'else self.radmin_ip if kind=='radmin'else self.my_lan.get()
  if not value or value=='No disponible':
   self.error_banner='IP Radmin no disponible. No se inicia Radmin para obtenerla; el respaldo integrado se conecta por código.'if kind=='radmin'else'La IP todavía no está disponible. Esperá o usá Actualizar mis IP en Avanzado.';self.refresh();return
  try:ip=ipaddress.IPv4Address(value)
  except (ValueError,TypeError):return
  if ip.is_loopback or ip.is_unspecified:return
  self.root.clipboard_clear();self.root.clipboard_append(str(ip))
 def copy_code(self):
  code=self.share_invitation()
  if not code:raise ValueError(self.share_hint.get())
  self.root.clipboard_clear();self.root.clipboard_append(code)
  self.share_feedback.set('¡Copiada! Mandásela a tu amigo. Él elige Unirse a sala → Pegar y entrar.')
 def paste_code(self):
  self.open_join_dialog()
 def share_invitation(self):
  r=self.p.room
  if r.role!=1 or not(r.sock or r.listener or r.service_active):return ''
  if getattr(r,'nat_signal',None):
   return invitations.encode(r.nat_signal.code)if r.nat_signal.code else''
  if r.radmin:return r.code or ''
  if r.service_active:
   if not r.code or not r.sock:return ''
   return invitations.encode({'v':1,'kind':'service','server':self.values['server'].get().strip(),'code':r.code})
  ip=self.public_ip if self.share_scope.get()=='Por Internet'else self.my_lan.get()
  if not ip or ip=='No disponible':return ''
  try:
   if ipaddress.IPv4Address(ip).is_loopback:return ''
   return invitations.encode({'v':1,'kind':'direct','ip':ip,'port':r.local_port})
  except ValueError:return ''
 def refresh_share(self):
  r = self.p.room
  opened = bool(r.sock or r.listener or r.service_active)
  hosting = opened and r.role == 1
  connected = bool(r.connected)
  playing = bool(self.p.proc)
  returning = bool(self.p.returner.wanted or self.p.waiting.proc)
  code = self.share_invitation()
  if code != self._share_token:
      self.share_feedback.set('')
      self._share_token = code
  self.share_preview.set(code)
  self.share_button.configure(state='normal' if code else 'disabled')

  def visible(widget, show):
      # Preserve focus and a held mouse button across the 30 ms room update.
      if show and not widget.winfo_manager():
          widget.grid()
      elif not show and widget.winfo_manager():
          widget.grid_remove()

  direct = not (r.radmin or r.service_active or getattr(r, 'nat_peer', None))
  can_share_network = bool(opened and r.radmin and getattr(self, 'current_network', None))
  needs_ip = hosting and not code and not (getattr(r, 'nat_signal', None) or r.radmin or r.service_active)
  if code:
      self.share_hint.set('Mandale la invitación a tu rival. Para entrar, debe elegir Unirse a sala y después Pegar y entrar.')
  elif hosting:
      if getattr(r, 'nat_signal', None):
          self.share_hint.set(r.nat_signal.status)
      elif r.radmin:
          self.share_hint.set('Preparando la invitación Radmin…')
      elif r.service_active:
          self.share_hint.set('El servidor está preparando la invitación…')
      elif self.ip_busy:
          self.share_hint.set('Buscando la dirección para compartir la sala…')
      else:
          self.share_hint.set('No se encontró tu IP. Reintentá la búsqueda o elegí En la misma casa / LAN.')
  elif can_share_network:
      self.share_hint.set('Podés compartir el acceso a la red Radmin con otra persona.')
  else:
      self.share_hint.set('')

  visible(self.create, not opened)
  visible(self.join, not opened)
  visible(self.leave, opened)
  visible(self.scope_choice, (not opened and not self.network.backend and self.values['connection'].get()=='P2P por IP')
          or (hosting and direct))
  self.p2p_invite_toggle.configure(text='Ver invitación' if hosting else 'Datos de la red')
  self.share_panel.configure(text='Invitación de la sala' if hosting else 'Acceso a Radmin')
  visible(self.p2p_invite_toggle, connected and (hosting or can_share_network))
  visible(self.share_panel, (hosting or can_share_network) and (not connected or self.p2p_show_invite.get()))
  visible(self.share_entry, bool(code))
  visible(self.share_button, bool(code))
  visible(self.share_retry, needs_ip)
  self.share_retry.configure(state='disabled' if self.ip_busy else 'normal')
  visible(self.network_copy, can_share_network)
  visible(self.share_feedback_label, bool(self.share_feedback.get()))

  visible(self.p2p_action_row, connected or playing or bool(self.p.returner.ticket))
  visible(self.ready_button, connected)
  visible(self.start_button, connected and r.role == 1)
  visible(self.stop_button, playing or bool(self.p.returner.ticket))
  visible(self.p2p_new_button, connected or returning)
  visible(self.p2p_kind_label, connected)
  visible(self.p2p_game_label, opened)
  visible(self.p2p_activity_button, not opened)
  visible(self.p2p_details, opened or self.p2p_activity_visible.get())
 def open_join_dialog(self):
  if getattr(self,'join_dialog',None)and self.join_dialog.winfo_exists():self.join_dialog.lift();return
  w=open_panel(self.root,'Unirse a una sala P2P');self.join_dialog=w;w.columnconfigure(0,weight=1)
  f=ttk.Frame(w,padding=18);f.pack(fill='both',expand=True);f.columnconfigure(0,weight=1)
  ttk.Label(f,text='Pegá la invitación que te pasó tu amigo',font=('Segoe UI',12,'bold')).grid(row=0,column=0,sticky='w',pady=(0,12))
  value=tk.StringVar(master=w);entry=ttk.Entry(f,textvariable=value);entry.grid(row=1,column=0,sticky='ew');entry.focus_set()
  note=tk.StringVar(master=w);ttk.Label(f,textvariable=note,wraplength=600,foreground='#a02424').grid(row=3,column=0,sticky='w',pady=8)
  def enter(paste=False):
   try:
    if paste:value.set(self.root.clipboard_get().strip())
    self.join_invitation(value.get());w.destroy();self.refresh()
   except tk.TclError:note.set('El portapapeles está vacío. Copiá la invitación que te mandó tu amigo.')
   except (ValueError,OSError,AssertionError)as e:note.set(str(e))
  buttons=ttk.Frame(f);buttons.grid(row=2,column=0,sticky='w',pady=12)
  ttk.Button(buttons,text='Pegar y entrar',command=lambda:enter(True)).pack(side='left',padx=(0,8))
  ttk.Button(buttons,text='Entrar',command=enter).pack(side='left',padx=(0,8))
  ttk.Button(buttons,text='Cancelar',command=w.destroy).pack(side='left')
  entry.bind('<Return>',lambda e:enter())
 def join_invitation(self,text):
  self.p.resume.reset()
  self.p.last_paused_id=None
  self.p.returner.stop()
  r=self.p.room
  data=invitations.decode(text,self.values['server'].get(),int(self.values['host_port'].get()or 19730))
  if data['kind']=='observer':self.open_spectators();self.spectator_panel.watch_code(data['code']);return
  if self.p.proc or self.local.proc or self.replay.proc:raise ValueError('Cerrá la partida o el replay antes de entrar.')
  if r.sock or r.listener or r.service_active:raise ValueError('Primero salí de la sala actual.')
  self.p.bindings=self.values['bindings'].get().strip();r.auto_context=None;r.auto_phase='idle'
  if data['kind']=='radmin':
   self.ensure_radmin(lambda:r.open_radmin(2,data['code'],self.values['nick'].get(),backend=self.network.backend),invite=data['code'])
  elif data['kind']=='nat':r.open_nat_invite(2,self.values['nick'].get(),data)
  elif data['kind']=='service':
   self.values['server'].set(data['server']);r.open_automatic(2,data['server'],data['code'],self.values['nick'].get())
  else:
   loop=ipaddress.IPv4Address(data['ip']).is_loopback
   local=int(self.values['local_port'].get()or(19731 if loop else 19730))
   r.open(2,data['ip'],local,data['port'],self.values['nick'].get());self.values['peer'].set(data['ip'])
  self.values['mode'].set('Unirme (P2)');self.error_banner=None;self.save()
 def select_library_game(self):
  if self.values['mk_game'].get()=='Elegir otra ROM…':
   previous_mode=self.values['game_mode'].get()
   path=filedialog.askopenfilename(parent=self.root,filetypes=[('Juego de Genesis','*.bin')])
   if not path:
    self.values['mk_game'].set(self.catalog.games[0]['title']if previous_mode=='Mortal Kombat'else'Elegir otra ROM…');return
   self.values['game_mode'].set('Cualquier ROM');self.values['custom_rom'].set(path);self.values['custom_local_rom'].set(path);self.last_game_mode=None
  else:self.values['game_mode'].set('Mortal Kombat')
  self.select_game_mode()
 def relay_game(self):
  panel=self.kaillera_panel
  return getattr(panel,'relay',None)if panel and not panel.closed else None
 def stop_current_game(self):
  relay=self.relay_game()
  import player_sessions
  if relay and relay.proc:relay.request_close()
  elif player_sessions.stop(self.home):return
  elif self.p.proc:self.p.suspend_game(leave=True)
  elif self.p.waiting.proc or self.p.returner.wanted:
   self.p.waiting.close();self.p.returner.stop();self.p.room.cancel_automatic()
  else:self.p.stop_game()
 def suspend_current_game(self):
  relay=self.relay_game()
  if relay and relay.proc:relay.suspend();return
  import player_sessions
  if player_sessions.pause(self.home):return
  self.p.suspend_game()
 def game_pid(self,for_recording=False):
  import observer_processes,player_sessions
  candidates=set()
  for pid,directory in player_sessions.active(self.home,fresh=for_recording):
   if not for_recording or ((directory/'STARTGO.txt').is_file() and not(directory/'READY_END.txt').exists()):
    candidates.add(pid)
  from video_capture import local_fightcade_pid
  local_fc2=local_fightcade_pid(self.home)
  if local_fc2:candidates.add(local_fc2)
  for pid,directory in observer_processes.active(self.home):
   if not for_recording or (directory/'VIEWER_READY.txt').is_file():candidates.add(pid)
  spectator=getattr(self.spectator_panel,'proc',None)
  for proc in (spectator,self.replay.proc,self.local.proc):
   if proc and proc.poll() is None:candidates.add(proc.pid)
  relay=self.relay_game()
  for child,directory in ((getattr(relay,'proc',None),getattr(relay,'directory',None)),
                           (self.p.waiting.proc,self.p.waiting.directory),(self.p.proc,self.p.qa)):
   if not child or not directory:continue
   try:
    pid=json.loads((directory/'PROCESS.json').read_text())['pid']
    if type(pid)is int and pid>0 and observer_processes.matches(pid,directory/'gens/Gens15MHZero.exe'):
     candidates.add(pid)
   except (OSError,ValueError,KeyError,TypeError):continue
  if len(candidates)==1:return candidates.pop()
  if candidates:raise ValueError('Hay varias ventanas de juego abiertas. Dejá abierta la que querés grabar.')
  raise ValueError('Abrí una partida o una transmisión de GenZero y esperá a que empiece.')
 def refresh_video(self):
  if self.video.proc:
   self.video_button.configure(text='Detener grabación',state='normal')
   self.next_video_check=0
   return
  now=time.monotonic()
  if now<getattr(self,'next_video_check',0):return
  self.next_video_check=now+.3
  try:self.game_pid(for_recording=True)
  except (OSError,ValueError):enabled=False
  else:enabled=True
  self.video_button.configure(text='Grabar MP4',state='normal'if enabled else'disabled')
 def toggle_video(self):
  if self.video.proc:
   self.video.stop();self.video_status.set('Guardando MP4…');return
  self.video.start(self.game_pid(for_recording=True));self.video_started=time.monotonic();self.video_status.set('● Grabando MP4 · imagen y sonido del juego')
 def open_videos(self):
  media_library.show(self, videos=True)
 def open_replays(self):
  if self.replay.proc:
   self.replay.stop();self.video_status.set('Reproducción cerrada.');return
  media_library.show(self)
 def play_replay(self,path):
  if self.is_playing():raise ValueError('Terminá la partida o reproducción actual antes de abrir un replay.')
  meta=self.replay.start(path,self.values['rom'].get())
  self.replay_reported=False
  self.video_status.set('Reproduciendo '+meta['game']+' · Pulsá Replays para cerrar.')
 def build_local(self):
  page = ttk.Frame(self.tabs, padding=(16, 12))
  self.tabs.add(page, text='Jugar solo / local')
  page.columnconfigure(0, weight=1)
  self.local_status = tk.StringVar(value='')
  ttk.Label(page, text='Jugar en esta PC', font=('Segoe UI', 16, 'bold'),
            foreground='#1a3240').grid(row=0, column=0, columnspan=2, sticky='w')
  content = ttk.Frame(page)
  content.grid(row=1, column=0, sticky='nw', pady=(12, 0))
  ttk.Label(content, text='Jugá a solas o con otra persona en esta computadora. Se abre el juego elegido arriba.',
            wraplength=320, foreground='#45625e').grid(row=0, column=0, sticky='w')
  self.local_button = ttk.Button(content, text='Jugar ahora', style='Accent.TButton',
                                 command=lambda: self.action(self.start_local))
  self.local_button.grid(row=1, column=0, sticky='w', pady=(12, 0))
  ttk.Label(content, textvariable=self.local_status, wraplength=320).grid(row=2, column=0, sticky='w', pady=(8, 0))
  self.mk_art_local = tk.Label(page, image=self.mk_art, background='black', borderwidth=0)
  self.mk_art_local.grid(row=1, column=1, sticky='ne', padx=(12, 0), pady=(12, 0))
 def browse_local(self):self.browse_rom()
 def start_local(self):
  if self.fightcade.active:raise ValueError("Terminá la demo Fightcade antes de cambiar de modo.")
  if self.replay.proc:raise ValueError('Cerrá primero el replay con Replays…')
  from game_lease import BUSY,busy
  if busy(self.home):raise ValueError(BUSY)
  if self.p.proc or self.p.room.active:raise ValueError('Terminá la partida online antes de abrir GenZero local.')
  cfg=self.values['bindings'].get().strip()
  if not cfg and(HERE/'config/Controles.cfg').exists():cfg=str(HERE/'config/Controles.cfg')
  if self.control_mode()=='mk' and not self.mk_rom_ready:
   if not self.import_mk_rom():return
  self.local.start(self.values['local_rom'].get()or None,cfg or None,mk=self.control_mode()=='mk')
  self.local_status.set('Mortal Kombat local abierto. El editor de la sala aplica también Bloqueo 2 y Correr 2.'if self.local.has_controls else'GenZero local abierto. Todas sus opciones están en la barra de menús.')
 def control_mode(self):return 'mk'if self.values['game_mode'].get()=='Mortal Kombat'else'generic'
 def show_match_settings(self):
  from match_settings import DEFAULT,host_settings
  relay=self.relay_game()
  if self.p.proc:
   settings=self.p.room.match_settings or DEFAULT
  elif relay and relay.proc:
   settings=self.kaillera_panel.relay_options.get('match_settings',DEFAULT)
  elif self.fightcade.target():settings=DEFAULT
  else:settings=host_settings(self.home,self.values['bindings'].get())
  text='\n'.join(label+': '+('Sí' if value else 'No') for label,value in settings.items())
  messagebox.showinfo('Ajustes online',text+'\n\nLos controles son propios de cada jugador.',parent=self.root)
 def control_target(self):
  relay=self.relay_game()
  if relay and relay.proc:return relay.directory
  if self.fightcade.target():return self.fightcade.target()
  return self.p.qa if self.p.proc else self.local.directory if self.local.proc and self.local.has_controls else None
 def select_game_mode(self,initial=False):
  if self.p.proc or self.local.proc or self.p.room.active or self.editor:raise ValueError('Terminá la partida y cerrá el editor antes de cambiar de modo.')
  mode=self.control_mode()
  if mode=='mk':self.mk_art_local.grid()
  else:self.mk_art_local.grid_remove()
  self.mk_art_header.configure(image=self.mk_thumb if mode=='mk' else self.blank_cover)
  if not initial and self.last_game_mode=='generic':
   self.values['custom_rom'].set(self.values['rom'].get());self.values['custom_local_rom'].set(self.values['local_rom'].get())
  if mode=='mk':
   game=self.catalog.named(self.values['mk_game'].get());self.values['mk_game'].set(game['title'])
   path=self.catalog.recover_umk3()
   if path is None:
    self.mk_rom_ready=False
    self.p.room.local_rom=None;self.p.room.local_path=None
    self.values['rom'].set('');self.values['local_rom'].set('')
    self.mode_hint.configure(text='Importá tu ROM de UMK3')
   else:
    self.mk_rom_ready=True
    self.p.room.select_game(path);self.values['rom'].set(str(path));self.values['local_rom'].set(str(path))
    self.mode_hint.configure(text='UMK3 listo para jugar')
  else:
   path=self.values['custom_rom'].get()
   if path and Path(path).is_file():self.p.room.select_game(path);self.values['rom'].set(path)
   path=self.values['custom_local_rom'].get()
   if path and Path(path).is_file():self.values['local_rom'].set(path)
   self.mode_hint.configure(text=Path(self.values['rom'].get()).name if self.values['rom'].get()else'Elegí un archivo de Genesis para jugar.')
   self.values['mk_game'].set('Elegir otra ROM…')
  cfg=controls.save(HERE,controls.load(HERE,mode),mode);self.values['bindings'].set(str(cfg));self.p.bindings=str(cfg);self.last_game_mode=mode
  self.save()
 def open_controls(self):
  if self.editor and self.editor.window.winfo_exists():self.editor.window.lift();return
  try:self.editor=controls.Editor(self)
  except(ValueError,OSError)as e:messagebox.showerror('Controles',str(e),parent=self.root)
 def append(self,text):
  self.chat.configure(state='normal');self.chat.insert('end',time.strftime('%H:%M')+'  '+text+'\n');self.chat.see('end');self.chat.configure(state='disabled')
 def action(self,fn):
  try:fn();self.error_banner=None
  except (ValueError,OSError,AssertionError)as e:
   self.error_banner=str(e)
   self.append('Sala: '+str(e))
   if self.workspace.active is not self.workspace.home:self.workspace.set_notice(str(e))
   elif self.tabs.select()==str(self.kaillera_page):self.kaillera_note.set(str(e))
   elif self.tabs.select()==str(self.fightcade.frame):self.fightcade.note.set(str(e))
   elif self.tabs.select()==self.tabs.tabs()[-1]:self.local_status.set(str(e))
  self.refresh()
 def open_network_choices(self):
  w=open_panel(self.root,'Redes Radmin');f=ttk.Frame(w,padding=18);f.pack(fill='both',expand=True)
  ttk.Label(f,text='¿Qué querés hacer con la red?',font=('Segoe UI',12,'bold')).pack(anchor='w',pady=(0,12))
  if self.network_notice.get():ttk.Label(f,textvariable=self.network_notice,wraplength=440).pack(anchor='w',pady=(0,10))
  def choose(role):self.open_network_wizard(role)
  if not self.network.backend:
   ttk.Button(f,text='Crear red',command=lambda:choose(1)).pack(fill='x',pady=5)
   ttk.Button(f,text='Unirse a una red',command=lambda:choose(2)).pack(fill='x',pady=5)
  if self.network.backend:
   ttk.Label(f,text=self.network.status,wraplength=480).pack(anchor='w',pady=8)
   ttk.Button(f,text='Desconectar Radmin y usar conexión normal',command=lambda:(self.action(self.disconnect_network),w.destroy())).pack(fill='x',pady=5)
  def invitation():w.destroy();self.action(self.connect_invitation)
  ttk.Button(f,text='Tengo una invitación: pegar y entrar',command=invitation).pack(fill='x',pady=5)
 def connect_invitation(self):
  self.open_join_dialog()
 def open_network_wizard(self,role):
  r=self.p.room
  if r.sock or r.listener or r.service_active or self.p.proc or self.local.proc:
   self.error_banner='Salí de la sala y terminá la partida antes de cambiar de red.';self.refresh();return
  if self.network_wizard and self.network_wizard.window.winfo_exists():self.network_wizard.window.lift();return
  self.network_wizard=network_wizard.Wizard(self,role)
 def connect_network(self,role,config):
  if self.p.proc or self.local.proc or self.p.room.service_active or self.p.room.sock or self.p.room.listener:raise ValueError('Salí de la partida antes de cambiar de red.')
  self.network.connect(config,on_ready=self.network_callback);self.network_callback=None
  self.current_network=config['name'];self.network_notice.set('');self.error_banner=None;self.save();self.refresh()
 def disconnect_network(self):
  if self.p.proc or self.p.room.service_active:raise ValueError('Primero terminá la partida y salí de la sala.')
  self.network.disconnect();self.current_network=None;self.quick_network_pending=False;self.quick_network_resume=None;self.network_notice.set('');self.refresh()
 def toggle_radmin(self):
  if self.fightcade.active:raise ValueError("Terminá la demo Fightcade antes de cambiar de modo.")
  if self.network.backend:
   self.disconnect_network();self.quick_network_pending=False;self.quick_network_resume=None;self.network_notice.set('');return
  r=self.p.room
  if self.p.proc or self.local.proc or self.replay.proc or r.sock or r.listener or r.service_active:raise ValueError('Salí de la sala o partida antes de conectar Radmin.')
  records=network_store.load(self.home)
  if not records:
   self.network_notice.set('No hay una última red guardada. Uníte a una red o creá una para conectar Radmin.')
   self.open_network_choices();return
  # The backend saves/promotes a record only AFTER authenticated membership.
  # Reuse always joins; a missing network is never silently recreated.
  config=dict(records[-1],create=False)
  config.pop('network_uuid_hex',None)
  self.quick_network_resume=self.network_callback
  self.connect_network(2,config);self.quick_network_pending=True
  self.network_notice.set('Conectando a la última red utilizada: '+config['name'])
 def restore_return_network(self,ticket):
  from room_invites import parse_radmin
  info,_=parse_radmin(ticket['route']['invite'])
  network_id=info['network_uuid_hex'].lower()
  def enter():
   if not self.p.returner.wanted or self.p.returner.ticket is not ticket:return
   if self.network.network_id!=network_id:raise ValueError('Conectá la red Radmin de la pelea guardada antes de retomar.')
   if not(self.p.room.sock or self.p.room.service_active):self.p.room.open_radmin(ticket['role'],ticket['route']['invite']if ticket['role']==2 else'',ticket['nick'],backend=self.network.backend)
  if self.network.ready:enter()
  elif not self.network.backend:self.network.connect({'name':info['name'],'password':info['password'],'create':False,'network_uuid_hex':network_id},on_ready=enter)
 def poll_quick_radmin(self):
  if self.network.ready:self.network_notice.set('')
  if not self.quick_network_pending:return
  if self.network.ready:
   self.quick_network_pending=False;self.quick_network_resume=None;self.network_notice.set('')
  elif not self.network.backend:
   self.quick_network_pending=False
   if self.kaillera_panel and not self.kaillera_panel.closed:self.network_callback=self.quick_network_resume
   self.quick_network_resume=None
   self.network_notice.set('No se pudo conectar con la última red. Puede no existir o no estar disponible. Uníte a otra red o creá una.')
   self.open_network_choices()
 def ensure_radmin(self,callback,invite=None):
  if invite:
   import base64
   invite=invitations.decode(invite)['code']
   raw=invite[5:];data=json.loads(base64.urlsafe_b64decode(raw+'='*(-len(raw)%4)))
   config={'name':data['name'],'password':data['password'],'create':False}
   if self.network.backend and(not self.network.config or any(self.network.config[k]!=config[k]for k in ('name','password'))):raise ValueError('Desconectá la otra red Radmin para entrar a la red del anfitrión.')
   if not self.network.backend:self.current_network=config['name'];self.network.connect(config,on_ready=callback);return
  if self.network.ready:callback();return
  if self.network.backend:self.network.on_ready=callback;return
  self.network_callback=callback;self.open_network_choices()
 def copy_network_details(self):
  if not getattr(self,'current_network',None):self.error_banner='Primero conectate a una red desde Redes Radmin.';self.refresh();return
  record=next((r for r in network_store.load(self.home)if r['name']==self.current_network),None)
  if not record:return
  text='Red Radmin: '+record['name']+'\nContraseña: '+record['password']+'\nEn GenZero: Redes Radmin → Unirse a una red.'
  self.root.clipboard_clear();self.root.clipboard_append(text)
  self.share_feedback.set('Acceso a la red copiado (nombre y contraseña). Para jugar, el anfitrión comparte Copiar invitación.')
 def connect(self,role=None):
  if self.control_mode()=='mk' and not self.mk_rom_ready:
   if not self.import_mk_rom():return
  if not self.p.proc and not self.p.room.connected:
   self.p.resume.reset();self.p.last_paused_id=None;self.p.returner.stop()
  if self.fightcade.active:raise ValueError("Terminá la demo Fightcade antes de abrir otra sala.")
  if self.p.proc or self.local.proc or self.replay.proc:raise ValueError('Cerrá la partida o el replay actual antes de conectar.')
  role=role or(1 if self.values['mode'].get().startswith('Crear')else 2)
  if self.network.backend:
   if not self.network.ready:raise ValueError('Esperá a que se encienda Radmin conectado antes de crear o unirte a una sala.')
   if role==2:self.open_join_dialog();return
   self.p.bindings=self.values['bindings'].get().strip();self.p.room.open_radmin(role,'',self.values['nick'].get(),backend=self.network.backend);self.save();return
  if role==2:self.open_join_dialog();return
  self.values['mode'].set('Crear sala (P1)'if role==1 else'Unirme (P2)')
  self.p.bindings=self.values['bindings'].get().strip()
  if self.values['connection'].get()=='Con servidor (P2P / relay)':
   self.p.room.open_automatic(role,self.values['server'].get(),self.values['room_code'].get(),self.values['nick'].get());self.save();return
  r=self.p.room
  if self.share_scope.get()=='Por Internet':
   r.open_nat_invite(1,self.values['nick'].get());self.save();return
  if r.sock or r.listener or r.service_active:raise ValueError('Primero salí de la sala actual.')
  peer=''
  if role==2:
   value=simpledialog.askstring('Unirse a sala P2P','IP del anfitrión. Usá su IP de Internet o, en la misma casa, su IP local.',initialvalue=self.values['peer'].get(),parent=self.root)
   if value is None:return
   peer=value.strip()
   if not peer:raise ValueError('Escribí la IP del anfitrión.')
   ipaddress.IPv4Address(peer);self.values['peer'].set(peer)
  loop=role==2 and ipaddress.IPv4Address(peer).is_loopback
  local=int(self.values['local_port'].get()or(19731 if loop else 19730));remote=int(self.values['host_port'].get()or 19730)
  r.auto_context=None;r.auto_phase='idle'
  r.open(role,peer or '127.0.0.1',local,remote,self.values['nick'].get());self.save()
 def disconnect(self):
  if self.p.proc:self.p.suspend_game(leave=True);self.append('Guardando la pelea antes de salir de la sala…');return
  self.p.close();self.current_network=self.network.config['name']if self.network.config else None;self.values['room_code'].set('');self.share_feedback.set('');self.refresh()
 def open_paused(self):
  from continuity_ui import Panel
  if self.tabs.select()==str(self.kaillera_page):
   if not self.kaillera_saved_panel:self.kaillera_saved_panel=Panel(self,parent=self.kaillera_saved)
   else:self.kaillera_saved_panel.refresh()
   self.kaillera_saved.place(in_=self.kaillera_viewport,relwidth=1,relheight=1)
   self.kaillera_saved.lift()
   self.kaillera_saved_panel.table.focus_set()
  elif self.tabs.select()==str(self.tabs.tabs()[0]):
   if not self.p2p_saved_panel:self.p2p_saved_panel=Panel(self,parent=self.p2p_saved)
   else:self.p2p_saved_panel.refresh()
   self.p2p_saved.grid()
  elif self.tabs.select()==str(self.fightcade.frame):self.fightcade.open_saved()
 def begin_p2p_return(self):
  if self.p.returner.wanted:
   self.select_new_p2p()
   return
  if self.p.room.connected or self.p.proc:raise ValueError('Salí de la sala actual antes de volver a la anterior.')
  if not self.p.returner.ticket:raise ValueError('No hay una sala pausada a la que volver.')
  self.p.returner.enter()
  self.refresh()
 def start_kaillera_server(self):
  panel=self.kaillera_panel
  if not panel or panel.role!=1 or panel.prepared or panel.selected_transport!='kaillera':
   raise ValueError('Esperá a que el rival entre y pulsá Start en la sala Kaillera primero.')
  panel.choose_transport('kaillera');self.refresh()
 def select_new_kaillera(self):
  panel=self.kaillera_panel
  if not panel or panel.closed:return
  if self.p.room.connected and panel.transport in ('direct','radmin'):
   self.select_new_p2p();self.kaillera_kind.set('Partida nueva')
  else:panel.select_new()
  self.refresh()
 def select_new_p2p(self):
  if self.p.proc:raise ValueError('Terminá la pelea en curso primero.')
  self.p.returner.cancel_attempt()
  self.p.resume.cancel()
  self.p.waiting.close()
  self.p.last_paused_id=None
  self.refresh()
 def start_network_game(self):
  if self.p.resume.is_selected() and not self.p.resume_state:
   raise ValueError('Esperá a que ambos GenZero recuperen el guardado.')
  self.p.room.start_game()
 def ready_network_game(self):
  resume=self.p.resume
  if resume.share_prompt:
   resume.accept_transfer();self.refresh();return
  if resume.share_waiting:return
  if resume.is_selected():
   if not resume.preparation and not resume.waiting:resume.request(resume.game_id)
   else:resume.consent=not resume.consent
  else:self.p.room.ready(not self.p.room.local_ready)
 def import_mk_rom(self):
  if self.p.proc or self.local.proc or self.p.room.active or self.editor:
   raise ValueError('Terminá la partida y cerrá el editor antes de importar la ROM.')
  source=filedialog.askopenfilename(parent=self.root,title='Importar ROM UMK3 USA',
                                    filetypes=[('ROM Genesis o ZIP',('*.bin','*.zip'))])
  if not source:return False
  self.catalog.import_umk3(source)
  if self.control_mode()=='mk':self.select_game_mode()
  return True
 def browse_rom(self):
  if self.control_mode()=='mk':
   self.action(self.import_mk_rom);return
  path=filedialog.askopenfilename(parent=self.root,filetypes=[('ROM Genesis BIN','*.bin')])
  if path:
   def change():self.p.room.select_game(path);self.values['rom'].set(path);self.values['local_rom'].set(path);self.mode_hint.configure(text=Path(path).name);self.save()
   self.action(change)
 def save(self):
  if hasattr(self,'profiles'):
   try:self.profiles.rename(self.profiles.active()['id'],self.values['nick'].get())
   except ValueError as e:self.values['nick'].set(self.profiles.active()['nick']);self.append(str(e))
  if self.control_mode()=='generic':
   self.values['custom_rom'].set(self.values['rom'].get());self.values['custom_local_rom'].set(self.values['local_rom'].get())
  controls.atomic(HERE/'preferencias.json',json.dumps({k:v.get()for k,v in self.values.items()if k!='room_code'},ensure_ascii=False,indent=2))
 def send(self):
  def do():self.p.room.chat(self.message.get());self.message.set('')
  self.action(do)
 def open_instructions(self):
  page=open_panel(self.root,'Instrucciones')
  content=scrolledtext.ScrolledText(page,wrap='word',font=('Segoe UI',10),padx=12,pady=10)
  content.pack(fill='both',expand=True)
  content.insert('end',(self.home/'LEEME.txt').read_text(encoding='utf-8-sig',errors='replace'))
  content.configure(state='disabled')
 def options(self):
  w=open_panel(self.root,'Puertos y configuración');f=ttk.Frame(w,padding=16);f.pack(fill='both',expand=True);f.columnconfigure(1,weight=1)
  for n,(key,label)in enumerate([('local_port','Puerto local (vacío: automático)'),('host_port','Puerto del anfitrión (vacío:19730)'),('bindings','Importar botones P1 de Gens.cfg')]):
   ttk.Label(f,text=label).grid(row=n,column=0,sticky='w',pady=6);ttk.Entry(f,textvariable=self.values[key]).grid(row=n,column=1,sticky='ew',padx=8)
  def cfg():
   name=filedialog.askopenfilename(parent=w,filetypes=[('Configuración Gens','*.cfg')])
   if name:self.values['bindings'].set(name);self.p.bindings=name;self.save()
  ttk.Button(f,text='Elegir Gens.cfg…',command=cfg).grid(row=3,column=0,sticky='w',pady=10)
  ttk.Label(f,text='Controles: usá el botón Configurar controles de la sala.\nLos puertos se aplican al conectar de nuevo.\nIP del anfitrión: Radmin o LAN. 127.0.0.1 es sólo esta PC.\nInternet directo puede requerir puertos.',wraplength=560).grid(row=4,column=0,columnspan=2,sticky='w')
 def network_diag(self):
  w=open_panel(self.root,'Diagnóstico de red')
  f=ttk.Frame(w,padding=16);f.pack(fill='both',expand=True);f.columnconfigure(0,weight=1)
  ttk.Label(f,text='Asistente de Red: Diagnóstico y Solución por Niveles (v0.16)',font=('Segoe UI',12,'bold')).pack(anchor='w',pady=(0,8))
  
  adapters_frame=ttk.LabelFrame(f,text='1. Adaptadores Locales y Redes Virtuales',padding=8)
  adapters_frame.pack(fill='x',pady=(0,8))
  adapters_box=ttk.Frame(adapters_frame);adapters_box.pack(fill='x')
  adapters=netdiag.detect_adapters()
  if not adapters:
   ttk.Label(adapters_box,text='No se detectaron adaptadores IPv4 activos.').pack(anchor='w')
  else:
   for a in adapters:
    row=ttk.Frame(adapters_box);row.pack(fill='x',pady=2)
    lbl=f"[{a['kind']}] {a['ip']}"
    ttk.Label(row,text=lbl,font=('Segoe UI',10,'bold' if a['kind']=='Radmin VPN' else 'normal')).pack(side='left')
    def make_copy(val):
     return lambda: (self.root.clipboard_clear(), self.root.clipboard_append(val), messagebox.showinfo('Copiado',f'IP {val} copiada al portapapeles.',parent=w))
    ttk.Button(row,text='Copiar IP',command=make_copy(a['ip'])).pack(side='right')
   rad_row=ttk.Frame(adapters_box);rad_row.pack(fill='x',pady=(6,2))
   u=radmin_updater.RadminUpdater(HERE/'runtime/radmin')
   rad_ver_lbl=ttk.Label(rad_row,text=f'Archivos Radmin: v{u.get_local_version()} (identidad portátil integrada)',font=('Segoe UI',9,'italic'))
   rad_ver_lbl.pack(side='left')
   def check_rad_upd():
    rad_ver_lbl.configure(text='Consultando servidores oficiales de Famatech…')
    def update_worker():
     has_upd,rem_ver,notes=u.check_remote_version()
     self.root.after(0,lambda: w.winfo_exists() and (rad_ver_lbl.configure(text=f'Archivos Radmin: v{rem_ver} — {notes}'), messagebox.showinfo('Actualización Radmin',notes,parent=w)))
    import threading; threading.Thread(target=update_worker,daemon=True).start()
   ttk.Button(rad_row,text='Comprobar versión oficial',command=check_rad_upd).pack(side='right')

  nat_frame=ttk.LabelFrame(f,text='2. Diagnóstico de NAT / STUN (Servidores Google y Cloudflare)',padding=8)
  nat_frame.pack(fill='x',pady=(0,8))
  status_lbl=ttk.Label(nat_frame,text='Presioná "Ejecutar prueba de NAT" para verificar compatibilidad.',wraplength=700)
  status_lbl.pack(anchor='w',pady=(0,4))
  res_box=ttk.Frame(nat_frame);res_box.pack(fill='x')
  nat_type_lbl=ttk.Label(res_box,text='',font=('Segoe UI',10,'bold'))
  nat_type_lbl.pack(anchor='w')
  detail_lbl=ttk.Label(res_box,text='',wraplength=700)
  detail_lbl.pack(anchor='w',pady=(2,0))

  guide_frame=ttk.LabelFrame(f,text='3. Asistente Paso a Paso para Desbloquear Niveles',padding=8)
  guide_frame.pack(fill='both',expand=True,pady=(0,8))
  guide_text=scrolledtext.ScrolledText(guide_frame,height=8,wrap='word',font=('Segoe UI',9))
  guide_text.pack(fill='both',expand=True)
  guide_text.insert('end','Iniciando sondeo automático...')
  guide_text.configure(state='disabled')

  btn_frame=ttk.Frame(f);btn_frame.pack(fill='x',pady=4)
  test_btn=ttk.Button(btn_frame,text='Repetir prueba de NAT')
  test_btn.pack(side='left')
  gw_btn=ttk.Button(btn_frame,text='Abrir configuración del router en navegador')

  def open_router(gw_ip):
   import webbrowser
   webbrowser.open('http://' + gw_ip)

  def on_result(res):
   if not w.winfo_exists():return
   test_btn.configure(state='normal')
   guide=netdiag.get_troubleshooting_guide(res)
   gw=netdiag.get_default_gateway()
   gw_btn.configure(command=lambda: open_router(gw))
   if gw and not gw_btn.winfo_ismapped():
    gw_btn.pack(side='left',padx=(8,0))

   if res['p2p_viable']:
    nat_type_lbl.configure(text=guide['level'],foreground='#795500')
   elif res['nat_type']=='SYMMETRIC_NAT':
    nat_type_lbl.configure(text=f"⚠ {guide['level']}",foreground='#b71c1c')
   else:
    nat_type_lbl.configure(text=f"✖ {guide['level']}",foreground='#b71c1c')
   
   detail_lbl.configure(text=f"IP Pública: {res.get('public_ip','-')} | Puerto mapeado: {res.get('public_port','-')}")
   status_lbl.configure(text=guide['summary'])

   guide_text.configure(state='normal')
   guide_text.delete('1.0','end')
   guide_text.insert('end',f"ESTADO ACTUAL: {guide['level']}\n\n")
   guide_text.insert('end',"PASOS RECOMENDADOS PARA DESBLOQUEAR EL MEJOR NIVEL:\n")
   for i,action in enumerate(guide['actions'],1):
    guide_text.insert('end',f"{i}. {action}\n")
   guide_text.insert('end',"\nALCANCE ACTUAL:\n")
   guide_text.insert('end',"STUN y hole punching son experimentales: no garantizan acceso desde Internet.\n")
   guide_text.insert('end',"Radmin guiado: identidad portátil y redes guardadas; no requiere cuenta web.\n")
   guide_text.configure(state='disabled')

  def start_test():
   test_btn.configure(state='disabled')
   status_lbl.configure(text='Consultando servidores STUN en segundo plano…')
   nat_type_lbl.configure(text='')
   detail_lbl.configure(text='')
   netdiag.run_diagnostics_async(lambda res: self.root.after(0,lambda:on_result(res)))

  test_btn.configure(command=start_test)
  start_test()
 def refresh(self):
  import player_sessions
  relay=self.relay_game();relay_active=bool(relay and relay.proc)
  self.network_light.configure(text=('● Radmin conectado · '+self.network.config['name'])if self.network.ready else'● '+self.network.status if self.network.backend else'● Radmin apagado',foreground='#168346'if self.network.ready else'#a16b00'if self.network.backend else'#66616c')
  net_busy=bool(self.p.proc or self.local.proc or self.replay.proc or self.p.room.sock or self.p.room.listener or self.p.room.service_active or relay_active)
  self.network_toggle.configure(text='Desconectar'if self.network.ready else'Cancelar conexión'if self.network.backend else'Conectar Radmin',state='disabled'if net_busy else'normal')
  self.refresh_video()
  r=self.p.room;opened=bool(r.sock or r.listener or r.service_active);playing=bool(self.p.proc);local=bool(self.local.proc or self.replay.proc)
  native=bool(self.kaillera_panel and not self.kaillera_panel.closed)
  restoring=bool(self.p.resume.preparation and not self.p.resume.preparation.result)
  busy=playing or local or bool(r.active)or self.editor is not None or native or restoring
  self.game_mode.configure(state='disabled'if busy else'readonly');self.mk_games.configure(state='disabled'if busy else'readonly')
  if self.control_mode()=='mk' and self.mk_rom_ready:self.choose.grid_remove()
  else:
   self.choose.configure(text='Importar ROM…' if self.control_mode()=='mk' else 'Cambiar archivo…')
   self.choose.grid(row=0,column=2,padx=(8,0))
  self.local_button.configure(state='disabled'if playing or local or r.active or native or restoring else'normal')
  for widget in [self.create,self.join,self.connection,self.nick,self.peer,self.server,self.room_code]:widget.configure(state='disabled'if opened or r.service_active or self.local.proc else'readonly'if widget is self.connection else'normal')
  if not opened and not self.local.proc:
   automatic=self.values['connection'].get()=='Con servidor (P2P / relay)'
   guided=bool(r.radmin)
   self.peer.configure(state='disabled'if automatic or guided else'normal')
   self.server.configure(state='normal'if automatic else'disabled');self.room_code.configure(state='normal'if automatic or guided else'disabled')
   if automatic:self.server.configure(state='normal')
  self.nick.configure(state='disabled'if opened or native else'normal')
  self.refresh_share()
  self.leave.configure(state='normal'if opened else'disabled');self.ready_button.configure(state='normal'if r.connected and r.matches()and not playing and not local and not r.active and not restoring and not self.p.resume.share_waiting else'disabled',text='Recibir guardado' if self.p.resume.share_prompt else 'Quitar listo' if r.local_ready else 'Estoy listo')
  selected=self.p.resume.is_selected()
  self.p2p_kind.set('Retomar guardada' if selected else 'Partida nueva')
  self.start_button.configure(text='Retomar pelea' if selected else 'Iniciar partida',state='normal' if r.can_start() and (not selected or self.p.resume_state) and not playing and not local and not r.active and not restoring else 'disabled');self.stop_button.configure(state='normal'if playing or self.p.returner.ticket or player_sessions.active(self.home)else'disabled');self.choose.configure(state='disabled'if playing or r.active or restoring else'normal')
  for widget in [self.entry,self.send_button]:widget.configure(state='normal'if r.connected else'disabled')
  for role in [1,2]:
   local=role==r.role;name=(r.nick+' (vos)')if local and opened else r.peer_name if r.connected and not local else'P'+str(role)
   if not opened:status='Sin conectar'
   elif local:status='Jugando'if playing else'Listo'if r.local_ready else'ROM coincide'if r.matches()else'Elegir ROM idéntica'
   elif r.connected:status='Jugando'if r.active else'Listo'if r.peer_ready else'ROM coincide'if r.proposal and r.peer_game==r.proposal['sha']else'Eligiendo ROM'
   else:status='Esperando conexión'
   self.players.item('p'+str(role),values=(name,status))
  if relay_active:
   for widget in(self.create,self.join,self.local_button,self.connection,self.nick):widget.configure(state='disabled')
   self.controls_button.configure(state='normal');self.stop_button.configure(state='normal');self.start_button.configure(state='disabled')
   self.players.item('p'+str(relay.role),values=('Vos · P'+str(relay.role),'Jugando por Kaillera'))
   self.players.item('p'+str(3-relay.role),values=('Rival · P'+str(3-relay.role),'Jugando por Kaillera'))
  if self.spectator_panel and self.spectator_panel.receiver:
   for widget in(self.create,self.join,self.local_button,self.ready_button,self.start_button,self.mk_games,self.choose,self.controls_button):widget.configure(state='disabled')
  if not(self.spectator_panel and self.spectator_panel.receiver)and self.editor is None:self.controls_button.configure(state='normal')
  returning=self.p.returner.wanted
  self.p2p_return.configure(text='Cancelar intento' if returning else 'Retomar partida',
                           state='normal' if returning or (self.p.returner.ticket and not opened and not self.p.proc and not native) else 'disabled')
  self.p2p_saved_button.configure(state='normal' if not playing and not native else 'disabled')
  kaillera_p2p=native and self.p.record_context=='Kaillera' and r.connected
  if kaillera_p2p:
   if not self.k_ready.winfo_manager():self.k_ready.pack(side='left',padx=(6,0))
   if r.role==1 and not self.k_start.winfo_manager():self.k_start.pack(side='left',padx=(6,0))
  else:self.k_ready.pack_forget()
  if not kaillera_p2p or r.role!=1:self.k_start.pack_forget()
  self.k_ready.configure(text=self.ready_button.cget('text'),state=self.ready_button.cget('state') if kaillera_p2p else 'disabled')
  self.k_start.configure(text=self.start_button.cget('text'),state=self.start_button.cget('state') if kaillera_p2p else 'disabled')
  self.kaillera_integrated.saved_button.configure(state='normal' if native and self.kaillera_panel.server_connected and not playing and not relay_active and (r.connected or self.kaillera_panel.role!=2) else 'disabled')
  self.p2p_new_button.configure(state='normal' if (r.connected or returning or self.p.waiting.proc) and not playing and not native else 'disabled')
  self.k_new.configure(state='normal' if native and not playing and self.kaillera_panel.server_connected else 'disabled')
  self.k_server_start.configure(state='normal' if native and self.kaillera_panel.role==1 and not self.kaillera_panel.prepared and self.kaillera_panel.selected_transport=='kaillera' else 'disabled')
  if native and self.kaillera_panel.transport in ('direct','radmin'):self.kaillera_kind.set(self.p2p_kind.get())
  if native:self.game_caption.set('Kaillera · Juego y roles tomados de la partida elegida.'if self.kaillera_panel.role else'Kaillera · Elegí un servidor y una partida en esta pestaña.')
  elif r.proposal:self.game_caption.set(('El juego coincide con el de tu amigo.'if r.matches()else'Tu amigo eligió '+r.proposal['name']+'. Elegí ese juego arriba.')if r.connected else'Juego de la sala: '+r.proposal['name'])
  elif r.local_rom:self.game_caption.set('El juego elegido arriba se usa en la partida.')
  else:self.game_caption.set('Juego de la sala: todavía no elegido.')
  if self.p.returner.ticket and (self.p.returner.wanted or not opened) and self.p.returner.status:self.status.set(self.p.returner.status)
  elif self.error_banner:self.status.set(self.error_banner)
  elif playing:self.status.set('Partida en curso; el chat sigue disponible.'if self.p.qa and(self.p.qa/'STARTGO.txt').exists()else'Preparando GenZero y sincronizando ambos lados…')
  elif self.p.resume.game_id and not self.p.resume.launched and self.p.resume.status:self.status.set(self.p.resume.status)
  elif self.local.proc:self.status.set('Mortal Kombat local · controles de acciones disponibles desde la sala.'if self.local.has_controls else'GenZero local abierto · opciones y controles en sus menús originales.')
  elif native and not r.connected:self.status.set(self.kaillera_panel.status.get())
  elif r.connected:self.status.set('Conectado con '+r.peer_name+(' · Directo'if r.tunnel and r.tunnel.route()=='P2P_DIRECT'else' · Con respaldo'if r.tunnel else'')+'. Ambos marcan Listo; P1 inicia la partida.')
  elif r.radmin and r.code:self.status.set('Esperando al rival por Radmin…' if native else 'Sala Radmin lista. Usá Copiar invitación y esperá a tu amigo.')
  elif getattr(r,'auto_phase','idle')=='normal' and r.service_active:self.status.set('Sala normal: directa con respaldo relay. Esperando al rival…'if r.sock else'Conectando al servidor normal…')
  elif getattr(r,'nat_peer',None):self.status.set(getattr(r,'progress','')or'Conectando P2P automáticamente…')
  elif r.radmin and r.progress:self.status.set(r.progress)
  elif r.radmin and r.code:self.status.set('Sala Radmin creada. Copiá el código de invitación y pasáselo a tu amigo. Esperando conexión…')
  elif r.service_active and r.code:self.status.set('Sala con servidor: compartí Copiar invitación. Incluye la dirección y la sala.')
  elif r.listener:self.status.set('Sala directa creada. Compartí Copiar invitación. Esperando al rival…')
  elif r.connecting:self.status.set('Conectando con el anfitrión…')
  elif self.values['connection'].get()=='Con servidor (P2P / relay)'and not self.values['server'].get().strip():self.status.set('Modo con relay: configurá el servidor en Avanzado. Para P2P sin servidor elegí P2P por IP.')
  else:self.status.set('Radmin conectado: usá Crear sala o Unirse a sala para jugar en esta red.'if self.network.ready else'Crear sala → Copiar invitación → tu amigo: Unirse a sala → Pegar y entrar.')
 def close(self):
  import player_sessions
  relay=self.relay_game()
  if self.p.proc or(relay and relay.proc)or player_sessions.active(self.home):
   if not getattr(self,'exit_after_pause',False):
    self.exit_after_pause=True;self.exit_deadline=time.monotonic()+10;self.stop_current_game();self.append('Guardando antes de cerrar…');self.root.after(100,self.close_after_pause)
   return
  if self.spectator_panel:self.spectator_panel.close()
  self.history_analyzer.close()
  if self.fightcade.active:self.fightcade.stop()
  if self.replay.proc:self.replay.stop()
  if self.local.proc:
   if not messagebox.askyesno('Cerrar GenZero','¿Cerrar también el GenZero local abierto desde esta sala?',parent=self.root):return
   self.local.close_owned()
  if self.editor:self.editor.close()
  if self.kaillera_panel and not self.kaillera_panel.closed:self.kaillera_panel.close()
  if self.video.proc:self.video.stop()
  self.network.disconnect()
  self.closing=True;self.p.close()
  if not self.p.proc and not self.video.proc and not self.fightcade.active:self.root.destroy()
 def poll_match_summary(self):
  if time.monotonic()<self.next_summary_check:return
  self.next_summary_check=time.monotonic()+0.5
  import match_summary
  path=self.home/match_summary.LATEST
  try:
   mtime=path.stat().st_mtime_ns
   if mtime==self.summary_mtime:return
   report=match_summary.read(path)
  except (OSError,ValueError,TypeError):return
  self.summary_mtime=mtime;self.last_match_summary=report
  self.summary_line.configure(text='Última pelea · '+match_summary.details(report))
  if not self.summary_bar.winfo_manager():self.summary_bar.pack(fill='x',pady=(2,0))

 def copy_match_summary(self):
  if self.last_match_summary:
   from match_summary import clipboard_text
   self.root.clipboard_clear()
   self.root.clipboard_append(clipboard_text(self.last_match_summary))

 def close_after_pause(self):
  if not getattr(self,'exit_after_pause',False):return
  import player_sessions
  relay=self.relay_game()
  if self.p.proc or(relay and relay.proc)or player_sessions.active(self.home,True):
   if time.monotonic()>=self.exit_deadline:
    try:
     self.p.force_close()
     if relay and relay.proc:relay.close()
     player_sessions.force_close(self.home)
    except (OSError,TimeoutError) as error:
     self.exit_after_pause=False;self.append('No se pudo cerrar GenZero: '+str(error));return
   self.root.after(100,self.close_after_pause)
  else:self.close()
 def poll(self):
  try:
   if self.spectator_panel:self.spectator_panel.poll()
   request=self.home/'local/RETURN_REQUEST.txt'
   if request.exists():
    request.unlink(missing_ok=True);self.root.deiconify();self.root.lift()
   self.fightcade.poll();self.poll_my_ip();self.p.poll();self.network.poll(leased=bool(self.p.room.radmin));self.poll_quick_radmin();self.local.poll()
   replay_result=self.replay.poll()
   if replay_result and not getattr(self,'replay_reported',False):
    self.replay_reported=True;self.append('Replay: '+('estado final verificado.'if replay_result.get('verified')else str(replay_result.get('status'))))
   result=self.video.poll()
   if result:
    text=('Video guardado: '+result['path'])if result.get('status')=='PASS'else('Grabación: '+result.get('error','No se pudo guardar el video.'))
    self.video_status.set(('Video guardado: '+Path(result['path']).name+' · Abrilo en Mis videos')if result.get('status')=='PASS'else text);self.append(text)
   elif self.video.proc and not(self.video.directory/'STOP.txt').exists():self.video_status.set('● Grabando MP4 · '+str(int(time.monotonic()-self.video_started))+' s')
   for e in self.local.events:
    if e['type']=='local_error':self.error_banner='Controles locales: '+e['text'];self.local_status.set(self.error_banner)
    else:self.local_status.set('GenZero local cerrado. Podés abrir otra partida.')
   self.local.events=[]
   for e in self.p.drain():
    kind=e['type']
    if kind=='room_code':
     self.values['room_code'].set(e['code']);self.error_banner=None
     if not self.kaillera_panel or self.kaillera_panel.closed:self.append('Sala: usá Copiar invitación para invitar a tu amigo.')
    elif kind=='network_ready':self.current_network=e['name'];self.append('Red conectada: '+e['name']+'. '+('Preparando tu invitación…'if self.p.room.role==1 else'Entrando a la partida del anfitrión; no necesitás compartir una IP.'));self.error_banner=None
    elif kind=='radmin_ip':self.radmin_ip=e['ip'];self.embedded_radmin=e.get('embedded',True)
    elif kind=='radmin_status':self.append('Sala: '+e['text'])
    elif kind=='chat':self.append(e['nick']+': '+e['text'])
    elif kind=='connected':self.append('Sala: '+e['nick']+' se conectó.');self.error_banner=None
    elif kind=='disconnected':self.append('Sala: '+e['text'])
    elif kind=='proposal':self.append('Sala: juego elegido: '+e['game']['name'])
    elif kind=='start':
     self.append('Sala: preparando partida…')
     if self.editor and self.p.qa:controls.atomic(self.p.qa/'INPUT_MUTE.txt','editor open')
    elif kind=='emulator_launch':self.append('Sala: GenZero abierto. Esperando conexión GGPO con el rival…')
    elif kind=='engine_ready':self.append('Sala: GGPO conectado. Verificando el estado inicial…')
    elif kind=='go':self.append('Sala: ambos sincronizados. ¡A jugar!')
    elif kind in('pausing','paused_saved','resume_ready'):self.append('Sala: '+e['text'])
    elif kind=='emulator_closed':self.append('Sala: '+(self.p.returner.status if self.p.returner.ticket else'Partida terminada.'))
    elif kind=='recording_saved':self.append('Replay guardado · '+str(e['frames'])+' cuadros · Replays… para reproducir.')
    elif kind=='recording_error':self.append('No se pudo guardar el replay: '+e['text'])
    elif kind=='error':self.error_banner=e['text'];self.append('Sala: '+e['text'])
   self.poll_match_summary()
   self.history_analyzer.poll(busy=bool(self.is_playing()or self.closing or self.values['replay_analysis'].get()=='0'));self.window_policy.poll();self.refresh();self.fightcade.decorate()
  finally:
   if self.closing and not self.p.proc and not self.video.proc and not self.fightcade.active:self.root.destroy()
   else:self.root.after(30,self.poll)
 def run(self):self.root.mainloop()
if __name__=='__main__':App().run()
