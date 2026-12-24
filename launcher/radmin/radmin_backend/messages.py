"""Own bounded TLV encoding/decoding for the reconstructed inner protocol."""
import struct,uuid

def field(tag,data):
    if not data:raise ValueError('Empty record')
    return struct.pack('>II',len(data),tag)+data
def number(tag,value):return field(tag,struct.pack('>I',value))
def wide(tag,text):return field(tag,text.encode('utf-16-be')+b'\0\1')
def fields(data):
    result=[];pos=0
    while pos<len(data):
        if len(data)-pos<8:raise ValueError('Truncated TLV header')
        size,tag=struct.unpack_from('>II',data,pos);pos+=8
        if not size or size>len(data)-pos:raise ValueError('Invalid TLV length')
        result.append((tag,data[pos:pos+size]));pos+=size
    return result
def outline(data,depth=0):
    result=[]
    for tag,payload in fields(data):
        item={'tag':hex(tag),'bytes':len(payload)}
        if tag==0x030001c9:
            item['unicode_text']=payload.removesuffix(b'\0\1').decode('utf-16-be',errors='replace')
        if tag in (0x01000320,0x010001ce,0x0100025b) and len(payload)==4:
            item['uint32']=struct.unpack('>I',payload)[0]
        if tag<0x01000000 and depth<6:
            try:item['children']=outline(payload,depth+1)
            except ValueError:pass
        result.append(item)
    return result
def opcode(data):
    for tag,payload in fields(data):
        if tag in (0x0100031f,0x01000320) and len(payload)==4:return struct.unpack('>I',payload)[0]
    return None
def login(device_guid=None):
    guid_field=field(0x03000304,device_guid) if device_guid else wide(0x03000304,str(uuid.uuid4()))
    profile=number(0x0100023b,0x1f)+number(0x0100025a,0)+guid_field
    client=number(0x010001ec,8)+wide(0x030001ed,'2.1.4952.2')
    return number(0x0100031f,0x14)+field(0x122f,profile)+field(0x1286,client)

def identity(data):
    if opcode(data)!=8:raise ValueError('Not a Registered packet')
    groups=[v for t,v in fields(data) if t==0x1233]
    if not groups:raise ValueError('No registration group')
    values=dict(fields(groups[0]))
    node=values.get(0x020001e1,b'');password=values.get(0x0a0001c8,b'')
    if len(node)!=8 or not password:raise ValueError('Incomplete registered identity')
    return {'node_id':int.from_bytes(node,'big'),'password':password,'device_guid':values.get(0x03000304)}

def redirect(data):
    if opcode(data)!=12:return None
    import ipaddress
    containers=[v for t,v in fields(data) if t==0x1238]
    if not containers:return None
    delay_ms=None;host=None
    for tag,payload in fields(containers[0]):
        if tag==0x010001ce and len(payload)==4:delay_ms=struct.unpack('>I',payload)[0]
        if tag==0x1234:
            for child,value in fields(payload):
                if child==0x030001c9:host=value.removesuffix(b'\0\1').decode('utf-16-be')
    # CRosPktRedirect 0x1008d430 bounds this scalar at30000. It is a
    # reconnect delay, not a TCP port. Address0x1234 carries the hostname.
    if not host or delay_ms is None or not 0<=delay_ms<=30000:raise ValueError('Malformed redirect')
    if not ipaddress.ip_address(host).is_global:raise ValueError('Non-public bootstrap redirect')
    return {'host':host,'delay_ms':delay_ms}

def network_hash(name):
    value=0xffffffffffffffff
    for byte in name.encode('utf-16-le'):
        value^=byte<<56
        for _ in range(8):
            value=((value<<1)^(0x42f0e1eba9ea3693 if value&(1<<63) else 0))&0xffffffffffffffff
    return value^0xffffffffffffffff

def create_network(name,verifier,request_id):
    # CCreateNetwork's action1, enclosing CManageNetworkPacket command0x34.
    new=number(0x0b000308,0)+wide(0x03000306,name)+field(0x0a000307,verifier)
    request=number(0x0100030c,1)+field(0x02000340,struct.pack('>Q',request_id))+number(0x0100034a,0)+field(0x1314,new)
    return number(0x0100031f,0x34)+field(0x1319,request)

def join_network(name,proof,request_id):
    # Independent join-property flag, default false for manual private networks;
    # presence of a password is determined by the SRP proof, not this flag.
    request=wide(0x03000306,name)+number(0x0b00033f,0)
    if proof:request+=field(0x0a00030e,proof)
    request+=field(0x02000340,struct.pack('>Q',request_id))
    return number(0x0100031f,0x27)+field(0x131c,request)

def network_proof(data):
    for tag,group in fields(data):
        if tag==0x131c:
            for child,payload in fields(group):
                if child==0x0a00030e:return payload
    return None

def has_membership(data,network_uuid,node_id):
    if opcode(data)!=0x29:return False
    for tag,group in fields(data):
        if tag!=0x131f:continue
        for child,node in fields(group):
            if child!=0x131e:continue
            values=dict(fields(node))
            if values.get(0x0d000309)==network_uuid and int.from_bytes(values.get(0x020001e1,b''),'big')==node_id:
                return True
    return False

def request_trs(connection_id):
    """CRequestTrsPacket 0x100185f0; ID belongs to a server-issued connection."""
    if not 0 < connection_id < 1 << 64:raise ValueError('Invalid connection ID')
    return number(0x0100031f,0x16)+field(0x020001c1,struct.pack('>Q',connection_id))
