"""Actual GUI entry: verify immutable package before Tk and retain startup errors."""
from pathlib import Path
import sys
sys.path.insert(0,str(Path(__file__).resolve().parent))
import argparse,hashlib,json,sys,time,traceback
HERE=Path(__file__).resolve().parent
def verify_package():
 manifest=json.loads((HERE/'MANIFEST.json').read_text(encoding='utf-8'))
 if not isinstance(manifest,dict)or not manifest:raise RuntimeError('El manifiesto del paquete está vacío o no es válido.')
 from fc2_integrity import REPAIR_SOURCES,repair
 bad=[]
 for name,wanted in manifest.items():
  rel=Path(name)
  if rel.is_absolute()or'..'in rel.parts:raise RuntimeError('Ruta inválida en el manifiesto.')
  f=HERE/rel
  if not f.is_file() or hashlib.sha256(f.read_bytes()).hexdigest()!=wanted:bad.append(name)
 damaged_fc2=[name for name in bad if name.startswith('Fightcade/') or name in REPAIR_SOURCES.values()]
 fatal=[name for name in bad if name not in damaged_fc2]
 if fatal:
  print('INTEGRITY_FAILED',len(fatal),flush=True)
  for name in fatal[:30]:print(name,flush=True)
  raise RuntimeError('Hay archivos incompletos o mezclados. Reinstalá el paquete completo en esta misma carpeta para reparar los archivos.')
 if damaged_fc2:
  try:
   if repair(HERE,manifest):print('FIGHTCADE_REPAIRED',flush=True)
   damaged_fc2=[name for name in damaged_fc2 if not(HERE/name).is_file() or hashlib.sha256((HERE/name).read_bytes()).hexdigest()!=manifest[name]]
  except (OSError,ValueError,RuntimeError) as error:
   print('FIGHTCADE_REPAIR_FAILED',str(error),flush=True)
  if damaged_fc2:
   print('FIGHTCADE_UNAVAILABLE',len(damaged_fc2),flush=True)
   return 'La copia incluida de Fightcade necesita reparación. Pulsá Reparar Fightcade en la pestaña FC2.'
 print('INTEGRITY_OK',len(manifest),flush=True)
 return ''
def main():
 parser=argparse.ArgumentParser();parser.add_argument('--self-test',action='store_true');args=parser.parse_args()
 from single_instance48 import acquire
 instance=acquire(HERE)
 if instance is None:return
 print('GenZero Rollback v0.72 — inicio',time.strftime('%Y-%m-%d %H:%M:%S'),flush=True)
 fightcade_message=verify_package()
 from network_migration import migrate
 migrate(HERE)
 from selected_checkpoint import clear
 clear(HERE)
 import ctypes
 ctypes.windll.shell32.SetCurrentProcessExplicitAppUserModelID("GenZero.Rollback.0.72")
 import gui
 app=gui.App()
 app.fightcade.note.set(fightcade_message)
 app.root.update_idletasks()
 print('GUI_READY',app.root.title(),app.root.geometry(),flush=True)
 if args.self_test:
  def finish():
   print('SELF_TEST_MAINLOOP_OK',flush=True);app.root.destroy()
  app.root.after(1200,finish)
 app.run();print('GUI_EXIT_OK',flush=True)
if __name__=='__main__':
 try:main()
 except Exception:
  traceback.print_exc();sys.stderr.flush();raise SystemExit(1)

