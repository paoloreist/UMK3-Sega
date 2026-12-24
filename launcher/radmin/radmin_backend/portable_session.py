"""Bounded RSA + SRP interoperability prototype with bundled vendor crypto.

Uses the public bootstrap identity convention and static registration credential
observed in the service's type-3 registration builder. Never reads installed identities.
No Radmin service, driver, virtual adapter, updater or ROL DLL is loaded.
"""
from pathlib import Path
import argparse,ctypes as C,json,secrets,socket,struct,time,sys
sys.path.insert(0,str(Path(__file__).resolve().parent))
from rsa_handshake import public_parameters,receive_exact
HERE=Path(__file__).resolve().parent

class Crypto:
    def __init__(self):
        assert struct.calcsize('P')==4
        C.windll.kernel32.SetErrorMode(0x0001|0x0002|0x8000)
        self.dll=C.WinDLL(str(HERE/'shelper.dll'))
        U,P=C.c_uint32,C.c_void_p;PU,PP=C.POINTER(U),C.POINTER(P)
        declarations={
            'SHelper_Init':([],U),
            'SHelper_RSession_CreateClient':([U,U,U,P,U,P,U],P),
            'SHelper_RSession_GetNextBuffer':([P,P,U,PP,PU,PU],U),
            'SHelper_RSession_GetKey':([P,PP,PU],U),
            'SHelper_RSession_Delete':([P],None),
            'SHelper_CChannel_CreateClient':([P,U,P,U],P),
            'SHelper_CChannel_EncryptBuffer':([P,P,U,PP,PU],U),
            'SHelper_CChannel_DecryptBuffer':([P,P,U,PP,PU],U),
            'SHelper_CChannel_Delete':([P],None),
            'SHelper_CreateClient':([U,U,P,U],P),
            'SHelper_GetNextBuffer':([P,P,U,PP,PU,PU,PU],U),
            'SHelper_Delete':([P],None),
            'SHelper_GetKey':([P,PP,PU],U),
            'SHelper_CChannel_SetKeyEnc':([P,P,U],U),
            'SHelper_CChannel_SetKeyDec':([P,P,U],U),
            'SHelper_GenerateUserParams':([U,U,P,U,PP,PU,PP,PU],U),
            'SHelper_FreeBuffer':([P],None),
        }
        for name,(args,ret) in declarations.items():
            f=getattr(self.dll,name);f.argtypes=args;f.restype=ret
        if self.dll.SHelper_Init()!=1:raise RuntimeError('Crypto initialization failed')
    def take(self,pointer,length):
        try:
            if length>65536:raise ValueError('Unexpected crypto output size')
            return C.string_at(pointer,length) if pointer.value else b''
        finally:
            if pointer.value:self.dll.SHelper_FreeBuffer(pointer)
    def step(self,handle,data,srp=False):
        buf=C.create_string_buffer(data) if data else None
        out=C.c_void_p();size=C.c_uint32();done=C.c_uint32();error=C.c_uint32()
        args=[handle,buf,len(data),C.byref(out),C.byref(size),C.byref(done)]
        if srp:args.append(C.byref(error))
        fn=self.dll.SHelper_GetNextBuffer if srp else self.dll.SHelper_RSession_GetNextBuffer
        ok=fn(*args)
        result=self.take(out,size.value)
        if not ok:raise RuntimeError('SRP step failed' if srp else 'RSA step failed')
        return result,bool(done.value),int(error.value)
    def channel_data(self,handle,data,decrypt=False):
        buf=C.create_string_buffer(data);out=C.c_void_p();size=C.c_uint32()
        fn=self.dll.SHelper_CChannel_DecryptBuffer if decrypt else self.dll.SHelper_CChannel_EncryptBuffer
        ok=fn(handle,buf,len(data),C.byref(out),C.byref(size))
        result=self.take(out,size.value)
        if not ok:raise RuntimeError('Channel decrypt failed' if decrypt else 'Channel encrypt failed')
        return result
    def network_verifier(self,name,password):
        from messages import network_hash
        value=network_hash(name)
        # Service uses WideCharToMultiByte(CP_UTF8,-1), including terminating NUL.
        encoded=password.encode('utf-8')+b'\0';pw=C.create_string_buffer(encoded)
        first=C.c_void_p();second=C.c_void_p();nfirst=C.c_uint32();nsecond=C.c_uint32()
        self.dll.SHelper_GenerateUserParams(value&0xffffffff,value>>32,pw,len(encoded),C.byref(first),C.byref(nfirst),C.byref(second),C.byref(nsecond))
        one=self.take(first,nfirst.value);two=self.take(second,nsecond.value)
        if not one or not two:raise RuntimeError('Network verifier generation failed')
        return struct.pack('<I',len(one))+one+two

