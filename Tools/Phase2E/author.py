"""Derive a separate post-death apartment from Iravu."""
from pathlib import Path
import unreal as u, shutil
root=Path(__file__).resolve().parents[2]
assert Path(u.Paths.convert_relative_path_to_full(u.Paths.get_project_file_path())).resolve()==root/'Main01.uproject'
assert shutil.disk_usage(root).free>16*2**30
src=root/'ArtSource/Phase2E'
dest='/Game/Echo'
lib=u.EditorAssetLibrary
tools=u.AssetToolsHelpers.get_asset_tools()
actors=u.get_editor_subsystem(u.EditorActorSubsystem)
levels=u.get_editor_subsystem(u.LevelEditorSubsystem)
mel=u.MaterialEditingLibrary
common=(root/'Tools/Phase1B/import_assets.py').read_text()
exec(common[common.index('def setp'):common.index('def material')])
mats={}
for k,rgb in dict(Soot=(.006,.005,.009),Mist=(.41,.49,.46),Ivory=(.55,.47,.34),Rust=(.22,.025,.02),Gaze=(.85,.77,.59)).items():
    name='M_'+k
    path=dest+'/'+name
    m=lib.load_asset(path) if lib.does_asset_exist(path) else tools.create_asset(name,dest,u.Material,u.MaterialFactoryNew())
    mel.delete_all_material_expressions(m)
    v=mel.create_material_expression(m,u.MaterialExpressionConstant3Vector,-280,0)
    setp(v,constant=u.LinearColor(*rgb,1))
    assert mel.connect_material_property(v,'',u.MaterialProperty.MP_EMISSIVE_COLOR if k=='Gaze' else u.MaterialProperty.MP_BASE_COLOR)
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
    director.tags=['Home','Monsoon','Evening','Cast','Ritual','Echo']
    director.set_editor_property('sounds',{**dict(director.get_editor_property('sounds')),**sounds})
    chair=False
    for actor in placed:
        tags=list(map(str,actor.tags))
        if 'EchoSpawn' in tags:
            actors.destroy_actor(actor)
            continue
        p=actor.get_actor_location()
        if actor.get_actor_label().startswith('B_Chair') and abs(p.x-304)<1 and abs(p.y-337)<1:
            actor.tags=['EchoProp','HallChair','ProtectPath']
            actor.static_mesh_component.set_mobility(u.ComponentMobility.MOVABLE)
            chair=True
        if 'Curtain' in tags and p.x<400:
            actor.tags=['EchoProp','Drape']+[x for x in tags if x not in ['EchoProp','Drape']]
    assert chair
    def put(key,mesh,x=0,y=0,z=-400,extra=()):
        a=actors.spawn_actor_from_class(u.StaticMeshActor,u.Vector(x,y,z))
        a.set_actor_label('Echo_'+key)
        a.tags=['EchoProp',key,'EchoSpawn']+list(extra)
        c=a.static_mesh_component
        c.set_mobility(u.ComponentMobility.MOVABLE)
        c.set_static_mesh(mesh)
        c.set_collision_profile_name('NoCollision')
        a.set_actor_hidden_in_game(z<0)
        return a
    for n in ['Visitor','Watcher']:put(n,meshes[n])
    put('Leaf',meshes['Leaf'],934,473,45)
    def kit(key,mesh,x,y,z,yaw=0):
        a=put(key,lib.load_asset('/Game/Phase1B/Meshes/SM_'+mesh),x,y,z)
        a.set_actor_rotation(u.Rotator(yaw=yaw),True)
        return a
    kit('Copper','Tumbler',360,463,79)
    kit('Water','Tumbler',962,615,89)
    kit('Drop','Plates',978,639,143)
    kit('Glide','Tin',327,392,80)
    kit('Family','Print',118,485,230,90)
    kit('Seat','Chair',87,360,0,147)
    kit('Latch','Switch',518,319,128,0)
    for k,x,y in [('PaneHall',237,1),('PaneEnd',1008,245),('PaneKitchen',701,689),('Friend',855,625)]:
        proxy=kit(k,'Tin',x,y,134)
        proxy.set_actor_scale3d(u.Vector(.001,.001,.001))
    actors.set_selected_level_actors([])
    assert levels.save_current_level()
    return path
level=scene('L_Osai','/Game/Ritual/L_Iravu')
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
u.log('HOME_AUTHORED Echo checked=%d missing=0 sounds=%d'%(len(seen),len(sounds)))
