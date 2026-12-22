"""Inspect the actual stereo mixer recording against the time of each logged transition."""
from evidence import stage,out
import wave,re,math,array
log=(out/'StandaloneTake.txt').read_text()
times={int(i):float(t) for i,t in re.findall(r"FINAL beat=(\d+) time=([\d.]+)",log)}
results=['FinalAir stereo take. Approximate windows relative to the scripted clock.']
with wave.open(str(stage/'BouncedWavFiles/FinalAir.wav')) as wav:
    assert wav.getsampwidth()==2 and wav.getnchannels()==2
    hz=wav.getframerate()
    for name,beat,start,duration in [
        ('ordinary household',1,-3,2),('first dark gap',1,1.15,1),
        ('first ignition',2,-.35,.65),('hinge',5,0,1.6),('impact',8,-.1,.9),
        ('silence',8,1.55,2.15),('second ignition',9,-.4,.63),('air',9,2.49,.74),
        ('window',11,.25,.92),('street',12,3.33,3),('balcony',13,1,2),
        ('static cue',15,-.18,1.1),('title cue',16,-.15,.82),('credits',17,.34,2)]:
        t=times[beat]+start
        wav.setpos(round(t*hz))
        samples=array.array('h',wav.readframes(round(duration*hz)))
        peak=max(map(abs,samples))
        rms=math.sqrt(sum(x*x for x in samples)/len(samples))
        level=f'{20*math.log10(rms/32768):.1f} dBFS' if rms else 'digital zero'
        results.append(f'{t:6.2f} to {t+duration:6.2f} s   {name:20}  peak {peak:5}   RMS {level}')
print(*results,sep=chr(10))
(out/'Mixer.txt').write_text(chr(10).join(results)+chr(10))
