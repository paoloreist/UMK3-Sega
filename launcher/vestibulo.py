"""The port lobby, from choosing a rival to starting the standard game."""
from dataclasses import dataclass
from queue import Empty, Queue
import secrets
from threading import Event, Thread
import time
import tkinter as tk
from tkinter import simpledialog, ttk

import conexion as net
from formato_partida import MatchFormat
from kaillera_servers import ServerList
from vestibulo_wire import Lobby, NICK


MODES={"kaillera_p2p":"P2P directo", "radmin":"Radmin", "kaillera":"Kaillera por servidor"}
MODE_ID={label:key for key,label in MODES.items()}
FORMATS=("Free Play","1 vs 1","2 vs 2","FT")


@dataclass
class Challenge:
    peer: tuple
    ident: str
    mode: str
    network: str
    phase: str
    until: float
    rules: MatchFormat


class Vestibulo:
    def __init__(self, parent, rom, owner, previous_server, networks, remember_server):
        self.rom,self.owner,self.remember_server=rom,owner,remember_server
        self.link=None
        self.endpoint=None
        self.connection_error=False
        self.server_list=None
        self.players={}
        self.current=None
        self.worker=None
        self.cancel_game=None
        self.result=None
        self.previous_series=None
        self.series_wins=[0,0]
        self.champion=""
        self.bout_complete=False
        self.early_invite=None
        self.host=False
        self.events=Queue()
        self.closing=False

        self.win=tk.Toplevel(parent)
        self.win.title("UMK3 | Vestíbulo")
        self.win.transient(parent)
        self.win.protocol("WM_DELETE_WINDOW",self.close)
        self.win.minsize(505,365)
        panel=ttk.Frame(self.win,padding=(22,18))
        panel.grid(sticky="nsew")
        self.win.rowconfigure(0,weight=1)
        self.win.columnconfigure(0,weight=1)
        panel.columnconfigure(1,weight=1)
        panel.rowconfigure(3,weight=1)

        self.alias=tk.StringVar(value="Jugador")
        self.server=tk.StringVar(value=previous_server or "147.15.40.184:27888")
        ttk.Label(panel,text="Nombre").grid(row=0,column=0,sticky="w")
        self.alias_entry=ttk.Entry(panel,textvariable=self.alias)
        self.alias_entry.grid(row=0,column=1,sticky="ew",padx=(10,10))
        ttk.Label(panel,text="Servidor Kaillera").grid(row=1,column=0,sticky="w",pady=(8,0))
        self.server_entry=ttk.Entry(panel,textvariable=self.server)
        self.server_entry.grid(row=1,column=1,sticky="ew",padx=(10,10),pady=(8,0))
        server_buttons=ttk.Frame(panel)
        server_buttons.grid(row=1,column=2,sticky="ew",pady=(8,0))
        self.servers_button=ttk.Button(server_buttons,text="Servidores…",command=self.browse_servers)
        self.servers_button.pack(side="left",padx=(0,7))
        self.connect_button=ttk.Button(server_buttons,text="Conectar",command=self.connect)
        self.connect_button.pack(side="left")

        self.count=tk.StringVar(value="Jugadores del port")
        ttk.Label(panel,textvariable=self.count).grid(row=2,column=0,columnspan=3,sticky="w",pady=(15,5))
        self.table=ttk.Treeview(panel,columns=("nombre","ping"),show="headings",height=7,selectmode="browse")
        self.table.heading("nombre",text="Jugador")
        self.table.heading("ping",text="Ping al servidor")
        self.table.column("nombre",width=280,minwidth=130)
        self.table.column("ping",width=115,minwidth=95,anchor="e",stretch=False)
        self.table.grid(row=3,column=0,columnspan=3,sticky="nsew")
        self.table.bind("<<TreeviewSelect>>",lambda _:self.render())

        self.mode=tk.StringVar(value=MODES["kaillera_p2p"])
        self.mode_picker=ttk.Combobox(panel,textvariable=self.mode,values=tuple(MODES.values()),state="readonly")
        self.mode_picker.grid(row=4,column=0,columnspan=2,sticky="ew",padx=(0,10),pady=(12,0))
        self.mode_picker.bind("<<ComboboxSelected>>",lambda _:self.render())
        self.challenge_button=ttk.Button(panel,text="Desafiar",command=self.challenge)
        self.challenge_button.grid(row=4,column=2,sticky="ew",pady=(12,0))
        self.network=tk.StringVar(value=net.DEFAULT_NETWORK)
        self.network_picker=ttk.Combobox(panel,textvariable=self.network,values=networks,state="readonly")
        self.network_picker.grid(row=5,column=0,columnspan=2,sticky="ew",pady=(7,0))
        self.network_label=ttk.Label(panel,text="Red Radmin")
        self.network_label.grid(row=5,column=2,sticky="w",padx=(8,0),pady=(7,0))

        rules_panel=ttk.Frame(panel)
        rules_panel.grid(row=6,column=0,columnspan=3,sticky="ew",pady=(10,0))
        ttk.Label(rules_panel,text="Formato").grid(row=0,column=0,sticky="w",padx=(0,7))
        self.format=tk.StringVar(value=FORMATS[0])
        self.format_picker=ttk.Combobox(rules_panel,textvariable=self.format,values=FORMATS,
                                        state="readonly",width=13)
        self.format_picker.grid(row=0,column=1,sticky="w")
        self.format_picker.bind("<<ComboboxSelected>>",lambda _:self.render())
        self.series_teams=tk.StringVar(value=FORMATS[1])
        self.teams_picker=ttk.Combobox(rules_panel,textvariable=self.series_teams,values=FORMATS[1:3],
                                       state="readonly",width=8)
        self.teams_picker.grid(row=0,column=2,sticky="w",padx=(8,0))
        self.target=tk.StringVar(value="5")
        self.target_label=ttk.Label(rules_panel,text="Victorias")
        self.target_label.grid(row=0,column=3,sticky="w",padx=(8,5))
        self.target_picker=ttk.Spinbox(rules_panel,from_=1,to=100,textvariable=self.target,width=4)
        self.target_picker.grid(row=0,column=4,sticky="w")
        self.fluidez=tk.BooleanVar(value=True)
        self.fluidez_button=ttk.Checkbutton(rules_panel,text="Fluidez (F9)",variable=self.fluidez)
        self.fluidez_button.grid(row=1,column=0,columnspan=2,sticky="w",pady=(6,0))
        from ajuste_ui import NetworkButton
        self.network_options=NetworkButton(rules_panel,self.owner)
        self.network_options.grid(row=1,column=2,columnspan=3,sticky="e",pady=(6,0))

        self.status=tk.StringVar(value="Conectate para ver a los jugadores del port.")
        ttk.Label(panel,textvariable=self.status,wraplength=480).grid(row=7,column=0,columnspan=3,sticky="w",pady=(10,0))
        controls=ttk.Frame(panel)
        controls.grid(row=8,column=0,columnspan=3,sticky="e",pady=(8,0))
        self.accept_button=ttk.Button(controls,text="Aceptar",command=self.accept)
        self.accept_button.grid(row=0,column=0,padx=5)
        self.reject_button=ttk.Button(controls,text="Rechazar",command=self.reject)
        self.reject_button.grid(row=0,column=1)
        self.cancel_button=ttk.Button(controls,text="Cancelar",command=self.reject)
        self.cancel_button.grid(row=0,column=2)
        self.again_button=ttk.Button(controls,text="Otro FT",command=self.again)
        self.again_button.grid(row=0,column=3,padx=(6,0))
        self.finish_button=ttk.Button(controls,text="Cerrar sesión",command=self.end_series)
        self.finish_button.grid(row=0,column=4,padx=(6,0))
        self.render()
        self.win.after(70,self.tick)

    def browse_servers(self):
        if self.link or self.closing:
            return
        if self.server_list and self.server_list.win.winfo_exists():
            self.server_list.win.lift()
            return
        self.server_list=ServerList(self.win,self.server.get(),self.server.set)

    def connect(self):
        if self.link:
            self.link.close()
            return
        try:
            self.link=Lobby(self.server.get(),self.alias.get().strip())
        except (ValueError,OSError) as error:
            self.status.set(str(error))
            return
        self.connection_error=False
        self.status.set("Conectando al vestíbulo…")
        self.render()

    def render(self):
        online=self.endpoint is not None
        active=self.current is not None
        selectable=online and not active and not self.closing
        self.connect_button.configure(text="Desconectar" if self.link else "Conectar",
                                      state="disabled" if active else "normal")
        self.servers_button.configure(state="disabled" if self.link else "normal")
        for entry in (self.alias_entry,self.server_entry):
            entry.configure(state="disabled" if self.link else "normal")
        self.challenge_button.configure(state="normal" if selectable and self.table.selection() else "disabled")
        self.mode_picker.configure(state="readonly" if not active else "disabled")
        self.format_picker.configure(state="readonly" if not active else "disabled")
        self.teams_picker.configure(state="readonly" if not active else "disabled")
        self.target_picker.configure(state="normal" if not active else "disabled")
        self.fluidez_button.configure(state="disabled" if active else "normal")
        for item in (self.teams_picker,self.target_label,self.target_picker):
            item.grid() if self.format.get()==FORMATS[3] else item.grid_remove()
        self.network_picker.configure(state="readonly" if not active else "disabled")
        vpn=self.mode.get()==MODES["radmin"]
        for item in (self.network_picker,self.network_label):
            item.grid() if vpn else item.grid_remove()
        phase=self.current.phase if active else None
        self.accept_button.grid() if phase=="incoming" else self.accept_button.grid_remove()
        self.reject_button.grid() if phase=="incoming" else self.reject_button.grid_remove()
        self.cancel_button.grid() if active and phase!="incoming" else self.cancel_button.grid_remove()
        for item in (self.again_button,self.finish_button):
            item.grid() if self.previous_series and not active else item.grid_remove()

    def render_players(self, rows):
        counts={}
        for _,_,alias,_ in rows:
            counts[alias]=counts.get(alias,0)+1
        old=self.table.selection()
        self.table.delete(*self.table.get_children())
        self.players={}
        for ident,nick,alias,ping in sorted(rows,key=lambda row:(row[2].casefold(),row[1])):
            key=str(ident)
            self.players[key]=(ident,nick,alias)
            shown=f"{alias} ({nick[-4:]})" if counts[alias]>1 else alias
            self.table.insert("","end",iid=key,values=(shown,f"{ping} ms"))
        if old and old[0] in self.players:
            self.table.selection_set(old[0])
        self.count.set(f"Jugadores del port ({len(self.players)})")
        self.render()

    def send(self, row, action, data):
        if self.link is None:
            raise ConnectionError("El vestíbulo está desconectado.")
        self.link.send(row.peer,row.ident,action,data)

    def match_format(self):
        if self.format.get()==FORMATS[3]:
            target=self.target.get().strip()
            if not target.isascii() or not target.isdecimal() or not 1<=len(target)<=3 or not 1<=int(target)<=100:
                raise ValueError("Ingresá un FT de 1 a 100 victorias.")
            return MatchFormat(FORMATS.index(self.series_teams.get()),int(target),self.fluidez.get())
        return MatchFormat(FORMATS.index(self.format.get()),fluidez=self.fluidez.get())

    def challenge(self, previous=None):
        selection=list(self.table.selection())
        if previous:
            selection=[key for key,player in self.players.items() if player[:2]==previous.peer]
        if self.current or not self.endpoint or not selection:
            return
        player=self.players.get(selection[0])
        if not player:
            return
        mode=previous.mode if previous else MODE_ID[self.mode.get()]
        network=previous.network if previous else self.network.get() if mode=="radmin" else ""
        try:
            rules=previous.rules if previous else self.match_format()
            row=Challenge(player[:2],secrets.token_hex(12),mode,network,"outgoing",time.monotonic()+45,rules)
            self.send(row,"O",{"m":mode,"n":network,"f":rules.packet()})
        except (OSError,ValueError,RuntimeError) as error:
            self.status.set(str(error))
            return
        self.current=row
        self.previous_series=None
        self.series_wins=[0,0]
        fluidez="activada" if rules.fluidez else "desactivada"
        self.status.set(f"Esperando a {player[2]} · {rules.label} · {MODES[mode]} · Fluidez {fluidez}.")
        self.render()

    def accept(self):
        row=self.current
        if not row or row.phase!="incoming":
            return
        try:
            if row.mode=="radmin" and row.network not in net.saved_network_names(self.owner):
                password=simpledialog.askstring("Radmin",f"Clave de la red {row.network}",
                                                show="*",parent=self.win)
                if password is None:
                    return
                net.save_network(self.owner,row.network,password)
            self.send(row,"A",{})
        except (OSError,ValueError,RuntimeError) as error:
            self.status.set(str(error))
            return
        row.phase="invitation"
        self.series_wins=[0,0]
        row.until=time.monotonic()+230
        self.status.set("Desafío aceptado. Conectando…")
        self.render()

    def reject(self):
        if not self.current:
            return
        row=self.current
        try:
            self.send(row,"N",{})
        except (ValueError,OSError,RuntimeError):
            pass
        if self.worker:
            self.cancel_game.set()
            self.status.set("Cerrando conexión…")
        else:
            self.reset("Desafío cerrado.")

    def reset(self,text):
        self.current=None
        self.status.set(text)
        self.render()

    def receive(self,event):
        if self.endpoint is None or self.link is None or self.link.stop.is_set():
            return
        peer,ident,action,data=(event[k] for k in ("peer","challenge","action","data"))
        row=self.current
        if action=="O" and not self.closing:
            if row and (row.phase!="outgoing" or row.peer!=peer or self.link.nick<peer[1]):
                return
            mode,network=data.get("m"),data.get("n")
            if not isinstance(mode,str) or mode not in MODES or not isinstance(network,str):
                return
            if mode=="radmin":
                from radmin.network_store import validate_name
                validate_name(network)
            elif network:
                return
            rules=MatchFormat.from_packet(data.get("f",[0,0]))
            row=Challenge(peer,ident,mode,network,"incoming",time.monotonic()+45,rules)
            self.current=row
            alias=NICK.fullmatch(peer[1])[1]
            label=MODES[mode]+(f" · {network}" if network else "")
            fluidez="activada" if rules.fluidez else "desactivada"
            self.status.set(f"{alias} te desafía · {rules.label} · {label} · Fluidez {fluidez}")
            self.render()
            return
        if not row or (peer,ident)!=(row.peer,row.ident):
            return
        if action=="A" and row.phase=="outgoing":
            row.phase="connecting"
            self.start_game(True,None)
        elif action=="J" and row.phase=="invitation":
            self.join_bout(row,data)
        elif action=="J" and row.phase=="playing" and row.rules.target and not self.host:
            if data.get("b") in (sum(self.series_wins),sum(self.series_wins)+1) and data.get("b")!=0:
                self.early_invite=data
        elif action=="N" and row.phase!="playing":
            if self.worker:
                self.cancel_game.set()
                self.status.set("El rival canceló el desafío.")
            else:
                self.reset("El rival cerró el desafío.")

    def expand_invite(self,row,data):
        ip,port=self.endpoint
        common={"via":row.mode,"token":data.get("t")}
        if row.mode=="radmin":
            value=dict(common,network=data.get("r"),host=data.get("h"),name=row.network)
        else:
            value=dict(common,ip=ip,port=port,game=data.get("g"),owner=data.get("a"))
        return net.room_code(net.encode("UMK3-",value))

    def join_bout(self,row,data):
        if data.get("b",0)!=sum(self.series_wins):
            return
        invite=self.expand_invite(row,data)
        row.phase="connecting"
        self.start_game(False,invite,restart=bool(sum(self.series_wins)))

    def start_game(self,host,invite,restart=False):
        row=self.current
        self.host=host
        if not restart:
            self.red_serie={}
            self.result=None
            self.series_wins=[0,0]
            self.champion=""
        self.bout_complete=False
        self.early_invite=None
        self.previous_series=None
        self.cancel_game=Event()
        cancel=self.cancel_game
        red_serie=self.red_serie
        ip,port=self.endpoint
        self.status.set(f"{self.series_label()} · Abriendo la siguiente pelea…" if restart
                        else "Desafío aceptado. Abriendo el juego…")
        self.render()

        def launch():
            def notify(kind,value):
                if kind in ("playing","code","bout_complete") or (kind=="status" and row.mode=="radmin"):
                    self.events.put((kind,value))
            try:
                net.play(host,row.mode,None,invite,self.rom,self.owner,notify,cancel,
                         network_name=row.network or net.DEFAULT_NETWORK,kaillera_server=f"{ip}:{port}",
                         rules=row.rules,champion=self.champion,series=red_serie)
            except (OSError,ValueError,RuntimeError) as error:
                self.events.put(("done","Conexión cancelada." if cancel.is_set() else str(error)))
            else:
                self.events.put(("done","Conexión cancelada." if cancel.is_set() else "Partida terminada."))
        self.worker=Thread(target=launch,daemon=True)
        self.worker.start()

    def report_game(self,kind,value):
        if kind=="done":
            self.worker=None
            self.cancel_game=None
            if self.result and self.current and value=="Partida terminada.":
                self.previous_series=self.current
                self.reset(self.result+" · ¿Otro FT?")
            elif self.bout_complete and self.current and value=="Partida terminada.":
                self.advance_series()
            else:
                self.reset(value)
        elif kind=="code" and self.current and not self.cancel_game.is_set():
            row=self.current
            try:
                invite=net.room_code(value)
                if invite["via"]!=row.mode:
                    raise ValueError("La invitación usa otro modo.")
                if row.mode=="radmin":
                    if invite.get("name",net.DEFAULT_NETWORK)!=row.network:
                        raise ValueError("La invitación usa otra red.")
                    data={"t":invite["token"],"r":invite["network"],"h":invite["host"]}
                else:
                    if (invite["ip"],invite["port"])!=self.endpoint:
                        raise ValueError("La sala se creó en otro servidor.")
                    data={"t":invite["token"],"g":invite["game"],"a":invite["owner"]}
                data["b"]=sum(self.series_wins)
                self.send(row,"J",data)
            except (OSError,ValueError,RuntimeError) as error:
                self.cancel_game.set()
                self.status.set(str(error))
        elif kind in ("status","playing"):
            if kind=="playing" and self.current:
                self.current.phase="playing"
            self.status.set(self.series_label()+" · "+value if kind=="playing" and self.current and self.current.rules.target else value)
        elif kind=="bout_complete" and self.current and not self.bout_complete:
            winner,self.champion=value
            self.bout_complete=True
            self.series_wins[winner-1]+=1
            if self.series_wins[winner-1]==self.current.rules.target:
                self.result=f"{self.series_label()} · Ganó P{winner}"
            self.status.set(self.result or self.series_label())

    def series_label(self):
        p1,p2=self.series_wins
        return f"FT{self.current.rules.target} · P1 {p1}–{p2} P2"

    def advance_series(self):
        row=self.current
        if self.champion=="-":
            self.reset(f"{self.series_label()} · Falta verificar la selección del ganador.")
            return
        if self.host:
            row.phase="connecting"
            self.start_game(True,None,restart=True)
        else:
            row.phase="invitation"
            row.until=time.monotonic()+230
            self.status.set(f"{self.series_label()} · Esperando la siguiente pelea…")
            self.render()
            if self.early_invite:
                self.join_bout(row,self.early_invite)

    def again(self):
        if self.previous_series:
            self.challenge(self.previous_series)

    def end_series(self):
        self.previous_series=None
        self.reset("Sesión cerrada.")

    def handle(self,event):
        kind=event["kind"]
        if kind=="connected":
            self.endpoint=event["endpoint"]
            self.alias.set(event.get("alias",self.alias.get()))
            self.remember_server(self.server.get())
            self.status.set("Elegí un jugador para desafiarlo.")
        elif kind=="players":
            self.render_players(event["players"])
            if self.endpoint:
                other=event.get("others",len(self.players))
                self.count.set(f"Conectado como {self.alias.get()}   ·   Rivales del port ({len(self.players)})")
                if not self.current and not self.worker and not self.previous_series:
                    self.status.set("Elegí un jugador para desafiarlo." if self.players else
                        "Hay otros usuarios, pero ninguno figura con este port. Revisen que ambos estén en Vestíbulo Kaillera." if other else
                        "Estás conectado. No hay otros jugadores visibles en este servidor.")
        elif kind=="notice":
            self.status.set(event["text"])
        elif kind=="private":
            self.receive(event)
        elif kind=="unavailable" and self.current and self.current.peer==event["peer"] and not self.worker:
            self.reset("El rival salió del vestíbulo.")
        elif kind=="error":
            self.connection_error=True
            self.status.set(event["text"])
        elif kind=="closed":
            self.link=None
            self.endpoint=None
            self.render_players([])
            self.count.set("Sin conexión a Kaillera")
            if self.current and not self.worker:
                self.reset(self.status.get() if self.connection_error else "El vestíbulo se desconectó.")
            elif not self.connection_error and not self.worker:
                self.status.set("Desconectado. Tocá Conectar para volver a entrar.")
        self.render()

    def tick(self):
        if self.closing and not self.worker:
            self.win.destroy()
            return
        if self.link:
            for _ in range(40):
                try:
                    event=self.link.events.get_nowait()
                except Empty:
                    break
                try:
                    self.handle(event)
                except (OSError,ValueError,RuntimeError) as error:
                    self.status.set(str(error))
                if not self.link:
                    break
        while True:
            try:
                self.report_game(*self.events.get_nowait())
            except Empty:
                break
        if self.current and not self.worker and time.monotonic()>self.current.until:
            self.reset("Venció el desafío.")
        self.win.after(70,self.tick)

    def close(self):
        self.closing=True
        if self.server_list and self.server_list.win.winfo_exists():
            self.server_list.close()
        if self.cancel_game:
            self.cancel_game.set()
        if self.link:
            self.link.close()
