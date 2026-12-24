"""Offline model of the three official md_umk3u detector predicates.

This state machine alone never submits results; fc2_ranked certifies the corrected timeline.
Input bytes must come from verified Sega bus reads, not swapped host RAM.
"""
from dataclasses import dataclass,asdict

@dataclass
class Detector:
 frame:int=0
 state:int=1
 frame_start:int=0
 start_run:int=0
 p1_run:int=0
 p2_run:int=0
 p1_start:int=0
 p2_start:int=0
 score1:int=0
 score2:int=0

 def snapshot(self):return asdict(self)
 @classmethod
 def restore(cls,snapshot):return cls(**snapshot)

 def update(self,start,p1,p2,reset=False):
  if any(type(v)is not int or not 0<=v<=255 for v in(start,p1,p2)):raise ValueError('Three bus bytes required')
  self.frame+=1
  self.start_run=self.start_run+1 if start==1 else 0
  detected=self.start_run>=30
  if detected:self.p1_start=p1;self.p2_start=p2
  self.p1_run=self.p1_run+1 if not detected and p1>self.p1_start else 0
  self.p2_run=self.p2_run+1 if not detected and p2>self.p2_start else 0
  if reset:self.state=1
  events=[]
  if self.state==1 and detected:
   self.state=2
   # Native DetectorSetState records WAIT_START time, not WAIT_WINNER time.
  elif self.state==2 and self.frame-self.frame_start>300:
   winners=[]
   if self.p1_run>=30:winners.append(1)
   if self.p2_run>=30:winners.append(2)
   for w in winners:
    if w==1:self.score1+=1
    else:self.score2+=1
    self.state=1;self.frame_start=self.frame
    events.append({'frame':self.frame,'winner':w,'scores':[self.score1,self.score2]})
  return events
