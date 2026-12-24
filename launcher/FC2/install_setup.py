from pathlib import Path
import sys,os,subprocess,winreg,json
HERE=Path(__file__).resolve().parent
sys.path.insert(0,str(HERE))
KEY=r'Software\Microsoft\Windows\CurrentVersion\Uninstall\GenZeroFC70'
def install():
 from network_migration import migrate
 migrate(HERE)
 for version in range(69,36,-1):
  oldkey=r'Software\Microsoft\Windows\CurrentVersion\Uninstall\GenZeroFC'+str(version)
  try:
   with winreg.OpenKey(winreg.HKEY_CURRENT_USER,oldkey)as old:location=winreg.QueryValueEx(old,'InstallLocation')[0]
   if Path(location).resolve()==HERE.resolve():winreg.DeleteKey(winreg.HKEY_CURRENT_USER,oldkey)
  except FileNotFoundError:pass
 with winreg.CreateKey(winreg.HKEY_CURRENT_USER,KEY)as k:
  values={'DisplayName':'GenZero + Fightcade 0.72','DisplayVersion':'0.72','Publisher':'Proyecto GenZero Rollback','InstallLocation':str(HERE),'UninstallString':subprocess.list2cmdline([str(HERE/'Desinstalar GenZero.exe')]),'NoModify':1,'NoRepair':1}
  for n,v in values.items():winreg.SetValueEx(k,n,0,winreg.REG_DWORD if isinstance(v,int)else winreg.REG_SZ,v)
 env=os.environ.copy();env['GZ37']=str(HERE);env['PSModulePath']=str(Path(os.environ['SystemRoot'])/'System32/WindowsPowerShell/v1.0/Modules')
 ps=r'''$ErrorActionPreference='Stop';$w=New-Object -ComObject WScript.Shell;$d=[Environment]::GetFolderPath('Desktop');$m=Join-Path ([Environment]::GetFolderPath('StartMenu')) 'Programs';foreach($p in @($d,$m)){$program=Join-Path $env:GZ37 'GenZero Rollback.exe';$old=Join-Path $p 'GenZero + Fightcade 70.lnk';$s=$w.CreateShortcut((Join-Path $p 'GenZero + Fightcade.lnk'));$s.TargetPath=Join-Path $env:GZ37 'GenZero Rollback.exe';$s.WorkingDirectory=$env:GZ37;$s.IconLocation=(Join-Path $env:GZ37 'assets/umk3.ico')+',0';$s.Save();if((Test-Path -LiteralPath $old) -and $w.CreateShortcut($old).TargetPath -eq $program){Remove-Item -LiteralPath $old}}'''
 subprocess.run(['powershell.exe','-NoProfile','-NonInteractive','-Command',ps],env=env,check=True,creationflags=subprocess.CREATE_NO_WINDOW)
 (HERE/'INSTALL45.json').write_text(json.dumps({'version':72,'root':str(HERE),'per_user':True,'route_changed':False},indent=2))
if __name__=='__main__':install()
