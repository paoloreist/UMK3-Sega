"""Adapt GenZero 70's ranked handshake to a confirmed native bout boundary.

This adapter does not connect to any service. The host supplies peer messages.
QA uses an isolated loopback SDK. A local receipt is never a web confirmation.
"""
from hashlib import sha256
import json
from fc2_ranked import Ranked, Timeline


class SerieNativa(Ranked):
    def __init__(self, session):
        super().__init__(session)
        self.q.joinpath('gens').mkdir(exist_ok=True)
        self.boundary = None
        self.bus = b''

    def finish_bout(self, trace, win, proof):
        if self.index or self.done or self.boundary or len(self.committed) != self.last_index:
            raise ValueError("Otra pelea está abierta o la serie ya terminó.")
        if Timeline().update(trace) != [win]:
            raise ValueError("El motor y el detector difieren.")
        # Each new native process starts a new winner counter. Accumulate only
        # the validated point, retaining the complete confirmed bus for audit.
        scores = self.committed[-1]['scores'].copy() if self.committed else [0, 0]
        scores[win['winner'] - 1] += 1
        event = dict(win, scores=scores, frame=len(self.bus)//3 + win['frame'])
        self.bus += trace
        self.timeline.events = self.committed + [event]
        cut = len(self.bus)//3
        self.boundary = [cut, self.last_index+1, proof, sha256(self.bus).hexdigest(), scores]
        self.begin(self.last_index+1, cut)

    def snapshot(self):
        if self.boundary and self.target == self.boundary[0]:
            return self.boundary.copy()
        raise ValueError("Corte de pelea distinto.")

    def tick(self):
        if not self.boundary:
            return False
        super().poll()
        if self.index is not None:
            return False
        self.boundary = None
        # Only a verified website entry can confirm publication.
        report = self.q/'RANKED_RESULTS.json'
        data = json.loads(report.read_bytes())
        data.update(official_send_attempted=not self.s.qa, official_server_acceptance_verified=None,
                    transport='private-loopback' if self.s.qa else 'fightcade-served', engine='UMK3Prototype')
        report.write_text(json.dumps(data, indent=2), encoding='ascii')
        return True

