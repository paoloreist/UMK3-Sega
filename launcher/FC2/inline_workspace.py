"""In-window navigation shared by the GenZero desktop tools."""
import tkinter as tk
from tkinter import ttk


class _Page(ttk.Frame):
    """Keep navigation fixed while its contents can scroll on small displays."""

    def __init__(self, workspace, title=None):
        super().__init__(workspace)
        self.workspace = workspace
        self.tearing_down = False
        self.last_focus = None
        self.layout_job = None
        self.columnconfigure(0, weight=1)
        self.rowconfigure(1, weight=1)
        if title is not None:
            header = ttk.Frame(self, padding=(12, 8))
            header.grid(row=0, column=0, columnspan=2, sticky="ew")
            header.columnconfigure(1, weight=1)
            self.back_button = ttk.Button(header, text="Volver", command=workspace.back)
            self.back_button.grid(row=0, column=0, sticky="w")
            ttk.Label(header, text=title, font=("Segoe UI", 12, "bold")).grid(
                row=0, column=1, sticky="w", padx=(12, 0)
            )
            self.notice = ttk.Label(header, foreground="#922b21", wraplength=600)
        self.canvas = tk.Canvas(self, highlightthickness=0, borderwidth=0,
                                takefocus=False, background=ttk.Style(self).lookup("TFrame", "background"))
        self.canvas.grid(row=1, column=0, sticky="nsew")
        self.vertical = ttk.Scrollbar(self, orient="vertical", command=self.canvas.yview)
        self.horizontal = ttk.Scrollbar(self, orient="horizontal", command=self.canvas.xview)
        self.canvas.configure(yscrollcommand=self.vertical.set, xscrollcommand=self.horizontal.set)
        # Let Tk propagate requests from changing labels, tables and tabs. A
        # fixed-size canvas window would miss requests that don't resize its child.
        self.surface = ttk.Frame(self.canvas)
        self.surface.columnconfigure(0, weight=1)
        self.surface.rowconfigure(0, weight=1)
        if title is None:
            self.body = ttk.Frame(self.surface)
        else:
            self.body = InlinePanel(self.surface, self, title)
        self.body.grid(row=0, column=0, sticky="nsew")
        self.surface_item = self.canvas.create_window(0, 0, anchor="nw", window=self.surface)
        for widget in (self.canvas, self.surface):
            widget.bind("<Configure>", self.queue_layout, add="+")

    def queue_layout(self, event=None):
        if self.layout_job is None and not self.tearing_down:
            self.layout_job = self.after_idle(self.layout)

    def layout(self):
        self.layout_job = None
        if not self.canvas.winfo_ismapped():
            return
        width, height = self.canvas.winfo_width(), self.canvas.winfo_height()
        # The header, notebook and footer belong to a fixed shell. Tables and
        # tools handle their own overflow; inactive tabs must never move them.
        if self is getattr(self.workspace, "home_page", None):
            self.canvas.itemconfigure(self.surface_item, width=width, height=height)
            self.canvas.configure(scrollregion=(0, 0, width, height))
            return
        wanted_w, wanted_h = self.body.winfo_reqwidth(), self.body.winfo_reqheight()
        if wanted_h > height:
            self.vertical.grid(row=1, column=1, sticky="ns")
        else:
            self.vertical.grid_remove()
        if wanted_w > width:
            self.horizontal.grid(row=2, column=0, sticky="ew")
        else:
            self.horizontal.grid_remove()
        size = max(width, wanted_w), max(height, wanted_h)
        self.surface.columnconfigure(0, minsize=width)
        self.surface.rowconfigure(0, minsize=height)
        self.canvas.configure(scrollregion=(0, 0, *size))

    def contains(self, widget):
        return widget is not None and (widget is self or str(widget).startswith(str(self) + "."))

    def reveal_focus(self, widget):
        if widget is self.body or not str(widget).startswith(str(self.body) + "."):
            return
        for axis in ("x", "y"):
            if axis == "x":
                first = widget.winfo_rootx() - self.body.winfo_rootx()
                last = first + widget.winfo_width()
                extent, viewport = self.body.winfo_width(), self.canvas.winfo_width()
                view, move = self.canvas.xview, self.canvas.xview_moveto
            else:
                first = widget.winfo_rooty() - self.body.winfo_rooty()
                last = first + widget.winfo_height()
                extent, viewport = self.body.winfo_height(), self.canvas.winfo_height()
                view, move = self.canvas.yview, self.canvas.yview_moveto
            if extent <= viewport or last - first > viewport:
                continue
            origin = round(view()[0] * extent)
            if first < origin:
                move(first / extent)
            elif last > origin + viewport:
                move((last - viewport) / extent)

    def destroy(self):
        self.tearing_down = True
        if self.layout_job is not None:
            self.after_cancel(self.layout_job)
        super().destroy()


class InlinePanel(ttk.Frame):
    def __init__(self, parent, page, title):
        super().__init__(parent)
        self.page = page
        self.title_text = title
        self.close_callback = None

    def protocol(self, name, callback):
        if name != "WM_DELETE_WINDOW":
            raise ValueError("Protocolo de panel desconocido: " + name)
        self.close_callback = callback

    def request_close(self):
        (self.close_callback or self.destroy)()

    def lift(self):
        self.page.workspace.show(self)

    def bind_keys(self, callback):
        # Route only this editor's descendants through its key handler, before
        # class bindings can activate a focused button or change a selection.
        self.bind("<KeyPress>", callback)
        pending = list(self.winfo_children())
        while pending:
            child = pending.pop()
            tags = child.bindtags()
            if str(self) not in tags:
                child.bindtags((str(self), *tags))
            pending.extend(child.winfo_children())

    def destroy(self):
        if self.page.tearing_down:
            super().destroy()
            return
        self.page.workspace.remove(self)
        self.page.destroy()


