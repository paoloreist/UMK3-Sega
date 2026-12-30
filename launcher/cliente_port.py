"""Start only the isolated native client and read its own local evidence."""
from pathlib import Path
from datetime import datetime
import json
import os
import re
import subprocess
from hashlib import sha256
from FC2.local_dispatch37 import ROM
GAME = "https://www.fightcade.com/game/md_umk3u"
REPLAYS = "https://replay.fightcade.com/fbneo/md_umk3u/"

def digest(path):
    return sha256(path.read_bytes()).hexdigest()

PORT=Path(__file__).resolve().parent
CLIENT=PORT/"FC2"
MANIFEST="92a0c256858e7fc3d6866d7f754b93b94c674d7f7221956652fcb0c3bc451189"
ENGINE="221af813f8a56b70f6c6ed890ab443a74cd843fccbca04a2d3408e97e6f947cf"

DELAY_FILE=PORT/"fightcade_delay.json"

def load_delay():
    try:
        value=json.loads(DELAY_FILE.read_bytes())["frames"]
        if value=="Auto" or (type(value) is int and 0<=value<=15):
            return value
    except FileNotFoundError:
        return "Auto"
    except (KeyError,ValueError,TypeError):
        pass
    raise ValueError("Input delay inválido. Volvé a elegirlo.")

def load_history():
    try:
        value=json.loads(DELAY_FILE.read_bytes()).get("history","Auto")
        if value=="Auto" or (type(value) is int and value in (3,5,6,7)):return value
    except FileNotFoundError:return "Auto"
    except (AttributeError,ValueError):pass
    raise ValueError("Paquetes inválidos. Volvé a elegir el ajuste.")

def store_delay(frames,history="Auto"):
    if history!="Auto" and (type(history) is not int or history not in (3,5,6,7)):
        raise ValueError("Elegí Auto o 3, 5, 6 o 7 entradas.")
    if frames!="Auto" and (type(frames) is not int or not 0<=frames<=15):
        raise ValueError("Elegí de 0 a 15 cuadros.")
    tmp=DELAY_FILE.with_suffix(f".{os.getpid()}.tmp")
    tmp.write_text(json.dumps({"frames":frames,"history":history}),encoding="ascii")
    os.replace(tmp,DELAY_FILE)

def check():
    target=CLIENT/'MANIFEST.json'
    if digest(target)!=MANIFEST:
        raise ValueError("Cambió el cliente nativo de Fightcade.")
    files=json.loads(target.read_bytes())
    for file in ("fc2_client.py","runtime/pythonw.exe","Fightcade/fc2-electron/fc2-electron.exe",
                 "Fightcade/fc2-electron/resources/app/lib/main.js",
                 "Fightcade/fc2-electron/resources/app/lib/port-route.js",
                 "permanent_handler.py","local_dispatch37.py","protocol_route.py","game_lease.py",
                 "fc2_backend.exe","fc2_arguments.py","fc2_lan.py","nat_peer.py","owned_job.py",
                 "Fightcade/fc2-electron/resources/app/nativefier.json",
                 "served_dispatch37.py","backend05.py","fc2_ranked.py",
                 "fc2_detector.py","fc2_ggponet_original.dll","motor_ranked.py","motor.json",
                 "serie_nativa.py","fightcade_session.py","port_bridge_files.py","fc2_transport.py"):
        if digest(CLIENT/file)!=files[file]:
            raise ValueError("El cliente nativo cambió. Revisá "+file)
    if (digest(PORT/"red_fc/UMK3Prototype.exe")!=ENGINE or
        (CLIENT/json.loads((CLIENT/"motor.json").read_bytes())["port"]).resolve()!=PORT or
        digest(CLIENT/"games/mortal_kombat/UMK3-USA-Original.bin")!=ROM or
        any((CLIENT/name).exists() for name in ("qa_mando.py","port_test_config.json"))):
        raise ValueError("No coincide el motor, la ROM original o la configuración de juego.")

def start():
    check()
    env={k:v for k,v in os.environ.items() if not k.upper().startswith(
        ("GENZERO_","GENESIS_","UMK3_","LNG_","RNET_","PYTHON","SDL_"))}
    return subprocess.Popen([str(CLIENT/"runtime/pythonw.exe"),"-B","-X","utf8",
                            str(CLIENT/"fc2_client.py")],cwd=CLIENT,env=env,
                            creationflags=subprocess.CREATE_NO_WINDOW)

def history(client=CLIENT):
    result=[]
    for path in (client/"fc2_data").glob("port_*.json"):
        try:
            data=json.loads(path.read_bytes())
            match=data['match']
            if not re.fullmatch("[0-9]{13}-[0-9]{1,10}",match) or path.name!="port_"+match+".json":
                continue
            folder=path.parent/data["folder"]
            if not re.fullmatch(r"game_[0-9]{8}_[0-9]{6}_[a-f0-9]{6}",data["folder"]):
                continue
            session=folder/"sessions/native"
            details=json.loads((session/"resultado.json").read_bytes())
            d=json.loads((session/"descriptor.json").read_bytes())
            cert=json.loads((session/"RANKED_RESULTS.json").read_bytes())
            if (d["mode"]!="fightcade-served" or d["match_id"]!=match+"."+str(d["player"]-1)
                or data["side"]!=d["player"] or not data["peer_confirmed"] or details["private"]
                or data["ft"]!=d["ranked"] or not cert["terminal"] or not cert["peer_send_receipt"]
                or not cert["official_send_attempted"] or cert["engine"]!="UMK3Prototype"):
                continue
            points=[]
            scores=[0,0]
            for i,b in enumerate(details["bouts"],1):
                if (b["bout"]!=i or not b["peer_proof_agreed"] or b["sha256"] not in (ENGINE,"39377b52964ce7d8139ead1422756d43d744c80339a347b323ad0a36ecd1102d","2aa8be9b9c8f9baa79a8a457f6be7f12f8cf8529b5399400f1cb269491883bab","8e7273a8d0655b5fbc54149b2e40c8f087b227ae78bc638965060de6f6816037","90082bb8fdc04e84569e6cc6c34375932825dece2649a5fdc649559054d4defa","deab7d2a0f2c3e2c8ffcbdedd66977952de7384cbcdedeb72027680934fe855b","e48085bb131cbdc45d1eadd918e6a5d36dbb923100b0bb10194729e769b01237","8ae4aae591bff4e2e97494f179b757bb60891850f64147dd68ac2c8a7590ea2b","5def2f38365e8cedf5e3fcf3624ad1229d1e208b600a36d8b7ef05e1b2112c32") or
                    not b["submitted"] or b["desyncs"] or max(scores)>=data["ft"] or b["win"]["winner"] not in (1,2)):
                    raise ValueError("Comprobante incompleto")
                scores[b["win"]["winner"]-1]+=1
                if scores!=b["score"]:
                    raise ValueError("Secuencia inválida")
                points.append(scores.copy())
            if (scores!=data["score"] or max(scores)!=data["ft"] or scores!=details["score"]
                or points!=[e["scores"] for e in cert["events"]]):
                continue
            labels=["Jugador 1","Jugador 2"]
            labels[d["player"]-1]="Vos"
            result.append(dict(id=match,date=datetime.fromtimestamp(int(match[:13])/1000).strftime("%d/%m/%Y %H:%M"),
                        players=labels,target=data["ft"],score=scores,points=points,replay=REPLAYS+match,
                        native=True,official_listing=None,ranking_change=None))
        except (TypeError,AttributeError,ValueError,OSError,IndexError,KeyError,OverflowError):
            continue
    return result
