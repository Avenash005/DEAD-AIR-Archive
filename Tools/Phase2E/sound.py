from pathlib import Path
import numpy as np, wave
out=Path(__file__).resolve().parents[2]/'ArtSource/Phase2E'
rng=np.random.default_rng(201998)
for key,duration in dict(Yard=2.3,Snarl=1.15,Tap=1.3,Knot=1.72,Steps=2.6,Susurrus=2.7,Room=1.6,Skid=3.1,Clatter=.94,Pant=2.2,Cry=1.8,Rush=1.3,Wail=1.21,Cloth=2.4).items():
    t=np.arange(round(duration*48000))/48000
    n=rng.normal(size=len(t))
    low=np.convolve(n,np.ones(40)/6.32,'same')
    y=0*t
    def chirp(f):return np.sin(np.cumsum(f)*np.pi/24000)
    def env(x,a,b):return np.clip(x/a,0,1)*np.exp(-np.maximum(0,x)*b)
    if key in ('Yard','Snarl'):
        for start in ([0,.44,1.32] if key=='Yard' else [0,.35]):
            x=t-start
            f=(155+165*np.exp(-((x-.056)/.054)**2)+rng.uniform(-18,18))*(1+.045*np.sin(x*115))
            y+=env(x,.034,10)*np.tanh(1.4*chirp(f)+chirp(f*2.07)+.7*chirp(f*3.91)+.32*low+.12*n)
        if key=='Yard':y=np.convolve(y,np.ones(26)/26,'same')+.23*np.roll(y,5400)
    elif key in ('Cry','Wail'):
        f=(270 if key=='Cry' else 430)+209*np.sin(np.pi*t/duration)+15*np.sin(55*t)+61*np.sin(9*t)
        y=(chirp(f)+.78*chirp(2*f)+.52*chirp(f*3.05)+.18*n)*env(t,.08,.82)*np.minimum(1,(duration-t)*4)
    elif key in ('Tap','Knot','Clatter','Steps','Room'):
        for x0 in dict(Tap=[0,.2,.72],Knot=[0,.34,.48,1.1],Steps=[0,.64,1.3,1.89],Clatter=[0,.08,.14,.39],Room=[.2,1.1])[key]:
            x=t-x0
            f=rng.uniform(1030,1760) if key=='Clatter' else rng.uniform(82,118) if key=='Steps' else rng.uniform(139,246)
            y+=env(x,.003,13 if key=='Clatter' else 19)*(np.sin(x*f*6.28)+.53*np.sin(x*f*11)+.52*low+.1*n)
    elif key=='Skid':
        y=(chirp(124+46*np.sin(t*12))+.6*low+.1*n)*(.45+.32*np.sin(t*17))
    else:
        y=(low+.22*n)*np.sin(np.pi*t/duration)**2
        if key=='Susurrus':y=(y+.42*n)*(.48+.41*np.sin(t*15))*np.sin(t*8)**2
        if key=='Rush':y*=np.exp(2*t)
        if key=='Pant':y*=np.abs(np.sin(t*6))
    y*=np.clip((duration-t)*28,0,1)
    with wave.open(str(out/(key+'.wav')),'wb') as w:
        w.setparams((1,2,48000,0,'NONE',''))
        w.writeframes((y*18500/np.max(abs(y))).astype('<i2').tobytes())
