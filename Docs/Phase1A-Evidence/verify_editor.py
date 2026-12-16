"""Verify the development editor through the existing native MCP server."""
import base64
import http.client
import json
import struct
import sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
ROOT = HERE.parent.parent
sys.path.insert(0, str(HERE.parent / 'Phase0-Evidence'))
from check_connection import owner

STARTUP = '/Game/FirstPerson/Lvl_FirstPerson'
LEVEL = '/Game/Phase1A_QA/L_MCP'
PYTHON = 'editor_toolset.toolsets.python_scripting.PythonScriptingTools'
LEVEL_TOOLS = 'EditorToolset.LevelToolset'
ACTORS = 'EditorToolset.ActorToolset'
CAPTURE = 'SceneCaptureToolset.SceneCaptureToolset'
MATERIAL = '/Game/DemoTemplate/_Core/MI_Intro_Colorway'
BLUEPRINT = '/Game/LevelPrototyping/Interactable/Target/BP_WobbleTarget'


class Client:
    def __init__(self, pid):
        self.pid = pid
        self.number = 0
        self.headers = {'Content-Type': 'application/json', 'Accept': 'application/json, text/event-stream'}
        hello = self.rpc('initialize', dict(protocolVersion='2025-06-18', capabilities={},
                                            clientInfo=dict(name='phase1a', version='1')))
        self.instance = hello['_meta']['com.epicgames.unrealengine/instance']
        assert hello['serverInfo']['name'] == 'unreal-mcp'
        assert self.instance['processId'] == pid
        assert Path(self.instance['projectFile']).resolve() == ROOT / 'Main01.uproject'
        self.headers['MCP-Protocol-Version'] = hello['protocolVersion']
        self.rpc('notifications/initialized', {}, notification=True)
        assert 'call_tool' in [tool['name'] for tool in self.rpc('tools/list', {})['tools']]

    def rpc(self, method, params, notification=False):
        assert owner() == self.pid, 'Unexpected MCP listener'
        self.number += 1
        body = dict(jsonrpc='2.0', method=method, params=params)
        if not notification:
            body['id'] = self.number
        conn = http.client.HTTPConnection('127.0.0.1', 8765, timeout=40)
        try:
            conn.request('POST', '/mcp', json.dumps(body), self.headers)
            response = conn.getresponse()
            if method == 'initialize' and (session := response.getheader('Mcp-Session-Id')):
                self.headers['Mcp-Session-Id'] = session
            raw = response.read()
            assert response.status in (200, 202, 204), response.status
            if notification:
                return None
            reply = json.loads(raw)
            assert reply.get('id') == self.number and 'result' in reply, reply
            result = reply['result']
            assert not result.get('isError'), result
            return result
        finally:
            conn.close()

    def tool(self, group, tool_name, image=False, **arguments):
        result = self.rpc('tools/call', dict(name='call_tool', arguments=dict(
            toolset_name=group, tool_name=tool_name, arguments=arguments)))
        data = result.get('structuredContent')
        for block in result.get('content', []):
            if image and block['type'] == 'image':
                return base64.b64decode(block['data'])
            if block['type'] == 'text' and data is None:
                data = json.loads(block['text'])
        value = data.get('returnValue', data) if isinstance(data, dict) else data
        if image:
            return base64.b64decode(value['image']['data'])
        return value

    def python(self, code):
        return self.tool(PYTHON, 'execute_python', script=dict(content=code))


def assets(client):
    known = json.loads((HERE.parent / 'Phase0-Evidence/observed-references.json').read_text())
    sources = {target: [source for kind, paths in groups.items() if kind != 'from_startup_closure'
                        for source in paths] for target, groups in known.items()}
    result = json.loads(client.python(f"""
reg = unreal.AssetRegistryHelpers.get_asset_registry()
reg.wait_for_completion()
sources = {sources!r}
opt = unreal.AssetRegistryDependencyOptions(include_soft_package_references=True,include_hard_package_references=True,include_game_package_references=True,include_editor_only_package_references=True)
result = {{target: dict(present=bool(reg.get_assets_by_package_name(target)), referrers=[source for source in paths if target in [str(dep) for dep in reg.get_dependencies(source,opt) or []]]) for target, paths in sources.items()}}
result
"""))
    assert all(result[target]['present'] == (target == MATERIAL)
               and result[target]['referrers'] == paths for target, paths in sources.items()), result
    result['repair_load'] = json.loads(client.python(f"""
mat = unreal.load_asset({MATERIAL!r})
bp = unreal.EditorAssetLibrary.load_blueprint_class({BLUEPRINT!r})
options = unreal.AssetRegistryDependencyOptions(include_soft_package_references=False,include_hard_package_references=True,include_game_package_references=True,include_editor_only_package_references=False)
reg = unreal.AssetRegistryHelpers.get_asset_registry()
dict(material_class=mat.get_class().get_name(), parent=mat.get_editor_property('parent').get_path_name(), blueprint_class=bp.get_path_name(), hard_game_reference={MATERIAL!r} in [str(dep) for dep in reg.get_dependencies({BLUEPRINT!r},options) or []])
"""))
    assert result['repair_load']['material_class'] == 'MaterialInstanceConstant'
    assert result['repair_load']['parent'] == '/Game/LevelPrototyping/Materials/MI_DefaultColorway.MI_DefaultColorway'
    assert result['repair_load']['blueprint_class'].endswith('.BP_WobbleTarget_C')
    assert result['repair_load']['hard_game_reference']
    result['missing_hard_game_packages'] = json.loads(client.python("""
reg = unreal.AssetRegistryHelpers.get_asset_registry()
packages = set(str(asset.package_name) for asset in reg.get_assets_by_path('/Game', recursive=True))
options = unreal.AssetRegistryDependencyOptions(include_soft_package_references=False,include_hard_package_references=True,include_game_package_references=True,include_editor_only_package_references=False)
missing = sorted({str(dep) for package in packages for dep in reg.get_dependencies(package, options) or [] if str(dep).startswith('/Game/') and str(dep) not in packages and not reg.get_assets_by_package_name(str(dep))})
missing
"""))
    assert not result['missing_hard_game_packages'], result['missing_hard_game_packages']
    return result


