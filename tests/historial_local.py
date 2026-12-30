"""Regresión de Historial. El directorio se crea vacío fuera del perfil real."""
from pathlib import Path
import sys,os,ctypes as ct,uuid,json,hashlib
from unittest.mock import patch
import tempfile
port=Path(sys.argv[1]).resolve()
assert (port/'historial_ui.py').is_file()
assert os.environ.get('SDL_AUDIODRIVER')=='dummy' and os.environ.get('SDL_VIDEODRIVER')=='dummy'
# Only test windows inhabit this desktop. Never move the user's input or desktop.
u=ct.WinDLL('user32',use_last_error=True)
u.CreateDesktopW.restype=ct.c_void_p
desk=u.CreateDesktopW('UMK3_Historial_QA_'+uuid.uuid4().hex,None,None,0,0x01ff,None)
assert desk and u.SetThreadDesktop(ct.c_void_p(desk))
sys.path.insert(0,str(port))
sys.path.insert(1,str(Path(__file__).parent))
import tkinter as tk
import socket,webbrowser
from time import monotonic,sleep
def save(f,obj):
 f.parent.mkdir(parents=True,exist_ok=True)
 f.write_text(json.dumps(obj),'utf8')
def fingerprint(root):
 return {str(p.relative_to(root)):hashlib.sha256(p.read_bytes()).hexdigest() for p in root.rglob('*') if p.is_file() and not p.name.startswith('borradas.sqlite3')}
def reject(*args,**kwargs):
 raise AssertionError("Intentó salir a la red")
