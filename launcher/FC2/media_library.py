"""Browse this installation's recordings without leaving the launcher."""
from datetime import datetime
from pathlib import Path
import os
import tkinter as tk
from tkinter import ttk, filedialog
from inline_workspace import open_panel


def show(app, videos=False):
    key = 'video_library' if videos else 'replay_library'
    current = getattr(app, key, None)
    if current is not None and current.winfo_exists():
        current.lift()
        current.reload()
        return
    title = 'Mis videos' if videos else 'Replays'
    panel = open_panel(app.root, title)
    setattr(app, key, panel)
    folder = app.home / ('videos' if videos else 'recordings')
    suffix = '.mp4' if videos else '.ggr'
    body = ttk.Frame(panel, padding=12)
    body.pack(fill='both', expand=True)
    info = tk.StringVar(master=panel)
    ttk.Label(body, textvariable=info, wraplength=650).pack(anchor='w', pady=(0, 8))
    table_box = ttk.Frame(body)
    table_box.pack(fill='both', expand=True)
    table = ttk.Treeview(table_box, columns=('name', 'date', 'size'), height=8, show='headings', selectmode='browse')
    for key, label, width in [('name','Archivo',320), ('date','Fecha',145), ('size','Tamaño',90)]:
        table.heading(key, text=label)
        table.column(key, width=width, stretch=key == 'name')
    scroll = ttk.Scrollbar(table_box, command=table.yview)
    scroll.pack(side='right', fill='y')
    table.configure(yscrollcommand=scroll.set)
    table.pack(fill='both', expand=True)
    actions = ttk.Frame(body)
    actions.pack(fill='x', pady=(10, 0))

    def play(path=None):
        if path is None:
            selected = table.selection()
            if not selected:
                return
            path = folder / selected[0]
        try:
            if videos:
                os.startfile(path)
            else:
                app.play_replay(path)
                panel.destroy()
        except (AssertionError, OSError, ValueError) as error:
            info.set(str(error))

    def browse():
        path = filedialog.askopenfilename(parent=panel, title='Elegir replay', initialdir=folder if folder.is_dir() else app.home,
                                          filetypes=[('Replay GenZero', '*.ggr')])
        if path:
            play(Path(path))

    def open_folder():
        folder.mkdir(exist_ok=True)
        os.startfile(folder)

    play_button = ttk.Button(actions, text='Ver video' if videos else 'Reproducir', command=play, style='Accent.TButton')
    play_button.pack(side='left')
    if not videos:
        ttk.Button(actions, text='Elegir otro archivo…', command=browse).pack(side='left', padx=6)
    ttk.Button(actions, text='Abrir carpeta', command=lambda: app.action(open_folder)).pack(side='right')
    def update_selection(*_):
        play_button.state(['!disabled'] if table.selection() else ['disabled'])
    def reload():
        selected = table.selection()
        table.delete(*table.get_children())
        items = []
        for path in folder.glob('*' + suffix):
            try:
                items.append((path.stat(), path))
            except OSError:
                continue
        for stat, path in sorted(items, key=lambda item: item[0].st_mtime, reverse=True):
            date = datetime.fromtimestamp(stat.st_mtime).strftime('%d/%m/%Y %H:%M')
            table.insert('', 'end', iid=path.name, values=(path.name, date, f'{stat.st_size / 1048576:.2f} MB'))
        if selected and table.exists(selected[0]):
            table.selection_set(selected)
        update_selection()
        info.set(('Elegí un video para verlo.' if videos else 'Elegí un replay. Se reproduce con el juego seleccionado arriba.')
                 if items else ('Todavía no hay videos en esta instalación.' if videos else 'Todavía no hay replays en esta instalación.'))
    panel.reload = reload
    ttk.Button(actions, text='Actualizar', command=reload).pack(side='right', padx=6)
    table.bind('<<TreeviewSelect>>', update_selection)
    table.bind('<Double-1>', lambda event: play() if table.identify_row(event.y) else None)
    table.bind('<Return>', lambda _: play())
    reload()
