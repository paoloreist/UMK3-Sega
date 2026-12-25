"""Preferencias compartidas del lanzador para la próxima partida."""
import tkinter as tk
from tkinter import ttk
import ajuste_red as red

def value(widget):
    v=widget.get()
    return v if v=="Auto" else int(v)

class NetworkButton(ttk.Button):
    def __init__(self,parent,owner,*,enabled=lambda:True):
        super().__init__(parent,command=self.open)
        self.owner=owner
        self.enabled=enabled
        self.refresh()
        parent.winfo_toplevel().bind('<<RedActualizada>>',lambda _:self.refresh(),add='+')

    def refresh(self):
        d,h=red.load(self.owner)
        self.configure(text='Ajustes de red · Auto' if (d,h)==red.AUTO else f'Red · Delay {d} · Paquete {h}')

    def current(self):
        return red.load(self.owner)

    def open(self):
        if not self.enabled() or self.instate(["disabled"]):
            return
        if getattr(self,"dialog",None) and self.dialog.winfo_exists():
            self.dialog.lift()
            return
        parent=self.winfo_toplevel()
        w=self.dialog=tk.Toplevel(parent)
        w.withdraw()
        w.transient(parent)
        w.title('Ajustes de red')
        w.resizable(False,False)
        frame=ttk.Frame(w,padding=18)
        frame.grid()
        ttk.Label(frame,text='Ajustes de red',font=('Segoe UI',13,'bold')).grid(row=0,column=0,columnspan=3,sticky='w')
        ttk.Label(frame,text='P2P, Kaillera y Fightcade usan estos ajustes.\nEn Fightcade, los dos jugadores deben elegir los mismos valores.').grid(row=1,column=0,columnspan=3,sticky='w',pady=(4,12))
        d,h=red.load(self.owner)
        def field(i,label,opts,initial):
            ttk.Label(frame,text=label).grid(row=i,column=0,columnspan=2,sticky='w',pady=6)
            box=ttk.Combobox(frame,width=8,state='readonly',values=['Auto']+list(opts))
            box.set(str(initial))
            box.grid(row=i,column=2,sticky='ew',padx=(14,0))
            return box
        self.delay=field(2,'Delay de entrada (cuadros)',range(5),d)
        self.history=field(3,'Entradas recientes por paquete',(3,5,6,7),h)
        ttk.Label(frame,text='Auto conserva el delay durante la pelea y vuelve a medir\nentre peleas de un FT. El delay manual desactiva RunAhead.\nEl historial manual fija el mínimo de entradas por envío.',justify='left').grid(row=4,column=0,columnspan=3,sticky='w',pady=(9,12))
        self.note=tk.StringVar()
        ttk.Label(frame,textvariable=self.note,wraplength=380).grid(row=5,column=0,columnspan=3,sticky='w')
        def reset():
            self.delay.current(0)
            self.history.current(0)
        def save():
            if not self.enabled():
                self.note.set("Volvé al menú para guardar los ajustes.")
                return
            try:red.save(self.owner,value(self.delay),value(self.history))
            except (OSError,ValueError) as e:
                self.note.set(str(e))
                return
            w.destroy()
            self.refresh()
            top=self._root()
            top.event_generate('<<RedActualizada>>')
            for child in top.winfo_children():
                if isinstance(child,tk.Toplevel):child.event_generate('<<RedActualizada>>')
        self.reset=ttk.Button(frame,text='Restaurar Auto',command=reset)
        self.reset.grid(row=6,column=0,sticky='w')
        ttk.Button(frame,text='Cancelar',command=w.destroy).grid(row=6,column=1,padx=7,sticky='e')
        self.save=ttk.Button(frame,text='Guardar',command=save)
        self.save.grid(row=6,column=2,sticky='e')
        w.bind('<Escape>',lambda _:w.destroy())
        w.bind('<Return>',lambda _:save())
        if parent.winfo_viewable():
            w.deiconify()
            w.grab_set()
