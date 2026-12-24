"""Receive-only confirmed-input stream. Never participates in GGPO synchrony.

Optional TCP channel works on LAN/Radmin, or with its TCP port forwarded. This
does not claim public Kaillera/FC2 spectator interoperability or NAT traversal.
No ROM is transmitted; viewers must have the same local ROM and emulator.
"""
from pathlib import Path
import socket,threading,secrets,json,struct,time,hashlib,base64,hmac,select
from recordings import ABI,STATE_SIZE,MAX_FRAMES,sha

def exact(sock,n):
 out=bytearray()
 while len(out)<n:
  b=sock.recv(n-len(out))
  if not b:raise EOFError('Se cerró la transmisión del espectador.')
  out.extend(b)
 return bytes(out)
def invitation(ip,port,token):
 import ipaddress
 ip=str(ipaddress.IPv4Address(ip))
 return 'GZOBS1:'+base64.urlsafe_b64encode(json.dumps({'ip':ip,'port':port,'token':token},separators=(',',':')).encode()).decode().rstrip('=')
def parse(code):
 import ipaddress
 if isinstance(code,str)and code.startswith('GZOBS2:'):
  from nat_observers import decode
  return decode(code)
 if not isinstance(code,str)or not code.startswith('GZOBS1:')or len(code)>700:raise ValueError('Pegá la invitación de espectador completa.')
 try:
  text=code[7:];data=json.loads(base64.b64decode(text+'='*(-len(text)%4),altchars=b'-_',validate=True));ip=ipaddress.IPv4Address(data['ip'])
  if set(data)!={'ip','port','token'}or type(data['port'])is not int or not 1024<=data['port']<=65535 or len(data['token'])!=48 or any(c not in'0123456789abcdef'for c in data['token'])or ip.is_multicast or ip.is_unspecified:raise ValueError()
 except (ValueError,KeyError,TypeError):raise ValueError('Invitación de espectador inválida.')from None
 return data
class Host:
 def __init__(self,root,session,rom,port=0,bind='0.0.0.0'):
  self.root=Path(root);self.session=Path(session);self.rom=Path(rom);self.token=secrets.token_hex(24);self.stop=threading.Event();self.lock=threading.Lock();self.clients=set();self.threads=[];self.watchers={}
  self.sock=socket.socket();self.sock.bind((bind,port));self.sock.listen(4);self.sock.settimeout(.2);self.port=self.sock.getsockname()[1];self.error=None
  self.thread=threading.Thread(target=self.accept,daemon=True);self.thread.start()
 def accept(self):
  while not self.stop.is_set():
   try:c,_=self.sock.accept()
   except socket.timeout:continue
   except OSError:break
   with self.lock:
    if len(self.clients)>=4:c.close();continue
    self.clients.add(c)
   t=threading.Thread(target=self.stream,args=(c,),daemon=True);self.threads.append(t);t.start()
 def stream(self,c):
  try:
   c.settimeout(3)
   if not hmac.compare_digest(exact(c,48),self.token.encode()):return
   modern=False;name='Espectador'
   if select.select([c],[],[],.3)[0]:
    n=struct.unpack('<I',exact(c,4))[0]
    if not 1<=n<=256:raise ValueError('Identidad de espectador inválida.')
    hello=json.loads(exact(c,n));name=hello.get('nick','')
    if hello.get('version')!=2 or not isinstance(name,str)or not 1<=len(name)<=24 or not all(x.isprintable()for x in name):raise ValueError('Nick de espectador inválido.')
    modern=True
   with self.lock:self.watchers[c]=name
   initial=(self.session/'initial.gst').read_bytes()
   if len(initial)!=STATE_SIZE or initial[:4]!=b'GST@':raise ValueError('No hay estado inicial de esta partida.')
   meta={'format':'GenZeroSpectator','version':1,'abi':ABI,'rom_sha1':hashlib.sha1(self.rom.read_bytes()).hexdigest(),'exe_sha256':sha((self.root/'assets/emulator/Gens15MHZero.exe').read_bytes()),'state_sha256':sha(initial)}
   meta['version']=2 if modern else 1
   header=json.dumps(meta).encode();c.sendall(struct.pack('<I',len(header))+header+initial);sent=0;last_heartbeat=0;last_roster=None
   while not self.stop.is_set():
    if modern:
     roster=self.names()
     if roster!=last_roster:
      data=json.dumps(roster,ensure_ascii=False).encode();c.sendall(struct.pack('<II',0xfffffffe,len(data))+data);last_roster=roster
     if time.monotonic()-last_heartbeat>1:c.sendall(struct.pack('<I',0xffffffff));last_heartbeat=time.monotonic()
    path=self.session/'record_inputs.bin';available=path.stat().st_size//4 if path.exists()else 0
    # Recorder may confirm one future input. Send only executed frames published
    # by the emulator, and keep live output behind its 30-frame progress marker.
    executed=0;ended=False
    try:executed=int((self.session/'progress.txt').read_text().split()[-1])
    except (OSError,ValueError,IndexError):pass
    if(self.session/'RESULT.json').exists():
     try:
      result=json.loads((self.session/'RESULT.json').read_text());executed=result.get('record_executed_frames',result.get('frames',0));ended=True
     except (OSError,ValueError):pass
    count=min(available,executed,MAX_FRAMES)
    if count>sent:
     n=min(count-sent,600)
     with path.open('rb')as f:f.seek(sent*4);data=f.read(n*4)
     if len(data)!=n*4:raise ValueError('Registro de entradas incompleto.')
     c.sendall(struct.pack('<I',len(data))+data);sent+=n
    elif ended:c.sendall(struct.pack('<I',0));break
    else:self.stop.wait(.03)
  except (OSError,ValueError,EOFError)as e:self.error=str(e)
  finally:
   with self.lock:self.clients.discard(c);self.watchers.pop(c,None)
   c.close()
 def names(self):
  with self.lock:return list(self.watchers.values())
 def close(self):
  self.stop.set();self.sock.close()
  with self.lock:clients=list(self.clients)
  for c in clients:
   try:c.shutdown(socket.SHUT_RDWR)
   except OSError:pass
   c.close()
  self.thread.join(timeout=1)
