"""Original mono sources. Optionally validate/stage a licensed local spoken cue."""
from pathlib import Path
import hashlib, json, argparse
import numpy as np
from scipy import signal
from scipy.io import wavfile
root=Path(__file__).resolve().parents[2]
out=root/'Saved/Phase1C1/Audio'
out.mkdir(exist_ok=True,parents=True)
args=argparse.ArgumentParser()
args.add_argument('--voice',type=Path)
args.add_argument('--rights',type=Path)
opt=args.parse_args()
fs=32000
rng=np.random.default_rng(2310)
manifest={}
def bed(name,length,lo,hi,loop=True):
    n=fs*length
    t=np.arange(n)/fs
    def noise(a,b):
        f=np.fft.rfftfreq(n,1/fs)
        return np.fft.irfft(np.fft.rfft(rng.standard_normal(n))/np.sqrt(1+(f/b)**8+(a/(f+.01))**6))
    def tone(hz):return np.sin(2*np.pi*hz*t)
    x=noise(lo,hi)*(.014 if name=="Drip" else 1)
    if name in ('Pane','Roof','Drip'):
        count={'Pane':77,'Roof':148,'Drip':1}[name]*length
        for start in rng.integers(n,size=count):
            idx=np.arange(fs//9)
            s=idx/fs
            freq=rng.uniform(lo,hi)
            drop=np.exp(-s*rng.uniform(37,180))*np.sin(2*np.pi*freq*s*(1+2*s))
            x[(idx+start)%n]+=drop*rng.uniform(.3,2)
    if name=='Fan': x+=.19*tone(96)+.15*tone(48)
    if name=='Ballast': x+=.7*tone(100)+.35*tone(200)+.14*tone(400)
    if name=='Wind': x+=.025*np.sin(2*np.pi*340*t+50*tone(.25))
    x*=.87+.1*tone(3/length)+.09*tone((16 if name=='Fan' else 1)/length)
    if not loop:
        if name in ('Near','Far'):
            x+=noise(67,151)*.8+noise(170,1450)*np.exp(-t*6)*(.57 if name=='Near' else .1)
            x*=np.minimum(t*39,1)*np.exp(-.54*t)*(.85+.24*tone(1)+.19*tone(3))
        elif name=='Tune':
            x=x*.46+np.sin(2*np.pi*(870*t-510*t*t))
            x*=np.exp(-14*t)
        else:
            x+=noise(470,3500)*.18
            x*=np.exp(-19*t)+.4*np.exp(-50*abs(t-.075))
        x*=np.clip(np.minimum(t,length-t)*270,0,1)
    else:
        # Circular overlap across 100 ms of the seam
        k=fs//10
        a=np.linspace(0,np.pi/2,k)
        x[:k]=x[:k]*np.sin(a)+x[-k:]*np.cos(a)
        x=x[:-k]
    save(name,x,loop,'Original procedural synthesis')
def save(name,x,loop,origin):
    x=x-x.mean()
    x*=min(.71/max(abs(x)),(.115 if loop else .104)/np.std(x))
    path=out/(name+'.wav')
    wavfile.write(path,fs,(x*32767).astype('<i2'))
    manifest[name]=dict(origin=origin,seconds=len(x)/fs,loop=loop,
        peak_dBFS=round(float(20*np.log10(max(abs(x)))),2),sha256=hashlib.sha256(path.read_bytes()).hexdigest())
for spec in [('Downpour',11,160,4100),('Pane',7,1300,6600),('Roof',9,175,920),
             ('Wind',12,65,440),('Drip',8,910,1700),('Fan',6,65,360),('Ballast',5,95,620),
             ('Near',7,31,221,False),('Far',9,32,121,False),('Sole',1,55,250,False),
             ('Heel',1,85,345,False),('Tune',1,490,5400,False)]:
    bed(*spec)
if opt.voice:
    assert opt.rights and opt.rights.read_text().strip(), 'Provide local provenance and reuse terms'
    rate,v=wavfile.read(opt.voice)
    assert rate==fs and v.ndim==1 and v.dtype==np.int16 and 0<len(v)<=fs*12 and v.std()>1
    save('Voice',v.astype(float),False,opt.rights.read_text().strip())
(out/'manifest.json').write_text(json.dumps(manifest,indent=2))
