"""Appearance and fixed navigation for the GenZero desktop."""
import tkinter as tk
from tkinter import ttk


NAVY = '#162c3b'
INK = '#1a3240'
PAPER = '#f7f7f2'
LINE = '#c8d2cf'
TEAL = '#11675d'


def configure_window(root):
    width = min(1180, root.winfo_screenwidth() - 40)
    height = min(850, root.winfo_screenheight() - 100)
    root.minsize(min(width, 740), min(height, 540))
    root.geometry(f'{width}x{height}+{max(0, (root.winfo_screenwidth() - width) // 2)}+20')
    root.configure(background=PAPER)
    style = ttk.Style(root)
    style.theme_use('clam')
    style.configure('.', font=('Segoe UI', 10), foreground=INK, background=PAPER)
    style.configure('TLabel', background=PAPER)
    style.configure('TLabelframe', bordercolor=LINE, relief='solid', borderwidth=1)
    style.configure('TLabelframe.Label', foreground=TEAL, font=('Segoe UI', 10, 'bold'))
    style.configure('TButton', background='#fdfdfa', foreground=INK, padding=(10, 4),
                    borderwidth=1, bordercolor='#adbcbb', lightcolor='#fdfdfa', darkcolor='#fdfdfa', focuscolor=TEAL)
    style.map('TButton', background=[('disabled', '#f2f3ef'), ('pressed', '#c6ded7'), ('active', '#e2eee9')],
              foreground=[('disabled', '#69797c')])
    style.configure('Accent.TButton', background=TEAL, foreground='white', bordercolor=TEAL,
                    lightcolor=TEAL, darkcolor=TEAL, font=('Segoe UI', 10, 'bold'))
    style.map('Accent.TButton', background=[('disabled', '#dee6e2'), ('pressed', '#104d47'), ('active', '#147a6b')],
              foreground=[('disabled', '#566967'), ('!disabled', 'white')])
    for name in ('TEntry', 'TCombobox'):
        style.configure(name, fieldbackground='white', bordercolor='#aabbbc', padding=4)
        style.map(name, fieldbackground=[('readonly', 'white'), ('disabled', '#eef1ed')])
    style.configure('TNotebook', background=PAPER, borderwidth=0, tabmargins=(0, 0, 0, 4))
    style.configure('TNotebook.Tab', background='#e0e7e3', foreground=INK, padding=(19, 7),
                    borderwidth=0, font=('Segoe UI', 10, 'bold'))
    style.map('TNotebook.Tab', background=[('selected', TEAL), ('active', '#d2dfda')],
              foreground=[('selected', 'white')])
    style.configure('Treeview', fieldbackground='white', background='white', foreground=INK,
                    bordercolor=LINE, rowheight=29, font=('Segoe UI', 10))
    style.configure('Treeview.Heading', background='#e4ede8', foreground=INK, relief='flat',
                    font=('Segoe UI', 9, 'bold'), padding=(4, 4))
    style.map('Treeview', background=[('selected', '#cce8dc')], foreground=[('selected', '#143e35')])
    style.configure('Header.TFrame', background=NAVY)
    style.configure('Header.TLabel', background=NAVY, foreground='#f6faf7')
    style.configure('Subtle.Header.TLabel', background=NAVY, foreground='#c0dbd3', font=('Segoe UI', 9))
    style.configure('Brand.Header.TLabel', background=NAVY, foreground='white', font=('Segoe UI', 17, 'bold'))
    style.configure('Header.TButton', font=('Segoe UI', 9), padding=(7, 3))
    style.configure('Footer.TButton', font=('Segoe UI', 9), padding=(9, 4))
    root.option_add('*Text.background', 'white')
    root.option_add('*Text.foreground', INK)
    root.option_add('*Text.highlightThickness', 0)
    root.option_add('*Text.relief', 'flat')


