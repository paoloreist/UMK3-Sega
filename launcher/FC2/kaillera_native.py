"""32-bit SDK host for the exact existing GenZero Kaillera DLL, isolated process."""
from pathlib import Path
import ctypes as C,json,queue,sys,threading,time
sys.path.insert(0,str(Path(__file__).resolve().parent))
emit_lock=threading.Lock()
def emit(kind,**data):
 with emit_lock:
  print(json.dumps({'type':kind,**data},ensure_ascii=True),flush=True)
GAME=C.WINFUNCTYPE(C.c_int,C.c_char_p,C.c_int,C.c_int)
CHAT=C.WINFUNCTYPE(None,C.c_char_p,C.c_char_p)
DROP=C.WINFUNCTYPE(None,C.c_char_p,C.c_int)
MORE=C.WINFUNCTYPE(None,C.c_char_p)
class Infos(C.Structure):_fields_=[('app',C.c_char_p),('games',C.c_char_p),('game',GAME),('chat',CHAT),('drop',DROP),('more',MORE)]
class Host:
 def __init__(self,dll,game):
  if C.sizeof(C.c_void_p)!=4:raise RuntimeError('Kaillera requiere el runtime32 incluido.')
  self.library=C.WinDLL(str(Path(dll).resolve()));self.commands=queue.Queue();self.stop=threading.Event();self.active=False;self.selected=game.encode('cp1252',errors='replace')[:120]
  def bind(name,n,args):
   fn=getattr(self.library,'_'+name+'@'+str(n));fn.argtypes=args;fn.restype=C.c_int;return fn
  self.init=bind('kailleraInit',0,[]);self.shutdown=bind('kailleraShutdown',0,[]);self.version=bind('kailleraGetVersion',4,[C.c_void_p]);self.set_infos=bind('kailleraSetInfos',4,[C.POINTER(Infos)])
  self.select=bind('kailleraSelectServerDialog',4,[C.c_void_p]);self.send=bind('kailleraChatSend',4,[C.c_char_p]);self.end=bind('kailleraEndGame',0,[])
  self.heartbeat=bind('kailleraModifyPlayValues',8,[C.c_void_p,C.c_int])
  self.game_cb=GAME(self.on_game);self.chat_cb=CHAT(self.on_chat);self.drop_cb=DROP(self.on_drop);self.more_cb=MORE(lambda name:None)
  self.app_name=C.create_string_buffer(b'GenZero Rollback v0.34 - punto de encuentro');self.games=C.create_string_buffer(self.selected+b'\0\0')
  self.info=Infos(C.cast(self.app_name,C.c_char_p),C.cast(self.games,C.c_char_p),self.game_cb,self.chat_cb,self.drop_cb,self.more_cb)
 def on_chat(self,nick,text):
  emit('chat',nick=(nick or b'').decode('cp1252',errors='replace')[:64],text=(text or b'').decode('cp1252',errors='replace')[:512])
 def on_drop(self,nick,player):emit('drop',nick=(nick or b'').decode('cp1252',errors='replace')[:64],player=player)
 def on_game(self,game,player,count):
  if game!=self.selected or player not in(1,2)or count!=2:
   emit('error',text='Para rollback iniciá esta sala con exactamente dos GenZero v0.34. Espectadores clásicos no admitidos.');self.end();return 0
  self.active=True;emit('match',player=player,players=count);values=C.create_string_buffer(8);last_chat=0
  try:
   while not self.stop.is_set():
    start=time.monotonic()
    if start-last_chat>.8:
     try:command=self.commands.get_nowait()
     except queue.Empty:command={}
     if command.get('cmd')=='chat':
      text=command.get('text','')
      if not isinstance(text,str)or len(text.encode('cp1252',errors='replace'))>250:raise ValueError('Mensaje Kaillera demasiado grande.')
      self.send(text.encode('cp1252',errors='replace'));last_chat=start
     elif command.get('cmd')=='close':break
    # n02 pumps in-game chat from ModifyPlayValues. A constant dummy byte
    # keeps that lobby channel alive; NEVER emulator inputs or GGPO packets.
    C.memset(values,0,8)
    if self.heartbeat(values,1)<0:break
    self.stop.wait(max(0,1/60-(time.monotonic()-start)))
  except Exception as error:emit('error',text=str(error))
  finally:self.active=False;self.end();emit('match_end')
  return 0
 def run(self,probe=False):
  self.init()
  try:
   self.set_infos(C.byref(self.info));version=C.create_string_buffer(64);self.version(version);emit('ready',version=version.value.decode('cp1252',errors='replace')[:32],sdk_infos_bytes=C.sizeof(Infos))
   if not probe:
    from kaillera_window import open_servers
    open_servers(Path(self.library._name),self.stop,emit);self.select(None)
  finally:self.shutdown()
def main():
 config=json.loads(sys.stdin.readline(8193));host=Host(config['dll'],config['game'])
 def read():
  try:
   for line in sys.stdin:
    if len(line)>8192:break
    command=json.loads(line)
    if command.get('cmd')=='focus':
     from kaillera_window import focus
     focus();continue
    if command.get('cmd')=='close':
     host.stop.set();host.commands.put(command)
     from kaillera_window import request_close
     request_close();break
    if command.get('cmd')=='chat'and host.active:host.commands.put(command)
  finally:host.stop.set()
 threading.Thread(target=read,daemon=True).start();host.run(probe=config.get('probe',False))
if __name__=='__main__':
 try:main()
 except Exception as error:emit('error',text=str(error));raise SystemExit(1)

