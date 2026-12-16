"""Run from the project root, using the verified native MCP endpoint."""
import sys, json, shutil, time
from pathlib import Path
from http.client import HTTPConnection
ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT/'Docs/Phase1A-Evidence'))
import verify_editor as m
from check_connection import owner
OUT = ROOT/'Docs/Phase1B-Evidence'
SOURCE = ROOT/'Saved/Phase1B'
LEVEL = '/Game/Phase1B/L_LastBroadcast'
if not __debug__ or shutil.disk_usage(ROOT).free < 16*1024**3:
    raise SystemExit('Check disk and Python assertion settings')
OUT.mkdir(exist_ok=True)
SOURCE.mkdir(exist_ok=True)
client = m.Client(owner())
app = 'EditorToolset.EditorAppToolset'
tool = client.tool

def ue(script):
    result = client.python(script)
    try:
        return json.loads(result)
    except (TypeError, ValueError):
        return result

def level():
    return tool(m.LEVEL_TOOLS,'GetCurrentLevel')

def execute(path):
    path = Path(path).resolve()
    assert path.parent == Path(__file__).parent
    return ue(f"exec(compile(open({str(path)!r}, encoding='utf-8').read(), {str(path)!r}, 'exec'), {{'__file__':{str(path)!r}}})\n'complete'")

if __name__ == '__main__':
    cmd,*args=sys.argv[1:]
    assert not tool(app,'IsPIERunning')
    if cmd=='init':
        assert level()==m.STARTUP and not (ROOT/'Content/Phase1B').exists()
        tool(m.LEVEL_TOOLS,'CreateLevel',levelPath=LEVEL,bWorldPartition=False)
    if cmd=='load' and level()!=LEVEL:
        assert level()==m.STARTUP
        tool(m.LEVEL_TOOLS,'LoadLevel',levelPath=LEVEL)
    assert level()==LEVEL, level()
    if cmd=='probe':
        print(ue(sys.stdin.read()))
    elif cmd.endswith('.py'):
        print(execute(Path(__file__).parent/cmd))
    else:
        print(level(),client.pid)
