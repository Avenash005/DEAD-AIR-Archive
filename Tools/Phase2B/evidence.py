"""Keep only sanitized gameplay evidence. Run after the two galleries, tests and capture."""
from pathlib import Path
from PIL import Image
import re,json,csv,sys,subprocess,wave,array,shutil
root=Path(__file__).resolve().parents[2]
src=root/'Saved/Phase2B'
shots=src/'Shots'
out=root/'Docs/Production/Phase2B-Evidence'
out.mkdir(parents=True,exist_ok=True)
def logs(name,folder=src):
    log=(folder/(name+'.log')).read_text(encoding='utf8',errors='replace')
    assert not re.search('Fatal error:|DEADAIR FAIL|Failed to load /Game/|LogLinker: Error:|Failed to compile Material',log),name
    assert ('HOME_AUTHORED' if name=='Author' else 'DEADAIR END errors=0') in log,name
    labels=('DEADAIR ','HOME ROUTE','HOME DETAIL','HOME SLOW','EVENING preset','LOOK ','HOME_AUTHORED')
    rows=[]
    for line in log.splitlines():
        line=line.split('LogTemp: Display: ')[-1].split('LogPython: ')[-1]
        if line.startswith(labels):rows.append(line)
    if name=='Route':
        samples=list(csv.reader((folder/'Route-gpu.csv').read_text().splitlines()))[1:]
        rows.append('Peak machine GPU MiB '+str(max(int(r[2]) for r in samples)))
    prefix='Before-' if folder!=src else ''
    (out/(prefix+name+'.txt')).write_text('\n'.join(rows)+'\n')
    print(prefix+name,log.count('DEADAIR PASS'),rows[-3:])
    return log
def archive():
    for name in ('Author','Test','Resume','Gallery','Presets','Profiles','Route'):logs(name)
    for name in ('Gallery','Route'):logs(name,src/'Base')
    def poses(p):return [line for line in (out/p).read_text().splitlines() if line.startswith('LOOK ')]
    before=poses('Before-Gallery.txt')
    assert len(before)==10 and before==poses('Gallery.txt')
    for line in before:
        key=line.split()[1]
        pair=Image.new('RGB',(2560,720))
        for j,folder in enumerate((src/'Base',shots)):
            im=Image.open(folder/(key+'.png'))
            assert im.size==(1920,1080)
            pair.paste(im.resize((1280,720)),(j*1280,0))
        pair.save(out/('Compare-'+key+'.jpg'),quality=96,subsampling=0)
    for p in shots.glob('*.png'):
        if p.name[0].isdigit() or p.stem.startswith('Preset') or p.stem in ('Ordinary','Failure','Lighter','Restored','Blackout','Escape','Window','Paper','TV','Portrait'):
            Image.open(p).convert('RGB').save(out/(p.stem+'.jpg'),quality=96,subsampling=0)
def encode():
    log=logs('Record')
    times=[float(t) for t in re.findall(r'HOME FRAME ([\d.]+)',log)]
    wav=root/'Saved/BouncedWavFiles/Marina.wav'
    with wave.open(str(wav)) as f:
        duration=f.getnframes()/f.getframerate()
        peak=max(map(abs,array.array('h',f.readframes(f.getnframes()))))
        print('frames, wall, mix, peak',len(times),times[-1],duration,peak)
        assert f.getnchannels()==2 and abs(duration-times[-1])<.8 and 100<peak<32767
    video=out/'Marina.mp4'
    with subprocess.Popen(['ffmpeg','-v','error','-y','-f','rawvideo','-pix_fmt','bgra','-s','1920x1080',
        '-framerate','24','-i','-','-i',str(wav),'-c:v','libx264','-preset','veryfast','-crf','18',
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
if __name__=='__main__':
    if 'clip' in sys.argv:encode()
    else:archive()
