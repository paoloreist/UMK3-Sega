"""MP4 capture of the emulator's own frames/audio; no desktop or microphone."""
from pathlib import Path
import ctypes as C,json,mmap,os,struct,subprocess,sys,time,uuid

SLOTS=32;PIXELS=320*240*3;PACKET=16+PIXELS+882*4;HEADER=256;SIZE=HEADER+SLOTS*PACKET
def u32(m,o):return struct.unpack_from('<I',m,o)[0]
def put(m,o,v):struct.pack_into('<I',m,o,v)
def chunk(kind,data):return kind+struct.pack('<I',len(data))+data+(b'\0'if len(data)%2 else b'')
def listing(kind,data):return chunk(b'LIST',kind+data)
def avi_header(fps,rate):
 # Streaming RIFF/AVI: unknown length; the encoder reads until stdin closes.
 main=struct.pack('<14I',1000000//fps,0,0,0,0,0,2,0,320,240,0,0,0,0)
 video=struct.pack('<4s4sIHH8I4h',b'vids',b'DIB ',0,0,0,0,1,fps,0,0,PIXELS,0xffffffff,0,0,0,320,240)
 bitmap=struct.pack('<IiiHH6I',40,320,240,1,24,0,PIXELS,0,0,0,0)
 audio=struct.pack('<4s4sIHH8I4h',b'auds',b'\0'*4,0,0,0,0,4,rate*4,0,0,882*4,0xffffffff,4,0,0,0,0)
 pcm=struct.pack('<HHIIHH',1,2,rate,rate*4,4,16)
 hd=listing(b'hdrl',chunk(b'avih',main)+listing(b'strl',chunk(b'strh',video)+chunk(b'strf',bitmap))+listing(b'strl',chunk(b'strh',audio)+chunk(b'strf',pcm)))
 return b'RIFF'+struct.pack('<I',0xffffffff)+b'AVI '+hd+b'LIST'+struct.pack('<I',0xffffffff)+b'movi'

def publish_local_fightcade(marker,pid,directory):
 temporary=marker.with_suffix('.tmp')
 temporary.write_text(json.dumps({'pid':pid,'directory':str(directory)}),encoding='utf-8')
 temporary.replace(marker)

def local_fightcade_pid(root):
 from observer_processes import matches
 data=Path(root).resolve()/'fc2_data'
 for marker in data.glob('local_video_local_*.json'):
  try:
   session=data/marker.stem.removeprefix('local_video_')/'local/MortalKombat'
   descriptor=json.loads(marker.read_text(encoding='utf-8'));pid=descriptor['pid']
   if type(pid)is int and pid>0 and Path(descriptor['directory']).resolve()==session and matches(pid,session/'Gens15MHZero.exe'):
    return pid
  except (ValueError,OSError,KeyError,TypeError):continue
 return None

class VideoRecorder:
 def __init__(self,root):self.root=Path(root);self.proc=None;self.map=None;self.directory=None;self.error=None
 def start(self,pid):
  if self.proc:raise ValueError('Ya hay una grabación en curso.')
  if not isinstance(pid,int)or pid<1:raise ValueError('No hay una partida abierta para grabar.')
  encoder=self.root/'tools/video/ffmpeg.exe'
  if not encoder.is_file():raise ValueError('Falta el codificador MP4 del paquete.')
  (self.root/'videos').mkdir(exist_ok=True);folder=self.root/'local';folder.mkdir(exist_ok=True)
  self.directory=folder/('video_'+time.strftime('%Y%m%d_%H%M%S')+'_'+uuid.uuid4().hex[:6]);self.directory.mkdir()
  self.map=mmap.mmap(-1,SIZE,tagname='Local\\GenZeroVideo_'+str(pid));self.map[:HEADER]=b'\0'*HEADER
  put(self.map,0,0x31565a47);put(self.map,4,1)
  (self.directory/'REQUEST.json').write_text(json.dumps({'pid':pid,'format':'MP4 H.264/AAC','created':time.time()},indent=2))
  cmd=[sys.executable,str(self.root/'video_capture.py'),'--worker',str(pid),str(self.directory)]
  try:self.proc=subprocess.Popen(cmd,cwd=self.root,creationflags=subprocess.CREATE_NO_WINDOW)
  except Exception:self.map.close();self.map=None;raise
  return self.directory
 def stop(self):
  if self.map and u32(self.map,16)==1:put(self.map,16,2)
  if self.directory:(self.directory/'STOP.txt').write_text('Stop requested')
 def poll(self):
  if not self.proc:return None
  if self.proc.poll()is None:return None
  self.proc=None
  if self.map:put(self.map,16,4);self.map.close();self.map=None
  result=self.directory/'RESULT.json'
  if result.exists():return json.loads(result.read_text(encoding='utf-8'))
  return {'status':'ERROR','error':'El grabador se cerró antes de guardar el resultado. Revisá '+str(self.directory)}
 def wait(self,timeout=15):
  if self.proc:self.proc.wait(timeout=timeout)
  return self.poll()

def worker(root,pid,folder):
 root=Path(root);folder=Path(folder);m=None;encoder=None;log=None;handle=None
 report={'status':'ERROR','frames':0,'samples':0,'peak':0,'pid':pid};began=time.monotonic()
 try:
  k=C.WinDLL('kernel32',use_last_error=True);k.OpenProcess.argtypes=[C.c_uint,C.c_int,C.c_uint];k.OpenProcess.restype=C.c_void_p;k.WaitForSingleObject.argtypes=[C.c_void_p,C.c_uint];k.CloseHandle.argtypes=[C.c_void_p]
  handle=k.OpenProcess(0x100000,False,pid)
  if not handle:raise RuntimeError('La partida ya se cerró.')
  m=mmap.mmap(-1,SIZE,tagname='Local\\GenZeroVideo_'+str(pid))
  while u32(m,16)!=6:
   if (folder/'STOP.txt').exists()or k.WaitForSingleObject(handle,0)==0:raise RuntimeError('No se recibieron cuadros del juego.')
   if u32(m,16)==3:raise RuntimeError('Captura rechazada: '+str(u32(m,20)))
   if time.monotonic()-began>30:raise RuntimeError('No llegaron cuadros: iniciá o reanudá la partida antes de grabar.')
   time.sleep(.01)
  fps,rate=u32(m,24),u32(m,28);report.update(fps=fps,rate=rate,width=640,height=480)
  if fps not in (50,60)or rate not in (11025,22050,44100):raise RuntimeError('Formato de captura no compatible.')
  name=folder.name.removeprefix('video_');target=root/'videos'/(name+'.mp4');partial=root/'videos'/(name+'.en_curso.mp4');log=open(folder/'ENCODER.log','wb')
  cmd=[str(root/'tools/video/ffmpeg.exe'),'-hide_banner','-loglevel','warning','-nostdin','-y','-probesize','32','-analyzeduration','0','-f','avi','-i','pipe:0','-map','0:v:0','-map','0:a:0','-vf','scale=640:480:flags=neighbor,setsar=1','-c:v','libx264','-preset','veryfast','-crf','18','-pix_fmt','yuv420p','-threads','2','-c:a','aac','-b:a','192k','-movflags','+frag_keyframe+empty_moov+default_base_moof','-f','mp4',str(partial)]
  encoder=subprocess.Popen(cmd,stdin=subprocess.PIPE,stdout=subprocess.DEVNULL,stderr=log,creationflags=subprocess.CREATE_NO_WINDOW)
  encoder.stdin.write(avi_header(fps,rate));encoder.stdin.flush();put(m,16,1)
  # The emulation producer never waits. Only this separate worker can block on I/O.
  while True:
   w,r,state=u32(m,8),u32(m,12),u32(m,16)
   if w>r:
    o=HEADER+(r%SLOTS)*PACKET;packet=m[o:o+PACKET];serial,n,frame,peak=struct.unpack_from('<4I',packet)
    if serial!=r or not 1<=n<=882:raise RuntimeError('Paquete audiovisual inválido.')
    put(m,12,r+1)
    encoder.stdin.write(chunk(b'00db',packet[16:16+PIXELS]))
    # Match the exact video timebase also at 11025/60, where Gens rounds Seg_Length.
    need=((r+1)*rate)//fps-(r*rate)//fps
    pcm=packet[16+PIXELS:16+PIXELS+n*4]
    if need!=n:pcm=b''.join(pcm[(i*n//need)*4:(i*n//need+1)*4]for i in range(need))
    encoder.stdin.write(chunk(b'01wb',pcm));report['frames']+=1;report['samples']+=need;report['peak']=max(report['peak'],peak)
    continue
   if state in (2,3,4)or (folder/'STOP.txt').exists()or k.WaitForSingleObject(handle,0)==0:break
   time.sleep(.002)
  report['capture_error']=u32(m,20)
  encoder.stdin.close();encoder.wait(timeout=30)
  if encoder.returncode:raise RuntimeError('Falló la compresión MP4. Revisá ENCODER.log.')
  if not partial.is_file()or partial.stat().st_size<1000:raise RuntimeError('El video quedó vacío.')
  partial.replace(target);report.update(status='PARTIAL'if report['capture_error']else'PASS',path=str(target),duration=report['frames']/fps,bytes=target.stat().st_size)
  if report['capture_error']:report['error']='La captura se detuvo (código '+str(report['capture_error'])+'); la partida siguió funcionando.'
 except Exception as e:report['error']=str(e)
 finally:
  if encoder and encoder.poll()is None:
   try:encoder.stdin.close();encoder.wait(timeout=10)
   except Exception:encoder.terminate();encoder.wait(timeout=5)
  if log:log.close()
  if m:put(m,16,4);m.close()
  if handle:k.CloseHandle(handle)
  report['elapsed']=time.monotonic()-began
  (folder/'RESULT.json').write_text(json.dumps(report,indent=2,ensure_ascii=False),encoding='utf-8')

if __name__=='__main__':
 if len(sys.argv)==4 and sys.argv[1]=='--worker':worker(Path(__file__).resolve().parent,int(sys.argv[2]),sys.argv[3])
