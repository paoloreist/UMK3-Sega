"""Profiles for the port's native two-player link. No public service calls."""
import time, struct

def fc_profile(rtt,spread,retries):
    # RTT and excess over median are in ms. Allow for one-way jitter.
    pressure=rtt+2*spread
    delay=sum(pressure>limit for limit in (66,122,178))
    pred=max(6,min(12,4+(pressure+32)//33-delay))
    bundle=6 if (retries and rtt<75) or spread>=25 else 5 if spread>=10 or rtt>=95 else 3
    return dict(delay=delay,pred=pred,bundle=bundle,preview=int(delay==0 and spread<=22),
                rtt_ms=rtt,spread_ms=spread,retried=bool(retries))

