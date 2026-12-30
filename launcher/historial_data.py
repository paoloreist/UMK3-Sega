"""Read local match evidence. Opening the history never opens a network connection."""
from collections import defaultdict
from contextlib import closing
import secrets
import sqlite3
from datetime import datetime
from hashlib import sha256
from pathlib import Path
from statistics import mean
import json
import re
from registro_online import nickname, save_json
from formato_partida import MatchFormat

STORE_ERRORS=(OSError,sqlite3.Error)
FILTERS=("Todos","Fightcade","Kaillera","P2P directo","Radmin VPN")
ROUTES={"directa":"P2P directo", "kaillera_p2p":"Kaillera · P2P", "kaillera":"Kaillera · Servidor",
        "radmin":"Radmin VPN", "fightcade":"Fightcade"}
ROSTER=("Kano","Sonya","Jax","Nightwolf","Sub-Zero","Stryker","Sindel","Sektor",
        "Cyrax","Kung Lao","Kabal","Sheeva","Shang Tsung","Liu Kang","Smoke",
        "Kitana","Jade","Mileena","Scorpion","Reptile","Ermac","Sub-Zero clásico",
        "Smoke humano","Noob Saibot","Rain","Chameleon","Motaro","Shao Kahn")
MISSING="—"
MATCH=re.compile(r"[0-9]{13}-[0-9]{1,10}")
START=re.compile(r"^UMK3_HISTORY play tick=(\d+) mode=(\d+) p1=(\d+),(\d+) p2=(\d+),(\d+)")
WIN=re.compile(r"^UMK3_HISTORY result tick=(\d+) winner=([12])")
FT=re.compile(r"^UMK3_FT complete=\d+,\d+ target=1 winner=([12]) team=([0-9:\-]+)")
END=re.compile(r"^NETPLAY_DRIVER .*?desyncs=(\d+).*?confirmed=(\d+) refusal=(\w+)")
BAD=(KeyError,TypeError,OverflowError,ValueError,OSError,IndexError,AttributeError,RecursionError)

def read(path):
    try:
        if path.stat().st_size>4*1024*1024:return {}
        z=json.loads(path.read_bytes())
        return z if isinstance(z,dict) else {}
    except BAD:return {}

def clean_ms(value):
    return value if type(value) in (int,float) and 0<=value<=3000 else None

def team(one,two=None):
    return " + ".join(ROSTER[i] if 0<=i<len(ROSTER) else MISSING for i in (one,two) if i is not None)

def note(picks=None, winner=0):
    return dict(picks=picks or [MISSING,MISSING],winner=winner)

def evidence(log,teams,legacy=True):
    parts=[]
    ft=None
    sealed=gone=driver=desync=handoff=False
    frames=0
    if not log.is_file():return [],False,False
    with log.open('r',encoding='utf8',errors='replace') as stream:
        for ln in stream:
            if ln.startswith("UMK3_HISTORY "):
                m=START.match(ln)
                if m:
                    tick,mode,a,b,c,d=map(int,m.groups())
                    doubles=(teams==2 or (teams==0 and mode==1))
                    parts.append(note([team(a,b if doubles else None),team(c,d if doubles else None)]))
                m=WIN.match(ln)
                if m and parts and not parts[-1]["winner"]:parts[-1]["winner"]=int(m[2])
            elif ln.startswith("UMK3_FT "):
                m=FT.match(ln)
                if m:ft=(int(m[1]),m[2])
                if ln.startswith("UMK3_FT handoff ") and "scene=17" in ln:handoff=True
            elif ln.startswith("NETPLAY_DRIVER "):
                match=END.match(ln)
                if match:
                    driver=True
                    desync=bool(int(match[1])) or match[3]!="none"
                    frames=int(match[2])
            elif "coordinated stop complete" in ln:sealed=True
            elif "genesis_netplay: peer gone" in ln:gone=True
    good=driver and not desync and sealed and not gone
    if ft:
        side,encoded=ft
        if not parts:parts.append(note())
        if re.fullmatch(r"[12]:\d+:\d+:\d+:\d+",encoded):
            who,first,grid,second,other=map(int,encoded.split(":"))
            if who==side:
                parts[-1]["picks"][side-1]=team(first,second if teams==2 else None)
        parts[-1]["winner"]=side if good and handoff else 0
    if desync:
        for x in parts:x["winner"]=0
    # Old builds recorded no picks outside FT. Keep real sessions, skip failed handshakes.
    if legacy and not parts and driver and frames>=520:parts=[note()]
    return parts,good,desync

def file_key(text):
    return sha256(text.encode('utf8')).hexdigest()[:32]

def stamp(value):
    if type(value) not in (float,int) or not 946684800<=value<=7258118400:raise ValueError
    return value

def profile(data):
    return {"mean":clean_ms(data.get("mean_ms")), "initial":clean_ms(data.get('rtt_ms'))}

