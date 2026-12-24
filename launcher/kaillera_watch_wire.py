"""Isolated Kaillera0.83 client for a separate observation room.

Never joins a normal match or participates in the players' GGPO/barrier.
Protocol fields checked against the bundled EmuLinker-K serializer and local
Kaillera protocol references. No public server is selected by this module.
"""
import socket,struct,time,collections,ipaddress,select
def z(text):
 b=text.encode('cp1252',errors='replace')
 if b'\0'in b or len(b)>127:raise ValueError('Texto Kaillera inválido.')
 return b+b'\0'
class Reader:
 def __init__(self,b):self.b=b;self.i=0
 def take(self,n):
  if n<0 or self.i+n>len(self.b):raise ValueError('Paquete Kaillera truncado.')
  out=self.b[self.i:self.i+n];self.i+=n;return out
 def num(self,fmt):return struct.unpack('<'+fmt,self.take(struct.calcsize('<'+fmt)))[0]
 def text(self):
  end=self.b.find(b'\0',self.i)
  if end<0 or end-self.i>1024:raise ValueError('Texto Kaillera truncado.')
  out=self.b[self.i:end].decode('cp1252',errors='replace');self.i=end+1;return out
class Client:
 def __init__(self,endpoint,nick):
  ipaddress.IPv4Address(endpoint[0]);self.server=endpoint;self.nick=nick[:31];self.app='GenZero42 TV';self.sock=socket.socket(socket.AF_INET,socket.SOCK_DGRAM);self.sock.bind(('0.0.0.0',0));self.sock.settimeout(.1)
  if hasattr(socket,'SIO_UDP_CONNRESET'):self.sock.ioctl(socket.SIO_UDP_CONNRESET,False)
  self.sock.setsockopt(socket.SOL_SOCKET,socket.SO_RCVBUF,1048576);self.sock.settimeout(.02)
  self.peer=None;self.seq=0;self.expected=0;self.pending={};self.recent=collections.deque(maxlen=3);self.last_send=0;self.ready=False;self.games={};self.events=[];self.cache=[];self.role=None;self.count=0;self.active=False;self.game_id=None;self.users=0;self.closed=False
  self.last_server_reply=0
 def connect(self,timeout=8):
  deadline=time.monotonic()+timeout
  while not self.peer and time.monotonic()<deadline:
   began=time.monotonic()
   self.sock.sendto(b'HELLO0.83\0',self.server)
   try:
    data,addr=self.sock.recvfrom(65535)
    if addr[0]==self.server[0]and data.startswith(b'HELLOD00D'):
     self.server_ping_ms=round((time.monotonic()-began)*1000)
     port=int(data[9:].rstrip(b'\0'));assert 1<=port<=65535;self.peer=(addr[0],port)
   except (socket.timeout,ConnectionResetError):pass
  if not self.peer:raise TimeoutError('Kaillera no respondió al canal de observación.')
  self.send(3,z(self.nick)+z(self.app)+b'\x01')
  while not self.ready and time.monotonic()<deadline:self.poll()
  if not self.ready:raise TimeoutError('No se pudo entrar al canal de observación.')
 def send(self,kind,body=b'\0'):
  if len(body)>32000:raise ValueError('Paquete Kaillera demasiado grande.')
  message=struct.pack('<HHB',self.seq,len(body)+1,kind)+body;self.seq=(self.seq+1)&65535;self.recent.append(message)
  self.flush()
 def flush(self):
  if self.peer and self.recent:self.sock.sendto(bytes([len(self.recent)])+b''.join(reversed(self.recent)),self.peer);self.last_send=time.monotonic()
 def poll(self):
  # Drain bounded queued lobby/data datagrams before sending the next TV frame.
  # A single receive per frame accumulates a backlog as viewers enter/leave.
  self.receive()
  for _ in range(31):
   if self.closed or not select.select([self.sock],[],[],0)[0]:break
   self.receive()
 def receive(self):
  try:
   data,peer=self.sock.recvfrom(65535)
   if peer!=self.peer:return
   if not data or data.startswith(b'HELLOD00D'):return
   r=Reader(data);count=r.num('B')
   if count==0:return
   if not 1<=count<=32:raise ValueError('Bundle Kaillera inválido.')
   complete=0
   for _ in range(count):
    # EmuLinker can truncate the last redundant message when its UDP buffer
    # fills. Keep complete messages; a later bundle can fill any sequence gap.
    if len(data)-r.i<5:break
    seq=r.num('H');length=r.num('H')
    if length<1 or length>len(data)-r.i:break
    kind=r.num('B');body=r.take(length-1)
    if ((seq-self.expected)&65535)<1024:self.pending.setdefault(seq,(kind,body))
    complete+=1
   if not complete:return
   # A retransmitted bundle is proof that the session is still reachable,
   # even when the lobby has no new chat, games or players to display.
   self.last_server_reply=time.monotonic()
   while self.expected in self.pending:
    kind,body=self.pending.pop(self.expected);self.expected=(self.expected+1)&65535;self.handle(kind,body)
  except socket.timeout:
   if time.monotonic()-self.last_send>.5:self.flush()
 def handle(self,kind,body):
  self.events.append((kind,len(body)));self.events=self.events[-100:];r=Reader(body)
  if kind==5:self.send(6,b'\0'+struct.pack('<IIII',0,1,2,3))
  elif kind==4:
   r.text();users=r.num('I');games=r.num('I')
   if users>10000 or games>10000:raise ValueError('Lista Kaillera excesiva.')
   self.users=users
   for _ in range(users):r.text();r.take(8)
   for _ in range(games):
    name=r.text();ident=r.num('I');emulator=r.text();owner=r.text();players=r.text();status=r.num('B');self.games[ident]={'id':ident,'name':name,'emulator':emulator,'owner':owner,'players':players,'status':status}
   self.ready=True
  elif kind==10:
   owner=r.text();name=r.text();emulator=r.text();ident=r.num('I');self.games[ident]={'id':ident,'name':name,'emulator':emulator,'owner':owner,'players':'1','status':0}
   if owner==self.nick:self.game_id=ident
  elif kind==16:r.text();self.games.pop(r.num('I'),None)
  elif kind==14:
   r.text();ident=r.num('I');status=r.num('B');current=r.num('B');maximum=r.num('B')
   if ident in self.games:self.games[ident].update(status=status,current=current,players=str(current)+'/'+str(maximum))
  elif kind==17:
   r.text();self.delay=r.num('H');self.role=r.num('B');self.count=r.num('B');self.active=False;self.send(21)
  elif kind==21:
   # EmuLinker-K resets its game data cache before sending AllReady. Values
   # from a previous game can still arrive between Start and this boundary.
   self.cache.clear();self.active=True
  elif kind in (18,19) and not self.active:return
  elif kind==18:
   r.text();size=r.num('H');data=r.take(size)
   self.cache.append(data)
   if len(self.cache)>256:self.cache.pop(0)
   self.on_values(data)
  elif kind==19:
   r.text();at=r.num('B')
   if at>=len(self.cache):raise ValueError('Índice de caché Kaillera inválido.')
   self.on_values(self.cache[at])
  elif kind==22:raise ConnectionError('El servidor rechazó la conexión de observación.')
  elif kind==20:self.active=False
 def on_values(self,data):pass
 def create(self,name):
  if not name.startswith(('GZ42TV ','GZ43TV ','GZ44TV ')):raise ValueError('Sólo salas de observación propias.')
  self.send(10,b'\0'+z(name)+b'\0'+struct.pack('<I',0xffffffff))
 def join(self,game):
  if game not in self.games or not self.games[game]['name'].startswith(('GZ42TV ','GZ43TV ','GZ44TV ')):raise ValueError('Esta no es una sala de observación GenZero.')
  self.send(12,b'\0'+struct.pack('<I',game)+b'\0'+struct.pack('<IHB',0,65535,1));self.game_id=game
 def start(self):self.send(17,b'\0'+struct.pack('<HBB',65535,255,255))
 def values(self,data):self.send(18,b'\0'+struct.pack('<H',len(data))+data)
 def close(self):
  if self.closed:return
  self.closed=True
  try:
   if self.peer:self.send(1,b'\0'+struct.pack('<H',65535)+z('Observación cerrada'))
  except OSError:pass
  self.sock.close()