def run(home):
 os.environ.update(LOCALAPPDATA=str(home),APPDATA=str(home))
 import lanzador as l,historial_ui as ui,historial_data as d
 assert l.STATE==home/'UMK3PortRed'
 fc=home/'app'/'FC2'
 ui.native.CLIENT=fc
 ui.net.INSTALLED=fc.parent
 state=l.STATE
 def game(i,route,origin,group,done=True,target=0):
  f=state/('partida-%08x-p1.log'%i)
  save(f.with_suffix('.red.json'),dict(route=route,profile={'mean_ms':42,'rtt_ms':36},format=[1,target,True]))
  save(f.with_suffix('.historia.json'),dict(stamp=1783500000+i*60,origin=origin,session=group,players=['Local','Rival '+str(i)],agreed=done,finished=done))
  f.write_text('UMK3_HISTORY play tick=1 mode=0 p1=1,0 p2=4,0\n'+('UMK3_HISTORY result tick=50 winner=1\ncoordinated stop complete\n' if done else '')+'NETPLAY_DRIVER ok desyncs=0 confirmed=600 refusal=none\n','utf8')
  return f
 keys=['%032x'%i for i in range(1,10)]
 game(1,'kaillera','kaillera',keys[0])
 game(2,'kaillera_p2p','kaillera',keys[1],True,2)
 game(3,'kaillera_p2p','kaillera',keys[1],False,2)
 game(4,'radmin','kaillera',keys[2],False)
 game(5,'directa','p2p',keys[3])
 game(6,'radmin','p2p',keys[4])
 game(7,'kaillera','kaillera',keys[5],False)
 # A completed local copy of a fictitious FT1, plus one interrupted casual.
 for i in (1,2):
  match='1783500900000-'+str(i)
  folder='game_20260708_140000_00000'+str(i)
  p=fc/'fc2_data'/folder/'sessions/native'
  save(p/'descriptor.json',dict(mode='fightcade-served',match_id=match+'.0',player=1,ranked=1 if i==1 else 0))
  save(p/'resultado.json',dict(private=False,score=[1,0],bouts=[dict(bout=1,peer_proof_agreed=True,submitted=True,desyncs=0,sha256=ui.native.ENGINE,win={'winner':1},score=[1,0])] if i==1 else []))
  if i==1:
   save(p/'RANKED_RESULTS.json',dict(terminal=True,peer_send_receipt=True,official_send_attempted=True,engine='UMK3Prototype',events=[dict(winner=1,scores=[1,0])]))
   save(fc/'fc2_data'/('port_'+match+'.json'),dict(match=match,folder=folder,side=1,ft=1,score=[1,0],peer_confirmed=True))
  (p/'pelea1').mkdir()
  (p/'pelea1/port.log').write_text('UMK3_HISTORY play tick=2 mode=0 p1=0,0 p2=3,0\n')
 save(state/'historial/nombres.json',{keys[2]:'Rival del vestíbulo'})
 root=tk.Tk()
 errors=[]
 def error(tp,v,tb):errors.append(v)
 root.report_callback_exception=error
 def event():
  root.update()
  if errors:raise errors[0]
 def wait(h):
  end=monotonic()+10
  while h.busy and monotonic()<end:
   event();sleep(.012)
  event()
  assert not h.busy
 def open_ui():
  app.history_button.invoke();h=app.history_panel;wait(h)
  return h
 def choose(h,*ids):
  h.table.selection_set(list(ids));event()
 def ask(h,answer=True,button=True):
  with patch.object(ui.messagebox,'askyesno',return_value=answer) as q:
   if button:h.delete_btn.invoke()
   else:h.table.event_generate('<Delete>')
   event();q.assert_called_once()
   assert q.call_args.kwargs['default']=='no' and 'ranking' in q.call_args.kwargs['detail']
   return q.call_args.kwargs['detail']
 def select(h,name):
  h.filters[name].invoke();event()
  return set(h.selection)
 try:
  app=l.Launcher(root,validating=True)
  h=open_ui()
  assert len(h.rows)==8,h.count.get()
  assert h.selection[keys[0]]['connection']=='Kaillera · Servidor'
  assert h.selection[keys[1]]['connection']=='Kaillera · P2P'
  assert h.selection[keys[2]]['connection']=='Kaillera · Radmin'
  assert h.selection[keys[3]]['connection']=='P2P directo'
  assert h.selection[keys[4]]['connection']=='Radmin VPN'
  assert h.selection['fc-1783500900000-1']['certified']
  assert len(h.selection[keys[1]]['games'])==2
  assert h.name(h.selection[keys[2]])=='Rival del vestíbulo'
  before=fingerprint(home)
  history_card=ui.native.history(fc)
  assert len(history_card)==1
  assert select(h,'P2P directo')=={keys[1],keys[3]}
  assert select(h,'Radmin VPN')=={keys[2],keys[4]}
  assert select(h,'Kaillera')=={keys[0],keys[1],keys[2],keys[5]}
  h.incomplete_btn.invoke();event()
  assert set(h.selection)=={keys[1],keys[2],keys[5]}
  choose(h,keys[1])
  detail=ask(h,False)
  assert '2 peleas' in detail and len(h.rows)==8 and not d._history_db(state).exists()
  with patch.object(d,'remove_series',side_effect=PermissionError('QA')),patch.object(ui.messagebox,'showerror') as err:
   ask(h);err.assert_called_once();assert len(h.rows)==8
  ask(h)
  assert len(h.rows)==7 and not h.table.selection()
  assert h.delete_btn.instate(['disabled'])
  assert not select(h,'P2P directo')
  h.undo_btn.invoke();wait(h);assert set(h.selection)=={keys[1]}
  assert len(h.rows)==8
  select(h,'Kaillera')
  h.select_btn.invoke();event()
  assert len(h.table.selection())==3 and h.edit.instate(['disabled'])
  ask(h,button=False)
  assert not h.selection and len(h.rows)==5
  assert select(h,'Todos')=={'fc-1783500900000-2'}
  h.incomplete_btn.invoke();event()
  assert set(h.selection)=={keys[0],keys[3],keys[4],'fc-1783500900000-1','fc-1783500900000-2'}
  h.update_btn.invoke();wait(h)
  assert len(h.rows)==5
  select(h,'Fightcade')
  choose(h,'fc-1783500900000-1');ask(h)
  assert ui.native.history(fc)==history_card
  assert len(h.rows)==4
  h.back.invoke();event()
  h=open_ui()
  assert set(h.selection)=={keys[0],keys[3],keys[4],'fc-1783500900000-2'}
  assert not h.undo_batches and not h.undo_btn.winfo_ismapped()
  assert fingerprint(home)==before, (set(before)^set(fingerprint(home)))
  assert ui.native.history(fc)==history_card
  game(9,'kaillera_p2p','kaillera',keys[8])
  h.update_btn.invoke();wait(h)
  assert len(h.rows)==5 and keys[8] in h.selection
  choose(h,keys[0],keys[8]);ask(h)
  assert len(h.rows)==3
  h.undo_btn.invoke();wait(h);assert len(h.rows)==5
  h.select_btn.invoke();event();ask(h)
  assert not h.rows and h.delete_btn.instate(['disabled'])
  h.undo_btn.invoke();wait(h);assert len(h.rows)==5
  h.back.invoke();event()
  print('OK 8 registros, 6 rutas, 2 partidas de un FT, 4 inconclusas, cancelar, error de guardado, borrar, filtros, Supr, deshacer, recargar, reabrir, partida nueva, recibos y registros intactos')
 finally:
  root.destroy()
with tempfile.TemporaryDirectory(prefix='historial-') as tmp,patch.object(socket,'create_connection',reject),patch.object(webbrowser,'open',reject):
 run(Path(tmp))
