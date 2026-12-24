"""Persistent native DirectInput assignments, applied by the emulator Lua thread."""
from pathlib import Path
import json,os,re,time

NAMES=['Up','Down','Left','Right','A','B','C','Start','X','Y','Z','Mode']
LABELS=['Arriba','Abajo','Izquierda','Derecha','A','B','C','Start','X','Y','Z','Mode']
DEFAULT=[200,208,203,205,30,45,46,28,31,32,33,54]
MK_ROWS=[(0,'Arriba'),(1,'Abajo'),(2,'Izquierda'),(3,'Derecha'),(4,'Piña baja'),(8,'Piña alta'),(10,'Patada alta'),(6,'Patada baja'),(5,'Bloqueo 1'),(12,'Bloqueo 2'),(9,'Correr 1'),(13,'Correr 2'),(7,'Start'),(11,'Mode')]
MODES=['generic','mk']
PROBE_ACTIONS={
 'generic':('move.up','move.down','move.left','move.right','pad.a','pad.b','pad.c','pad.start','pad.x','pad.y','pad.z','pad.mode'),
 'mk':('move.up','move.down','move.left','move.right','mk.low_punch','mk.block.primary','mk.low_kick','pad.start',
       'mk.high_punch','mk.run.primary','mk.high_kick','pad.mode','mk.block.secondary','mk.run.secondary'),
}
KEYS={'Sin asignar':0,'↑':200,'↓':208,'←':203,'→':205,'Enter':28,'Espacio':57,'Shift derecho':54,'Shift izquierdo':42,'Ctrl izquierdo':29,'Ctrl derecho':157,'Alt izquierdo':56,'Alt derecho':184,'Tab':15,'Retroceso':14,'Insert':210,'Supr':211,'Inicio':199,'Fin':207,'RePág':201,'AvPág':209}
for text,code in [('1234567890',range(2,12)),('QWERTYUIOP',range(16,26)),('ASDFGHJKL',range(30,39)),('ZXCVBNM',range(44,51))]:
 KEYS.update(zip(text,code))
KEYS.update({'-':12,'=':13,'[':26,']':27,';':39,"'":40,'`':41,'\\':43,',':51,'.':52,'/':53})
for i in range(1,9):
 base=0x1000+(i-1)*256
 for j in range(32):KEYS[f'Joystick {i} · botón {j+1}']=base+0x10+j
 for j,label in enumerate(['Eje Y arriba','Eje Y abajo','Eje X izquierda','Eje X derecha','Rotación X −','Rotación X +','Rotación Y −','Rotación Y +','Eje Z − (gatillos)','Eje Z + (gatillos)'],1):KEYS[f'Joystick {i} · {label}']=base+j
 for pov in range(4):
  for j,label in enumerate(['arriba','derecha','abajo','izquierda'],1):KEYS[f'Joystick {i} · cruceta {pov+1} {label}']=base+0x80+pov*16+j

def valid_code(c):
 if type(c)is not int:return False
 if 0<=c<256:return True
 if not 0x1000<=c<0x1800:return False
 n=c&255
 return 1<=n<=10 or 0x10<=n<=0x2f or n&0xc0==0x80 and 1<=n&15<=4

def validate(codes):
 if not isinstance(codes,list)or len(codes)not in [12,14] or not all(valid_code(c)for c in codes):raise ValueError('El perfil debe contener 12 asignaciones o un perfil Mortal Kombat de 14 asignaciones válidas.')
 return list(codes)

def label(code):return next((k for k,v in KEYS.items()if v==code),f'Código nativo {code}')
def from_cfg(path):
 text=Path(path).read_text(errors='replace');found=dict(re.findall(r'^P1\.([A-Za-z]+)=(\d+)\s*$',text,re.M))
 if not all(n in found for n in NAMES):raise ValueError('El archivo no contiene los 12 botones P1 de GenZero.')
 return validate([int(found[n])for n in NAMES])
def patch_cfg(text,codes):
 values=dict(zip(NAMES,validate(codes)))
 return re.sub(r'^P1\.([A-Za-z]+)=.*$',lambda m:'P1.'+m[1]+'='+str(values[m[1]])if m[1]in values else m[0],text,flags=re.M)
def atomic(path,text):
 path=Path(path);path.parent.mkdir(parents=True,exist_ok=True);tmp=path.with_name(path.name+'.tmp');tmp.write_text(text,encoding='utf-8')
 # The native CRT briefly opens readers without FILE_SHARE_DELETE on Windows.
 deadline=time.monotonic()+.5
 while True:
  try:os.replace(tmp,path);break
  except PermissionError:
   if time.monotonic()>=deadline:raise
   time.sleep(.005)
