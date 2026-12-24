"""Fightcade launcher, live session controls and saved matches in the main window."""
import json
from pathlib import Path
import subprocess
import time
import tkinter as tk
from tkinter import ttk


class Panel:
    def __init__(self, app):
        self.app = app
        self.active = False
        self.startup_mtime = None
        self.startup_details = {}
        self.next_session_check = 0
        self.note = tk.StringVar(master=app.root)
        self.saved_panel = None

        self.frame = ttk.Frame(app.tabs, padding=(16, 12))
        app.tabs.add(self.frame, text='Fightcade 2')
        self.home_panel = ttk.Frame(self.frame)
        self.home_panel.pack(fill='both', expand=True)
        self.home_panel.columnconfigure(0, weight=1)

        ttk.Label(self.home_panel, text='Desafíos de Fightcade', font=('Segoe UI', 16, 'bold'),
                  foreground='#1a3240').grid(row=0, column=0, sticky='w')
        ttk.Label(self.home_panel, text='Entrá a la sala Ultimate Mortal Kombat 3 (USA) de Sega Genesis. '
                  'Ambos jugadores necesitan este paquete para desafiarse.', wraplength=585,
                  foreground='#45625e').grid(row=1, column=0, sticky='w', pady=(4, 8))
        ttk.Button(self.home_panel, text='Abrir Fightcade con GenZero', style='Accent.TButton',
                   command=self.open).grid(row=2, column=0, sticky='w')

        self.session = ttk.LabelFrame(self.home_panel, text='Partida en curso', padding=(10, 6))
        self.pause_button = ttk.Button(self.session, text='Pausar para retomar', command=self.pause)
        self.pause_button.grid(row=0, column=0, sticky='w', padx=(0, 6))
        self.return_button = ttk.Button(self.session, text='Volver a sesión pausada',
                                       command=lambda: app.action(lambda: app.return_live_match('Fightcade')))
        self.return_button.grid(row=0, column=1, sticky='w', padx=(0, 6))
        ttk.Button(self.session, text='Terminar partida', command=app.stop_current_game).grid(
            row=0, column=2, sticky='w')

        saved_actions = ttk.Frame(self.home_panel)
        saved_actions.grid(row=4, column=0, sticky='ew', pady=(16, 6))
        ttk.Label(saved_actions, text='Peleas guardadas', font=('Segoe UI', 11, 'bold')).pack(side='left')
        self.saved_button = ttk.Button(saved_actions, text='Elegir pelea guardada…', command=self.open_saved)
        self.saved_button.pack(side='left', padx=(12, 0))
        ttk.Label(self.home_panel, text='Si terminó la sesión, elijan el mismo guardado y abran un desafío casual nuevo.',
                  foreground='#45625e', wraplength=585).grid(row=5, column=0, sticky='w')
        ttk.Label(self.home_panel, textvariable=self.note, foreground='#1a3240', wraplength=585).grid(
            row=6, column=0, sticky='w', pady=(6, 0))

        tools = ttk.Frame(self.home_panel)
        tools.grid(row=7, column=0, sticky='ew', pady=(10, 0))
        self.guide_button = ttk.Button(tools, text='Guía de Fightcade', command=self.toggle_guide)
        self.guide_button.pack(side='left')
        ttk.Button(tools, text='Reparar Fightcade', command=self.repair).pack(side='left', padx=(8, 0))
        self.diagnostic_button = ttk.Button(tools, text='Copiar diagnóstico', command=self.copy_diagnostics, state='disabled')
        self.diagnostic_button.pack(side='left', padx=(8, 0))
        self.guide = ttk.Frame(self.frame)
        self.guide.columnconfigure(1, weight=1)
        ttk.Label(self.guide, text='Guía de Fightcade', font=('Segoe UI', 16, 'bold'),
                  foreground='#1a3240').grid(row=0, column=0, columnspan=2, sticky='w', pady=(0, 8))
        for row, (title, detail) in enumerate((
            ('Desafiar', 'Iniciá sesión. Desde la sala podés desafiar a un rival o aceptar su desafío.'),
            ('Jugar solo', 'Test Game prueba el juego. Training abre una partida local. Otros juegos usan sus emuladores originales.'),
            ('Espectar', 'Elegí Espectar sobre una pelea GenZero. El visor usa este paquete y requiere estados GenZero.'),
            ('Ranked', 'Usá UMK3 USA original. Los dos GenZero verifican cada victoria antes de enviar el marcador a Fightcade.'),
            ('Retomar', 'En una sesión viva, ambos vuelven a la pelea pausada. La reanudación por Internet sigue pendiente de prueba.'),
        ), start=1):
            ttk.Label(self.guide, text=title, font=('Segoe UI', 9, 'bold')).grid(
                row=row, column=0, sticky='nw', padx=(0, 12), pady=2)
            ttk.Label(self.guide, text=detail, wraplength=465, foreground='#45625e').grid(
                row=row, column=1, sticky='w', pady=2)
        self.back_button = ttk.Button(self.guide, text='Volver a Fightcade', command=self.toggle_guide)
        self.back_button.grid(row=6, column=0, columnspan=2, sticky='w', pady=(8, 0))

        self.saved = ttk.Frame(self.frame)
        self.saved.bind('<Unmap>', self._restore_home)

    def toggle_guide(self):
        if self.guide.winfo_manager():
            self.guide.pack_forget()
            self.home_panel.pack(fill='both', expand=True)
            self.guide_button.focus_set()
        else:
            self.home_panel.pack_forget()
            self.guide.pack(fill='both', expand=True)
            self.back_button.focus_set()

    def open_saved(self):
        from continuity_ui import Panel as SavedPanel
        if self.saved_panel is None:
            self.saved_panel = SavedPanel(self.app, parent=self.saved)
        else:
            self.saved_panel.refresh()
        self.home_panel.pack_forget()
        self.saved.pack(fill='both', expand=True)
        self.saved_panel.table.focus_set()

    def _restore_home(self, event):
        if event.widget is self.saved and not self.saved.winfo_manager() and self.frame.winfo_exists():
            self.home_panel.pack(fill='both', expand=True)
            self.saved_button.focus_set()

    def open(self):
        here = Path(__file__).resolve().parent
        subprocess.Popen([str(here / 'runtime/pythonw.exe'), str(here / 'fc2_client.py')],
                         cwd=here, creationflags=subprocess.CREATE_NO_WINDOW)

    def pause(self):
        import player_sessions
        if player_sessions.pause(self.app.home):
            self.note.set('Pausando y guardando ambos lados. Si la sesión sigue abierta, ambos pueden volver a la pelea.')
        else:
            self.note.set('No hay una pelea GenZero de Fightcade activa en este paquete.')

    def repair(self):
        from fc2_integrity import repair
        root = self.app.home
        try:
            changed = repair(root, json.loads((root / 'MANIFEST.json').read_text(encoding='utf-8')))
        except (OSError, ValueError, RuntimeError) as error:
            self.note.set('No se pudo reparar Fightcade. Cerrá la copia incluida y reintentá. ' + str(error))
        else:
            self.note.set('Fightcade reparado. Ya podés abrirlo.' if changed else
                          'Los archivos de la integración de Fightcade están correctos.')

    def poll(self):
        now = time.monotonic()
        if now < self.next_session_check:
            return
        self.next_session_check = now + 0.4
        self._show_live_session()
        path = self.app.home / 'fc2_data/STARTUP57.json'
        try:
            mtime = path.stat().st_mtime_ns
            if mtime != self.startup_mtime:
                data = json.loads(path.read_text(encoding='utf-8'))
                message = data['message']
                if data.get('stage') == 'playing' and 'rollback_frames' in data:
                    message += f" Cuadros resimulados: {data['rollback_frames']}."
                self.note.set(message)
                self.startup_details = data
                self.diagnostic_button.configure(state='normal')
                self.startup_mtime = mtime
        except (OSError, ValueError, KeyError):
            pass

    def copy_diagnostics(self):
        status = self.startup_details
        lines = ['GenZero · Fightcade']
        if status.get('gameplay_route'):
            route = 'Red local (LAN)' if status['gameplay_route'] == 'lan' else 'Conexión de Fightcade'
            lines.append(f'Ruta de la pelea: {route}')
        for key, label in (('timestamp_utc', 'Fecha UTC'), ('stage', 'Etapa'),
                           ('elapsed_seconds', 'Segundos'), ('local_player', 'Jugador local'),
                           ('hello_attempts', 'Intentos de confirmación'), ('frames', 'Cuadros jugados'),
                           ('rollback_frames', 'Cuadros resimulados')):
            if key in status:
                lines.append(f'{label}: {status[key]}')
        for key, label in (('fightcade_peer_seen', 'Rival informado por Fightcade'),
                           ('ggpo_ready', 'GGPO conectado'), ('peer_identity_received', 'Identidad recibida'),
                           ('peer_ack_received', 'Rival confirmó nuestra identidad'),
                           ('port_busy', 'Puerto ocupado'), ('udp_listen_error', 'Error de escucha UDP'),
                           ('direct_failed', 'Falló conexión directa')):
            if key in status:
                lines.append(f"{label}: {'Sí' if status[key] else 'No'}")
        self.app.root.clipboard_clear()
        self.app.root.clipboard_append('\n'.join(lines))
        self.app.append('Diagnóstico de Fightcade copiado.')

    def _show_live_session(self):
        import player_sessions
        players = player_sessions.active(self.app.home)
        if not players:
            if self.session.winfo_manager():
                self.session.grid_remove()
            return
        if not self.session.winfo_manager():
            self.session.grid(row=3, column=0, sticky='ew', pady=(14, 0))
        paused = any((directory / marker).exists() for _, directory in players
                     for marker in ('SOFT_STATE48.json', 'PAUSED48.json', 'PAUSE_REQUEST.txt'))
        self.return_button.configure(state='normal' if paused else 'disabled')

    def decorate(self):
        pass

    def close(self):
        pass

    def stop(self):
        pass

    def pid(self):
        return None

    def target(self):
        return None
