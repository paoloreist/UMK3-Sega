"""Network diagnostics module for GenZero Rollback.
Includes RFC 5389 STUN probing, NAT classification, and virtual adapter detection.
"""
from pathlib import Path
import json
import os
import socket
import struct
import threading
import time

STUN_SERVERS = [
    ("stun.l.google.com", 19302),
    ("stun1.l.google.com", 19302),
    ("stun.cloudflare.com", 3478)
]

MAGIC_COOKIE = 0x2112A442

def build_stun_binding_request(trans_id=None):
    if trans_id is None:
        trans_id = os.urandom(12)
    msg_type = 0x0001
    msg_len = 0x0000
    header = struct.pack("!HHI12s", msg_type, msg_len, MAGIC_COOKIE, trans_id)
    return header, trans_id

def parse_stun_response(data, req_trans_id):
    if len(data) < 20:
        return None
    msg_type, msg_len, magic, trans_id = struct.unpack("!HHI12s", data[:20])
    if trans_id != req_trans_id or msg_type != 0x0101:
        return None
    
    attr_data = data[20:20+msg_len]
    offset = 0
    mapped_ip = None
    mapped_port = None

    while offset + 4 <= len(attr_data):
        attr_type, attr_len = struct.unpack("!HH", attr_data[offset:offset+4])
        offset += 4
        val = attr_data[offset:offset+attr_len]
        pad = (4 - (attr_len % 4)) % 4
        offset += attr_len + pad

        if attr_type == 0x0020: # XOR-MAPPED-ADDRESS
            if len(val) >= 8:
                _, family, xport = struct.unpack("!BBH", val[:4])
                port = xport ^ (MAGIC_COOKIE >> 16)
                if family == 0x01: # IPv4
                    xip = struct.unpack("!I", val[4:8])[0]
                    ip = socket.inet_ntoa(struct.pack("!I", xip ^ MAGIC_COOKIE))
                    mapped_ip, mapped_port = ip, port
        elif attr_type == 0x0001 and mapped_ip is None: # MAPPED-ADDRESS
            if len(val) >= 8:
                _, family, port = struct.unpack("!BBH", val[:4])
                if family == 0x01:
                    ip = socket.inet_ntoa(val[4:8])
                    mapped_ip, mapped_port = ip, port

    return {"ip": mapped_ip, "port": mapped_port}

def probe_stun_server(sock, host, port, timeout=1.5):
    try:
        dest_addr = (socket.gethostbyname(host), port)
    except Exception as e:
        return None, str(e)
    
    req_pkt, trans_id = build_stun_binding_request()
    sock.settimeout(timeout)
    for _ in range(2):
        try:
            sock.sendto(req_pkt, dest_addr)
            resp, _ = sock.recvfrom(2048)
            result = parse_stun_response(resp, trans_id)
            if result and result["ip"]:
                return result, None
        except socket.timeout:
            continue
        except Exception as e:
            return None, str(e)
    return None, "timeout"

def detect_adapters():
    adapters = []
    try:
        hostname = socket.gethostname()
        for item in socket.getaddrinfo(hostname, None, socket.AF_INET):
            ip = item[4][0]
            if ip.startswith("127."):
                continue
            kind = "LAN"
            if ip.startswith("26."):
                kind = "Radmin VPN"
            elif ip.startswith("100."):
                kind = "Tailscale"
            elif ip.startswith("10.147.") or ip.startswith("10.244."):
                kind = "ZeroTier"
            adapters.append({"ip": ip, "kind": kind})
    except Exception:
        pass
    return adapters

