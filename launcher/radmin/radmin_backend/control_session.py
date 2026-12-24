"""Persistent authenticated control client for owned Radmin laboratory identities.

No service, virtual adapter, ROL engine or driver API is used. Vendor shelper
provides the cryptography. Peer/game transport is separate and not implemented here.
"""
from pathlib import Path
import ctypes as C
import select
import socket
import struct
import time
import sys
sys.path.insert(0, str(Path(__file__).resolve().parent))
from portable_session import Crypto
from rsa_handshake import public_parameters, receive_exact
from protect_profile import unprotect
from messages import identity, login, opcode, redirect, field, number, fields


class ControlSession:
    def __init__(self, profile, crypto=None):
        self.crypto = crypto or Crypto()
        self.identity = identity(unprotect(Path(profile)))
        self.peer = self.channel = None
        self.buffer = bytearray()
        self.events = []
        self.last_heartbeat = time.monotonic()
        self.heartbeats_sent = self.heartbeats_received = self.alive_replies = 0

    def close(self):
        if self.peer is not None:
            self.peer.close()
            self.peer = None
        if self.channel:
            self.crypto.dll.SHelper_CChannel_Delete(self.channel)
            self.channel = None
        self.buffer.clear()

    def _send_frame(self, data):
        self.peer.sendall(struct.pack('>I', len(data)) + data)

    def _receive_frame(self):
        size = struct.unpack('>I', receive_exact(self.peer, 4))[0]
        if not 0 < size <= 65536:
            raise ValueError('Invalid control frame size')
        return receive_exact(self.peer, size)

    def send(self, packet):
        self._send_frame(self.crypto.channel_data(self.channel, packet))

    def connect(self, host='198.244.203.247', port=17301, max_hops=4, target_node=None):
        """Authenticate an existing owned identity and follow bounded redirects."""
        for hop in range(max_hops):
            self.close()
            rsa = srp = None
            try:
                crypto = self.crypto
                n, e = public_parameters()
                nb, eb = C.create_string_buffer(n), C.create_string_buffer(e)
                kind = 5 if target_node is not None else 4
                self.client_kind = kind
                rsa = crypto.dll.SHelper_RSession_CreateClient(3, 75, kind, nb, len(n), eb, len(e))
                if not rsa:
                    raise RuntimeError('RSA context creation failed')
                self.peer = socket.create_connection((host, port), timeout=5)
                self.peer.settimeout(5)
                self._send_frame(struct.pack('<I', 3))
                out, done, _ = crypto.step(rsa, b'')
                if out:
                    self._send_frame(out)
                for _ in range(4):
                    out, done, error = crypto.step(rsa, self._receive_frame())
                    if error:
                        raise RuntimeError('RSA exchange rejected')
                    if out:
                        self._send_frame(out)
                    if done:
                        break
                if not done:
                    raise RuntimeError('RSA exchange limit')
                p, count = C.c_void_p(), C.c_uint32()
                if not crypto.dll.SHelper_RSession_GetKey(rsa, C.byref(p), C.byref(count)):
                    raise RuntimeError('Missing initial channel key')
                key = crypto.take(p, count.value)
                if len(key) < 32:
                    raise RuntimeError('Short initial key')
                kb = C.create_string_buffer(key)
                self.channel = crypto.dll.SHelper_CChannel_CreateClient(kb, 32, kb, 32)
                if not self.channel:
                    raise RuntimeError('Channel creation failed')
                node = self.identity['node_id']
                password = self.identity['password']
                pw = C.create_string_buffer(password)
                srp = crypto.dll.SHelper_CreateClient(node & 0xffffffff, node >> 32, pw, len(password))
                if not srp:
                    raise RuntimeError('SRP context creation failed')
                data = b''
                for _ in range(8):
                    out, done, error = crypto.step(srp, data, srp=True)
                    if error:
                        raise RuntimeError('SRP rejected')
                    if out:
                        self.send(out)
                    if done:
                        break
                    data = crypto.channel_data(self.channel, self._receive_frame(), decrypt=True)
                if not done:
                    raise RuntimeError('SRP exchange limit')
                p, count = C.c_void_p(), C.c_uint32()
                if not crypto.dll.SHelper_GetKey(srp, C.byref(p), C.byref(count)):
                    raise RuntimeError('Missing authenticated key')
                key = crypto.take(p, count.value)
                if len(key) < 32:
                    raise RuntimeError('Short authenticated key')
                kb = C.create_string_buffer(key)
                if not crypto.dll.SHelper_CChannel_SetKeyEnc(self.channel, kb, 32):
                    raise RuntimeError('Cannot set encryption key')
                if not crypto.dll.SHelper_CChannel_SetKeyDec(self.channel, kb, 32):
                    raise RuntimeError('Cannot set decryption key')
                request = login(self.identity.get('device_guid'))
                if target_node is not None:
                    if not 0 < target_node < 1 << 64:
                        raise ValueError('Invalid peer node ID')
                    # CLoginPacket kind5: target nodes and connection setting.
                    request += field(0x0200030b, struct.pack('>Q', target_node))
                    request += number(0x01000377, 0)
                self.send(request)
                response = crypto.channel_data(self.channel, self._receive_frame(), decrypt=True)
                destination = redirect(response)
                self.events.append({'hop': hop, 'host': host, 'opcode': opcode(response)})
                if destination:
                    host = destination['host']
                    time.sleep(destination['delay_ms'] / 1000)
                    continue
                expected = (0x15, 0x0b, 0x32) if target_node is not None else (0x15,)
                if opcode(response) not in expected:
                    raise RuntimeError('LoginComplete not received')
                self.peer.settimeout(5)
                self.last_heartbeat = time.monotonic()
                return response
            except BaseException:
                self.close()
                raise
            finally:
                if srp:
                    self.crypto.dll.SHelper_Delete(srp)
                if rsa:
                    self.crypto.dll.SHelper_RSession_Delete(rsa)
        self.close()
        raise RuntimeError('Redirect limit')

    def poll(self, timeout=0):
        """Read complete encrypted frames without losing partial TCP headers."""
        if self.peer is None:
            raise RuntimeError('Session is closed')
        if self.client_kind == 4 and time.monotonic() - self.last_heartbeat >= 15:
            # CHeartbeatPacket constructor 0x100176f0; optional profile135f
            # is absent when there are no runtime configuration changes.
            self.send(number(0x0100031f, 4))
            self.last_heartbeat = time.monotonic()
            self.heartbeats_sent += 1
        if select.select([self.peer], [], [], timeout)[0]:
            chunk = self.peer.recv(65536)
            if not chunk:
                raise ConnectionError('Control server closed connection')
            self.buffer.extend(chunk)
        result = []
        while len(self.buffer) >= 4:
            size = struct.unpack_from('>I', self.buffer)[0]
            if not 0 < size <= 65536:
                raise ValueError('Invalid buffered frame size')
            if len(self.buffer) < 4 + size:
                break
            frame = bytes(self.buffer[4:4 + size])
            del self.buffer[:4 + size]
            packet = self.crypto.channel_data(self.channel, frame, decrypt=True)
            if opcode(packet) == 17:
                self.heartbeats_received += 1
            if opcode(packet) == 18:
                # CRosPktIsAlive reads1267 /02000232; CIsAlivePacket replies
                # with the same64-bit challenge under1268 (0x100178d0).
                groups = dict(fields(packet))
                challenge = dict(fields(groups.get(0x1267, b''))).get(0x02000232)
                if not challenge or len(challenge) != 8:
                    raise ValueError('Malformed IsAlive challenge')
                self.send(number(0x0100031f, 5) + field(0x1268, field(0x02000232, challenge)))
                self.alive_replies += 1
            result.append(packet)
        return result

    def __enter__(self):
        return self

    def __exit__(self, *args):
        self.close()
