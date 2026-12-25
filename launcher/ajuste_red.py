"""Port-only automatic policy. Probe the same UDP path as gameplay, before engine bind."""
import hashlib
import hmac
import socket
import time
import struct
import secrets
from pathlib import Path
from politica_red import fc_profile

ENGINE="363c105fb1916c046bf63f9668d8885b750c5806e0bdc91b654fd44c0bff40fa"
VERSION=b'UMK3-red-3'
FRAME=struct.Struct('!4sBBHHB8s')
MODES={'directa':'P2P','kaillera_p2p':'P2P vía Kaillera','radmin':'Radmin','kaillera':'Kaillera'}

def engine(root):
    path=Path(root)/"red_fc"/"UMK3Prototype.exe"
    if hashlib.sha256(path.read_bytes()).hexdigest()!=ENGINE:
        raise ValueError("El motor online no coincide con esta configuración.")
    return path

import json,os
from tempfile import NamedTemporaryFile
AUTO=('Auto','Auto')
def options(delay,history):
    if not (delay=="Auto" or (type(delay) is int and 0<=delay<=4)):
        raise ValueError("Elegí Auto o de 0 a 4 cuadros.")
    if not (history=="Auto" or (type(history) is int and history in (3,5,6,7))):
        raise ValueError("Elegí Auto o 3, 5, 6 o 7 entradas.")
    return delay,history

def load(owner):
    try:return options(**json.loads((Path(owner)/'red_avanzada.json').read_bytes()))
    except (TypeError,ValueError,OSError):return AUTO

def save(owner,delay,history):
    options(delay,history)
    owner=Path(owner)
    owner.mkdir(parents=True,exist_ok=True)
    with NamedTemporaryFile(mode='w',dir=owner,delete=False) as f:
        json.dump(dict(delay=delay,history=history),f)
    try:os.replace(f.name,owner/'red_avanzada.json')
    finally:Path(f.name).unlink(missing_ok=True)

def tune(profile,previous=None,settings=AUTO):
    delay,hist=settings
    p=profile.copy()
    if delay!='Auto':
        p['delay']=delay
    elif previous is not None:
        if type(previous) is not int or not 0<=previous<=3:raise ValueError("Delay anterior inválido.")
        # Five ms margin at each boundary. Only run on a new game process.
        pressure=p['rtt_ms']+2*p['spread_ms']
        thresholds=(66,122,178)
        if p['delay']>previous:
            p['delay']=max(previous,sum(pressure>v+5 for v in thresholds))
        elif p['delay']<previous:
            p['delay']=min(previous,sum(pressure>v-5 for v in thresholds))
    if hist!='Auto':p['bundle']=hist
    p['fixed_history']=hist!='Auto'
    p['fixed_delay']=delay!='Auto'
    p['preview']=int(not p['delay'] and p['preview'] and delay=='Auto')
    return p

def parameters(mode,rtt,spread,retry,stable=None,settings=AUTO):
    if mode not in MODES or not (0<=rtt<=3000 and 0<=spread<=3000 and retry in (0,1)):
        raise ValueError("Medición de red inválida.")
    return tune(fc_profile(rtt,spread,retry),stable,options(*settings))

def environment(profile):
    return dict(GENESIS_NET_DELAY=str(profile['delay']),UMK3_FC_FIXED_DELAY="1",
                RBE_RB_AUTO_DELAY="0",RBE_RB_ADAPT_DELAY="0",RBE_RB_ZERO_DELAY="0",
                UMK3_NET_FIXED_HISTORY=str(int(profile.get("fixed_history",False))),UMK3_FC_AUTO="1",UMK3_FC_RUNAHEAD=str(profile["preview"]),
                UMK3_FC_BUNDLE=str(profile["bundle"]),UMK3_FC_PRED=str(profile["pred"]))