def release(session):atomic(Path(session)/'INPUT_MUTE.txt','released')
def load(root,mode='generic'):
 root=Path(root);p=root/('config/controles_'+mode+'.json')
 if p.exists():
  codes=validate(json.loads(p.read_text(encoding='utf-8'))['codes'])
  return codes[:12]+(codes[12:14]if len(codes)==14 else[0,0])if mode=='mk'else codes[:12]
 original=Path.home()/'Desktop/Gens15MHZero/Gens15MHZero/Gens.cfg'
 try:codes=from_cfg(original)if original.exists()else from_cfg(root/'assets/Gens.cfg')
 except(ValueError,OSError):codes=from_cfg(root/'assets/Gens.cfg')
 return codes+([0,0]if mode=='mk'else[])

def read_profile(cfg,mode=None):
 cfg=Path(cfg);codes=from_cfg(cfg);sidecar=cfg.with_suffix('.profile.json');extra=[]
 if sidecar.exists():
  saved=validate(json.loads(sidecar.read_text(encoding='utf-8'))['codes'])
  if len(saved)==14:extra=saved[12:14]
 if mode=='mk':return codes+(extra or[0,0])
 if mode=='generic':return codes
 return codes+extra

def save(root,codes,mode=None):
 root=Path(root);codes=validate(codes);mode=mode or('mk'if len(codes)==14 else'generic')
 if mode not in MODES:raise ValueError('Modo de controles inválido.')
 if mode=='mk'and len(codes)==12:codes=codes+[0,0]
 if mode=='generic':codes=codes[:12]
 profile={'version':2,'mode':mode,'codes':codes}
 atomic(root/('config/controles_'+mode+'.json'),json.dumps(profile,indent=2))
 cfg=root/('config/Controles_'+mode+'.cfg');atomic(cfg,patch_cfg((root/'assets/Gens.cfg').read_text(),codes[:12]))
 atomic(cfg.with_suffix('.profile.json'),json.dumps(profile,indent=2));return cfg

def request(session,codes,revision=None):
 revision=revision or time.time_ns();codes=validate(codes)
 atomic(Path(session)/'CONTROLS.txt',str(revision)+' '+' '.join(map(str,codes))+'\n');return str(revision)

