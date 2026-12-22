"""Preserve engine stills, measured samples and a timestamped live game mix."""
from pathlib import Path
import re,wave,sys,subprocess,array
from PIL import Image
root=Path(__file__).resolve().parents[2]
work=root/'Saved/Phase2H'
out=root/'Docs/Production/Phase2H-Evidence'
stage=root/'Saved/Phase2F/LineStage/Windows/Main01/Saved'
shots=stage/'Phase2H/Shots'
out.mkdir(exist_ok=True,parents=True)
def read(name):
    log=(work/(name+'.log')).read_text(encoding='utf8',errors='replace')
    assert ('HOME_AUTHORED' if name=='Author' else 'DEADAIR END errors=0') in log,name
    assert not re.search('DEADAIR FAIL|Fatal error:|Failed to load /Game/|Failed to compile Material|LogLinker: Error:',log),name
    lines=[]
    for line in log.splitlines():
        line=line.split('LogTemp: Display: ')[-1].split('LogPython: ')[-1]
        if line.startswith(('DEADAIR ','HOME DETAIL','HOME ROUTE','HOME_AUTHORED','CAST ','EVENING preset','IRAVU ','OSAI ','COST ','LINE ','WAKE ','FINAL ')) and 'frame=' not in line:
            lines.append(line.rstrip())
    (out/(name+'.txt')).write_text('\n'.join(lines)+'\n')
    frames=re.findall(r'OSAI frame=(\d+) t=([\d.]+)',log)
    if frames:
        (out/(name+'-times.csv')).write_text('frame,seconds\n'+''.join(f'{i},{s}\n' for i,s in frames))
    slow=re.findall(r'IRAVU slow stage=\d+ ms=([\d.]+) gcAge=([\d.]+) loading=(\d)',log)
    import csv
    sample=work/(name+'-gpu.csv')
    gpu=[]
    if sample.exists():
        with sample.open() as f:
            gpu=[int(r[2]) for r in list(csv.reader(f))[1:] if len(r)==4 and r[2].strip().isdigit()]
    stalls=[x for x in log.splitlines() if 'underrun' in x.lower() and 'LogAudio' in x and len(x)<512]
    print(name,log.count('DEADAIR PASS'),'slow',len(slow),'gc',sum(float(x[1])<.05 for x in slow),'streaming',sum(int(x[2]) for x in slow),'audio',len(stalls),'vram',max(gpu or [0]))
    with (out/(name+'.txt')).open('a') as f:
        for row in log.splitlines():
            if 'LogAudioMixer:' in row and ('buffers to queue' in row or 'Callback Buffer Frame Size To Use' in row):
                f.write(row.strip()+'\n')
        f.write(f'PASS lines {log.count("DEADAIR PASS")}   samples over 33 ms {len(slow)}   GC within 50 ms {sum(float(x[1])<.05 for x in slow)}   loading {sum(int(x[2]) for x in slow)}   audio underrun lines {len(stalls)}   system VRAM peak MiB {max(gpu or ["unsampled"])}\n')
        for row in stalls:f.write(row+'\n')
    return log
def film(full=False):
    log=read('FullWalk' if full else 'StandaloneTake')
    base=work/'Film/Saved' if full else stage
    label='FullStory' if full else 'Standalone'
    frames=re.findall(r'OSAI frame=(\d+) t=([\d.]+)',log)
    times=[float(t) for _,t in frames]
    assert len(times)>2 and all(a<b for a,b in zip(times,times[1:]))
    assert 'FINAL beat=17 ' in log and times[-1]>(515 if full else 53)
    print('sample Hz',(len(times)-1)/times[-1],'max gap',max(b-a for a,b in zip(times,times[1:])))
    wav=base/'BouncedWavFiles'/('FullAir.wav' if full else 'FinalAir.wav')
    with wave.open(str(wav)) as f:
        duration=f.getnframes()/f.getframerate()
        peak=max(max(map(abs,array.array('h',f.readframes(48000)))) for _ in range((f.getnframes()+47999)//48000))
        print('frames',len(times),'stereo peak',peak,'mix',duration,'wall',times[-1])
        assert f.getnchannels()==2 and peak>100 and abs(duration-times[-1])<1
    video=out/(label+('.mp4' if full else 'Ending.mp4'))
    args=['ffmpeg','-y','-v','error','-f','rawvideo','-framerate','24','-pix_fmt','bgra','-s','640x360','-i','-','-i',str(wav),'-c:a','aac','-b:a','192k','-c:v','libx264','-threads','5','-preset','veryfast','-crf','18','-pix_fmt','yuv420p','-movflags','+faststart',str(video)]
    with subprocess.Popen(args,stdin=subprocess.PIPE) as p:
        i=0
        for n in range(round(duration*24)):
            while i+1<len(times) and times[i+1]<=n/24:i+=1
            frame=(base/'Phase2H/Shots'/(('Full' if full else 'View')+f'{i:04d}.bgra')).read_bytes()
            assert len(frame)==640*360*4
            p.stdin.write(frame)
        p.stdin.close()
        assert p.wait()==0
    subprocess.run(['ffmpeg','-v','error','-xerror','-i',str(video),'-f','null','-'],check=True)
    (out/(label+'Capture.txt')).write_text(f'{len(times)} viewport samples, {times[-1]:.3f} s to last request, {duration:.3f} s stereo, peak {peak}/32768, decode passed, {(len(times)-1)/times[-1]:.2f} samples/s, largest gap {max(b-a for a,b in zip(times,times[1:])):.3f} s, 24 fps output\n')
def gallery(names,save):
    sheet=Image.new('RGB',(960,270*((len(names)+1)//2)))
    for i,k in enumerate(names):
        with Image.open(shots/(k+'.png')) as im:
            sheet.paste(im.resize((480,270)),(480*(i%2),270*(i//2)))
            if save:im.convert('RGB').save(out/(k+'.jpg'),quality=95)
    sheet.save(work/'review.jpg',quality=93)
if __name__=='__main__':
    if sys.argv[1]=='film':film('full' in sys.argv)
    elif sys.argv[1]=='gallery':gallery(sys.argv[2:],False)
    elif sys.argv[1]=='save':gallery(sorted(p.stem for p in shots.glob('[0-9]*.png')),True)
    else:
        for k in sys.argv[1:]:read(k)
