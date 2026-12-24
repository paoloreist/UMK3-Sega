"""Kaillera lobby and game transport for the GenZero tab."""
from collections import deque
import ipaddress
import queue
import select
import socket
import struct
import threading
import time

from kaillera_transport import FRAME, Transport
from kaillera_watch_wire import Client as Wire, Reader, z


MODE_PREFIX = {'p2p': 'GenZero63 P2P - ', 'kaillera': 'GenZero63 Servidor - '}

def room_name(game, mode):
    if mode not in MODE_PREFIX:
        raise ValueError('Elegí P2P o Servidor Kaillera.')
    return MODE_PREFIX[mode] + game.rsplit(' - ', 1)[-1]

def room_mode(game, advertised):
    return next((mode for mode in MODE_PREFIX if room_name(game, mode) == advertised), None)

class MatchTransportError(RuntimeError):
    pass


def send_queued_chat(wire, text, in_game, target_game):
    if target_game is not None and target_game != wire.game_id:
        raise ValueError('La partida cambió antes de enviar el mensaje. El mensaje quedó sin enviar.')
    wire.chat(text, in_game)

class RoomWire(Wire):
    QUIET_SECONDS = 12
    LEGACY_QUIET_SECONDS = 60
    PROBE_INTERVAL = 3
    PROBE_LIMIT = 4
    MATCH_GAP_GRACE = .18
    MATCH_VALUES_PER_SECOND = 60
    RECENT_MESSAGES = 6
    SAFE_UDP_PAYLOAD = 1232

    def __init__(self, endpoint, nick, game, emit):
        super().__init__(endpoint, nick)
        self.app = 'GenZero63 Rollback'
        self.recent = deque(maxlen=self.RECENT_MESSAGES)
        self.game = game
        self.emit = emit
        self.people = {}
        self.players = {}
        self.generation = 0
        self.probes_sent = 0
        self.next_probe = 0
        self.probe_socket = None
        self.p2p_connected = False
        self.control_pong = False
        self.legacy_probe = False
        self.hello_sent = False
        self.gap_expected = None
        self.gap_since = 0
        self.cache_after_gap = False
        self.match_sequence_skipped = 0
        self.match_cache_ignored = 0

    def connect(self, timeout=8):
        began = time.monotonic()
        next_hello = began
        while not self.peer and time.monotonic() < began + timeout:
            now = time.monotonic()
            if now >= next_hello:
                self.sock.sendto(b"HELLO0.83\0", self.server)
                next_hello = now + .4
                sent_at = now
            try:
                data, origin = self.sock.recvfrom(65535)
            except (TimeoutError, ConnectionResetError):
                continue
            if origin[0] != self.server[0] or not data.startswith(b"HELLOD00D"):
                continue
            advertised = data[9:].rstrip(b"\0")
            if advertised.isdigit() and 1 <= int(advertised) <= 65535:
                self.peer = origin[0], int(advertised)
                self.server_ping_ms = round((time.monotonic() - sent_at) * 1000)
        if not self.peer:
            raise TimeoutError("El servidor Kaillera no respondió al saludo inicial.")
        self.send(3, z(self.nick) + z(self.app) + b"\x01")
        deadline = time.monotonic() + timeout
        while not self.ready and time.monotonic() < deadline:
            self.poll()
        if not self.ready:
            raise TimeoutError("Kaillera respondió al saludo, pero no confirmó el ingreso al vestíbulo.")

    def close(self):
        try:
            super().close()
        finally:
            if self.probe_socket:
                self.probe_socket.close()
                self.probe_socket = None

    def check_server(self, now):
        if self.probe_socket and self.probes_sent:
            # The control endpoint can differ from the private session port.
            # Keep its replies, errors and optional legacy HELLO off the game socket.
            for _ in range(4):
                try:
                    data, origin = self.probe_socket.recvfrom(128)
                except (BlockingIOError, ConnectionResetError, ConnectionRefusedError):
                    break
                if origin != self.server:
                    continue
                if data in (b'PONG\0', b'PONG'):
                    self.control_pong = True
                    self.legacy_probe = False
                elif self.hello_sent:
                    port = data[9:].rstrip(b'\0')
                    if data != b'TOO\0' and not (data.startswith(b'HELLOD00D') and port.isdigit()
                                                  and 0 < int(port) <= 65535):
                        continue
                    self.legacy_probe = True
                else:
                    continue
                self.last_server_reply = now
                break
        interval = self.LEGACY_QUIET_SECONDS if self.legacy_probe else self.QUIET_SECONDS
        if now - self.last_server_reply < interval:
            self.probes_sent = 0
            self.hello_sent = False
            return
        if now < self.next_probe:
            return
        if self.probes_sent >= self.PROBE_LIMIT:
            raise TimeoutError('El servidor dejó de responder a las comprobaciones de conexión.')
        # KeepAlive (09) refreshes our session on the server; there is no ACK.
        # Old servers can ignore PING. As in the directory ping, request a
        # private port as a last resort, without sending a second login.
        if self.probe_socket is None:
            self.probe_socket = socket.socket(socket.AF_INET, socket.SOCK_DGRAM)
            self.probe_socket.setblocking(False)
        self.hello_sent = not self.control_pong and self.probes_sent >= 2
        query = b'HELLO0.83\0' if self.hello_sent else b'PING\0'
        try:self.probe_socket.sendto(query, self.server)
        except (BlockingIOError, ConnectionResetError, ConnectionRefusedError):pass
        self.flush()
        self.next_probe = now + self.PROBE_INTERVAL
        self.probes_sent += 1

    def recover_match_gap(self, now):
        # Lobby messages keep their original strictly ordered delivery. In an
        # active match a missing outer packet can outlive Kaillera's redundancy
        # window. Later full values let the acknowledged tunnel repair the gap.
        if not self.active or not self.pending or not any(kind == 18 for kind, _ in self.pending.values()):
            self.gap_expected = None
            return
        if self.gap_expected != self.expected:
            self.gap_expected = self.expected
            self.gap_since = now
            return
        if now - self.gap_since < self.MATCH_GAP_GRACE:
            return
        resume = min(self.pending, key=lambda seq:(seq - self.expected) & 65535)
        self.match_sequence_skipped += (resume - self.expected) & 65535
        self.expected = resume
        self.gap_expected = None
        self.cache_after_gap = True
        while self.expected in self.pending:
            kind, body = self.pending.pop(self.expected)
            self.expected = (self.expected + 1) & 65535
            self.handle(kind, body)

    def transport_stats(self, transport):
        return dict(transport.stats, kaillera_secuencias_saltadas=self.match_sequence_skipped,
                    kaillera_referencias_cache_omitidas=self.match_cache_ignored)

    def changed(self):
        self.generation += 1

    def handle(self, kind, body):
        if kind == 21:
            self.gap_expected = None
            self.cache_after_gap = False
            self.match_sequence_skipped = 0
            self.match_cache_ignored = 0
        if kind == 19 and self.cache_after_gap:
            # A lost full value shifts the server's cache indexes. Subsequent
            # full values have their own offset and checksum.
            self.match_cache_ignored += 1
            return
        if kind in (17, 20):
            self.p2p_connected = False
        reader = Reader(body)
        if kind == 4:
            reader.text()
            count = reader.num('I')
            reader.num('I')
            if count > 10000:
                raise ValueError('Lista de jugadores Kaillera demasiado grande.')
            for _ in range(count):
                name = reader.text()
                ping = reader.num('I')
                reader.num('B')
                ident = reader.num('H')
                reader.num('B')
                self.people[ident] = {'name':name, 'ping':ping}
        elif kind == 2:
            name = reader.text()
            ident = reader.num('H')
            self.people[ident] = {'name':name, 'ping':reader.num('I')}
        elif kind == 1:
            name = reader.text()
            self.people.pop(reader.num('H'), None)
            if name == self.nick:
                raise ConnectionError('El servidor cerró tu sesión.')
        elif kind in (7, 8):
            self.emit('chat', nick=reader.text(), text=reader.text(), in_game=kind==8)
        elif kind == 13:
            reader.text()
            count = reader.num('I')
            if count > 100:
                raise ValueError('Lista de la partida Kaillera demasiado grande.')
            self.players = {}
            for _ in range(count):
                name = reader.text()
                ping = reader.num('I')
                ident = reader.num('H')
                reader.num('B')
                self.players[ident] = {'name':name, 'ping':ping}
        elif kind == 12:
            reader.text()
            game = reader.num('I')
            name = reader.text()
            ping = reader.num('I')
            ident = reader.num('H')
            if game==self.game_id:
                self.players[ident] = {'name':name,'ping':ping}
        elif kind == 11:
            name = reader.text()
            ident = reader.num('H')
            self.players.pop(ident,None)
            if name==self.nick:
                self.game_id=None
                self.players.clear()
        previous=self.game_id
        if kind == 16:
            reader.text()
            if reader.num('I')==previous:
                self.game_id=None
                self.players.clear()
        if kind in (18, 19) and not self.active:
            return
        try:
            super().handle(kind,body)
        except (ValueError, OSError, RuntimeError) as error:
            if kind not in (18, 19):
                raise
            # Once P2P is established, these values belong to the rendezvous
            # channel. A bad value there must not evict a live fight from its room.
            if self.p2p_connected:
                return
            raise MatchTransportError(str(error)) from error
        if kind in (1,2,4,10,11,12,13,14,16,17,20,21):
            self.changed()

    def flush(self):
        if not self.peer or not self.recent:
            return
        messages=[]
        size=1
        for message in reversed(self.recent):
            if messages and size+len(message)>self.SAFE_UDP_PAYLOAD:
                break
            messages.append(message)
            size+=len(message)
        self.sock.sendto(bytes([len(messages)])+b''.join(messages),self.peer)
        self.last_send=time.monotonic()

    def create_game(self, mode):
        if self.game_id is not None:
            raise ValueError('Salí primero de la partida actual.')
        self.send(10,b'\0'+z(room_name(self.game, mode))+b'\0'+struct.pack('<I',0xffffffff))

    def join_game(self, game_id):
        if self.game_id is not None:
            raise ValueError('Salí primero de la partida actual.')
        if game_id not in self.games or not room_mode(self.game, self.games[game_id]['name']):
            raise ValueError('Elegí una partida GenZero del mismo juego.')
        self.send(12,b'\0'+struct.pack('<I',game_id)+b'\0'+struct.pack('<IHB',0,65535,1))
        self.game_id=game_id
        self.changed()

    def start_game(self):
        game = self.games.get(self.game_id)
        if not game or game['owner']!=self.nick:
            raise ValueError('El anfitrión inicia la partida.')
        if game.get('current',len(self.players))!=2 and len(self.players)!=2:
            raise ValueError('Esperá a que entre tu rival.')
        if self.active:
            raise ValueError('La partida ya está activa.')
        self.start()

    def leave_game(self):
        if self.game_id is None:
            return
        if self.active:
            self.send(20,b'\0\0')
            self.active=False
        self.send(11,b'\0'+struct.pack('<H',65535))
        self.game_id=None
        self.players.clear()
        self.changed()

    def chat(self,text, in_game=None):
        data=text.strip().encode('cp1252',errors='replace')
        if not data or len(data)>250 or b'\0' in data:
            raise ValueError('Escribí un mensaje de hasta 250 caracteres.')
        use_game = (self.game_id is not None) if in_game is None else in_game
        self.send(8 if use_game else 7,b'\0'+data+b'\0')


