"""Authenticated UDP first, bounded probing and automatic relay fallback.

The already authenticated room transports candidates. No virtual VPN adapter.
STUN only discovers this same socket's mapping; it does not prove reachability.
"""
import hashlib,hmac,ipaddress,json,os,secrets,select,socket,struct,threading,time

MAGIC=b'GZ23UDP\0'
COOKIE=0x2112a442
MAX=4480

def _usable_direct(ip,port):
    # Apply the same policy before publishing and after receiving candidates.
    return (1024 <= port <= 65535 and not ip.is_link_local and
            not ip.is_multicast and not ip.is_unspecified and int(ip)!=0xffffffff and
            not str(ip).startswith('26.') and
            (not ip.is_loopback or os.environ.get('GENZERO_ROUTE_QA_LOOPBACK')=='1'))

class DirectRoute:
    def __init__(self,key,role,send_control,timeout=3.0,force_relay=False):
        if len(key)!=32 or role not in(1,2):raise ValueError('Invalid route identity')
        self.key=hmac.new(key,b'GenZero23 UDP routing',hashlib.sha256).digest()
        self.role=role;self.send_control=send_control;self.timeout=timeout
        self.force_relay=force_relay;self.sock=socket.socket(socket.AF_INET,socket.SOCK_DGRAM)
        self.sock.bind(('0.0.0.0',0));self.sock.setblocking(False)
        self.started=time.monotonic();self.last_probe=0;self.last_ack=0
        self.nonce=secrets.token_bytes(16);self.candidates=set();self.pending=[]
        self.address=None;self.closed=False;self.counter=0;self.high=-1;self.seen=set()
        self.state='PROBING_DIRECT';self.lock=threading.Lock();self.discovered=[]
        self.discovery_done=False;self.sent_candidates=False
        self.stats={'direct_sent':0,'direct_received':0,'relay_sent':0,'relay_received':0,'invalid':0,'fallbacks':0,'direct_confirmations':0}
        # Candidate discovery uses a separate thread so the GUI/control pump
        # stays responsive. The thread performs all socket reads until finished.
        self.discovery=threading.Thread(target=self._discover,daemon=True);self.discovery.start()

    def _discover(self):
        addresses=set();port=self.sock.getsockname()[1]
        try:
            for row in socket.getaddrinfo(socket.gethostname(),None,socket.AF_INET,socket.SOCK_DGRAM):
                ip=row[4][0]
                if _usable_direct(ipaddress.IPv4Address(ip),port):addresses.add((ip,port))
            # Loopback candidates are explicitly opt-in QA, never advertised
            # to an Internet peer where they would target the wrong machine.
            if os.environ.get('GENZERO_ROUTE_QA_LOOPBACK')=='1':addresses.add(('127.0.0.1',port))
            transaction=secrets.token_bytes(12)
            request=struct.pack('!HHI12s',1,0,COOKIE,transaction)
            server=socket.getaddrinfo('stun.cloudflare.com',3478,socket.AF_INET,socket.SOCK_DGRAM)[0][4]
            self.sock.sendto(request,server);end=time.monotonic()+.8
            while not self.closed and time.monotonic()<end:
                if not select.select([self.sock],[],[],.04)[0]:continue
                try:data,source=self.sock.recvfrom(512)
                except (BlockingIOError,ConnectionResetError):continue
                if source!=server or len(data)<20:continue
                kind,length,cookie,tid=struct.unpack_from('!HHI12s',data)
                if(kind,cookie,tid)!=(0x101,COOKIE,transaction)or length>len(data)-20:continue
                at=20;stop=20+length
                while at+4<=stop:
                    tag,n=struct.unpack_from('!HH',data,at);at+=4
                    if at+n>stop:break
                    value=data[at:at+n];at+=(n+3)&~3
                    if tag==0x20 and n>=8 and value[1]==1:
                        mapped_port=int.from_bytes(value[2:4],'big')^(COOKIE>>16)
                        mapped_ip=socket.inet_ntoa((int.from_bytes(value[4:8],'big')^COOKIE).to_bytes(4,'big'))
                        if ipaddress.IPv4Address(mapped_ip).is_global and _usable_direct(ipaddress.IPv4Address(mapped_ip),mapped_port):addresses.add((mapped_ip,mapped_port))
                break
        except OSError:
            pass # Missing STUN or DNS cannot prevent relay fallback.
        finally:
            with self.lock:self.discovered=sorted(addresses)[:12];self.discovery_done=True

    def candidates_message(self,items):
        return json.dumps({'route':23,'candidates':[list(x)for x in items]},separators=(',',':')).encode()

    def receive_control(self,data):
        value=json.loads(data)
        if not isinstance(value,dict)or value.get('route')!=23:raise ValueError('Incompatible route negotiation')
        items=value.get('candidates')
        if not isinstance(items,list)or len(items)>12:raise ValueError('Too many direct candidates')
        for item in items:
            if not isinstance(item,list)or len(item)!=2 or type(item[1])is not int or not 1024<=item[1]<=65535:raise ValueError('Invalid direct candidate')
            ip=ipaddress.IPv4Address(item[0])
            # One unusable interface on an older peer must not kill the room.
            if not _usable_direct(ip,item[1]):continue
            self.candidates.add((str(ip),item[1]))

    def _packet(self,kind,payload):
        self.counter+=1
        body=MAGIC+bytes((self.role,kind))+struct.pack('>Q',self.counter)+payload
        return body+hmac.new(self.key,body,hashlib.sha256).digest()

    def _decode(self,data):
        if not 50<=len(data)<=MAX or data[:8]!=MAGIC:return None
        body,tag=data[:-32],data[-32:]
        if not hmac.compare_digest(tag,hmac.new(self.key,body,hashlib.sha256).digest()):return None
        role,kind=data[8:10];seq=int.from_bytes(data[10:18],'big')
        if role!=3-self.role or kind not in(1,2,3)or seq in self.seen or seq<=self.high-2048:return None
        self.high=max(self.high,seq);self.seen.add(seq)
        if len(self.seen)>4096:self.seen={x for x in self.seen if x>self.high-2048}
        return kind,body[18:]

    def poll(self):
        now=time.monotonic();payloads=[]
        with self.lock:done=self.discovery_done;discovered=list(self.discovered)
        if done and not self.sent_candidates:
            self.send_control(self.candidates_message([]if self.force_relay else discovered))
            self.sent_candidates=True
        if done and not self.force_relay:
            if now-self.last_probe>.15:
                packet=self._packet(1,self.nonce)
                for candidate in self.candidates:
                    try:self.sock.sendto(packet,candidate)
                    except OSError:pass
                self.last_probe=now
            for _ in range(128):
                if not select.select([self.sock],[],[],0)[0]:break
                try:data,source=self.sock.recvfrom(MAX+1)
                except (BlockingIOError,ConnectionResetError):continue
                if source not in self.candidates:self.stats['invalid']+=1;continue
                decoded=self._decode(data)
                if decoded is None:self.stats['invalid']+=1;continue
                kind,payload=decoded
                if kind==1 and len(payload)==16:
                    self.sock.sendto(self._packet(2,payload),source)
                elif kind==2 and payload==self.nonce:
                    if self.address is None or now-self.last_ack>=1.2 or source==self.address:
                        self.address=source;self.last_ack=now
                        if self.state!='P2P_DIRECT':self.stats['direct_confirmations']+=1
                elif kind==3 and self.address is not None:
                    # Multiple valid LAN/public candidates can reach the same
                    # peer. MAC+role+replay checks bind data to that peer;
                    # don't discard it merely because our selected return
                    # address differs from its selected return address.
                    payloads.append(payload);self.stats['direct_received']+=1
        old=self.state
        if not self.force_relay and self.last_ack and now-self.last_ack<1.2:self.state='P2P_DIRECT'
        elif now-self.started>=self.timeout:self.state='RADMIN_TCP_RELAY'
        else:self.state='PROBING_DIRECT'
        if old=='P2P_DIRECT'and self.state=='RADMIN_TCP_RELAY':self.stats['fallbacks']+=1
        return payloads

    def send(self,payload,relay):
        if len(payload)>4416:raise ValueError('Oversized game datagram')
        if self.state=='PROBING_DIRECT':return False
        if self.state=='P2P_DIRECT':
            try:self.sock.sendto(self._packet(3,payload),self.address);self.stats['direct_sent']+=1;return True
            except OSError:self.last_ack=0;self.state='RADMIN_TCP_RELAY';self.stats['fallbacks']+=1
        relay(payload);self.stats['relay_sent']+=1;return True

    def close(self):
        self.closed=True;self.discovery.join(timeout=1.2);self.sock.close()
