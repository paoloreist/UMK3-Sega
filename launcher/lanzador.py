"""Windows launcher for local play and private rollback rooms."""
from pathlib import Path
from queue import Empty, Queue
import json
import os
import subprocess
import sys
import threading
import winreg
import tkinter as tk
from tkinter import ttk, filedialog, messagebox

import conexion as net
from kaillera_link import KAILLERA_MODES
from vestibulo import Vestibulo
from desafio import MatchDialog, describe
import sala_p2p

STATE = Path(os.environ["LOCALAPPDATA"]) / "UMK3PortRed"
CONNECTIONS = {"P2P directo":"directa", "Radmin VPN":"radmin"}
MODE_LABEL = {mode:label for label,mode in CONNECTIONS.items()}

def preferences():
    try:
        cfg = json.loads((STATE/"conexion.json").read_text(encoding="utf-8"))
        mode = cfg.get("mode")
        if mode in KAILLERA_MODES:
            mode="directa"
        if mode not in MODE_LABEL:
            mode = "radmin" if cfg.get("vpn", True) is True else "directa"
        name = cfg.get("network", net.DEFAULT_NETWORK)
        server = cfg.get("kaillera_server", "")
        return mode, name if isinstance(name,str) else net.DEFAULT_NETWORK, server if isinstance(server,str) else ""
    except (OSError, ValueError, AttributeError, TypeError):
        return "radmin", net.DEFAULT_NETWORK, ""

def remember(mode, name, server, adapter="", lobby_mode=None):
    STATE.mkdir(parents=True, exist_ok=True)
    target=STATE/"conexion.json"
    tmp=target.with_name(f"conexion-{os.getpid()}.tmp")
    tmp.write_text(json.dumps({"mode":mode, "vpn":mode=="radmin", "network":name,
                               "kaillera_server":server,"adapter":adapter,"lobby_mode":lobby_mode})+"\n",encoding="utf-8")
    os.replace(tmp,target)

def fightcade_installation(path):
    executable=Path(path)
    if executable.name.casefold()!="fightcade2.exe" or not executable.is_file():
        return None
    if not (executable.parent/"fc2-electron/fc2-electron.exe").is_file():
        return None
    return executable.resolve()


def find_fightcade():
    try:
        with winreg.OpenKey(winreg.HKEY_CURRENT_USER,
                            r"Software\Microsoft\Windows\CurrentVersion\Explorer\User Shell Folders") as key:
            documents=Path(os.path.expandvars(winreg.QueryValueEx(key,"Personal")[0]))
    except OSError:
        documents=Path.home()/"Documents"
    for folder in (documents,Path(os.environ["LOCALAPPDATA"])):
        executable=fightcade_installation(folder/"Fightcade/Fightcade2.exe")
        if executable:
            return executable
    return None


