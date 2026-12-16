"""Run in UE via -ExecutePythonScript. Duplicate the approved map once, never save its source."""
import unreal as u
import shutil
from pathlib import Path

root=Path(__file__).resolve().parents[2]
assert shutil.disk_usage(root).free > 16*2**30
assert Path(u.Paths.convert_relative_path_to_full(u.Paths.get_project_file_path())).resolve()==root/'Main01.uproject'
dest='/Game/Phase1C'
level=dest+'/L_DeadAir'
lib=u.EditorAssetLibrary
tools=u.AssetToolsHelpers.get_asset_tools()
levels=u.get_editor_subsystem(u.LevelEditorSubsystem)
actors=u.get_editor_subsystem(u.EditorActorSubsystem)
editor=u.get_editor_subsystem(u.UnrealEditorSubsystem)
if not lib.does_asset_exist(level):
    copy=lib.duplicate_asset('/Game/Phase1B/L_LastBroadcast',level)
    assert copy and copy.get_path_name()==level+'.L_DeadAir'
    if editor.get_editor_world()==copy:
        assert levels.save_current_level()
    else:
        assert lib.save_loaded_asset(copy,False)
if editor.get_editor_world().get_path_name()!=level+'.L_DeadAir':
    assert levels.load_level(level)
world=editor.get_editor_world()
assert world.get_path_name()==level+'.L_DeadAir'
world.get_world_settings().set_editor_property('default_game_mode',u.BroadcastMode)
all_actors=actors.get_all_level_actors()
def find(name,x,y):
    matches=[a for a in all_actors if a.get_actor_label().startswith('B_'+name+'_') and
             abs(a.get_actor_location().x-x)<.5 and abs(a.get_actor_location().y-y)<.5]
    assert len(matches)==1,(name,x,y,len(matches))
    return matches[0]

def import_file(file,name):
    assert file.is_file()
    task=u.AssetImportTask()
    for k,v in dict(filename=str(file),destination_path=dest+'/Media',destination_name=name,
                    automated=True,save=True,replace_existing=True).items():
        task.set_editor_property(k,v)
    tools.import_asset_tasks([task])
    asset=lib.load_asset(dest+'/Media/'+name)
    assert asset,file
    return asset

def feed(source,name):
    tex=import_file(root/'Docs/Phase1B-Evidence/final'/source,'T_'+name)
    mel=u.MaterialEditingLibrary
    folder=dest+'/Media'
    path=folder+'/M_'+name
    mat=lib.load_asset(path) if lib.does_asset_exist(path) else tools.create_asset('M_'+name,folder,u.Material,u.MaterialFactoryNew())
    mel.delete_all_material_expressions(mat)
    mat.set_editor_property('shading_model',u.MaterialShadingModel.MSM_UNLIT)
    sample=mel.create_material_expression(mat,u.MaterialExpressionTextureSample,-510,0)
    sample.set_editor_property('texture',tex)
    mult=mel.create_material_expression(mat,u.MaterialExpressionMultiply,-220,0)
    mult.set_editor_property('const_b',3.7)
    assert mel.connect_material_expressions(sample,'RGB',mult,'A')
    assert mel.connect_material_property(mult,'',u.MaterialProperty.MP_EMISSIVE_COLOR)
    mel.recompile_material(mat)
    lib.save_loaded_asset(mat,False)
    return mat

def material(key):
    return lib.load_asset('/Game/Phase1B/Surfaces/M_'+key)

director=next((a for a in all_actors if isinstance(a,u.BroadcastDirector)),None)
if not director:
    director=actors.spawn_actor_from_class(u.BroadcastDirector,u.Vector(0,0,0))
director.set_actor_label('Dead Air | Signal routing')
director.set_editor_property('feeds',[material('Charcoal'),material('Static'),feed('table.png','Table'),feed('kitchen.png','Kitchen')])
director.set_editor_property('sounds',{k:import_file(root/'Saved/Phase1C/Audio'/(k+'.wav'),'S_'+k)
    for k in ['Hiss','Snap','Hinge','Rain','Beacon','Fault','Ring']})
bindings=[]
def bind(role,name,x,y,reach=205,group='',other=None):
    a=find(name,x,y)
    if isinstance(a,u.StaticMeshActor):
        sm=a.static_mesh_component
        sm.set_mobility(u.ComponentMobility.MOVABLE)
        sm.set_collision_profile_name('BlockAllDynamic')
    b=u.BroadcastBinding()
    for k,v in dict(target=a,role=role,reach=reach,circuit=group).items():
        b.set_editor_property(k,v)
    if other:
        b.set_editor_property('alternate',material(other))
    bindings.append(b)
    return a

bind('TV','Television',494,92,245)
bind('Radio','Radio',354,420,178)
bind('Cooker','Pot',975,399,205)
bind('News','Paper',280,407,170)
bind('Date','Calendar',528,385,195)
bind('Fuse','FuseBox',882,174,175)
bind('Bedside','Lamp',959,38,190)
bind('Phone','Phone',59,341,190)
bind('Exit','Door',4,123,200)
bind('Switch','Switch',528,334,158,'Living')
bind('Switch','Switch',760,149,158,'Bedroom')
bind('Switch','Switch',755,343,158,'Kitchen')
bind('Switch','Switch',559,148,158,'Hall')
bind('Light','Corridor',836,261,0,'Hall')
for name,x,y,group in [('Living',426,385,'Living'),('Reading',378,82,'Living'),('Bedroom',863,-67,'Bedroom'),('Stove',870,432,'Kitchen'),('Telecast',432,89,'CRT'),('BedLamp',921,35,'BedLamp')]:
    bind('Light',name,x,y,0,group)
for x,y,group in [(528,397,'Living'),(1007,-73,'Bedroom'),(1004,427,'Kitchen')]:
    bind('Tube','Tube',x,y,0,group)
bind('Wall','PanelTile',1008,516,0,'Kitchen','Indigo')
door=next(a for a in all_actors if a.get_actor_label().startswith('B_Door_') and a.get_actor_location().x>500)
p=door.get_actor_location()
bind('Door','Door',p.x,p.y,202)
door.set_actor_location_and_rotation(u.Vector(665,158,0),u.Rotator(roll=0,pitch=0,yaw=90),False,True)
door.set_actor_scale3d(u.Vector(1,1.15,1.04))
director.set_editor_property('bindings',bindings)
actors.set_selected_level_actors([])
assert levels.save_current_level()
u.log('PHASE1C_AUTHORED '+str(len(bindings))+' bindings')
