"""32-bit portable backend. GUI commands use stdin; no installed VPN APIs."""
from pathlib import Path
import base64,hashlib,json,os,queue,secrets,select,shutil,socket,subprocess,sys,threading,time
sys.path.insert(0,str(Path(__file__).resolve().parent))
sys.path.insert(0,str(Path(__file__).resolve().parent.parent))
import network_store
from peer import MembershipLost, Peer
from port_recovery import connect_room
from direct_route import DirectRoute
from protect_profile import protect,unprotect
HERE=Path(__file__).resolve().parent
ROOT=HERE.parent

import threading

emit_lock = threading.Lock()

def emit(kind, **data):
    with emit_lock:
        print(json.dumps({'type': kind, **data}, ensure_ascii=True), flush=True)

def encode_invite(network):
    public={k:network[k]for k in ('name','password','network_uuid_hex','host_node')}
    return 'GZ21-'+base64.urlsafe_b64encode(json.dumps(public,separators=(',',':')).encode()).decode().rstrip('=')

def decode_invite(code):
    from room_invites import parse_radmin
    return parse_radmin(code)[0]


def ensure_profile(path):
    if path.is_file():return path
    emit('status',text='Registrando la identidad portátil en Radmin…')
    # Normal public bootstrap registration, implemented and verified in v20.
    command=[sys.executable,'-B',str(HERE/'follow_bootstrap.py'),'--host','198.244.203.247','--port','17301']
    # This child never reads GUI commands. Inheriting the same Windows stdin
    # pipe while input_loop is blocked on it can hang child startup/exit.
    process=subprocess.run(command,stdin=subprocess.DEVNULL,capture_output=True,text=True,timeout=160,creationflags=subprocess.CREATE_NO_WINDOW)
    if process.returncode:
        raise RuntimeError('No se pudo registrar la identidad portátil de Radmin.')
    result=json.loads(process.stdout)
    last=result['hops'][-1]
    if not last.get('registered'):
        raise RuntimeError('Radmin no confirmó el registro de la identidad.')
    source=Path(last['encrypted_identity'])
    path.parent.mkdir(parents=True,exist_ok=True)
    # Keep original QA/registration evidence; copy only the encrypted own profile.
    shutil.copy2(source,path)
    return path