class RadminNetworks:
    """Manage the local Radmin address book independently of any transport."""
    def __init__(self, app, parent):
        self.app=app
        self.editing=None
        self.win=tk.Toplevel(parent)
        self.win.withdraw()
        self.win.title("UMK3 | Redes y Radmin")
        self.win.transient(parent)
        self.win.resizable(False,False)
        self.win.protocol("WM_DELETE_WINDOW",self.close)
        self.previous=parent.grab_current()
        self.win.bind("<Escape>",lambda _:self.close())
        self.info=tk.StringVar(master=self.win)
        self.name=tk.StringVar(master=self.win)
        self.password=tk.StringVar(master=self.win)
        content=ttk.Frame(self.win,padding=(21,17))
        content.grid(sticky="nsew")
        content.columnconfigure(0,weight=1)
        ttk.Label(content,text="Redes de Radmin",font=("Segoe UI",16,"bold")).grid(row=0,column=0,sticky="w")
        ttk.Label(content,text="La red activa se usa cuando elegís Radmin VPN en P2P o Kaillera.",
                  style="Help.TLabel",wraplength=410).grid(row=1,column=0,sticky="w",pady=(4,12))
        self.direct=ttk.Frame(content)
        self.direct.columnconfigure(0,weight=1)
        ttk.Label(self.direct,text="Adaptador para P2P directo").grid(row=0,column=0,columnspan=2,sticky="w",pady=(0,6))
        self.adapters=ttk.Combobox(self.direct,state="readonly",width=33)
        self.adapters.grid(row=1,column=0,sticky="ew",padx=(0,7))
        self.adapters.bind("<<ComboboxSelected>>",self.select_adapter)
        self.refresh=ttk.Button(self.direct,text="Actualizar",command=app.read_adapters)
        self.refresh.grid(row=1,column=1,sticky="ew")
        self.refresh_adapters()
        self.browser=ttk.Frame(content)
        self.browser.columnconfigure(0,weight=1)
        self.table=ttk.Treeview(self.browser,columns=("name","use"),show="headings",height=5,selectmode="browse")
        self.table.heading("name",text="Red guardada",anchor="w")
        self.table.heading("use",text="Estado")
        self.table.column("name",width=285,minwidth=220)
        self.table.column("use",width=92,stretch=False,anchor="center")
        self.table.tag_configure("active",font=("Segoe UI",10,"bold"),foreground="#135879")
        scroll=ttk.Scrollbar(self.browser,orient="vertical",command=self.table.yview)
        self.table.configure(yscrollcommand=scroll.set)
        self.table.grid(row=0,column=0,sticky="ew")
        scroll.grid(row=0,column=1,sticky="ns")
        self.table.bind("<<TreeviewSelect>>",lambda _:self.buttons())
        self.table.bind("<Double-1>",lambda ev:self.activate() if self.table.identify_row(ev.y) else None)
        self.table.bind("<Return>",lambda _:self.activate())
        bar=ttk.Frame(self.browser)
        bar.grid(row=1,column=0,columnspan=2,sticky="ew",pady=(9,0))
        self.add=ttk.Button(bar,text="Agregar red",command=self.new)
        self.edit=ttk.Button(bar,text="Cambiar clave",command=self.change_password)
        self.remove=ttk.Button(bar,text="Olvidar",command=self.forget)
        for col,button in enumerate((self.add,self.edit,self.remove)):
            bar.columnconfigure(col,weight=1)
            button.grid(row=0,column=col,sticky="ew",padx=(0 if col==0 else 6,0))
        self.form=ttk.Frame(content)
        self.form.columnconfigure(1,weight=1)
        ttk.Label(self.form,text="Nombre de red").grid(row=0,column=0,sticky="w")
        self.network_entry=ttk.Entry(self.form,textvariable=self.name,width=33)
        self.network_entry.grid(row=0,column=1,sticky="ew",padx=(12,0))
        ttk.Label(self.form,text="Contraseña").grid(row=1,column=0,sticky="w",pady=(10,0))
        self.password_entry=ttk.Entry(self.form,textvariable=self.password,show="*",width=33)
        self.password_entry.grid(row=1,column=1,sticky="ew",padx=(12,0),pady=(10,0))
        self.password_entry.bind("<Return>",lambda _:self.store())
        self.network_entry.bind("<Return>",lambda _:self.password_entry.focus_set())
        ttk.Label(self.form,text="De 8 a 128 caracteres. La clave se guarda protegida en Windows.",
                  style="Help.TLabel",wraplength=404).grid(row=2,column=0,columnspan=2,sticky="w",pady=(9,0))
        ttk.Label(content,textvariable=self.info,wraplength=417,style="Help.TLabel").grid(
            row=3,column=0,sticky="ew",pady=(9,0))
        actions=ttk.Frame(content)
        actions.grid(row=4,column=0,sticky="e",pady=(10,0))
        self.back=ttk.Button(actions,text="Cerrar",command=self.close)
        self.back.grid(row=0,column=0,padx=(0,7))
        self.primary=ttk.Button(actions)
        self.primary.grid(row=0,column=1)
        self.show_list()
        self.win.deiconify()
        self.win.grab_set()

    def refresh_adapters(self):
        self.adapters.configure(values=["Automático",*self.app.addresses])
        self.adapters.set(self.app.adapter or "Automático")

    def select_adapter(self,event=None):
        try:
            self.app.set_adapter(self.adapters.get() if self.adapters.current()!=0 else "")
            self.info.set("Adaptador guardado para P2P directo.")
        except (OSError,ValueError,RuntimeError) as error:
            self.refresh_adapters()
            self.info.set(str(error))

    def current(self):
        selected=self.table.selection()
        return self.names[selected[0]] if selected else None

    def buttons(self):
        if not self.browser.winfo_manager():
            return
        name=self.current()
        personal=name and name!=net.DEFAULT_NETWORK
        for button in (self.edit,self.remove):
            button.configure(state="normal" if personal else "disabled")
        self.primary.configure(state="normal" if name and name!=self.app.selected_network.get() else "disabled")

    def show_list(self,notice=""):
        self.password.set("")
        self.form.grid_remove()
        self.browser.grid(row=2,column=0,sticky="ew")
        self.direct.grid(row=5,column=0,sticky="ew",pady=(15,0))
        self.back.configure(text="Cerrar",command=self.close)
        self.primary.configure(text="Usar esta red",command=self.activate)
        self.table.delete(*self.table.get_children())
        self.names={}
        try:
            names=net.saved_network_names(STATE)
        except (OSError,ValueError,RuntimeError) as error:
            self.info.set(f"No se pudieron leer las redes. {error}")
            self.add.configure(state="disabled")
            self.buttons()
            return
        active=self.app.selected_network.get()
        for name in names:
            use=(name==active)
            key=self.table.insert("","end",values=(name,"Activa" if use else ""),
                                  tags=("active",) if use else ())
            self.names[key]=name
            if use:
                self.table.selection_set(key)
                self.table.focus(key)
                self.table.see(key)
        self.buttons()
        self.info.set(notice or "Genszero viene incluida. Podés volver a elegirla cuando quieras.")
        self.table.focus_set()

    def form_for(self,name=None):
        self.editing=name
        self.browser.grid_remove()
        self.direct.grid_remove()
        self.form.grid(row=2,column=0,sticky="ew")
        self.info.set("")
        self.name.set(name or "")
        self.password.set("")
        locked=bool(name)
        self.network_entry.configure(state="readonly" if locked else "normal")
        self.back.configure(text="Cancelar",command=self.show_list)
        label="Guardar clave" if name else "Guardar y usar"
        self.primary.configure(text=label,state="normal",command=self.store)
        (self.password_entry if locked else self.network_entry).focus_set()

    def new(self):
        self.form_for()

    def change_password(self):
        name=self.current()
        if name and name!=net.DEFAULT_NETWORK:
            self.form_for(name)

    def store(self):
        try:
            name=self.editing or self.name.get().strip()
            names=net.saved_network_names(STATE)
            if not self.editing and any(n.casefold()==name.casefold() for n in names):
                raise ValueError("Esa red ya está guardada. Usá Cambiar clave para actualizarla.")
            if self.editing and name not in names:
                raise ValueError("La red ya no está guardada. Volvé a la lista.")
            name=net.save_network(STATE,name,self.password.get())
            self.password.set("")
            if not self.editing:
                self.app.activate_network(name)
        except (OSError,ValueError,RuntimeError) as error:
            self.info.set(str(error))
            return
        self.show_list("Clave actualizada." if self.editing else f"Se guardó y activó «{name}».")

    def activate(self):
        name=self.current()
        if not name or name==self.app.selected_network.get():
            return
        try:
            self.app.activate_network(name)
        except (OSError,ValueError,RuntimeError) as error:
            self.info.set(str(error))
            return
        self.show_list(f"Red activa para P2P y Kaillera · {name}")

    def forget(self):
        from radmin import network_store
        name=self.current()
        if not name or name==net.DEFAULT_NETWORK:
            return
        if not messagebox.askyesno("Olvidar red",f"¿Quitar «{name}» de esta PC? La red seguirá existiendo en Radmin.",
                                   parent=self.win,default="no"):
            return
        try:
            with net.profile_lock(STATE,"redes.lock"):
                if name==self.app.selected_network.get():
                    self.app.activate_network(net.DEFAULT_NETWORK)
                network_store.remove(STATE,name)
        except (OSError,ValueError,RuntimeError) as error:
            self.show_list(str(error))
            return
        self.show_list("Red quitada de esta PC.")

    def close(self):
        self.password.set("")
        self.win.destroy()
        if self.previous and self.previous.winfo_exists():
            self.previous.grab_set()


