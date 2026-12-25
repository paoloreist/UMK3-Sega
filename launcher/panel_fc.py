"""Fightcade launcher panel. Only an explicit click starts a client or opens a link."""
import threading
import tkinter as tk
from tkinter import ttk
import webbrowser
import json
import cliente_port as native
import time


class FightcadePanel:
    def __init__(self, launcher):
        self.app = launcher
        # Freeze the global preference for this visit to the panel.
        self.settings=launcher.network_options.current()
        self.win = top = tk.Toplevel(launcher.root)
        top.title("UMK3 Port Nativo | Fightcade 2")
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
        ttk.Label(box,text="Los dos deben abrir el port y entrar al mismo canal.\n1 vs 1   ·   Fluidez activada   ·   Casual o ranked",justify="left").grid(
            row=3,column=0,sticky="w",pady=(8,8))
        self.status = tk.StringVar()
        ttk.Label(box, textvariable=self.status, wraplength=530, justify="left").grid(
            row=6, column=0, sticky="w", pady=(0,10))
        self.back=ttk.Button(box,text="Volver al menú",command=top.destroy)
        self.back.grid(row=9,column=0,sticky="e",pady=(10,0))
        self.busy = False
    def work(self, function, done):
        if self.busy:
            return
        self.busy = True
        for btn in (self.primary,self.back):
            btn.configure(state="disabled")
        result = []
        def task():
            try:
                result.append((True,function()))
            except Exception as exc:
                result.append((False, "No se encontró el cliente del port." if isinstance(exc, FileNotFoundError) else str(exc)))
        def poll():
            if not result:
                self.win.after(80,poll)
                return
            self.busy = False
            for btn in (self.primary,self.back):
                btn.configure(state="normal")
            success, data = result[0]
            if success:
                done(data)
            else:
                self.status.set(data)
        threading.Thread(target=task, daemon=True).start()
        self.win.after(80,poll)

    def open_native(self):
        if self.busy:
            return
        # The bundled client reads its own file. Only mirror on explicit launch.
        try:
            try:
                current=(native.load_delay(),native.load_history())
            except ValueError:
                current=None
            if current!=self.settings:
                native.store_delay(*self.settings)
        except (OSError,ValueError) as error:
            self.status.set(str(error))
            return
        self.status.set("Verificando el cliente del port…")
        self.watch_since=time.time_ns()
        self.work(native.start,self.monitor)

    def monitor(self,proc):
        self.status.set("En md_umk3u, Test Game abre el port local. Para jugar en red aceptá el desafío.")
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
                    info=json.loads(path.read_bytes())
                    self.watch_since=stamp
                    if info.get("stage")=="finished":
                        self.status.set("Partida terminada.")
                    elif info.get("stage") in ("connecting","playing","error"):
                        self.status.set(info["message"][:220])
            except (ValueError,OSError,KeyError):
                pass
            self.win.after(1000,tick)
        tick()

