"""A local UDP path for two GenZero players in the same served challenge.

Only the gameplay proxy changes. Both SDKs still join the original Fightcade
match. If the other copy is elsewhere or older, use its normal coordinator.
"""
import hashlib
import hmac
import ipaddress
import select
import socket
import struct
import time

from nat_peer import Peer, signed_descriptor


GROUP = '239.255.71.32'
BEACON = struct.Struct('!4s16sBH')
FIGHTCADE_HOST = 'ggpo.fightcade.com'


def local_interfaces(test):
    if test:
        return ['127.0.0.1']
    addresses = socket.getaddrinfo(socket.gethostname(), None, socket.AF_INET, socket.SOCK_DGRAM)
    return list(dict.fromkeys(addr[4][0] for addr in addresses if lan_ip(addr[4][0])))


def lan_ip(address):
    ip = ipaddress.IPv4Address(address)
    return ip.is_private and not (ip.is_loopback or ip.is_unspecified or ip.is_reserved)


def discover(peer, interfaces, room, key, role, test, timeout):
    # Distinct receive ports let P1 and P2 run on a single test machine, too.
    first_port = 37000 + 2 * (int.from_bytes(room[:2], 'big') % 4000)
    destination = (GROUP, first_port + 2 - role)
    packet = BEACON.pack(b'GZL1', room, role, peer.external.getsockname()[1])
    packet += hmac.digest(key, packet, 'sha256')[:16]
    with socket.socket(socket.AF_INET, socket.SOCK_DGRAM) as discovery:
        discovery.setsockopt(socket.SOL_SOCKET, socket.SO_REUSEADDR, 1)
        discovery.bind(('', first_port + role - 1))
        discovery.setsockopt(socket.IPPROTO_IP, socket.IP_MULTICAST_TTL, 1)
        joined = []
        for ip in interfaces:
            try:
                discovery.setsockopt(socket.IPPROTO_IP, socket.IP_ADD_MEMBERSHIP,
                                     socket.inet_aton(GROUP) + socket.inet_aton(ip))
                joined.append(socket.inet_aton(ip))
            except OSError:
                continue
        if not joined:
            return False
        deadline = time.monotonic() + timeout
        next_beacon = 0
        while time.monotonic() < deadline and not peer.error:
            if time.monotonic() >= next_beacon:
                for interface in joined:
                    try:
                        discovery.setsockopt(socket.IPPROTO_IP, socket.IP_MULTICAST_IF, interface)
                        discovery.sendto(packet, destination)
                    except OSError:
                        continue
                next_beacon = time.monotonic() + 0.20
            if peer.ready.is_set():
                return True
            if not select.select([discovery], [], [], 0.10)[0]:
                continue
            data, addr = discovery.recvfrom(256)
            if len(data) != BEACON.size + 16 or not hmac.compare_digest(
                    data[-16:], hmac.digest(key, data[:-16], 'sha256')[:16]):
                continue
            magic, other_room, other_role, port = BEACON.unpack(data[:-16])
            if (magic, other_room, other_role) != (b'GZL1', room, 3-role) or port < 1024:
                continue
            if not (lan_ip(addr[0]) or test and addr[0] == '127.0.0.1'):
                continue
            candidate = [addr[0], port]
            previous = peer.remote
            candidates = [list(item) for item in previous if list(item) != candidate][:7]
            offer = {'v': 56, 'room': room.hex(), 'role': other_role,
                     'candidates': [candidate, *candidates]}
            peer.set_remote(offer, signed_descriptor(offer, key))
    return False


def register_proxy(match_id, server, port, proxy_port):
    # Same UDP registration used by fcade's normal gameplay proxy. The served
    # SDK joins separately over TCP. Only the master may acknowledge the ticket.
    ticket = match_id.encode('ascii')
    offer = ticket + b'/' + str(proxy_port).encode('ascii')
    expected = b'ok ' + ticket
    with socket.socket(socket.AF_INET, socket.SOCK_DGRAM) as master:
        master.connect((server, port))
        master.settimeout(0.4)
        paired = False
        next_send = 0
        until = time.monotonic() + 10
        while time.monotonic() < until:
            if time.monotonic() >= next_send:
                master.send(b'ok' if paired else offer)
                next_send = time.monotonic() + 1
            try:
                reply = master.recv(256)
            except socket.timeout:
                continue
            if reply == expected:
                paired = True
                master.send(b'ok')
                next_send = time.monotonic() + 1
            elif paired and (reply.startswith(b'0.') or len(reply) == 6):
                # Normal response is a packed IPv4 endpoint or the master's
                # '0.' rendezvous marker. We already proved the LAN path.
                if reply.startswith(b'0.') or struct.unpack_from('<H', reply, 4)[0]:
                    return True
        return False


def start(request, *, test=False, discovery_timeout=10, diagnostic=None):
    """Return a live, mutually confirmed LAN proxy, or fall back before play."""
    peer = None
    committed = False
    def stage(value):
        if diagnostic is not None:
            diagnostic['lan_stage'] = value
    stage('interface')
    try:
        interfaces = local_interfaces(test)
        if not interfaces:
            return None
        match = request['match_id']
        role = request['player']
        key = hashlib.sha256(b'GenZero FC2 LAN v1\0' + match[:-2].encode('ascii')).digest()
        room = hmac.digest(key, b'room', 'sha256')[:16]
        # The standard coordinator announces 7001 on each computer. Some
        # servers track that value by public IP. Use the same port behind NAT.
        preferred = 0 if test else 7001
        stage('local_port')
        peer = Peer(role, room.hex(), key.hex(), stun_servers=(), allow_loopback=test,
                    lan_candidates=False, local_port=preferred)
        stage('discovery')
        if not discover(peer, interfaces, room, key, role, test, discovery_timeout):
            return None
        # Both copies must have received UDP in both directions before either
        # registers a local proxy. The stream uses the same proven UDP socket.
        stage('mutual_udp')
        control = peer.app_socket
        control.settimeout(4)
        control.sendall(b'L')
        if control.recv(1) != b'L':
            return None
        stage('registration')
        host = '127.0.0.1' if test else FIGHTCADE_HOST
        registered = register_proxy(match, host, request['server_port'], peer.local_port)
        control.settimeout(12)
        control.sendall(b'Y' if registered else b'N')
        if control.recv(1) != b'Y' or not registered:
            return None
        peer.accept_sdk_client(hmac.digest(peer.data_key, b'game', 'sha256')[:16])
        stage('confirmed')
        committed = True
        return peer
    except (OSError, ValueError):
        return None
    finally:
        if peer is not None and not committed:
            peer.close()
