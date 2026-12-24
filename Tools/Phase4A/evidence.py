"""Extract attributable stills, review logs and timing from the standalone suites."""
from pathlib import Path
import re, statistics, csv, sys, shutil, html, hashlib
from PIL import Image
root=Path(__file__).resolve().parents[2]
work=root/'Saved/Phase4A'
out=root/'Docs/Production/Phase4A-Evidence'
out.mkdir(exist_ok=True,parents=True)
def read(folder,name='run',*,export=True):
    raw=(work/folder/(name+'.log')).read_text(encoding='utf8',errors='replace')
    assert 'DEADAIR END errors=0' in raw and not re.search(r'DEADAIR FAIL|Fatal error|Failed to load /Game/|Failed to compile Material|LogLinker: Error:',raw),folder
    if not export:return raw
    lines=[l.split('LogTemp: Display: ')[-1].rstrip() for l in raw.splitlines() if 'LogTemp: Display: ' in l and 'frame=' not in l and 'SAMPLE ' not in l]
    lines=[l for l in lines if l.startswith(('IRAVU ','FINAL ','DEADAIR ','SIGNAL ','CAMERA ','EVENING preset','LOOK ','COST ','LINE ','WAKE ','OSAI '))]
    label=folder.replace('/','-')+('' if name=='run' else ('-' if folder else '')+name)
    target=out/(label+'.txt')
    target.write_text('\n'.join(lines)+'\n',encoding='utf8')
    print(label,raw.count('DEADAIR PASS'),'checks')
    return raw
def film():
    # Keep the existing viewport, mix, timestamp resampling and decode checks.
    import importlib.util
    spec=importlib.util.spec_from_file_location('ending',root/'Tools/Phase2H/evidence.py')
    ending=importlib.util.module_from_spec(spec)
    spec.loader.exec_module(ending)
    ending.out=out
    ending.stage=work/'After/Take/Saved'
    ending.work=work/'After/Take'
    shutil.copyfile(ending.work/'run.log',ending.work/'StandaloneTake.log')
    ending.film()
def measurements(suite,cases):
    raw=read('After/'+suite)
    samples=re.findall(r'SAMPLE pass=(\d+) case=(\d+) ms=([\d.]+) game=([\d.]+) render=([\d.]+) gpu=([\d.]+)',raw)
    with (out/(suite+'-samples.csv')).open('w',newline='') as f:
        c=csv.writer(f)
        c.writerow(['pass','case','ms','game','render','gpu'])
        c.writerows(samples)
    for i,label in enumerate(cases):
        rows=[list(map(float,row[2:])) for row in samples if int(row[1])==i]
        assert len(rows)==360,(i,len(rows))
        averages=[round(statistics.mean(col),4) for col in zip(*rows)]
        print(label,*averages)
        yield [suite,i,label,*averages]
def perf():
    with (out/'Means.csv').open('w',newline='') as f:
        c=csv.writer(f)
        c.writerow(['suite','case','description','wall_ms','game_ms','render_ms','gpu_ms'])
        c.writerows(measurements('Costs',['No picture material','Full','No jitter','No drift','No interference','No screen warp','No fringe','No dither','Base wear','No living glass']))
        for beat in (302,206):
            c.writerows(measurements(f'LightCosts{beat}',['Full','No light shadows','Light off']))
def profile():
    folder='After-Profile/Costs'
    read(folder)
    # Unreal's boot trace can combine many startup events into one CSV field.
    csv.field_size_limit(16*1024*1024)
    files=list((work/folder/'Saved').rglob('*.csv'))
    path=max(files,key=lambda path:path.stat().st_mtime)
    with path.open(encoding='utf-8-sig',errors='replace',newline='') as f:
        data=csv.DictReader(f)
        keys=[k for k in data.fieldnames if 'postprocess' in k.lower().replace(' ','')]
        print('Post-processing counters',keys)
        assert keys
        rows=[]
        for i,row in enumerate(data):
            # UE repeats its header after 4,700 frames. The final 240-update
            # pass has 140 captured rows. Use the same interior slice in all.
            if i>=4700:break
            phase,frame=divmod(i,240)
            if not 80<=frame<130:continue
            values=[float(row[k]) for k in keys]
            rows.append([i,phase,min(phase,19-phase),*values])
    assert len(rows)==1000
    with (out/'PostProcessing.csv').open('w',newline='') as f:
        c=csv.writer(f)
        c.writerow(['csv_index','pass','case',*keys])
        c.writerows(rows)
    for case in range(10):
        samples=[s[3:] for s in rows if s[2]==case]
        print(case,*[round(statistics.mean(col),5) for col in zip(*samples)])
