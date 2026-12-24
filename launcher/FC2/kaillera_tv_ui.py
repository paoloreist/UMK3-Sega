"""Observation discovery inside the Kaillera workflow; no IP/code entry."""
from pathlib import Path
import tkinter as tk
from tkinter import ttk
from inline_workspace import open_panel
import queue,threading,time,uuid,re
from spectator_ui import Panel as DirectPanel
from kaillera_watch_wire import Client
from kaillera_watch_stream import Receiver
def group_games(games):
 """Show one match row; reserve any currently waiting independent channel."""
 groups={}
 for g in games:
  parts=g['name'].split();key=parts[0]+':'+parts[1]+':'+parts[2]
  old=groups.get(key)
  if old is None or(g.get('current',1)==1 and g.get('status',0)==0):groups[key]=dict(g)
 for key,g in groups.items():
  g['watching']=sum(x.get('current',1)>1 or x.get('status',0)!=0 for x in games if ':'.join(x['name'].split()[:3])==key)
 return groups
class Panel(DirectPanel):
 kaillera_tv=True
 def __init__(self,app,endpoint):
  self.app=app;self.host=None;self.receiver=None;self.proc=None;self.job=None;self.directory=None;self.client=None;self.endpoint=endpoint;self.queue=queue.SimpleQueue();self.list_stop=threading.Event();self.handed_off=False;self.nick=app.values['nick'].get()
  app.tabs.select(app.kaillera_page)
  self.w=open_panel(app.root,'Espectadores · Kaillera');self.w.protocol('WM_DELETE_WINDOW',self.close)
  f=ttk.Frame(self.w,padding=16);f.pack(fill='both',expand=True)
  ttk.Label(f,text='Partidas para mirar en este servidor',font=('Segoe UI',12,'bold')).pack(anchor='w')
  ttk.Label(f,text='Elegí una transmisión de GenZero. Hasta cuatro espectadores independientes por partida; sujeto al límite del servidor.',wraplength=660).pack(anchor='w',pady=8)
  self.table=ttk.Treeview(f,columns=('game','owner','state'),show='headings',height=7)
  for name,title,width in [('game','Juego',290),('owner','Anfitrión',185),('state','Estado',150)]:self.table.heading(name,text=title);self.table.column(name,width=width)
  self.table.pack(fill='both',expand=True);self.rows={}
  buttons=ttk.Frame(f);buttons.pack(fill='x',pady=8);self.watch_button=ttk.Button(buttons,text='Espectar partida',command=lambda:app.action(self.watch));self.watch_button.pack(side='left')
  ttk.Button(buttons,text='Volver a la última transmisión',command=lambda:app.action(self.return_to_watch)).pack(side='left',padx=8)
  self.status=tk.StringVar(value='Consultando partidas del servidor…');ttk.Label(f,textvariable=self.status,wraplength=660).pack(anchor='w',pady=8)
  self.list_thread=threading.Thread(target=self.list_games,daemon=True);self.list_thread.start()
 def list_games(self):
  c=None
  try:
   c=Client(self.endpoint,(self.nick[:20]+'[Mira'+uuid.uuid4().hex[:4]+']')[:31]);self.client=c;c.connect();last=None
   while not self.list_stop.is_set():
    rows=[dict(g)for g in c.games.values()if re.fullmatch(r'GZ(?:42TV [0-9a-f]{40} [0-9a-f]{8}|43TV [0-9a-f]{40} [0-9a-f]{8} [1-4]|44TV [0-9a-f]{40} [0-9a-f]{32} [1-4])',g['name'])];mark=repr(rows)
    if mark!=last:self.queue.put(('rows',rows));last=mark
    c.poll()
  except Exception as e:self.queue.put(('error',str(e)))
  finally:
   if c and not self.handed_off:c.close()
 def poll(self):
  while not self.queue.empty():
   kind,data=self.queue.get_nowait()
   if kind=='error':self.status.set(data)
   elif kind=='rows'and not self.receiver:
    selected=self.table.selection();self.table.delete(*self.table.get_children());self.rows=group_games(data)
    for key,g in self.rows.items():
     same=g['name'].split()[1]==self.app.p.room.local_rom['sha'];state='Disponible'if g.get('current',1)==1 and g.get('status',0)==0 else'Lugares ocupados'
     self.table.insert('','end',iid=key,values=(self.app.p.room.local_rom['name']if same else'ROM distinta',re.sub(r'\[TV[1-4]?\]$','',g['owner']),(state+' · '+str(g.get('watching',0))+'/4 mirando')if same else'ROM incompatible'))
    if selected and self.table.exists(selected[0]):self.table.selection_set(selected[0])
    self.status.set('Elegí una partida y pulsá Espectar.'if data else'No hay transmisiones GenZero disponibles. El anfitrión debe permitir espectadores.')
  if self.receiver:super().poll()
 def watch(self):
  if self.app.is_playing():raise ValueError('Terminá tu partida antes de entrar como espectador.')
  picked=self.table.selection()
  if not picked:raise ValueError('Elegí una partida de la lista.')
  game=self.rows[picked[0]]
  if game['name'].split()[1]!=self.app.p.room.local_rom['sha']:raise ValueError('Reabrí Kaillera con la misma ROM de esa partida seleccionada arriba.')
  if game.get('current',1)>1 or game.get('status',0)!=0:raise ValueError('Todos los canales de esa partida están ocupados. Esperá un momento y volvé a elegirla.')
  import observer_bookmarks
  observer_bookmarks.save_kaillera(self.app.home,self.app.profiles.active()['id'],self.endpoint,game)
  self.handed_off=True;self.list_stop.set();self.list_thread.join(timeout=.4)
  if self.list_thread.is_alive():self.handed_off=False;raise ValueError('Esperá a que termine de consultar la lista.')
  if not self.client:raise ValueError('No se conectó al servidor.')
  self.directory=self.app.home/'local'/('kaillera_viewer_'+uuid.uuid4().hex[:10]);rom=Path(self.app.values['rom'].get())
  self.receiver=Receiver(self.client,game['id'],self.directory,rom,self.app.home/'assets/emulator/Gens15MHZero.exe');self.watch_button.configure(state='disabled');self.status.set('Preparando observación por el servidor Kaillera…')
 def return_to_watch(self):
  import observer_bookmarks
  match=observer_bookmarks.kaillera(self.app.home,self.app.profiles.active()['id'],self.endpoint)
  if not match:raise ValueError('Todavía no hay una transmisión guardada de este servidor en este perfil.')
  if match not in self.rows:raise ValueError('La transmisión no está disponible en este servidor. Actualizá la lista o esperá que el anfitrión vuelva.')
  self.table.selection_set(match);self.watch()
 def close(self):
  self.list_stop.set();self.list_thread.join(timeout=.3)
  if self.client and not self.receiver:self.client.close()
  self.stop();self.w.destroy();self.app.spectator_panel=None
