"""Run after smoke.py in the same lab. Read back values from editor memory."""
import smoke as s
from smoke import run, ref, create, base, OUT, save, json
previous=json.loads((OUT/(s.tag+'.json')).read_text())
s.tag+='_extra'
def python(label,code):
    return run(label,'PythonScriptingTools.execute_python',script={'content':code,'language':'Python'})
def asset(name):
    return ref(base+'/'+name+'.'+name)
def fixture(name):
    return '/Game/'+next(k for k in json.loads((OUT/'baseline.json').read_text()) if k.endswith('/'+name+'.uasset'))[8:-7]
assert run('map','LevelToolset.GetCurrentLevel')==base+'/L_Empty'
registry=python('registry',"""
reg=unreal.AssetRegistryHelpers.get_asset_registry()
opts=unreal.AssetRegistryDependencyOptions(include_soft_package_references=True,include_hard_package_references=True,include_game_package_references=True,include_editor_only_package_references=True)
assets={}
for a in reg.get_assets_by_path('/Game',True,True):
    path=str(a.package_name)
    if not path.startswith('/Game/Phase0/'):
        assets[path]=[str(a.asset_class_path.asset_name),sorted(str(d) for d in reg.get_dependencies(a.package_name,opts) or [])]
assets""")
if registry:
    save('assets.json',json.loads(registry))
    s.results['registry']['result']=len(json.loads(registry))
run('memory','MemoryToolset.GetProcessMemory')
for name,idx,values in [
        ('PointLight',0,dict(castShadows=False,intensity=1234)),
        ('PostProcessVolume',None,dict(bUnbound=True,blendWeight=0.6)),
        ('CameraActor',1,dict(fieldOfView=75)),
        ('DecalActor',0,dict(decalSize=dict(x=10,y=15,z=30))),
        ('AmbientSound',0,dict(bAllowSpatialization=True,sound=asset('S_Tone')))]:
    obj=previous[name]['result'] if idx is None else previous[name+'_components']['result'][idx]
    run(name+'_set','ObjectToolset.SetProperties',instance=obj,values=json.dumps(values))
    run(name+'_check','ObjectToolset.GetProperties',instance=obj,properties=list(values))
run('bones','PhysicsAssetToolset.GetBodyNames',physicsAsset=ref(fixture('PA_Mannequin')+'.PA_Mannequin'))
run('physics_copy','AssetToolset.Duplicate',path=fixture('PA_Mannequin'),newPath=base+'/PA_Test')
run('physics_write','PhysicsAssetToolset.SetBodyPhysicsMode',physicsAsset=asset('PA_Test'),boneName='pelvis',mode='Kinematic')
run('physics_check','PhysicsAssetToolset.GetBodyPhysicsMode',physicsAsset=asset('PA_Test'),boneName='pelvis')
run('anim_bp','AnimBlueprintDslToolset.Read',assetPath=fixture('ABP_FP_Copy'))
python('clip',f"unreal.load_asset('{fixture('MM_Idle')}').get_play_length()")
run('input_copy','AssetToolset.Duplicate',path='/Game/Input/IMC_Default',newPath=base+'/IMC_Test')
python('input',f"""
ctx=unreal.load_asset('{base}/IMC_Test')
act=unreal.load_asset('/Game/Input/Actions/IA_Jump')
n=len(ctx.get_editor_property('default_key_mappings').mappings)
key=unreal.Key()
key.set_editor_property('key_name','J')
ctx.map_key(act,key)
mapped=ctx.get_editor_property('default_key_mappings').mappings
[n,len(mapped),str(mapped[-1].key.get_editor_property('key_name')),mapped[-1].action==act]""")
bp=create('BP_AuditSave','BlueprintToolset.Create',assetType=ref('/Script/Engine.SaveGame'))
if bp:
    run('count','BlueprintToolset.AddVariable',blueprint=bp,variableName='AuditValue',typeName='int')
    run('editable','BlueprintToolset.SetVariableInstanceEditable',blueprint=bp,variableName='AuditValue',bInstanceEditable=True)
    run('compile','BlueprintToolset.CompileBlueprint',blueprint=bp)
    python('roundtrip',f"""
import uuid
slot='Phase0_'+uuid.uuid4().hex
g=unreal.GameplayStatics
cls=unreal.load_class(None,'{base}/BP_AuditSave.BP_AuditSave_C')
obj=g.create_save_game_object(cls)
obj.set_editor_property('AuditValue',42)
ok=g.save_game_to_slot(obj,slot,0)
out=g.load_game_from_slot(slot,0)
[ok,g.does_save_game_exist(slot,0),out.get_editor_property('AuditValue')]""")
python('landscape',"""
ed=unreal.get_editor_subsystem(unreal.LandscapeEditorSubsystem)
terrain=ed.create_landscape(unreal.Vector(),unreal.Rotator(),unreal.Vector(100,100,100),unreal.IntPoint(1,1),1,63)
ed.get_landscape_resolution(terrain)""")
