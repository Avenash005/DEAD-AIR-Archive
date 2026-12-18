"""Derive a separate post-death apartment from Osai."""
from pathlib import Path
import unreal as u, shutil
root=Path(__file__).resolve().parents[2]
assert Path(u.Paths.convert_relative_path_to_full(u.Paths.get_project_file_path())).resolve()==root/'Main01.uproject'
assert shutil.disk_usage(root).free>16*2**30
src=root/'ArtSource/Phase2F'
dest='/Game/Line'
lib=u.EditorAssetLibrary
tools=u.AssetToolsHelpers.get_asset_tools()
actors=u.get_editor_subsystem(u.EditorActorSubsystem)
levels=u.get_editor_subsystem(u.LevelEditorSubsystem)
mel=u.MaterialEditingLibrary
common=(root/'Tools/Phase1B/import_assets.py').read_text()
exec(common[common.index('def setp'):common.index('def material')])
mats={}
meshes={}
for file in sorted(src.glob('SM_*.fbx')):
    mesh=ingest(file)
    for i,slot in enumerate(mesh.get_editor_property('static_materials')):
        k=str(slot.get_editor_property('material_slot_name'))
        mat=mats.get(k) or lib.load_asset(('/Game/Production' if k in ('Jade','Turmeric','Red','Plum') else '/Game/Phase1B')+'/Surfaces/M_'+k)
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
    director.tags=['Home','Monsoon','Evening','Cast','Ritual','Echo','Line']
    director.set_editor_property('sounds',{**dict(director.get_editor_property('sounds')),**sounds})
    for actor in placed:
        tags=list(map(str,actor.tags))
        if 'LineSpawn' in tags:actors.destroy_actor(actor)
        if 'Seat' in tags and 'EchoProp' in tags:actor.set_actor_location(u.Vector(97,419,0),False,True)
        if 'EchoProp' in tags and 'Drape' in tags:continue
        if actor.get_actor_label()=='B_Palm_247':
            actor.set_actor_location(u.Vector(318,30,0),False,True)
            u.log('LINE_CONTACT '+actor.get_actor_label()+' '+str(actor.get_actor_location()))
    for b in director.get_editor_property('bindings'):
        if str(b.get_editor_property('role')) in ('Fuse','Phone','Radio'):
            a=b.get_editor_property('target')
            u.log('LINE_BIND '+str(b.get_editor_property('role'))+' '+str(a.get_actor_location()))
    def prop(k,x=0,y=0,z=-500,yaw=0):
        a=actors.spawn_actor_from_class(u.StaticMeshActor,u.Vector(x,y,z))
        a.set_actor_label('Line_'+k)
        a.tags=['EchoProp',k,'LineSpawn','Critical','ProtectPath']
        c=a.static_mesh_component
        c.set_mobility(u.ComponentMobility.MOVABLE)
        c.set_static_mesh(meshes[k])
        c.set_collision_profile_name('NoCollision')
        a.set_actor_rotation(u.Rotator(yaw=yaw),True)
        a.set_actor_hidden_in_game(z<0)
    for k in ('Cradle','Receiver','Flex','Fifty','Rosette'):prop(k)
    prop('Socket',882,188,170,-90)
    prop('Drawer',81,352,41,180)
    prop('KitchenTool',944,552,92,75)
    actors.set_selected_level_actors([])
    assert levels.save_current_level()
    return path
level=scene('L_Minsaram','/Game/Echo/L_Osai')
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
u.log('HOME_AUTHORED Line checked=%d missing=0 sounds=%d'%(len(seen),len(sounds)))
