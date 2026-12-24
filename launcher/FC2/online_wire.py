"""Authenticated UDP envelope. Shared room key travels only over TLS control."""
import hashlib,hmac,json,struct
HEADER=struct.Struct('!4s16sBBQ');MAGIC=b'GZR1';MAX_PACKET=16384
REGISTER,ADDRESS,PROBE,ACK,DATA=range(5)
class ReplayWindow:
 def __init__(self):self.high=-1;self.seen=set()
 def accept(self,seq):
  if seq in self.seen or seq<self.high-1024:return False
  self.high=max(self.high,seq);self.seen.add(seq)
  if len(self.seen)>2048:self.seen={s for s in self.seen if s>=self.high-1024}
  return True
def packet(room,key,role,kind,sequence,payload=b''):
 if role not in (1,2)or kind not in range(5)or len(payload)>MAX_PACKET-HEADER.size-16:raise ValueError('Invalid tunnel packet')
 body=HEADER.pack(MAGIC,bytes.fromhex(room),role,kind,sequence)+payload
 return body+hmac.new(key,body,hashlib.sha256).digest()[:16]
def unpack(data,key):
 if not HEADER.size+16<=len(data)<=MAX_PACKET:return None
 body,signature=data[:-16],data[-16:]
 if not hmac.compare_digest(hmac.new(key,body,hashlib.sha256).digest()[:16],signature):return None
 magic,room,role,kind,seq=HEADER.unpack(body[:HEADER.size])
 if magic!=MAGIC or role not in (1,2)or kind not in range(5):return None
 return room.hex(),role,kind,seq,body[HEADER.size:]
def encoded(value):return json.dumps(value,separators=(',',':')).encode()+b'\n'
