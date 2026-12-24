"""32-bit adapter for the existing GenZero GGPO coordinator."""
import ctypes as C
import hashlib
import json
from pathlib import Path
import re
import socket
import struct
import sys
import time

BOOL=C.c_bool
PTR=C.c_void_p
INT=C.c_int
CHAR=C.c_char_p
FUNC=C.CFUNCTYPE
BEGIN=FUNC(BOOL,CHAR)
SAVE=FUNC(BOOL,PTR,PTR,PTR,INT)
LOAD=FUNC(BOOL,PTR,INT)
LOG=FUNC(BOOL,CHAR,PTR,INT)
FREE=FUNC(None,PTR)
ADVANCE=FUNC(BOOL,INT)
EVENT=FUNC(BOOL,PTR)

class Callbacks(C.Structure):
    _fields_=[("begin",BEGIN),("save",SAVE),("load",LOAD),("log",LOG),
              ("free",FREE),("advance",ADVANCE),("event",EVENT)]

class ChatEvent(C.Structure):
    _fields_=[("code",INT),("sender",CHAR),("text",CHAR)]

sys.path.insert(0,str(Path(__file__).resolve().parent))
from port_bridge_files import read,write


from hashlib import sha256
import os,ipaddress,secrets,subprocess
from serie_nativa import SerieNativa
from fc2_ranked import Timeline
ROOT=Path(__file__).resolve().parent
ENGINE="1430d248abc3777eaaadd2f50323bc1c13e75878300ba6d63af42ec6be1df993"
ROM="bf2da4a7ae7aa428b0b316581f65b280dc3ba356"
SDK_QA="0be1e5d1d3843e435c40774bd861dca2fb0ac49539bc1cff85c2498a55a70a7e"
SDK_LIVE="a7721eafb66fed1c0383b4dbc62ad61e9837acab9762586fe9fe39adbe1615a8"

def require(test, why):
    if not test:
        raise ValueError(why)

def validate(d,qa):
    require(type(d['player']) is int and d['player'] in (1,2) and
            type(d['ranked']) is int and d['ranked'] in (0,2,3,5,10) and
            type(d['server_port']) is int and 1024<=d['server_port']<=65535 and
            type(d['delay']) is int and 0<=d['delay']<=15 and d['version']==1,
            "Formato de desafío inválido.")
    pattern=r"GenZeroProbe-[0-9]+-[0-9]+" if qa else r"[0-9]{13}-[0-9]{1,10}"
    require(re.fullmatch(pattern+r"\."+str(d['player']-1),d["match_id"]), "ID o jugador incorrecto.")
    if qa:
        require(d["mode"]=="fightcade-loopback-handoff" and d["frames"]==600,"QA fuera de loopback.")
    else:
        require(d["mode"]=="fightcade-served" and d["frames"] is None,"Falta el desafío de Fightcade.")

