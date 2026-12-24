"""Owned network credentials, encrypted for the current Windows user only."""
from pathlib import Path
import json,os,re,secrets
if __package__:
    from . import default_network
    from .radmin_backend.protect_profile import protect, unprotect
else:
    import default_network
    from radmin_backend.protect_profile import protect, unprotect

def validate_name(name):
    if not isinstance(name,str) or not 1<=len(name)<=80 or name!=name.strip() or any(not c.isprintable() for c in name):
        raise ValueError("Nombre de red: entre 1 y 80 caracteres, sin espacios al principio o al final.")
    return name

def validate(config):
    if not isinstance(config,dict):raise ValueError('Red inválida.')
    name=config.get('name','');password=config.get('password','')
    validate_name(name)
    if not isinstance(password,str)or not 8<=len(password)<=128 or any(not c.isprintable()for c in password):
        raise ValueError('Contraseña de red: entre 8 y 128 caracteres imprimibles.')
    if type(config.get('create',False))is not bool:raise ValueError('Operación de red inválida.')
    item={'name':name,'password':password,'create':config.get('create',False)}
    network_id=config.get('network_uuid_hex')
    if network_id is not None:
        if not isinstance(network_id,str) or not re.fullmatch('[0-9a-fA-F]{32}',network_id):
            raise ValueError('Identificador de red Radmin inválido.')
        item['network_uuid_hex']=network_id.lower()
    return item

def load(root):
    path=Path(root)/'local/networks.dpapi'
    if not path.exists():
        return [default_network.config()]
    records=json.loads(unprotect(path))
    if not isinstance(records,list)or len(records)>128:raise ValueError('Lista de redes inválida.')
    result=[validate(dict(item,create=False))for item in records]
    return ([default_network.config()] if not any(r["name"]==default_network.NAME for r in result) else [])+result

def _write(root,records):
    path=Path(root)/'local/networks.dpapi';path.parent.mkdir(parents=True,exist_ok=True)
    temporary=path.with_name('networks-'+secrets.token_hex(8)+'.dpapi')
    try:protect(temporary,json.dumps(records,ensure_ascii=False).encode());os.replace(temporary,path)
    finally:
        if temporary.exists():temporary.unlink()

def remove(root,name):
    _write(root,[r for r in load(root)if r['name']!=name])

def save(root,config):
    item=validate(dict(config,create=False));records=load(root)
    if 'network_uuid_hex' not in item:
        previous=next((r for r in records if r['name']==item['name'] and r['password']==item['password']),{})
        if 'network_uuid_hex' in previous:item['network_uuid_hex']=previous['network_uuid_hex']
    records=[r for r in records if r['name']!=item['name']]
    if len(records)>=128:raise ValueError('Límite de 128 redes guardadas. No se creó un archivo nuevo.')
    records.append(item);path=Path(root)/'local/networks.dpapi';path.parent.mkdir(exist_ok=True)
    temporary=path.with_name('networks-'+secrets.token_hex(8)+'.dpapi')
    try:protect(temporary,json.dumps(records,ensure_ascii=False).encode());os.replace(temporary,path)
    finally:
        if temporary.exists():temporary.unlink()
