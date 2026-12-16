"""Derive the production apartment without saving changes to source packages."""
from pathlib import Path
import json, shutil, unreal as u
root=Path(__file__).resolve().parents[2]
assert Path(u.Paths.convert_relative_path_to_full(u.Paths.get_project_file_path())).resolve()==root/'Main01.uproject'
assert shutil.disk_usage(root).free>16*2**30
src=root/'Saved/Phase2A'
dest='/Game/Production'
level=dest+'/L_Home'
lib=u.EditorAssetLibrary
actors=u.get_editor_subsystem(u.EditorActorSubsystem)
levels=u.get_editor_subsystem(u.LevelEditorSubsystem)
tools=u.AssetToolsHelpers.get_asset_tools()
mel=u.MaterialEditingLibrary
if not lib.does_asset_exist(level):
    m=lib.duplicate_asset('/Game/Phase1C1/L_Monsoon',level)
    assert m and m.get_path_name()==level+'.L_Home'
    if u.get_editor_subsystem(u.UnrealEditorSubsystem).get_editor_world()==m:
        assert levels.save_current_level()
    else: assert lib.save_loaded_asset(m,False)
assert levels.load_level(level)
assert u.get_editor_subsystem(u.UnrealEditorSubsystem).get_editor_world().get_path_name()==level+'.L_Home'
all_actors=actors.get_all_level_actors()
director=next(a for a in all_actors if isinstance(a,u.BroadcastDirector))
director.set_editor_property('tags',['Monsoon','Home'])
def functions(file,start,stop):
    text=(root/'Tools'/file).read_text()
    exec(text[text.index(start):text.index(stop,text.index(start))],globals())
functions('Phase1B/import_assets.py','def setp','def mesh_asset')
paper=material('Weather',(.78,0,0))
functions('Phase1C/author.py','def import_file','def feed')
sounds=dict(director.get_editor_property('sounds'))
for key in json.loads((src/'sounds.json').read_text()):
    sounds[u.Name(key)]=import_file(src/(key+'.wav'),'S_'+key)
director.set_editor_property('sounds',sounds)
feeds=list(director.get_editor_property('feeds'))
feeds[1]=lib.load_asset('/Game/Phase1B/Surfaces/M_Marina')
director.set_editor_property('feeds',feeds)
materials={}
for k,c in json.loads((src/'palette.json').read_text()).items():
    path=dest+'/Surfaces/M_'+k
    mat=lib.load_asset(path) if lib.does_asset_exist(path) else tools.create_asset('M_'+k,dest+'/Surfaces',u.Material,u.MaterialFactoryNew())
    mel.delete_all_material_expressions(mat)
    v=mel.create_material_expression(mat,u.MaterialExpressionConstant3Vector,-280,0)
    setp(v,constant=u.LinearColor(*c,1))
    assert mel.connect_material_property(v,'',u.MaterialProperty.MP_BASE_COLOR)
    mel.recompile_material(mat)
    assert lib.save_loaded_asset(mat,False)
    materials[k]=mat
meshes={}
for k in json.loads((src/'models.json').read_text()):
    path=dest+'/Meshes/SM_'+k
    if lib.does_asset_exist(path):
        meshes[k]=lib.load_asset(path)
    else:
        mesh=ingest(src/('SM_'+k+'.fbx'))
        for i,slot in enumerate(mesh.get_editor_property('static_materials')):
            key=str(slot.get_editor_property('material_slot_name'))
            mat=materials.get(key) or lib.load_asset('/Game/Phase1B/Surfaces/M_'+key)
            assert mat,key
            mesh.set_material(i,mat)
        assert lib.save_loaded_asset(mesh,False)
        meshes[k]=mesh
V=u.Vector
def put(key,name,x,y,z,yaw=0,scale=(1,1,1),block=False):
    mesh=meshes.get(name) or lib.load_asset('/Game/Phase1B/Meshes/SM_'+name)
    assert mesh,name
    a=actors.spawn_actor_from_class(u.StaticMeshActor,V(x,y,z),u.Rotator(roll=0,pitch=0,yaw=yaw))
    a.set_actor_label('Home_'+key)
    a.tags=['HomeProp',key]
    c=a.static_mesh_component
    c.set_mobility(u.ComponentMobility.MOVABLE)
    c.set_static_mesh(mesh)
    c.set_collision_profile_name('BlockAllDynamic' if block else 'NoCollision')
    a.set_actor_scale3d(V(*scale))
    return a
