"""Atomic JSON handoff between the Windows test processes."""
import json, uuid
import time

def write(path,data,*,indent=None):
    temp=path.with_name(path.name+"."+uuid.uuid4().hex+".tmp")
    temp.write_text(json.dumps(data,indent=indent),encoding="ascii")
    deadline=time.monotonic()+2
    while True:
        try:
            temp.replace(path)
            return
        except PermissionError:
            if time.monotonic()>=deadline:
                raise
            time.sleep(.01)

def read(path):
    deadline=time.monotonic()+2
    while True:
        try:
            return json.loads(path.read_text(encoding="ascii"))
        except PermissionError:
            if time.monotonic()>=deadline:
                raise
            time.sleep(.01)

