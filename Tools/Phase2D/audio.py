from pathlib import Path
import wave,numpy as np
out=Path(__file__).resolve().parents[2]/'ArtSource/Phase2D'
rng=np.random.default_rng(476)
for name,seconds,freq,decay,count in [
 ('Grind',1.8,117,2,2),('Scrape',1.2,179,3,3),('Chink',.63,1207,8,3),
 ('Smash',1,2403,16,19),('Arc',.36,97,12,5),('Burn',2.4,74,3,43),
 ('Strike',.34,2011,36,3),('Jolt',.41,203,11,4),('Haul',2.1,85,3,8),
 ('Fall',1.2,62,6,5),('Breath',2.6,230,3,2),('Trip',.53,51,14,2),
 ('Chuckle',1.52,173,11,10),('Gasp',.77,298,5,1),('Carrier',4,100,1,1)]:
    t=np.arange(int(seconds*48000))/48000
    n=rng.normal(size=len(t))
    soft=np.convolve(n,np.ones(32)/6,'same')
    y=t*0
    for i in range(count):
        x=np.maximum(0,t-i*seconds/count*rng.uniform(.77,1))
        f=freq*rng.uniform(.82,1.17)
        a=2*np.pi*f*x
        env=np.minimum(1,x*800)*np.exp(-x*decay)
        if name in ('Chink','Smash','Strike'):v=np.sin(a)+.55*np.sin(a*1.81)+n*np.exp(-x*110)
        elif name in ('Breath','Gasp','Chuckle'):
            v=soft+.12*n+(.14 if name=='Breath' else .86)*np.sin(a*(1-.14*x))
            env*=np.minimum(x*decay,1)
        elif name=='Burn':v=soft+.28*n*np.exp(-x*32)
        else:v=soft*.65+np.sin(a*(1-.11*x)+.5*np.sin(61*x))+.25*n
        y+=env*v
    if name=='Carrier':y=np.sin(t*628.318)+.19*n+.4*np.sin(t*1256.636)
    y*=np.minimum(1,(seconds-t)*24)
    with wave.open(str(out/(name+'.wav')),'wb') as w:
        w.setparams((1,2,48000,0,'NONE',''))
        w.writeframes((y*21000/np.max(abs(y))).astype('<i2').tobytes())