class Client:
    def __init__(self,address,nick,game):
        self.events=queue.Queue(256)
        self.commands=queue.Queue(128)
        self.stop=threading.Event()
        self.address=address
        self.nick=nick
        self.game=game
        self.active_game_id=None
        self.active_game_owner=None
        self.workspace=None
        with socket.socket(socket.AF_INET,socket.SOCK_DGRAM) as probe:
            probe.bind(('127.0.0.1',0))
            self.emulator_port=probe.getsockname()[1]
        self.thread=threading.Thread(target=self.run,daemon=True)
        self.thread.start()

    def emit(self,kind,**fields):
        event = {'type':kind,**fields}
        try:self.events.put_nowait(event)
        except queue.Full:
            if kind in ('server_disconnected','exit'):
                try:self.events.get_nowait()
                except queue.Empty:pass
                self.events.put_nowait(event)

    def command(self,value):
        if self.stop.is_set():raise ValueError('La conexión a Kaillera ya se cerró.')
        try:self.commands.put_nowait(value)
        except queue.Full:raise ValueError('Hay demasiadas acciones pendientes en Kaillera.')

    def close(self):
        self.stop.set()

    def run(self):
        wire=None
        transport=None
        was_active=False
        match_epoch=0
        finish_drain=None
        game_chat=deque()
        next_chat=0
        last_version=-1
        last_heartbeat=0
        try:
            host,sep,port=self.address.strip().rpartition(':')
            if not sep:
                host,port=self.address.strip(),'27888'
            if not host or not port.isascii() or not port.isdecimal() or not 1<=int(port)<=65535:
                raise ValueError('Escribí un servidor con formato IP:puerto.')
            address=str(ipaddress.IPv4Address(socket.gethostbyname(host)))
            wire=RoomWire((address,int(port)),self.nick,self.game,self.emit)
            wire.connect()
            if self.stop.is_set():return
            wire.sock.settimeout(.004)
            self.emit('server_connected',ip=address,port=int(port),ping=wire.server_ping_ms)
            self.emit('server_endpoint',ip=address,port=int(port))
            while not self.stop.is_set():
                began=time.monotonic()
                try:
                    if select.select([wire.sock], [], [], 0)[0]:
                        wire.poll()
                    elif began - wire.last_send > .5:
                        wire.flush()
                    wire.recover_match_gap(began)
                except MatchTransportError as error:
                    self.emit('match_error', text=str(error))
                    wire.leave_game()
                wire.check_server(time.monotonic())
                self.active_game_id=wire.game_id if wire.active else None
                self.active_game_owner=wire.games.get(self.active_game_id,{}).get('owner')
                if wire.active!=was_active:
                    finish_drain=None
                    if wire.active and wire.count==2 and wire.role in (1,2):
                        match_epoch+=1
                        transport=Transport(self.emulator_port,lambda message:self.emit('relay_meta',message=message))
                        def receive_values(data):
                            if len(data)%(FRAME*2):
                                raise ValueError('Kaillera devolvió un tamaño de juego distinto.')
                            for at in range(0,len(data),FRAME*2):
                                index=2-wire.role
                                transport.receive(data[at+index*FRAME:at+(index+1)*FRAME])
                        wire.on_values=receive_values
                        mode = room_mode(self.game, wire.games.get(wire.game_id, {}).get('name'))
                        if mode:
                            self.emit('match',player=wire.role,players=wire.count,relay_port=transport.port,mode=mode,match_epoch=match_epoch)
                        else:
                            self.emit('match_error',text='La sala no tiene un modo de conexión GenZero compatible.')
                            wire.leave_game()
                    elif wire.active:
                        self.emit('error',text='Se necesitan exactamente dos jugadores.')
                        wire.leave_game()
                    else:
                        if transport:
                            self.emit('relay_stats',stats=wire.transport_stats(transport))
                            transport.close()
                            transport=None
                        wire.on_values=lambda data:None
                        wire.leave_game()
                        self.emit('match_end')
                    was_active=transport is not None or wire.active
                for _ in range(24):
                    try:command=self.commands.get_nowait()
                    except queue.Empty:break
                    try:
                        action=command.get('cmd')
                        if action=='create':wire.create_game(command.get('mode','kaillera'))
                        elif action=='join':wire.join_game(command['game'])
                        elif action=='start':wire.start_game()
                        elif action in ('leave','end'):wire.leave_game()
                        elif action=='end_after_flush' and wire.active and transport and command.get('match_epoch')==match_epoch:
                            # The last finish_ack is queued before the UI marks a replay complete.
                            # Capture its byte boundary so later emulator datagrams cannot extend the wait.
                            with transport.lock:
                                finish_drain=(transport.base+len(transport.queue),began+8)
                        elif action=='p2p_connected' and wire.active and command.get('match_epoch')==match_epoch:
                            name=wire.games.get(wire.game_id,{}).get('name')
                            wire.p2p_connected=room_mode(self.game,name)=='p2p'
                        elif action=='relay_verified' and wire.active and transport and command.get('match_epoch')==match_epoch:
                            name=wire.games.get(wire.game_id,{}).get('name')
                            transport.peer_verified=room_mode(self.game,name)=='kaillera'
                        elif action=='meta' and transport and wire.active:
                            try:
                                transport.meta(command['message'])
                            except (ValueError, RuntimeError, OSError) as error:
                                self.emit('match_error', text=str(error))
                                wire.leave_game()
                        elif action=='room_chat':
                            target_game = command.get('game')
                            if target_game is None or target_game != wire.game_id:
                                raise ValueError('La partida ya cambió. El mensaje quedó sin enviar.')
                            game_chat.append((command['text'],True,target_game))
                        elif action=='chat':game_chat.append((command['text'],None,None))
                        elif action=='lobby_chat':game_chat.append((command['text'],False,None))
                    except (ValueError,KeyError) as error:self.emit('error',text=str(error))
                if game_chat and began>=next_chat:
                    message,scope,target_game=game_chat.popleft()
                    try:send_queued_chat(wire,message,scope,target_game)
                    except ValueError as error:self.emit('error',text=str(error))
                    next_chat=began+.8
                self.active_game_id=wire.game_id if wire.active else None
                self.active_game_owner=wire.games.get(self.active_game_id,{}).get('owner')
                if finish_drain and transport and wire.active:
                    if transport.base>=finish_drain[0] or began>=finish_drain[1]:
                        if transport.base<finish_drain[0]:
                            self.emit('error',text='El rival no confirmó el cierre del transporte a tiempo.')
                        finish_drain=None
                        wire.leave_game()
                if transport and wire.active:
                    try:
                        value = transport.outgoing()
                    except (ValueError, RuntimeError, OSError) as error:
                        self.emit('match_error', text=str(error))
                        wire.leave_game()
                    else:
                        wire.values(value)
                elif began-last_heartbeat>5:
                    wire.send(9);last_heartbeat=began
                if last_version!=wire.generation:
                    last_version=wire.generation
                    self.emit('lobby_view',games=[dict(g) for g in list(wire.games.values())[:1000]],
                              people=[dict(p) for p in list((wire.players if wire.game_id is not None else wire.people).values())[:500]],
                              game_id=wire.game_id,nick=wire.nick,active=wire.active)
                rate = wire.MATCH_VALUES_PER_SECOND if transport and wire.active else 60
                remaining=1/rate-(time.monotonic()-began)
                if remaining>0:
                    time.sleep(remaining)
        except (OSError,ValueError,RuntimeError,AssertionError) as error:
            if not self.stop.is_set():self.emit('server_disconnected',text=str(error))
        finally:
            self.active_game_id=None
            self.active_game_owner=None
            if transport:
                self.emit('relay_stats',stats=wire.transport_stats(transport))
                transport.close()
            if wire:wire.close()
            self.stop.set()
            self.emit('exit')
