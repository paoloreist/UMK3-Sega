import tkinter as tk
from tkinter import ttk,filedialog
from inline_workspace import open_panel,simpledialog,messagebox

class Panel:
 def __init__(self,app):
  self.app=app;self.store=app.profiles;self.w=open_panel(app.root,'Perfiles e historial')
  frame=ttk.Frame(self.w,padding=14);frame.pack(fill='both',expand=True)
  top=ttk.Frame(frame);top.pack(fill='x');self.name=tk.StringVar(value=self.store.active()['nick'])
  self.choice=ttk.Combobox(top,textvariable=self.name,state='readonly',width=25);self.choice.pack(side='left');self.choice.bind('<<ComboboxSelected>>',self.select)
  for text,fn in [('Nuevo perfil',self.create),('Renombrar',self.rename),('Exportar historial',self.export)]:ttk.Button(top,text=text,command=fn).pack(side='left',padx=5)
  ttk.Label(frame,text='Perfiles locales · historial propio; no es una cuenta de Fightcade ni un ranking público.',wraplength=770).pack(anchor='w',pady=10)
  self.table=ttk.Treeview(frame,columns=('date','game','opponent','score','state'),show='headings',height=13)
  for key,title,width in [('date','Fecha',145),('game','Juego',150),('opponent','Jugadores',160),('score','P1 : P2',70),('state','Resultado',210)]:self.table.heading(key,text=title);self.table.column(key,width=width)
  self.table.pack(fill='both',expand=True)
  self.summary=ttk.Label(frame,text='',wraplength=880);self.summary.pack(anchor='w',pady=6)
  buttons=ttk.Frame(frame);buttons.pack(fill='x')
  for text,fn in [('Actualizar',self.refresh),('Reproducir seleccionada',self.play),('Reanalizar seleccionada',self.reanalyze)]:ttk.Button(buttons,text=text,command=lambda fn=fn:app.action(fn)).pack(side='left',padx=(0,6))
  self.note=ttk.Label(frame,text='',wraplength=790);self.note.pack(anchor='w',pady=8);self.refresh()
 def busy(self):return bool(self.app.is_playing()or(self.app.kaillera_panel and not self.app.kaillera_panel.closed))
 def refresh(self):
  self.choice.configure(values=[r['nick']for r in self.store.profiles()]);self.table.delete(*self.table.get_children())
  labels={'pending':'Pendiente de analizar','verified':'Estado final verificado','observed':'Local: sin acuerdo del rival','unsupported':'ROM sin detector','incomplete':'Partida incompleta','error':'Análisis no completado','unattributed':'Replay sin perfil local comprobado'}
  self.records={r['id']:r for r in self.store.history()}
  for r in self.records.values():
   meta=r['meta'];res=r['result'];wins=res.get('wins',[0,0]);role=meta.get('local_player');ordered=[wins[role-1],wins[2-role]]if role in(1,2)else wins
   score=('Vos '+str(ordered[0])+' : '+str(ordered[1]))if role in(1,2)else' : '.join(map(str,ordered))
   if res.get('status')not in('verified','observed'):score='—'
   self.table.insert('','end',iid=r['id'],values=(r['created'][:19].replace('T',' '),meta.get('game',''), ' / '.join(meta.get('players',[])),score,labels.get(res['status'],res['status'])))
  stats=self.store.statistics();self.summary.configure(text=f"Confirmadas: {stats['wins']} victorias / {stats['losses']} derrotas · Locales sin certificar: {stats['observed_wins']} / {stats['observed_losses']} · Pendientes: {stats['pending']} · Incompletas: {stats['incomplete']}")
  self.note.configure(text='Las victorias se analizan al terminar la pelea. Podés mirar un replay y salir cuando quieras. El historial conserva el resultado.')
 def picked(self):
  selection=self.table.selection()
  if not selection:raise ValueError('Elegí una partida del historial.')
  return self.records[selection[0]]
 def play(self):
  record=self.picked()
  if self.app.is_playing()or self.app.replay.proc:raise ValueError('Terminá la partida o reproducción actual antes de abrir el replay.')
  meta=self.app.replay.start(record['replay'],self.app.values['rom'].get());self.app.replay_reported=False;self.app.video_status.set('Reproduciendo historial · '+meta.get('game','partida'))
 def reanalyze(self):
  record=self.picked()
  from user_profiles import RANKED_DETECTOR
  if record['result'].get('detector')==RANKED_DETECTOR:raise ValueError('El marcador de este set ya fue confirmado por los dos GenZero.')
  if record['result']['status']=='unattributed':raise ValueError('Podés mirar este replay. Su perfil de jugador no está comprobado.')
  if not record['meta'].get('complete'):raise ValueError('La partida está incompleta. No se asignan victorias ni derrotas.')
  self.store.result(record['id'],{'status':'pending','wins':[0,0]})
  self.refresh()
 def guard(self):
  if self.busy():messagebox.showinfo('Perfil en uso','Terminá la partida o salí de Kaillera antes de cambiar el perfil.',parent=self.w);return False
  return True
 def select(self,event=None):
  if not self.guard():self.name.set(self.store.active()['nick']);return
  row=next(r for r in self.store.profiles()if r['nick']==self.name.get());self.store.select(row['id']);self.app.values['nick'].set(row['nick']);self.app.save();self.refresh()
 def create(self):
  if not self.guard():return
  value=simpledialog.askstring('Nuevo perfil','Nick:',parent=self.w)
  if value:
   try:self.store.create(value);self.name.set(self.store.active()['nick']);self.app.values['nick'].set(self.name.get());self.app.save();self.refresh()
   except ValueError as e:messagebox.showerror('Perfil',str(e),parent=self.w)
 def rename(self):
  if not self.guard():return
  value=simpledialog.askstring('Renombrar perfil','Nick:',initialvalue=self.name.get(),parent=self.w)
  if value:
   try:self.store.rename(self.store.active()['id'],value);self.name.set(self.store.active()['nick']);self.app.values['nick'].set(self.name.get());self.app.save();self.refresh()
   except ValueError as e:messagebox.showerror('Perfil',str(e),parent=self.w)
 def export(self):
  name=filedialog.asksaveasfilename(parent=self.w,defaultextension='.json',initialfile='GenZero-perfiles.json',filetypes=[('JSON','*.json')])
  if name:self.store.export(name)
