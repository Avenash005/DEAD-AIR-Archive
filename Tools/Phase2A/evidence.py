"""Export only game captures, QA markers and aggregate timing."""
from pathlib import Path
from PIL import Image
import subprocess, sys, re, csv, wave, array
root=Path(__file__).resolve().parents[2]
src=root/'Saved/Phase2A'
shots=src/'Shots'
out=root/'Docs/Production/Evidence'
out.mkdir(exist_ok=True,parents=True)
frames=sorted(shots.glob('*.png'))
if 'preview' in sys.argv:
    sheet=Image.new('RGB',(1200,225*((len(frames)+2)//3)))
    for i,p in enumerate(frames):
        sheet.paste(Image.open(p).resize((400,225)),(i%3*400,i//3*225))
    sheet.save(src/'review.jpg',quality=95)
    sys.exit()
for mode in ('Author','Test','Resume','Route','Record'):
    log=(src/(mode+'.log')).read_text(encoding='utf8',errors='replace')
    assert not re.search('Fatal error:|DEADAIR FAIL|Failed to load /Game/|LogLinker: Error:',log)
    events=[s.split('Display: ')[-1] for s in log.splitlines() if re.search('DEADAIR |HOME_AUTHORED|HOME ROUTE',s)]
    assert 'HOME_AUTHORED' in log if mode=='Author' else 'DEADAIR END errors=0' in log
    if mode=='Route':
        rows=list(csv.reader((src/'Route-gpu.csv').read_text().splitlines()))[1:]
        events.append('Machine peak MiB '+str(max(int(row[2]) for row in rows)))
    print(mode,log.count('DEADAIR PASS'),events[-2:])
    (out/(mode+'.txt')).write_text('\n'.join(events)+'\n')
for p in frames:
    im=Image.open(p)
    assert im.size==(1920,1080)
    im.convert('RGB').save(out/(p.stem+'.jpg'),quality=92)
times=[float(t) for t in re.findall(r'HOME FRAME ([\d.]+)',log)]
wav=root/'Saved/BouncedWavFiles/Home.wav'
with wave.open(str(wav)) as f:
    duration=f.getnframes()/f.getframerate()
    peak=max(map(abs,array.array('h',f.readframes(f.getnframes()))))
    print(len(times),times[-1],duration,peak)
    assert abs(duration-times[-1])<.8 and 100<peak<32767
video=out/'Home.mp4'
with subprocess.Popen(['ffmpeg','-v','error','-y','-f','rawvideo','-pix_fmt','bgra','-s','1920x1080',
        '-framerate','24','-i','-','-i',str(wav),'-c:v','libx264','-preset','veryfast','-crf','19',
        '-pix_fmt','yuv420p','-c:a','aac','-b:a','192k','-movflags','+faststart',str(video)],stdin=subprocess.PIPE) as proc:
    i=0
    for n in range(round(duration*24)):
        while i+1<len(times) and times[i+1]<=n/24:i+=1
        frame=(shots/f'home{i:04}.bgra').read_bytes()
        assert len(frame)==1920*1080*4
        proc.stdin.write(frame)
    proc.stdin.close()
    assert proc.wait()==0
subprocess.run(['ffmpeg','-v','error','-i',str(video),'-vf','fps=1/4,scale=384:216,tile=3x4','-frames:v','1','-y',str(src/'clip.jpg')],check=True)
