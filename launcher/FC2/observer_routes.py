"""Isolated next-version routing prototype; not installed in delivered v41.

Fightcade's installed launcher emits stream/<engine>/<game>/<match>,<port>.
No login, publication, account access or remote connection is performed here.
"""
from urllib.parse import urlsplit
import re

def fightcade_stream(uri):
 if not isinstance(uri,str)or len(uri)>512 or any(ord(c)<33 or ord(c)==127 for c in uri):raise ValueError('Orden de espectador inválida.')
 u=urlsplit(uri)
 if u.scheme!='fcade'or u.netloc!='stream'or u.query or u.fragment:raise ValueError('Se esperaba la orden Espectar de Fightcade.')
 parts=u.path.split('/')
 if len(parts)!=4 or parts[0]!=''or parts[1]!='fbneo'or parts[2]!='md_umk3u':raise ValueError('Este adaptador de espectadores es para UMK3 Genesis USA.')
 match=re.fullmatch(r'([A-Za-z0-9_][A-Za-z0-9_.:-]{0,125}),([0-9]{1,5})',parts[3])
 if not match or not 1024<=int(match[2])<=65535:raise ValueError('Identificador o puerto de espectador inválidos.')
 return {'version':1,'role':'spectator','provider':'fightcade','game':'md_umk3u','match_id':match[1],'server_port':int(match[2]),'backend_api':'ggpo_start_streaming','may_submit_input':False,'may_publish_results':False}
