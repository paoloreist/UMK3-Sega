"""Credential-bearing Radmin invitations. Normalize transport formatting only."""
import base64,binascii,json,re
def parse_radmin(text):
 if not isinstance(text,str)or len(text)>8192:raise ValueError('La invitación Radmin es demasiado larga.')
 text=text.strip().lstrip('\ufeff')
 fence=chr(96)*3
 if text.startswith(fence)and text.endswith(fence):text=text[3:-3].strip()
 text=text.strip('"\u0027<> \r\n\t'+chr(96))
 for dash in ('\u2010','\u2011','\u2012','\u2013','\u2014','\u2212'):
  if text.startswith('GZ21'+dash):text='GZ21-'+text[5:];break
 if not text.startswith('GZ21-'):raise ValueError('Para jugar por Radmin pegá la invitación GZ21- de Crear sala → Copiar invitación; el nombre de red o su contraseña no son el código de sala.')
 raw=''.join(text[5:].split())
 if not raw or len(raw)>4096 or not re.fullmatch(r'[A-Za-z0-9_-]+={0,2}',raw):raise ValueError('La invitación Radmin está incompleta o contiene caracteres ajenos. Copiala entera.')
 raw=raw.rstrip('=')
 try:d=json.loads(base64.b64decode(raw+'='*(-len(raw)%4),altchars=b'-_',validate=True))
 except (ValueError,UnicodeError,binascii.Error)as e:raise ValueError('La invitación Radmin está cortada o dañada. Volvé a copiarla desde el anfitrión.')from e
 if not isinstance(d,dict)or set(d)!={'name','password','network_uuid_hex','host_node'}:raise ValueError('El contenido de la invitación Radmin no es válido.')
 from network_store import validate
 validate({'name':d['name'],'password':d['password']})
 if not isinstance(d['network_uuid_hex'],str)or not re.fullmatch('[0-9a-fA-F]{32}',d['network_uuid_hex']):raise ValueError('El identificador de red de esta invitación no es válido.')
 if type(d['host_node'])is not int or not 0<d['host_node']<1<<64:raise ValueError('El identificador del anfitrión de esta invitación no es válido.')
 return d,'GZ21-'+raw