def walk():
    raw=read('After/Walk')
    assert re.findall(r'SIGNAL stage=(\d+)',raw)==list('0123450')
    assert 'DEADAIR PASS main menu returned' in raw
    samples=work/'After/Walk/gpu.csv'
    with samples.open() as f:
        rows=[r for r in list(csv.reader(f))[1:] if len(r)==4 and r[2].strip().isdigit()]
    assert rows
    shutil.copyfile(samples,out/'Walk-GPU.csv')
    stages=re.findall(r'COST stage=(\d+) n=(\d+) gameMs=([.\d]+) renderMs=([.\d]+) gpuMs=([.\d]+)',raw)
    count=sum(int(s[1]) for s in stages)
    costs=[sum(float(s[i])*int(s[1]) for s in stages)/count for i in (2,3,4)]
    lines=[f'Peak system VRAM {max(int(r[2]) for r in rows)} MiB over {len(rows)} polls',
           f'Closed stage samples {count}, weighted mean game, render, GPU ms '+', '.join(f'{v:.3f}' for v in costs)]
    log=raw.splitlines()
    slow=[(i,float(m[1])) for i,l in enumerate(log) if (m:=re.search(r'IRAVU slow stage=\d+ ms=([\d.]+)',l))]
    lines.append(f'{len(slow)} over 33 ms, {sum(ms>100 for _,ms in slow)} over 100 ms')
    for i,ms in slow:
        if ms>100:
            lines.extend(l for l in log[i-12:i+13] if re.search(r'COST hitch|IRAVU slow|PSO|LogShader|WAKE beat|FINAL beat|LogStreaming: Display: Flush',l))
    lines+=['Audio underrun messages '+str(sum('underrun' in l.lower() and 'LogAudio' in l for l in log))]
    (out/'Hitches.txt').write_text('\n'.join(lines)+'\n',encoding='utf8')
    print(*lines[:3],sep='\n')
def audit():
    rows=[]
    for name in ('LegacyCast','LegacyIravu','LegacyOsai','LegacyLine'):
        read('',name)
    for id in [*range(201,218),90,5,6,7,91,14,*range(100,119),None]:
        key='Recover' if id is None else f'Recall{id}'
        raw=read('After/Walk',key,export=False)
        stage=re.search(r'SIGNAL stage=(\d+) intensity=([.\d]+)',raw)
        expected=5 if id is None or id>200 else 4 if id>=104 else 0 if id==90 else 3
        assert stage and int(stage[1])==expected,(key,stage)
        checks=re.findall(r'DEADAIR PASS (.+)',raw)
        assert checks
        rows.append([key,*stage.groups(),len(checks),' | '.join(checks)])
    with (out/'Recovery.csv').open('w',newline='',encoding='utf8') as f:
        c=csv.writer(f)
        c.writerow(['load','stage','intensity','checks','passed'])
        c.writerows(rows)
    print('Recall checks',sum(r[3] for r in rows[:-1]),'completed',rows[-1][3])
    dependencies=work/'Dependencies.txt'
    assert 'missing 0' in dependencies.read_text().splitlines()[0]
    shutil.copyfile(dependencies,out/dependencies.name)
    waits=[]
    for folder in ['Walk','Take','Costs','LightCosts302','LightCosts206','Gallery','Test','Wake','Study','Probe','Presets','Resolution']:
        raw=read('After/'+folder,export=False)
        waits+=[folder+' '+line for line in raw.splitlines() if 'Waited for PSO creation' in line]
    (out/'PipelineWaits.txt').write_text('\n'.join(waits)+'\n')
    # Camera screenshots perform a synchronous readback. Keep their stalls
    # visible in the audit and separate from real-time gameplay timing.
    test=read('After/Test',export=False).splitlines()
    with (out/'ScreenshotIntervals.csv').open('w',newline='') as f:
        c=csv.writer(f)
        c.writerow(['utc','interval_ms','prior_camera_within_12_log_lines','async_loading','gc_age_s'])
        for i,line in enumerate(test):
            m=re.search(r'IRAVU slow stage=\d+ ms=([.\d]+) gcAge=([.\d]+) loading=(\d)',line)
            if m and float(m[1])>100:
                shots=re.findall(r'Display: CAMERA (\S+)', '\n'.join(test[max(i-12,0):i]))
                c.writerow([line[1:24],m[1],shots[-1] if shots else '',m[3],m[2]])
    builds=[root/'Saved/Phase2F/LineStage/Windows/Main01/Binaries/Win64/FinalAir.exe',
            work/'Stage/Windows/Main01/Binaries/Win64/Main01.exe',root/'Binaries/Win64/Main01.exe']
    hashes=[]
    for build in builds:
        with build.open('rb') as f: hashes.append(hashlib.file_digest(f,'sha256').hexdigest())
    assert hashes[1]==hashes[2]
    assert 'BUILD SUCCESSFUL' in (work/'Package.log').read_text(encoding='utf8',errors='replace')
    with (out/'Builds.txt').open('w') as f:
        for p,h in zip(builds,hashes):f.write(f'{h}  {p.relative_to(root).as_posix()}\n')
        f.write('Walk executable '+(work/'After/Walk/sha256.txt').read_text().strip()+'\n')
    with (out/'SHA256.txt').open('w',newline='\n') as f:
        for p in sorted(out.iterdir()):
            if p.is_file() and p.name!='SHA256.txt':
                if p.suffix in ('.txt','.html','.csv'):
                    p.write_text(p.read_text(encoding='utf8'),encoding='utf8',newline='\n')
                with p.open('rb') as data:
                    f.write(hashlib.file_digest(data,'sha256').hexdigest()+'  '+p.name+'\n')
    for link in re.findall(r'(?:src|href|poster)="([^"#]+)"',(out/'index.html').read_text(encoding='utf8')):
        assert (out/link).is_file(),link
