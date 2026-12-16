"""Author only the new map. Reuse the previous audited FBX settings."""
from pathlib import Path
import json,shutil,unreal as u
root=Path(__file__).resolve().parents[2]
assert shutil.disk_usage(root).free>16*2**30
assert Path(u.Paths.convert_relative_path_to_full(u.Paths.get_project_file_path())).resolve()==root/'Main01.uproject'
src=root/'Saved/Phase1C1'
dest='/Game/Phase1C1'
level=dest+'/L_Monsoon'
lib=u.EditorAssetLibrary
tools=u.AssetToolsHelpers.get_asset_tools()
mel=u.MaterialEditingLibrary
levels=u.get_editor_subsystem(u.LevelEditorSubsystem)
actors=u.get_editor_subsystem(u.EditorActorSubsystem)
editor=u.get_editor_subsystem(u.UnrealEditorSubsystem)
if not lib.does_asset_exist(level):
    copy=lib.duplicate_asset('/Game/Phase1C/L_DeadAir',level)
    assert copy and copy.get_path_name()==level+'.L_Monsoon'
    assert levels.save_current_level() if editor.get_editor_world()==copy else lib.save_loaded_asset(copy,False)
if editor.get_editor_world().get_path_name()!=level+'.L_Monsoon':
    assert levels.load_level(level)
assert editor.get_editor_world().get_path_name()==level+'.L_Monsoon'
all_actors=actors.get_all_level_actors()
director=next(a for a in all_actors if isinstance(a,u.BroadcastDirector))
assert len(director.get_editor_property('bindings'))>=20
director.set_editor_property('tags',['Monsoon'])
def functions(file,start,stop):
    text=(root/'Tools'/file).read_text()
    exec(text[text.index(start):text.index(stop,text.index(start))],globals())
functions('Phase1B/import_assets.py','def setp','def material')
functions('Phase1C/author.py','def import_file','def feed')
sounds=dict(director.get_editor_property('sounds'))
for k in json.loads((src/'Audio/manifest.json').read_text()):
    sounds[u.Name(k)]=import_file(src/'Audio'/(k+'.wav'),'S_'+k)
director.set_editor_property('sounds',sounds)
colors=dict(Mist=(.32,.55,.81),Far=(.17,.33,.53),Middle=(.078,.17,.29),
            Plaster=(.064,.115,.172),Teal=(.034,.106,.132),Band=(.121,.19,.263),
            Shade=(.019,.044,.076),Black=(.006,.013,.023),Glow=(3.1,1.48,.48),
            Amber=(.89,.52,.24),Wet=(.037,.078,.102),LeafDark=(.005,.035,.031),
            LeafBlue=(.014,.071,.073),RainSilver=(.49,.78,.98),Glass=(.31,.53,.69))
materials={}
for k,c in colors.items():
    path=dest+'/Surfaces/M_'+k
    mat=lib.load_asset(path) if lib.does_asset_exist(path) else tools.create_asset('M_'+k,dest+'/Surfaces',u.Material,u.MaterialFactoryNew())
    mel.delete_all_material_expressions(mat)
    def value(rgb,y,prop):
        exp=mel.create_material_expression(mat,u.MaterialExpressionConstant3Vector,-380,y)
        setp(exp,constant=u.LinearColor(*rgb,1))
        assert mel.connect_material_property(exp,'',prop)
    mp=u.MaterialProperty
    value(c,0,mp.MP_EMISSIVE_COLOR)
    value(tuple(min(1,v*2) for v in c),180,mp.MP_BASE_COLOR)
    rough=mel.create_material_expression(mat,u.MaterialExpressionConstant,-380,410)
    setp(rough,r=.12 if k in ['Wet','Glass','Band'] else .48)
    assert mel.connect_material_property(rough,'',mp.MP_ROUGHNESS)
    mel.recompile_material(mat)
    assert lib.save_loaded_asset(mat,False)
    materials[k]=mat
meshes={}
for name,spec in json.loads((src/'models.json').read_text()).items():
    mesh=ingest(src/('SM_'+name+'.fbx'))
    for i,slot in enumerate(mesh.get_editor_property('static_materials')):
        k=str(slot.get_editor_property('material_slot_name'))
        mat=materials.get(k) or lib.load_asset('/Game/Phase1B/Surfaces/M_'+k)
        assert mat and k in spec['slots'],k
        mesh.set_material(i,mat)
    assert lib.save_loaded_asset(mesh,False)
    meshes[name]=mesh
