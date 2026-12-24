"""One shareable invitation; metadata only. Existing wire protocol stays intact."""
import base64,binascii,ipaddress,json,re
from online_lobby import endpoint
PREFIX='GZ-SALA-'

def address(value):
 ip=ipaddress.IPv4Address(value)
 if ip.is_unspecified or ip.is_multicast or int(ip)==0xffffffff:raise ValueError('La invitación no tiene una IP válida.')
 return str(ip)

def validate(data):
 if not isinstance(data,dict)or data.get('v')!=1:raise ValueError('Versión de invitación desconocida.')
 if data.get('kind')=='direct' and set(data)=={'v','kind','ip','port'}:
  address(data['ip'])
  if type(data['port'])is not int or not 1024<=data['port']<=65535:raise ValueError('Puerto inválido en la invitación.')
 elif data.get('kind')=='nat':
  from nat_signal import ticket
  ticket(data)
 elif data.get('kind')=='service' and set(data)=={'v','kind','server','code'}:
  if not isinstance(data['server'],str)or len(data['server'])>512:raise ValueError('Servidor inválido.')
  endpoint(data['server'])
  if not isinstance(data['code'],str)or not re.fullmatch('[0-9A-F]{16}',data['code']):raise ValueError('Código de sala inválido.')
 else:raise ValueError('Invitación incompleta o desconocida.')
 return data

def encode(data):
 validate(data)
 return PREFIX+base64.urlsafe_b64encode(json.dumps(data,separators=(',',':')).encode()).decode().rstrip('=')

def decode(text,server='',port=19730):
 if not isinstance(text,str)or not text.strip()or len(text)>8192:raise ValueError('Pegá la invitación completa que te pasó tu amigo.')
 text=text.strip()
 if 'GZ21'in text[:20]:
  from room_invites import parse_radmin
  _,code=parse_radmin(text);return {'kind':'radmin','code':code}
 try:
  if text.startswith(('GZOBS1:','GZOBS2:')):
   from spectators import parse
   parse(text);return {'kind':'observer','code':text}
  if text.startswith(PREFIX):
   raw=text[len(PREFIX):];return validate(json.loads(base64.b64decode(raw+'='*(-len(raw)%4),altchars=b'-_',validate=True)))
  if re.fullmatch('[0-9a-fA-F]{16}',text):return validate({'v':1,'kind':'service','server':server,'code':text.upper()})
  return validate({'v':1,'kind':'direct','ip':address(text),'port':port})
 except (ValueError,TypeError,KeyError,binascii.Error,UnicodeError)as e:
  raise ValueError('Invitación inválida o incompleta. Volvé a copiarla entera desde GenZero. También podés pegar una IP del anfitrión.')from e
