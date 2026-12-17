"""Import the shared rig, then derive two independent maps from Marina."""
from pathlib import Path
import unreal as u, shutil
root=Path(__file__).resolve().parents[2]
assert Path(u.Paths.convert_relative_path_to_full(u.Paths.get_project_file_path())).resolve()==root/'Main01.uproject'
assert shutil.disk_usage(root).free>16*2**30
src=root/'ArtSource/Phase2D'
dest='/Game/Ritual'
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
for name in ('Mani','Ravi','Selva','Arun','Karthik','Hands'):
    path=dest+'/'+name
    if not lib.does_asset_exist(path) or not lib.does_asset_exist(dest+('/Hands_Skeleton' if name=='Hands' else '/Mani_Skeleton')):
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
    if name in ('Mani','Hands'):assert lib.save_loaded_asset(m.skeleton,False)
    assert name=='Hands' or m.skeleton==skeleton
    slots=m.materials
    assert len(slots)==1
    slot=slots[0]
    setp(slot,material_interface=cloth)
    slots[0]=slot
    setp(m,materials=slots)
    lib.save_loaded_asset(m,False)
    cast[name]=m
mats={'Daily':surface('Spirit'),'Warning':surface('Warning')}
for k,rgb in dict(Coal=(.018,.009,.006),Blood=(.33,.001,.002),Ember=(5,1.4,.09)).items():
    name='M_'+k
    path=dest+'/'+name
    m=lib.load_asset(path) if lib.does_asset_exist(path) else tools.create_asset(name,dest,u.Material,u.MaterialFactoryNew())
    mel.delete_all_material_expressions(m)
    v=mel.create_material_expression(m,u.MaterialExpressionConstant3Vector,-280,0)
    setp(v,constant=u.LinearColor(*rgb,1))
    assert mel.connect_material_property(v,'',u.MaterialProperty.MP_EMISSIVE_COLOR if k=='Ember' else u.MaterialProperty.MP_BASE_COLOR)
    mel.recompile_material(m)
    assert lib.save_loaded_asset(m,False)
    mats[k]=m
meshes={}
for file in sorted(src.glob('SM_*.fbx')):
    mesh=ingest(file)
    for i,slot in enumerate(mesh.get_editor_property('static_materials')):
        k=str(slot.get_editor_property('material_slot_name'))
        mat=mats.get(k) or lib.load_asset(('/Game/Production' if k=='Red' else '/Game/Phase1B')+'/Surfaces/M_'+k)
        assert mat,k
        mesh.set_material(i,mat)
    assert lib.save_loaded_asset(mesh,False)
    meshes[file.stem[3:]]=mesh
common=(root/'Tools/Phase1C/author.py').read_text()
exec(common[common.index('def import_file'):common.index('def feed')])
sounds={u.Name(f.stem):import_file(f,'S_'+f.stem) for f in sorted(src.glob('*.wav'))}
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
    director.tags=['Home','Monsoon','Evening','Cast','Ritual']+(['Studio'] if key=='L_Five' else [])
    director.set_editor_property('sounds',{**dict(director.get_editor_property('sounds')),**sounds})
    director.set_editor_property('feeds',list(director.get_editor_property('feeds'))[:7]+[mats['Warning']])
    for a in placed:
        tags=list(map(str,a.tags))
        if 'RitualProp' in tags:
            actors.destroy_actor(a)
            continue
        if isinstance(a,u.StaticMeshActor) and ('Movable' in tags or 'Overlay' in tags or 'Headline' in tags or a.get_actor_label().startswith('B_Door')):
            a.static_mesh_component.set_mobility(u.ComponentMobility.MOVABLE)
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
    def put(key,mesh,x=0,y=0,z=-400,extra=()):
        a=actors.spawn_actor_from_class(u.StaticMeshActor,u.Vector(x,y,z))
        a.set_actor_label('Iravu_'+key)
        a.tags=['RitualProp',key]+list(extra)
        c=a.static_mesh_component
        c.set_mobility(u.ComponentMobility.MOVABLE)
        c.set_static_mesh(mesh)
        c.set_collision_profile_name('NoCollision')
        a.set_actor_hidden_in_game(z<0)
        return a
    for n,m in meshes.items():
        if n=='China':put(n,m,371,440,79,('Movable','Breakable'))
        else:put(n,m)
    for i in range(14):put('Spark'+str(i),meshes['Flame'])
    for n,x,y,z in [('Pillow',77,386,9),('Plates',367,394,78),('Tumbler',340,456,78)]:
        put('Loose'+n,lib.load_asset('/Game/Phase1B/Meshes/SM_'+n),x,y,z,('Movable','Throwable','Floatable'))
    put('Print',lib.load_asset('/Game/Phase1B/Meshes/SM_Print'),525,349,170,('Movable','Floatable','Falling')).set_actor_rotation(u.Rotator(yaw=180),True)
    actors.set_selected_level_actors([])
    assert levels.save_current_level()
    return path
level=scene('L_Iravu','/Game/Evening/L_Marina')
lab=scene('L_Five',level)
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