def run_diagnostics(local_port=0):
    adapters = detect_adapters()
    sock = socket.socket(socket.AF_INET, socket.SOCK_DGRAM)
    try:
        sock.bind(("", local_port))
    except Exception:
        sock.bind(("", 0))
    bound_port = sock.getsockname()[1]

    results = []
    for host, port in STUN_SERVERS:
        res, err = probe_stun_server(sock, host, port)
        if res:
            results.append({"server": f"{host}:{port}", "result": res})
        if len(results) >= 2:
            break
    sock.close()

    info = {
        "local_port": bound_port,
        "adapters": adapters,
        "radmin_detected": any(a["kind"] == "Radmin VPN" for a in adapters),
        "successful_probes": len(results),
        "nat_type": "UNKNOWN",
        "public_ip": None,
        "public_port": None,
        "p2p_viable": False,
        "suggestion": ""
    }

    if not results:
        info["nat_type"] = "BLOCKED_OR_OFFLINE"
        info["suggestion"] = "No se contactó servidor STUN. Usá Radmin VPN o LAN local."
    elif len(results) == 1:
        res = results[0]["result"]
        info["nat_type"] = "CONE_NAT"
        info["public_ip"] = res["ip"]
        info["public_port"] = res["port"]
        info["p2p_viable"] = True
        info["suggestion"] = f"NAT Cono detectada ({res['ip']}). P2P directo viable sin abrir puertos."
    else:
        ip1, p1 = results[0]["result"]["ip"], results[0]["result"]["port"]
        ip2, p2 = results[1]["result"]["ip"], results[1]["result"]["port"]
        info["public_ip"] = ip1
        info["public_port"] = p1
        if ip1 == ip2 and p1 == p2:
            info["nat_type"] = "CONE_NAT"
            info["p2p_viable"] = True
            info["suggestion"] = f"NAT Cono [VERDE] ({ip1}). P2P directo viable con Hole Punching."
        else:
            info["nat_type"] = "SYMMETRIC_NAT"
            info["p2p_viable"] = False
            info["suggestion"] = "El puerto público cambia según el destino. Si falla P2P, pueden jugar por Servidor Kaillera o por Radmin."

    return info

def run_diagnostics_async(callback, local_port=0):
    def worker():
        try:
            res = run_diagnostics(local_port)
            callback(res)
        except Exception:
            pass
    t = threading.Thread(target=worker, daemon=True)
    t.start()
    return t

def get_default_gateway():
    try:
        import subprocess, re
        output = subprocess.check_output('ipconfig', text=True, errors='ignore',creationflags=subprocess.CREATE_NO_WINDOW)
        gateways = re.findall(r'Puerta de enlace predeterminada[ .]*: ([0-9.]+)|Default Gateway[ .]*: ([0-9.]+)', output)
        for g in gateways:
            gw = g[0] or g[1]
            if gw and not gw.startswith('26.') and not gw.startswith('127.'):
                return gw
    except Exception:
        pass
    return None

def get_troubleshooting_guide(info):
    gw = get_default_gateway()
    nat_type = info.get("nat_type", "UNKNOWN")
    
    if info.get("p2p_viable"):
        return {
            "level": "STUN RESPONDE — CONEXIÓN AL RIVAL SIN COMPROBAR",
            "status": "UNKNOWN",
            "summary": "Se observó un mapeo UDP público. Todavía no se comprobó que el rival pueda conectarse.",
            "actions": [
                "Este sondeo observa respuestas STUN; no confirma todos los filtros NAT ni puertos TCP abiertos.",
                "Para entrar por IP directa, el rival necesita llegar al puerto TCP del anfitrión.",
                "Si no conecta, revisá los puertos de la sala y el firewall, o usen una red Radmin ya configurada."
            ]
        }
    elif nat_type == "SYMMETRIC_NAT":
        return {
            "level": "MAPEO UDP VARIABLE — CONEXIÓN AL RIVAL SIN COMPROBAR",
            "status": "YELLOW",
            "summary": "Las respuestas STUN mostraron destinos públicos distintos. No se confirmó la causa ni la conexión al rival.",
            "actions": [
                "Comprobá la conexión con el otro jugador antes de cambiar ajustes del router.",
                "Revisá firewall y redirección de los puertos de sala; doble NAT o CGNAT requieren diagnóstico adicional.",
                "Si no conecta, en Kaillera pueden crear una partida por servidor. Para usar P2P por Radmin, entren los dos a la misma red."
            ]
        }
    else:
        return {
            "level": "SIN RESPUESTA STUN — CAUSA SIN COMPROBAR",
            "status": "RED",
            "summary": "No se pudo contactar los servidores de diagnóstico por UDP.",
            "actions": [
                "Revisá que el Firewall de Windows permita tráfico entrante/saliente UDP para GenZero Rollback.",
                "Verificá que tu conexión a Internet esté activa.",
                "Usá el Nivel 3 (Radmin VPN) si estás en una red con bloqueo estricto (universidad, empresa, 4G restringido)."
            ]
        }
