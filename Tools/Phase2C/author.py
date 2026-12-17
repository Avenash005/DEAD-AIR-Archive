"""Import the shared rig, then derive two independent maps from Marina."""
from pathlib import Path
import unreal as u, shutil
root=Path(__file__).resolve().parents[2]
assert Path(u.Paths.convert_relative_path_to_full(u.Paths.get_project_file_path())).resolve()==root/'Main01.uproject'
assert shutil.disk_usage(root).free>16*2**30
src=root/'ArtSource/Phase2C'
dest='/Game/Cast'
lib=u.EditorAssetLibrary
tools=u.AssetToolsHelpers.get_asset_tools()
actors=u.get_editor_subsystem(u.EditorActorSubsystem)
levels=u.get_editor_subsystem(u.LevelEditorSubsystem)
mel=u.MaterialEditingLibrary
common=(root/'Tools/Phase1B/import_assets.py').read_text()
exec(common[common.index('def setp'):common.index('def material')])
def surface(key):
    tex=ingest(src/('T_'+key+'.png'))
    setp(tex,filter=u.TextureFilter.TF_NEAREST)
    lib.save_loaded_asset(tex,False)
    name='M_'+key
    path=dest+'/'+name
    m=lib.load_asset(path) if lib.does_asset_exist(path) else tools.create_asset(name,dest,u.Material,u.MaterialFactoryNew())
    mel.delete_all_material_expressions(m)
    n=mel.create_material_expression(m,u.MaterialExpressionTextureSample,-350,0)
    setp(n,texture=tex)
    assert mel.connect_material_property(n,'RGB',u.MaterialProperty.MP_BASE_COLOR)
    if key=='Cloth':setp(m,used_with_skeletal_mesh=True)
    mel.recompile_material(m)
    assert lib.save_loaded_asset(m,False)
    return m
cloth=surface('Cloth')
photo=surface('Beach')
skeleton=None
cast={}
for name in ('Meena','Ravi','Selva','Arun','Karthik','Hands'):
    path=dest+'/'+name
    if not lib.does_asset_exist(path) or not lib.does_asset_exist(dest+('/Hands_Skeleton' if name=='Hands' else '/Meena_Skeleton')):
        task=u.AssetImportTask()
        ui=u.FbxImportUI()
        setp(ui,automated_import_should_detect_type=False,import_mesh=True,import_as_skeletal=True,
             mesh_type_to_import=u.FBXImportType.FBXIT_SKELETAL_MESH,import_materials=False,import_textures=False,
             import_animations=False,create_physics_asset=False)
        if skeleton and name!='Hands':setp(ui,skeleton=skeleton)
        setp(task,filename=str(src/(name+'.fbx')),destination_path=dest,automated=True,replace_existing=True,save=True,options=ui)
        tools.import_asset_tasks([task])
        u.log('CAST imported '+str(task.imported_object_paths))
    m=lib.load_asset(path)
    assert isinstance(m,u.SkeletalMesh),name
    assert m.skeleton,name
    if not skeleton:skeleton=m.skeleton
    if name in ('Meena','Hands'):assert lib.save_loaded_asset(m.skeleton,False)
    assert name=='Hands' or m.skeleton==skeleton
    slots=m.materials
    assert len(slots)==1
    slot=slots[0]
    setp(slot,material_interface=cloth)
    slots[0]=slot
    setp(m,materials=slots)
    lib.save_loaded_asset(m,False)
    cast[name]=m
def scene(key,base):
    path=dest+'/'+key
    if not lib.does_asset_exist(path):
        m=lib.duplicate_asset(base,path)
        assert m and m.get_path_name()==path+'.'+key
        if u.get_editor_subsystem(u.UnrealEditorSubsystem).get_editor_world()==m:assert levels.save_current_level()
        else:assert lib.save_loaded_asset(m,False)
    assert levels.load_level(path)
    assert u.get_editor_subsystem(u.UnrealEditorSubsystem).get_editor_world().get_path_name()==path+'.'+key
    placed=actors.get_all_level_actors()
    director=next(a for a in placed if isinstance(a,u.BroadcastDirector))
    director.tags=['Home','Monsoon','Evening','Cast']+(['Studio'] if key=='L_Rehearsal' else [])
    for a in placed:
        if 'RigSource' in list(map(str,a.tags)): actors.destroy_actor(a)
        elif a.get_actor_label()=='Home_Portrait':
            c=a.static_mesh_component
            i=next(j for j in range(c.get_num_materials()) if c.get_material(j).get_name() in ('M_Friends','M_Beach'))
            c.set_material(i,photo)
    for i,(name,m) in enumerate(cast.items()):
        a=actors.spawn_actor_from_class(u.SkeletalMeshActor,u.Vector(i*90,0,-600))
        a.set_actor_label('Cast_'+name)
        a.tags=['RigSource',name]
        c=a.skeletal_mesh_component
        c.set_skeletal_mesh_asset(m)
        c.set_material(0,cloth)
        c.set_collision_profile_name('NoCollision')
        a.set_actor_hidden_in_game(True)
    actors.set_selected_level_actors([])
    assert levels.save_current_level()
    return path
level=scene('L_Kootam','/Game/Evening/L_Marina')
lab=scene('L_Rehearsal',level)
reg=u.AssetRegistryHelpers.get_asset_registry()
reg.wait_for_completion()
seen=set()
def visit(p):
    if p in seen:return
    seen.add(p)
    for r in reg.get_dependencies(p,u.AssetRegistryDependencyOptions(include_hard_package_references=True)) or []:
        s=str(r)
        if s.startswith(('/Game/','/Engine/')):
            assert lib.does_asset_exist(s),s
            if s.startswith('/Game/'):visit(s)
visit(level)
visit(lab)
u.log('HOME_AUTHORED Cast checked=%d missing=0 rigs=%d'%(len(seen),len(cast)))