class Editor:
 def __init__(self,app):
  import tkinter as tk
  from tkinter import ttk,filedialog
  from inline_workspace import open_panel,messagebox
  self.app=app;self.mode=app.control_mode();self.target=app.control_target();self.codes=read_profile(app.values['bindings'].get(),self.mode)if app.values['bindings'].get()and Path(app.values['bindings'].get()).is_file()else load(app.home,self.mode);self.waiting=None;self.ack_after=None;self.reader=None;self.controller_after=None;self.capture_session=None
  self.rows=MK_ROWS if self.mode=='mk'else list(enumerate(LABELS));self.row_labels=dict(self.rows)
  self.action_ids=PROBE_ACTIONS[self.mode]
  self.probe_labels={}
  self.last_actions=None
  self.next_refresh=0
  self.device_slots={}
  self.slot_changed=False
  w=self.window=open_panel(app.root,'Configurar controles')
  self.vars=[tk.StringVar(value=label(c))for c in self.codes];self.message=tk.StringVar()
  f=ttk.Frame(w,padding=14);f.pack(fill='both',expand=True);f.columnconfigure(1,weight=1)
  ttk.Label(f,text='Mortal Kombat · tu mando'if self.mode=='mk'else'Mando local · P1 de GenZero',font=('Segoe UI',11,'bold')).grid(row=0,column=0,columnspan=3,sticky='w',pady=(0,8))
  ttk.Label(f,text='Apretá una tecla o un botón para probar la asignación. En online este mando controla tu jugador, sea P1 o P2.',
            wraplength=590).grid(row=1,column=0,columnspan=4,sticky='w',pady=(0,8))
  self.device_status=tk.StringVar(value='Buscando mandos…')
  devicebar=ttk.Frame(f);devicebar.grid(row=2,column=0,columnspan=4,sticky='ew',pady=(0,6));devicebar.columnconfigure(0,weight=1)
  ttk.Label(devicebar,textvariable=self.device_status,wraplength=520).grid(row=0,column=0,sticky='w')
  ttk.Button(devicebar,text='Buscar mandos',command=self.rescan).grid(row=0,column=1,padx=6)
  self.user32=__import__('ctypes').WinDLL('user32')
  style=ttk.Style(w)
  style.configure('InputIdle.TLabel',foreground='#45625e')
  style.configure('InputPressed.TLabel',foreground='#126335',font=('Segoe UI',9,'bold'))
  options=list(KEYS)
  for row,(i,name)in enumerate(self.rows):
   ttk.Label(f,text=name,width=12).grid(row=row+3,column=0,sticky='w',pady=3)
   ttk.Combobox(f,textvariable=self.vars[i],values=options,state='readonly').grid(row=row+3,column=1,sticky='ew',padx=8)
   ttk.Button(f,text='Capturar…',command=lambda n=i:self.capture(n)).grid(row=row+3,column=2)
   probe=ttk.Label(f,text='En espera',width=10,style='InputIdle.TLabel')
   probe.grid(row=row+3,column=3,sticky='w',padx=(9,0))
   self.probe_labels[self.action_ids[i]]=probe
  ttk.Label(f,textvariable=self.message,wraplength=590).grid(row=len(self.rows)+3,column=0,columnspan=4,sticky='w',pady=10)
  buttons=ttk.Frame(f);buttons.grid(row=len(self.rows)+4,column=0,columnspan=4,sticky='ew')
  def import_cfg():
   p=filedialog.askopenfilename(parent=w,filetypes=[('Configuración GenZero','*.cfg')])
   if p:
    try:self.set_codes(read_profile(p,self.mode));self.message.set('Perfil importado. Pulsá Aplicar para guardarlo.')
    except (ValueError,OSError)as e:messagebox.showerror('Controles',str(e),parent=w)
  ttk.Button(buttons,text='Importar Gens.cfg…',command=import_cfg).pack(side='left')
  ttk.Button(buttons,text='Restaurar',command=lambda:self.set_codes(DEFAULT+([0,0]if self.mode=='mk'else[]))).pack(side='left',padx=6)
  ttk.Button(buttons,text='Aplicar',command=self.apply).pack(side='right')
  ttk.Button(buttons,text='Cerrar',command=self.close).pack(side='right',padx=6)
  w.bind_keys(self.key);w.bind('<Unmap>',self.cancel_capture);w.protocol('WM_DELETE_WINDOW',self.close)
  self.message.set('El juego sigue avanzando; tu mando queda en neutro mientras configurás. Bloqueo 1/2 y Correr 1/2 son alternativas para la misma acción.'if self.target else'Los cambios se guardan para tu próxima partida Mortal Kombat. Los botones 1 y 2 son alternativas para la misma acción.'if self.mode=='mk'else'Los cambios se guardan para la próxima partida. En modo local abierto, usá Options → Input… del emulador.')
  if self.target:atomic(self.target/'INPUT_MUTE.txt','editor open')
  self.rescan();self.controller_after=w.after(20,self.poll_controller)
 def set_codes(self,codes):
  self.codes=validate(codes)
  for v,c in zip(self.vars,self.codes):v.set(label(c))
 def rescan(self):
  import ctypes
  from controller_capture import Reader
  self.waiting=None;self.capture_session=None
  try:
   if self.reader:self.reader.close();self.reader=None
   self.window.update_idletasks();u=ctypes.WinDLL('user32');u.GetParent.argtypes=[ctypes.c_void_p];u.GetParent.restype=ctypes.c_void_p
   root_id=self.window.winfo_toplevel().winfo_id()
   self.reader=Reader(u.GetParent(root_id)or root_id)
   self.reader.snapshot()
   self.update_device_status()
   self.next_refresh=time.monotonic()+1.5
  except OSError as e:self.device_status.set('No se pudo leer el mando: '+str(e))
 def update_device_status(self):
  if not self.reader:return
  slots={device.guid:device.index for device in self.reader.devices}
  previous={slot:key for key,slot in self.device_slots.items()}
  if any((key in self.device_slots and self.device_slots[key]!=slot) or
         (slot in previous and previous[slot]!=key) for key,slot in slots.items()):
   self.slot_changed=True
  self.device_slots.update(slots)
  text=self.reader.description()
  if self.slot_changed:text+=' · Cambió el orden de los mandos. Revisá las asignaciones con el probador.'
  if self.device_status.get()!=text:self.device_status.set(text)

 def update_probe(self,joystick):
  from input_probe import active_actions
  focus=self.window.focus_get()
  active_page=self.window.page.contains(focus) and self.window.winfo_ismapped()
  held=set(joystick) if active_page else set()
  bindings={}
  for i,action in enumerate(self.action_ids):
   code=KEYS.get(self.vars[i].get(),self.codes[i])
   bindings[action]=code or None
   if active_page and 0<code<256:
    scan=(0xe000|(code&0x7f)) if code>=0x80 else code
    key=self.user32.MapVirtualKeyW(scan,3)
    if key and self.user32.GetAsyncKeyState(key)&0x8000:held.add(code)
  actions=active_actions(bindings,held)
  if actions==self.last_actions:return
  self.last_actions=actions
  for action,widget in self.probe_labels.items():
   pressed=action in actions
   widget.configure(text='Pulsado' if pressed else 'En espera',
                    style='InputPressed.TLabel' if pressed else 'InputIdle.TLabel')

 def poll_controller(self):
  if not self.window.winfo_exists():return
  try:
   now=time.monotonic()
   if now>=self.next_refresh:
    self.next_refresh=now+1.5
    if self.reader:self.reader.refresh()
   held=self.reader.snapshot()if self.reader else set()
   self.update_device_status()
   self.update_probe(held)
   if self.waiting is not None and self.capture_session:
    status,code=self.capture_session.update(held)
    if status=='captured':self.assign(self.waiting,code)
    elif status=='timeout':self.waiting=None;self.capture_session=None;self.message.set('Captura cancelada por tiempo. Pulsá Capturar… para intentar otra vez.')
    elif status=='release':self.message.set('Soltá los botones y centrá la palanca; después pulsá el botón que querés asignar.')
  except OSError as e:
   self.device_status.set('Mando no disponible: '+str(e))
   self.update_probe(set())
  self.controller_after=self.window.after(20,self.poll_controller)
 def assign(self,n,code):
  self.waiting=None;self.capture_session=None;self.codes[n]=code;self.vars[n].set(label(code));self.message.set(self.row_labels[n]+': '+label(code)+'. Pulsá Aplicar.')
 def capture(self,n):
  from controller_capture import Capture
  self.waiting=n;self.capture_session=Capture(self.reader.snapshot()if self.reader else set())
  self.message.set('Pulsá un botón del joystick, mové la cruceta o pulsá una tecla para '+self.row_labels[n]+'. Esc cancela.');self.window.focus_set()
 def cancel_capture(self,event=None):
  if self.waiting is not None:
   self.waiting=None;self.capture_session=None;self.message.set('Captura cancelada.')
 def key(self,event):
  if self.waiting is None:return
  if event.keysym=='Escape':self.cancel_capture();return 'break'
  import ctypes
  user=ctypes.WinDLL('user32');code=user.MapVirtualKeyW(event.keycode,0)
  extended={'Up':200,'Down':208,'Left':203,'Right':205,'Control_R':157,'Alt_R':184,'Shift_R':54,'Insert':210,'Delete':211,'Home':199,'End':207,'Prior':201,'Next':209,'KP_Enter':156,'KP_Divide':181}
  code=extended.get(event.keysym,code)
  if not code or code==1:self.message.set('Esa tecla está reservada o no se reconoce. Elegí otra.');return 'break'
  self.assign(self.waiting,code);return 'break'
 def apply(self):
  from inline_workspace import messagebox
  if self.ack_after:self.window.after_cancel(self.ack_after);self.ack_after=None
  try:
   codes=validate([KEYS[v.get()]if v.get()in KEYS else self.codes[i]for i,v in enumerate(self.vars)])
   cfg=save(self.app.home,codes,self.mode);self.app.values['bindings'].set(str(cfg));self.app.p.bindings=str(cfg);self.app.save()
   if self.target:
    revision=request(self.target,codes);self.message.set('Aplicando al GenZero activo…');self.await_ack(revision,time.monotonic()+3)
   else:self.message.set('Controles guardados. Se usarán al iniciar la próxima partida.')
  except (ValueError,OSError)as e:messagebox.showerror('Controles',str(e),parent=self.window)
 def await_ack(self,revision,deadline):
  if not self.window.winfo_exists():return
  p=self.target/'CONTROLS_ACK.txt'
  if p.exists()and p.read_text().strip()==revision:self.message.set('Controles aplicados a la partida y guardados. Cerrá el editor para volver a jugar.');return
  if time.monotonic()>=deadline:self.message.set('Perfil guardado; GenZero todavía no confirmó el cambio en vivo.');return
  self.ack_after=self.window.after(80,lambda:self.await_ack(revision,deadline))
 def close(self):
  if self.controller_after:self.window.after_cancel(self.controller_after);self.controller_after=None
  if self.reader:self.reader.close();self.reader=None
  if self.ack_after:self.window.after_cancel(self.ack_after);self.ack_after=None
  if self.target:
   release(self.target)
  self.app.editor=None;self.window.destroy()
