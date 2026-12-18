"""Local synthesis, no speech or telephone numbers."""
from pathlib import Path
import numpy as np,wave
out=Path(__file__).resolve().parents[2]/'ArtSource/Phase2F'
rng=np.random.default_rng(5038)
for key,sec in dict(PaperFold=.85,Pocket=2.6,Lift=.6,LineTone=2.7,CutLine=.52,LineBed=4,DrawerSlide=1.1,Inlay=.7,SeatSeal=1.6,AirCatch=2.2,ReturnFan=3.2,RadioAir=8,DropRoom=1.4).items():
 t=np.arange(round(sec*48000))/48000
 noise=rng.standard_normal(len(t))
 def lp(n):return np.convolve(noise,np.ones(n)/n,'same')
 def tone(f):return np.sin(t*np.pi*2*f)
 def bump(x,w):return np.exp(-((t-x)/w)**2)
 def knock(x,f):
    p=np.maximum(0,t-x)
    return (np.sin(p*f*6.28)+.45*np.sin(p*f*11.8)+.6*lp(9))*np.exp(-p*31)*(t>x)
 y=lp(7)-lp(50)
 if key=='LineTone': y=.4*tone(417)*bump(1,.57)+.065*y+knock(2.45,240)
 elif key=='CutLine':y=.2*y*(t<.095)+knock(.09,373)+knock(.19,108)
 elif key=='LineBed':y+=.011*tone(200)
 elif key=='PaperFold':y=(noise*.27+y)*(.25*bump(.2,.12)+bump(.53,.08))*(1+.54*tone(21))
 elif key=='Pocket':y=lp(34)*(bump(.36,.29)+bump(1.23,.23)+.6*bump(2,.23))
 elif key=='AirCatch':y=(lp(31)+.04*noise)*(bump(.27,.17)+.7*bump(.91,.27)+.3*bump(1.65,.4))
 elif key=='DrawerSlide':y=knock(.09,113)+.85*lp(36)*bump(.5,.34)+knock(.91,88)
 elif key=='ReturnFan':y=(.14*tone(100)+lp(61))*np.minimum(t/2,1)+knock(.26,88)
 elif key=='RadioAir':
    y=.025*y
    for i,k in enumerate((0,4,7,9,7,4,2,0,2,4,9,7,4,2,0,-5)):
        f=310*2**(k/12)
        y+=(tone(f)+.25*tone(2*f)+.125*tone(3*f))*bump(i*.5+.24,.158)
 elif key=='DropRoom': y=lp(76)*bump(.47,.36)+knock(.21,98)
 else:y=knock(.03,214)+.55*knock(.16,451)+(.7*knock(.87,88) if key=='SeatSeal' else 0)
 y*=np.minimum(1,np.minimum(t,sec-t)*32)
 with wave.open(str(out/(key+'.wav')),'wb') as w:
    w.setparams((1,2,48000,0,'NONE',''))
    w.writeframes((y*14900/max(abs(y))).astype('<i2').tobytes())

