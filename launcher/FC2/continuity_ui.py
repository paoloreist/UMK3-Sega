import tkinter as tk
from tkinter import ttk
from inline_workspace import open_panel
from continuity import Store
class Panel:
 def __init__(self,app,parent=None):
  self.app=app;self.store=Store(app.home)
  if parent is None:
   self.w=open_panel(app.root,'Partidas pausadas')
  else:self.w=parent
  f=ttk.Frame(self.w,padding=8);f.pack(fill='both',expand=True)
  ttk.Label(f,text='Partidas guardadas',font=('Segoe UI',12,'bold')).pack(anchor='w')
  self.instructions=tk.StringVar()
  ttk.Label(f,textvariable=self.instructions,wraplength=640).pack(anchor='w',pady=(4,8))
  self.table=ttk.Treeview(f,columns=('date','game','players','provider'),show='headings',height=4)
  for key,title,width in [('date','Guardada',150),('game','Juego',210),('players','Jugadores',230),('provider','Conexión',130)]:self.table.heading(key,text=title);self.table.column(key,width=width)
  self.table.pack(fill='both',expand=True);buttons=ttk.Frame(f);buttons.pack(fill='x',pady=10)
  ttk.Button(buttons,text='Actualizar',command=self.refresh).pack(side='left');ttk.Button(buttons,text='Retomar seleccionada',command=lambda:app.action(self.resume)).pack(side='left',padx=8)
  ttk.Button(buttons,text='Preparar una partida nueva',command=lambda:app.action(self.new_game)).pack(side='left')
  if parent is not None:
   close=parent.grid_remove if parent is getattr(app,'p2p_saved',None) else parent.place_forget if parent is getattr(app,'kaillera_saved',None) else parent.pack_forget
   ttk.Button(buttons,text='Cerrar lista',command=close).pack(side='right')
  self.status=tk.StringVar();ttk.Label(f,textvariable=self.status,wraplength=640).pack(anchor='w');self.refresh()
 def refresh(self):
  self.table.delete(*self.table.get_children())
  panel=self.app.kaillera_panel
  if self.w is getattr(self.app,'kaillera_saved',None):
   providers={'P2P','Radmin','Kaillera'} if self.app.p.room.connected and panel and panel.transport in ('direct','radmin') else {'Kaillera relay'}
   role=self.app.p.room.role if self.app.p.room.connected else 1
   self.instructions.set('Si la sala de servidor cerró, el mismo anfitrión crea otra por servidor, elige el guardado y pulsa Iniciar.')
  elif self.w is getattr(self.app,'p2p_saved',None):
   providers={'P2P','Radmin','Kaillera'};role=self.app.p.room.role if self.app.p.room.connected else None
   self.instructions.set('Con la última sala pausada, los dos pueden pulsar Retomar partida. Para otra pelea guardada, armen una sala con los mismos roles y elijan la pelea.')
  else:
   providers={'Fightcade'};role=None
   self.instructions.set('Si la sesión sigue abierta, usá Volver a sesión pausada. Si terminó, ambos eligen el guardado y abren un desafío casual nuevo.')
  self.rows={m['id']:m for m in self.store.list(self.app.profiles.active()['id']) if m['provider'] in providers and (role is None or m['role']==role)}
  for m in self.rows.values():self.table.insert('','end',iid=m['id'],values=(m['created_utc'][:19].replace('T',' '),m['rom_name'],' / '.join(m['players']),m['provider']))
 def resume(self):
  selection=self.table.selection()
  if not selection:raise ValueError('Elegí una partida pausada.')
  m=self.rows[selection[0]]
  if m['provider']in('Fightcade','Kaillera relay'):
   if m['provider']=='Kaillera relay':
    panel=self.app.kaillera_panel
    if not panel or panel.closed or not panel.server_connected:raise ValueError('Primero conectate al servidor Kaillera.')
    if panel.relay and panel.relay.proc:raise ValueError('La pelea ya está en marcha.')
    panel.select_saved(m['id']);self.status.set('Guardado elegido para esta sala. El invitado no necesita buscarlo.');return
   from selected_checkpoint import select
   select(self.app.home,self.app.profiles.active()['id'],m['id']);self.status.set('Retomar guardada se aplica al próximo desafío casual dentro de 10 minutos. Ambos deben elegir la misma pelea.');return
  if not self.app.p.room.connected:
   ticket=self.app.p.returner.ticket
   if ticket and ticket['id']==m['id']:
    if self.app.p.returner.wanted:raise ValueError('Ya estás esperando al rival para retomar esta pelea.')
    self.app.begin_p2p_return()
    self.status.set('Ambos deben pulsar Retomar partida. Si cancelás, se conserva el guardado.')
    return
   raise ValueError('Creá o unite a una sala con el mismo rival y los mismos roles antes de elegir este guardado.')
  if m['role']!=self.app.p.room.role:raise ValueError('Conservá el mismo rol con el que jugabas: anfitrión o invitado.')
  self.app.p.resume.request(m['id']);self.status.set('Comparando guardados con el rival. Al estar listos, el anfitrión pulsa Jugar para retomar.')
 def new_game(self):
  from selected_checkpoint import clear
  import player_sessions
  relay=self.app.relay_game()
  if self.app.p.proc or(relay and relay.proc)or player_sessions.active(self.app.home):raise ValueError('Pausá o terminá la partida actual primero.')
  panel=self.app.kaillera_panel
  if self.w is getattr(self.app,'kaillera_saved',None):self.app.select_new_kaillera()
  elif self.w is getattr(self.app,'p2p_saved',None):self.app.select_new_p2p()
  else:clear(self.app.home)
  self.status.set('La próxima partida empezará desde el comienzo. El guardado sigue disponible.');self.app.refresh()
