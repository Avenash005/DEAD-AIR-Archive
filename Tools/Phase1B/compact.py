"""Optional session-only GPU profile for inspecting the apartment on the 8 GiB laptop."""
import unreal as u
import json
from pathlib import Path

world=u.get_editor_subsystem(u.UnrealEditorSubsystem).get_editor_world()
assert world.get_path_name()=='/Game/Phase1B/L_LastBroadcast.L_LastBroadcast'
values={'r.Shadow.Virtual.MaxPhysicalPages':1024,
        'r.Streaming.PoolSize':384,
        'r.LumenScene.SurfaceCache.AtlasSize':2048,
        'r.Lumen.Reflections.Allow':0,
        'r.Nanite.Streaming.StreamingPoolSize':128}
for key,value in values.items():
    u.SystemLibrary.execute_console_command(None,f'{key} {value}')
actual={k:u.SystemLibrary.get_console_variable_int_value(k) for k in values}
assert actual==values,actual
path=Path(__file__).resolve().parents[2]/'Docs/Phase1B-Evidence/compact'
path.mkdir(parents=True,exist_ok=True)
(path/'profile.json').write_text(json.dumps(actual,indent=2)+'\n')
