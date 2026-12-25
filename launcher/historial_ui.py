"""Historial local de todas las modalidades de red del port."""
import threading
import tkinter as tk
from tkinter import ttk, simpledialog
import webbrowser
import cliente_port as native
import conexion as net
from registro_online import nickname,save_json
import historial_data as data

def milliseconds(ms):
    return f"{ms:g} ms" if ms is not None else data.MISSING


class HistoryWindow:
    def __init__(self, parent, state):
        self.state=state
        self.alias_path=state/"historial"/"nombres.json"
        self.aliases=data.read(self.alias_path)
        self.rows=[]
        self.selection={}
        self.busy=False
        self.win=win=tk.Toplevel(parent)
        win.title("UMK3 | Historial")
        win.transient(parent)
        win.rowconfigure(0,weight=1)
        win.columnconfigure(0,weight=1)
        win.bind("<Escape>",lambda _:win.destroy())
        width=min(1110,win.winfo_screenwidth()-60)
        height=min(675,win.winfo_screenheight()-95)
        win.geometry(f"{width}x{height}+{max(0,(win.winfo_screenwidth()-width)//2)}+{max(0,(win.winfo_screenheight()-height)//2-20)}")
        win.minsize(min(710,width),min(485,height))
        w=ttk.Frame(win,padding=(18,14,18,12))
        w.grid(sticky="nsew")
        w.columnconfigure(0,weight=1)
        w.rowconfigure(2,weight=3)
        w.rowconfigure(4,weight=1)
        head=ttk.Frame(w)
        head.grid(row=0,column=0,sticky="ew")
        ttk.Label(head,text="Historial",style="Title.TLabel").pack(side="left")
        self.count=tk.StringVar(win)
        ttk.Label(head,textvariable=self.count,style="Help.TLabel").pack(side="left",padx=13)
        self.back=ttk.Button(head,text="Volver al menú",command=win.destroy)
        self.back.pack(side="right")
        self.update_btn=ttk.Button(head,text="Actualizar",command=self.refresh)
        self.update_btn.pack(side="right",padx=8)
        tabs=ttk.Frame(w)
        tabs.grid(row=1,column=0,sticky="ew",pady=(10,10))
        self.chosen=tk.StringVar(win,value="Todos")
        self.filters={}
        style=ttk.Style(win)
        style.configure("RouteHistory.TRadiobutton",font=("Segoe UI",10),padding=(5,4))
        style.configure("History.Treeview",rowheight=max(26,int(win.winfo_fpixels("22p"))))
        for i,name in enumerate(data.FILTERS):
            b=ttk.Radiobutton(tabs,text=name,variable=self.chosen,value=name,command=self.draw,style="RouteHistory.TRadiobutton")
            b.grid(row=0,column=i,padx=(0,7),sticky="w")
            self.filters[name]=b
        self.table=self.make_table(w,2,[("date","Fecha y hora",134),("route","Conexión",134),
            ("opponent","Rival",113),("format","Modalidad",134),("result","Resultado P1–P2",128),
            ("p1","Personajes P1",151),("p2","Personajes P2",151),("ping","Ping prom.",92)],7)
        self.table.bind("<<TreeviewSelect>>",self.details)
        self.info=tk.StringVar(win)
        ttk.Label(w,textvariable=self.info,font=("Segoe UI",10,"bold"),wraplength=max(630,width-68)).grid(row=3,column=0,sticky="w",pady=(8,6))
        self.games=self.make_table(w,4,[("n","Pelea",60),("p1","Jugador 1",225),("p2","Jugador 2",225),
            ("win","Ganador",108),("score","Marcador",102),("ping","Ping prom.",98),("initial","Ping inicial",95)],3)
        buttons=ttk.Frame(w)
        buttons.grid(row=5,column=0,sticky="ew",pady=(9,5))
        self.edit=ttk.Button(buttons,text="Nombre del rival…",command=self.edit_name)
        self.edit.pack(side="left")
        self.replay=ttk.Button(buttons,text="Ficha de la pelea",command=self.link)
        self.rank=ttk.Button(buttons,text="Ranking de Genesis",command=lambda:webbrowser.open(native.GAME))
        self.foot=tk.StringVar(win)
        self.explanation=ttk.Label(w,style="Help.TLabel",textvariable=self.foot,wraplength=max(620,width-58))
        self.explanation.grid(row=6,column=0,sticky="w")
        win.bind("<Configure>",lambda e:self.explanation.configure(wraplength=max(520,e.width-52)) if e.widget==win else None,add="+")
        self.refresh()

    def make_table(self,parent,row,defs,lines):
        shell=ttk.Frame(parent)
        shell.grid(row=row,column=0,sticky="nsew")
        shell.rowconfigure(0,weight=1)
        shell.columnconfigure(0,weight=1)
        t=ttk.Treeview(shell,columns=[k for k,_,_ in defs],show="headings",height=lines,
                       selectmode="browse",style="History.Treeview")
        for k,title,width in defs:
            anchor="center" if k in ("result","n","win","score","ping","initial") else "w"
            t.heading(k,text=title,anchor=anchor)
            t.column(k,width=width,minwidth=width-4,anchor=anchor,stretch=True)
        t.tag_configure("alternate",background="#EFF3F7")
        t.grid(row=0,column=0,sticky="nsew")
        vertical=ttk.Scrollbar(shell,orient="vertical",command=t.yview)
        vertical.grid(row=0,column=1,sticky="ns")
        horizontal=ttk.Scrollbar(shell,orient="horizontal",command=t.xview)
        horizontal.grid(row=1,column=0,sticky="ew")
        t.configure(yscrollcommand=vertical.set,xscrollcommand=horizontal.set)
        return t

    def refresh(self):
        if self.busy:return
        self.busy=True
        self.update_btn.configure(state="disabled")
        self.count.set("Leyendo partidas de esta PC…")
        self.edit.configure(state="disabled")
        box=[]
        def read():
            try:
                clients=list(dict.fromkeys((native.CLIENT,net.INSTALLED/"FC2")))
                box.append(data.collect(self.state,native,clients))
            except Exception:
                box.append(None)
        def done():
            if not box:
                self.win.after(65,done)
                return
            self.update_btn.configure(state="normal")
            self.busy=False
            if box[0] is None:
                self.count.set("No se pudo leer el historial local.")
                return
            self.rows=box[0]
            self.draw()
        threading.Thread(target=read,daemon=True).start()
        self.win.after(50,done)

    def name(self,row):
        return nickname(self.aliases.get(row["key"])) or row["rival"]

    def draw(self):
        before=self.table.selection()
        self.table.delete(*self.table.get_children())
        self.selection={}
        rows=data.filter_rows(self.rows,self.chosen.get())
        for idx,r in enumerate(rows):
            k=r["key"]
            self.selection[k]=r
            self.table.insert("","end",iid=k,values=(r["date"],r["connection"],self.name(r),r["format"],
                    r["result"],*r["picks"],milliseconds(r["mean"])),tags=("alternate",) if idx%2 else ())
        self.count.set(f"{len(rows)} de {len(self.rows)} en esta PC")
        if rows:
            key=before[0] if before and before[0] in self.selection else rows[0]["key"]
            self.table.selection_set(key)
            self.table.focus(key)
            self.table.see(key)
        self.details()

    def current(self):
        sel=self.table.selection()
        return self.selection.get(sel[0]) if sel else None

    def details(self,event=None):
        row=self.current()
        self.games.delete(*self.games.get_children())
        self.replay.pack_forget()
        self.rank.pack_forget()
        self.edit.configure(state="normal" if row and not self.busy else "disabled")
        if not row:
            self.info.set("Todavía no hay partidas en esta PC." if not self.rows else "No hay partidas para este filtro.")
            self.foot.set("Todos reúne las partidas de los cuatro filtros. Cada serie aparece una sola vez.")
            return
        me=row["seat"]+1
        self.info.set(f"Vos (P{me})  ·  {self.name(row)} (P{3-me})     |     {row['connection']}  ·  {row['format']}  ·  Fluidez "+("activada" if row["smooth"] else "desactivada"))
        for i,g in enumerate(row["games"],1):
            won=g["point"]
            score="%d–%d"%tuple(g["score"]) if any(g["score"]) else data.MISSING
            winner=("Vos" if won==me else self.name(row)) if won else data.MISSING
            self.games.insert("","end",values=(i,g["p1"],g["p2"],winner,score,milliseconds(g["mean"]),milliseconds(g["initial"])),
                              tags=("alternate",) if i%2==0 else ())
        note="El ping promedio usa las mediciones previas a cada pelea. El guion indica que falta el dato."
        if row['source']=='fightcade':
            if row["certified"] and data.MATCH.fullmatch(row["match"]):
                self.replay.pack(side="left",padx=7)
            self.rank.pack(side="left",padx=7)
            note+=" Los resultados son locales. El ranking oficial se consulta en Fightcade."
        elif row['connection'].startswith("Kaillera ·"):
            note+=" Esta partida aparece en los filtros del vestíbulo y de la conexión elegida."
        self.foot.set(note)

    def edit_name(self):
        row=self.current()
        if not row:return
        label=simpledialog.askstring("Nombre del rival","Apodo para esta partida en tu PC. Dejalo vacío para restaurar el nombre original.",
                                      initialvalue=self.name(row),parent=self.win)
        if label is None:return
        updated=dict(self.aliases)
        if nickname(label):updated[row["key"]]=nickname(label)
        else:updated.pop(row["key"],None)
        try:save_json(self.alias_path,updated)
        except OSError:
            self.foot.set("No se pudo guardar el nombre en esta PC.")
            return
        self.aliases=updated
        self.draw()

    def link(self):
        row=self.current()
        if row and row['source']=='fightcade' and row["certified"] and data.MATCH.fullmatch(row['match']):
            webbrowser.open(native.REPLAYS+row["match"])