class Workspace(ttk.Frame):
    def __init__(self, root):
        super().__init__(root)
        root.inline_workspace = self
        self.root = root
        self.stack = []
        self.columnconfigure(0, weight=1)
        self.rowconfigure(0, weight=1)
        self.pack(fill="both", expand=True)
        self.home_page = _Page(self)
        self.home = self.home_page.body
        self.home_page.grid(row=0, column=0, sticky="nsew")
        root.bind("<MouseWheel>", self._wheel, add="+")
        root.bind("<Shift-MouseWheel>", self._wheel, add="+")
        root.bind("<FocusIn>", self._focus, add="+")

    @property
    def active(self):
        return self.stack[-1] if self.stack else self.home

    @property
    def active_page(self):
        return self.stack[-1].page if self.stack else self.home_page

    def open(self, title):
        panel = _Page(self, title).body
        self.show(panel)
        return panel

    def _hide_page(self):
        previous = self.active_page
        try:
            focus = self.root.focus_get()
        except (KeyError, tk.TclError):
            focus = None
        if previous.contains(focus):
            previous.last_focus = focus
        self.set_notice("")
        previous.grid_remove()

    def _show_page(self):
        page = self.active_page
        page.grid(row=0, column=0, sticky="nsew")
        page.queue_layout()
        target = page.last_focus
        if target is None or not target.winfo_exists():
            target = getattr(page, "back_button", page.body)
        target.focus_set()

    def show(self, panel):
        if panel is self.active:
            return
        self._hide_page()
        if panel in self.stack:
            self.stack.remove(panel)
        self.stack.append(panel)
        self._show_page()

    def remove(self, panel):
        if panel not in self.stack:
            return
        visible = panel is self.active
        self.stack.remove(panel)
        if visible:
            self._show_page()

    def back(self):
        if self.stack:
            self.stack[-1].request_close()

    def set_notice(self, text):
        if self.stack:
            label = self.active_page.notice
            label.configure(text=text)
            if text:
                label.grid(row=1, column=0, columnspan=2, sticky="w", pady=(6, 0))
            else:
                label.grid_remove()

    def _focus(self, event):
        # Tk creates some children internally (e.g. the combobox popdown).
        if isinstance(event.widget, tk.Misc) and self.active_page.contains(event.widget):
            self.active_page.reveal_focus(event.widget)

    def _wheel(self, event):
        page = self.active_page
        try:
            widget = self.root.winfo_containing(event.x_root, event.y_root)
        except (KeyError, tk.TclError):
            return
        if not page.contains(widget):
            return
        if widget.winfo_class() in ("TCombobox", "Spinbox", "TSpinbox"):
            return
        horizontal = bool(event.state & 1)
        inner_view = getattr(widget, "xview" if horizontal else "yview", None)
        if inner_view and widget is not page.canvas:
            bounds = inner_view()
            if bounds and tuple(bounds) != (0.0, 1.0):
                return
        direction = -1 if event.delta > 0 else 1
        distance = direction * max(1, abs(event.delta) // 120)
        scroll = page.canvas.xview_scroll if horizontal else page.canvas.yview_scroll
        scroll(distance, "units")
        return "break"


def open_panel(parent, title):
    return parent.winfo_toplevel().inline_workspace.open(title)


def _prompt(parent, title, text, mode, initialvalue=""):
    panel = open_panel(parent, title)
    result = None if mode == "text" else False
    form = ttk.Frame(panel, padding=(16, 12))
    form.pack(fill="x")
    ttk.Label(form, text=text, wraplength=600, justify="left").pack(anchor="w")
    entry = None
    if mode == "text":
        entry = ttk.Entry(form, width=48)
        entry.insert(0, initialvalue or "")
        entry.selection_range(0, "end")
        entry.pack(fill="x", pady=(10, 0))
    actions = ttk.Frame(form)
    actions.pack(anchor="w", pady=(12, 0))

    def accept(event=None):
        nonlocal result
        result = entry.get() if entry is not None else True
        panel.destroy()
        return "break"

    if mode in ("confirm", "text"):
        ttk.Button(actions, text="Cancelar", command=panel.destroy).pack(side="left", padx=(0, 8))
    button = ttk.Button(actions, text="Aceptar", command=accept)
    button.pack(side="left")
    if entry is not None:
        entry.bind("<Return>", accept)
        entry.focus_set()
    else:
        (actions.winfo_children()[0] if mode == "confirm" else button).focus_set()
    def cancel(event):
        if event.keysym == "Escape":
            panel.destroy()
            return "break"

    panel.bind_keys(cancel)
    panel.page.back_button.bind("<Escape>", cancel)
    parent.wait_window(panel)
    return result


class messagebox:
    @staticmethod
    def showinfo(title, message, *, parent):
        _prompt(parent, title, message, "info")
        return "ok"

    showerror = showinfo
    showwarning = showinfo

    @staticmethod
    def askyesno(title, message, *, parent):
        return _prompt(parent, title, message, "confirm")


class simpledialog:
    @staticmethod
    def askstring(title, prompt, *, parent, initialvalue=""):
        return _prompt(parent, title, prompt, "text", initialvalue)