def measure(seat,ip,udp,peer,remote,token,mode,cancel,stable=None,settings=AUTO,boundary=""):
    key=hashlib.sha256(VERSION+bytes.fromhex(token)+mode.encode()+boundary.encode()).digest()
    end=time.monotonic()+16
    with socket.socket(socket.AF_INET,socket.SOCK_DGRAM) as s:
        if hasattr(socket,'SIO_UDP_CONNRESET'):s.ioctl(socket.SIO_UDP_CONNRESET,False)
        s.bind((ip,udp))
        s.connect((peer,remote))
        def check():
            if cancel.is_set():raise InterruptedError("Medición cancelada.")
            if time.monotonic()>=end:raise TimeoutError("El rival no confirmó el ajuste de red.")
        def send(op,seq,nonce,values=(0,0,0)):
            check()
            data=FRAME.pack(b'UMQA',op,seq,*values,nonce)
            s.send(data+hmac.digest(key,data,'sha256')[:12])
        def receive(until):
            while True:
                check()
                left=until-time.monotonic()
                if left<=0:return None
                s.settimeout(min(.12,left))
                try:data=s.recv(256)
                except (socket.timeout,ConnectionResetError,ConnectionRefusedError):continue
                if len(data)!=FRAME.size+12:continue
                if not hmac.compare_digest(hmac.digest(key,data[:-12],'sha256')[:12],data[-12:]):continue
                magic,op,seq,x,y,z,tag=FRAME.unpack(data[:-12])
                if magic==b'UMQA':return op,seq,tag,(x,y,z)
        def seal(p):
            return int.from_bytes(bytes((p['delay'],p['pred'])),'big'),p['bundle'],p['preview']
        if seat==0:
            times=[]
            retry=0
            for seq in range(8):
                tries=0
                while True:
                    nonce=secrets.token_bytes(8)
                    sent=time.monotonic()
                    # The final request also carries the mean of the six preceding
                    # successful RTT samples. Its reply and Auto calibration are unchanged.
                    mean=round(sum(times)/6) if seq==7 else 0
                    send(1,seq,nonce,(mean,0,0))
                    limit=sent+(.65 if not times else max(.25,min(1.25,max(times)*.003+.04)))
                    while (msg:=receive(limit)) is not None:
                        if msg==(2,seq,nonce,(0,0,0)):break
                    if msg is not None:
                        if seq:times.append(min(3000,round((time.monotonic()-sent)*1000)))
                        break
                    if seq:retry=1
                    tries+=1
                    if seq and tries>=4:raise TimeoutError("La conexión no respondió a la medición de red.")
            times.sort()
            values=(times[3],times[5]-times[3],retry)
            delay,hist=options(*settings)
            p=parameters(mode,*values,stable,settings)
            p["mean_ms"]=mean
            tag=bytes([255 if delay=="Auto" else delay,0 if hist=="Auto" else hist])+secrets.token_bytes(6)
            while True:
                send(3,8,tag,values)
                until=time.monotonic()+max(.25,times[5]*.003)
                while (msg:=receive(until)) is not None:
                    if msg==(4,8,tag,seal(p)):
                        # Repeat the final commit on a timer until acknowledged.
                        interval=max(.085,min(.9, times[5]*.002+.025))
                        for attempt in range(6):
                            for n in range(3):send(5,9+n,tag,seal(p))
                            limit=time.monotonic()+interval
                            while (ack:=receive(limit)) is not None:
                                if ack==(6,12,tag,seal(p)):return p
                        raise TimeoutError("El rival no confirmó el inicio de la partida.")
        p=None
        tag=None
        mean=None
        while True:
            msg=receive(end)
            if msg is None:raise TimeoutError("El anfitrión no terminó de medir la conexión.")
            op,seq,nonce,values=msg
            if op==1 and seq<8 and p is None:
                if seq==7 and 0<=values[0]<=3000:mean=values[0]
                send(2,seq,nonce)
            elif op==3 and seq==8:
                tag=nonce
                received=options("Auto" if tag[0]==255 else tag[0],tag[1] or "Auto")
                p=parameters(mode,*values,stable,received)
                if mean is not None:p["mean_ms"]=mean
                send(4,8,tag,seal(p))
            elif op==5 and p and nonce==tag and values==seal(p):
                # Briefly keep accepting duplicate commits if an ACK was lost.
                until=time.monotonic()+max(.14,min(1.2,(p['rtt_ms']+p['spread_ms'])*.0025+.075))
                for _ in range(3):send(6,12,tag,values)
                while (again:=receive(until)) is not None:
                    if again[0]==5 and again[2:]==(tag,values):
                        send(6,12,tag,values)
                return p

def label(mode,p):
    title="Personalizado" if p["fixed_history"] or p["fixed_delay"] else "Auto"
    return (f"{title} · {MODES[mode]} · {p['rtt_ms']} ms · Delay {p['delay']} · "
            f"Rollback {p['pred']} · Paquete {p['bundle']} · Runahead 0"
            +("–1" if p['preview'] else ""))
