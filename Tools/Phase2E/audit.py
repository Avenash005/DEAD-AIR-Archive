"""Validate the Osai release evidence against the actual test output."""
from pathlib import Path
import hashlib,json,re,subprocess,wave
from evidence import root,work,out,read

def contents(name):
    raw=(work/(name+'.log')).read_bytes()
    return raw.decode('utf-16' if raw.startswith((b'\xff\xfe',b'\xfe\xff')) else 'utf8',errors='replace')

def require(ok,message):
    if not ok:raise ValueError(message)
    notes.append(message)

def cost(name):
    text=contents(name)
    spikes=re.findall(r'COST hitch stage=(\d+) gameMs=([\d.]+) renderMs=([\d.]+) gpuMs=([\d.]+).*?\n[^\n]*?IRAVU slow stage=\d+ ms=([\d.]+)',text)
    longest=sorted(spikes,key=lambda x:float(x[-1]),reverse=True)
    notes.append(f'{name}  {len(spikes)} paired hitch samples')
    for s,gt,rt,gpu,ms in longest[:4]:
        notes.append(f'  stage {s}  wall {ms} ms  GT {gt}  RT {rt}  GPU {gpu}')
    costs=re.findall(r'COST stage=(\d+) n=(\d+) gameMs=([\d.]+) renderMs=([\d.]+) gpuMs=([\d.]+) peakGpu=([\d.]+) rigid=(\d+)',text)
    require(len(costs)>=12 and all(r[-1]=='0' for r in costs),f'{name}  no simulated flight actors in stage-entry samples')
    for label,phases in [('ritual',range(2,8)),('chair to reassurance',range(16,21))]:
        rows=[r for r in costs if int(r[0]) in phases]
        if not rows:continue
        n=sum(int(r[1]) for r in rows)
        means=[sum(int(r[1])*float(r[i]) for r in rows)/n for i in (2,3,4)]
        notes.append(f'  {label}  n={n}  frame-weighted GT RT GPU ms  '+'  '.join(f'{m:.3f}' for m in means))
    clocks=dict(re.findall(r'OSAI story=(\d+) clock=([\d.]+)',text))
    if '8' in clocks:
        elapsed=float(clocks['8'])-float(clocks['3'])
        n=sum(int(r[1]) for r in costs if int(r[0]) in range(16,21))
        notes.append(f'  chair start to decision  {elapsed:.2f} game seconds  {n} frames  {n/elapsed:.2f} frames per game second')
    for line in text.splitlines():
        if 'LogAudioMixer:' in line and 'Underrun' in line:
            notes.append('  '+line.strip())

def movie(label):
    video=out/(label+'Kitchen.mp4')
    subprocess.run(['ffmpeg','-v','error','-xerror','-i',str(video),'-f','null','-'],check=True)
    streams=json.loads(subprocess.check_output(['ffprobe','-v','error','-show_streams','-of','json',str(video)]))['streams']
    v=next(x for x in streams if x['codec_type']=='video')
    a=next(x for x in streams if x['codec_type']=='audio')
    require((v['width'],v['height'],a['channels'])==(960,540,2),f'{video.name}  decode passed, 960 x 540, stereo {a["sample_rate"]} Hz, {v["duration"]} s')
    times=[float(r.split(',')[1]) for r in (out/(label+'Take-times.csv')).read_text().splitlines()[1:]]
    require(all(x<y for x,y in zip(times,times[1:])),f'  {len(times)} strictly increasing sample times, {(len(times)-1)/times[-1]:.2f} samples/s, largest gap {max(y-x for x,y in zip(times,times[1:])):.3f} s')

notes=[]
require('Result: Succeeded' in contents('Build'),'Editor build succeeded')
uat=contents('EchoUAT')
require('BUILD SUCCESSFUL' in uat and 'ExitCode=0 (Success)' in uat,'Win64 BuildCookRun succeeded')
cook=contents('FullCook') if (work/'FullCook.log').exists() and 'Cooked packages' not in uat else uat
require('BUILD SUCCESSFUL' in cook,'Base cook succeeded')
notes.extend(x for x in cook.splitlines() if ('Cooked packages' in x and 'Remain 0' in x) or 'error(s), ' in x)
notes.extend(x for x in uat.splitlines() if 'BuildCookRun time:' in x)
exe=work/'EchoStage/Windows/Main01/Binaries/Win64/Main01.exe'
notes.append('Main01.exe SHA256 '+hashlib.sha256(exe.read_bytes()).hexdigest())
manifest=json.loads((out/'SourceHashes.json').read_text())
for file,sha in manifest.items():
    p=root/'ArtSource/Phase2E'/file
    if hashlib.sha256(p.read_bytes()).hexdigest()!=sha:raise ValueError(file)
    if p.suffix=='.wav':
        with wave.open(str(p)) as f:
            if (f.getframerate(),f.getsampwidth(),f.getnchannels())!=(48000,2,1):raise ValueError(file)
notes.append(f'{len(manifest)} source hashes verified, WAV files 48 kHz 16-bit mono')
require('missing=0' in read('Author'),'Hard dependency scan passed')
for name in ['Prototype','Cast','Baseline','Study','Walk','Recover','Test','Take','StandaloneStudy','StandaloneWalk','StandaloneRecover']:
    text=read(name)
    require('DEADAIR END errors=0' in text,f'{name}  {text.count("DEADAIR PASS")} passes and zero reported errors')
    if name.endswith('Study'):
        require('DEADAIR PASS late player receives a scheduled event' in text and 'DEADAIR PASS companion stands aside' in text, f'  {name}  delayed draw and clear sightline')
        traces=re.findall(r'OSAI replay seed=\d+ (.*)',text)
        require(len(set(traces))==3 and 'stare triggers knock' in text,f'  {name}  three distinct traces and stare check')
    if name in ('Baseline','Walk','StandaloneWalk'):cost(name)
    if name in ('Test','StandaloneWalk'):
        require('DEADAIR PASS Mani leaves a clear view of Selva' in text and 'DEADAIR PASS no unavailable prompt during listening' in text,f'  {name}  kitchen spacing and locked prompts')
    if name.endswith('Walk'):
        require('OSAI story=8' in text and 'OSAI complete events=0' not in text and 'DEADAIR PASS water given' in text,f'  {name}  live event selection and decision reached')
movie('')
if (out/'StandaloneKitchen.mp4').exists():
    read('StandaloneTake')
    movie('Standalone')
(out/'Audit.txt').write_text('\n'.join(notes)+'\n',encoding='utf8')
