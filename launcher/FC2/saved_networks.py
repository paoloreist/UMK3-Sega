"""Editable network book. Credentials remain protected by Windows DPAPI on disk."""
import tkinter as tk
from tkinter import ttk
from inline_workspace import messagebox
import network_store

class Book:
 def __init__(self,wizard,parent):
  self.w=wizard;self.frame=ttk.LabelFrame(parent,text='Tus redes guardadas',padding=8)
  self.table=ttk.Treeview(self.frame,columns=('name','password'),show='headings',height=4,selectmode='browse')
  for key,title in [('name','Red'),('password','Contraseña')]:
   self.table.heading(key,text=title);self.table.column(key,width=220,stretch=True)
  self.table.pack(side='left',fill='both',expand=True)
  scroll=ttk.Scrollbar(self.frame,orient='vertical',command=self.table.yview);scroll.pack(side='left',fill='y');self.table.configure(yscrollcommand=scroll.set)
  buttons=ttk.Frame(self.frame);buttons.pack(side='left',padx=(8,0))
  ttk.Button(buttons,text='Guardar / actualizar',command=self.save).pack(fill='x',pady=3)
  ttk.Button(buttons,text='Quitar de la lista',command=self.remove).pack(fill='x',pady=3)
  self.table.bind('<<TreeviewSelect>>',self.choose);self.reload()
 def reload(self):
  self.w.rows=network_store.load(self.w.app.home)
  self.table.delete(*self.table.get_children())
  for i,r in enumerate(self.w.rows):self.table.insert('','end',iid=str(i),values=(r['name'],r['password']if self.w.visible.get()else'••••••••'))
 def choose(self,event=None):
  chosen=self.table.selection()
  if chosen:
   row=self.w.rows[int(chosen[0])];self.w.name.set(row['name']);self.w.password.set(row['password'])
   self.w.role=2;self.w.confirm.configure(text='Conectar a esta red');self.w.note.set('Red guardada elegida: se reutiliza, no se crea otra red.')
 def save(self):
  try:network_store.save(self.w.app.home,{'name':self.w.name.get(),'password':self.w.password.get()});self.reload();self.w.note.set('Red guardada. Elegila de la tabla para reutilizarla.')
  except (ValueError,OSError)as e:self.w.note.set(str(e))
 def remove(self):
  chosen=self.table.selection()
  if not chosen:return
  name=self.w.rows[int(chosen[0])]['name']
  if messagebox.askyesno('Quitar red guardada','¿Quitar esta red de la lista de este equipo? La red seguirá existiendo.',parent=self.w.window):
   network_store.remove(self.w.app.home,name);self.reload()
