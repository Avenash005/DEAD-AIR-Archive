"""Run the Phase 0 tests in a disposable editor process, with no installation."""
import os
os.environ['UE_PHASE0_REPLAY']='1'
from phase0 import ROOT,OUT,LAB,PORT,PROJECT,inventory,start,checked_engine_ini
from probe import MCP,check_lab
from verify import verify
import subprocess,datetime,sys,time,socket,json,hashlib

def run(*args,timeout=150):
    subprocess.run(args,cwd=ROOT,check=True,timeout=timeout)

def main():
    inventory()
    if not LAB.exists():
        inventory(True)
    if LAB.resolve()!=LAB or PROJECT.resolve()!=PROJECT:
        raise RuntimeError('Unexpected lab path')
    original=json.loads((OUT/'baseline.json').read_text())
    for rel,(_,digest) in original.items():
        path=LAB/rel
        if not path.resolve().is_relative_to(LAB):
            raise RuntimeError('Linked file')
        if rel!='Config/DefaultEngine.ini' and hashlib.sha256(path.read_bytes()).hexdigest()!=digest:
            raise RuntimeError('Lab has drifted from baseline at '+rel)
    checked_engine_ini()
    with socket.socket() as sock:
        sock.bind(('127.0.0.1',PORT))
    run(r'E:\3D_Properties\blender\blender.exe','--background','--factory-startup','--disable-autoexec',
        '--python-exit-code','1','--python',str(ROOT/'fixtures.py'))
    tag=datetime.datetime.now().strftime('run_%Y%m%d_%H%M%S')
    p=start()
    client=None
    try:
        limit=time.monotonic()+150
        while time.monotonic()<limit:
            if p.poll() is not None:
                raise RuntimeError('Editor exited during startup, code '+str(p.returncode))
            time.sleep(2)
            try:
                check_lab()
                candidate=MCP()
                v=candidate.call('call_tool',toolset_name='EditorToolset.LevelToolset',tool_name='GetCurrentLevel',arguments={})
                if v['returnValue']=='/Game/FirstPerson/Lvl_FirstPerson':
                    client=candidate
                    break
            except (RuntimeError,OSError,ValueError):
                continue
        if not client:
            raise RuntimeError('Timed out awaiting the expected level')
        for script in ('smoke.py','extend.py','systems.py'):
            if p.poll() is not None:
                raise RuntimeError('Lab closed')
            run(sys.executable,script,tag)
        verify(tag)
    finally:
        try:
            if client and p.poll() is None and str(p.pid)==(LAB/'audit.pid').read_text():
                check_lab()
                client.call('call_tool',toolset_name='EditorToolset.EditorAppToolset',tool_name='ExitEditor',
                            arguments={'bDiscardUnsavedChanges':True})
                p.wait(50)
        finally:
            if p.poll() is None:
                p.terminate()
                p.wait(15)
    if p.returncode:
        raise SystemExit('Unexpected editor exit '+str(p.returncode))
    print('Lab exited cleanly, run name',tag)
if __name__=='__main__':
    main()
