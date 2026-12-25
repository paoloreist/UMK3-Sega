"""El mismo diálogo de creación para una sala por código y un desafío del vestíbulo."""
import json
import os
import tkinter as tk
from tkinter import ttk
from formato_partida import MatchFormat

PRESETS = (0, 2, 3, 5, 10)
TEAMS = ("Free Play", "1 vs 1", "2 vs 2")


def describe(label, network, rules):
    route = label + (" · " + network if network else "")
    return f"{route}\n{rules.label} · Fluidez " + ("activada" if rules.fluidez else "desactivada")


def load_rules(path):
    try:
        data = json.loads(path.read_text(encoding="utf-8"))
        rules = MatchFormat.from_packet(data["rules"])
        previous = data.get("last_ft", 5)
        if type(previous) is not int or not 0 <= previous <= 100:
            previous = 5
        return rules, rules.target if rules.teams else previous
    except (OSError, TypeError, KeyError, ValueError, RecursionError):
        return MatchFormat(), 5


class MatchDialog:
    def __init__(self, parent, owner, routes, preferred, network, submit, *, opponent=None, preview=False):
        self.parent, self.routes, self.network = parent, routes, network
        self.submit, self.preview = submit, preview
        lobby = opponent is not None
        self.path = owner / ("desafio_kaillera.json" if lobby else "desafio_p2p.json")
        saved, target = load_rules(self.path) if not preview else (MatchFormat(), 5)
        self.route = preferred if preferred in routes else next(iter(routes))
        self.last_target = target
        self.team = tk.IntVar(parent, value=saved.teams)
        self.ft = tk.IntVar(parent, value=target if target in PRESETS else -1)
        self.custom = tk.StringVar(parent, value=str(target if target not in PRESETS else 5))
        self.smooth = tk.BooleanVar(parent, value=saved.fluidez)
        self.previous_grab = parent.grab_current()
        win = self.win = tk.Toplevel(parent)
        win.withdraw()
        win.transient(parent)
        win.resizable(False, False)
        win.title("UMK3 | Desafiar" if lobby else "UMK3 | Crear sala P2P")
        win.protocol("WM_DELETE_WINDOW", self.close)
        win.bind("<Escape>", self.escape)
        frame = ttk.Frame(win, padding=(20,16))
        frame.grid(sticky="nsew")
        frame.columnconfigure(0,weight=1)
        title = "Desafiar a " + opponent if lobby else "Crear sala P2P"
        ttk.Label(frame, text=title, font=("Segoe UI",15,"bold"), wraplength=410).grid(sticky="w", pady=(0,10))
        first = self.first = ttk.Frame(frame)
        first.grid(row=1,column=0,sticky="nsew")
        first.columnconfigure(0, weight=1)
        ttk.Label(first,text="1 de 2   ·   Elegí la conexión",style="Help.TLabel").grid(sticky="w",pady=(0,6))
        self.route_buttons = {}
        for idx,(route,label) in enumerate(routes.items(),1):
            button = ttk.Button(first, text=label, width=34, command=lambda r=route:self.choose(r))
            button.grid(row=idx,column=0,sticky="ew",pady=3)
            self.route_buttons[route] = button
        ttk.Label(first,text="Red de Radmin · " + network,style="Help.TLabel",wraplength=360).grid(sticky="w",pady=(6,10))
        ttk.Button(first,text="Cancelar",command=self.close).grid(sticky="e")
        second = self.second = ttk.Frame(frame)
        second.grid(row=1,column=0,sticky="nsew")
        second.columnconfigure(0,weight=1)
        self.route_label = ttk.Label(second,style="Help.TLabel",wraplength=400)
        self.route_label.grid(row=0,column=0,sticky="w",pady=(0,10))
        groups = ttk.Frame(second)
        groups.grid(row=1,column=0,sticky="ew")
        self.team_buttons = {}
        for idx,title in enumerate(TEAMS):
            groups.columnconfigure(idx,weight=1)
            b = ttk.Radiobutton(groups,text=title,value=idx,variable=self.team,command=self.refresh)
            b.grid(row=0,column=idx,sticky="w",padx=(0,14))
            self.team_buttons[idx] = b
        block = self.block = ttk.LabelFrame(second,text="Serie",padding=(10,7))
        block.grid(row=2,column=0,sticky="ew",pady=(12,2))
        self.ft_buttons = {}
        for idx,n in enumerate(PRESETS):
            b = ttk.Radiobutton(block,text=f"FT{n}" if n else "Sin FT",variable=self.ft,value=n,command=self.refresh)
            b.grid(row=0,column=idx,sticky="w",padx=(0,9))
            self.ft_buttons[n]=b
        extra=ttk.Frame(block)
        extra.grid(row=1,column=0,columnspan=len(PRESETS),sticky="w",pady=(8,0))
        self.ft_buttons[-1]=ttk.Radiobutton(extra,text="Personalizado",variable=self.ft,value=-1,command=self.edit)
        self.ft_buttons[-1].pack(side="left",padx=(0,9))
        self.entry=ttk.Spinbox(extra,from_=1,to=100,width=4,textvariable=self.custom)
        self.entry.pack(side="left")
        ttk.Label(extra,text="de 1 a 100 victorias",style="Help.TLabel").pack(side="left",padx=(8,0))
        self.smooth_button=ttk.Checkbutton(second,text="Fluidez (F9)",variable=self.smooth,command=self.refresh)
        self.smooth_button.grid(row=3,column=0,sticky="w",pady=(10,5))
        self.detail=ttk.Label(second,style="Help.TLabel",wraplength=390)
        self.detail.grid(row=4,column=0,sticky="ew",pady=(0,10))
        footer=ttk.Frame(second)
        footer.grid(row=5,column=0,sticky="ew")
        self.back=ttk.Button(footer,text="Atrás",command=self.show_routes)
        self.back.pack(side="left")
        self.confirm=ttk.Button(footer,text="Enviar desafío" if lobby else "Crear sala",command=self.finish)
        self.confirm.pack(side="right")
        ttk.Button(footer,text="Cancelar",command=self.close).pack(side="right",padx=(0,6))
        self.custom.trace_add("write",lambda *_:self.refresh())
        self.show_routes()
        win.update_idletasks()
        center=parent.winfo_rootx()+parent.winfo_width()//2
        x=max(0,min(center-win.winfo_reqwidth()//2,win.winfo_screenwidth()-win.winfo_reqwidth()))
        y=max(0,min(parent.winfo_rooty()+18,win.winfo_screenheight()-470))
        win.geometry(f"+{x}+{y}")
        if not preview:
            win.deiconify()
        win.grab_set()
        self.route_buttons[self.route].focus_set()

    def escape(self,event):
        if self.second.winfo_manager():
            self.show_routes()
        else:
            self.close()
        return "break"

    def show_routes(self):
        self.second.grid_remove()
        self.first.grid()
        self.route_buttons[self.route].focus_set()

    def choose(self, route):
        self.route=route
        self.first.grid_remove()
        self.second.grid()
        text=self.routes[route]+(" · "+self.network if route=="radmin" else "")
        self.route_label.configure(text="2 de 2   ·   "+text)
        self.refresh()
        self.team_buttons[self.team.get()].focus_set()

    def edit(self):
        self.refresh()
        self.entry.focus_set()
        self.entry.selection_range(0,tk.END)

    def rules(self):
        if not self.team.get():
            return MatchFormat(fluidez=self.smooth.get())
        target=self.ft.get()
        if target == -1:
            value=self.custom.get().strip()
            if not (value.isascii() and value.isdecimal() and len(value)<=3 and 1<=int(value)<=100):
                raise ValueError("Ingresá entre 1 y 100 victorias.")
            target=int(value)
        return MatchFormat(self.team.get(),target,self.smooth.get())

    def refresh(self):
        self.block.grid() if self.team.get() else self.block.grid_remove()
        self.entry.configure(state="normal" if self.ft.get()==-1 else "disabled")
        try:
            rules=self.rules()
        except ValueError as error:
            self.detail.configure(text=str(error))
            self.confirm.configure(state="disabled")
            return
        text=("Arranca en el menú principal." if not rules.teams else "Arranca en la selección de personajes.")
        if rules.target:
            text=f"Gana quien llegue a {rules.target} "+("victoria." if rules.target==1 else "victorias.")+" El ganador conserva su selección."
        if rules.teams==2:
            text+=" Sin repetir personajes dentro del equipo."
        self.detail.configure(text=text)
        self.confirm.configure(state="normal")

    def finish(self):
        try:
            rules=self.rules()
            if not self.submit(self.route,rules):
                self.close()
                return
        except (OSError,ValueError,RuntimeError) as error:
            self.detail.configure(text=str(error))
            return
        if not self.preview:
            tmp=self.path.with_suffix(f".{os.getpid()}.tmp")
            try:
                self.path.parent.mkdir(parents=True,exist_ok=True)
                data={"rules":rules.packet(),"last_ft":rules.target if rules.teams else self.last_target}
                tmp.write_text(json.dumps(data)+"\n",encoding="utf8")
                os.replace(tmp,self.path)
            except OSError:
                pass
        self.close()

    def close(self):
        if self.win.winfo_exists():
            self.win.destroy()
            if self.previous_grab and self.previous_grab.winfo_exists():
                self.previous_grab.grab_set()