def main():
    mode, pid = sys.argv[1:]
    if not __debug__ or mode not in ('startup', 'resume', 'restart', 'final', 'quit'):
        raise SystemExit('Use a supported verification mode with Python assertions enabled.')
    client = Client(int(pid))
    if mode == 'quit':
        client.python("unreal.SystemLibrary.execute_console_command(None, 'QUIT_EDITOR')")
        return
    evidence = dict(instance=client.instance)
    current = client.tool(LEVEL_TOOLS, 'GetCurrentLevel')
    if mode == 'resume' and current == LEVEL:
        client.tool(LEVEL_TOOLS, 'LoadLevel', levelPath=STARTUP)
        current = client.tool(LEVEL_TOOLS, 'GetCurrentLevel')
    evidence['startup_level'] = current
    assert current == STARTUP, current
    evidence['assets'] = assets(client)
    if mode in ('startup', 'resume'):
        if mode == 'resume':
            client.tool(LEVEL_TOOLS, 'LoadLevel', levelPath=LEVEL)
        else:
            assert not (ROOT / 'Content/Phase1A_QA').exists()
            client.tool(LEVEL_TOOLS, 'CreateLevel', levelPath=LEVEL, bWorldPartition=False)
        assert client.tool(LEVEL_TOOLS, 'GetCurrentLevel') == LEVEL
        actor = client.tool(LEVEL_TOOLS, 'AddToSceneFromClass',
                            actorType={'refPath': '/Script/Engine.CameraActor'},
                            name='Phase1ACamera', xform={'translation': {'x': 40, 'y': 20, 'z': 100}},
                            bSnapToGround=False)
        assert actor['refPath'].startswith(LEVEL + '.'), actor
        evidence['actor'] = actor
        client.tool(ACTORS, 'SetActorTransform', actor=actor, translation=dict(x=100, y=200, z=300))
        transform = client.tool(ACTORS, 'GetActorTransform', actor=actor)
        evidence['actor_transform'] = transform
        assert transform['translation'] == dict(x=100, y=200, z=300), transform
        png = client.tool(CAPTURE, 'CaptureEditorViewport', image=True, bShowUI=False)
        assert png.startswith(b'\x89PNG\r\n\x1a\n')
        evidence['viewport_size'] = struct.unpack('>II', png[16:24])
        (HERE / 'viewport.png').write_bytes(png)
        deletion = json.loads(client.python(f"""
subsystem = unreal.get_editor_subsystem(unreal.EditorActorSubsystem)
matches = [actor for actor in subsystem.get_all_level_actors() if actor.get_path_name() == {actor['refPath']!r}]
assert len(matches) == 1, matches
removed = subsystem.destroy_actor(matches[0])
dict(deleted=removed and all(actor.get_path_name() != {actor['refPath']!r} for actor in subsystem.get_all_level_actors()))
"""))
        evidence['actor_deleted'] = deletion['deleted']
        assert evidence['actor_deleted']
        client.python("unreal.get_editor_subsystem(unreal.LevelEditorSubsystem).save_current_level()")
        client.tool(LEVEL_TOOLS, 'LoadLevel', levelPath=STARTUP)
        assert client.tool(LEVEL_TOOLS, 'GetCurrentLevel') == STARTUP
    label = 'startup' if mode == 'resume' else mode
    (HERE / f'{label}.json').write_text(json.dumps(evidence, indent=2) + '\n', encoding='utf-8')
    print(mode, 'passed', client.pid)


if __name__ == '__main__':
    main()
