"""Server browser, lobby and in-room chats embedded in the Kaillera tab."""
import json
import queue
import threading
import tkinter as tk
from tkinter import ttk


DEFAULT_ENDPOINTS = {
    'Chile x Kaillera · 216.73.159.45:27888': '216.73.159.45:27888',
    'São Paulo · 147.15.40.184:27888': '147.15.40.184:27888',
    'Vinhedo · 167.126.45.82:27888': '167.126.45.82:27888',
}


def ping_text(value):
    return '—' if value is None else f'{value} ms'


class View:
    def __init__(self, app, parent, actions_parent):
        self.app = app
        self.frame = parent
        self.connected = False
        self.connecting = False
        self.reconnect_address = None
        self.loading = False
        self.state = {}
        self.current = None
        self.endpoints = dict(DEFAULT_ENDPOINTS)
        self.directory_result = queue.SimpleQueue()
        self.server_rows = {}
        self.server_ping = None
        self.address = tk.StringVar(parent, self.last_server())
        self.room_label = tk.StringVar(parent, 'Elegí un servidor o escribí su IP y puerto.')
        self.server_details = tk.StringVar(parent)
        self.server_website = tk.StringVar(parent)
        self.directory_status = tk.StringVar(parent)
        self.server_message = tk.StringVar(parent)
        self.room_message = tk.StringVar(parent)

        toolbar = ttk.Frame(parent)
        toolbar.pack(fill='x')
        toolbar.columnconfigure(1, weight=1)
        ttk.Label(toolbar, text='Servidor').grid(row=0, column=0, padx=(0, 6))
        self.address_entry = ttk.Combobox(toolbar, textvariable=self.address,
                                          values=tuple(self.endpoints), width=16)
        self.address_entry.grid(row=0, column=1, sticky='ew')
        self.address_entry.bind('<<ComboboxSelected>>', lambda _: self.show_server())
        self.address_entry.bind('<FocusOut>', lambda _: self.show_server())
        self.address_entry.bind('<Return>', lambda _: self.connect.invoke())
        self.connect = ttk.Button(toolbar, text='Conectar', style='Accent.TButton',
                                  command=lambda: app.action(self.connection_action))
        self.connect.grid(row=0, column=2, padx=(6, 0))
        self.directory_button = ttk.Button(toolbar, text='Ver servidores',
                                           command=self.toggle_directory)
        self.directory_button.grid(row=0, column=3, padx=(6, 0))

        details = ttk.Frame(parent)
        details.pack(fill='x', pady=(4, 2))
        details.columnconfigure(0, weight=1)
        label = ttk.Label(details, textvariable=self.server_details, justify='left', wraplength=410)
        label.grid(row=0, column=0, sticky='ew')
        label.bind('<Configure>', lambda e: self.wrap_details(label, e.width))
        self.copy_website = ttk.Button(details, text='Copiar sitio web', command=self.copy_site)
        self.copy_website.grid(row=0, column=1, sticky='ne', padx=(6, 0))

        self.body = ttk.Frame(parent)
        self.body.pack(fill='both', expand=True)
        self.body.columnconfigure(0, weight=1)
        self.body.rowconfigure(0, weight=1)
        self.build_directory()
        self.build_lobby()
        self.build_radmin(parent)
        self.show_server()
        self.fill_directory()
        self.show_directory(True)
        self.actions()

    def wrap_details(self, label, width):
        width = max(160, width - 2)
        if width != getattr(self, '_wrap_width', None):
            self._wrap_width = width
            label.configure(wraplength=width)

    def build_directory(self):
        self.directory = ttk.LabelFrame(self.body, text='Directorio de servidores', padding=5)
        self.directory.grid(row=0, column=0, sticky='nsew')
        bar = ttk.Frame(self.directory)
        bar.pack(fill='x', pady=(0, 4))
        self.refresh_servers = ttk.Button(bar, text='Actualizar lista', command=self.load_servers)
        self.refresh_servers.pack(side='left')
        ttk.Label(bar, textvariable=self.directory_status, wraplength=340).pack(side='left', padx=8)

        columns = (('name','Servidor',165), ('location','Ubicación',110), ('address','IP y puerto',145),
                   ('ping','Ping',65), ('users','Usuarios',75), ('games','Partidas',75),
                   ('version','Versión',90), ('website','Sitio web',220))
        self.directory_list = self.table(self.directory, columns, height=5, stretch=False)
        self.directory_list.bind('<<TreeviewSelect>>', self.pick_server)
        self.directory_list.bind('<Double-1>', self.connect_selection)
        self.directory_list.bind('<Return>', self.connect_selection)

    def build_lobby(self):
        self.lobby = ttk.Frame(self.body)
        self.lobby.grid(row=0, column=0, sticky='nsew')
        self.lobby.columnconfigure(0, weight=5, uniform='lobby')
        self.lobby.columnconfigure(1, weight=6, uniform='lobby')
        self.lobby.rowconfigure(1, weight=1)
        ttk.Label(self.lobby, textvariable=self.room_label, wraplength=480).grid(
            row=0, column=0, columnspan=2, sticky='w', pady=(1, 4))
        self.compact_tables = False
        self.compact_list = 'games'
        self.switch_list = ttk.Button(self.lobby, text='Ver jugadores', command=self.toggle_compact_list)
        self.switch_list.grid(row=0, column=1, sticky='e')
        self.switch_list.grid_remove()
        lists = self.lists = ttk.Frame(self.lobby)
        lists.grid(row=1, column=0, sticky='nsew', padx=(0, 4))
        lists.columnconfigure(0, weight=1)
        lists.rowconfigure(0, weight=3)
        lists.rowconfigure(2, weight=2)
        game_box = self.game_box = ttk.LabelFrame(lists, text='Partidas', padding=4)
        game_box.grid(row=0, column=0, sticky='nsew')
        self.games = self.table(game_box, (('host','Anfitrión',93),('mode','Modo',66),
                                ('players','Jugadores',74),('status','Estado',90)), height=3)
        self.games.bind('<<TreeviewSelect>>', lambda _: self.actions())
        self.games.bind('<Double-1>', lambda _: self.join_button.invoke())
        self.games.bind('<Return>', lambda _: self.join_button.invoke())
        bar = ttk.Frame(lists)
        bar.grid(row=1, column=0, sticky='ew', pady=4)
        for col in (0, 1):
            bar.columnconfigure(col, weight=1, uniform='roomactions')
        self.create_p2p = ttk.Button(bar, text='Crear sala P2P',
            command=lambda: self.app.action(lambda: self.command('create', mode='p2p')))
        self.create_server = ttk.Button(bar, text='Crear sala por servidor',
            command=lambda: self.app.action(lambda: self.command('create', mode='kaillera')))
        self.join_button = ttk.Button(bar, text='Unirse a la partida', style='Accent.TButton',
                                      command=lambda: self.app.action(self.join))
        self.start_button = ttk.Button(bar, text='Iniciar partida', style='Accent.TButton',
                                       command=lambda: self.app.action(lambda: self.command('start')))
        self.leave_button = ttk.Button(bar, text='Salir de la partida',
                                       command=lambda: self.app.action(lambda: self.command('leave')))
        self.saved_button = ttk.Button(bar, text='Retomar guardada…', command=self.app.open_paused)
        for widget, row, col in ((self.create_p2p,0,0), (self.create_server,0,1),
                (self.join_button,1,0), (self.start_button,1,0), (self.leave_button,0,0),
                (self.saved_button,1,1)):
            widget.grid(row=row, column=col, sticky='ew', padx=2, pady=1)

        self.roster = ttk.LabelFrame(lists, text='Jugadores del servidor', padding=4)
        self.roster.grid(row=2, column=0, sticky='nsew')
        self.people = self.table(self.roster, (('name','Jugador',120), ('ping','Ping',65)), height=3)
        self.chats = ttk.Frame(self.lobby)
        self.chats.grid(row=1, column=1, sticky='nsew', padx=(4, 0))
        self.chats.columnconfigure(0, weight=1)
        self.chats.rowconfigure(0, weight=1)
        self.server_box, self.server_chat = self.chat_box(False)
        self.room_box, self.room_chat = self.chat_box(True)
        lists.bind('<Configure>', self.resize_lists)

    def resize_lists(self, event):
        compact = event.height < 340
        if self.compact_tables != compact:
            self.compact_tables = compact
            self.arrange_lists()

    def toggle_compact_list(self):
        self.compact_list = 'people' if self.compact_list == 'games' else 'games'
        self.arrange_lists()

    def arrange_lists(self):
        if self.compact_tables:
            self.switch_list.grid()
        else:
            self.switch_list.grid_remove()
        for name, widget, row, weight in (('games', self.game_box, 0, 3), ('people', self.roster, 2, 2)):
            visible = not self.compact_tables or self.compact_list == name
            self.lists.rowconfigure(row, weight=weight if visible else 0)
            if visible:
                widget.grid()
            else:
                widget.grid_remove()
        self.switch_list.configure(text='Ver partidas' if self.compact_list == 'people' else 'Ver jugadores')

    @staticmethod
    def table(parent, columns, height, stretch=True):
        frame = ttk.Frame(parent)
        frame.pack(fill='both', expand=True)
        frame.columnconfigure(0, weight=1)
        frame.rowconfigure(0, weight=1)
        tree = ttk.Treeview(frame, columns=[c[0] for c in columns], height=height,
                            show='headings', selectmode='browse')
        tree.grid(row=0, column=0, sticky='nsew')
        for key, title, width in columns:
            tree.heading(key, text=title)
            tree.column(key, width=width, minwidth=max(55, width - 16), stretch=stretch)
        vertical = ttk.Scrollbar(frame, orient='vertical', command=tree.yview)
        horizontal = ttk.Scrollbar(frame, orient='horizontal', command=tree.xview)
        vertical.grid(row=0, column=1, sticky='ns')
        horizontal.grid(row=1, column=0, sticky='ew')
        def horizontal_range(first, last):
            horizontal.set(first, last)
            if float(first) <= 0.0 and float(last) >= 1.0:
                horizontal.grid_remove()
            elif not horizontal.winfo_manager():
                horizontal.grid()
        tree.configure(xscrollcommand=horizontal_range, yscrollcommand=vertical.set)
        return tree

    def chat_box(self, in_game):
        frame = ttk.LabelFrame(self.chats, text='Chat de la partida' if in_game else 'Chat del servidor',
                               padding=4)
        frame.grid(row=int(in_game), column=0, sticky='nsew', pady=(4 if in_game else 0, 0))
        frame.columnconfigure(0, weight=1)
        frame.rowconfigure(0, weight=1)
        log = tk.Text(frame, wrap='word', height=2, width=15, state='disabled',
                      font=('Segoe UI', 10), relief='flat', padx=5, pady=3,
                      background='#fffcf6', foreground='#162b43', takefocus=True)
        log.grid(row=0, column=0, sticky='nsew')
        scroll = ttk.Scrollbar(frame, orient='vertical', command=log.yview)
        scroll.grid(row=0, column=1, sticky='ns')
        log.configure(yscrollcommand=scroll.set)
        compose = ttk.Frame(frame)
        compose.grid(row=1, column=0, columnspan=2, sticky='ew', pady=(3, 0))
        compose.columnconfigure(0, weight=1)
        draft = self.room_message if in_game else self.server_message
        entry = ttk.Entry(compose, textvariable=draft, width=8)
        entry.grid(row=0, column=0, sticky='ew')
        send = ttk.Button(compose, text='Enviar', width=7,
                          command=lambda: self.app.action(lambda: self.send(in_game)))
        send.grid(row=0, column=1, padx=(4, 0))
        entry.bind('<Return>', lambda _: send.invoke())
        return frame, log

    @property
    def chat(self):
        """Visible context for older readers of the integrated view."""
        return self.room_chat if self.state.get('game_id') is not None else self.server_chat

    def build_radmin(self, parent):
        self.radmin_controls = ttk.LabelFrame(parent, text='Red Radmin de la partida', padding=5)
        self.radmin_network = tk.StringVar(parent)
        self.radmin_private = tk.StringVar(parent)
        self.radmin_controls.columnconfigure(1, weight=1)
        ttk.Label(self.radmin_controls, text='Red guardada').grid(row=0, column=0, sticky='w')
        self.radmin_names = ttk.Combobox(self.radmin_controls, state='readonly',
                    textvariable=self.radmin_network, width=12)
        self.radmin_names.grid(row=0, column=1, sticky='ew', padx=6)
        self.radmin_connect = ttk.Button(self.radmin_controls, text='Conectar a la red',
                    command=lambda: self.app.action(self.join_radmin_here))
        self.radmin_connect.grid(row=0, column=2, sticky='ew')
        ttk.Label(self.radmin_controls, text='Invitación privada').grid(row=1, column=0, sticky='w')
        self.radmin_code = ttk.Entry(self.radmin_controls, textvariable=self.radmin_private,
                                     show='•', width=12)
        self.radmin_code.grid(row=1, column=1, sticky='ew', padx=6, pady=(3, 0))
        self.radmin_paste = ttk.Button(self.radmin_controls, text='Usar invitación',
                    command=lambda: self.app.action(lambda: self.join_radmin_here(private=True)))
        self.radmin_paste.grid(row=1, column=2, sticky='ew', pady=(3, 0))
        self.radmin_host = ttk.Frame(parent)
        ttk.Button(self.radmin_host, text='Copiar invitación privada de Radmin',
             command=lambda: self.app.action(self.app.kaillera_panel.copy_private_radmin)).pack(side='left')
        self.restore_controls = ttk.Frame(parent)
        ttk.Button(self.restore_controls, text='Aceptar retomar', style='Accent.TButton',
             command=lambda: self.app.action(lambda: self.app.kaillera_panel.confirm_restore(True))).pack(side='left')
        ttk.Button(self.restore_controls, text='Prefiero partida nueva',
             command=lambda: self.app.action(lambda: self.app.kaillera_panel.confirm_restore(False))).pack(side='left', padx=6)

    def connection_action(self):
        if self.connected or self.connecting:
            self.app.close_kaillera()
        else:
            self.app.open_kaillera()

    def show_directory(self, visible):
        if visible:
            self.lobby.grid_remove()
            self.directory.grid()
        else:
            self.directory.grid_remove()
            self.lobby.grid()
        self.directory_button.configure(text='Volver a la sala' if visible else 'Ver servidores')
        if self.connected:
            self.directory_button.grid()
        else:
            self.directory_button.grid_remove()

    def toggle_directory(self):
        self.show_directory(not self.directory.winfo_manager())

    def last_server(self):
        try:
            ip, port = json.loads((self.app.home / 'local/nat_server.json').read_text())['server']
            return f'{ip}:{port}'
        except (OSError, ValueError, KeyError, TypeError):
            return next(iter(DEFAULT_ENDPOINTS))

    def selected_address(self):
        label = self.address.get().strip()
        return self.endpoints.get(label, label)

    def pick_server(self, event=None):
        selected = self.directory_list.selection()
        if selected and not self.connected and not self.connecting:
            address = selected[0]
            name = next((name for name, endpoint in self.endpoints.items() if endpoint == address), address)
            self.address.set(name)
            self.show_server()

    def connect_selection(self, event):
        if not self.connected and not self.connecting and self.directory_list.selection():
            self.pick_server()
            self.connect.invoke()
        return 'break'

    def show_server(self, ping=None):
        address = self.selected_address()
        if self.reconnect_address is not None and address != self.reconnect_address:
            self.reconnect_address = None
            if not self.connected and not self.connecting:
                self.connect.configure(text='Conectar')
                self.directory_status.set('')
        if ping is not None:
            self.server_ping = ping
        elif not self.connected:
            self.server_ping = None
        row = self.server_rows.get(address, {})
        name = row.get('name') or next((label.split(' · ')[0] for label, endpoint in self.endpoints.items()
                                        if endpoint == address), '')
        delay = self.server_ping if self.server_ping is not None else row.get('ping')
        site = row.get('website') or '—'
        self.server_website.set(site)
        self.copy_website.configure(state='disabled' if site == '—' else 'normal')
        endpoint = f'{name} · {address}' if name and name != address else address
        self.server_details.set(
            f"{endpoint or 'Sin servidor'}   ·   Ping {ping_text(delay)}   ·   Ubicación {row.get('location', '—')}\n"
            f"Usuarios {row.get('users', '—')}   ·   Partidas {row.get('games', '—')}   ·   "
            f"Versión {row.get('version', '—')}   ·   Sitio web {site}")

    def copy_site(self):
        site = self.server_website.get()
        if site and site != '—':
            self.frame.clipboard_clear()
            self.frame.clipboard_append(site)

    def fill_directory(self):
        items = self.directory_list.get_children()
        if items:
            self.directory_list.delete(*items)
        rows = {address: {'name': name.split(' · ')[0]} for name, address in DEFAULT_ENDPOINTS.items()}
        rows.update(self.server_rows)
        for address, row in sorted(rows.items(), key=lambda item: (
            item[1].get('ping') is None, item[1].get('ping') or 0, item[1]['name'].casefold())):
            self.directory_list.insert('', 'end', iid=address, values=(
                row['name'], row.get('location', '—'), address, ping_text(row.get('ping')),
                row.get('users', '—'), row.get('games', '—'), row.get('version', '—'),
                row.get('website', '—')))
        address = self.selected_address()
        if address and self.directory_list.exists(address):
            self.directory_list.selection_set(address)
            self.directory_list.see(address)

    def load_servers(self):
        if self.loading:
            return
        self.loading = True
        self.refresh_servers.configure(state='disabled')
        self.directory_status.set('Actualizando servidores y ping…')

        def worker():
            from concurrent.futures import ThreadPoolExecutor
            from kaillera_directory import fetch, ping
            try:
                listed = fetch()
                with ThreadPoolExecutor(max_workers=16) as probes:
                    for address, delay in zip(listed, probes.map(ping, listed)):
                        listed[address]['ping'] = delay
                self.directory_result.put(listed)
            except (OSError, ValueError):
                self.directory_result.put(None)

        threading.Thread(target=worker, daemon=True).start()
        self.frame.after(80, self.poll_directory)

    def poll_directory(self):
        try:
            listed = self.directory_result.get_nowait()
        except queue.Empty:
            self.frame.after(80, self.poll_directory)
            return
        self.loading = False
        self.refresh_servers.configure(state='normal')
        if listed is None:
            self.directory_status.set('Directorio no disponible. Podés escribir IP y puerto.')
            return
        selected = self.selected_address()
        self.server_rows = listed
        self.endpoints = dict(DEFAULT_ENDPOINTS)
        self.endpoints.update({f"{row['name']} · {address}": address for address, row in listed.items()})
        if selected != self.selected_address():
            self.address.set(next((name for name, address in self.endpoints.items()
                                   if address == selected), selected))
        self.address_entry.configure(values=tuple(self.endpoints))
        self.fill_directory()
        self.show_server()
        self.directory_status.set(f'Servidores del directorio: {len(listed)}')

    def command(self, name, **args):
        panel = self.app.kaillera_panel
        if not self.connected or not panel or panel.closed:
            raise ValueError('Conectate al servidor primero.')
        panel.client.command({'cmd': name, **args})

    def join(self):
        selected = self.games.selection()
        if selected and self.state.get('game_id') is None:
            self.command('join', game=int(selected[0]))

    def show_radmin_join(self, choices):
        names = tuple(row['name'] for row in choices)
        self.radmin_names.configure(values=names)
        if self.radmin_network.get() not in names:
            self.radmin_network.set(names[0] if names else '')
        self.radmin_controls.pack(fill='x', before=self.body, pady=(0, 5))
        self.set_radmin_connecting(False)

    def set_radmin_connecting(self, connecting):
        state = 'disabled' if connecting else 'normal'
        self.radmin_connect.configure(state=state)
        self.radmin_paste.configure(state=state)
        self.radmin_code.configure(state=state)
        self.radmin_names.configure(state='disabled' if connecting else 'readonly')

    def join_radmin_here(self, private=False):
        code = self.radmin_private.get().strip() if private else ''
        if private and not code:
            raise ValueError('Pegá la invitación privada del anfitrión.')
        self.app.kaillera_panel.connect_radmin_here(name=self.radmin_network.get(), private_code=code)
        self.radmin_private.set('')

    def show_radmin_host(self):
        self.radmin_host.pack(fill='x', before=self.body, pady=(0, 5))

    def hide_radmin_controls(self):
        self.radmin_controls.pack_forget()
        self.radmin_host.pack_forget()
        self.radmin_private.set('')

    def show_restore_confirmation(self, visible):
        if visible:
            self.restore_controls.pack(fill='x', before=self.body, pady=(0, 5))
        else:
            self.restore_controls.pack_forget()

    def send(self, in_game=False):
        draft = self.room_message if in_game else self.server_message
        text = draft.get().strip()
        if not text:
            return
        if 'GZ21' in text.upper():
            raise ValueError('Pegá la invitación Radmin en Invitación privada, fuera del chat.')
        data = text.encode('cp1252', errors='replace')
        if len(data) > 250 or b'\0' in data:
            raise ValueError('Escribí un mensaje de hasta 250 caracteres.')
        if in_game:
            game = self.state.get('game_id')
            if game is None:
                raise ValueError('Entrá a una partida para usar su chat.')
            self.command('room_chat', game=game, text=text)
        else:
            self.command('lobby_chat', text=text)
        draft.set('')

    def append(self, nick, text, in_game):
        log = self.room_chat if in_game else self.server_chat
        at_end = log.yview()[1] >= 0.999
        log.configure(state='normal')
        log.insert('end', f'{nick}: {text}\n')
        if int(log.index('end-1c').split('.')[0]) > 220:
            log.delete('1.0', '21.0')
        if at_end:
            log.see('end')
        log.configure(state='disabled')

    @staticmethod
    def clear_chat(log, draft):
        draft.set('')
        log.configure(state='normal')
        log.delete('1.0', 'end')
        log.configure(state='disabled')

    def show(self, event):
        from kaillera_room_wire import room_mode
        game_id = event.get('game_id')
        old_id = self.state.get('game_id')
        if old_id is not None and old_id != game_id:
            self.clear_chat(self.room_chat, self.room_message)
        if game_id != old_id:
            self.compact_list = 'people' if game_id is not None else 'games'
            self.arrange_lists()
        self.state = event
        game_name = self.app.kaillera_panel.client.game
        games = []
        for game in event['games']:
            mode = room_mode(game_name, game['name'])
            if mode:
                games.append(dict(game, mode='P2P' if mode == 'p2p' else 'Servidor'))
        old_games = set(self.games.get_children())
        self.current = None
        for game in games:
            item = str(game['id'])
            values = (game['owner'], game['mode'], game['players'],
                      'En juego' if game['status'] else 'Esperando')
            if item in old_games:
                self.games.item(item, values=values)
                old_games.remove(item)
            else:
                self.games.insert('', 'end', iid=item, values=values)
            if game['id'] == game_id:
                self.current = game
        if old_games:
            self.games.delete(*old_games)
        old_people = self.people.get_children()
        if old_people:
            self.people.delete(*old_people)
        for person in event['people']:
            self.people.insert('', 'end', values=(person['name'], ping_text(person.get('ping'))))
        self.roster.configure(text='Jugadores de la partida' if game_id is not None else 'Jugadores del servidor')
        if self.current:
            self.room_label.set(f"Partida de {self.current['owner']} · Conexión {self.current['mode']}")
        else:
            self.room_label.set('En la partida' if game_id is not None else 'En el servidor')
        self.actions()

    def actions(self):
        in_room = self.state.get('game_id') is not None
        host = bool(in_room and self.current and self.current['owner'] == self.state.get('nick'))
        can_start = bool(host and not self.state.get('active') and
                         (self.current.get('current') == 2 or len(self.state.get('people', ())) == 2))
        for button in (self.create_p2p, self.create_server, self.join_button):
            if in_room:
                button.grid_remove()
            else:
                button.grid()
        for button, visible in ((self.start_button, host), (self.leave_button, in_room)):
            if visible:
                button.grid()
            else:
                button.grid_remove()
        self.join_button.configure(state='normal' if self.connected and not in_room and self.games.selection() else 'disabled')
        self.start_button.configure(state='normal' if self.connected and can_start else 'disabled')
        self.leave_button.configure(state='normal' if self.connected and in_room else 'disabled')
        for button in (self.create_p2p, self.create_server):
            button.configure(state='normal' if self.connected and not in_room else 'disabled')
        self.saved_button.configure(state='normal' if self.connected and not self.state.get('active') else 'disabled')
        if in_room:
            self.room_box.grid()
            self.chats.rowconfigure(1, weight=1)
        else:
            self.room_box.grid_remove()
            self.chats.rowconfigure(1, weight=0)

    def set_connecting(self):
        self.connecting = True
        self.reconnect_address = None
        self.connect.configure(text='Cancelar conexión', style='TButton')
        self.address_entry.configure(state='disabled')
        self.directory_status.set('Conectando al servidor…')

    def set_connected(self, connected):
        self.connecting = False
        self.reconnect_address = None
        self.connected = connected
        self.address_entry.configure(state='disabled' if connected else 'normal')
        self.connect.configure(text='Desconectar' if connected else 'Conectar',
                               style='TButton' if connected else 'Accent.TButton')
        self.directory_status.set('')
        if not connected:
            self.state = {}
            self.compact_list = 'games'
            self.arrange_lists()
            self.current = None
            for tree in (self.games, self.people):
                items = tree.get_children()
                if items:
                    tree.delete(*items)
            self.clear_chat(self.room_chat, self.room_message)
            self.clear_chat(self.server_chat, self.server_message)
            self.show_server()
            self.hide_radmin_controls()
            self.show_restore_confirmation(False)
        self.show_directory(not connected)
        self.room_label.set('En el servidor' if connected else 'Elegí un servidor o escribí su IP y puerto.')
        self.actions()

    def offer_reconnect(self, message):
        self.reconnect_address = self.selected_address()
        self.connect.configure(text='Reconectar')
        self.directory_status.set(message)
