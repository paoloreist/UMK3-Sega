"""Server directory and UDP round-trip measurements for the port launcher."""
from concurrent.futures import ThreadPoolExecutor, as_completed
from queue import Empty, Queue
from threading import Event, Thread
import tkinter as tk
from tkinter import ttk

import kaillera_directory as directory


class ServerList:
    def __init__(self, parent, current_address, select_server):
        self.parent = parent
        self.current_address = current_address
        self.select_server = select_server
        self.events = Queue()
        self.stop = Event()
        self.rows = {}
        self.pings = {}
        self.pending = set()
        self.ascending = True

        self.win = tk.Toplevel(parent)
        self.win.title("Servidores Kaillera")
        self.win.transient(parent)
        self.win.minsize(710, 355)
        self.win.protocol("WM_DELETE_WINDOW", self.close)
        self.win.bind("<Escape>", lambda _: self.close())
        panel = ttk.Frame(self.win, padding=16)
        panel.pack(fill="both", expand=True)
        panel.columnconfigure(0, weight=1)
        panel.rowconfigure(0, weight=1)
        self.table = ttk.Treeview(panel, columns=("server","location","players","ping"),
                                  show="headings", selectmode="browse", height=12)
        for col, name, width in (("server","Servidor",285), ("location","Ubicación",150),
                                 ("players","Jugadores",88), ("ping","Ping (ms)",115)):
            fixed = col in ("players","ping")
            self.table.heading(col, text=name)
            self.table.column(col, width=width, minwidth=width if fixed else 110,
                              anchor="e" if fixed else "w", stretch=not fixed)
        self.table.grid(row=0, column=0, columnspan=2, sticky="nsew")
        scroll = ttk.Scrollbar(panel, orient="vertical", command=self.table.yview)
        scroll.grid(row=0, column=2, sticky="ns")
        self.table.configure(yscrollcommand=scroll.set)
        self.table.bind("<<TreeviewSelect>>", lambda _: self.show_selection())
        self.table.bind("<Double-1>", self.choose_row)
        self.table.bind("<Return>", lambda _: self.choose())

        self.address = tk.StringVar()
        ttk.Label(panel, textvariable=self.address).grid(row=1, column=0, columnspan=2, sticky="w", pady=(6,0))
        self.status = tk.StringVar()
        ttk.Label(panel, textvariable=self.status, wraplength=510).grid(row=2, column=0, sticky="w")
        buttons = ttk.Frame(panel)
        buttons.grid(row=2, column=1, columnspan=2, sticky="e", pady=(8,0))
        self.reload = ttk.Button(buttons, text="Actualizar", command=self.refresh)
        self.reload.pack(side="left", padx=(0,8))
        self.use = ttk.Button(buttons, text="Elegir servidor", command=self.choose, state="disabled")
        self.use.pack(side="left")

        self.resort()
        self.win.grab_set()
        self.refresh()
        self.timer = self.win.after(80, self.tick)

    def refresh(self):
        self.reload.configure(state="disabled")
        self.status.set("Cargando servidores públicos…")
        Thread(target=self.scan, daemon=True).start()

    def scan(self):
        try:
            rows = directory.fetch()
        except (ValueError, OSError):
            self.events.put(("error", None))
            return
        if self.stop.is_set():
            return
        self.events.put(("directory", rows))
        pool = ThreadPoolExecutor(max_workers=12)
        try:
            probes = {pool.submit(directory.ping, address): address for address in rows}
            for finished in as_completed(probes):
                if self.stop.is_set():
                    return
                self.events.put(("ping", (probes[finished], finished.result())))
        finally:
            pool.shutdown(wait=False, cancel_futures=True)
        self.events.put(("done", None))

    def tick(self):
        order_changed = False
        while True:
            try:
                kind, value = self.events.get_nowait()
            except Empty:
                break
            if kind == "directory":
                self.populate(value)
                order_changed = True
            elif kind == "ping":
                address, ping = value
                self.pending.discard(address)
                self.pings[address] = ping
                self.table.set(address, "ping", ping if ping is not None else "Sin respuesta")
                order_changed = True
            elif kind == "error":
                self.status.set("No se pudo cargar la lista. Podés actualizar o usar una dirección manual.")
                self.reload.configure(state="normal")
            elif kind == "done":
                self.status.set(f"{len(self.rows)} servidores · {sum(p is not None for p in self.pings.values())} con ping")
                self.reload.configure(state="normal")
        if order_changed:
            if self.pending:
                self.status.set(f"Midiendo ping · {len(self.pings)} de {len(self.rows)}")
            self.resort()
        self.timer = self.win.after(80, self.tick)

    def populate(self, rows):
        old = self.table.selection()
        selected = old[0] if old else self.current_address
        self.table.delete(*self.table.get_children())
        self.rows = rows
        self.pings.clear()
        self.pending = set(rows)
        for address, row in rows.items():
            self.table.insert("", "end", iid=address,
                              values=(row["name"],row["location"],row["users"],"…"))
        if selected in rows:
            self.table.selection_set(selected)
            self.table.see(selected)
        self.show_selection()

    def resort(self):
        def ping_key(address):
            ping = self.pings.get(address)
            return (ping is None, (ping or 0) * (1 if self.ascending else -1),
                    self.rows[address]["name"].casefold(), address)
        for i, address in enumerate(sorted(self.rows, key=ping_key)):
            self.table.move(address, "", i)
        arrow = "↑" if self.ascending else "↓"
        self.table.heading("ping", text=f"Ping (ms) {arrow}", command=self.reverse)

    def reverse(self):
        self.ascending = not self.ascending
        self.resort()

    def show_selection(self):
        selected = self.table.selection()
        self.address.set(selected[0] if selected else "")
        self.use.configure(state="normal" if selected else "disabled")

    def choose_row(self, event):
        address = self.table.identify_row(event.y)
        if address:
            self.table.selection_set(address)
            self.choose()
            return "break"

    def choose(self):
        selected = self.table.selection()
        if selected:
            self.select_server(selected[0])
            self.close()

    def close(self):
        self.stop.set()
        self.win.after_cancel(self.timer)
        self.win.destroy()
        if self.parent.winfo_exists():
            self.parent.grab_set()
