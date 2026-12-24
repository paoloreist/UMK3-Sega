"""Transparent Port-Pair UDP Netplay Relay for GenZero Rollback v0.14 (Level 2).

Architecture:
- The relay allocates a pair of UDP ports for each active match: (Port P1, Port P2).
- Player 1 targets Relay (Port P1).
- Player 2 targets Relay (Port P2).
- When Relay receives a datagram on Port P1, it forwards it from Port P2 directly to Player 2.
- When Relay receives a datagram on Port P2, it forwards it from Port P1 directly to Player 1.
- GGPO requires ZERO protocol modification: standard UDP datagrams pass transparently with sub-millisecond overhead.
"""
import socket
import select
import threading
import time
import json

class NetplayRelaySession:
    def __init__(self, session_id, port_p1=0, port_p2=0, bind_host="0.0.0.0"):
        self.session_id = session_id
        self.sock_p1 = socket.socket(socket.AF_INET, socket.SOCK_DGRAM)
        self.sock_p2 = socket.socket(socket.AF_INET, socket.SOCK_DGRAM)
        
        self.sock_p1.setsockopt(socket.SOL_SOCKET, socket.SO_REUSEADDR, 1)
        self.sock_p2.setsockopt(socket.SOL_SOCKET, socket.SO_REUSEADDR, 1)

        self.sock_p1.bind((bind_host, port_p1))
        self.sock_p2.bind((bind_host, port_p2))

        self.port_p1 = self.sock_p1.getsockname()[1]
        self.port_p2 = self.sock_p2.getsockname()[1]

        self.addr_p1 = None
        self.addr_p2 = None

        self.running = False
        self.thread = None
        self.last_activity = time.monotonic()
        self.bytes_relayed = 0
        self.packets_relayed = 0

    def start(self):
        self.running = True
        self.thread = threading.Thread(target=self._relay_loop, daemon=True)
        self.thread.start()

    def stop(self):
        self.running = False
        try:
            self.sock_p1.close()
            self.sock_p2.close()
        except Exception:
            pass

    def _relay_loop(self):
        sockets = [self.sock_p1, self.sock_p2]
        while self.running:
            try:
                r, _, _ = select.select(sockets, [], [], 0.1)
                now = time.monotonic()
                if not r:
                    # Session timeout if inactive for 300 seconds
                    if now - self.last_activity > 300.0:
                        break
                    continue

                for s in r:
                    data, addr = s.recvfrom(4096)
                    self.last_activity = now
                    
                    if data == b"__REGISTER__":
                        if s is self.sock_p1:
                            self.addr_p1 = addr
                        elif s is self.sock_p2:
                            self.addr_p2 = addr
                        continue

                    self.bytes_relayed += len(data)
                    self.packets_relayed += 1

                    if s is self.sock_p1:
                        self.addr_p1 = addr
                        if self.addr_p2:
                            self.sock_p2.sendto(data, self.addr_p2)
                    elif s is self.sock_p2:
                        self.addr_p2 = addr
                        if self.addr_p1:
                            self.sock_p1.sendto(data, self.addr_p1)
            except Exception:
                if not self.running:
                    break

class NetplayRelayCoordinator:
    def __init__(self, bind_host="0.0.0.0", base_port_range=(20000, 20100)):
        self.bind_host = bind_host
        self.base_port_range = base_port_range
        self.sessions = {}
        self.lock = threading.Lock()

    def allocate_session(self, session_id):
        with self.lock:
            if session_id in self.sessions:
                return self.sessions[session_id]

            session = NetplayRelaySession(session_id, bind_host=self.bind_host)
            session.start()
            self.sessions[session_id] = session
            return session

    def close_session(self, session_id):
        with self.lock:
            session = self.sessions.pop(session_id, None)
            if session:
                session.stop()

if __name__ == "__main__":
    print("Testing standalone relay session...")
    coordinator = NetplayRelayCoordinator(bind_host="127.0.0.1")
    s = coordinator.allocate_session("test_room_1")
    print(f"Relay session created: P1 port={s.port_p1}, P2 port={s.port_p2}")
    coordinator.close_session("test_room_1")
    print("Relay session closed cleanly.")
