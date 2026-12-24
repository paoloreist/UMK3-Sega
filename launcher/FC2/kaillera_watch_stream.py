"""One auxiliary Kaillera room, independent of the two active players.

Each auxiliary room serves one viewer; PublisherPool provides four independent slots. Reliability/latency here affects only viewing;
the publisher never waits on the emulator or participates in its input barrier.
"""
from pathlib import Path
import threading,time,struct,zlib,json,hashlib,uuid,collections,re
from kaillera_watch_wire import Client
FRAME=192;PAYLOAD=172;STATE_SIZE=213889;MAX_FRAMES=5184000
def sha(b):return hashlib.sha256(b).hexdigest()
def packet(kind,seq,ack,data=b''):
 if len(data)>PAYLOAD:raise ValueError('TV payload too large')
 head=(struct.pack('<4sBIIH',b'GZTV',kind,seq,ack,len(data))+data).ljust(188,b'\0')
 return head+struct.pack('<I',zlib.crc32(head)&0xffffffff)
def unpack(data):
 if len(data)!=FRAME or data[:4]!=b'GZTV'or zlib.crc32(data[:188])&0xffffffff!=struct.unpack_from('<I',data,188)[0]:return None
 _,kind,seq,ack,size=struct.unpack_from('<4sBIIH',data)
 if size>PAYLOAD:raise ValueError('TV payload invalid')
 return kind,seq,ack,data[15:15+size]
class TVDecoder:
 """Read one player lane, including packets split over two server values."""
 def __init__(self):
  self.previous=b''
 def receive(self,value):
  result=unpack(value)
  if result is not None:
   self.previous=b''
   return result
  previous=self.previous
  self.previous=value
  if not previous:return None
  pair=previous+value
  start=pair.find(b'GZTV',1,FRAME)
  while start!=-1:
   result=unpack(pair[start:start+FRAME])
   if result is not None:return result
   start=pair.find(b'GZTV',start+1,FRAME)
  return None
