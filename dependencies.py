"""Split unmatched package dependencies by type. Inspect original launch log only for plugin names."""
from smoke import m,py,OUT,json,save,LAB
from phase0 import SOURCE
import re
original=(SOURCE/'Saved/Logs/Main01.log').read_text(encoding='utf8',errors='replace')
local=(LAB/'User/Saved/Logs/Main01.log').read_text(encoding='utf8',errors='replace')
def plugins(text):
    return sorted(set(re.findall(r'LogPluginManager: Mounting \w+ plugin ([\w.-]+)',text)))
save('plugins.json',dict(original=plugins(original),lab=plugins(local)))
print('Plugin counts',len(plugins(original)),len(plugins(local)))
skills=m.call('call_tool',toolset_name='ToolsetRegistry.AgentSkillToolset',tool_name='ListSkills',arguments={})
save('skills.json',skills['returnValue'])
assets=json.loads((OUT/'assets.json').read_text())
todo=['/Game/FirstPerson/Lvl_FirstPerson','/Game/FirstPerson/Blueprints/BP_FirstPersonGameMode']
visited=set()
while todo:
    path=todo.pop()
    if path in visited or path not in assets:
        continue
    visited.add(path)
    todo.extend(assets[path][1])
missing={p:sorted(t for t in deps if t.startswith('/Game/') and t not in assets) for p,(_,deps) in assets.items()}
missing={p:v for p,v in missing.items() if v}
script=f"""
reg=unreal.AssetRegistryHelpers.get_asset_registry()
missing={missing!r}
result={{}}
for kind,hard,game in [('hard_game',True,True),('hard_editor',True,False),('soft_game',False,True),('soft_editor',False,False)]:
    opt=unreal.AssetRegistryDependencyOptions(include_soft_package_references=not hard,include_hard_package_references=hard,include_game_package_references=game,include_editor_only_package_references=not game)
    for p,refs in missing.items():
        for dep in reg.get_dependencies(p,opt) or []:
            if str(dep) in refs:
                result.setdefault(str(dep),{{}}).setdefault(kind,[]).append(p)
result"""
result=json.loads(m.call('call_tool',toolset_name=py,tool_name='execute_python',arguments=dict(script=dict(content=script)))['returnValue'])
assert set(result)==set(t for v in missing.values() for t in v)
for dest,groups in result.items():
    print(dest,{k:len(v) for k,v in groups.items()})
    groups['from_startup_closure']=sorted(set(p for refs in groups.values() for p in refs)&visited)
    print('startup sources',len(groups['from_startup_closure']))
save('references.json',result)