for a in all_actors:
    if 'HomeProp' in map(str,a.tags):
        assert actors.destroy_actor(a)
        continue
    p=a.get_actor_location()
    if isinstance(a,u.PlayerStart): a.set_actor_location(V(-115,123,99),False,True)
    if not isinstance(a,u.StaticMeshActor): continue
    label=a.get_actor_label()
    if label.startswith('B_Panel') and p.x==-7 and p.y==245:
        assert actors.destroy_actor(a)
    elif label.startswith('B_Door') and p.x<10:
        a.set_actor_location_and_rotation(V(-66,68,0),u.Rotator(roll=0,pitch=0,yaw=90),False,True)
        a.set_actor_enable_collision(False)
    elif label.startswith('B_Chair') and p.x in (82,197):
        a.set_actor_location(V(112 if p.x==82 else 180,454,0),False,True)
    elif label.startswith('B_Plates') and p.x==966:
        a.tags=['HomeStack']
        a.static_mesh_component.set_mobility(u.ComponentMobility.MOVABLE)
    elif label.startswith('B_Tumbler') and p.x in (960,969):
        a.set_actor_location(V(p.x,666 if p.x==960 else 680,88),False,True)
    elif label.startswith('B_Paper'):
        a.static_mesh_component.set_material(0,paper)
    elif label.startswith('B_Television'):
        a.static_mesh_component.set_material(3,lib.load_asset('/Game/Phase1B/Surfaces/M_Marina'))
# Small enclosed landing. Reuse existing wall and floor modules.
for i,(x,y,z,w,d,h,m) in enumerate([
    (-7,25,142,14,78,285,'Sea'),(-7,342,142,14,324,285,'Sea'),(-7,122,251,14,116,68,'Lime'),
    (-107,123,-7,205,266,14,'Stone'),(-107,123,292,205,266,14,'Lime'),
    (-210,123,142,14,266,285,'Sea'),(-107,-7,142,205,14,285,'Lime'),(-107,253,142,205,14,285,'Lime')]):
    put('Landing'+str(i),'Panel'+m,x,y,z,0,(w/100,d/100,h/100),True)
put('Meena','Meena',876,401,0,180)
put('Selva','Selva',215,63,0,90)
put('Ravi','RaviSit',363,112,0,175)
put('Arun','Arun',441,354,0,40)
put('Sleep','ArunRest',816,-72,75,0)
put('MeenaSeat','MeenaSit',339,222,0,58)
put('SelvaSeat','SelvaSit',188,103,0,200)
put('RaviSeat','RaviSit',374,87,0,-32)
put('Portrait','Portrait',139,487,167,90)
put('Box','FirstAid',943,24,57)
put('Wire','Charger',253,420,79)
put('Veg','Bowl',964,594,88)
put('Prep','Board',967,515,88)
put('Cut','Chopped',967,515,88)
put('Hand','Hand',0,0,-200,0,(.72,.72,.72))
put('Mat','PanelIndigo',289,145,1,0,(1.47,1.18,.012))
for i,(x,y) in enumerate([(298,169),(253,116),(312,121),(250,167)]):
    put('Meal'+str(i),'Meal',x,y,2)
actors.set_selected_level_actors([])
assert levels.save_current_level()
reg=u.AssetRegistryHelpers.get_asset_registry()
reg.wait_for_completion()
options=u.AssetRegistryDependencyOptions(include_hard_package_references=True)
seen=set()
def visit(path):
    if path in seen:return
    seen.add(path)
    for ref in reg.get_dependencies(path,options) or []:
        k=str(ref)
        if k.startswith(('/Game/','/Engine/')):
            assert lib.does_asset_exist(k),k
            if k.startswith('/Game/'):visit(k)
visit(level)
u.log('HOME_AUTHORED checked=%d missing=0 meshes=%d'%(len(seen),len(meshes)))