class Publisher:
 def __init__(self,root,endpoint,nick,session,rom,*,match=None,slot=1):
  self.root=Path(root);self.endpoint=endpoint;self.nick=nick;self.session=Path(session);self.rom=Path(rom);self.stop=threading.Event();self.client=None;self.error=None;self.status='Conectando observación a Kaillera';self.game_id=None;self.finished=False;self.match=match;self.slot=slot;self.occupied=False;self.viewer_name=None;self.roster=[]
  self.thread=threading.Thread(target=self.run,daemon=True);self.thread.start()
 def state_chunks(self):
  raw=(self.session/'initial.gst').read_bytes()
  if len(raw)!=STATE_SIZE or raw[:4]!=b'GST@':raise ValueError('El estado inicial de GenZero está incompleto.')
  meta={'format':'GenZeroKailleraTV','version':1,'rom_sha1':hashlib.sha1(self.rom.read_bytes()).hexdigest(),'exe_sha256':sha((self.root/'assets/emulator/Gens15MHZero.exe').read_bytes()),'state_sha256':sha(raw),'state_size':STATE_SIZE}
  header=json.dumps(meta).encode();compressed=zlib.compress(raw,6);blob=struct.pack('<I',len(header))+header+struct.pack('<I',len(compressed))+compressed
  for at in range(0,len(blob),PAYLOAD):yield 1,blob[at:at+PAYLOAD]
 def source(self):
  yield from self.state_chunks();sent=0;roster_sent=None
  while not self.stop.is_set():
   if self.match and self.roster!=roster_sent:
    roster_sent=list(self.roster);blob=json.dumps(roster_sent,ensure_ascii=False).encode()
    for at in range(0,len(blob),PAYLOAD-4):yield 4,struct.pack('<HH',at,len(blob))+blob[at:at+PAYLOAD-4]
   path=self.session/'record_inputs.bin';available=path.stat().st_size//4 if path.exists()else 0;executed=0;ended=False
   try:executed=int((self.session/'progress.txt').read_text().split()[-1])
   except (OSError,ValueError,IndexError):pass
   try:
    result=json.loads((self.session/'RESULT.json').read_text());executed=result.get('record_executed_frames',result.get('frames',0));ended=True
   except (OSError,ValueError):pass
   frames=min(available,executed,MAX_FRAMES)
   if frames>sent:
    count=min(frames-sent,PAYLOAD//4)
    with path.open('rb')as f:f.seek(sent*4);data=f.read(count*4)
    if len(data)!=count*4:raise ValueError('Confirmed inputs truncated')
    sent+=count;yield 2,data
   elif ended:yield 3,struct.pack('<I',sent);return
   else:yield 0,b''
 def run(self):
  try:
   c=self.client=Client(self.endpoint,(self.nick[:22]+'[TV'+str(self.slot)+']')[:31])
   if self.stop.is_set():return
   c.connect()
   if self.stop.is_set():return
   name=('GZ44TV '+hashlib.sha1(self.rom.read_bytes()).hexdigest()+' '+self.match+' '+str(self.slot))if self.match else('GZ42TV '+hashlib.sha1(self.rom.read_bytes()).hexdigest()+' '+uuid.uuid4().hex[:8]);c.create(name)
   until=time.monotonic()+8
   while c.game_id is None and not self.stop.is_set()and time.monotonic()<until:c.poll()
   if c.game_id is None:raise ValueError('Kaillera no creó la sala de observación.')
   self.game_id=c.game_id;self.status='Disponible para mirar desde este servidor Kaillera';started=False
   while not self.stop.is_set()and not c.active:
    c.poll()
    if not started and c.games.get(c.game_id,{}).get('current',1)>=2:self.occupied=True;c.start();started=True
   if self.stop.is_set():return
   if c.role!=1 or c.count!=2:raise ValueError('El canal de observación está ocupado.')
   self.status='Transmitiendo por el servidor Kaillera';source=iter(self.source());seq=1;acknowledged=0;pending=collections.OrderedDict();end_seq=None
   decoder=TVDecoder()
   def values(raw):
    nonlocal acknowledged
    if len(raw)%(FRAME*2):raise ValueError('TV group size mismatch')
    for at in range(0,len(raw),FRAME*2):
     decoded=decoder.receive(raw[at+FRAME:at+FRAME*2])
     if decoded:
      acknowledged=max(acknowledged,decoded[2])
      if self.match and decoded[3]:
       name=decoded[3].decode('utf-8')
       if not 1<=len(name)<=24 or not all(c.isprintable()for c in name):raise ValueError('TV viewer name invalid')
       self.viewer_name=name
   c.on_values=values
   while not self.stop.is_set():
    if not c.active:self.status='El espectador salió de la observación';break
    for old in list(pending):
     if old<=acknowledged:del pending[old]
    if end_seq and acknowledged>=end_seq:self.finished=True;self.status='Transmisión terminada';break
    if len(pending)<16 and end_seq is None:
     kind,data=next(source)
     if kind==0:current=next(iter(pending.values()),packet(0,0,0))
     else:
      current=packet(kind,seq,0,data);pending[seq]=current
      if kind==3:end_seq=seq
      seq+=1
    else:current=next(iter(pending.values()),packet(0,0,0))
    began=time.monotonic();c.values(current);c.poll()
    self.sequence=seq;self.acknowledged=acknowledged
    self.stop.wait(max(0,1/60-(time.monotonic()-began)))
  except Exception as e:
   if not self.stop.is_set():self.error=str(e);self.status=self.error
  finally:
   if self.client:self.client.close()
 def close(self):
  self.stop.set()
  if self.client:self.client.close()
  self.thread.join(timeout=2)
class Receiver:
 def __init__(self,client,game,directory,rom,exe):
  self.client=client;self.game=game;self.directory=Path(directory);self.directory.mkdir(parents=True,exist_ok=True);self.rom=Path(rom);self.exe=Path(exe);self.stop=threading.Event();self.ready=threading.Event();self.error=None;self.frames=0;self.ack=0;self.header=bytearray();self.file=None;self.finished=False;self.pending={};self.watchers=[];self.roster_bytes=bytearray();self.roster_size=0
  self.thread=threading.Thread(target=self.run,daemon=True);self.thread.start()
 def consume(self,kind,data):
  if kind==1:
   if self.ready.is_set()or len(self.header)+len(data)>STATE_SIZE+16384:raise ValueError('TV header oversized or repeated')
   self.header.extend(data)
   if len(self.header)<4:return
   size=struct.unpack_from('<I',self.header)[0]
   if not 1<=size<=8192:raise ValueError('TV metadata invalid')
   if len(self.header)<size+8:return
   compressed=struct.unpack_from('<I',self.header,size+4)[0];total=size+8+compressed
   if not 1<=compressed<=STATE_SIZE:raise ValueError('TV state size invalid')
   if len(self.header)<total:return
   if len(self.header)!=total:raise ValueError('TV trailing state data')
   meta=json.loads(self.header[4:size+4]);dec=zlib.decompressobj();raw=dec.decompress(bytes(self.header[size+8:]),STATE_SIZE+1)
   if not dec.eof or dec.unused_data or len(raw)!=STATE_SIZE or raw[:4]!=b'GST@':raise ValueError('TV state invalid')
   if meta.get('format')!='GenZeroKailleraTV'or meta.get('version')!=1 or meta.get('rom_sha1')!=hashlib.sha1(self.rom.read_bytes()).hexdigest()or meta.get('exe_sha256')!=sha(self.exe.read_bytes())or meta.get('state_sha256')!=sha(raw):raise ValueError('ROM o versión distinta de la partida de Kaillera.')
   (self.directory/'game.gs1').write_bytes(raw);self.file=(self.directory/'inputs.bin').open('wb');self.ready.set()
  elif kind==2:
   if not self.file or len(data)%4 or self.frames+len(data)//4>MAX_FRAMES:raise ValueError('TV inputs invalid')
   if any(a>4095 or b>4095 for a,b in struct.iter_unpack('<HH',data)):raise ValueError('TV pad invalid')
   self.file.write(data);self.file.flush();self.frames+=len(data)//4
  elif kind==4:
   if len(data)<5:raise ValueError('TV roster fragment invalid')
   at,total=struct.unpack('<HH',data[:4])
   if at==0:self.roster_bytes=bytearray();self.roster_size=total
   if not 1<=total<=4096 or total!=self.roster_size or at!=len(self.roster_bytes)or at+len(data)-4>total:raise ValueError('TV roster fragment invalid')
   self.roster_bytes.extend(data[4:])
   if len(self.roster_bytes)<total:return
   names=json.loads(self.roster_bytes)
   if not isinstance(names,list)or len(names)>4 or any(not isinstance(n,str)or not 1<=len(n)<=24 or not all(c.isprintable()for c in n)for n in names):raise ValueError('TV roster invalid')
   self.watchers=names
  elif kind==3:
   if len(data)!=4 or struct.unpack('<I',data)[0]!=self.frames:raise ValueError('TV final frame count invalid')
   if self.file:self.file.close();self.file=None
   (self.directory/'STREAM_END.txt').write_text('Kaillera observer stream ended');self.finished=True
  else:raise ValueError('TV record invalid')
 def run(self):
  try:
   c=self.client;until=time.monotonic()+5
   while self.game not in c.games and not self.stop.is_set()and time.monotonic()<until:c.poll()
   c.join(self.game);until=time.monotonic()+15
   while not c.active and not self.stop.is_set()and time.monotonic()<until:c.poll()
   if not c.active:raise TimeoutError('El anfitrión no inició la observación Kaillera.')
   if c.role!=2 or c.count!=2:raise ValueError('Sala de observación ocupada.')
   self.last_seen=time.monotonic()
   decoder=TVDecoder()
   def values(raw):
    if len(raw)%(FRAME*2):raise ValueError('TV group size mismatch')
    for at in range(0,len(raw),FRAME*2):
     decoded=decoder.receive(raw[at:at+FRAME])
     if decoded:
      self.last_seen=time.monotonic()
      kind,seq,_,data=decoded
      if self.ack<seq<=self.ack+64:self.pending.setdefault(seq,(kind,data))
      while self.ack+1 in self.pending:
       kind,data=self.pending.pop(self.ack+1);self.consume(kind,data);self.ack+=1
   c.on_values=values;deadline=time.monotonic()+30
   while not self.stop.is_set():
    began=time.monotonic();c.values(packet(0,0,self.ack,re.sub(r'\[Mira[0-9a-f]{4}\]$','',c.nick)[:24].encode('utf-8')));before=self.ack;c.poll()
    if self.ack!=before or self.last_seen>deadline-30:deadline=time.monotonic()+30
    if self.finished:
     # Deliver the final ACK before leaving this auxiliary room.
     for _ in range(3):c.values(packet(0,0,self.ack));c.poll()
     break
    if time.monotonic()>deadline:raise TimeoutError('Kaillera dejó de enviar la observación.')
    self.stop.wait(max(0,1/60-(time.monotonic()-began)))
  except Exception as e:
   if not self.stop.is_set():self.error=str(e);(self.directory/'STREAM_ERROR.txt').write_text(str(e),encoding='utf-8')
  finally:
   if self.file:self.file.close();self.file=None
   self.client.close()
 def close(self):self.stop.set();self.thread.join(timeout=2)

class PublisherPool:
 """Independent two-client rooms permit late joins without restarting viewers.

 No emulator calls or player input barriers. Limits apply to viewers, not game
 players. A rejected spare connection never closes a healthy observation room.
 """
 def __init__(self,root,endpoint,nick,session,rom,limit=4):
  if type(limit)is not int or not 1<=limit<=4:raise ValueError('TV limit invalid')
  self.root=root;self.endpoint=endpoint;self.nick=nick;self.session=Path(session);self.rom=rom;self.limit=limit;self.match=uuid.uuid4().hex;self.slots={};self.next_retry=0;self.error=None;self.closed=False;self.status='Preparando observación Kaillera';self.failures=0
  try:
   match=json.loads((self.session/'CONTINUITY.json').read_text()).get('id')
   if isinstance(match,str)and re.fullmatch('[0-9a-f]{32}',match):self.match=match
  except (OSError,ValueError):pass
  self.poll()
 def poll(self):
  if self.closed:return
  for slot,p in list(self.slots.items()):
   if not p.thread.is_alive():
    if p.error:self.error=p.error;self.failures+=1;self.next_retry=time.monotonic()+min(60,5*self.failures)
    p.close();del self.slots[slot]
  active=sum(p.occupied for p in self.slots.values());waiting=any(not p.occupied for p in self.slots.values())
  # Keep one discoverable spare. Kaillera forbids joining a running room.
  if not waiting and len(self.slots)<self.limit and time.monotonic()>=self.next_retry:
   slot=next(i for i in range(1,self.limit+1)if i not in self.slots)
   self.slots[slot]=Publisher(self.root,self.endpoint,self.nick,self.session,self.rom,match=self.match,slot=slot)
  names=[p.viewer_name or 'Espectador'for p in self.slots.values()if p.occupied]
  for p in self.slots.values():p.roster=names
  self.status=f'Espectadores Kaillera: {active}/{self.limit}'+(' · '+', '.join(names)if names else'')
  if self.error:self.status+=' · No se pudo abrir otro canal: '+self.error
  elif active<self.limit:self.status+=' · Disponible para mirar'
  else:self.status+=' · Todos los lugares ocupados'
 def close(self):
  self.closed=True
  for p in self.slots.values():p.close()
  self.slots.clear()