def build_header(app, parent):
    hero = ttk.Frame(parent, style='Header.TFrame', padding=(14, 8))
    hero.pack(fill='x')
    hero.columnconfigure(1, weight=1)
    brand = ttk.Frame(hero, style='Header.TFrame')
    brand.grid(row=0, column=0, rowspan=2, sticky='w', padx=(0, 18))
    app.mk_art_header = tk.Label(brand, image=app.mk_thumb, background='black', borderwidth=0)
    app.mk_art_header.pack(side='left', padx=(0, 9))
    ttk.Label(brand, text='GenZero', style='Brand.Header.TLabel').pack(anchor='w')
    ttk.Label(brand, text='Rollback', style='Subtle.Header.TLabel').pack(anchor='w')
    picker = ttk.Frame(hero, style='Header.TFrame')
    picker.grid(row=1, column=1, sticky='ew')
    picker.columnconfigure(0, weight=1)
    ttk.Label(hero, text='Juego', style='Header.TLabel').grid(row=0, column=1, sticky='sw')
    app.game_mode = ttk.Combobox(picker, textvariable=app.values['game_mode'])
    app.mk_games = ttk.Combobox(picker, textvariable=app.values['mk_game'],
                                values=[game['title'] for game in app.catalog.games] + ['Elegir otra ROM…'],
                                state='readonly', width=15)
    app.mk_games.grid(row=0, column=0, sticky='ew')
    app.mk_games.bind('<<ComboboxSelected>>', lambda _: app.action(app.select_library_game))
    app.choose = ttk.Button(picker, text='Cambiar archivo…', command=app.browse_rom, style='Header.TButton')
    app.mode_hint = ttk.Label(hero, style='Subtle.Header.TLabel', width=24, anchor='e')
    app.mode_hint.grid(row=0, column=1, sticky='se')

    network = ttk.Frame(parent, padding=(14, 5))
    network.pack(fill='x')
    network.columnconfigure(3, weight=1)
    ttk.Label(network, text='Tu nick').grid(row=0, column=0, padx=(0, 5))
    app.nick = ttk.Entry(network, textvariable=app.values['nick'], width=13)
    app.nick.grid(row=0, column=1, sticky='w')
    for event in ('<FocusOut>', '<Return>'):
        app.nick.bind(event, lambda _: app.save())
    ttk.Button(network, text='Perfiles e historial', command=app.open_profiles, style='Header.TButton').grid(
        row=0, column=2, padx=(5, 6))
    app.network_light = ttk.Label(network, anchor='e', width=20)
    app.network_light.grid(row=0, column=3, sticky='ew', padx=6)
    ttk.Button(network, text='Mis redes', command=app.open_network_choices, style='Header.TButton').grid(row=0, column=4)
    app.network_toggle = ttk.Button(network, text='Conectar Radmin', command=lambda: app.action(app.toggle_radmin),
                                    style='Header.TButton')
    app.network_toggle.grid(row=0, column=5, padx=(5, 0))
    app.network_notice = tk.StringVar(master=app.root)
    notice = ttk.Label(network, textvariable=app.network_notice, foreground='#86431e', wraplength=660)
    def display_notice(*_):
        if app.network_notice.get():
            notice.grid(row=1, columnspan=6, sticky='ew')
        else:
            notice.grid_remove()
    app.network_notice.trace_add('write', display_notice)


def build_footer(app, parent):
    footer = ttk.Frame(parent, padding=(12, 0, 12, 8))
    footer.pack(side='bottom', fill='x', before=app.tabs)
    ttk.Separator(footer).pack(fill='x', pady=(0, 5))
    bar = ttk.Frame(footer)
    bar.pack(fill='x')
    for text, command, attribute in (
        ('Controles', app.open_controls, 'controls_button'),
        ('Ajustes online', app.show_match_settings, None),
        ('Grabar MP4', lambda: app.action(app.toggle_video), 'video_button'),
        ('Mis videos', lambda: app.action(app.open_videos), None),
        ('Replays', lambda: app.action(app.open_replays), None),
    ):
        button = ttk.Button(bar, text=text, command=command, style='Footer.TButton')
        button.pack(side='left', padx=(0, 4))
        if attribute:
            setattr(app, attribute, button)
    app.options_button = ttk.Button(bar, text='Avanzado', command=app.toggle_advanced, style='Footer.TButton')
    app.options_button.pack(side='right')
    app.summary_bar = ttk.Frame(footer)
    app.summary_bar.columnconfigure(0, weight=1)
    app.summary_line = ttk.Label(app.summary_bar, foreground='#1a3240', wraplength=620)
    app.summary_line.grid(row=0, column=0, sticky='ew', padx=(0, 8))
    ttk.Button(app.summary_bar, text='Copiar diagnóstico de pelea',
               command=app.copy_match_summary).grid(row=0, column=1, sticky='e')
    app.video_status = tk.StringVar(value='MP4 · imagen y sonido del juego')
    ttk.Label(footer, textvariable=app.video_status, foreground='#45625e', anchor='w',
              font=('Segoe UI', 9)).pack(fill='x', pady=(3, 0))
