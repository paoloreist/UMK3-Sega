from pathlib import Path
import sys
sys.path.insert(0,str(Path(__file__).resolve().parent))
import time,json,ctypes
from observer_routes import fightcade_stream
from fc2_stream_session import Session
def main():
 ticket=Path(sys.argv[1]);descriptor=fightcade_stream(ticket.read_text(encoding='utf-8'));session=Session(Path(__file__).resolve().parent)
 try:
  session.start(descriptor)
  while session.proc:session.poll();time.sleep(.03)
  if session.error:raise ValueError(session.error)
  ticket.with_suffix('.result.json').write_text(json.dumps(session.result,indent=2));return 0
 finally:session.close()
if __name__=='__main__':
 try:sys.exit(main())
 except Exception as e:ctypes.windll.user32.MessageBoxW(None,str(e),'GenZero · Espectador Fightcade',0x10);sys.exit(1)