placed={a.get_actor_label():a for a in all_actors}
def put(key,name,x,y,z,yaw=0,scale=1,tag=''):
    label='M_'+key
    pos=u.Vector(x,y,z)
    a=placed.get(label) or actors.spawn_actor_from_class(u.StaticMeshActor,pos)
    a.set_actor_label(label)
    setp(a,tags=[tag] if tag else [])
    comp=a.static_mesh_component
    comp.set_mobility(u.ComponentMobility.MOVABLE)
    comp.set_static_mesh(meshes[name])
    comp.set_collision_enabled(u.CollisionEnabled.NO_COLLISION)
    comp.set_cast_shadow(not tag)
    a.set_actor_location_and_rotation(pos,u.Rotator(roll=0,pitch=0,yaw=yaw),False,True)
    a.set_actor_scale3d(u.Vector(*((scale,)*3 if isinstance(scale,(float,int)) else scale)))
    return a
def street(i,x,y,yaw):
    def place(key,name,d,h,z=0,scale=1,tag='Exterior'):
        dx,dy={-90:(h,-d),0:(d,h),90:(-h,d)}[yaw]
        put(str(i)+key,name,x+dx,y+dy,z,yaw,scale,tag)
    for name in ['Street','Horizon','District']:
        place(name,name,0,0,tag='Detail' if name=='District' else 'Exterior')
    for j,(d,l) in enumerate([(842,-489),(1154,536),(1340,-1370),(830,1380)]):
        place('Block'+str(j),'Terrace'+str((i+j)%3),d,l)
    place('Crown','Coconut',440,-210,tag='Palm')
    place('FarPalm','Coconut',689,387,-105,.86,'Palm')
street(0,450,-217,-90)
street(1,1017,245,0)
street(2,702,700,90)
for i,(x,y,yaw) in enumerate([(237,-7,-90),(701,-218,-90),(1017,245,0),(702,700,90)]):
    for j,(name,d) in enumerate([('Trickle',9),('Squall',34),('Squall',202)]):
        dx,dy={-90:(0,-d),0:(d,0),90:(0,d)}[yaw]
        put('Rain%d%d'%(i,j),name,x+dx,y+dy,159,yaw,1,['Bead','RainA','RainB'][j])
for a in all_actors:
    if not isinstance(a,u.StaticMeshActor) or not a.get_actor_label().startswith('B_'): continue
    c=a.static_mesh_component
    n=c.static_mesh.get_name()
    p=a.get_actor_location()
    if n in ['SM_PanelRain','SM_RainFigure','SM_Palm','SM_Curtain']:
        a.set_actor_hidden_in_game(True)
        c.set_cast_shadow(False)
        if n=='SM_Palm': put(a.get_actor_label(),'Fern',p.x,p.y,p.z,p.x%180,.61 if p.y==201 else 1)
        if n=='SM_Curtain': put(a.get_actor_label(),'Gather',p.x,p.y,p.z,-90,(1,1,1))
    if n=='SM_Chair' and p.x in (82,406,813):
        c.set_material(0,lib.load_asset('/Game/Phase1B/Surfaces/M_Teak'))
put('Counterpane','Kantha',895,-73,0)
put('School','Homework',354,451,78,-26)
put('Souvenirs','Frames',312,489,169,90)
put('Shelf','Shelf',309,489,122,90)
put('Family','Frames',1009,74,167,0,.73)
put('Letters','Shelf',106,1,144,-90,.72)
for j,(x,y,yaw) in enumerate([(528,399,0),(528,83,0),(314,488,90),(433,2,-90),(995,-209,-90)]):
    put('Wear'+str(j),'Scuff',x,y,9,yaw)
assert levels.save_current_level()
reg=u.AssetRegistryHelpers.get_asset_registry()
reg.wait_for_completion()
options=u.AssetRegistryDependencyOptions(include_hard_package_references=True)
missing=[]
for asset in lib.list_assets(dest,recursive=True):
    for ref in reg.get_dependencies(asset.split('.')[0],options) or []:
        if str(ref).startswith(('/Game/','/Engine/')) and not lib.does_asset_exist(str(ref)): missing.append(str(ref))
assert not missing,missing
u.log('PHASE1C_AUTHORED monsoon meshes=%d sounds=%d direct missing=0'%(len(meshes),len(sounds)))