def net_entry(log):
    marker=re.fullmatch(r"partida-([0-9a-f]{8})-p([12])\.log",log.name)
    if not marker:return None
    info=read(log.with_suffix('.red.json'))
    route=info["route"]
    if route not in ROUTES or route=="fightcade":return None
    rules=MatchFormat.from_packet(info["format"])
    meta=read(log.with_suffix(".historia.json"))
    started=stamp(meta.get("stamp",log.stat().st_ctime))
    uid=file_key(log.name+"|"+str(started))
    seat=int(marker[2])-1
    names=meta.get("players",["",""])
    if type(names)!=list or len(names)!=2:names=["",""]
    source=meta.get("origin")
    lobby=source=="kaillera" or route.startswith("kaillera")
    key=meta.get("session","")
    ident=key if isinstance(key,str) and re.fullmatch("[a-f0-9]{32}",key) else uid
    parts,good,desync=evidence(log,rules.teams,legacy=not meta)
    if not parts:return None
    if meta and rules.target and not (meta.get("finished") and good):
        for p in parts:p["winner"]=0
    if route in ("directa","radmin") and not lobby and meta and rules.target and not meta.get("agreed"):
        for p in parts:p["winner"]=0
    return dict(id=uid,group=ident,route=route,lobby=lobby,stamp=started,rules=rules.packet(),
                seat=seat,names=list(map(nickname,names)),parts=parts,ok=good,desync=desync,**profile(info.get("profile",{})))

def cache_result(log):
    try:
        item=net_entry(log)
        if item:save_json(log.parent/"historial"/"partidas"/(item["id"]+".json"),item)
    except BAD:pass

def network_items(state):
    stored=state/"historial"/"partidas"
    data={}
    for p in stored.glob("*.json"):
        item=read(p)
        if item.get("id")==p.stem and type(item.get("group")) is str:
            data[p.stem]=item
    for log in state.glob("partida-*-p?.log"):
        try:
            meta=log.with_suffix('.historia.json')
            started=read(meta).get('stamp',log.stat().st_ctime)
            uid=file_key(log.name+"|"+str(started))
            cached=stored/(uid+'.json')
            if uid in data and cached.stat().st_mtime_ns>=max(log.stat().st_mtime_ns,meta.stat().st_mtime_ns if meta.is_file() else 0):continue
            item=net_entry(log)
            if item:
                data[item['id']]=item
                save_json(cached,item)
        except BAD:continue
    return list(data.values())

def fc_items(native, clients):
    all_rows={}
    for client in clients:
        try:
            known={r["id"]:r for r in native.history(client)}
        except BAD:known={}
        for folder in (client/'fc2_data').glob('game_*/sessions/native'):
            try:
                d=read(folder/'descriptor.json')
                details=read(folder/'resultado.json')
                if d.get('mode')!='fightcade-served' or details.get("private"):continue
                ident,side=d['match_id'].rsplit('.',1)
                if not MATCH.fullmatch(ident) or side not in ('0','1') or d['player'] not in (1,2):continue
                target=d.get('ranked',0)
                rules=MatchFormat(1,target,True)
                key='fc-'+ident
                card=known.get(ident)
                if card and card["target"]!=target:continue
                cert=read(folder/'RANKED_RESULTS.json')
                if cert.get('transport')=='private-loopback':continue
                verified=cert.get('events',[]) if cert.get('peer_send_receipt') else []
                bouts=details.get('bouts',[])
                count=max(len(card["points"]) if card else 0,len(bouts),len(verified),max([int(f.name[5:]) for f in folder.glob('pelea*') if re.fullmatch('pelea[1-9][0-9]{0,2}',f.name)]+[0]))
                games=[]
                prior=[0,0]
                for i in range(min(count,199)):
                    parts,valid,desync=evidence(folder/f'pelea{i+1}'/'port.log',1)
                    part=parts[-1] if parts else note()
                    winner=0
                    if card and i<len(card['points']):
                        point=card['points'][i]
                        winner=1 if point[0]>prior[0] else 2
                        prior=list(point)
                    elif target and i<len(verified):
                        event=verified[i]
                        w=event.get("winner")
                        if w in (1,2):
                            tmp=list(prior)
                            tmp[w-1]+=1
                            if tmp==event.get("scores"):
                                prior=tmp
                                winner=w
                    elif not target and i<len(bouts) and bouts[i].get('peer_proof_agreed') and not bouts[i].get('desyncs'):
                        w=bouts[i].get("win",{}).get("winner")
                        if w in (1,2):winner=w
                    if not winner and not parts:continue
                    part['winner']=winner
                    games.append(dict(id=key+'-'+str(i),group=key,route="fightcade",lobby=False,
                        stamp=stamp(int(ident.split('-')[0])/1000),rules=rules.packet(),seat=d['player']-1,
                        names=["",""],parts=[part],desync=desync,ok=bool(winner),certified=bool(card),
                        match=ident,**profile(read(folder/f'red_{i+1}.json'))))
                if games and (key not in all_rows or (bool(card),len(games))>(bool(all_rows[key][0].get("certified")),len(all_rows[key]))):
                    all_rows[key]=games
            except BAD:continue
    return [item for games in all_rows.values() for item in games]

