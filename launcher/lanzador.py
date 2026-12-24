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
from tkinter import ttk, filedialog

import conexion as net
from kaillera_link import KAILLERA_MODES, server_address
from vestibulo import Vestibulo

STATE = Path(os.environ["LOCALAPPDATA"]) / "UMK3PortRed"
CONNECTIONS = {"Radmin VPN":"radmin", "Kaillera por servidor":"kaillera",
               "Kaillera como encuentro P2P":"kaillera_p2p", "Red local":"directa"}
MODE_LABEL = {mode:label for label,mode in CONNECTIONS.items()}

def preferences():
    try:
        cfg = json.loads((STATE/"conexion.json").read_text(encoding="utf-8"))
        mode = cfg.get("mode")
        if mode not in MODE_LABEL:
            mode = "radmin" if cfg.get("vpn", True) is True else "directa"
        name = cfg.get("network", net.DEFAULT_NETWORK)
        server = cfg.get("kaillera_server", "")
        return mode, name if isinstance(name,str) else net.DEFAULT_NETWORK, server if isinstance(server,str) else ""
    except (OSError, ValueError, AttributeError, TypeError):
        return "radmin", net.DEFAULT_NETWORK, ""

def remember(mode, name, server):
    STATE.mkdir(parents=True, exist_ok=True)
    target=STATE/"conexion.json"
    tmp=target.with_name(f"conexion-{os.getpid()}.tmp")
    tmp.write_text(json.dumps({"mode":mode, "vpn":mode=="radmin", "network":name,
                               "kaillera_server":server})+"\n",encoding="utf-8")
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


