"""Private challenge signaling on Kaillera, separate from the game transport."""
from collections import deque
import ipaddress
from queue import Empty, Full, Queue
import re
import secrets
import select
import socket
from threading import Event, Thread
import time

from conexion import decode, encode
from kaillera_link import server_address
from kaillera_room_wire import RoomWire, Reader


NICK = re.compile(r"U3-([A-Za-z0-9_-]{1,15})-([0-9a-f]{8})")
MESSAGE = re.compile(r"<(U3-[A-Za-z0-9_-]{1,15}-[0-9a-f]{8})>\s*\((\d{1,5})\): "
                     r"U3D1 ([a-f0-9]{24}) ([OANJ]) ([1-8])/([1-8]) ([A-Za-z0-9_-]{1,130})")
INTERVAL = 2.25


class Wire(RoomWire):
    def __init__(self, address, nick, emit):
        super().__init__(address,nick,"UMK3 Port",emit)
        self.app="UMK3 Port Desafíos 1"
        self.fragments={}

    def handle(self, kind, body):
        if kind==23:
            reader=Reader(body)
            reader.text()
            match=MESSAGE.fullmatch(reader.text())
            if match:
                self.fragment(match.groups())
        super().handle(kind,body)

    def fragment(self, match):
        nick, raw_id, challenge, action, raw_part, raw_total, raw_data=match
        ident=int(raw_id)
        if self.people.get(ident,{}).get("name")!=nick or nick==self.nick:
            return
        part,total=int(raw_part),int(raw_total)
        if part>total:
            return
        now=time.monotonic()
        self.fragments={k:v for k,v in self.fragments.items() if now-v[0]<30}
        key=(ident,nick,challenge,action)
        if key not in self.fragments:
            if len(self.fragments)>=32:
                return
            self.fragments[key]=(now,total,{})
        _,expected,pieces=self.fragments[key]
        if expected!=total:
            return
        pieces.setdefault(part,raw_data)
        if len(pieces)!=expected:
            return
        del self.fragments[key]
        try:
            data=decode("U3-","U3-"+"".join(pieces[i] for i in range(1,total+1)))
        except ValueError:
            return
        self.emit("private",peer=(ident,nick),challenge=challenge,action=action,data=data)


class Lobby:
    def __init__(self, address, alias):
        self.address=server_address(address)
        if not re.fullmatch(r"[A-Za-z0-9_-]{1,15}",alias):
            raise ValueError("Usá un nombre de 1 a 15 letras, números, guiones o guiones bajos.")
        self.nick=f"U3-{alias}-{secrets.token_hex(4)}"
        self.stop=Event()
        self.events=Queue(128)
        self.commands=Queue(16)
        self.thread=Thread(target=self.run,daemon=True)
        self.thread.start()

    def emit(self, kind, **fields):
        row={"kind":kind,**fields}
        try:
            self.events.put_nowait(row)
        except Full:
            if kind!="players":
                try:
                    self.events.get_nowait()
                except Empty:
                    pass
                self.events.put_nowait(row)

    def send(self, peer, challenge, action, data):
        if self.stop.is_set():
            raise ConnectionError("El vestíbulo está desconectado.")
        text=encode("U3-",data)[3:]
        parts=[text[i:i+130] for i in range(0,len(text),130)]
        if len(parts)>8:
            raise ValueError("El desafío excede el tamaño permitido.")
        try:
            self.commands.put_nowait((peer,[f"U3D1 {challenge} {action} {i}/{len(parts)} {part}"
                                         for i,part in enumerate(parts,1)]))
        except Full:
            raise RuntimeError("Hay mensajes pendientes en el vestíbulo.") from None

    def close(self):
        self.stop.set()

    def run(self):
        wire=None
        try:
            host,port=self.address.rsplit(":",1)
            endpoint=(str(ipaddress.IPv4Address(socket.gethostbyname(host))),int(port))
            wire=Wire(endpoint,self.nick,self.emit)
            wire.connect()
            if self.stop.is_set():
                return
            wire.sock.settimeout(.02)
            self.emit("connected",endpoint=endpoint)
            wire.chat("/msgon",False)
            send_after=time.monotonic()+INTERVAL
            last_ping=send_after
            generation=-1
            pending=deque()
            while not self.stop.is_set():
                if select.select([wire.sock],[],[],.05)[0]:
                    wire.poll()
                now=time.monotonic()
                wire.check_server(now)
                if wire.generation!=generation:
                    generation=wire.generation
                    players=[]
                    for ident,row in wire.people.items():
                        nick=row["name"]
                        alias=NICK.fullmatch(nick)
                        if alias and nick!=self.nick:
                            players.append((ident,nick,alias[1],row["ping"]))
                    self.emit("players",players=players)
                if not pending:
                    try:
                        peer,parts=self.commands.get_nowait()
                        pending.extend((peer,part) for part in parts)
                    except Empty:
                        pass
                if pending and now>=send_after:
                    (ident,nick),message=pending.popleft()
                    if wire.people.get(ident,{}).get("name")==nick:
                        wire.chat(f"/msg {ident} {message}",False)
                        send_after=now+INTERVAL
                    else:
                        self.emit("unavailable",peer=(ident,nick))
                if now-last_ping>=5:
                    wire.send(9)
                    last_ping=now
        except (OSError,ValueError,RuntimeError) as error:
            if not self.stop.is_set():
                self.emit("error",text=str(error))
        finally:
            self.stop.set()
            if wire:
                wire.close()
            self.emit("closed")
