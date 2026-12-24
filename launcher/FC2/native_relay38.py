from pathlib import Path
import sys,json,time,threading,queue,ctypes as C
LAB=Path(__file__).resolve().parent;ROOT=LAB.parents[4]
BASE=LAB if(LAB/'kaillera_native.py').exists()else ROOT/'01_FUENTES/Codigo_y_QA/GenZero_rollback/Versiones/GenZero-Rollback-v0.37-Instalador'
sys.path[:0]=[str(LAB),str(BASE)]
from kaillera_native import Host,Infos,emit
from kaillera_transport import Transport,FRAME
class RelayHost(Host):
 def __init__(self,cfg):
  self.cfg=cfg;self.transport=Transport(cfg['emulator_port'],lambda m:emit('relay_meta',message=m));super().__init__(cfg['dll'],cfg['game'])
  self.app_name=C.create_string_buffer(b'GenZero46 Kaillera Relay GGPO experimental');self.info.app=C.cast(self.app_name,C.c_char_p)
 def on_game(self,game,player,count):
  if game!=self.selected or player not in(1,2)or count!=2:
   emit('error',text='Esta prueba requiere exactamente dos GenZero46');self.end();return 0
  self.transport.close();self.transport=Transport(self.cfg['emulator_port'],lambda m:emit('relay_meta',message=m))
  self.active=True;emit('match',player=player,players=count,relay_port=self.transport.port);values=C.create_string_buffer(FRAME*8);last_chat=0;ending=False;chats=[];last_status=0
  try:
   while not self.stop.is_set():
    began=time.monotonic()
    while True:
     try:command=self.commands.get_nowait()
     except queue.Empty:break
     if command.get('cmd')=='meta':self.transport.meta(command['message'])
     elif command.get('cmd')=='close':self.stop.set()
     elif command.get('cmd')=='end':ending=True
     elif command.get('cmd')=='chat':
      text=command.get('text','')
      if not isinstance(text,str)or len(text.encode('cp1252',errors='replace'))>250:raise ValueError('Mensaje Kaillera demasiado grande')
      chats.append(text.encode('cp1252',errors='replace'))
    if chats and began-last_chat>.8:self.send(chats.pop(0));last_chat=began
    if ending:break
    C.memmove(values,self.transport.outgoing(),FRAME)
    received=self.heartbeat(values,FRAME)
    if received<0:raise ConnectionError('Kaillera terminó el intercambio de juego')
    if received:
     if received!=FRAME*count:raise ValueError('Kaillera devolvió un bloque de juego diferente: '+str(received))
     self.transport.receive(values.raw[(2-player)*FRAME:(3-player)*FRAME])
    self.stop.wait(max(0,1/60-(time.monotonic()-began)))
    if began-last_status>1:
     last_status=began;emit('relay_live',**self.transport.stats,error=self.transport.error,emulator_port=self.cfg['emulator_port'],relay_port=self.transport.port)
  except Exception as error:emit('error',text=str(error))
  finally:
   self.active=False;self.end();emit('relay_stats',**self.transport.stats);emit('match_end')
  return 0
 def run(self):
  self.init()
  try:
   self.set_infos(C.byref(self.info));emit('ready',relay_port=self.transport.port)
   if self.cfg.get('probe',False):return
   if self.cfg.get('servers_first',False):
    from kaillera_window import open_servers
    open_servers(Path(self.library._name),self.stop,emit)
   self.select(None)
  finally:self.transport.close();self.shutdown()
def main():
 cfg=json.loads(sys.stdin.readline(8193));host=RelayHost(cfg)
 if cfg.get('embed_parent'):
  from kaillera_embed import install
  install(cfg['embed_parent'],cfg['embed_pid'],host.stop,emit)
 def read():
  try:
   for line in sys.stdin:
    if len(line)>8192:break
    command=json.loads(line)
    if command.get('cmd')=='embed_snapshot':
     from kaillera_embed import snapshot
     emit('embedded_snapshot',**snapshot());continue
    if command.get('cmd')=='server_endpoint':
     from kaillera_server_context import endpoint
     from kaillera_window import windows
     for _,title in windows()[1]:
      address=endpoint(title)
      if address:emit('server_endpoint',ip=address[0],port=address[1]);break
     continue
    if command.get('cmd')=='focus':
     from kaillera_window import focus
     focus();continue
    if command.get('cmd')=='close':
     from kaillera_window import request_close
     request_close();host.stop.set();host.commands.put(command);break
    if command.get('cmd')in('meta','end','chat')and host.active:host.commands.put(command)
  finally:host.stop.set()
 threading.Thread(target=read,daemon=True).start();host.run()
if __name__=='__main__':
 try:main()
 except Exception as e:emit('error',text=str(e));sys.exit(1)
