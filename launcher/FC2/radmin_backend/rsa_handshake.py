"""Experimental portable RSA session pre-handshake using vendor crypto only.

No Radmin service/ROL engine/driver, no existing user identity or secrets.
This does not perform SRP login, registration, or joining a Radmin network.
"""
from pathlib import Path
import argparse,ctypes as C,hashlib,json,socket,struct,sys,time
HERE=Path(__file__).resolve().parent
V19=HERE.parent/'GenZero-Radmin-Lab-v19-2026-11-13'
V18=HERE.parent/'GenZero-Radmin-Lab-v18-2026-11-13'
sys.path.insert(0,str(V18))

def public_parameters():
    public=json.loads((HERE/'bootstrap_public_key.json').read_text())
    n=bytes.fromhex(public['modulus_hex']);e=bytes.fromhex(public['exponent_hex'])
    assert int.from_bytes(n,'big').bit_length()==1536 and int.from_bytes(e,'big')==65537
    return n,e

def receive_exact(peer,length):
    data=bytearray()
    while len(data)<length:
        chunk=peer.recv(length-len(data))
        if not chunk:raise ConnectionError('Peer closed before full frame')
        data.extend(chunk)
    return bytes(data)

def main():
    ap=argparse.ArgumentParser(description=__doc__)
    ap.add_argument('--host',required=True);ap.add_argument('--port',type=int,required=True)
    ap.add_argument('--output',type=Path,required=True)
    a=ap.parse_args();assert struct.calcsize('P')==4
    C.windll.kernel32.SetErrorMode(0x0001|0x0002|0x8000)
    dll=C.WinDLL(str(HERE/'shelper.dll'))
    U=C.c_uint32;P=C.c_void_p
    dll.SHelper_Init.argtypes=[];dll.SHelper_Init.restype=U
    dll.SHelper_RSession_CreateClient.argtypes=[U,U,U,P,U,P,U];dll.SHelper_RSession_CreateClient.restype=P
    dll.SHelper_RSession_GetNextBuffer.argtypes=[P,P,U,C.POINTER(P),C.POINTER(U),C.POINTER(U)];dll.SHelper_RSession_GetNextBuffer.restype=U
    dll.SHelper_RSession_Delete.argtypes=[P];dll.SHelper_RSession_Delete.restype=None
    dll.SHelper_FreeBuffer.argtypes=[P];dll.SHelper_FreeBuffer.restype=None
    r={'portable_vendor_crypto':True,'authenticated':False,'registered':False,'joined_network':False,'host':a.host,'port':a.port,'steps':[]}
    started=time.monotonic();context=None
    def step(data):
        source=C.create_string_buffer(data) if data else None
        out=P();length=U();done=U()
        ok=dll.SHelper_RSession_GetNextBuffer(context,source,len(data),C.byref(out),C.byref(length),C.byref(done))
        r['steps'].append({'input_bytes':len(data),'output_bytes':length.value,'result':int(ok),'done':done.value})
        if not ok:raise RuntimeError('Crypto session step rejected')
        try:return C.string_at(out,length.value) if out.value else b'',bool(done.value)
        finally:
            if out.value:dll.SHelper_FreeBuffer(out)
    try:
        assert dll.SHelper_Init()==1
        n,e=public_parameters();nb=C.create_string_buffer(n);eb=C.create_string_buffer(e)
        r['public_modulus_bits']=int.from_bytes(n,'big').bit_length()
        context=dll.SHelper_RSession_CreateClient(3,75,3,nb,len(n),eb,len(e))
        if not context:raise RuntimeError('CreateClient failed')
        outgoing,done=step(b'')
        r['initial_crypto_message_bytes']=len(outgoing)
        with socket.create_connection((a.host,a.port),timeout=4) as peer:
            peer.settimeout(4)
            def send(payload):peer.sendall(struct.pack('>I',len(payload))+payload)
            send(struct.pack('<I',3));send(outgoing)
            for _ in range(4):
                length=struct.unpack('>I',receive_exact(peer,4))[0]
                if not 0<length<=65536:raise ValueError('Invalid peer frame length')
                incoming=receive_exact(peer,length)
                outgoing,done=step(incoming)
                if outgoing:send(outgoing)
                if done:
                    r['rsa_session_complete']=True
                    break
            else:r['rsa_session_complete']=False
    except Exception as error:
        r['error']=str(error);r['rsa_session_complete']=False
    finally:
        if context:dll.SHelper_RSession_Delete(context)
    r['elapsed_seconds']=round(time.monotonic()-started,3)
    a.output.write_text(json.dumps(r,indent=2),encoding='utf-8');print(json.dumps(r),flush=True)

if __name__=='__main__':main()
