"""Normalize numeric URI fields without logging account or match identifiers."""
from pathlib import Path
import json,re
def integer(value,name,optional=False):
 if not isinstance(value,str)or len(value)>32:raise ValueError(name+' inválido.')
 if optional and value.lower()in('','null','undefined','false'):return 0
 if re.fullmatch(r'\+?\d{1,5}(?:\.0{1,8})?',value):return int(value.split('.')[0])
 raise ValueError(name+' no reconocido: '+repr(value))

def numeric_controls(port,delay,ranked,root):
 try:
  p=integer(port,'Puerto');d=integer(delay,'Retraso de entrada',True);r=integer(ranked,'Modo ranked',True)
  if not 1024<=p<=65535:raise ValueError('Puerto fuera de rango.')
  if not 0<=d<=15:raise ValueError('Retraso de entrada fuera de rango (0 a 15).')
  if not 0<=r<=99:raise ValueError('Modo ranked fuera de rango.')
  return p,d,r
 except ValueError:
  path=Path(root)/'fc2_data';path.mkdir(parents=True,exist_ok=True)
  (path/'served_fields_error.json').write_text(json.dumps({'port':str(port)[:32],'delay':str(delay)[:32],'ranked':str(ranked)[:32]}),encoding='utf-8')
  raise
