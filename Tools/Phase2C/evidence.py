"""Read genuine viewport frames and event times. Exclude paths and machine details from public evidence."""
from pathlib import Path
from PIL import Image
import array,csv,re,sys,subprocess,wave
root=Path(__file__).resolve().parents[2]
work=root/'Saved/Phase2C'
out=root/'Docs/Production/Phase2C-Evidence'
shots=work/'Shots'
out.mkdir(exist_ok=True,parents=True)
def read(name):
    log=(work/(name+'.log')).read_text(encoding='utf8',errors='replace')
    assert ('HOME_AUTHORED' if name=='Author' else 'DEADAIR END errors=0') in log,name
    assert not re.search('DEADAIR FAIL|Fatal error:|Failed to load /Game/|Failed to compile Material|LogLinker: Error:',log),name
    lines=[]
    for line in log.splitlines():
        line=line.split('LogTemp: Display: ')[-1].split('LogPython: ')[-1]
        if line.startswith(('DEADAIR ','HOME DETAIL','HOME ROUTE','HOME SLOW','HOME_AUTHORED','CAST ','EVENING preset')):
            lines.append(line)
    if name in ('Route','Bare','Test','Marina','Mixed'):
        rows=list(csv.reader((work/(name+'-gpu.csv')).read_text().splitlines()))[1:]
        lines.append('Peak machine GPU MiB '+str(max(int(r[2]) for r in rows)))
    (out/(name+'.txt')).write_text('\n'.join(lines)+'\n')
    print(name,log.count('DEADAIR PASS'),lines[-4:])
    return log

def film(lab):
    log=read('Lab' if lab else 'Record')
    title='Rehearsal' if lab else 'Opening'
    args=['ffmpeg','-y','-v','error','-f','rawvideo','-s','1920x1080','-pix_fmt','rgb24' if lab else 'bgra','-framerate','24','-i','-']
    if lab:
        frames=re.findall(r'CAST still=(Lab\d+) time=([\d.]+)',log)
        times=[float(t)-float(frames[0][1]) for k,t in frames]
        duration=times[-1]+.1
    else:
        times=[float(x) for x in re.findall(r'HOME FRAME ([\d.]+)',log)]
        wav=root/'Saved/BouncedWavFiles/Kootam.wav'
        with wave.open(str(wav)) as f:
            duration=f.getnframes()/f.getframerate()
            peak=max(map(abs,array.array('h',f.readframes(f.getnframes()))))
            print('stereo peak',peak,'mix',duration,'wall',times[-1])
            assert f.getnchannels()==2 and 100<peak<32767 and abs(duration-times[-1])<.85
        args+=['-i',str(wav),'-c:a','aac','-b:a','192k']
    print('frames',len(times),'duration',duration)
    video=out/(title+'.mp4')
    with subprocess.Popen(args+['-c:v','libx264','-threads','4','-preset','veryfast','-crf','18','-pix_fmt','yuv420p','-movflags','+faststart',str(video)],stdin=subprocess.PIPE) as p:
        i=0
        last=-1
        for n in range(round(duration*24)):
            while i+1<len(times) and times[i+1]<=n/24:i+=1
            if i!=last:
                frame=Image.open(shots/(frames[i][0]+'.png')).convert('RGB').tobytes() if lab else (shots/f'home{i:04}.bgra').read_bytes()
                assert len(frame)==1920*1080*(3 if lab else 4)
                last=i
            p.stdin.write(frame)
        p.stdin.close()
        assert p.wait()==0
    subprocess.run(['ffmpeg','-v','error','-xerror','-y','-i',str(video),'-vf',f'fps=12/{duration},scale=384:216,tile=3x4','-frames:v','1',str(work/(title+'.jpg'))],check=True)
    subprocess.run(['ffmpeg','-v','error','-xerror','-i',str(video),'-f','null','-'],check=True)
