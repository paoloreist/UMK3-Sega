"""Prueba silenciosa de Jugar local en Windows con una instalación de la beta."""
from pathlib import Path
import os
import sys
import subprocess
import re
import tempfile
from unittest.mock import patch
import tkinter as tk

def main():
    port=Path(sys.argv[1]).resolve()
    sys.path.insert(0,str(port))
    with tempfile.TemporaryDirectory(prefix='umk-inicio-') as tmp:
        folder=Path(tmp)
        for k in list(os.environ):
            if k.startswith(('GENESIS_','UMK3_','LNG_','RNET_')):
                del os.environ[k]
        cfg=folder/'settings.ini'
        cfg.write_text('[audio]\nvolume=0\n',encoding='ascii')
        os.environ.update(LOCALAPPDATA=tmp,APPDATA=tmp,SDL_VIDEODRIVER='dummy',
                          SDL_AUDIODRIVER='dummy',SDL_RENDER_DRIVER='software',
                          SDL_XINPUT_ENABLED='0',SDL_DIRECTINPUT_ENABLED='0',
                          SDL_JOYSTICK_HIDAPI='0',SDL_JOYSTICK_WGI='0',SDL_JOYSTICK_RAWINPUT='0',
                          UMK3_TEST_SETTINGS=str(cfg))
        import lanzador
        tape=folder/'inicio.input'
        rows=['WAIT 400','PRESS START 3','WAIT 145','PRESS START 3','WAIT 200',
              'PRESS START 3','WAIT 200','ASSERT_RAM16 ff014c 000e','PRESS C 3',
              'WAIT 200','PRESS START 3','WAIT 650','PRESS C 3','WAIT 881',
              'ASSERT_RAM16 fff228 00a6','ASSERT_RAM16 fff39a 00a6',
              'SCREENSHOT '+(folder/'pelea.png').as_posix(),'WAIT 1','EXIT 0']
        tape.write_text('\n'.join(rows)+'\n',encoding='utf8')
        start=subprocess.Popen
        events=[]
        def run(cmd,**kw):
            assert Path(cmd[0])==port/'UMK3Prototype.exe' and cmd[2:]==['--no-launcher']
            assert Path(cmd[1]).resolve()==port/'FC2/games/mortal_kombat/UMK3-USA-Original.bin'
            assert kw['cwd']==port
            for key in ('GENESIS_INTERLEAVE_IRQ','GENESIS_IRQ_ANY_YIELD','UMK3_NATIVE_ONLY'):
                assert kw['env'].get(key)=='1',key
            # Solo se agrega el guion de mando y la captura de la salida.
            with (folder/'salida.log').open('wb') as f:
                app=start([*cmd,'--input-script',str(tape)],stdout=f,stderr=f,**kw)
                try:
                    app.wait(timeout=180)
                except subprocess.TimeoutExpired:
                    app.kill()
                    app.wait()
                    raise
            log=(folder/'salida.log').read_text(errors='replace')
            cpu=dict(re.findall(r'^PORT_(EXECUTION|Z80_EXECUTION) .*?interpreted=(\d+)',log,re.M))
            assert app.returncode==0 and '[input_script] EXIT 0' in log, [line for line in log.splitlines() if 'halted' in line or 'ASSERT' in line or 'CRASH REPORT' in line]
            assert cpu=={'EXECUTION':'0','Z80_EXECUTION':'0'} and 'PORT_NATIVE_MISS' not in log and 'PORT_NATIVE_FALLBACK' not in log
            assert (folder/'pelea.png').is_file()
            if len(sys.argv)>2:
                out=Path(sys.argv[2])
                out.mkdir(exist_ok=True,parents=True)
                (out/'pelea.png').write_bytes((folder/'pelea.png').read_bytes())
                (out/'inicio.log').write_text(log,encoding='utf8')
            events.append(cpu)
            return app
        win=tk.Tk()
        win.withdraw()
        try:
            ui=lanzador.Launcher(win,validating=True)
            with patch.object(lanzador.filedialog,'askopenfilename',side_effect=AssertionError('Pidió ROM')),patch.object(subprocess,'Popen',side_effect=run):
                ui.local.invoke()
            assert len(events)==1
            print('OK',events)
        finally:
            win.destroy()

if __name__=='__main__':
    main()
