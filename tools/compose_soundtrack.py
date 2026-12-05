'''Original procedural soundtrack; Python 3 + NumPy. No third-party recordings.'''
import pathlib, wave, numpy as np
SR=22050
TRACKS=[('Neon Awakening',132,45),('Digital Chaos',148,38),('Beyond the Spectrum',140,40),('Solar Echo',145,43),('Crystal Orbit',136,47),('Acid Dream',146,41),('Violet Signal',142,44),('Quantum Drift',138,42),('Star Garden',144,46),('Lolita Journey',134,45)]
SCALES=[(0,2,3,5,7,8,10),(0,1,3,5,7,8,10),(0,2,3,5,7,9,10),(0,2,4,5,7,9,11)]
PROGS=[(0,5,3,6),(0,0,1,5),(0,3,5,4),(0,6,3,5),(0,4,5,3),(0,1,0,6),(0,5,6,4),(0,3,1,4),(0,4,3,5),(0,5,3,4)]
BARS=128
def hz(n):return 440*2**((n-69)/12)
def time(d):return np.arange(round(d*SR))/SR
def env(t,a,r):return np.minimum(t/a,1)*np.minimum(np.maximum((len(t)/SR-t)/r,0),1)
def render(i,out):
 name,bpm,root=TRACKS[i];beat=60/bpm;rng=np.random.default_rng(3026+i*519);scale=SCALES[i%4];prog=PROGS[i];n=round(BARS*4*beat*SR);mix=np.zeros(n,np.float32);mel=np.zeros(n,np.float32)
 def put(buf,sig,b):
  a=round(b*beat*SR);z=min(len(buf),a+len(sig));buf[a:z]+=sig[:z-a]
 def degree(d):return scale[d%7]+12*(d//7)
 t=time(beat*.86);kick=.76*np.sin(2*np.pi*(49*t+(91+i)*.024*(1-np.exp(-t/.024))))*np.exp(-t*13)*np.minimum(t/.002,1)
 def noisehit(d,decay,amp):
  t=time(d);v=rng.uniform(-1,1,len(t));return (v-np.roll(v,1))*amp*np.exp(-t*decay)*env(t,.002,.02)
 hat=noisehit(.12,48,.065);op=noisehit(.30,12,.048);clap=noisehit(.19,19,.083)
 bc={};lc={};pc={}
 def bass(note):
  if note not in bc:
   t=time(beat*.228);p=2*np.pi*hz(note)*t;bc[note]=(.19*np.sin(p)+.085*np.sin(2*p)+.038*np.sin(3*p)+.018*np.sin(4*p))*env(t,.004,.018)*np.exp(-t*4)
  return bc[note]
 def lead(note,d,bright):
  key=(note,d,bright)
  if key not in lc:
   t=time(beat*d);p=2*np.pi*hz(note)*t;mod=(.55+i*.07)*np.exp(-t*(4 if bright else 8));lc[key]=.083*(np.sin(p+mod*np.sin(2*p))+.34*np.sin(p*1.003)+.17*np.sin(2*p))*env(t,.009,.05)*np.exp(-t*(2 if bright else 5))
  return lc[key]
 def pad(deg):
  if deg not in pc:
   t=time(beat*8);v=np.zeros(len(t))
   for j in (0,2,4,6):
    p=2*np.pi*hz(root+12+degree(deg+j))*t;v+=.022*(np.sin(p)+.3*np.sin(p*1.004)+.16*np.sin(2*p))
   pc[deg]=v*env(t,beat*.85,beat*1.3)*(.83+.17*np.cos(2*np.pi*t/beat))
  return pc[deg]
 motif=[0,4,2,6,4,2,7,4,0,2,4,6,7,4,2,1];motif=motif[i:]+motif[:i]
 for bar in range(BARS):
  b=bar*4;deg=prog[(bar//4)%4];note=root+degree(deg)-12;drums=not(48<=bar<60);full=16<=bar<48 or 64<=bar<112
  if drums:
   for k in range(4):
    if bar>=4 and (bar<124 or k<2):put(mix,kick,b+k)
    if 8<=bar<124:
     for s in (1,2,3):put(mix,bass(note+(12 if full and s==3 and (k+bar+i)%8==3 else 0)),b+k+s*.25)
    if 12<=bar<124:put(mix,op,b+k+.5)
    if full or 60<=bar<64:
     for s in (0,.25,.75):put(mix,hat*(.65 if s==0 else 1),b+k+s)
     if k%2:put(mix,clap,b+k)
  if bar%2==0:put(mel,pad(deg),b)
  if 12<=bar<120:
   for s in range(16):
    if (bar<32 or 48<=bar<64 or bar>=112) and s%2:continue
    if (s+bar+i)%11==0:continue
    d=motif[(s+(bar//8%2)*3)%16]+deg;put(mel,lead(root+(24 if i%2 else 12)+degree(d),.23 if full else .42,full),b+s*.25)
  if 80<=bar<112 and bar%4 in (0,2):
   for j,d in enumerate((0,2,4,6)):put(mel,lead(root+24+degree(deg+d),.85,True)*.75,b+j)
  if bar%16==15 and bar<112:
   t=time(beat*2);v=rng.uniform(-1,1,len(t));put(mix,(v-np.roll(v,1))*.035*(t/(2*beat))**2*env(t,.04,.02),b+2)
 mix+=mel
 for beats,gain in ((.75,.27),(1.5,.13),(2.25,.055)):
  k=round(beats*beat*SR);mix[k:]+=mel[:-k]*gain
 mix=np.tanh(mix*1.15);mix*=.90/max(float(np.max(np.abs(mix))),1e-6);k=SR*2;mix[:k]*=np.linspace(0,1,k);k=SR*5;mix[-k:]*=np.linspace(1,0,k)
 with wave.open(str(out/f'track{i+1:02}.wav'),'wb') as w:w.setparams((1,2,SR,0,'NONE','not compressed'));w.writeframes((mix*32767).astype('<i2').tobytes())
 print(f'{i+1:02} {name}: {n/SR:.2f}s, {bpm} BPM',flush=True)
if __name__=='__main__':
 out=pathlib.Path(__file__).resolve().parent.parent/'music';out.mkdir(exist_ok=True)
 for i in range(len(TRACKS)):render(i,out)
