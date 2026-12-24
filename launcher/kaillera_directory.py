"""Read the public Kaillera Reborn directory without joining a server."""
from ipaddress import IPv4Address
import json
import socket
import time
from urllib.request import urlopen

URL = 'https://kaillerareborn.2manygames.fr/server_list.json'


def parse(payload):
    document = json.loads(payload)
    rows = document.get('data') if isinstance(document,dict) else None
    if not isinstance(rows,list):
        raise ValueError('La lista de servidores no tiene el formato esperado.')
    result = {}
    for row in rows[:400]:
        if not isinstance(row,dict):
            continue
        host,sep,port = str(row.get('ipAddress','')).rpartition(':')
        if not sep or not 1<=len(port)<=5 or not port.isascii() or not port.isdecimal() or not 1<=int(port)<=65535:
            continue
        try:
            ip=IPv4Address(host)
        except ValueError:
            continue
        if not ip.is_global or ip.is_multicast:
            continue
        address=f'{ip}:{int(port)}'
        name=''.join(c for c in str(row.get('serverName','')) if c.isprintable()).strip()[:70]
        if name:
            def display(key):
                value=row.get(key)
                return ''.join(c for c in str(value) if c.isprintable())[:240] if value is not None else '—'

            result[address]={'name':name,'address':address,'location':display('location'),
                             'version':display('version'),'users':display('numUsers')+'/'+display('maxUsers'),
                             'games':display('numGames')+'/'+display('maxGames'),'website':display('website')}
    return result


def fetch():
    with urlopen(URL,timeout=6) as response:
        data=response.read(262145)
    if len(data)>262144:
        raise ValueError('La lista de servidores es demasiado grande.')
    return parse(data)


def ping(address):
    host,_,port=address.rpartition(':')
    try:
        target=(socket.gethostbyname(host),int(port))
        with socket.socket(socket.AF_INET,socket.SOCK_DGRAM) as client:
            client.settimeout(.55)
            began=time.monotonic()
            client.sendto(b'HELLO0.83\0',target)
            response,origin=client.recvfrom(128)
            if origin==target and response.startswith(b'HELLOD00D'):
                return round((time.monotonic()-began)*1000)
    except (OSError,ValueError):
        pass
    return None