def gallery():
    groups=[('Gallery','Living Kitchen Bedroom Hall Window Entry Table Paper Portrait TV'),
            ('Test','01-entry 02-arrival 03-weather 06-kitchen Dinner Fifty Board Flight Fire Relief Blackout Lighter Dance Warning Photo Slide Phone Panel Flower Power'),
            ('Wake','02-Prediction 05-Float 07-Turn 12-Rush 14-Struggle'),
            ('Probe','22-Arun 26-Threshold 28-Silence 30-Figure 35-Street 38-Balcony'),
            ('Study','Window Visitor Approach')]
    page=['''<!doctype html><html lang="en"><meta charset="utf-8"><meta name="viewport" content="width=device-width">
<title>DEAD AIR / Picture review</title>
<style>body{margin:4vw;background:#101514;color:#eae1cf;font:16px/1.5 system-ui}main{max-width:1550px;margin:auto}h1{font:600 3em Georgia;letter-spacing:.04em;margin-bottom:.2em}h2,a{color:#edb875}p{max-width:75ch}section{display:flex;gap:10px}figure{flex:1;margin:0}img,video{width:100%;display:block}video{max-width:800px}small,figcaption{color:#a4c6bc}summary{cursor:pointer}h3{margin:2em 0 .4em}@media(max-width:780px){section{display:block}}</style>
<style>section>figure{min-width:0}img{background:#060908;object-fit:contain}a:focus-visible{outline:3px solid white}h2{margin-top:2.5em;border-top:1px solid #456059;padding-top:1em}html{scroll-padding-top:1em}figcaption{padding:.4em 0}nav{display:flex;flex-wrap:wrap;gap:1em}footer{margin:2em 0}</style>
<main id="top"><small>CHENNAI &nbsp; / &nbsp; WINDOWS DEVELOPMENT &nbsp; / &nbsp; 04 A</small><h1>DEAD AIR</h1>
<p>Open any image for its full packaged viewport capture. The ten room pairs use identical poses. Other story pairs use the same scripted beats and timed inputs. Actors, particles and movement can differ. The old game logged room poses only.</p>
<a href="#scenes">Scenes</a> &nbsp; <a href="#live">Restored scenes</a> &nbsp; <a href="#presets">Presets</a> &nbsp; <a href="#resolution">Resolution</a> &nbsp; <a href="Cameras.txt">Camera log</a> &nbsp; <a href="#settings">Settings</a>
<h2>Last transmission</h2><p>Ending spoilers, lightning and sudden movement. The recording begins at Arun’s question and uses normal motion.</p><video controls preload="none" poster="After-Probe-26-Threshold.png" src="StandaloneEnding.mp4"></video><p><a href="StandaloneCapture.txt">Measured capture rate and gaps</a> · <a href="StandaloneEnding.mp4">Open recording</a></p>
<h2 id="scenes">Clean Retro in 2H and Distorted PSX in 4A</h2>
<p>Paired story tests turn on reduced flashes and motion from the board through the balcony. The optional encounter tests force the events and show debug text. For full effects see <a href="#live">restored scenes</a> and the ending recording.</p>''']
    cameras=['LOOK is the pawn pose. CAMERA is the camera at screenshot request. Units are cm and degrees.',
             'Night, line, wake and ending use ENight, ELineBeat, EWake and EFinalBeat in Source/Main01/Home.h.',
             '2H reports LOOK for fixed room pairs only. The paired route follows the same QA inputs at a fixed 30 Hz.',
             'Outage and flame are story flags. They do not measure luminance or transient light intensity.']
    def group(title,items):
        page.append('<h3>'+html.escape(title)+'</h3><section>')
        for folder,key,caption in items:
            paths=list((work/folder).glob('Saved/Phase*/Shots/'+key+'.png'))
            assert len(paths)==1,(folder,key)
            with Image.open(paths[0]) as im:
                assert im.size==((1280,800) if '1280-800' in folder else (1920,1080))
                im.verify()
            dest=folder.replace('/','-')+'-'+key+'.png'
            shutil.copyfile(paths[0],out/dest)
            page.append(f'<figure><a href="{dest}"><img loading="lazy" src="{dest}" alt="{title} {caption}"></a><figcaption>{caption}</figcaption></figure>')
        page.append('</section>')
    looks=[]
    headings={'Gallery':'Apartment','Test':'First evening and investigation','Wake':'Television and possession','Probe':'False escape and aftermath','Study':'Optional encounters'}
    for mode,names in groups:
        page.append(f'<nav><a href="#{mode}">{headings[mode]}</a></nav>')
    for mode,names in groups:
        page.append(f'<h2 id="{mode}">{headings[mode]}</h2><a href="#scenes">Scene index</a>')
        for version in ('Before','After'):
            raw=read(version+'/'+mode)
            if mode=='Gallery': looks.append(re.findall(r'Display: (LOOK .+)',raw))
            cameras.extend(version+' '+mode+' '+l.split('LogTemp: Display: ')[1] for l in raw.splitlines() if re.search('LogTemp: Display: (CAMERA |LOOK |EVENING preset=)',l))
        for key in names.split():
            group(key,[(v+'/'+mode,key,v) for v in ('Before','After')])
    assert len(looks[0])==10 and looks[0]==looks[1]
    page.append('<h2 id="live">Restored scenes with normal motion</h2><p>Each row uses one save from the measured walk. The game advances a fixed number of frames from that save. Compare the same instant across the three presets.</p>')
    for beat,title in [(300,'Questions'),(303,'Storm'),(301,'Blackout'),(302,'Lighter'),(10,'Flower'),(105,'Bedroom doorway during the rise'),(206,'Doorway'),(209,'Encounter')]:
        items=[]
        poses=[]
        for i,preset in enumerate(['Clean Retro','Distorted PSX','Nightmare']):
            folder=f'After-{i}/Inspect'
            key=f'Beat{beat}'
            raw=read(folder,key,export=False)
            line=re.search(r'Display: (CAMERA '+key+r' .+)',raw)[1]
            assert f'preset={i} reduced=0' in line
            poses.append(line.split(' preset=')[0])
            cameras.append(folder+' '+line)
            items.append((folder,key,preset))
        assert len(set(poses))==1,poses
        group(title,items)
    page.append('<h2 id="presets">Same three sightlines</h2>')
    for version,names in [('Before',['Clean Retro','Classic PSX','Distorted Horror']),('After',['Clean Retro','Distorted PSX','Nightmare'])]:
        presetlog=read(version+'/Presets')
        cameras.extend(version+' Presets '+l for l in re.findall(r'Display: (CAMERA .+)',presetlog))
        for index,k in enumerate(('Living room','Newspaper','Receiver')):
            group(version+' / '+k,[(version+'/Presets',f'Preset{i}-{index}',n) for i,n in enumerate(names)])
    page.append('<h2 id="resolution">Point sampling at four grid sizes</h2>')
    resolution=read('After/Resolution')
    cameras.extend('After Resolution '+l for l in re.findall(r'Display: (CAMERA .+)',resolution))
    (out/'Cameras.txt').write_text('\n'.join(cameras)+'\n')
    for index,k in enumerate(('Living room','Newspaper')):
        for pair in ((180,270),(360,540)):
            group(k,[('After/Resolution',f'Lines{n}-{index}',f'{n*16//9} × {n}') for n in pair])
    page.append('<h2 id="settings">Canvas and aspect ratio</h2>')
    read('After-1280-800/Gallery')
    group('Picture controls',[('After/Gallery','Settings','1920 × 1080'),('After-1280-800/Gallery','Settings','1280 × 800')])
    page.append('<footer><nav><a href="#top">Back to top</a><a href="After-Walk.txt">Story checks</a><a href="Recovery.csv">Recovery</a><a href="Means.csv">Effect timings</a><a href="SHA256.txt">Checksums</a></nav></footer>')
    (out/'index.html').write_text('\n'.join(page)+'</main></html>',encoding='utf8')
if __name__=='__main__':
    for arg in sys.argv[1:]:
        if arg=='gallery':gallery()
        elif arg=='perf':perf()
        elif arg=='profile':profile()
        elif arg=='film':film()
        elif arg=='walk':walk()
        elif arg=='audit':audit()
        else:read(arg)