class Receiver:
 def __init__(self,code,directory,rom,exe,nick='Espectador',*,nat_options=None):
  if not isinstance(nick,str)or not 1<=len(nick)<=24 or not all(c.isprintable()for c in nick):raise ValueError('Nick de espectador inválido.')
  self.nat_options=nat_options or{};self.nat_connection=None;self.nick=nick;self.watchers=[];self.finished=False;self.peer=parse(code)if not(nat_options and code.startswith('GZOBS2:'))else __import__('nat_observers').decode(code,nat_options.get('allow_loopback',False));self.directory=Path(directory);self.rom=Path(rom);self.exe=Path(exe);self.stop=threading.Event();self.ready=threading.Event();self.error=None;self.frames=0;self.sock=None
  self.directory.mkdir(parents=True,exist_ok=True);self.thread=threading.Thread(target=self.receive,daemon=True);self.thread.start()
 def receive(self):
  try:
   if 'nat'in self.peer:
    from nat_observers import Connection
    self.nat_connection=Connection(self.peer['nat'],self.nick,self.stop,**self.nat_options);connection=self.nat_connection.connect()
   else:connection=socket.create_connection((self.peer['ip'],self.peer['port']),timeout=5)
   with connection as c:
    self.sock=c;c.settimeout(15);hello=json.dumps({'version':2,'nick':self.nick},ensure_ascii=False).encode();c.sendall(self.peer['token'].encode()+struct.pack('<I',len(hello))+hello);size=struct.unpack('<I',exact(c,4))[0]
    if not 1<=size<=8192:raise ValueError('Cabecera inválida.')
    meta=json.loads(exact(c,size));state=exact(c,STATE_SIZE)
    if meta.get('format')!='GenZeroSpectator'or meta.get('version')not in(1,2) or meta.get('abi')!=ABI or meta.get('rom_sha1')!=hashlib.sha1(self.rom.read_bytes()).hexdigest()or meta.get('exe_sha256')!=sha(self.exe.read_bytes())or meta.get('state_sha256')!=sha(state)or state[:4]!=b'GST@':raise ValueError('ROM, estado o emulador distintos de los del anfitrión.')
    (self.directory/'game.gs1').write_bytes(state)
    with(self.directory/'inputs.bin').open('wb')as f:
     self.ready.set()
     while not self.stop.is_set():
      size=struct.unpack('<I',exact(c,4))[0]
      if size in(0xfffffffe,0xffffffff)and meta['version']==2:
       if size==0xfffffffe:
        n=struct.unpack('<I',exact(c,4))[0]
        if not 1<=n<=4096:raise ValueError('Lista de espectadores inválida.')
        names=json.loads(exact(c,n))
        if not isinstance(names,list)or len(names)>4 or any(not isinstance(s,str)or not 1<=len(s)<=24 or not all(x.isprintable()for x in s)for s in names):raise ValueError('Lista de espectadores inválida.')
        self.watchers=names
       continue
      if size==0:break
      if size%4 or not 4<=size<=2400 or self.frames+size//4>MAX_FRAMES:raise ValueError('Entradas de espectador inválidas.')
      data=exact(c,size)
      if any(a>4095 or b>4095 for a,b in struct.iter_unpack('<HH',data)):raise ValueError('Mandos fuera de rango.')
      f.write(data);f.flush();self.frames+=size//4
    self.finished=True;(self.directory/'STREAM_END.txt').write_text('complete stream')
  except Exception as e:
   if not self.stop.is_set():self.error=str(e);(self.directory/'STREAM_ERROR.txt').write_text(str(e),encoding='utf-8')
  finally:
   self.sock=None
   if self.nat_connection:self.nat_connection.close();self.nat_connection=None
 def close(self):
  self.stop.set()
  if self.sock:
   try:self.sock.shutdown(socket.SHUT_RDWR)
   except OSError:pass
  self.thread.join(timeout=1)
