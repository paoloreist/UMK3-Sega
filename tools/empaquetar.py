"""Prepara exclusivamente el instalador público sin ROM desde el inventario verificado."""
import argparse,hashlib,json,os,subprocess,tempfile
from pathlib import Path
ROOT=Path(__file__).resolve().parents[1]
NSIS=ROOT/'installer'
def digest(p):
    with p.open('rb') as f:return hashlib.file_digest(f,'sha256').hexdigest()
def main():
    cli=argparse.ArgumentParser(description=__doc__)
    cli.add_argument('--trabajo',required=True,type=Path)
    cli.add_argument('--salida',required=True,type=Path)
    cli.add_argument('--verificar',action='store_true')
    cli.add_argument('--motores',type=Path,help='Carpeta con los motores y UMK3Controls.exe de esta compilación')
    cli.add_argument('--aplicacion',type=Path,help='Copia restaurada para resolver los recursos del instalador')
    a=cli.parse_args()
    work=a.trabajo.resolve()
    out=a.salida.resolve()
    payload=work/'FC2_Kaillera_20261224/limpia/Port'
    if a.aplicacion:payload=a.aplicacion.resolve()
    theme=work/'chat_online_2026-12-18/publicacion/control/pulso.wav'
    compiler=work/'UMK3_Port_Nativo_PC_Beta1_2026-12-18/insumos/nsis-3.11/makensis.exe'
    m=json.loads((NSIS/'PAQUETE.json').read_bytes())
    motors=a.motores.resolve() if a.motores else work/'Controles_guiados_1013/build'
    overrides={'UMK3Prototype.exe':motors/'UMK3Prototype.exe','red_fc/UMK3Prototype.exe':motors/'red_fc/UMK3Prototype.exe','Manual.pdf':ROOT/'docs/Manual.pdf','FC2/MANIFEST.json':NSIS/'FC2/MANIFEST.json','LEEME.txt':NSIS/'LEEME.txt'}
    for prefix in ('','red_fc/'):
        overrides[prefix+'UMK3Controls.exe']=motors/'UMK3Controls.exe'
    lines=[]
    for k,h in m['files'].items():
        path=Path(k)
        if (path.is_absolute() or '..' in path.parts or set(k)&set('$"*?:') or
                k.lower().endswith(('.gen','.smd','.rom','.mdx','.srm','umk3u.zip')) or
                (k.lower().endswith('.bin') and path.name not in ['snapshot_blob.bin','v8_context_snapshot.bin']) or
                h==m['rom_sha256'] or (k.startswith('FC2/games/') and k!='FC2/games/catalog.json')):
            raise ValueError('Contenido no permitido en el paquete sin ROM '+k)
        origin=ROOT/'launcher'/k
        f=overrides.get(k,origin if origin.is_file() else payload/k)
        if not f.is_file() or digest(f)!=h:raise ValueError('Falta o cambió '+k)
        lines.extend(['SetOutPath "$INSTDIR'+(('\\'+str(path.parent)) if len(path.parts)>1 else '')+'"',f'File "{f}"','IfErrors failed'])
    if not compiler.is_file() or not theme.is_file() or digest(theme)!='c42b4c9912971b9680de18a5e338ce8fa2f50378ff0de57c08b11f0a64d676eb':
        raise ValueError('Verificá NSIS y el validador de la ROM.')
    print('Inventario sin ROM',len(m['files']),flush=True)
    if a.verificar:return
    if out.exists():raise FileExistsError(out)
    out.parent.mkdir(exist_ok=True,parents=True)
    with tempfile.TemporaryDirectory(prefix='beta-umk3-') as tmp:
        p=Path(tmp)
        for k in ['Unico.nsi','validar_rom.py','quitar-archivos.nsh','PAQUETE.json']:
            (p/k).write_bytes((NSIS/k).read_bytes())
        defs=dict(VERSION='1.0.0.14',BETA=1,FILEVERSION='1.0.0.14',STAGE=payload,TEMA=theme,OUTFILE=out)
        (p/'config.nsh').write_text(''.join(f'!define {k} "{v}"\n' for k,v in defs.items()),encoding='utf-8-sig')
        lines+=['SetOutPath "$INSTDIR"','File "PAQUETE.json"','IfErrors failed']
        (p/'instalar-archivos.nsh').write_text('\n'.join(lines)+'\n',encoding='utf-8-sig')
        subprocess.run([compiler,'/INPUTCHARSET','UTF8','/V2','Unico.nsi'],cwd=p,check=True,creationflags=subprocess.CREATE_NO_WINDOW)
    print(out.name,digest(out))
if __name__=='__main__':main()