class Launcher:
    def __init__(self, root, validating=False):
        self.root=root
        self.rom=None
        self.cancel=threading.Event()
        self.jobs=Queue()
        self.running=False
        self.validating=validating
        self.adapters=[("Esta PC","127.0.0.1")] if validating else []
        self.refresh_generation=0
        self.addresses={}
        self.closing=False
        self.lobby=None
        self.fightcade_exe=None
        root.title("UMK3 Port Nativo PC  ·  Beta 1.0.0.14")
        root.iconbitmap(default=str(net.ROOT/"umk3.ico"))
        root.resizable(False,False)
        root.protocol("WM_DELETE_WINDOW",self.close)
        style=ttk.Style(root)
        style.theme_use("clam")
        style.configure("Title.TLabel",font=("Segoe UI",21,"bold"))
        style.configure("TButton",font=("Segoe UI",10),padding=7)
        style.configure("TLabel",font=("Segoe UI",10))
        style.configure("TCheckbutton",font=("Segoe UI",10))
        style.configure("TRadiobutton",font=("Segoe UI",11,"bold"))
        style.configure("Help.TLabel",font=("Segoe UI",9),foreground="#37465C")
        frame=ttk.Frame(root,padding=(24,20,24,18))
        frame.grid(sticky="nsew")
        frame.columnconfigure((0,1),weight=1,uniform="home")
        ttk.Label(frame,text="Ultimate Mortal Kombat 3",style="Title.TLabel").grid(
            row=0,column=0,columnspan=2,sticky="w",pady=(0,12))
        self.local=ttk.Button(frame,text="Jugar local",command=self.local_game)
        self.manual_toggle=ttk.Button(frame,text="P2P",command=self.toggle_manual)
        self.fightcade_button=ttk.Button(frame,text="Fightcade 2",command=self.open_fc_panel)
        self.lobby_button=ttk.Button(frame,text="Vestíbulo Kaillera",command=self.open_lobby)
        self.radmin_button=ttk.Button(frame,text="Redes y Radmin",command=self.open_networks)
        self.manager=None
        self.active_mode=None
        self.fc_panel=None
        self.adapter=""
        self.lobby_mode=None
        if not validating:
            try:
                config=json.loads((STATE/"conexion.json").read_text(encoding="utf-8"))
                stored=config.get("adapter")
                self.lobby_mode=config.get("lobby_mode")
                if isinstance(stored,str):
                    self.adapter=stored
            except (OSError,ValueError,AttributeError):
                pass
        from ajuste_ui import NetworkButton
        self.network_options=NetworkButton(frame,STATE,enabled=self.can_configure)
        for row,left,right in ((1,self.local,self.manual_toggle),
                               (3,self.fightcade_button,self.lobby_button),
                               (5,self.radmin_button,self.network_options)):
            left.grid(row=row,column=0,sticky="ew",padx=(0,4),pady=4)
            right.grid(row=row,column=1,sticky="ew",padx=(4,0),pady=4)
        ttk.Separator(frame).grid(row=4,column=0,columnspan=2,sticky="ew",pady=(11,9))
        self.history_button=ttk.Button(frame,text="Historial",command=self.open_history)
        self.pad_button=ttk.Button(frame,text="Controles",command=self.open_controls)
        self.pad_button.grid(row=7,column=0,sticky="ew",padx=(0,4),pady=(5,0))
        self.history_button.grid(row=7,column=1,sticky="ew",padx=(4,0),pady=(5,0))
        self._local_game=None
        self.home_items=tuple(frame.grid_slaves())
        home=frame
        self.manual_panel=ttk.Frame(home,padding=(0,4,0,0))
        self.manual_panel.columnconfigure(1,weight=1)
        self.manual_panel.grid(row=2,column=0,columnspan=2,sticky="ew",pady=(4,0))
        self.manual_panel.grid_remove()
        frame=self.manual_panel
        mode, saved_name, server = ("radmin", net.DEFAULT_NETWORK, "") if validating else preferences()
        # Migrate the old shared route only on first use. Later choices are independent.
        if self.lobby_mode not in ("kaillera_p2p","radmin","kaillera"):
            self.lobby_mode="radmin" if mode=="radmin" else "kaillera_p2p"
        self.connection=tk.StringVar(value=MODE_LABEL[mode])
        self.selected_network=tk.StringVar(value=saved_name)
        self.kaillera_server=tk.StringVar(value=server)
        self.back=ttk.Button(frame,text="Volver al menú",command=self.toggle_manual)
        self.back.grid(row=0,column=2,sticky="e",pady=(0,9))
        ttk.Label(frame,text="P2P",style="Title.TLabel").grid(row=0,column=0,columnspan=2,sticky="w",pady=(0,9))
        self.dialog=None
        self.hosting=False
        self.finished=False
        self.choices=Queue()
        self.host=ttk.Button(frame,text="Crear sala…",command=self.create_room)
        self.host.grid(row=1,column=0,columnspan=3,sticky="ew",pady=(5,4))
        self.route_summary=ttk.Label(frame,style="Help.TLabel",wraplength=413)
        self.route_summary.grid(row=2,column=0,columnspan=3,sticky="w",pady=(0,6))
        self.nickname=tk.StringVar()
        name_row=ttk.Frame(frame)
        name_row.grid(row=3,column=0,columnspan=3,sticky="ew",pady=(10,7))
        ttk.Label(name_row,text="Tu nombre").pack(side="left")
        self.nick_box=ttk.Entry(name_row,textvariable=self.nickname,width=17)
        self.nick_box.pack(side="left",expand=True,fill="x",padx=8)
        ttk.Label(name_row,text="Opcional · visible al rival",style="Help.TLabel").pack(side="left")
        if not validating:
            try:self.nickname.set(net.records.nickname((STATE/"nombre_p2p.txt").read_text(encoding="utf8")))
            except (OSError,ValueError):pass
        self.room_title=ttk.Label(frame,text="Entrar con un código",font=("Segoe UI",11,"bold"))
        self.room_title.grid(row=4,column=0,columnspan=3,sticky="w")
        self.code=tk.StringVar()
        self.code_box=ttk.Entry(frame,textvariable=self.code,width=35)
        self.code_box.grid(row=5,column=0,columnspan=2,sticky="ew",padx=(0,8),pady=(7,6))
        self.clip_button=ttk.Button(frame,text="Pegar",command=self.paste_code)
        self.clip_button.grid(row=5,column=2,sticky="ew",pady=(7,6))
        self.summary=ttk.Label(frame,style="Help.TLabel",wraplength=413)
        self.summary.grid(row=6,column=0,columnspan=3,sticky="w")
        self.score_line=ttk.Label(frame,font=("Segoe UI",11,"bold"),wraplength=413)
        self.score_line.grid(row=7,column=0,columnspan=3,sticky="w",pady=(2,0))
        self.join=ttk.Button(frame,text="Aceptar y jugar",command=self.join_room)
        self.join.grid(row=8,column=0,columnspan=3,sticky="ew",pady=(10,0))
        self.again=ttk.Button(frame,text="Otro FT",command=lambda:self.vote(True))
        self.again.grid(row=8,column=0,columnspan=2,sticky="ew",pady=(10,0),padx=(0,6))
        self.stop=ttk.Button(frame,text="Cancelar",command=self.cancel_room)
        self.stop.grid(row=8,column=2,sticky="ew",pady=(10,0))
        self.code.trace_add("write",lambda *_: self.inspect_code())
        self.status=tk.StringVar()
        ttk.Label(home,textvariable=self.status,wraplength=410).grid(row=6,column=0,columnspan=2,sticky="w",pady=(3,0))
        if not validating:
            try:
                self.reload_networks()
            except (OSError, ValueError, RuntimeError) as error:
                self.status.set(f"No se pudieron leer las redes guardadas. {error}")
        self.controls()
        self.root.bind("<Escape>",lambda _:self.toggle_manual() if self.active_mode=="p2p" else None)
        if not validating:
            self.read_adapters()
            self.root.after(70,self.tick)

    def can_configure(self):
        return not self.running and self.active_mode is None

    def at_home(self):
        if not self.can_configure():
            return False
        if self.manager and self.manager.win.winfo_exists():
            return False
        dialog=getattr(self.network_options,"dialog",None)
        return not (dialog and dialog.winfo_exists())

    def set_mode(self,mode):
        self.active_mode=mode
        for widget in (self.local,self.manual_toggle,self.fightcade_button,self.lobby_button,
                       self.radmin_button,self.network_options,self.pad_button,self.history_button):
            widget.configure(state="disabled" if mode else "normal")
        if mode is None:
            self.network_options.refresh()
            self.render_mode()

    def lock_window(self,panel,kind):
        window=panel.win
        self.set_mode(kind)
        def closed(event):
            if event.widget==window and self.active_mode==kind and self.root.winfo_exists():
                self.set_mode(None)
        window.bind("<Destroy>",closed,add="+")
        window.grab_set()

    def open_controls(self):
        if not self.at_home():
            return
        if self._local_game is not None and self._local_game.poll() is None:
            self.status.set("Ya hay una partida local abierta. Usá F10 en el juego para cambiar los controles.")
            return
        try:
            editor=subprocess.Popen([str(net.ROOT/"UMK3Controls.exe"),"--launcher"],
                                    cwd=net.ROOT,creationflags=net.NO_WINDOW)
        except OSError as error:
            self.status.set(f"No se pudo abrir Controles. {error}")
            return
        self.set_mode("controls")
        self.status.set("Editá los controles en la ventana abierta. Guardá o cancelá para volver.")
        def check_editor():
            code=editor.poll()
            if code is None:
                self.root.after(150,check_editor)
                return
            self.set_mode(None)
            self.status.set({23:"Controles guardados. Podés cambiarlos con F10 en el juego.",
                             0:""}.get(code,f"No se pudo abrir Controles (error {code})."))
        self.root.after(150,check_editor)

    def open_history(self):
        if self.at_home():
            from historial_ui import HistoryWindow
            self.history_panel=HistoryWindow(self.root,STATE)
            self.lock_window(self.history_panel,"history")

    def open_fc_panel(self):
        if not self.at_home():
            return
        from panel_fc import FightcadePanel
        self.fc_panel=FightcadePanel(self)
        self.lock_window(self.fc_panel,"fightcade")

    def open_fightcade(self):
        executable=self.fightcade_exe or find_fightcade()
        if executable is None or not executable.is_file():
            selected=filedialog.askopenfilename(parent=self.root,title="Elegí Fightcade2.exe",
                                                 filetypes=[("Fightcade 2","Fightcade2.exe")])
            if not selected:
                return
            executable=fightcade_installation(selected)
            if executable is None:
                self.status.set("Elegí Fightcade2.exe dentro de su instalación.")
                return
        try:
            subprocess.Popen([str(executable)],cwd=executable.parent)
        except OSError as error:
            self.status.set(f"No se pudo abrir Fightcade 2. {error}")
            return
        self.fightcade_exe=executable
        self.status.set("Cliente instalado de Fightcade. Buscá Ultimate Mortal Kombat 3 (Genesis).")

    def toggle_manual(self):
        if self.running or self.dialog_open():
            return
        if self.active_mode=="p2p":
            self.code.set("")
            self.manual_panel.grid_remove()
            for item in self.home_items:
                item.grid()
            self.status.set("")
            self.set_mode(None)
            self.manual_toggle.focus_set()
        elif self.at_home():
            self.set_mode("p2p")
            for item in self.home_items:
                item.grid_remove()
            self.manual_panel.grid()
            self.status.set("")
            self.controls()
            self.host.focus_set()

    def open_lobby(self):
        if not self.at_home():
            return
        try:
            rom=self.pick_rom()
            if rom is None:
                return
        except (ValueError,OSError,RuntimeError) as error:
            self.status.set(str(error))
            return
        def save_server(server):
            self.kaillera_server.set(server)
            self.save_preferences()
        def save_lobby_mode(route):
            self.lobby_mode=route
            self.save_preferences()
        self.lobby=Vestibulo(self.root,rom,STATE,self.kaillera_server.get(),
                             self.selected_network.get(),save_server,initial_route=self.lobby_mode,
                             remember_route=save_lobby_mode)
        self.lock_window(self.lobby,"kaillera")

    def mode(self):
        return CONNECTIONS[self.connection.get()]

    def save_preferences(self):
        if not self.validating:
            remember(self.mode(),self.selected_network.get(),self.kaillera_server.get(),self.adapter,self.lobby_mode)

    def dialog_open(self):
        return self.dialog is not None and self.dialog.win.winfo_exists()

    def create_room(self):
        if self.active_mode!="p2p" or self.running or self.dialog_open():
            return
        self.status.set("")
        self.dialog=MatchDialog(self.root,STATE,MODE_LABEL,self.mode(),self.selected_network.get(),
                                 self.host_room,preview=self.validating)

    def host_room(self,route,rules):
        return self.start(True,route,rules,None)

    def join_room(self):
        if self.running or self.dialog_open() or self.active_mode!="p2p":
            return
        try:
            invite,rules=sala_p2p.parse_code(self.code.get())
            self.use_code(invite)
            self.start(False,invite["via"],rules,invite)
        except (OSError,ValueError,RuntimeError) as error:
            self.status.set(str(error))

    def inspect_code(self):
        if self.running:
            return
        self.join.configure(state="disabled")
        self.summary.configure(text="")
        self.status.set("")
        if not self.code.get().strip():
            return
        try:
            invite,rules=sala_p2p.parse_code(self.code.get())
            self.summary.configure(text=self.room_label(invite["via"],rules,invite))
            self.use_code(invite)
        except (OSError,ValueError,RuntimeError) as error:
            self.status.set(str(error))
            return
        self.status.set("")
        self.join.configure(state="normal")

    def room_label(self,mode,rules,invite=None):
        network=""
        if mode=="radmin":
            network=invite.get("name",net.DEFAULT_NETWORK) if invite else self.selected_network.get()
        return describe(MODE_LABEL[mode],network,rules)

    def set_adapter(self,adapter):
        if not self.can_configure():
            raise ValueError("Volvé al menú para cambiar el adaptador.")
        if adapter and adapter not in self.addresses:
            raise ValueError("El adaptador ya no está disponible. Tocá Actualizar.")
        if not self.validating:
            remember(self.mode(),self.selected_network.get(),self.kaillera_server.get(),adapter,self.lobby_mode)
        self.adapter=adapter
        self.render_mode()

    def use_code(self,invite):
        via=invite["via"]
        if via in KAILLERA_MODES:
            raise ValueError("Este código es de Kaillera. Volvé al menú y abrí Vestíbulo Kaillera.")
        if via=="radmin" and invite.get("name",net.DEFAULT_NETWORK)!=self.selected_network.get():
            raise ValueError(f"Volvé al menú y elegí «{invite.get('name',net.DEFAULT_NETWORK)}» en Redes y Radmin.")

    def render_mode(self):
        self.addresses={f"{name} · {ip}":ip for name,ip in self.adapters}
        if self.manager and self.manager.win.winfo_exists():
            self.manager.refresh_adapters()
        self.route_summary.configure(text="Elegí P2P directo o Radmin VPN y después las reglas de la partida.")

    def direct_address(self):
        if self.adapter:
            return self.addresses.get(self.adapter)
        return next((ip for ip in self.addresses.values() if ip!="127.0.0.1"),
                    "127.0.0.1" if self.validating else None)

    def reload_networks(self):
        names=net.saved_network_names(STATE)
        if self.selected_network.get() not in names:
            self.selected_network.set(net.DEFAULT_NETWORK)
        return names

    def activate_network(self,name):
        if not self.can_configure():
            raise ValueError("Volvé al menú para cambiar la red.")
        if name not in net.saved_network_names(STATE):
            raise ValueError("No se encontró esa red en esta PC.")
        if not self.validating:
            remember(self.mode(),name,self.kaillera_server.get(),self.adapter,self.lobby_mode)
        self.selected_network.set(name)
        self.status.set(f"Red activa de Radmin · {name}")
        self.render_mode()

    def open_networks(self):
        if not self.at_home():
            return
        self.manager=RadminNetworks(self,self.root)

    def read_adapters(self):
        self.refresh_generation+=1
        revision=self.refresh_generation
        def work():
            try:
                self.jobs.put(("adapters",(revision,net.adapters())))
            except (OSError, ValueError, subprocess.SubprocessError):
                self.jobs.put(("adapters_error",revision))
        threading.Thread(target=work,daemon=True).start()

    def paste_code(self):
        if self.running:
            return
        try:
            self.code.set(self.root.clipboard_get().strip())
        except tk.TclError:
            self.status.set("Copiá el código de sala y volvé a pegarlo.")

    def copy(self):
        text=self.code.get().strip()
        if text:
            self.root.clipboard_clear()
            self.root.clipboard_append(text)
            self.status.set("Código copiado.")

    def local_game(self):
        try:
            rom=self.pick_rom()
            if rom is not None:
                from FC2.local_dispatch37 import start
                game=start(rom)
                self._local_game=game
                def check_launch():
                    code=game.poll()
                    if code is None:
                        self.root.after(1000,check_launch)
                    elif code:
                        status=code & 0xffffffff
                        detail={0xc000001d:"El procesador rechazó una instrucción.",
                                0xc0000135:"Windows no encontró una biblioteca del motor.",
                                0xc000007b:"Windows rechazó el ejecutable o una biblioteca."}
                        self.status.set(detail.get(status,"El juego local se cerró con un error.")+f" Código 0x{status:08X}.")
                self.root.after(600,check_launch)
        except (OSError, ValueError) as error:
            self.status.set(f"No se pudo iniciar el juego local. {error}")

    def pick_rom(self):
        try:
            rom=self.rom or net.find_rom()
        except (OSError, UnicodeError):
            rom=None
        if rom is None:
            file=filedialog.askopenfilename(parent=self.root,title="Elegí la ROM original de UMK3 USA",
                                            filetypes=[("ROM Genesis","*.bin"),("Todos los archivos","*")])
            if not file:
                return None
            rom=Path(file)
        if not net.valid_rom(rom):
            raise ValueError("Elegí la ROM original de UMK3 USA.")
        self.rom=rom
        return rom

    def start(self,host,mode,rules,invite):
        if self.running or self.active_mode!="p2p":
            return False
        network_name=self.selected_network.get()
        if mode=="radmin" and network_name not in net.saved_network_names(STATE):
            raise ValueError("Volvé al menú y elegí una red guardada en Redes y Radmin.")
        address=self.direct_address() if mode=="directa" else None
        if not address and mode=="directa":
            raise ValueError("El adaptador no está disponible. Volvé al menú y revisá Redes y Radmin.")
        rom=self.pick_rom()
        if rom is None:
            return False
        if host:
            self.connection.set(MODE_LABEL[mode])
            try:
                self.save_preferences()
            except OSError:
                pass
        display=net.records.nickname(self.nickname.get())
        self.nickname.set(display)
        if not self.validating:
            try:
                STATE.mkdir(exist_ok=True,parents=True)
                (STATE/"nombre_p2p.txt").write_text(display,encoding="utf8")
            except OSError:pass
        self.hosting=host
        self.running=True
        self.finished=False
        self.cancel.clear()
        self.choices=Queue()
        if host:
            self.code.set("")
        self.summary.configure(text=self.room_label(mode,rules,invite))
        self.score_line.configure(text=f"FT{rules.target} · P1 0–0 P2" if rules.target else "")
        self.controls()
        self.status.set("Preparando la sala…" if host else "Conectando con el anfitrión…")
        def work():
            result="Ocurrió un error al iniciar la partida."
            try:
                net.records.begin("p2p",display)
                result=sala_p2p.play(host,mode,address,invite,rom,STATE,lambda t,v:self.jobs.put((t,v)),
                                     self.cancel,network_name=network_name,rules=rules,choices=self.choices)
            except (OSError,ValueError,RuntimeError) as error:
                result=str(error)
            finally:
                self.jobs.put(("done","Conexión cancelada." if self.cancel.is_set() else result))
        threading.Thread(target=work,daemon=True).start()
        return True

    def controls(self):
        self.back.configure(state="disabled" if self.running else "normal")
        self.nick_box.configure(state="readonly" if self.running else "normal")
        self.code_box.configure(state="readonly" if self.running else "normal")
        for widget in (self.host,self.route_summary,self.join):
            widget.grid_remove() if self.running else widget.grid()
        self.again.grid_remove()
        self.room_title.configure(text=("Tu código de sala" if self.hosting else "Sala del rival") if self.running else "Entrar con un código")
        if self.running and self.hosting:
            self.clip_button.configure(text="Copiar",command=self.copy,state="normal" if self.code.get() else "disabled")
        else:
            self.clip_button.configure(text="Pegar",command=self.paste_code,state="disabled" if self.running else "normal")
        if self.running:
            self.stop.grid()
            self.stop.configure(state="normal",text="Cancelar",command=self.cancel_room)
            if self.finished:
                self.again.grid()
                self.stop.configure(text="Salir",command=lambda:self.vote(False))
        else:
            self.stop.grid_remove()
            self.score_line.configure(text="")
            self.inspect_code()
        self.render_mode()

    def vote(self,again):
        if not self.running or not self.finished:
            return
        self.finished=False
        self.choices.put(again)
        self.controls()
        self.status.set("Esperando al rival…" if again else "Cerrando la sesión…")

    def cancel_room(self):
        self.cancel.set()
        self.status.set("Cerrando la partida…")

    def close(self):
        if self.active_mode=="controls":
            self.status.set("Primero cerrá la ventana de controles.")
            return
        if self.active_mode=="fightcade":
            self.fc_panel.win.lift()
            return
        if self.lobby and self.lobby.win.winfo_exists():
            self.lobby.close()
            return
        if self.running:
            self.closing=True
            self.cancel_room()
        else:
            self.root.destroy()

    def tick(self):
        try:
            while True:
                kind, value=self.jobs.get_nowait()
                if kind=="done":
                    self.running=False
                    self.finished=False
                    self.code.set("")
                    if self.closing:
                        self.root.destroy()
                        return
                    self.controls()
                    self.status.set(value)
                elif kind=="score":
                    self.score_line.configure(text=value)
                elif kind=="rematch":
                    self.finished=True
                    self.controls()
                    self.status.set(value+" · ¿Otro FT?")
                elif kind=="restart":
                    self.finished=False
                    self.controls()
                    self.score_line.configure(text=value)
                    self.status.set("Iniciando la revancha…")
                elif kind=="code":
                    self.code.set(value)
                    self.controls()
                    self.status.set("Compartí el código con el otro jugador.")
                elif kind in ("status","playing"):
                    self.status.set(value)
                elif kind=="adapters" and value[0]==self.refresh_generation:
                    self.adapters=value[1]
                    self.render_mode()
                elif kind=="adapters_error" and value==self.refresh_generation and self.mode()=="directa":
                    self.status.set("No se pudieron leer las interfaces de Windows.")
        except Empty:
            pass
        self.root.after(70,self.tick)

