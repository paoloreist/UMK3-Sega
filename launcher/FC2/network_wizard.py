"""Guided network selection. Does not pretend that Radmin VPN has web accounts."""
import tkinter as tk
from tkinter import ttk
from inline_workspace import open_panel
import network_store

class Wizard:
 def __init__(self,app,role):
  self.app=app;self.role=role;self.rows=network_store.load(app.home)
  self.window=open_panel(app.root,'Radmin · Crear red'if role==1 else'Radmin · Unirse a una red')
  f=ttk.Frame(self.window,padding=18);f.pack(fill='both',expand=True);f.columnconfigure(1,weight=1)
  ttk.Label(f,text='1. Tu perfil en este equipo',font=('Segoe UI',12,'bold')).grid(row=0,column=0,columnspan=2,sticky='w')
  state='Identidad portátil guardada en este Windows.'if(app.home/'local/radmin_identity.dpapi').exists()else'La identidad del equipo se registra al conectar por primera vez.'
  ttk.Label(f,text=state+' Radmin VPN no requiere cuenta web.',wraplength=640).grid(row=1,column=0,columnspan=2,sticky='w',pady=(5,14))
  ttk.Label(f,text='2. Nombre y contraseña de la nueva red'if role==1 else'2. Nombre y contraseña de la red existente',font=('Segoe UI',12,'bold')).grid(row=2,column=0,columnspan=2,sticky='w')
  self.choice=tk.StringVar(value='Ingresar otra red');choices=['Ingresar otra red']+[r['name']for r in self.rows]
  if role==2:
   self.selector=ttk.Combobox(f,textvariable=self.choice,values=choices,state='readonly');self.selector.bind('<<ComboboxSelected>>',lambda e:self.choose())
  self.name=tk.StringVar(value=network_store.load(app.home)[0]['name']if role==2 else'');self.password=tk.StringVar(value=network_store.load(app.home)[0]['password']if role==2 else'');self.visible=tk.BooleanVar(value=True)
  ttk.Label(f,text='Nombre de red').grid(row=4,column=0,sticky='w',pady=6);ttk.Entry(f,textvariable=self.name).grid(row=4,column=1,sticky='ew',padx=(12,0))
  ttk.Label(f,text='Contraseña de red').grid(row=5,column=0,sticky='w',pady=6);self.secret=ttk.Entry(f,textvariable=self.password,show='');self.secret.grid(row=5,column=1,sticky='ew',padx=(12,0))
  ttk.Checkbutton(f,text='Mostrar contraseña',variable=self.visible,command=self.visibility).grid(row=6,column=1,sticky='w',padx=(12,0))
  ttk.Label(f,text='Se creará una red nueva. Para reutilizar una, elegí Unirse a una red.'if role==1 else'Pedile al anfitrión el nombre y la contraseña de su red.',wraplength=640).grid(row=7,column=0,columnspan=2,sticky='w',pady=10)
  ttk.Label(f,text='3. Conectar la red',font=('Segoe UI',12,'bold')).grid(row=8,column=0,columnspan=2,sticky='w')
  ttk.Label(f,text='Esto conecta sólo la red, sin abrir una partida. Cuando veas la luz verde Radmin conectado, usá Crear sala o Unirse a sala en la pantalla principal. Si venías desde Kaillera, continúa automáticamente con la partida elegida. No hace falta pasar una IP. La red queda guardada cifrada para reutilizarla.',wraplength=640).grid(row=9,column=0,columnspan=2,sticky='w',pady=8)
  self.note=tk.StringVar();ttk.Label(f,textvariable=self.note,wraplength=640,foreground='#a02424').grid(row=10,column=0,columnspan=2,sticky='w')
  controls=ttk.Frame(f);controls.grid(row=11,column=0,columnspan=2,sticky='e',pady=12)
  ttk.Button(controls,text='Cancelar',command=self.window.destroy).pack(side='left',padx=8)
  self.confirm=ttk.Button(controls,text='Crear y conectar red'if role==1 else'Conectar a esta red',command=self.submit);self.confirm.pack(side='left')
  from saved_networks import Book
  self.book=Book(self,f);self.book.frame.grid(row=12,column=0,columnspan=2,sticky='nsew',pady=8);f.rowconfigure(12,weight=1)
 def visibility(self):
  self.secret.configure(show=''if self.visible.get()else'•');self.book.reload()
 def choose(self):
  record=next((r for r in self.rows if r['name']==self.choice.get()),None)
  self.name.set(record['name']if record else'');self.password.set(record['password']if record else'')
 def submit(self,game_role=None):
  try:
   config=network_store.validate({'name':self.name.get(),'password':self.password.get(),'create':self.role==1})
   self.app.connect_network(game_role or self.role,config)
  except (ValueError,OSError)as error:self.note.set(str(error));return
  self.window.destroy()
