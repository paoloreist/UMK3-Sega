from pathlib import Path
import sys,ctypes,winreg,json,os,subprocess,tempfile,uuid,shutil
HERE=Path(__file__).resolve().parent
sys.path.insert(0,str(HERE))
def choose():
 import tkinter as tk
 from tkinter import ttk,messagebox
 os.environ['TCL_LIBRARY']=str(HERE/'runtime/tcl/tcl8.6');os.environ['TK_LIBRARY']=str(HERE/'runtime/tcl/tk8.6')
 root=tk.Tk();root.title('Desinstalar GenZero');root.resizable(False,False);choice=[None]
 if(HERE/'assets/uninstall.ico').exists():root.iconbitmap(str(HERE/'assets/uninstall.ico'))
 frame=ttk.Frame(root,padding=22);frame.pack(fill='both',expand=True)
 ttk.Label(frame,text='¿Qué querés conservar?',font=('Segoe UI',14,'bold')).pack(anchor='w',pady=(0,12))
 ttk.Label(frame,text='Carpeta de esta instalación:\n'+str(HERE),wraplength=620).pack(anchor='w',pady=(0,15))
 def select(mode):
  if mode=='all'and not messagebox.askyesno('Borrar todo','Se eliminará por completo esta carpeta:\n'+str(HERE)+'\n\nIncluye partidas guardadas, perfiles, controles, redes, ROMs, replays y videos. Esta acción no se puede deshacer.',parent=root):return
  choice[0]=mode;root.destroy()
 ttk.Button(frame,text='Desinstalar y conservar mis datos',command=lambda:select('keep')).pack(fill='x',pady=5)
 ttk.Label(frame,text='Permite reinstalar después en esta misma carpeta.',wraplength=620).pack(anchor='w',pady=(0,10))
 ttk.Button(frame,text='Desinstalar y borrar TODO',command=lambda:select('all')).pack(fill='x',pady=5)
 ttk.Button(frame,text='Cancelar',command=root.destroy).pack(anchor='e',pady=(15,0))
 root.mainloop();return choice[0]

def main():
 mode='keep'if '--silent'in sys.argv else choose()
 if mode is None:return
 from install_policy45 import uninstall_plan,full_uninstall_plan,PRODUCT,busy_processes
 if busy_processes(HERE):raise RuntimeError('Cerrá GenZero, Fightcade y las partidas de esta carpeta antes de desinstalar. No se cerró ninguna aplicación.')
 plan={'product':PRODUCT,'root':str(HERE),'mode':mode,'files':uninstall_plan(HERE),'directories':[],'removeShortcuts':True}
 if mode=='all':plan.update(full_uninstall_plan(HERE))
 from fc2_client import restore
 restore()
 key=r'Software\Microsoft\Windows\CurrentVersion\Uninstall\GenZeroFC70'
 try:
  with winreg.OpenKey(winreg.HKEY_CURRENT_USER,key)as k:location=winreg.QueryValueEx(k,'InstallLocation')[0]
  if Path(location).resolve()==HERE.resolve():winreg.DeleteKey(winreg.HKEY_CURRENT_USER,key)
 except FileNotFoundError:pass
 work=Path(tempfile.gettempdir())/('GenZero-uninstall-'+uuid.uuid4().hex);work.mkdir()
 shutil.copy2(HERE/'uninstall_worker45.ps1',work/'worker.ps1')
 (work/'plan.json').write_text(json.dumps(plan),encoding='utf-8')
 env=os.environ.copy();env.update(GZ45_ROOT=str(HERE),GZ45_PLAN=str(work/'plan.json'),GZ45_PARENT=str(os.getpid()),GZ45_PROGRESS='0' if '--silent' in sys.argv else '1')
 log=open(work/'uninstall.log','wb')
 subprocess.Popen(['powershell.exe','-NoProfile','-NonInteractive','-File',str(work/'worker.ps1')],env=env,stdout=log,stderr=subprocess.STDOUT,creationflags=subprocess.CREATE_NO_WINDOW);log.close()
def entry():
 try:main()
 except Exception as e:ctypes.windll.user32.MessageBoxW(None,str(e),'No se pudo desinstalar GenZero',0x10)
if __name__=='__main__':entry()
