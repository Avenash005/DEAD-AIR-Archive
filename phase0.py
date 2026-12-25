"""Local UE 5.9 audit helpers. Only the disposable copy is launched."""
from pathlib import Path
import hashlib, json, re, sys, subprocess, socket, os

ROOT = Path(__file__).resolve().parent
SOURCE = Path(r'D:\Main01')
EDITOR = Path(r'D:\Unreal Engine Properties\UE_5.9\Engine\Binaries\Win64\UnrealEditor-Cmd.exe')
REPLAY = os.environ.get('UE_PHASE0_REPLAY') == '1'
LAB = ROOT / ('Replay' if REPLAY else 'Lab')
PORT = 18765 if REPLAY else 8765
PROJECT = LAB / 'Main01.uproject'
OUT = ROOT / 'evidence'

def sanitized(data):
    return re.sub(rb'(?im)^SecurityToken=[^\r\n]*',b'',data)

def checked_engine_ini():
    before=(SOURCE/'Config/DefaultEngine.ini').read_bytes()
    data=(LAB/'Config/DefaultEngine.ini').read_bytes()
    clean=sanitized(data)
    if clean!=sanitized(before).replace(b'bEnablePlugin=True',b'bEnablePlugin=False') or b'securitytoken' in clean.lower():
        raise ValueError('Lab config has diverged')
    if any(value and value in data for value in re.findall(rb'(?im)^SecurityToken=([^\r\n]+)',before)):
        raise ValueError('Source credential present in lab')
    return clean

def save(name, value):
    OUT.mkdir(exist_ok=True)
    (OUT / name).write_text(json.dumps(value,indent=2,sort_keys=True)+'\n',encoding='utf8')

def inventory(copy=False):
    manifest={}
    if copy:
        LAB.mkdir(exist_ok=False)
    for path in sorted(SOURCE.rglob('*')):
        rel=path.relative_to(SOURCE)
        if rel.parts[0] not in ('Main01.uproject','Config','Content','Plugins','Source') or not path.is_file():
            continue
        data=path.read_bytes()
        manifest[rel.as_posix()] = [len(data),hashlib.sha256(data).hexdigest()]
        if copy:
            if path.suffix=='.ini':
                data=sanitized(data)
                data=re.sub(rb'(?im)^bEnablePlugin=True(?=\r?$)',b'bEnablePlugin=False',data) if path.name=='DefaultEngine.ini' else data
            dest=LAB / rel
            dest.parent.mkdir(parents=True,exist_ok=True)
            dest.write_bytes(data)
    if copy:
        if (OUT/'baseline.json').exists():
            inventory()
        else:
            save('baseline.json',manifest)
        print('Copied',len(manifest),'files to',LAB)
    else:
        orig=json.loads((OUT/'baseline.json').read_text())
        changed=[k for k in manifest.keys() | orig.keys() if orig.get(k)!=manifest.get(k)]
        print(len(manifest),'files checked,',len(changed),'differences')
        if changed:
            raise SystemExit(1)

def start(render=False):
    if not PROJECT.is_file() or LAB.is_junction() or PROJECT.resolve().parent != LAB:
        raise RuntimeError("Lab project path failed validation")
    with socket.socket() as s:
        s.bind(('127.0.0.1',PORT))
    args=[str(EDITOR),str(PROJECT),'-ModelContextProtocolStartServer',f'-ModelContextProtocolPort={PORT}',
          '-unattended','-nosplash','-NoSound','-NoP4','-NoLiveCoding','-NoAnalytics',
          '-NoAssetRegistryCache','-NoAutoSave','-NoCrashDialog','-NoRestoreOpenAssetTabs',
          f'-LocalDataCachePath={LAB / "DerivedDataCache"}','-NoZenLoader',
          f'-UserDir={LAB / "User"}','-ExitTimeout=1140','-HangTimeout=120']
    if render:
        args+=['-RenderOffScreen','-DDC=(EnginePak=InstalledEnginePak,Local)','-ResX=960','-ResY=540',
               '-NoXGEController','-ExecCmds=t.MaxFPS 20','-corelimit=8',f'-abslog={LAB / "render.log"}']
    else:
        args+=['-NullRHI','-DDC=(Local)','-NoShaderCompile']
    temp=LAB/'Temp'
    temp.mkdir(exist_ok=True)
    env=dict(os.environ,TEMP=str(temp),TMP=str(temp))
    p=subprocess.Popen(args,env=env,creationflags=subprocess.CREATE_NO_WINDOW,stdout=subprocess.DEVNULL,stderr=subprocess.DEVNULL)
    print('Lab PID',p.pid,flush=True)
    (LAB/'audit.pid').write_text(str(p.pid))
    return p

def launch(render=False):
    with start(render) as p:
        try:
            code=p.wait(1200)
            print('Exit',code)
            return code
        finally:
            if p.poll() is None:
                p.terminate()

if __name__=='__main__':
    sys.exit({'copy':lambda:inventory(True),'check':inventory,'launch':launch,'render':lambda:launch(True)}[sys.argv[1]]())