def dial(client):
    match=client.request["match_id"]
    port=client.request["server_port"]
    library=ROOT/("fc2_ggponet_loopback.dll" if client.qa else "fc2_ggponet_original.dll")
    require(sha256(library.read_bytes()).hexdigest()==(SDK_QA if client.qa else SDK_LIVE),
            "No coincide la biblioteca de red de Fightcade.")
    require(struct.calcsize("P")==4 and C.sizeof(Callbacks)==28,"Se requiere el adaptador x86.")
    with socket.socket():
        pass
    sdk=C.CDLL(str(library))
    connect=sdk.ggpo_client_connect
    connect.argtypes=(C.POINTER(Callbacks),CHAR,CHAR,INT)
    connect.restype=PTR
    idle=sdk.ggpo_idle
    idle.argtypes=(PTR,INT)
    idle.restype=BOOL
    send=sdk.ggpo_client_chat
    send.argtypes=(PTR,CHAR)
    send.restype=BOOL
    close=sdk.ggpo_close_session
    close.argtypes=(PTR,)
    close.restype=BOOL


    @EVENT
    def on_event(address):
        code=C.cast(address,C.POINTER(INT))[0]
        if len(client.codes)<256:
            client.codes.append(code)
        if code==1002:
            client.connected=True
        elif code in (1003,5006):
            client.disconnected=True
        elif code==5005:
            event=C.cast(address,C.POINTER(ChatEvent)).contents
            raw=(event.text or b"").removeprefix(b"T")
            if raw.startswith(b"GZ1|") and len(raw)<=512 and len(client.inbox)<256:
                client.inbox.append(raw.decode("ascii",errors="replace"))
        return True
    callbacks=Callbacks(BEGIN(lambda game: game==b"md_umk3u"),
                        SAVE(lambda *_:False),LOAD(lambda *_:False),
                        LOG(lambda *_:True),FREE(lambda *_:None),
                        ADVANCE(lambda *_:False),on_event)
    session=connect(C.byref(callbacks),b"md_umk3u",match.encode("ascii"),port)

    require(session,"El cliente GGPO rechazó la sesión.")
    client.callbacks=callbacks
    client.idle=lambda:idle(session,0)
    client.transmit=lambda payload:send(session,payload.encode("ascii"))
    client.disconnect=lambda:close(session)

"""Profiles for the port's native two-player link. No public service calls."""
import time, struct

