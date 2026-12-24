"""UDP Hole Punching and Connection Hierarchy Manager for GenZero Rollback v0.14.

Priority hierarchy:
1. P2P Direct via UDP Hole Punching (Zero lag, no external software).
2. Fallback Relay (If Symmetric NAT / CGNAT).
3. Virtual LAN / Radmin (Strictly last resort).
"""
import socket
import time
import select
import json
from pathlib import Path

MAGIC_PUNCH = b"GZ_PUNCH_V14"
MAGIC_ACK = b"GZ_PUNCH_ACK"

def execute_hole_punch(local_port, peer_ip, peer_port, timeout=2.5):
    """
    Simultaneously sends punch probes and listens for peer's probes.
    Returns: (success: bool, elapsed_ms: float, detail: str)
    """
    sock = socket.socket(socket.AF_INET, socket.SOCK_DGRAM)
    sock.setsockopt(socket.SOL_SOCKET, socket.SO_REUSEADDR, 1)
    try:
        sock.bind(("", local_port))
    except Exception as e:
        return False, 0.0, f"No se pudo enlazar puerto local {local_port}: {e}"
    
    sock.setblocking(False)
    dest = (peer_ip, peer_port)
    start_time = time.monotonic()
    last_send = 0
    received_probe = False
    received_ack = False

    try:
        while time.monotonic() - start_time < timeout:
            now = time.monotonic()
            # Send punch every 100ms
            if now - last_send >= 0.1:
                try:
                    sock.sendto(MAGIC_PUNCH, dest)
                    if received_probe:
                        sock.sendto(MAGIC_ACK, dest)
                except Exception:
                    pass
                last_send = now

            # Check for incoming packets
            r, _, _ = select.select([sock], [], [], 0.05)
            if r:
                try:
                    data, addr = sock.recvfrom(512)
                    if data == MAGIC_PUNCH:
                        received_probe = True
                        sock.sendto(MAGIC_ACK, dest)
                    elif data == MAGIC_ACK:
                        received_ack = True
                except Exception:
                    pass

            if received_probe and received_ack:
                elapsed = (time.monotonic() - start_time) * 1000.0
                return True, elapsed, f"Túnel P2P abierto en {elapsed:.1f}ms"

        # If we received at least probe, we consider the hole opened
        if received_probe:
            elapsed = (time.monotonic() - start_time) * 1000.0
            return True, elapsed, f"Túnel P2P perforado en {elapsed:.1f}ms (unidireccional confirmado)"

        return False, timeout * 1000.0, "Tiempo de espera agotado sin respuesta del rival"
    finally:
        sock.close()

def resolve_connection_hierarchy(local_nat, peer_nat, peer_tcp_ip, local_port, peer_port, relay_url=None):
    """
    Determines the best network route based on the strict hierarchy:
    1. P2P Hole Punching
    2. Relay
    3. Explicitly supplied virtual LAN address
    """
    # Check 1: Loopback
    if peer_tcp_ip.startswith("127."):
        return {
            "mode": "LOOPBACK",
            "target_ip": "127.0.0.1",
            "target_port": peer_port,
            "description": "Partida local en la misma PC."
        }

    # Check 2: Standard LAN
    if peer_tcp_ip.startswith("192.168.") or peer_tcp_ip.startswith("10.") or (peer_tcp_ip.startswith("172.") and 16 <= int(peer_tcp_ip.split(".")[1]) <= 31):
        return {
            "mode": "LAN",
            "target_ip": peer_tcp_ip,
            "target_port": peer_port,
            "description": "Conexión directa por red local (LAN)."
        }

    # Check 3: Priority 1 - P2P Internet Hole Punching
    local_pub_ip = local_nat.get("public_ip")
    local_pub_port = local_nat.get("public_port")
    peer_pub_ip = peer_nat.get("public_ip") if peer_nat else None
    peer_pub_port = peer_nat.get("public_port") if peer_nat else None
    
    can_p2p = (
        local_pub_ip and peer_pub_ip and
        local_nat.get("p2p_viable") and (peer_nat.get("p2p_viable") if peer_nat else False)
    )

    if can_p2p:
        return {
            "mode": "P2P_HOLE_PUNCH",
            "target_ip": peer_pub_ip,
            "target_port": peer_pub_port,
            "description": "P2P directo por Internet (Hole Punching sin abrir puertos)."
        }

    # Check 4: Priority 2 - Relay fallback
    if relay_url:
        return {
            "mode": "RELAY",
            "target_ip": relay_url,
            "target_port": peer_port,
            "description": "Relay de respaldo activo (NAT Simétrico detectado)."
        }

    # Check 5: Priority 3 - Radmin VPN as LAST RESORT
    if peer_tcp_ip.startswith("26.") or (local_nat.get("radmin_detected")):
        return {
            "mode": "RADMIN_EXPLICIT_IP",
            "target_ip": peer_tcp_ip,
            "target_port": peer_port,
            "description": "Conexión a la IP de LAN virtual elegida por el usuario."
        }

    # Direct fallback
    return {
        "mode": "DIRECT_IP",
        "target_ip": peer_tcp_ip,
        "target_port": peer_port,
        "description": "Conexión directa por IP del anfitrión."
    }

