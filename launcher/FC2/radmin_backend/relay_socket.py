"""Reconstructed TRS relay attachment; requires a live server-issued own token."""
import ipaddress
import select
import socket
import struct
from messages import fields, number, field

class RelaySocket:
    def __init__(self, response):
        values = dict(fields(response))
        values = dict(fields(values[0x123f]))
        token = values[0x090001ca]
        host = values[0x030001cb].removesuffix(b'\0\1').decode('utf-16-be')
        port = int.from_bytes(values[0x010001cc], 'big')
        if len(token) != 256 or not ipaddress.ip_address(host).is_global or not 0 < port < 65536:
            raise ValueError('Malformed server-issued relay endpoint')
        self.peer = socket.create_connection((host, port), timeout=5)
        self.peer.settimeout(5)
        self.peer.setsockopt(socket.IPPROTO_TCP, socket.TCP_NODELAY, 1)
        self.buffer = bytearray()
        self.ready = False
        self.endpoint = (host, port)
        # NTrsConnect::CConnector::FUN_100161d0 / protocol record1262.
        self.send(number(0x010001df, 1) + number(0x0100032b, 2) + field(0x090001ca, token))

    def close(self):
        self.peer.close()

    def send(self, data):
        if not 0 < len(data) <= 65536:
            raise ValueError('Relay frame out of bounds')
        self.peer.sendall(struct.pack('>I', len(data)) + data)

    def poll(self, timeout=0):
        if select.select([self.peer], [], [], timeout)[0]:
            chunk = self.peer.recv(65536)
            if not chunk:
                raise ConnectionError('Relay closed connection')
            self.buffer.extend(chunk)
        result = []
        while len(self.buffer) >= 4:
            n = struct.unpack_from('>I', self.buffer)[0]
            if not 0 < n <= 65536:
                raise ValueError('Invalid relay frame size')
            if len(self.buffer) < 4 + n:
                break
            data = bytes(self.buffer[4:4+n])
            del self.buffer[:4+n]
            if not self.ready:
                if int.from_bytes(dict(fields(data)).get(0x010001df, b''), 'big') != 2:
                    raise RuntimeError('Relay attachment rejected')
                self.ready = True
            else:
                result.append(data)
        return result