def review():
    names=sys.argv[2:]
    sheet=Image.new('RGB',(1120,315*((len(names)+1)//2)))
    for i,k in enumerate(names):
        sheet.paste(Image.open(shots/(k+'.png')).resize((560,315)),(560*(i%2),315*(i//2)))
    sheet.save(work/'review.jpg',quality=96)
def archive():
    for name in ('Author','Packaged','Lineup','Lab','Test','Resume','Route','Bare','Record'):read(name)
    if (work/'Mixed.log').exists():read('Mixed')
    if (work/'CastPackaged.log').exists():read('CastPackaged')
    def logtext(name):
        return (work/(name+'.log')).read_text(encoding='utf8',errors='replace')
    observations=[]
    for file in sorted(work.glob('Marina*.log')):
        log=file.read_text(encoding='utf8',errors='replace')
        for line in log.splitlines():
            if line.startswith('Ran out of memory allocating ') or 'with error E_OUTOFMEMORY' in line:
                observations.append('Marina startup failure '+line.strip())
    runs=['Record','Route','Bare']
    if (work/'Marina.log').exists() and 'DEADAIR END errors=0' in logtext('Marina'):
        read('Marina')
        runs.append('Marina')
    for name in runs:
        log=logtext(name)
        waits=re.findall(r'Waited for PSO creation for ([.0-9]+)ms',log)
        stalls=re.findall(r'HOME SLOW step=(\d+) ms=([.0-9]+) gpuMs=([.0-9]+) gcAge=([.0-9]+) loading=(\d) gameMs=([.0-9]+) renderMs=([.0-9]+) rhiMs=([.0-9]+)',log)
        observations.append(f'{name} PSO wait notices {len(waits)} max reported ms {max(map(float,waits),default=0)}')
        if name=='Record':
            observations.extend('Record frame time '+t for t in re.findall(r'HOME FRAME ([\d.]+)',log)[:3])
        if stalls:
            slow=max(stalls,key=lambda row:float(row[1]))
            observations.append(f'{name} frames above 33.33 ms {len(stalls)} render counter over 30 ms {sum(float(r[6])>30 for r in stalls)} loading samples {sum(int(r[4]) for r in stalls)} minimum GC age {min(float(r[3]) for r in stalls)}')
            observations.append(f'{name} longest step {slow[0]} frame {slow[1]} GPU {slow[2]} game {slow[5]} render {slow[6]} RHI {slow[7]} ms')
    if (work/'power.txt').exists():
        power=(work/'power.txt').read_bytes()
        encoding='utf-16' if power.startswith(b'\xff\xfe') else 'utf-8-sig'
        observations.extend(l for l in power.decode(encoding).splitlines() if re.fullmatch(r'[A-Za-z0-9 ]+',l))
    (out/'Profiling.txt').write_text('\n'.join(observations)+'\n')
    for p in shots.glob('*.png'):
        if p.stem.startswith('Lab'):continue
        im=Image.open(p)
        assert im.size==(1920,1080)
        im.convert('RGB').save(out/(p.stem+'.jpg'),quality=96,subsampling=0)
    for logname in ('UAT','CastUAT'):
        if not (work/(logname+'.log')).exists():continue
        lines=logtext(logname).splitlines()
        markers=('LogCook: Display: FULL COOK:', 'LogCook: Display: INCREMENTAL COOK:',
                 'BuildCookRun time:', 'BUILD SUCCESSFUL','AutomationTool exiting with ExitCode=',
                 '********** STAGE COMMAND COMPLETED','********** BUILD COMMAND COMPLETED')
        selected=[l for l in lines if l.startswith(markers) or 'Packages Remain 0 Total' in l or 'cooked package(s) in package store' in l]
        (out/(logname+'.txt')).write_text('\n'.join(selected)+'\n')
if __name__=='__main__':
    if 'review' in sys.argv:review()
    elif 'lab' in sys.argv:film(True)
    elif 'clip' in sys.argv:film(False)
    else:archive()
