"""Bounded invitations carried in Kaillera game chat; never trusted as commands."""
import base64,hashlib,ipaddress,json,re,secrets,time
PREFIX='GZRB34:'
def build_id(identity):return hashlib.sha256(json.dumps(identity,sort_keys=True,separators=(',',':')).encode()).hexdigest()[:24]
def validate(value,rom,build,allow_loopback=False):
 if not isinstance(value,dict)or set(value)!=set(('v','id','rom','build','mode','address','port','code')):raise ValueError('Invitación Kaillera inválida.')
 if value['v']!=34 or value['rom']!=rom or value['build']!=build:raise ValueError('La invitación requiere el mismo GenZero34 y la misma ROM.')
 if not isinstance(value['id'],str)or not re.fullmatch('[0-9a-f]{16}',value['id']):raise ValueError('Identificador inválido.')
 if type(value['port'])is not int or not 1024<=value['port']<=65535:raise ValueError('Puerto inválido.')
 if value['mode']=='direct':
  ip=ipaddress.IPv4Address(value['address'])
  if ip.is_unspecified or ip.is_multicast or int(ip)==0xffffffff or(ip.is_loopback and not allow_loopback):raise ValueError('IP del anfitrión no válida para esta conexión.')
  if value['code']!='':raise ValueError('Código inesperado para P2P.')
 elif value['mode']=='service':
  from online_lobby import endpoint
  host,port,tls=endpoint(value['address'])
  if not tls and not allow_loopback:raise ValueError('El servidor debe usar TLS.')
  if port!=value['port']or not re.fullmatch('[0-9A-F]{16}',value['code']):raise ValueError('Código del servidor inválido.')
 elif value['mode']=='radmin':
  if value['address']!='' or not isinstance(value['code'],str) or not re.fullmatch(r'[0-9a-fA-F]{32}:[1-9][0-9]{0,19}',value['code']):
   raise ValueError('Usá la misma versión de GenZero y conectá Radmin antes de entrar.')
  if int(value['code'].split(':')[1]) >= 1 << 64:raise ValueError('Identificador del anfitrión inválido.')
 else:raise ValueError('Transporte no admitido.')
 return dict(value)
def create(rom,build,mode,address,port,code=''):
 return {'v':34,'id':secrets.token_hex(8),'rom':rom,'build':build,'mode':mode,'address':address,'port':port,'code':code}
def encode(value):
 raw=json.dumps(value,separators=(',',':'),ensure_ascii=True).encode()
 if len(raw)>3200:raise ValueError('Invitación demasiado grande.')
 body=base64.urlsafe_b64encode(raw).decode();parts=[body[i:i+140]for i in range(0,len(body),140)]
 if len(parts)>32:raise ValueError('La invitación es demasiado larga.')
 return [PREFIX+value['id']+':'+str(i+1)+'/'+str(len(parts))+':'+part for i,part in enumerate(parts)]
class Receiver:
 def __init__(self):self.pending={};self.seen={}
 def receive(self,nick,text):
  now=time.monotonic();self.pending={k:v for k,v in self.pending.items()if now-v['at']<20};self.seen={k:t for k,t in self.seen.items()if now-t<300}
  if not isinstance(text,str)or len(text)>250 or not text.startswith(PREFIX):return None
  match=re.fullmatch(r'GZRB34:([0-9a-f]{16}):([1-9][0-9]?)/([1-9][0-9]?):([A-Za-z0-9_=\-]+)',text)
  if not match:return None
  token,index,count,body=match.groups();index,count=int(index),int(count)
  if index>count or count>32:return None
  key=(nick[:64],token)
  if key in self.seen:return None
  if key not in self.pending:
   if len(self.pending)>=4:return None
   self.pending[key]={'at':now,'count':count,'parts':{}}
  state=self.pending[key]
  if count!=state['count']:return None
  if index in state['parts']and state['parts'][index]!=body:return None
  state['parts'][index]=body
  if len(state['parts'])!=count:return None
  del self.pending[key];raw=base64.b64decode(''.join(state['parts'][i]for i in range(1,count+1)),altchars=b'-_',validate=True)
  if len(raw)>3200:raise ValueError('Invitación demasiado grande.')
  value=json.loads(raw)
  if not isinstance(value,dict)or value.get('id')!=token:raise ValueError('Identificador de invitación no coincide.')
  if len(self.seen)>=64:self.seen.pop(next(iter(self.seen)))
  self.seen[key]=now;return value