class Launcher:
    def __init__(self, root, validating=False):
        self.root=root
        self.rom=None
        self.cancel=threading.Event()
        self.jobs=Queue()
        self.running=False
        self.validating=validating
        self.adapters=[("Esta PC","127.0.0.1")]
        self.refresh_generation=0
        self.addresses={}
        self.closing=False
        self.lobby=None
        self.fightcade_exe=None
        root.title("UMK3 Port Nativo PC  ·  Beta 1")
        root.iconbitmap(default=str(net.ROOT/"umk3.ico"))
        root.resizable(False,False)
        root.protocol("WM_DELETE_WINDOW",self.close)
        style=ttk.Style(root)
        style.theme_use("clam")
        style.configure("Title.TLabel",font=("Segoe UI",21,"bold"))
        style.configure("TButton",font=("Segoe UI",10),padding=7)
        style.configure("TLabel",font=("Segoe UI",10))
        style.configure("TCheckbutton",font=("Segoe UI",10))
        frame=ttk.Frame(root,padding=(24,20,24,18))
        frame.grid(sticky="nsew")
        frame.columnconfigure(1,weight=1)

        ttk.Label(frame,text="Ultimate Mortal Kombat 3",style="Title.TLabel").grid(row=0,column=0,columnspan=3,sticky="w")
        self.local=ttk.Button(frame,text="Jugar local",command=self.local_game)
        self.local.grid(row=1,column=0,columnspan=2,sticky="ew",padx=(0,7),pady=(10,16))
        self.lobby_button=ttk.Button(frame,text="Vestíbulo Kaillera",command=self.open_lobby)
        self.lobby_button.grid(row=1,column=2,sticky="ew",pady=(10,16))
        self.fightcade_button=ttk.Button(frame,text="Fightcade 2",command=self.open_fc_panel)
        self.fightcade_button.grid(row=2,column=0,columnspan=2,sticky="ew",pady=(0,8),padx=(0,7))
        from ajuste_ui import NetworkButton
        self.network_options=NetworkButton(frame,STATE)
        self.network_options.grid(row=2,column=2,sticky="ew",pady=(0,8))
        home=frame
        self.manual_toggle=ttk.Button(home,text="Conexión por código",command=self.toggle_manual)
        self.manual_toggle.grid(row=3,column=0,columnspan=3,sticky="ew")
        self.manual_panel=ttk.Frame(home)
        self.manual_panel.columnconfigure(1,weight=1)
        self.manual_panel.grid(row=4,column=0,columnspan=3,sticky="ew",pady=(8,0))
        self.manual_panel.grid_remove()
        frame=self.manual_panel
        mode, saved_name, server = ("radmin", net.DEFAULT_NETWORK, "") if validating else preferences()
        self.connection=tk.StringVar(value=MODE_LABEL[mode])
        self.selected_network=tk.StringVar(value=saved_name)
        self.kaillera_server=tk.StringVar(value=server)
        ttk.Label(frame,text="Conexión").grid(row=2,column=0,sticky="w")
        self.connection_box=ttk.Combobox(frame,textvariable=self.connection,values=tuple(CONNECTIONS),state="readonly")
        self.connection_box.grid(row=2,column=1,columnspan=2,sticky="ew",padx=(10,0))
        self.connection_box.bind("<<ComboboxSelected>>",lambda _:self.changed())
        self.kaillera_label=ttk.Label(frame,text="Servidor Kaillera")
        self.kaillera_label.grid(row=3,column=0,sticky="w",pady=(6,9))
        self.kaillera_entry=ttk.Entry(frame,textvariable=self.kaillera_server,width=30)
        self.kaillera_entry.grid(row=3,column=1,columnspan=2,sticky="ew",padx=(10,0),pady=(6,9))

        self.lan_hint=ttk.Label(frame,text="Conexión directa por la red local.")
        self.lan_hint.grid(row=3,column=0,columnspan=3,sticky="w",pady=(6,9))
        self.network_label=ttk.Label(frame,text="Red de Radmin")
        self.network_label.grid(row=3,column=0,sticky="w",pady=(6,9))
        self.network_box=ttk.Combobox(frame,state="readonly",width=26,textvariable=self.selected_network,
                                      values=(net.DEFAULT_NETWORK,))
        self.network_box.grid(row=3,column=1,sticky="ew",padx=(10,6),pady=(6,9))
        self.network_box.bind("<<ComboboxSelected>>",lambda _:self.changed())
        self.network_save=ttk.Button(frame,text="Guardar red…",command=self.edit_network)
        self.network_save.grid(row=3,column=2,sticky="ew",pady=(6,9))
        self.address_label=ttk.Label(frame,text="Dirección local")
        self.address_label.grid(row=4,column=0,sticky="w")
        self.bind_ip=ttk.Combobox(frame,state="readonly",width=26)
        self.bind_ip.grid(row=4,column=1,sticky="ew",padx=(10,6))
        self.refresh=ttk.Button(frame,text="Actualizar",command=self.read_adapters)
        self.refresh.grid(row=4,column=2,sticky="ew")
        ttk.Label(frame,text="Código de sala").grid(row=5,column=0,sticky="w",pady=(14,4))
        self.code=tk.StringVar()
        self.code_box=ttk.Entry(frame,textvariable=self.code,width=30)
        self.code_box.grid(row=5,column=1,sticky="ew",padx=(10,6),pady=(14,4))
        self.clip_button=ttk.Button(frame,text="Pegar",command=self.paste_code)
        self.clip_button.grid(row=5,column=2,sticky="ew",pady=(14,4))
        self.hosting=False

        self.host=ttk.Button(frame,text="Crear sala",command=lambda:self.start(True))
        self.join=ttk.Button(frame,text="Unirse",command=lambda:self.start(False))
        self.stop=ttk.Button(frame,text="Cancelar",command=self.cancel_room,state="disabled")
        for col,button in enumerate((self.host,self.join,self.stop)):
            button.grid(row=6,column=col,sticky="ew",padx=(0 if col==0 else 6,0),pady=(12,10))
        self.status=tk.StringVar()
        ttk.Label(home,textvariable=self.status,wraplength=440).grid(row=5,column=0,columnspan=3,sticky="w")
        if not validating:
            self.reload_networks()
        self.render_mode()
        if not validating:
            self.read_adapters()
            self.root.after(70,self.tick)

    def open_fc_panel(self):
        if self.running:
            return
        if getattr(self, "fc_panel", None) and self.fc_panel.win.winfo_exists():
            self.fc_panel.win.lift()
            return
        from panel_fc import FightcadePanel
        self.fc_panel=FightcadePanel(self)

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
        if self.manual_panel.winfo_manager():
            self.manual_panel.grid_remove()
            self.manual_toggle.configure(text="Conexión por código")
        else:
            self.manual_panel.grid()
            self.manual_toggle.configure(text="Ocultar conexión por código")

    def open_lobby(self):
        if self.running:
            return
        if self.lobby and self.lobby.win.winfo_exists():
            self.lobby.win.lift()
            return
        try:
            rom=self.pick_rom()
            if rom is None:
                return
            networks=self.reload_networks()
        except (ValueError,OSError,RuntimeError) as error:
            self.status.set(str(error))
            return
        def save_server(server):
            self.kaillera_server.set(server)
            self.changed()
        self.lobby=Vestibulo(self.root,rom,STATE,self.kaillera_server.get(),networks,save_server)
        self.lobby.win.grab_set()

    def mode(self):
        return CONNECTIONS[self.connection.get()]

    def changed(self):
        if not self.validating:
            remember(self.mode(),self.selected_network.get(),self.kaillera_server.get())
        self.render_mode()

    def render_mode(self):
        direct=self.mode()=="directa"
        groups = {
            "directa":(self.address_label,self.bind_ip,self.refresh,self.lan_hint),
            "radmin":(self.network_label,self.network_box,self.network_save),
            "kaillera":(self.kaillera_label,self.kaillera_entry),
        }
        visible_mode="kaillera" if self.mode() in KAILLERA_MODES else self.mode()
        for mode, widgets in groups.items():
            for widget in widgets:
                if visible_mode==mode:
                    widget.grid()
                else:
                    widget.grid_remove()
        self.kaillera_entry.configure(state="disabled" if self.running else "normal")
        self.network_box.configure(state="disabled" if self.running else "readonly")
        self.network_save.configure(state="disabled" if self.running else "normal")
        entries=self.adapters if direct else []
        old=self.bind_ip.get()
        self.addresses={f"{name} · {ip}":ip for name,ip in entries}
        self.bind_ip.configure(values=list(self.addresses),state="readonly" if self.addresses and not self.running else "disabled")
        rows=list(self.addresses)
        best=rows[1] if len(rows)>1 else (rows[0] if rows else "")
        self.bind_ip.set(old if old in self.addresses else best)
        self.refresh.configure(state="normal" if direct and not self.running else "disabled")

    def reload_networks(self):
        try:
            names=net.saved_network_names(STATE)
        except (OSError, ValueError) as error:
            names=[net.DEFAULT_NETWORK]
            self.status.set(f"No se pudieron leer las redes guardadas. {error}")
        self.network_box.configure(values=names)
        if self.selected_network.get() not in names:
            self.selected_network.set(net.DEFAULT_NETWORK)
        return names

    def edit_network(self, invited_name=None):
        window=tk.Toplevel(self.root)
        window.title("Guardar red de Radmin")
        window.transient(self.root)
        window.resizable(False,False)
        panel=ttk.Frame(window,padding=18)
        panel.grid()
        current=self.selected_network.get()
        name=tk.StringVar(value=invited_name or (current if current!=net.DEFAULT_NETWORK else ""))
        password=tk.StringVar()
        status=tk.StringVar()
        ttk.Label(panel,text="Nombre de red").grid(row=0,column=0,sticky="w")
        name_entry=ttk.Entry(panel,textvariable=name,width=30,state="readonly" if invited_name else "normal")
        name_entry.grid(row=0,column=1,sticky="ew",padx=(10,0))
        ttk.Label(panel,text="Contraseña").grid(row=1,column=0,sticky="w",pady=(8,0))
        password_entry=ttk.Entry(panel,textvariable=password,show="*",width=30)
        password_entry.grid(row=1,column=1,sticky="ew",padx=(10,0),pady=(8,0))
        ttk.Label(panel,textvariable=status,wraplength=345).grid(row=2,column=0,columnspan=2,sticky="w")

        def save():
            try:
                saved=net.save_network(STATE,name.get(),password.get())
            except (OSError, ValueError, RuntimeError) as error:
                status.set(str(error))
                return
            password.set("")
            self.selected_network.set(saved)
            self.reload_networks()
            self.changed()
            self.status.set("Red guardada.")
            window.destroy()
            if invited_name:
                self.root.after_idle(lambda:self.start(False))

        ttk.Button(panel,text="Cancelar",command=window.destroy).grid(row=3,column=0,sticky="ew",pady=(10,0))
        ttk.Button(panel,text="Guardar",command=save).grid(row=3,column=1,sticky="ew",padx=(10,0),pady=(10,0))
        window.bind("<Return>",lambda _:save())
        window.bind("<Escape>",lambda _:window.destroy())
        window.grab_set()
        (password_entry if name.get() else name_entry).focus_set()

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
        if self.running:return
        try:
            value=self.root.clipboard_get().strip()
            invite=net.room_code(value)
        except (tk.TclError,ValueError,TypeError):
            self.status.set("Copiá el código completo que empieza con UMK3- y volvé a pegarlo.")
            return
        self.connection.set(MODE_LABEL[invite["via"]])
        self.changed()
        self.code.set(value)
        self.status.set("Código pegado. Tocá Unirse.")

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

    def start(self, host):
        if self.running:
            return
        try:
            mode=self.mode()
            invite=None if host else net.room_code(self.code.get())
            if invite and invite["via"] in KAILLERA_MODES:
                self.connection.set(MODE_LABEL[invite["via"]])
                self.kaillera_server.set(f'{invite["ip"]}:{invite["port"]}')
                self.changed()
                mode=self.mode()
            if invite and mode!=invite["via"]:
                raise ValueError("Elegí el mismo tipo de conexión que usa el código de sala.")
            server=self.kaillera_server.get()
            if host and mode in KAILLERA_MODES:
                server=server_address(server)
                self.kaillera_server.set(server)
                self.changed()
            network_name=self.selected_network.get()
            if invite and mode=="radmin":
                network_name=invite.get("name",net.DEFAULT_NETWORK)
                if network_name not in self.reload_networks():
                    self.edit_network(network_name)
                    return
                self.selected_network.set(network_name)
                self.changed()
            address=self.addresses.get(self.bind_ip.get())
            if not address and mode=="directa":
                raise ValueError("Elegí una dirección de red local.")
            rom=self.pick_rom()
            if rom is None:
                return
        except (ValueError,OSError) as error:
            self.status.set(str(error))
            return
        self.hosting=host
        if host:
            self.code.set("")
        self.running=True
        self.cancel.clear()
        self.controls()
        self.status.set("Preparando la sala…" if host else "Conectando con el anfitrión…")
        def work():
            try:
                net.play(host,mode,address,invite,rom,STATE,lambda t,v:self.jobs.put((t,v)),
                         self.cancel,network_name=network_name,kaillera_server=server)
            except (OSError, ValueError, RuntimeError) as error:
                self.jobs.put(("status","Conexión cancelada." if self.cancel.is_set() else str(error)))
            else:
                self.jobs.put(("status","Partida terminada." if not self.cancel.is_set() else "Conexión cancelada."))
            finally:
                self.jobs.put(("done",None))
        threading.Thread(target=work,daemon=True).start()

    def controls(self):
        self.code_box.configure(state="readonly" if self.running else "normal")
        if self.running and self.hosting:
            self.clip_button.configure(text="Copiar",command=self.copy,state="normal" if self.code.get() else "disabled")
        else:
            self.clip_button.configure(text="Pegar",command=self.paste_code,state="disabled" if self.running else "normal")
        for widget in (self.local,self.host,self.join,self.fightcade_button,self.network_options):
            widget.configure(state="disabled" if self.running else "normal")
        self.connection_box.configure(state="disabled" if self.running else "readonly")
        self.stop.configure(state="normal" if self.running else "disabled")
        self.render_mode()

    def cancel_room(self):
        self.cancel.set()
        self.status.set("Cerrando la partida…")

    def close(self):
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
                    if self.hosting:self.code.set("")
                    if self.closing:
                        self.root.destroy()
                        return
                    self.controls()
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
        assert ui.mode()=="radmin" and ui.selected_network.get()==net.DEFAULT_NETWORK
        assert ui.network_box.winfo_manager()=="grid" and not ui.bind_ip.winfo_manager()
        ui.connection.set(MODE_LABEL["directa"])
        ui.changed()
        assert ui.mode()=="directa" and ui.bind_ip.winfo_manager()=="grid" and not ui.network_box.winfo_manager()
        assert ui.addresses.get(ui.bind_ip.get())=="127.0.0.1"
        ui.connection.set(MODE_LABEL["kaillera"])
        ui.changed()
        assert ui.mode()=="kaillera" and ui.kaillera_entry.winfo_manager()=="grid" and not ui.bind_ip.winfo_manager()
        ui.connection.set(MODE_LABEL["kaillera_p2p"])
        ui.changed()
        assert ui.mode()=="kaillera_p2p" and ui.kaillera_entry.winfo_manager()=="grid" and not ui.bind_ip.winfo_manager()
        ui.connection.set(MODE_LABEL["radmin"])
        ui.changed()
        assert ui.mode()=="radmin" and ui.selected_network.get()==net.DEFAULT_NETWORK
        assert ui.lobby_button.cget("text")=="Vestíbulo Kaillera"
        assert not ui.manual_panel.winfo_manager()
        ui.manual_toggle.invoke()
        assert ui.manual_panel.winfo_manager()=="grid"
        ui.manual_toggle.invoke()
        assert not ui.manual_panel.winfo_manager()
        root.destroy()
        print("UI validada",flush=True)
    else:
        root.mainloop()

if __name__=="__main__":
    main()