def summarize(seq):
    seq=sorted(seq,key=lambda d:d['stamp'])
    r=seq[0]
    dt=datetime.fromtimestamp(stamp(r["stamp"]))
    rules=MatchFormat.from_packet(r['rules'])
    seat=r['seat']
    if seat not in (0,1):raise ValueError
    route=r['route']
    is_fc=route=='fightcade'
    mode=ROUTES[route]
    filters=[FILTERS[0]]
    if is_fc:filters.append(FILTERS[1])
    if r['lobby'] or route.startswith("kaillera"):filters.append(FILTERS[2])
    if route in ('directa','kaillera_p2p'):
        filters.append(FILTERS[3])
        if r['lobby']:mode=ROUTES['kaillera_p2p']
    if route=='radmin':
        filters.append(FILTERS[4])
        if r["lobby"]:mode="Kaillera · Radmin"
    pts=[0,0]
    games=[]
    ping=[];initial=[]
    for game in seq:
        if game['rules']!=r['rules'] or game['seat']!=seat or game['route']!=route:raise ValueError
        ms=clean_ms(game.get("mean"))
        base=clean_ms(game.get('initial'))
        if ms is not None:ping.append(ms)
        if base is not None:initial.append(base)
        for part in game["parts"]:
            p1,p2=part["picks"]
            if not isinstance(p1,str) or not isinstance(p2,str):raise ValueError
            w=part["winner"]
            if w in (1,2):pts[w-1]+=1
            games.append(dict(p1=p1,p2=p2,point=w,score=list(pts),mean=ms,initial=base))
    if not games:raise ValueError
    finish=bool(max(pts)) and not any(x.get("desync") for x in seq)
    if rules.target:
        finish=finish and max(pts)==rules.target and all(g['point'] for g in games)
        if is_fc:finish=finish and r.get("certified")
    elif not all(g["point"] for g in games):finish=False
    result=f"{pts[0]}–{pts[1]}" if any(pts) else "Sin resultado"
    if any(pts) and not finish:result+=" · parcial"
    if any(x.get("desync") for x in seq):result="Sin confirmar"
    fmt=rules.label
    if is_fc:fmt=("Ranked · FT"+str(rules.target)) if rules.target else 'Casual · 1 vs 1'
    rival=nickname(r["names"][1-seat]) or "Jugador "+str(2-seat)
    names=[]
    for side in ('p1','p2'):
        seen=list(dict.fromkeys(x[side] for x in games if x[side]!=MISSING))
        names.append(" / ".join(seen) or MISSING)
    return dict(key=r['group'],stamp=r['stamp'],date=dt.strftime("%d/%m/%Y %H:%M"),seat=seat,connection=mode,
                source=route,filters=filters,rival=rival,format=fmt,result=result,complete=bool(finish),picks=names,
                mean=round(mean(ping),1) if ping else None,initial=initial[0] if initial else None,games=games,
                smooth=rules.fluidez,match=r.get('match',''),certified=bool(r.get('certified')))

# Logs, cached bouts and Fightcade receipts are independent sources. A history
# deletion applies to one series in all views, even if that evidence is re-read.
# Store only opaque series hashes and a batch id. No names or replay data.
def _history_db(state):
    return state/"historial"/"borradas.sqlite3"

def remove_series(state,keys):
    ids={file_key("serie/"+k) for k in keys}
    if not ids:return None
    path=_history_db(state)
    path.parent.mkdir(parents=True,exist_ok=True)
    batch=secrets.token_hex(16)
    with closing(sqlite3.connect(path,timeout=1)) as db,db:
        db.execute("CREATE TABLE IF NOT EXISTS deleted (id TEXT PRIMARY KEY,batch TEXT NOT NULL)")
        db.executemany("INSERT OR IGNORE INTO deleted VALUES (?,?)",((k,batch) for k in ids))
        return batch if db.total_changes else None

def restore_series(state,batch):
    if not batch:return
    with closing(sqlite3.connect(_history_db(state),timeout=1)) as db,db:
        db.execute("DELETE FROM deleted WHERE batch=?",(batch,))

def _removed(state):
    path=_history_db(state)
    if not path.is_file():return set()
    with closing(sqlite3.connect(path,timeout=1)) as db:
        return {r[0] for r in db.execute("SELECT id FROM deleted")}

def collect(state,native,clients):
    rows=defaultdict(list)
    for g in network_items(state)+fc_items(native,clients):
        rows[g["group"]].append(g)
    result=[]
    deleted=_removed(state)
    for key,items in rows.items():
        if file_key("serie/"+key) in deleted:continue
        try:result.append(summarize(items))
        except BAD:continue
    return sorted(result,key=lambda r:r["stamp"],reverse=True)

def filter_rows(rows,choice,incomplete=False):
    return [r for r in rows if choice in r["filters"] and (not incomplete or not r["complete"])]