def fc_profile(rtt,spread,retries):
    # RTT and excess over median are in ms. Allow for one-way jitter.
    pressure=rtt+2*spread
    delay=sum(pressure>limit for limit in (66,122,178))
    pred=max(6,min(12,4+(pressure+32)//33-delay))
    bundle=6 if (retries and rtt<75) or spread>=25 else 5 if spread>=10 or rtt>=95 else 3
    return dict(delay=delay,pred=pred,bundle=bundle,preview=int(delay==0 and spread<=22),
                rtt_ms=rtt,spread_ms=spread,retried=bool(retries))

def fc_calibrate(owner):
    # Ordered, authenticated control stream. P1 measures RTT; P2 never
    # echoes unrecognised bytes. Both verify the exact same derived policy.
    sock=owner.peer.app_socket
    def send(data):
        buf=memoryview(data)
        def tx():
            nonlocal buf
            try:n=sock.send(buf)
            except BlockingIOError:return False
            if not n:raise ConnectionError("Se cerró la conexión durante la medición.")
            buf=buf[n:]
            return not buf
        owner.wait_for(tx,3,"No se pudo enviar la prueba de red.")
    def recv(n):
        buf=bytearray()
        def rx():
            try:chunk=sock.recv(n-len(buf))
            except BlockingIOError:return False
            if not chunk:raise ConnectionError("Se cerró la conexión durante la medición.")
            buf.extend(chunk)
            return len(buf)==n
        owner.wait_for(rx,3,"No llegó la medición del rival.")
        return bytes(buf)
    def expect(data):
        if recv(len(data))!=data:raise ValueError("Medición de red incompatible.")
    first=owner.side==1
    times=[]
    def retries():return owner.peer.stats.get("control_retransmits",0)
    base=retries()
    for i in range(8):
        probe=bytes([0xa0+i])
        if first:
            begin=time.monotonic_ns()
            send(probe)
            expect(probe)
            if i:times.append(min(3000,(time.monotonic_ns()-begin+500000)//1000000))
        else:
            expect(probe)
            send(probe)
    if first:
        times.sort()
        flag=recv(1)[0]
        if flag>1:raise ValueError("Medición de reintentos inválida.")
        values=(times[3],times[5]-times[3],int(flag or retries()>base))
        send(struct.pack('!HHB',*values))
    else:
        send(bytes([int(retries()>base)]))
        values=struct.unpack('!HHB',recv(5))
        if sum(values[:2])>3000 or values[2]>1:raise ValueError("Medición de demora inválida.")
    profile=owner.net.adaptive.tune(fc_profile(*values),
        owner.delay if owner.index>1 and owner.adaptive else None,owner.preferences)
    # Even fixed settings have to match over this private peer control link.
    if owner.index>1:
        proof=bytes.fromhex(owner.proof)
        send(proof)
        expect(proof)
    seal=bytes(profile[k] for k in ('delay','pred','bundle','preview'))
    send(seal)
    expect(seal)
    return profile


class Native:
    def __init__(self,directory):
        self.directory=directory
        self.request=d=read(directory/"descriptor.json")
        self.lane=None
        if (directory/"lan.json").is_file():
            self.lane=read(directory/"lan.json").get("loopback_port")
            require(type(self.lane) is int and 1024<=self.lane<=65535,
                    "Canal local de Fightcade inválido.")
        self.phase="initialize"
        self.qa=os.environ.get("GENZERO_QA_ISOLATED")=="1"
        validate(d,self.qa)
        self.side=d["player"]
        self.other=3-self.side
        self.port=(ROOT/read(ROOT/"motor.json")["port"]).resolve(strict=True)
        self.rom=ROOT/"games/mortal_kombat/UMK3-USA-Original.bin"
        self.exe=self.port/"red_fc/UMK3Prototype.exe"
        require(not sys.flags.optimize and hashlib.sha1(self.rom.read_bytes()).hexdigest()==ROM and
                sha256(self.exe.read_bytes()).hexdigest()==ENGINE,"Se necesita el motor correcto y UMK3 USA original.")
        if not self.qa:
            require(not (ROOT/"port_test_config.json").exists() and not (ROOT/"qa_mando.py").exists()
                    and not any(k.startswith(("LNG_","UMK3_QA","GENZERO_QA")) for k in os.environ),
                    "El cliente para humanos no admite entradas automáticas.")
        sys.path.insert(0,str(self.port))
        import conexion, nat_peer
        self.net=conexion
        self.nat=nat_peer
        self.bouts=[]
        self.index=1
        self.score=[0,0]
        self.champion=""
        self.connected=self.disconnected=False
        self.codes=[]
        self.inbox=[]
        self.messages={}
        self.sent=[]
        self.series=SerieNativa(self)
        self.sdk_ready=False
        self.peer=None
        self.port_proc=self.log=None
        self.nonce=secrets.token_hex(16)
        self.remote_nonce=None
        self.remote=None
        self.last_hello=0
        self.previous=None
        # Keep manual choices fixed. Recalibrate only after a certified bout.
        preference=self.port/"fightcade_delay.json"
        values={} if self.qa or not preference.exists() else read(preference)
        self.delay=values.get("frames","Auto")
        history=values.get("history","Auto")
        self.net.adaptive.options("Auto",history)
        self.preferences=(self.delay,history)
        self.adaptive=self.delay=="Auto"
        self.tuning=None
        require(self.adaptive or (type(self.delay) is int and 0<=self.delay<=15),"Input delay inválido en el lanzador.")
        self.identity=sha256(json.dumps([d["match_id"][:-2],d["ranked"],ENGINE,ROM,self.preferences,
                            sha256((ROOT/"fc2_ranked.py").read_bytes()).hexdigest(),"port-1v1-ft-fluidez-2"]).encode()).hexdigest()

    def status(self,message,stage="connecting"):
        write(ROOT/"fc2_data/STARTUP57.json",dict(stage=stage,message=message))

    def mark_link(self,phase):
        self.phase=phase
        # No IP addresses, nonce, account name, match ID or network token.
        write(self.directory/"enlace.json",dict(route="lan" if self.lane else "fightcade",
              phase=phase,sdk=self.connected,identified=self.remote_nonce is not None,
              received_offer=self.remote is not None,linked=bool(self.peer and self.peer.ready.is_set())))

    def setup_link(self):
        self.mark_link("sdk")
        self.status("Esperando al otro port nativo en Fightcade…")
        dial(self)
        self.sdk_ready=True
        self.wait_for(lambda:self.connected,45,"Fightcade no conectó a ambos jugadores.")
        # Only the two accepted clients exchange temporary connection candidates.
        self.mark_link("identity")
        self.hello=f"TGZ1|{self.side}|NATIVE70|{self.identity}|{self.nonce}"
        self.wait_for(self.identify,25,"El rival no confirmó la versión del port.")
        first,second=(self.nonce,self.remote_nonce) if self.side==1 else (self.remote_nonce,self.nonce)
        self.token=sha256((self.identity+first+second).encode()).hexdigest()
        if self.lane:
            # LAN proxy has been verified in both directions and registered with Fightcade.
            # Drop only the redundant public address discovery. The inner peer still needs
            # the accepted challenge, matching engine/settings, consent and session proof.
            self.mark_link("lan_native")
            self.status("Red local confirmada. Enlazando los dos ports…")
            self.peer=self.nat.Peer(self.side,self.identity[:32],self.token,stun_servers=(),
                                    allow_loopback=True,lan_candidates=False,timeout=18)
            endpoint=dict(v=56,room=self.identity[:32],role=self.other,candidates=[["127.0.0.1",self.lane]])
            self.peer.set_remote(endpoint,self.nat.signed_descriptor(endpoint,self.peer.key))
            self.wait_for(self.peer.ready.is_set,14,"La red local respondió, pero el otro port no abrió el juego. Revisen que ambas PC tengan la misma actualización.")
        else:
            self.mark_link("internet_address")
            self.peer=self.nat.Peer(self.side,self.identity[:32],self.token,
                                   stun_servers=() if self.qa else self.nat.DEFAULT_STUN,
                                   allow_loopback=self.qa,lan_candidates=self.qa,timeout=22)
            self.wait_for(self.peer.gathered.is_set,8,"No se pudo preparar la conexión del port.")
            self.address=next((ip for ip,_ in self.peer.candidates if self.allowed(ip)),None)
            require(self.address,"No se encontró una dirección P2P para el port.")
            port=next(p for ip,p in self.peer.candidates if ip==self.address)
            desc=dict(v=56,room=self.identity[:32],role=self.side,candidates=[[self.address,port]])
            sig=self.nat.signed_descriptor(desc,self.peer.key)
            self.hello=f"TGZ1|{self.side}|PORT70|{self.identity}|{self.nonce}|{self.address}|{port}|{sig}"
            self.last_hello=0
            self.mark_link("exchange")
            self.wait_for(self.offer,30,"No llegó la dirección de juego del otro port por Fightcade.")
        self.mark_link("confirmed_channel")
        self.peer.app_socket.setblocking(False)
        self.peer.app_socket.sendall(bytes.fromhex(self.token))
        self.confirm=bytearray()
        self.wait_for(self.paired,10,"El rival no confirmó la sesión nativa.")
        self.mark_link("calibration")
        self.measure_link()
        self.mark_link("ready")

    def measure_link(self):
        self.status("Midiendo la conexión entre los dos jugadores…")
        self.tuning=fc_calibrate(self)
        self.delay=self.tuning["delay"]
        write(self.directory/"ajuste_red.json",self.tuning)

        write(self.directory/f"red_{self.index}.json",self.tuning)

    def allowed(self,ip):
        addr=ipaddress.IPv4Address(ip)
        return str(addr)=="127.0.0.1" if self.qa else addr.is_global and not addr.is_multicast

    def identify(self):
        if time.monotonic()-self.last_hello>1:
            require(self.transmit(self.hello),"No se pudo confirmar la identidad del motor.")
            self.last_hello=time.monotonic()
        return self.remote_nonce is not None

    def offer(self):
        if time.monotonic()-self.last_hello>1:
            require(self.transmit(self.hello),"No se pudo anunciar el port al rival.")
            self.last_hello=time.monotonic()
        return self.remote and self.peer.ready.is_set()

    def paired(self):
        try:
            self.confirm.extend(self.peer.app_socket.recv(32-len(self.confirm)))
        except BlockingIOError:
            return False
        if len(self.confirm)<32:
            return False
        require(self.confirm.hex()==self.token,"El rival no coincide con el desafío.")
        return True

    def receive(self,msg):
        parts=msg.split("|")
        if len(parts)<3 or parts[1]!=str(self.other):
            return
        kind=parts[2]
        if kind=="HELLO":
            raise ValueError("El rival abrió Gens. Los dos necesitan el port nativo.")
        if kind=="NATIVE70":
            require(len(parts)==5 and parts[3]==self.identity and re.fullmatch("[0-9a-f]{32}",parts[4])
                    and self.remote_nonce in (None,parts[4]),"Revisen que coincidan la versión del port y los ajustes de red de Fightcade.")
            self.remote_nonce=parts[4]
            return
        if kind=="PORT70":
            if self.lane:
                raise ValueError("La otra PC pidió la conexión por Internet dentro de la misma red. Actualicen ambos ports a la misma versión.")
            require(len(parts)==8 and self.remote_nonce==parts[4] and parts[3]==self.identity and re.fullmatch("[0-9a-f]{32}",parts[4]),
                    "El otro port usa una versión o un formato incompatible.")
            ip,p=parts[5],int(parts[6])
            require(self.allowed(ip) and 1024<=p<=65535,"Dirección del rival inválida.")
            offered=(parts[4],ip,p,parts[7])
            require(self.remote in (None,offered),"El rival cambió de sesión.")
            self.remote=offered
            return
        if kind in ("RANK_PROOF","RANK_AGREE","RANK_APPLIED") and len(parts)==5:
            index=int(parts[3])
            require(1<=index<=2*self.request['ranked']-1 and re.fullmatch("[0-9a-f]{64}",parts[4]),
                    "Comprobante de pelea inválido.")
            key=kind,index
            require(self.messages.setdefault(key,parts[4])==parts[4],"El comprobante del rival cambió.")

    def pump(self):
        self.idle()
        while self.inbox:
            self.receive(self.inbox.pop(0))
        if self.disconnected and not self.series.done and not (
            self.series.peer_applied if self.series.index else False):
            if self.phase=="sdk":
                raise ConnectionError("Fightcade se desconectó antes de enlazar las dos PC. Revisen el aviso del rival.")
            raise ConnectionError("Se desconectó Fightcade antes de completar la serie.")
        if self.peer and self.peer.error:
            raise ConnectionError(self.peer.error)
        if self.peer and self.remote and not self.peer.remote:
            _,ip,p,signature=self.remote
            desc=dict(v=56,room=self.identity[:32],role=self.other,candidates=[[ip,p]])
            self.peer.set_remote(desc,signature)
            self.mark_link("direct_udp")

    def wait_for(self,condition,seconds,message):
        deadline=time.monotonic()+seconds
        while True:
            self.pump()
            if condition():
                return
            if time.monotonic()>deadline:
                raise TimeoutError(message)
            time.sleep(.006)

    def network_label(self):
        return "Auto" if self.preferences==("Auto","Auto") else "Personalizado"

    def start_port(self):
        title=f"FT{self.request['ranked']}    {self.score[0]} – {self.score[1]}    Pelea {self.index}" if self.request["ranked"] else "Casual · Elegí personaje"
        self.status(title+f"    Delay {self.delay}f"+(f" · {self.network_label()}  {self.tuning['rtt_ms']} ms  ·  RB {self.tuning['pred']}  ·  Paquete {self.tuning['bundle']}" if self.tuning else ""),"playing")
        self.mark_link("game")
        self.game=self.directory/f"pelea{self.index}"
        self.game.mkdir()
        from formato_partida import MatchFormat
        own=self.net.bind_udp("127.0.0.1")
        epoch=sha256(f"{self.token}:{self.index}".encode()).hexdigest()[:32]
        self.peer.attach(own,epoch)
        settings=self.port/"settings.ini"
        if self.qa:
            settings=self.game/"settings.ini"
            settings.write_text("[audio]\nvolume=0\n[local]\nrelay_four_players=0\n")
        env=self.net.game_env(self.side-1,"127.0.0.1",own,"127.0.0.1",self.peer.local_port,
                              epoch,settings,rules=MatchFormat(1,1,True),champion=self.champion)
        for name in ("UMK3_FC_AUTO","UMK3_FC_RUNAHEAD","UMK3_FC_BUNDLE","UMK3_FC_PRED"):
            env.pop(name,None)
        if self.tuning:
            c=self.tuning
            env.update(UMK3_NET_FIXED_HISTORY=str(int(c["fixed_history"])),UMK3_FC_AUTO="1",UMK3_FC_RUNAHEAD=str(c["preview"]),UMK3_FC_BUNDLE=str(c["bundle"]),
                       UMK3_FC_PRED=str(c["pred"]))
        env.update(GENESIS_NET_TIMELINE_EVERY="15",UMK3_FC2_TRACE=str(self.game/"rank_bus.bin"),
                   GENESIS_NET_DELAY=str(self.delay),UMK3_FC_FIXED_DELAY="1",
                   RBE_RB_AUTO_DELAY="0",RBE_RB_ADAPT_DELAY="0",RBE_RB_ZERO_DELAY="0")
        args=[str(self.exe),str(self.rom),"--no-launcher"]
        if self.qa:
            from qa_mando import controls
            args.extend(controls(self,env))
        require(sha256(self.exe.read_bytes()).hexdigest()==ENGINE and
                hashlib.sha1(self.rom.read_bytes()).hexdigest()==ROM,"El motor o la ROM cambió.")
        self.log=(self.game/"port.log").open("wb")
        self.port_proc=subprocess.Popen(args,cwd=self.game if self.qa else self.port,env=env,
                          stdout=self.log,stderr=subprocess.STDOUT,creationflags=subprocess.CREATE_NO_WINDOW)
        write(self.game/"NATIVE_PROCESS.json",dict(pid=self.port_proc.pid,binary=self.exe.name,sha256=ENGINE))

    def finish_port(self):
        self.log.close()
        self.log=None
        text=(self.game/"port.log").read_text(encoding="utf-8",errors="replace")
        assert self.port_proc.returncode==0 and "coordinated stop complete" in text
        assert "peer gone" not in text and "UMK3_FC2 trace interrupted" not in text
        cpu=dict(re.findall(r"^PORT_(EXECUTION|Z80_EXECUTION).*?interpreted=(\d+)",text,re.M))
        assert cpu=={"EXECUTION":"0","Z80_EXECUTION":"0"},cpu
        [end]=re.findall(r"^NETPLAY_DRIVER .*? desyncs=0 .*? confirmed=(\d+) refusal=none$",text,re.M)
        [[cut,scene]]=re.findall(r"^UMK3_FT handoff tick=(\d+) scene=(\d+)$",text,re.M)
        cut=int(cut)
        bus=(self.game/"rank_bus.bin").read_bytes()
        require(len(bus)==int(end)*3 and cut<=int(end),"La traza de la pelea está incompleta. No se confirma el resultado.")
        require(scene=="17",f"El juego salió a la escena {scene} sin volver al selector. No se confirma el resultado. En el próximo desafío elijan personaje antes de la demo.")
        locked=None
        require(f"UMK3_FT continue_hidden tick={cut}" in text,"La pelea no llegó al selector.")
        if self.qa:
            ram=(self.game/"selector.ram").read_bytes()
            assert len(ram)==65536 and ram[0x14d]==14 and ram[0x2e2]==0
            assert f"UMK3_FT continue_hidden tick={cut}" in text
            locked=None
            if self.champion:
                side,fighter,*_=map(int,self.champion.split(":"))
                offset=0x124+side*2
                after=(self.game/"revancha.ram").read_bytes()
                assert ram[0xE7C2]==after[0xE7C2]==1 and after[0x14d]==14
                assert int.from_bytes(ram[offset:offset+2],"big")==int.from_bytes(after[offset:offset+2],"big")==fighter
                locked={"side":side,"fighter":fighter}
        confirmed=bus[:cut*3]
        [win]=Timeline().update(confirmed)
        [marker]=re.findall(r"^UMK3_FT score=(\d+,\d+) target=1 winner=([12]) tick=(\d+)$",text,re.M)
        [scores,side,tick]=marker
        assert win=={"frame":int(tick),"winner":int(side),"scores":list(map(int,scores.split(",")))}
        timeline=[(int(t),d) for t,d in re.findall(r"^TIMELINE t=(\d+) d=([a-f0-9]+)$",text,re.M) if int(t)<=cut]
        assert len(timeline)>100
        [champion]=re.findall(r"^UMK3_FT complete=.*? team=([0-9:]+)$",text,re.M)
        assert int(champion.split(":")[0])==win["winner"]
        self.champion=champion
        self.score[win["winner"]-1]+=1
        proof=dict(bout=self.index,winner=win["winner"],score=self.score,winning_tick=win["frame"],confirmed_cut=cut,
                   bus_sha256=sha256(confirmed).hexdigest(),state_samples=timeline,
                   engine=ENGINE,session=self.token,champion=champion)
        self.proof=sha256(json.dumps(proof,sort_keys=True).encode()).hexdigest()
        self.bout=dict(delay_frames=self.delay,engine="UMK3Prototype.exe",sha256=proof["engine"],p=self.request["player"],
                       bout=self.index,score=list(self.score),selector=True,continue_omitted=True,locked=locked,
                         trace_frames=int(end),common_cut=cut,win=win,sampled_states=len(timeline),cpu=cpu,
                         desyncs=0,audio_audible=False if self.qa else None,proof=self.proof)
        if self.request["ranked"]:
            self.series.finish_bout(confirmed,win,self.proof)
        self.sent_point=None


    def send(self,kind,index,signature):
        if kind=="RANK_AT":
            return
        require(kind in ("RANK_PROOF","RANK_AGREE","RANK_APPLIED") and index==self.index,
                "Confirmación fuera de secuencia.")
        packet=f"TGZ1|{self.side}|{kind}|{index}|{signature}"
        if packet not in self.sent:
            require(self.transmit(packet),"Falló el acuerdo con el rival.")
            self.sent.append(packet)

    def certified(self):
        s=self.series
        for kind in ("RANK_PROOF","RANK_AGREE","RANK_APPLIED"):
            value=self.messages.get((kind,self.index))
            if value and s.index:
                if s.local and s.local!=value:
                    raise ValueError("Los estados de la pelea no coinciden. Serie detenida.")
                s.handle(kind,[str(self.index),value])
        complete=s.tick()
        # The unchanged GenZero 70 controller is the only source of a result.
        # Keep it in memory and require two matching proofs before each send.
        if s.certified and s.report_next<len(s.report_queue) and s.waiting_report and self.sent_point is None:
            entry,event=s.report_queue[s.report_next]
            require(len(s.report_queue)==1 and s.certified==s.local==s.remote and
                    s.certified in (s.agreed,s.peer_applied) and
                    event["scores"]==self.score and event["winner"]==self.bout["win"]["winner"]
                    and len(s.committed)==len(self.bouts)==self.index-1 and not self.disconnected,
                    "La pelea todavía no está certificada.")
            require(entry not in self.sent and self.transmit(entry),"El SDK no confirmó el envío.")
            self.sent_point=entry
            self.sent.append(entry)
            (self.directory/"RANK_SENT.txt").write_text(entry,encoding="ascii")
        return complete

    def casual(self):
        # One natural bout. Compare the two native receipts over the local peer
        # connection only. Never call the ranked controller or publish a point.
        self.start_port()
        self.wait_for(lambda:self.port_proc.poll() is not None,1800,"La casual no terminó.")
        self.peer.detach()
        self.finish_port()
        receipt=bytes.fromhex(self.proof)
        self.peer.app_socket.sendall(receipt)
        incoming=bytearray()
        def same():
            try:
                incoming.extend(self.peer.app_socket.recv(32-len(incoming)))
            except BlockingIOError:
                return False
            return len(incoming)==32
        self.wait_for(same,15,"Faltó la confirmación del rival.")
        require(receipt==incoming,"La casual terminó con estados distintos.")
        self.bout.update(peer_proof_agreed=True,submitted=False)
        report=dict(p=self.side,bouts=[self.bout],score=self.score,ranked=0,private=self.qa,
                    packets_sent=self.peer.stats["game_sent"],packets_received=self.peer.stats["game_received"],
                    official_send_attempted=False)
        write(self.directory/"resultado.json",report,indent=2)
        self.status("Casual completa. Sin puntos de ranking.","finished")
        time.sleep(.5)

    def run(self):
        self.setup_link()
        if not self.request["ranked"]:
            return self.casual()
        while not self.series.done:
            if self.index>1:
                self.measure_link()
            self.start_port()
            self.wait_for(lambda:self.port_proc.poll() is not None,1800,"La pelea no terminó.")
            self.peer.detach()
            self.finish_port()
            self.wait_for(self.certified,32,"Los clientes no confirmaron el punto.")
            signature=self.series.last_receipt
            require(self.series.committed[-1]["scores"]==self.score and
                    self.messages.get(("RANK_APPLIED",self.index))==signature,
                    "Falta el recibo del rival.")
            self.bout.update(peer_proof_agreed=True,proof=signature,controller="GenZero70.Ranked",
                             submitted=True,official_publication=None)
            self.bouts.append(self.bout)
            self.index+=1
        report=dict(p=self.side,bouts=self.bouts,score=self.score,sdk_events=self.codes,
                    gameplay_transport="rollback UDP P2P",packets_sent=self.peer.stats["game_sent"],
                    packets_received=self.peer.stats["game_received"],ranked=self.request["ranked"],
                    private=self.qa,public_verified=None)
        write(self.directory/"resultado.json",report,indent=2)
        if self.qa:
            write(self.directory/"bridge_status.json",dict(sent=self.sent,events=self.codes))
        else:
            match=self.request["match_id"][:-2]
            write(ROOT/"fc2_data"/("port_"+match+".json"),
                  dict(match=match,folder=self.directory.parents[1].name,score=self.score,ft=self.request["ranked"],side=self.side,
                       peer_confirmed=True,public_verified=None))
        self.status(f"FT{self.request['ranked']}   {self.score[0]} – {self.score[1]}   Confirmado por ambos. Revisá la ficha oficial.","finished")

    def close(self):
        if self.port_proc and self.port_proc.poll() is None:
            self.port_proc.terminate()
            self.port_proc.wait(timeout=8)
        if self.log and not self.log.closed:
            self.log.close()
        if self.peer:
            self.peer.close()
        if self.sdk_ready:
            self.disconnect()

if __name__=="__main__":
    path=Path(sys.argv[1]).resolve(strict=True)
    require(path==Path.cwd() and path.parent.name=="sessions" and path.name=="native"
            and path.parents[2]==ROOT/"fc2_data" and path.parents[1].name.startswith("game_"),
            "Abrí Fightcade desde el lanzador del port.")
    client=Native(path)
    try:
        client.run()
    finally:
        client.close()