def main():
    root=tk.Tk()
    validating="--check-ui" in sys.argv
    if validating:
        root.withdraw()
    ui=Launcher(root,validating)
    if validating:
        assert ui.can_configure() and ui.mode()=="radmin"
        assert ui.manual_toggle.cget("text")=="P2P" and ui.radmin_button.cget("text")=="Redes y Radmin"
        ui.manual_toggle.invoke()
        assert not ui.can_configure() and ui.manual_panel.winfo_manager()=="grid"
        assert not ui.radmin_button.winfo_manager() and not ui.network_options.winfo_manager()
        assert ui.network_options.instate(["disabled"]) and ui.radmin_button.instate(["disabled"])
        assert not hasattr(ui,"network_box") and ui.join.instate(["disabled"])
        ui.host.invoke()
        dialog=ui.dialog
        assert list(dialog.route_buttons)==["directa","radmin"]
        dialog.route_buttons["directa"].invoke()
        dialog.team_buttons[2].invoke()
        assert dialog.rules().packet()==[2,5,True]
        dialog.close()
        ui.back.invoke()
        assert ui.at_home() and not ui.manual_panel.winfo_manager()
        assert ui.radmin_button.winfo_manager()=="grid" and ui.network_options.winfo_manager()=="grid"
        root.destroy()
        print("UI validada",flush=True)
    else:
        root.mainloop()

if __name__=="__main__":
    main()
