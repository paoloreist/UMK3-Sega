from pathlib import Path
import sys,winreg,json,subprocess,ctypes,time
HERE=Path(__file__).resolve().parent
KEY=r'Software\Classes\fcade'
ROUTE=HERE/'Fightcade/emulator/fcade.exe'
def snapshot(path=KEY):
 try:
  with winreg.OpenKey(winreg.HKEY_CURRENT_USER,path)as k:
   values=[];children={};i=0
   while True:
    try:values.append(winreg.EnumValue(k,i));i+=1
    except OSError:break
   i=0
   while True:
    try:n=winreg.EnumKey(k,i);children[n]=snapshot(path+'\\'+n);i+=1
    except OSError:break
   return {'values':values,'children':children}
 except FileNotFoundError:return None
def erase(path):
 try:
  with winreg.OpenKey(winreg.HKEY_CURRENT_USER,path)as k:
   children=[];i=0
   while True:
    try:children.append(winreg.EnumKey(k,i));i+=1
    except OSError:break
  for child in children:erase(path+'\\'+child)
  winreg.DeleteKey(winreg.HKEY_CURRENT_USER,path)
 except FileNotFoundError:pass
def restore_tree(value,path=KEY):
 if value is None:return
 with winreg.CreateKey(winreg.HKEY_CURRENT_USER,path)as k:
  for n,v,t in value['values']:winreg.SetValueEx(k,n,0,t,v)
 for n,v in value['children'].items():restore_tree(v,path+'\\'+n)
def command():
 try:
  with winreg.OpenKey(winreg.HKEY_CURRENT_USER,KEY+r'\shell\open\command')as k:return winreg.QueryValueEx(k,'')[0]
 except FileNotFoundError:return ''
def notify():ctypes.windll.shell32.SHChangeNotify(0x08000000,0,None,None)
def install():
 data=HERE/'fc2_data';data.mkdir(exist_ok=True);backup=data/'route-before.json'
 if not backup.exists():backup.write_text(json.dumps(snapshot()),encoding='utf-8')
 cmd=subprocess.list2cmdline([str(ROUTE)])+' "%1"'
 for suffix,values in (('',{'':'GenZero Fightcade','URL Protocol':''}),(r'\shell\open\command',{'':cmd})):
  with winreg.CreateKey(winreg.HKEY_CURRENT_USER,KEY+suffix)as k:
   for n,v in values.items():winreg.SetValueEx(k,n,0,winreg.REG_SZ,v)
 notify();return cmd
def restore():
 backup=HERE/'fc2_data/route-before.json'
 if str(ROUTE).lower() not in command().lower():return False
 if not backup.exists():raise RuntimeError('No está el respaldo de la asociación anterior.')
 erase(KEY);restore_tree(json.loads(backup.read_text(encoding='utf-8')));notify();return True
def launch():
 electron=HERE/'Fightcade/fc2-electron/fc2-electron.exe'
 from fc2_integrity import digest,mismatches
 manifest=json.loads((HERE/'MANIFEST.json').read_text(encoding='utf-8'))
 if mismatches(HERE,manifest):raise RuntimeError('Cerrá Fightcade incluido y pulsá Reparar Fightcade en GenZero.')
 for name in ('Fightcade/fc2-electron/fc2-electron.exe',
              'Fightcade/fc2-electron/resources/app/lib/main.js',
              'Fightcade/fc2-electron/resources/app/lib/genzero-route.js'):
  if digest(HERE/name)!=manifest[name]:
   raise RuntimeError('La copia de Fightcade incluida cambió. Reinstalá GenZero en la misma carpeta.')
 subprocess.Popen([str(electron)],cwd=electron.parent,creationflags=subprocess.CREATE_NO_WINDOW)

if __name__=='__main__':
 try:
  if len(sys.argv)>1 and sys.argv[1]=='restore':restore()
  elif len(sys.argv)>1 and sys.argv[1]=='install-route':install()
  else:launch()
 except Exception as e:ctypes.windll.user32.MessageBoxW(None,str(e),'GenZero Fightcade',0x10);sys.exit(1)
