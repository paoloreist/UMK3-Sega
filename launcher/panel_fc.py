"""Fightcade launcher panel. Only an explicit click starts a client or opens a link."""
import threading
import tkinter as tk
from tkinter import ttk
import webbrowser
import genzero70 as gz
import cliente_port as native
import time


class FightcadePanel:
    def __init__(self, launcher):
        self.app = launcher
        self.win = top = tk.Toplevel(launcher.root)
        top.title("UMK3 | Fightcade 2")
        top.transient(launcher.root)
        top.resizable(False, False)
        box = ttk.Frame(top, padding=(20, 16))
        box.grid()
        box.columnconfigure(0, weight=1)
        ttk.Label(box, text="Fightcade 2", style="Title.TLabel").grid(row=0, column=0, sticky="w")
        ttk.Label(box, text="Ultimate Mortal Kombat 3 (USA)  ·  Mega Drive  ·  md_umk3u").grid(
            row=1, column=0, sticky="w", pady=(0, 14))
        actions = ttk.Frame(box)
        actions.grid(row=2, column=0, sticky="ew")
        actions.columnconfigure((0,1), weight=1)
        self.primary=ttk.Button(actions, text="Jugar casual o ranked", command=self.open_native)
        self.primary.grid(row=0,column=0,columnspan=2,sticky="ew",pady=(0,5))
        delay_row=ttk.Frame(actions)
        delay_row.grid(row=1,column=0,columnspan=2,sticky="ew",pady=(3,10))
        ttk.Label(delay_row,text="Delay").pack(side="left")
        self.delay=ttk.Combobox(delay_row,values=("Auto",)+tuple(map(str,range(16))),state="readonly",width=6)
        self.delay.pack(side="left",padx=(12,6))
        ttk.Label(delay_row,text="Entradas por paquete").pack(side="left",padx=(10,4))
        self.history_size=ttk.Combobox(delay_row,values=("Auto","3","5","6","7"),state="readonly",width=5)
        self.history_size.pack(side="left")
        self.history_size.current(0)
        self.delay.current(0)
        self.delay_note=tk.StringVar()
        ttk.Label(actions,textvariable=self.delay_note).grid(row=3,column=0,columnspan=2,sticky="w")
        try:
            self.delay.set(str(native.load_delay()))
            self.history_size.set(str(native.load_history()))
            self.delay_label()
        except (ValueError,OSError):
            self.delay_note.set("Volvé a elegir la demora")
        self.delay.bind("<<ComboboxSelected>>",self.save_delay)
        self.history_size.bind("<<ComboboxSelected>>",self.save_delay)
        self.launch = ttk.Button(actions, text="GenZero 70 (Gens)", command=self.open)
        self.launch.grid(row=2, column=0, sticky="ew", padx=(0, 5))
        ttk.Button(actions, text="Abrir Fightcade instalado", command=launcher.open_fightcade).grid(
            row=2, column=1, sticky="ew")
        ttk.Label(box, text="Ambos tienen que abrir el port nativo. Elegí el mismo canal y el mismo modo.\n"
                            "Casual o ranked FT2, FT3, FT5 o FT10  ·  1 vs 1  ·  Fluidez activada.", justify="left").grid(
            row=3, column=0, sticky="w", pady=(8, 16))
        bar = ttk.Frame(box)
        bar.grid(row=4, column=0, sticky="ew")
        ttk.Label(bar, text="Ranked en esta PC", font=("Segoe UI", 11, "bold")).pack(side="left")
        self.refresh = ttk.Button(bar, text="Actualizar", command=self.reload)
        self.refresh.pack(side="right")
        self.table = ttk.Treeview(box, columns=("day", "p1", "score", "p2", "ft"), show="headings",
                                  selectmode="browse", height=5)
        for key, name, width in zip(self.table["columns"], ("Fecha y hora","Jugador 1","Resultado","Jugador 2","Serie"),
                                    (122,140,83,140,54)):
            self.table.heading(key, text=name)
            self.table.column(key, width=width, anchor="center", stretch=False)
        self.table.grid(row=5, column=0, sticky="ew", pady=(5, 8))
        self.table.bind("<<TreeviewSelect>>", self.selection)
        self.rows = {}
        self.status = tk.StringVar()
        ttk.Label(box, textvariable=self.status, wraplength=530, justify="left").grid(
            row=6, column=0, sticky="w", pady=(0,10))
        links = ttk.Frame(box)
        links.grid(row=7, column=0, sticky="ew")
        links.columnconfigure((0,1,2),weight=1)
        self.replay = ttk.Button(links, text="Ficha de la pelea", command=lambda:self.link("replay"))
        self.profile = ttk.Button(links, text="Perfil en Fightcade", command=lambda:self.link("profile"))
        self.replay.grid(row=0,column=0,sticky="ew")
        self.profile.grid(row=0,column=1,sticky="ew",padx=5)
        ttk.Button(links, text="Ranking de Genesis", command=lambda:webbrowser.open(gz.GAME)).grid(
            row=0,column=2,sticky="ew")
        ttk.Label(box, text="El marcador se verifica localmente. Consultá Rankings en Fightcade para ver el total oficial.",
                  wraplength=535).grid(row=8, column=0, sticky="w", pady=(9,0))
        self.busy = False
        self.reload()

    def work(self, function, done):
        if self.busy:
            return
        self.busy = True
        for btn in (self.refresh,self.launch,self.primary):
            btn.configure(state="disabled")
        result = []
        def task():
            try:
                result.append((True,function()))
            except Exception as exc:
                result.append((False, "GenZero 70 no está disponible." if isinstance(exc, FileNotFoundError) else str(exc)))
        def poll():
            if not result:
                self.win.after(80,poll)
                return
            self.busy = False
            for btn in (self.refresh,self.launch,self.primary):
                btn.configure(state="normal")
            success, data = result[0]
            if success:
                done(data)
            else:
                self.status.set(data)
        threading.Thread(target=task, daemon=True).start()
        self.win.after(80,poll)

    def reload(self):
        self.status.set("Comprobando grabaciones y resultados…")
        self.replay.configure(state="disabled")
        self.profile.configure(state="disabled")
        def records():
            rows=native.history()
            try:
                rows.extend(gz.history())
            except (ValueError, OSError):
                pass
            return sorted(rows,key=lambda r:r["id"],reverse=True)
        self.work(records,self.render)

    def render(self, data):
        self.table.delete(*self.table.get_children())
        self.rows = {r["id"]:r for r in data}
        for r in data:
            a,b = r["players"]
            self.table.insert("", "end", iid=r["id"], values=(
                r["date"], a, "%d – %d"%tuple(r["score"]), b, "FT%d"%r["target"]))
        if data:
            self.table.selection_set(data[0]["id"])
        else:
            self.status.set("Todavía no hay series completas verificadas en esta PC.")

    def selection(self, event=None):
        sel = self.table.selection()
        if sel and sel[0] in self.rows:
            row = self.rows[sel[0]]
            self.replay.configure(state="normal")
            self.profile.configure(state="normal" if "profile" in row else "disabled")
            self.status.set(("Port nativo" if row.get("native") else "GenZero 70") + "    ·    " + "   →   ".join("%d–%d"%tuple(x) for x in row["points"]))

    def link(self,key):
        sel = self.table.selection()
        if sel and sel[0] in self.rows and key in self.rows[sel[0]]:
            webbrowser.open(self.rows[sel[0]][key])

    def delay_label(self):
        if self.delay.get()=="Auto":
            self.delay_note.set("Delay automático entre peleas · runahead según la carga")
            return
        n=int(self.delay.get())
        self.delay_note.set(("cuadro" if n==1 else "cuadros")+f" · {round(n*1000/60)} ms · Fijo durante el FT")

    def save_delay(self,event=None):
        try:
            n=self.history_size.get()
            native.store_delay("Auto" if self.delay.get()=="Auto" else int(self.delay.get()),"Auto" if n=="Auto" else int(n))
            self.delay_label()
            self.status.set("Guardado para el próximo desafío. Ambos deben usar los mismos ajustes.")
            return True
        except (ValueError,OSError) as e:
            self.delay_note.set("Sin guardar")
            self.status.set(str(e))
            return False

    def open_native(self):
        if not self.save_delay():
            return
        self.status.set("Verificando el cliente del port…")
        self.watch_since=time.time_ns()
        self.work(native.start,self.monitor)

    def monitor(self,proc):
        self.status.set("En Fightcade, elegí md_umk3u. Usá el perfil separado del port.")
        self.watch=getattr(self,"watch",0)+1
        generation=self.watch
        def tick():
            if generation!=self.watch:
                return
            if proc.poll() not in (None,0):
                self.status.set("No se pudo iniciar el cliente del port.")
                return
            try:
                path=native.CLIENT/"fc2_data/STARTUP57.json"
                stamp=path.stat().st_mtime_ns
                if stamp>self.watch_since and not self.busy:
                    info=gz.load(path)
                    self.watch_since=stamp
                    if info.get("stage")=="finished":
                        self.reload()
                    elif info.get("stage") in ("connecting","playing","error"):
                        self.status.set(info["message"][:220])
            except (ValueError,OSError,KeyError):
                pass
            self.win.after(1000,tick)
        tick()

    def open(self):
        self.status.set("Comprobando la instalación de GenZero 70…")
        self.work(gz.start, self.launched)

    def launched(self, proc):
        self.status.set("Abriendo Fightcade con GenZero…")
        def poll():
            if proc.poll() is None:
                self.win.after(250,poll)
            else:
                self.status.set("Al terminar la serie, tocá Actualizar." if proc.returncode == 0
                                else "No se pudo iniciar el cliente de GenZero.")
        self.win.after(250,poll)

