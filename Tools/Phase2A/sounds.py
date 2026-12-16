"""Deterministic household one-shots. No recorded samples."""
from pathlib import Path
import numpy as np
import wave,hashlib,json
out=Path(__file__).resolve().parents[2]/'Saved/Phase2A'
out.mkdir(exist_ok=True,parents=True)
rng=np.random.default_rng(980523)
rate=32000
manifest={}
def write(name,x):
    x*=np.clip(np.minimum(np.arange(len(x)),np.arange(len(x))[::-1])/160,0,1)
    x*=.63/max(abs(x))
    data=(x*32767).astype('<i2').tobytes()
    file=out/(name+'.wav')
    with wave.open(str(file),'wb') as f:
        f.setparams((1,2,rate,0,'NONE',''))
        f.writeframes(data)
    manifest[name]=hashlib.sha256(file.read_bytes()).hexdigest()
t=np.arange(rate*2)/rate
tone=lambda hz,s: np.sin(2*np.pi*hz*s)
def hit(at,decay,pitches):
    s=np.maximum(t-at,0)
    return sum(tone(hz,s)/(i+1) for i,hz in enumerate(pitches))*np.exp(-decay*s)
write('Dishes',sum(hit(at,9,[860+j*34,1381,3212,3871]) for j,at in enumerate([0,.09,.33,.39])))
write('Chop',sum(hit(at,46,[163,338,670,1293]) for at in [0,.29,.52]) + hit(.55,21,[779,831]))
x=np.diff(rng.normal(size=len(t)+1))*.08
for i in range(88):
    at=rng.uniform(.03,1.86)
    s=np.maximum(t-at,0)
    x+=tone(rng.uniform(280,1400),s*(1+s*7))*np.exp(-90*s)*.42
write('Wash',x*np.sin(np.pi*t/2))
(out/'sounds.json').write_text(json.dumps(manifest,indent=2))
