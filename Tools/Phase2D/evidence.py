"""Preserve engine stills, measured samples and a timestamped live game mix."""
from pathlib import Path
import re,wave,sys,subprocess,array
from PIL import Image
root=Path(__file__).resolve().parents[2]
work=root/'Saved/Phase2D'
out=root/'Docs/Production/Phase2D-Evidence'
shots=work/'Shots'
out.mkdir(exist_ok=True,parents=True)
def read(name):
    log=(work/(name+'.log')).read_text(encoding='utf8',errors='replace')
    assert ('HOME_AUTHORED' if name=='Author' else 'DEADAIR END errors=0') in log,name
    assert not re.search('DEADAIR FAIL|Fatal error:|Failed to load /Game/|Failed to compile Material|LogLinker: Error:',log),name
    lines=[]
    for line in log.splitlines():
        line=line.split('LogTemp: Display: ')[-1].split('LogPython: ')[-1]
        if line.startswith(('DEADAIR ','HOME DETAIL','HOME ROUTE','HOME_AUTHORED','CAST ','EVENING preset','IRAVU ')) and 'frame=' not in line:
            lines.append(line)
    (out/(name+'.txt')).write_text('\n'.join(lines)+'\n')
    print(name,log.count('DEADAIR PASS'),lines[-5:])
    return log
def film():
    log=read('Record')
    frames=re.findall(r'IRAVU frame=(take\d+.png) at=([\d.]+)',log)
    times=[float(t) for _,t in frames]
    wav=root/'Saved/BouncedWavFiles/Iravu.wav'
    with wave.open(str(wav)) as f:
        duration=f.getnframes()/f.getframerate()
        peak=max(map(abs,array.array('h',f.readframes(f.getnframes()))))
        print('frames',len(times),'stereo peak',peak,'mix',duration,'wall',times[-1])
        assert f.getnchannels()==2 and peak>100 and abs(duration-times[-1])<1
    video=out/'Ritual.mp4'
    args=['ffmpeg','-y','-v','error','-f','image2pipe','-framerate','24','-c:v','png','-i','-','-i',str(wav),'-c:a','aac','-b:a','192k','-c:v','libx264','-threads','5','-preset','veryfast','-crf','18','-pix_fmt','yuv420p','-movflags','+faststart',str(video)]
    with subprocess.Popen(args,stdin=subprocess.PIPE) as p:
        i=0
        for n in range(round(duration*24)):
            while i+1<len(times) and times[i+1]<=n/24:i+=1
            p.stdin.write((shots/frames[i][0]).read_bytes())
        p.stdin.close()
        assert p.wait()==0
    subprocess.run(['ffmpeg','-v','error','-xerror','-i',str(video),'-f','null','-'],check=True)
    (out/'Take.txt').write_text(f'{len(times)} viewport samples, {times[-1]:.3f} s to last request, {duration:.3f} s stereo, peak {peak}/32768, decode passed\n')
def gallery(names,save):
    sheet=Image.new('RGB',(960,270*((len(names)+1)//2)))
    for i,k in enumerate(names):
        with Image.open(shots/(k+'.png')) as im:
            sheet.paste(im.resize((480,270)),(480*(i%2),270*(i//2)))
            if save:im.convert('RGB').save(out/(k+'.jpg'),quality=95)
    sheet.save(work/'review.jpg',quality=93)
if __name__=='__main__':
    if sys.argv[1]=='film':film()
    elif sys.argv[1]=='gallery':gallery(sys.argv[2:],False)
    elif sys.argv[1]=='save':gallery('Lineup Dinner Board Touch Retreat Flight Fire Arrow Relief Blackout Lighter Dance Drag Aftermath Photo Warning Bedroom Locked'.split(),True)
    else:
        for k in sys.argv[1:]:read(k)
