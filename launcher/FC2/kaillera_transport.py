"""Own bounded GGPO-over-Kaillera stream; no sockets to the remote player.

The fixed-size per-player values are opaque game inputs to an unchanged
Kaillera server. The native SDK runs outside emulation, including its waits.
"""
import collections,json,select,socket,struct,threading,time,zlib
FRAME=192;HEADER=24;MAX_DATAGRAM=4096;MAX_QUEUE=256*1024
MAX_SHIFTED_VALUES=16
class Transport:
 def __init__(self,emulator_port,on_meta=lambda m:None):
  if type(emulator_port)is not int or not 1024<=emulator_port<=65535:raise ValueError('Puerto local inválido')
  self.socket=socket.socket(socket.AF_INET,socket.SOCK_DGRAM);self.socket.bind(('127.0.0.1',0));self.socket.settimeout(.1)
  # A peer can finish booting first and send GGPO sync before our emulator
  # binds its local port. Windows reports that ICMP refusal on the next recv;
  # it must not kill the tunnel. GGPO retries its synchronization datagrams.
  if hasattr(socket,'SIO_UDP_CONNRESET'):self.socket.ioctl(socket.SIO_UDP_CONNRESET,False)
  self.endpoint=('127.0.0.1',emulator_port);self.port=self.socket.getsockname()[1];self.on_meta=on_meta
  self.lock=threading.Lock();self.queue=bytearray();self.incoming=bytearray();self.base=0;self.cursor=0;self.received=0;self.pending={};self.packet_sequence=0;self.resend_at=time.monotonic()+.25;self.stop=threading.Event();self.error=None
  self.stats={'udp_from_emulator':0,'udp_to_emulator':0,'UDP_bytes_in':0,'UDP_bytes_out':0,'kaillera_values_sent':0,'kaillera_values_received':0,'meta_sent':0,'meta_received':0,'peak_queue':0,'warmup_values':0,'duplicates':0,'resend_rounds':0,'remote_sockets':0}
  self.consecutive_shifted=0;self.peer_verified=False;self.previous_shifted=b''
  self.stats['shifted_values_recovered']=0
  self.stats['shifted_values_dropped']=0
  self.thread=threading.Thread(target=self.read_udp,daemon=True);self.thread.start()
 def enqueue(self,kind,data):
  if len(data)>MAX_DATAGRAM:raise ValueError('Paquete demasiado grande')
  with self.lock:
   if len(self.queue)+len(data)+3>MAX_QUEUE:raise RuntimeError('El servidor Kaillera no alcanza el ritmo del juego')
   self.queue+=kind+struct.pack('<H',len(data))+data;self.stats['peak_queue']=max(self.stats['peak_queue'],len(self.queue))
 def meta(self,message):
  data=json.dumps(message,separators=(',',':'),ensure_ascii=True).encode('ascii');self.enqueue(b'M',data);self.stats['meta_sent']+=1
 def read_udp(self):
  try:
   while not self.stop.is_set():
    try:data,address=self.socket.recvfrom(MAX_DATAGRAM+1)
    except socket.timeout:continue
    except OSError as e:
     if getattr(e,'winerror',None)==10054:continue
     raise
    if address!=self.endpoint:raise ValueError('Datagrama de un origen local inesperado')
    self.enqueue(b'U',data);self.stats['udp_from_emulator']+=1;self.stats['UDP_bytes_in']+=len(data)
  except OSError:
   if not self.stop.is_set():self.error='Socket local cerrado inesperadamente'
  except Exception as e:self.error=str(e)
 def outgoing(self):
  if self.error:raise RuntimeError(self.error)
  with self.lock:
   now=time.monotonic()
   if now>=self.resend_at:
    if self.queue:self.cursor=self.base;self.stats['resend_rounds']+=1
    self.resend_at=now+.25
   self.cursor=max(self.cursor,self.base);offset=self.cursor
   start=offset-self.base;data=bytes(self.queue[start:start+FRAME-HEADER]);self.cursor+=len(data)
  self.stats['kaillera_values_sent']+=1
  # Keep every value distinct, including idle ticks. Some legacy client/server
  # cache combinations recycle stale idle values after long lobby waits.
  sequence=self.packet_sequence;self.packet_sequence=(sequence+1)&0xffffffff
  return struct.pack('<4sIIIHHI',b'GZK1',offset,self.received,sequence,len(data),1,zlib.crc32(data))+data+b'\0'*(FRAME-HEADER-len(data))
 def receive(self,frame):
  if len(frame)!=FRAME:raise ValueError('Tamaño de valores remoto diferente')
  if not any(frame):
   self.previous_shifted=b'';self.stats['warmup_values']+=1;return
  if not frame.startswith(b'GZK1'):
   # A server retaining 1024 bytes per player can drop part of a 192-byte
   # value. Keep at most one fragment to establish our wire format. This
   # establishes framing only; identity, ROM and state are checked separately.
   if b'GZK1' not in frame[1:]:
    raise ValueError('El otro cliente no usa este transporte GenZero')
   previous=self.previous_shifted
   self.previous_shifted=frame
   complete=None
   if previous:
    pair=previous+frame
    start=pair.find(b'GZK1',1,FRAME)
    while start!=-1:
     candidate=pair[start:start+FRAME]
     _,_,_,_,size,version,crc=struct.unpack_from('<4sIIIHHI',candidate)
     if version==1 and size<=FRAME-HEADER and not any(candidate[HEADER+size:]) and zlib.crc32(candidate[HEADER:HEADER+size])==crc:
      complete=candidate;break
     start=pair.find(b'GZK1',start+1,FRAME)
   if complete is None:
    if self.consecutive_shifted and not self.peer_verified and not self.stats['kaillera_values_received']:
     raise ValueError('El otro cliente no usa este transporte GenZero')
    if self.consecutive_shifted>=MAX_SHIFTED_VALUES:
     raise ValueError('El servidor Kaillera devolvió valores desalineados repetidamente.')
    self.consecutive_shifted+=1;self.stats['shifted_values_dropped']+=1;return
   self.stats['shifted_values_recovered']+=1
   frame=complete
  else:self.previous_shifted=b''
  magic,offset,ack,sequence,length,version,crc=struct.unpack_from('<4sIIIHHI',frame)
  if magic!=b'GZK1'or version!=1 or length>FRAME-HEADER:raise ValueError('El otro cliente no usa este transporte GenZero')
  data=frame[HEADER:HEADER+length]
  if zlib.crc32(data)!=crc:raise ValueError('Integridad de transporte incorrecta')
  with self.lock:
   if ack>self.base+len(self.queue):raise ValueError('Confirmación remota fuera del flujo')
   if ack>self.base:
    del self.queue[:ack-self.base];self.base=ack
  self.consecutive_shifted=0
  self.stats['kaillera_values_received']+=1
  if offset>self.received+MAX_QUEUE:raise ValueError('Offset remoto fuera de ventana')
  if data:
   if offset+len(data)<=self.received:self.stats['duplicates']+=1
   elif offset<=self.received:
    data=data[self.received-offset:];self.incoming+=data;self.received+=len(data)
   else:
    self.pending[offset]=data
    if sum(map(len,self.pending.values()))>MAX_QUEUE:raise ValueError('Reordenamiento remoto excesivo')
   for at in sorted(list(self.pending)):
    part=self.pending[at]
    if at>self.received:break
    del self.pending[at]
    if at+len(part)>self.received:part=part[self.received-at:];self.incoming+=part;self.received+=len(part)
  if len(self.incoming)>MAX_QUEUE:raise ValueError('Cola remota demasiado grande')
  while len(self.incoming)>=3:
   kind=self.incoming[:1];size=struct.unpack_from('<H',self.incoming,1)[0]
   if size>MAX_DATAGRAM or kind not in(b'U',b'M'):raise ValueError('Registro remoto inválido')
   if len(self.incoming)<3+size:break
   payload=bytes(self.incoming[3:3+size]);del self.incoming[:3+size]
   if kind==b'U':
    self.socket.sendto(payload,self.endpoint);self.stats['udp_to_emulator']+=1;self.stats['UDP_bytes_out']+=size
   else:
    message=json.loads(payload.decode('ascii'))
    if not isinstance(message,dict):raise ValueError('Control de sesión inválido')
    self.stats['meta_received']+=1;self.on_meta(message)
 def close(self):
  self.stop.set();self.socket.close();self.thread.join(2)