def main():
    config=json.loads(sys.stdin.readline(8193))
    if config.get('role')not in (0,1,2):raise ValueError('Rol inválido.')
    persistent=config['role']==0
    role=config['role'];profile=Path(config.get('profile')or ROOT/'local/radmin_identity.dpapi')
    commands=queue.Queue();stop=threading.Event()
    def input_loop():
        try:
            for line in sys.stdin:
                if len(line)>8192:raise ValueError('Comando local demasiado grande.')
                commands.put(json.loads(line))
        except Exception:
            pass
        finally:stop.set()
    threading.Thread(target=input_loop,daemon=True).start()
    profile=ensure_profile(profile)
    named=config.get('network_config')
    if named:named=network_store.validate(named)
    qa_network=config.get('qa_network')
    if qa_network:
        network=json.loads(unprotect(Path(qa_network)))
        if role==2:network['host_node']=int(config['qa_host_node'])
        create=False
    elif named:
        network={'name':named['name'],'password':named['password']};create=named['create']
        if 'network_uuid_hex' in named:network['network_uuid_hex']=named['network_uuid_hex']
    elif role==1:
        network={'name':'GenZero-'+secrets.token_hex(8),'password':secrets.token_urlsafe(24)};create=True
    elif role==2:
        network=decode_invite(config.get('invite','').strip());create=False
    else:raise ValueError('Elegí una red antes de conectar Radmin.')
    peer=None;listener=None;local=None;udp=None;direct=None
    queued_game=[];last_route=None
    stats={'relay_sent':0,'relay_received':0,'udp_sent':0,'udp_received':0,'discarded':0}
    native_port=None;epoch=None;tcp_out=bytearray();last_stats=0
    def leave_room():
        nonlocal role,local,listener,udp,direct,last_route,native_port,epoch,tcp_out
        for item in (local,listener,udp,direct):
            if item:item.close()
        local=listener=udp=direct=None;last_route=None;native_port=epoch=None;tcp_out=bytearray()
        peer.reset_game();role=0
        emit('room_left')
    try:
        emit('status',text='Entrando a la red privada de Radmin…')
        peer=connect_room(Peer,profile,role,network,create=create,stop=stop,
                          notify=lambda text:emit('status',text=text))
        network=peer.network
        if named:
            authenticated=dict(named,network_uuid_hex=peer.network['network_uuid_hex'])
            network_store.save(ROOT,authenticated)
            emit('network_ready',name=named['name'],network_uuid_hex=authenticated['network_uuid_hex'])
        if role==1:
            network['host_node']=peer.control.identity['node_id']
            ROOT.joinpath('local').mkdir(exist_ok=True)
            protect(ROOT/'local'/('radmin_room_'+str(time.time_ns())+'.dpapi'),json.dumps(network).encode())
            emit('room_code',code=encode_invite(network))
        # Assigned virtual address belongs to this own Radmin session. It is
        # informational; no OS adapter is installed by this embedded client.
        from messages import fields,opcode
        for _,packet in peer.pending:
            if opcode(packet)==0x26:
                group=dict(fields(packet)).get(0x1316,b'')
                address=dict(fields(group)).get(0x01000305,b'')
                if len(address)==4 and address[0]==26:
                    emit('radmin_ip',ip=socket.inet_ntoa(address),embedded=True);break
        emit('status',text='Red conectada. Elegí Crear sala o Unirse a sala.'if role==0 else'Esperando al otro jugador…'if role==1 else'Conectando con el anfitrión…')
        while not stop.is_set():
            while not commands.empty():
                command=commands.get_nowait()
                if command.get('cmd')=='close':stop.set();break
                if command.get('cmd')=='leave_room'and persistent:
                    leave_room();continue
                if command.get('cmd')=='start_room'and persistent:
                    try:
                        if role!=0:raise ValueError('Primero salí de la partida Radmin actual.')
                        selected=command.get('role')
                        if selected not in (1,2):raise ValueError('Rol de partida inválido.')
                        invite=command.get('invite','')
                        if invite:
                            target=decode_invite(invite)
                            if any(target[k]!=network[k]for k in ('name','password','network_uuid_hex')):raise ValueError('La invitación pertenece a otra red Radmin.')
                            peer.target=target['host_node']
                        else:peer.target=None
                        role=peer.role=selected
                        if role==1:
                            network['host_node']=peer.control.identity['node_id'];emit('room_code',code=encode_invite(network))
                        emit('status',text='Esperando al rival en esta red…'if role==1 else'Buscando la partida en esta red…')
                        continue
                    except (ValueError,RuntimeError,KeyError,TypeError)as error:
                        leave_room();emit('room_error',text=str(error));continue
                if command.get('cmd')=='attach':
                    port=command.get('port');value=command.get('epoch')
                    if type(port)is not int or not 1024<=port<=65535 or not isinstance(value,str)or len(value)!=32:
                        raise ValueError('Destino local de partida inválido.')
                    new_epoch=bytes.fromhex(value)
                    if len(new_epoch)!=16:raise ValueError('Época inválida.')
                    native_port,epoch=port,new_epoch
                elif command.get('cmd')=='detach':native_port=epoch=None
            if stop.is_set():break
            try:
                packets=peer.poll()
                if peer.ready and direct is None:
                    emit('status',text='Red Radmin conectada. Probando ruta directa para la partida…')
                    direct=DirectRoute(peer.key,role,lambda data:peer.send(3,data),force_relay=os.environ.get('GENZERO_ROUTE_QA_RELAY')=='1')
                if peer.ready and direct and direct.state!='PROBING_DIRECT' and listener is None:
                    listener=socket.socket();listener.bind(('127.0.0.1',0));listener.listen(1);listener.setblocking(False)
                    udp=socket.socket(socket.AF_INET,socket.SOCK_DGRAM);udp.bind(('127.0.0.1',0));udp.setblocking(False)
                    emit('connected',tcp_port=listener.getsockname()[1],udp_port=udp.getsockname()[1],route=direct.state)
                for kind,payload in packets:
                    stats['relay_received']+=1
                    if kind==1:
                        if len(tcp_out)+len(payload)>131072:raise RuntimeError('El chat excedió la cola de transporte.')
                        tcp_out.extend(payload)
                    elif kind==2:
                        if direct:direct.stats['relay_received']+=1
                        if epoch and native_port and payload[:16]==epoch and 16<len(payload)<=16+4400:
                            udp.sendto(payload[16:],('127.0.0.1',native_port));stats['udp_received']+=1
                        else:stats['discarded']+=1
                    elif kind==3:
                        direct.receive_control(payload)
                if direct:
                    # Explicit subprocess-only QA fault injection, never enabled
                    # by the GUI or the delivered default configuration.
                    if os.environ.get('GENZERO_ROUTE_QA_OUTAGE')=='1'and direct.stats['direct_sent']>=150:
                        direct.force_relay=True
                    for payload in direct.poll():
                        if epoch and native_port and payload[:16]==epoch and 16<len(payload)<=4416:
                            udp.sendto(payload[16:],('127.0.0.1',native_port));stats['udp_received']+=1
                        else:stats['discarded']+=1
                    if direct.state!=last_route:
                        last_route=direct.state
                        emit('route',route=last_route)
                        emit('status',text={'P2P_DIRECT':'Conexión directa UDP confirmada.','PROBING_DIRECT':'Probando conexión directa UDP…','RADMIN_TCP_RELAY':'La conexión directa no responde; usando Radmin como respaldo.'}[last_route])
                if listener and local is None and select.select([listener],[],[],0)[0]:
                    local,address=listener.accept();local.setblocking(False)
                    if address[0]!='127.0.0.1':raise RuntimeError('Origen local inválido.')
                if local:
                    readable,writable,_=select.select([local],[local]if tcp_out else[],[],0)
                    if readable:
                        data=local.recv(4096)
                        if not data:
                            if persistent:leave_room();continue
                            break
                        peer.send(1,data);stats['relay_sent']+=1
                    if writable:
                        count=local.send(tcp_out);del tcp_out[:count]
                if udp and select.select([udp],[],[],0)[0]:
                    for _ in range(64):
                        try:data,address=udp.recvfrom(4401)
                        except (BlockingIOError,ConnectionResetError):break
                        if epoch and native_port and address==('127.0.0.1',native_port)and 0<len(data)<=4400:
                            if direct.send(epoch+data,lambda payload:peer.send(2,payload)):stats['udp_sent']+=1
                        else:stats['discarded']+=1
                if time.monotonic()-last_stats>1:
                    emit('stats',stats={**stats,**(direct.stats if direct else {})});last_stats=time.monotonic()
                time.sleep(.001)
            except BlockingIOError:
                continue
            except (OSError,ValueError,RuntimeError,TypeError,KeyError) as error:
                if not persistent or role not in (1,2) or isinstance(error,MembershipLost):
                    raise
                leave_room()
                emit('room_error',text=str(error))
    finally:
        for item in (local,listener,udp):
            if item:item.close()
        if direct:direct.close()
        if peer:peer.close()
        emit('stats',stats={**stats,**(direct.stats if direct else {})})

if __name__=='__main__':
    try:main()
    except Exception as error:
        emit('error',text=str(error));raise SystemExit(1)
