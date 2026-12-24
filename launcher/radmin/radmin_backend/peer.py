"""Owned Radmin membership + encrypted TRS peer channel, without a VPN adapter."""
import ctypes as C
import json
import secrets
import struct
import time
from control_session import ControlSession
from messages import fields, field, number, opcode, create_network, join_network, network_hash, network_proof, has_membership, request_trs
from relay_socket import RelaySocket

class MembershipLost(ConnectionError):
    """The authenticated network control socket was lost."""


class NetworkJoinRejected(RuntimeError):
    """The authenticated service rejected this named network join."""


class NetworkMembershipTimeout(TimeoutError):
    """The authenticated control channel did not confirm membership."""


class Peer:
    def __init__(self, profile, role, network, create=False):
        self._profile = profile
        self.role, self.network = role, network
        self.control = ControlSession(profile)
        self.crypto = self.control.crypto
        self.controls = [self.control]
        self.relay = self.channel = None
        self.key = self.connection = None
        self.members = {}
        self.pending = []
        self.waiting = []
        self.ready = self.hello_sent = False
        self.target = network.get('host_node') if role == 2 else None
        self.error = None
        try:
            self.control.connect()
            self._membership(create)
            if create:
                network['host_node'] = self.control.identity['node_id']
        except BaseException:
            self.close()
            raise

    def _membership(self, create):
        ctx = None
        c = self.control
        request_id = secrets.randbelow(0xffffffff) + 1
        try:
            if create:
                verifier = self.crypto.network_verifier(self.network['name'], self.network['password'])
                c.send(create_network(self.network['name'], verifier, request_id))
            else:
                hashed = network_hash(self.network['name'])
                password = self.network['password'].encode('utf-8') + b'\0'
                buf = C.create_string_buffer(password)
                ctx = self.crypto.dll.SHelper_CreateClient(hashed & 0xffffffff, hashed >> 32, buf, len(password))
                if not ctx:
                    raise RuntimeError('No se pudo iniciar la autenticación de la sala.')
                proof, done, error = self.crypto.step(ctx, b'', srp=True)
                if error:
                    raise RuntimeError('No se pudo iniciar la prueba de contraseña.')
                c.send(join_network(self.network['name'], proof, request_id))
            deadline = time.monotonic() + 20
            while time.monotonic() < deadline:
                for data in c.poll(.05):
                    self.pending.append((c, data))
                    code = opcode(data)
                    if code == 0x28 and ctx:
                        incoming = network_proof(data)
                        if incoming:
                            # This terminal SRP response is shared by an absent
                            # network and a rejected join. It is not a lookup result.
                            if incoming == bytes.fromhex("1000000400000000"):
                                raise NetworkJoinRejected("Radmin rechazó la entrada a la red.")
                            proof, done, error = self.crypto.step(ctx, incoming, srp=True)
                            if error:
                                raise RuntimeError('Radmin rechazó la contraseña de la sala.')
                            if proof:
                                c.send(join_network(self.network['name'], proof, request_id))
                    if code == 0x25:
                        # ManageNetReply nests1315 under131a/1316; it is not
                        # a root field. Check the exact requested network name.
                        def network_records(blob):
                            for tag, value in fields(blob):
                                if tag == 0x1315:
                                    yield dict(fields(value))
                                elif tag < 0x01000000:
                                    yield from network_records(value)
                        for values in network_records(data):
                            room_id = values.get(0x0d000309)
                            name = values.get(0x03000306, b'').removesuffix(b'\0\1').decode('utf-16-be')
                            if name != self.network['name']:
                                continue
                            if room_id and len(room_id) == 16:
                                expected = self.network.get('network_uuid_hex')
                                if expected and room_id.hex() != expected:
                                    raise RuntimeError('La red recibida no coincide con la invitación.')
                                self.network['network_uuid_hex'] = room_id.hex()
                                if not create:
                                    return
                    room_id = self.network.get('network_uuid_hex')
                    if room_id and has_membership(data, bytes.fromhex(room_id), c.identity['node_id']):
                        return
            raise NetworkMembershipTimeout('Radmin no confirmó la entrada a la sala.')
        finally:
            if ctx:
                self.crypto.dll.SHelper_Delete(ctx)

    def _update_members(self, data):
        """Track only nodes in the private network named by this invitation."""
        candidates = {}
        allowed = set()
        def walk(blob):
            for tag, value in fields(blob):
                if tag in (0x1317, 0x1318, 0x131e):
                    values = dict(fields(value))
                    room = values.get(0x0d000309)
                    node = values.get(0x020001e1)
                    host = values.get(0x030001c9)
                    if node and len(node) == 8:
                        node = int.from_bytes(node, 'big')
                        if room and room.hex() == self.network['network_uuid_hex']:
                            allowed.add(node)
                        if host:
                            candidates[node] = host.removesuffix(b'\0\1').decode('utf-16-be')
                elif tag < 0x01000000:
                    walk(value)
        walk(data)
        for node in allowed:
            info = self.members.setdefault(node, {})
            if node in candidates:
                info['host'] = candidates[node]

    def _control_packet(self, source, data):
        code = opcode(data)
        if code in (0x25, 0x26, 0x29):
            self._update_members(data)
        if code == 11:
            values = dict(fields(data))
            rid = values.get(0x020001c1, b'')
            info = dict(fields(values.get(0x1235, b'')))
            remote = int.from_bytes(info.get(0x020001e1, b''), 'big')
            key = info.get(0x0a0001cd, b'')
            if len(rid) != 8 or len(key) != 32 or remote not in self.members:
                raise RuntimeError('Conexión de un participante no verificado en la red privada.')
            if self.target is not None and remote != self.target:
                raise RuntimeError('La conexión no pertenece al anfitrión de la invitación.')
            if self.connection is not None and self.connection != rid:
                raise RuntimeError('Ya hay una pareja conectada en esta sala.')
            self.connection, self.key, self.target = rid, key, remote
            if self.role == 2:
                source.send(request_trs(int.from_bytes(rid, 'big')))
        elif code == 23 and self.relay is None:
            if dict(fields(data)).get(0x020001c1) != self.connection:
                raise RuntimeError('El relay no coincide con la conexión solicitada.')
            self.relay = RelaySocket(data)
        elif code in (14, 16, 44):
            raise RuntimeError('Radmin no pudo establecer el canal entre los participantes (paquete %s, contexto %s).' % (code, source.client_kind))

    def _send(self, kind, payload):
        if not self.channel or not self.relay:
            raise RuntimeError('El canal cifrado no está preparado.')
        if not 0 <= kind <= 3 or len(payload) > 32768:
            raise ValueError('Mensaje fuera del límite de transporte.')
        data = b'GZRV21\0' + bytes([kind]) + payload
        self.relay.send(self.crypto.channel_data(self.channel, data))

    def send(self, kind, payload):
        if not self.ready:
            raise RuntimeError('Esperá a que el otro cliente confirme el canal.')
        self._send(kind, payload)

    def poll(self):
        packets, self.pending = self.pending, []
        for control in self.controls:
            try:
                messages=control.poll()
            except (OSError,ValueError,RuntimeError) as error:
                if control is self.control:
                    raise MembershipLost(str(error)) from error
                raise
            packets.extend((control,data) for data in messages)
        # Membership notifications must precede a connection arriving in the
        # same read, so the accepted peer can be checked against the room.
        for source, data in packets:
            if opcode(data) in (0x25, 0x26, 0x29):
                self._update_members(data)
        if self.role == 0:
            now=time.monotonic()
            self.waiting=[item for item in self.waiting if now-item[0]<30]
            self.waiting.extend((now,source,data)for source,data in packets if opcode(data)in(11,23))
            self.waiting=self.waiting[-16:]
            return [] # Network membership only; no peer/game connection yet.
        packets=[(source,data)for stamp,source,data in self.waiting if time.monotonic()-stamp<30]+packets
        self.waiting=[]
        for source, data in packets:
            self._control_packet(source, data)
        if self.role==2 and self.target is None:
            others=[node for node,info in self.members.items()if node!=self.control.identity['node_id']and info.get('host')]
            if len(others)>1:raise RuntimeError('Hay más de un rival en esta red. Usá la invitación del anfitrión para elegirlo sin ambigüedad.')
            if len(others)==1:self.target=others[0]
        if self.role == 2 and len(self.controls) == 1:
            host = self.members.get(self.target, {}).get('host')
            if host:
                # Existing identity, separate kind5 context/socket; same crypto runtime.
                outgoing = ControlSession(self._profile, self.crypto)
                self.controls.append(outgoing)
                response = outgoing.connect(host=host, target_node=self.target)
                self.pending.append((outgoing, response))
        result = []
        if self.relay:
            frames = self.relay.poll()
            if self.relay.ready and not self.channel:
                key = C.create_string_buffer(self.key)
                self.channel = self.crypto.dll.SHelper_CChannel_CreateClient(key, 32, key, 32)
                if not self.channel:
                    raise RuntimeError('No se pudo crear el cifrado del peer.')
                hello = json.dumps({'v': 21, 'role': self.role, 'room': self.network['network_uuid_hex']}, separators=(',', ':')).encode()
                self._send(0, hello)
                self.hello_sent = True
            for frame in frames:
                data = self.crypto.channel_data(self.channel, frame, decrypt=True)
                if len(data) < 8 or data[:7] != b'GZRV21\0':
                    raise RuntimeError('El otro cliente no usa GenZero Radmin v21.')
                kind, payload = data[7], data[8:]
                if kind == 0:
                    hello = json.loads(payload)
                    if hello != {'v': 21, 'role': 3-self.role, 'room': self.network['network_uuid_hex']}:
                        raise RuntimeError('La confirmación cifrada no coincide con esta sala.')
                    self.ready = True
                elif kind in (1, 2, 3) and self.ready:
                    result.append((kind, payload))
                else:
                    raise RuntimeError('Datos inesperados antes de confirmar el canal.')
        return result

    def reset_game(self):
        """Keep the authenticated network socket while releasing one match."""
        if self.channel:
            self.crypto.dll.SHelper_CChannel_Delete(self.channel)
            self.channel = None
        if self.relay:
            self.relay.close()
            self.relay = None
        for control in self.controls[1:]:control.close()
        self.controls=self.controls[:1]
        self.pending=[(source,data)for source,data in self.pending if source is self.control]
        self.key=self.connection=self.target=None
        self.waiting=[]
        self.ready=self.hello_sent=False
        self.role=0

    def close(self):
        self.reset_game()
        for control in self.controls:
            control.close()

