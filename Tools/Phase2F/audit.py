"""Check Phase 2F test output, source integrity and capture timing. Run after packaging and QA."""
from evidence import root, work, out, read, film
from pathlib import Path
import re, json, wave, hashlib, sys
def load(file):
    data=Path(file).read_bytes()
    return data.decode('utf-16' if data.startswith((b'\xff\xfe',b'\xfe\xff')) else 'utf8',errors='replace')
def require(ok,label):
    if not ok:raise ValueError(label)
    notes.append(label)
def metrics(label,text):
    samples=re.findall(r'COST stage=(\d+) n=(\d+) gameMs=([\d.]+) renderMs=([\d.]+) gpuMs=([\d.]+) peakGpu=([\d.]+) rigid=(\d+)',text)
    spikes=re.findall(r'COST hitch stage=(\d+) gameMs=([\d.]+) renderMs=([\d.]+) gpuMs=([\d.]+).*?\n[^\n]*?IRAVU slow stage=\d+ ms=([\d.]+) gcAge=([\d.]+) loading=(\d)',text)
    notes.append(f'{label}   paired hitches {len(spikes)}   graphics PSO misses {text.count("PSOPrecacheState: Missed")}')
    for stage,gt,rt,gpu,ms,gc,loading in sorted(spikes,key=lambda x:-float(x[4]))[:5]:
        notes.append(f'  stage {stage}  wall {ms} ms  GT {gt}  RT {rt}  GPU {gpu}  GC age {gc} s  async {loading}')
    for name,a,b in [('ritual',2,7),('dance to drag',9,11),('telephone',23,29),('investigation',30,35),('fit',36,36)]:
        rows=[r for r in samples if a<=int(r[0])<=b]
        if not rows:continue
        count=sum(int(r[1]) for r in rows)
        avg=[sum(int(r[1])*float(r[i]) for r in rows)/count for i in (2,3,4)]
        notes.append(f'  {name}  n={count}   weighted GT RT GPU ms  '+'  '.join(f'{x:.3f}' for x in avg))
    notes.append('  '+str(sum('Underrun' in row and 'LogAudio' in row for row in text.splitlines()))+' audio underrun lines')
notes=[]
if __name__=='__main__':
    if 'cost' in sys.argv:
        for f in sys.argv[2:]:metrics(f,load(f))
        print('\n'.join(notes))
        sys.exit(0)
    require('Result: Succeeded' in load(work/'Rebuild.log'),'Editor rebuilt')
    require('checked=314 missing=0 sounds=13' in read('Author'),'Map dependency pass')
    uat=load(work/'LineUAT.log')
    require('BUILD SUCCESSFUL' in uat,'Windows Development stage succeeded')
    cook=load(work/'LocalCook.log') if (work/'LocalCook.log').exists() and 'Remain 0' not in uat else uat
    require('Remain 0' in cook and 'Success - 0 error(s)' in cook,'Cook completed')
    notes.extend(x.strip() for x in cook.splitlines() if 'Remain 0' in x or 'error(s),' in x)
    notes.extend(x.strip() for x in uat.splitlines() if 'BuildCookRun time:' in x)
    game=work/'LineStage/Windows/Main01/Binaries/Win64/Main01.exe'
    notes.append('Main01.exe SHA256 '+hashlib.sha256(game.read_bytes()).hexdigest())
    source={}
    for f in sorted((root/'ArtSource/Phase2F').glob('*')):
        if f.suffix=='.wav':
            with wave.open(str(f)) as mix:
                require((mix.getnchannels(),mix.getsampwidth(),mix.getframerate())==(1,2,48000),f.name+' mono 16-bit 48 kHz')
        source[f.name]=hashlib.sha256(f.read_bytes()).hexdigest()
    (out/'SourceHashes.json').write_text(json.dumps(source,indent=2)+'\n')
    for name in ['Prototype','Cast','Iravu','Osai','Test','Probe','Study','StandaloneStudy','StandaloneWalk','StandaloneRecover','StandaloneTake']+['StandaloneRecall'+str(i) for i in [90,*range(16),91]]:
        log=read(name)
        require('DEADAIR END errors=0' in log and 'DEADAIR FAIL' not in log,f'{name}   {log.count("DEADAIR PASS")} checks passed')
        if name.endswith('Study'):
            require(len(set(re.findall('OSAI replay seed=[0-9]+ (.*)',log)))==3 and 'stare triggers knock' in log,'  seeded repeats and stare')
        if name in ('Test','StandaloneWalk'):
            require(list(map(int,re.findall(r'LINE beat=(\d+)',log)))==list(range(1,16)),'  ordered transitions through power')
            require('ordinary evening showing fifty' in log and 'final story checkpoint' in log,'  setup and final state')
            require('DEADAIR PASS quiet investigation event' in log,'  admitted investigation event')
        if name=='StandaloneWalk':
            require('continuous arrival to dinner' in log and 'continuous traversal through both locks' in log,'  continuous route')
            old=root/'Saved/Phase2E/StandaloneWalk.log'
            if old.exists():metrics('Osai',load(old))
            metrics('Minsaram',log)
    require((out/'StandaloneTelephone.mp4').is_file() and 'decode passed' in (out/'StandaloneCapture.txt').read_text(),'Windows call recording decoded')
    (out/'Audit.txt').write_text('\n'.join(notes)+'\n',encoding='utf8')
    print('\n'.join(notes))
