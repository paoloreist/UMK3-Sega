from urllib.parse import urlsplit,unquote
import re
def parse(uri):
 if isinstance(uri,str)and uri.startswith("fcade://stream/"):
  from observer_routes import fightcade_stream
  fightcade_stream(uri);return uri
 if uri in ('fcade://play/fbneo/md_umk3u','fcade://training/fbneo/md_umk3u'):return uri
 prefix='fcade://served/fbneo/md_umk3u/'
 if not isinstance(uri,str)or not uri.startswith(prefix)or len(uri)>512 or any(c.isspace()or ord(c)<32 for c in uri):raise ValueError('Elegí Ultimate Mortal Kombat 3 Genesis USA en Fightcade.')
 from backend05 import request
 request('quark:served,md_umk3u,'+uri[len(prefix):],False)
 return uri
def local_kind(uri):
 if uri=='fcade://play/fbneo/md_umk3u':return 'play'
 if uri=='fcade://training/fbneo/md_umk3u':return 'training-local-only'
 return None