def main():
    ap=argparse.ArgumentParser(description=__doc__)
    ap.add_argument('--host',required=True);ap.add_argument('--port',required=True,type=int)
    ap.add_argument('--output',required=True,type=Path)
    ap.add_argument('--login',action='store_true',help='Send reconstructed initial Login after SRP')
    ap.add_argument('--bootstrap-id',type=int,help='Public registration-pool ID, range1..1000')
    ap.add_argument('--identity',type=Path,help='Own locally DPAPI-encrypted registered identity')
    ap.add_argument('--create-test-network',action='store_true',help='Create one private disposable QA network')
    ap.add_argument('--join-test-network',type=Path,help='DPAPI protected own QA network name/password')
    a=ap.parse_args()
    report={'host':a.host,'port':a.port,'rsa_complete':False,'srp_complete':False,
            'registered':False,'joined_network':False,'vendor_crypto_required':True,'steps':[]}
    started=time.monotonic();rsa=srp=channel=None;crypto=None
    try:
        crypto=Crypto();n,e=public_parameters();nb=C.create_string_buffer(n);eb=C.create_string_buffer(e)
        client_kind=4 if a.identity else 3
        report['client_kind']=client_kind
        rsa=crypto.dll.SHelper_RSession_CreateClient(3,75,client_kind,nb,len(n),eb,len(e))
        if not rsa:raise RuntimeError('RSA context creation failed')
        with socket.create_connection((a.host,a.port),timeout=5) as peer:
            peer.settimeout(5)
            def send(data):peer.sendall(struct.pack('>I',len(data))+data)
            def receive():
                size=struct.unpack('>I',receive_exact(peer,4))[0]
                if not 0<size<=65536:raise ValueError('Invalid peer frame length')
                return receive_exact(peer,size)
            send(struct.pack('<I',3))
            out,done,_=crypto.step(rsa,b'')
            if out:send(out)
            for _ in range(4):
                incoming=receive();out,done,err=crypto.step(rsa,incoming)
                report['steps'].append({'stage':'RSA','in':len(incoming),'out':len(out),'done':done,'error':err})
                if out:send(out)
                if done:break
            if not done:raise RuntimeError('RSA exchange limit')
            report['rsa_complete']=True
            keyptr=C.c_void_p();keylen=C.c_uint32()
            if not crypto.dll.SHelper_RSession_GetKey(rsa,C.byref(keyptr),C.byref(keylen)):
                raise RuntimeError('No bootstrap key')
            key=crypto.take(keyptr,keylen.value)
            if len(key)<32:raise RuntimeError('Bootstrap key too short')
            kb=C.create_string_buffer(key)
            channel=crypto.dll.SHelper_CChannel_CreateClient(kb,32,kb,32)
            if not channel:raise RuntimeError('Channel creation failed')
            # Service 0x004b0cc0: bootstrap ID is random(1000)+1, NOT a new
            # full-range node ID. This pool belongs to initial registration.
            saved=None
            if a.identity:
                from protect_profile import unprotect
                from messages import identity
                saved=identity(unprotect(a.identity))
                bootstrap_id=saved['node_id'];credential=saved['password']
                report['used_own_registered_identity']=True
            else:
                bootstrap_id=a.bootstrap_id or secrets.randbelow(1000)+1
                if not 1<=bootstrap_id<=1000:raise ValueError('Invalid bootstrap-pool ID')
                credential=b'rpassword' # Static type-3 bootstrap credential in binary; not a user's password.
            cb=C.create_string_buffer(credential)
            srp=crypto.dll.SHelper_CreateClient(bootstrap_id&0xffffffff,bootstrap_id>>32,cb,len(credential))
            if not srp:raise RuntimeError('SRP context creation failed')
            data=b''
            for _ in range(8):
                outgoing,done,error=crypto.step(srp,data,srp=True)
                report['steps'].append({'stage':'SRP','in':len(data),'out':len(outgoing),'done':done,'error':error})
                if error:raise RuntimeError('SRP rejected by helper')
                if outgoing:send(crypto.channel_data(channel,outgoing))
                if done:
                    report['srp_complete']=True;break
                data=crypto.channel_data(channel,receive(),decrypt=True)
            if not report['srp_complete']:raise RuntimeError('SRP exchange limit')
            if a.login:
                from messages import login,opcode,outline,redirect
                from protect_profile import protect
                keyptr=C.c_void_p();keylen=C.c_uint32()
                if not crypto.dll.SHelper_GetKey(srp,C.byref(keyptr),C.byref(keylen)):
                    raise RuntimeError('No authenticated channel key')
                auth_key=crypto.take(keyptr,keylen.value)
                if len(auth_key)<32:raise RuntimeError('Authenticated key too short')
                ak=C.create_string_buffer(auth_key)
                if not crypto.dll.SHelper_CChannel_SetKeyEnc(channel,ak,32):raise RuntimeError('SetKeyEnc failed')
                if not crypto.dll.SHelper_CChannel_SetKeyDec(channel,ak,32):raise RuntimeError('SetKeyDec failed')
                request=login(saved.get('device_guid') if saved else None);send(crypto.channel_data(channel,request))
                report['login_request_bytes']=len(request)
                reply=crypto.channel_data(channel,receive(),decrypt=True)
                report['login_reply_bytes']=len(reply)
                report['login_reply_opcode']=opcode(reply)
                report['login_reply_outline']=outline(reply)
                report['redirect']=redirect(reply)
                pending=HERE/('profile_pending_'+str(time.time_ns())+'.dpapi')
                protect(pending,reply)
                report['encrypted_protocol_response']=str(pending)
                if opcode(reply)==0x15:
                    report['login_complete_received']=True
                    if saved:
                        report['own_identity_relogin_verified']=True
                        if a.join_test_network:
                            from messages import network_hash,join_network,network_proof,has_membership
                            network=json.loads(unprotect(a.join_test_network))
                            hashed=network_hash(network['name'])
                            np=network['password'].encode('utf-8')+b'\0';npb=C.create_string_buffer(np)
                            network_srp=crypto.dll.SHelper_CreateClient(hashed&0xffffffff,hashed>>32,npb,len(np))
                            if not network_srp:raise RuntimeError('Network SRP creation failed')
                            request_id=secrets.randbelow(0xffffffff)+1
                            report['join_responses']=[]
                            try:
                                proof,complete,rejected=crypto.step(network_srp,b'',srp=True)
                                if rejected:raise RuntimeError('Initial network proof failed')
                                send(crypto.channel_data(channel,join_network(network['name'],proof,request_id)))
                                for _ in range(12):
                                    answer=crypto.channel_data(channel,receive(),decrypt=True)
                                    code=opcode(answer)
                                    protected=HERE/('join_response_'+str(time.time_ns())+'.dpapi');protect(protected,answer)
                                    report['join_responses'].append({'opcode':code,'bytes':len(answer),'outline':outline(answer),'encrypted_response':str(protected)})
                                    if has_membership(answer,bytes.fromhex(network['network_uuid_hex']),saved['node_id']):
                                        report['joined_network']=True
                                        break
                                    if code==0x28:
                                        incoming=network_proof(answer)
                                        if incoming:
                                            proof,complete,rejected=crypto.step(network_srp,incoming,srp=True)
                                            if rejected:raise RuntimeError('Network password proof rejected')
                                            report['network_srp_complete']=complete
                                            if proof:send(crypto.channel_data(channel,join_network(network['name'],proof,request_id)))
                            finally:crypto.dll.SHelper_Delete(network_srp)
                        if a.create_test_network:
                            from messages import create_network
                            name='GenZero-Lab-'+secrets.token_hex(6)
                            password=secrets.token_urlsafe(18)
                            verifier=crypto.network_verifier(name,password)
                            network_secret=HERE/('qa_network_'+str(time.time_ns())+'.dpapi')
                            protect(network_secret,json.dumps({'name':name,'password':password}).encode())
                            report['network_secret_file']=str(network_secret)
                            request=create_network(name,verifier,secrets.randbelow(0xffffffff)+1)
                            send(crypto.channel_data(channel,request))
                            report['create_network_sent']=True
                            report['network_responses']=[]
                            for _ in range(8):
                                answer=crypto.channel_data(channel,receive(),decrypt=True)
                                report['network_responses'].append({'opcode':opcode(answer),'bytes':len(answer),'outline':outline(answer)})
                                protected=HERE/('network_response_'+str(time.time_ns())+'.dpapi')
                                protect(protected,answer)
                                report['network_responses'][-1]['encrypted_response']=str(protected)
                                if opcode(answer)==0x29:break
                    # Type-3 protocol receives Registered asynchronously after
                    # LoginComplete (CRosProtocol_SRP_Register /0x10091fb0).
                    from messages import fields
                    report['registration_packets']=[]
                    for _ in range(0 if saved else 4):
                        packet=crypto.channel_data(channel,receive(),decrypt=True)
                        code=opcode(packet)
                        report['registration_packets'].append({'opcode':code,'bytes':len(packet),'outline':outline(packet)})
                        if code==8:
                            blobs=[v for t,v in fields(packet) if t==0x1233]
                            if not blobs:raise ValueError('Registered packet has no identity blob')
                            ids=[v for t,v in fields(blobs[0]) if t==0x020001e1]
                            if not ids or len(ids[0])!=8 or int.from_bytes(ids[0],'big')==0:
                                raise ValueError('Registered packet has invalid assigned ID')
                            identity=HERE/('identity_'+str(time.time_ns())+'.dpapi')
                            protect(identity,packet)
                            report['encrypted_identity']=str(identity)
                            report['registered']=True
                            break
    except Exception as error:
        report['error']=str(error)
    finally:
        if crypto:
            if srp:crypto.dll.SHelper_Delete(srp)
            if channel:crypto.dll.SHelper_CChannel_Delete(channel)
            if rsa:crypto.dll.SHelper_RSession_Delete(rsa)
    report['elapsed_seconds']=round(time.monotonic()-started,3)
    a.output.write_text(json.dumps(report,indent=2),encoding='utf-8');print(json.dumps(report),flush=True)

if __name__=='__main__':main()
