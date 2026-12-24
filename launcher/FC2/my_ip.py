"""Read-only IP discovery; never opens ports or changes adapter settings."""
import ipaddress,secrets,socket,struct,json,urllib.request

def lan_addresses():
    found=set()
    try:
        for item in socket.getaddrinfo(socket.gethostname(),None,socket.AF_INET,socket.SOCK_DGRAM):
            ip=ipaddress.IPv4Address(item[4][0])
            if ip.is_private and not ip.is_loopback and not ip.is_link_local and not ip.is_unspecified:
                found.add(str(ip))
    except OSError:pass
    return sorted(found)

def radmin_addresses():
    """Read existing adapter IPv4 only; never starts or installs Radmin."""
    try:return sorted({item[4][0]for item in socket.getaddrinfo(socket.gethostname(),None,socket.AF_INET,socket.SOCK_DGRAM)if item[4][0].startswith('26.')})
    except OSError:return []

def public_address():
    """STUN returns our observed public IPv4, not an open-port guarantee."""
    cookie=0x2112a442
    with socket.socket(socket.AF_INET,socket.SOCK_DGRAM)as sock:
        sock.settimeout(1.5)
        for host,port in [('stun.cloudflare.com',3478),('stun.l.google.com',19302)]:
            try:
                endpoint=socket.getaddrinfo(host,port,socket.AF_INET,socket.SOCK_DGRAM)[0][4]
                transaction=secrets.token_bytes(12)
                sock.sendto(struct.pack('!HHI12s',1,0,cookie,transaction),endpoint)
                data,source=sock.recvfrom(2048)
                if source!=endpoint or len(data)<20:continue
                kind,length,received_cookie,tid=struct.unpack_from('!HHI12s',data)
                if (kind,received_cookie,tid)!=(0x101,cookie,transaction)or length>len(data)-20:continue
                pos=20;end=20+length
                while pos+4<=end:
                    tag,size=struct.unpack_from('!HH',data,pos);pos+=4
                    if pos+size>end:break
                    value=data[pos:pos+size];pos+=(size+3)&~3
                    if tag not in(1,0x20)or size<8 or value[1]!=1:continue
                    numeric=int.from_bytes(value[4:8],'big')^(cookie if tag==0x20 else 0)
                    ip=ipaddress.IPv4Address(numeric)
                    if ip.is_global:return str(ip)
            except OSError:continue
    # IPv4-only HTTPS reflection when a network blocks STUN/UDP.
    try:
        with urllib.request.urlopen('https://api4.ipify.org?format=json',timeout=3)as reply:
            value=json.loads(reply.read(128));ip=ipaddress.IPv4Address(value['ip'])
            if ip.is_global:return str(ip)
    except (OSError,ValueError,KeyError,TypeError):pass
    return None
