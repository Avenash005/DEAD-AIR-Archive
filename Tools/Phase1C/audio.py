"""Synthesize original, deterministic mono PCM sources with no samples."""
from pathlib import Path
import wave, shutil
import numpy as np

root = Path(__file__).resolve().parents[2]
assert shutil.disk_usage(root).free > 16*2**30
out = root/'Saved/Phase1C/Audio'
out.mkdir(parents=True, exist_ok=True)
sr = 24000
rng = np.random.default_rng(2310)

def sound(name, duration, function):
    t = np.arange(round(duration*sr))/sr
    n = rng.standard_normal(t.shape)
    wave_data = function(t,n)
    wave_data *= np.minimum(1,t*400)*np.minimum(1,(duration-t)*400)
    pcm = np.clip(wave_data*28000,-32767,32767).astype('<i2')
    with wave.open(str(out/(name+'.wav')),'wb') as f:
        f.setparams((1,2,sr,0,'NONE',''))
        f.writeframes(pcm.tobytes())

def tone(hz,t):
    return np.sin(2*np.pi*hz*t)

sound('Hiss',2,lambda t,n:.16*n*(.7+.3*tone(13,t))+.05*tone(100,t))
sound('Snap',.18,lambda t,n:(.35*n+.5*tone(920,t))*np.exp(-55*t)+.28*n*np.exp(-120*abs(t-.048)))
sound('Hinge',.95,lambda t,n:(.25*tone(206,t+.001*tone(6,t))+.1*tone(413,t)+.06*n)*np.sin(np.pi*t/.95)**2+.23*n*np.exp(-65*abs(t-.83)))
sound('Rain',6,lambda t,n:.11*np.convolve(n,np.ones(6)/3,'same')*(.82+.18*tone(.5,t))+.06*tone(50,t)+.03*tone(99,t))
sound('Beacon',1.55,lambda t,n:sum(.27*tone(h,t)*np.exp(-4*np.maximum(0,t-d))*(t>d) for h,d in [(586,0),(738,.22),(880,.44)]))
sound('Fault',.4,lambda t,n:.41*tone(107,t)*np.exp(-5*t)+.1*n*np.exp(-16*t))
sound('Ring',1.35,lambda t,n:(.3*tone(905,t)+.17*tone(1270,t))*(.55+.45*tone(19,t))*((t%0.75)<.51))
print('Generated seven mono sound sources')
