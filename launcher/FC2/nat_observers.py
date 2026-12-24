"""Four receive-only observer slots over the existing authenticated NAT stream."""
from pathlib import Path
import base64,hashlib,hmac,json,secrets,select,socket,threading,time
from nat_peer import Peer,endpoint
from nat_signal import Signal,choose_server

PREFIX='GZOBS2:'
def decode(code,allow_loopback=False):
 if not isinstance(code,str)or not code.startswith(PREFIX)or len(code)>1500:raise ValueError('Invitación automática de espectador inválida.')
 try:
  raw=code[len(PREFIX):];d=json.loads(base64.b64decode(raw+'='*(-len(raw)%4),altchars=b'-_',validate=True))
  if set(d)!={'v','server','group','secret','token'}or d['v']!=2:raise ValueError()
  endpoint(d['server'],allow_loopback)
  for name,n in(('group',32),('secret',64),('token',48)):
   if not isinstance(d[name],str)or len(d[name])!=n or any(c not in'0123456789abcdef'for c in d[name]):raise ValueError()
 except (ValueError,KeyError,TypeError):raise ValueError('Invitación automática de espectador incompleta.')from None
 return {'nat':d,'token':d['token']}

def slot(d,index):
 key=bytes.fromhex(d['secret']);name=(d['group']+':'+str(index)).encode()
 room=hmac.new(key,b'room:'+name,hashlib.sha256).hexdigest()[:32]
 secret=hmac.new(key,b'key:'+name,hashlib.sha256).hexdigest()
 return {'v':1,'kind':'nat','server':d['server'],'room':room,'key':secret}

class Connection:
 def __init__(self,data,nick,stop,**options):self.data=data;self.nick=nick;self.stop=stop;self.options=options;self.peer=None;self.signal=None
 def connect(self):
  errors=[]
  choices=list(range(4));secrets.SystemRandom().shuffle(choices)
  for index in choices:
   if self.stop.is_set():raise ConnectionError('Vista cancelada.')
   invite=slot(self.data,index);self.peer=Peer(2,invite['room'],invite['key'],**self.options);self.signal=Signal(Path('.'),self.nick,self.peer,invite)
   end=time.monotonic()+20
   while not self.stop.is_set()and time.monotonic()<end:
    if self.peer.error or self.signal.error:break
    if self.peer.ready.is_set():self.signal.established=True;return self.peer.app_socket
    time.sleep(.02)
   errors.append(self.peer.error or self.signal.error or'El anfitrión no respondió.');self.close()
  raise ConnectionError('No hay un lugar de espectador disponible. La transmisión puede haber terminado o tener cuatro personas mirando. ' + ' / '.join(dict.fromkeys(errors)))
 def close(self):
  if self.signal:self.signal.close();self.signal=None
  if self.peer:self.peer.close();self.peer=None

def pipe(a,b,stop):
 a.setblocking(False);b.setblocking(False);queues={a:bytearray(),b:bytearray()};other={a:b,b:a};ended=set()
 while not stop.is_set():
  readers=[s for s in(a,b)if s not in ended and len(queues[other[s]])<131072];writers=[s for s in(a,b)if queues[s]]
  ready,writable,_=select.select(readers,writers,[],.05)
  for s in ready:
   data=s.recv(8192)
   if not data:ended.add(s)
   else:queues[other[s]]+=data
  for s in writable:
   try:n=s.send(queues[s]);del queues[s][:n]
   except BlockingIOError:pass
  if ended and not any(queues.values()):return

class Host:
 def __init__(self,root,session,rom,nick,*,server=None,peer_options=None):
  from spectators import Host as LocalHost
  self.root=Path(root);self.local=LocalHost(root,session,rom,bind='127.0.0.1');self.nick=nick;self.server=server;self.options=peer_options or{};self.stop=threading.Event();self.lock=threading.Lock();self.workers=[];self.live={};self.code='';self.error=None;self.status='Preparando invitación automática para mirar…'
  self.group=secrets.token_hex(16);self.secret=secrets.token_hex(32);self.thread=threading.Thread(target=self.start,daemon=True);self.thread.start()
 def start(self):
  try:
   address=self.server or choose_server(self.root)
   d={'v':2,'server':list(address),'group':self.group,'secret':self.secret,'token':self.local.token}
   for index in range(4):
    t=threading.Thread(target=self.serve_slot,args=(d,index),daemon=True);self.workers.append(t);t.start()
   self.code=PREFIX+base64.urlsafe_b64encode(json.dumps(d,separators=(',',':')).encode()).decode().rstrip('=');self.status='Invitación lista. Hasta cuatro espectadores; pueden salir y volver.'
  except Exception as e:
   if not self.stop.is_set():self.error=str(e);self.status=self.error
 def serve_slot(self,data,index):
  while not self.stop.is_set():
   peer=signal=connection=None
   try:
    invite=slot(data,index);peer=Peer(1,invite['room'],invite['key'],**self.options);signal=Signal(self.root,self.nick[:14]+'[Mira'+str(index+1)+']',peer,invite)
    with self.lock:self.live[index]=(peer,signal)
    while not self.stop.is_set()and not peer.ready.is_set():
     if peer.error or signal.error:raise ConnectionError(peer.error or signal.error)
     self.stop.wait(.03)
    if self.stop.is_set():return
    connection=socket.create_connection(('127.0.0.1',self.local.port),timeout=3);signal.established=True
    pipe(peer.app_socket,connection,self.stop)
    # Keep reliable UDP alive until the last stream bytes are acknowledged.
    end=time.monotonic()+15;stable=None;last=-1
    while not self.stop.is_set() and not peer.error and time.monotonic()<end:
     if peer.control_wait or peer.control_next!=last:stable=None;last=peer.control_next
     elif stable is None:stable=time.monotonic()
     elif time.monotonic()-stable>.5:break
     self.stop.wait(.02)
   except (OSError,ValueError,RuntimeError):
    if not self.stop.is_set():self.stop.wait(.5)
   finally:
    if connection:connection.close()
    if signal:signal.close()
    if peer:peer.close()
    with self.lock:self.live.pop(index,None)
 def names(self):return self.local.names()
 def close(self):
  self.stop.set();self.local.close();self.thread.join(timeout=2)
  with self.lock:live=list(self.live.values())
  for peer,signal in live:signal.close();peer.close()
  for t in self.workers:t.join(timeout=2)
