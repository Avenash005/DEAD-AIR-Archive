"""Exercise the Unreal MCP listener only when the lab PID owns it."""
from probe import MCP, check_lab
from phase0 import OUT, LAB, PROJECT, save
import json,sys,re
check_lab()
m=MCP()
py='editor_toolset.toolsets.python_scripting.PythonScriptingTools'
m.call('call_tool',toolset_name=py,tool_name='read_me',arguments={})
for symbol in ['Paths.get_project_file_path','Paths.convert_relative_path_to_full']:
    m.call('call_tool',toolset_name=py,tool_name='get_symbol',arguments={'name':symbol})
path=m.call('call_tool',toolset_name=py,tool_name='execute_python',arguments={'script':{'content':'unreal.Paths.convert_relative_path_to_full(unreal.Paths.get_project_file_path())'}})
if path['returnValue'].lower()!=PROJECT.as_posix().lower():
    raise RuntimeError('Wrong editor project')
d=json.loads((OUT/'catalog.json').read_text())
group={k.split('.')[-1]:k for k in d}
results={}
tag=sys.argv[1] if len(sys.argv)>1 else 'trial'
if not re.fullmatch('[a-zA-Z0-9_]+',tag):
    raise ValueError('Expected a simple run name')
base='/Game/Phase0/'+tag
def ref(s):
    return {'refPath':s}
def run(label,tool,**params):
    name,fn=tool.rsplit('.',1)
    full=group.get(name,name)
    assert fn in d[full]
    try:
        obj=m.call('call_tool',toolset_name=full,tool_name=fn,arguments=params)
        r=obj.get('returnValue',obj) if isinstance(obj,dict) else obj
        results[label]=dict(tool=tool,result=r)
    except ValueError as err:
        results[label]=dict(tool=tool,error=str(err)[:400])
        r=None
    print(label,str(results[label].get('error',r))[:200].encode('ascii','replace').decode(),flush=True)
    save(tag+'.json',results)
    return r

def create(name,tool,**kw):
    return run(name,tool,folderPath=base,assetName=name,**kw)

def spawn(name):
    return run(name,'LevelToolset.AddToSceneFromClass',actorType=ref('/Script/Engine.'+name),name='Audit'+name,xform={'translation':{'x':40,'y':20,'z':100},'scale3D':{'x':1,'y':1,'z':1}},bSnapToGround=False)

if __name__=='__main__':
    if (OUT/(tag+'.json')).exists() or (LAB/'Content'/'Phase0'/tag).exists():
        raise SystemExit('Pick a fresh run name')
    level=run('map','LevelToolset.GetCurrentLevel')
    assert level=='/Game/FirstPerson/Lvl_FirstPerson'
    run('timing','StatsToolset.GetFrameTimings')
    run('python','PythonScriptingTools.execute_python',script=dict(content='2+2',language='Python'))
    run('nav','NavMeshToolset.GetNavigationSystemInfo',world=ref(level+'.Lvl_FirstPerson'),bIncludeNonDefaultProperties=False)
    run('discover','AutomationTestToolset.DiscoverTests')
    run('tests','AutomationTestToolset.ListTests',limit=3)
    run('play','EditorAppToolset.StartPIE')
    if run('playing','EditorAppToolset.IsPIERunning'):
        run('worlds','NavMeshToolset.ListWorlds')
        run('stop','EditorAppToolset.StopPIE')
        run('stopped','EditorAppToolset.IsPIERunning')
    for tool,name,file in [('StaticMesh','SM_Block','Block.fbx'),('SkeletalMesh','SK_Rig','Rig.fbx'),('Texture','T_Tile','Tile.png'),('SoundWave','S_Tone','Tone.wav')]:
        asset=create(name,tool+'Toolset.ImportFile',sourceFile=(LAB/'Fixtures'/file).as_posix())
        if asset:
            asset=next(a for a in asset if a['refPath'].endswith('.'+name))
            run(name+'_class','AssetToolset.GetAssetClass',assetPath=base+'/'+name)
            if tool=='StaticMesh':
                run('triangles','StaticMeshToolset.GetTriangleCount',mesh=asset,lodIndex=0)
                run('collision_write','StaticMeshToolset.SetCollisionComplexity',mesh=asset,complexity='CTF_UseSimpleAndComplex')
                run('collision_check','StaticMeshToolset.GetCollisionComplexity',mesh=asset)
            if tool=='SkeletalMesh':
                run('bones','SkeletalMeshToolset.GetBoneNames',mesh=asset)
    mat=create('M_Test','MaterialToolset.CreateMaterial')
    if mat:
        create('MI_Test','MaterialInstanceToolset.Create',parent=mat)
        run('parent','ObjectToolset.GetProperties',instance=ref(base+'/MI_Test.MI_Test'),properties=['Parent'])
    bp=create('BP_Test','BlueprintToolset.Create',assetType=ref('/Script/Engine.Actor'))
    if bp:
        run('field','BlueprintToolset.AddVariable',blueprint=bp,variableName='AuditCount',typeName='int')
        run('event','BlueprintToolset.AddEvent',blueprint=bp,eventName='Custom|AuditPulse',position=dict(x=80,y=80))
        run('compiled','BlueprintToolset.CompileBlueprint',blueprint=bp)
        run('variables','BlueprintToolset.ListVariables',blueprint=bp)
        run('graph','BlueprintDslToolset.Read',assetPath=base+'/BP_Test')
    w=create('W_Test','WidgetBlueprintEditorSubsystem.CreateWidgetBlueprint',parentClass=ref('/Script/UMG.UserWidget'))
    if w:
        run('text','WidgetBlueprintEditorSubsystem.CreateAndAddWidget',widgetBlueprint=w,widgetClass=ref('/Script/UMG.TextBlock'),widgetDisplayName='Audit')
        run('widget_compiled','WidgetBlueprintEditorSubsystem.CompileWidgetBlueprint',widgetBlueprint=w)
    bt=run('tree','BehaviorTreeToolset.CreateBehaviorTree',folderPath=dict(path=base),assetName='BT_Test')
    if bt:
        run('root','BehaviorTreeToolset.GetRootGraphNode',behaviorTree=bt)
    run('empty','LevelToolset.CreateLevel',levelPath=base+'/L_Empty',bWorldPartition=False)
    if run('created','LevelToolset.GetCurrentLevel')==base+'/L_Empty':
        run('switch','LevelToolset.LoadLevel',levelPath=level)
        run('duplicate','AssetToolset.Duplicate',path=base+'/L_Empty',newPath=base+'/L_Copy')
        run('duplicate_class','AssetToolset.GetAssetClass',assetPath=base+'/L_Copy')
        run('load','LevelToolset.LoadLevel',levelPath=base+'/L_Empty')
    for cl in ['CameraActor','PointLight','PostProcessVolume','DecalActor','AmbientSound']:
        a=spawn(cl)
        if a:
            run(cl+'_components','ActorToolset.GetComponents',actor=a)
            if cl=='CameraActor':
                run('move','ActorToolset.SetActorTransform',actor=a,translation=dict(x=100,y=200,z=300))
                run('moved','ActorToolset.GetActorTransform',actor=a)
