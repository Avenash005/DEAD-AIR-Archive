"""Editor-only authoring. Save only the Evening packages."""
from pathlib import Path
import json,shutil,unreal as u
root=Path(__file__).resolve().parents[2]
assert Path(u.Paths.convert_relative_path_to_full(u.Paths.get_project_file_path())).resolve()==root/'Main01.uproject'
assert shutil.disk_usage(root).free>16*2**30
src=root/'Saved/Phase2B'
dest='/Game/Evening'
level=dest+'/L_Marina'
lib=u.EditorAssetLibrary
actors=u.get_editor_subsystem(u.EditorActorSubsystem)
levels=u.get_editor_subsystem(u.LevelEditorSubsystem)
tools=u.AssetToolsHelpers.get_asset_tools()
mel=u.MaterialEditingLibrary
mp=u.MaterialProperty
V=u.Vector
if not lib.does_asset_exist(level):
    m=lib.duplicate_asset('/Game/Production/L_Home',level)
    assert m and m.get_path_name()==level+'.L_Marina'
    if u.get_editor_subsystem(u.UnrealEditorSubsystem).get_editor_world()==m: assert levels.save_current_level()
    else: assert lib.save_loaded_asset(m,False)
assert levels.load_level(level)
assert u.get_editor_subsystem(u.UnrealEditorSubsystem).get_editor_world().get_path_name()==level+'.L_Marina'
placed=actors.get_all_level_actors()
director=next(a for a in placed if isinstance(a,u.BroadcastDirector))
director.tags=['Home','Monsoon','Evening']
common=(root/'Tools/Phase1B/import_assets.py').read_text()
exec(common[common.index('def setp'):common.index('def material')])
def load(path):
    a=lib.load_asset(path)
    assert a,path
    return a
def surface(name):
    folder=dest+'/Surfaces'
    path=folder+'/M_'+name
    m=load(path) if lib.does_asset_exist(path) else tools.create_asset('M_'+name,folder,u.Material,u.MaterialFactoryNew())
    mel.delete_all_material_expressions(m)
    return m
def save(m):
    mel.recompile_material(m)
    assert lib.save_loaded_asset(m,False)
    return m
def custom(m,source,output,key,code,width=3):
    exp=mel.create_material_expression(m,u.MaterialExpressionCustom,-300,30)
    arg=u.CustomInput()
    setp(arg,input_name=key)
    setp(exp,inputs=[arg],code=code,output_type=getattr(u.CustomMaterialOutputType,'CMOT_FLOAT'+str(width)))
    assert mel.connect_material_expressions(source,output,exp,key),key
    return exp
def channel(n,k):
    assert mel.connect_material_property(n,'',k)
def texture(name):
    path=dest+'/Surfaces/T_'+name
    t=load(path) if lib.does_asset_exist(path) and name!='Limewash' else ingest(src/('T_'+name+'.png'))
    setp(t,filter=u.TextureFilter.TF_NEAREST)
    lib.save_loaded_asset(t,False)
    return t
# After-tonemap quantization. UI draws later. Distortion has a bounded static offset.
def look(i):
    mat=surface(['Clean','Classic','Distorted'][i])
    setp(mat,material_domain=u.MaterialDomain.MD_POST_PROCESS)
    node=mel.create_material_expression(mat,u.MaterialExpressionSceneTexture,-690,0)
    setp(node,scene_texture_id=u.SceneTextureId.PPI_POST_PROCESS_INPUT0)
    code="""
float3 c = Pic.rgb;
float2 p = floor(Parameters.SvPosition.xy);
float2 a = fmod(p,2.0), b = fmod(floor(p/2.0),2.0);
float order = (4*(2*a.x+3*a.y-4*a.x*a.y)+(2*b.x+3*b.y-4*b.x*b.y)-7.5)/16;
"""
    if i==2:
        code+="""
float2 uv=GetViewportUV(Parameters);
float2 d=uv-.5;
uv+=d*(dot(d,d)-.28)*.029;
uv.x+=sin(floor(uv.y*162)*1.4)*.00064;
c=SceneTextureLookup(ViewportUVToSceneTextureUV(saturate(uv),14),14,false).rgb;
"""
    code+="""
float levels=LEVEL;
float l=dot(c,float3(.26,.62,.12));
c=lerp(l.xxx,c,SAT);
c=c*float3(1.015,.985,.96)+float3(.009,.018,.032)*(1-saturate(l*3));
return saturate(floor(max(c,0)*levels+.5+order*STRENGTH)/levels);
""".replace('LEVEL',str([63,31,23][i])).replace('SAT',str([.93,.86,.74][i])).replace('STRENGTH',str([.42,.88,.98][i]))
    channel(custom(mat,node,'Color','Pic',code),mp.MP_EMISSIVE_COLOR)
    return save(mat)
looks=[look(i) for i in range(3)]
materials={}
for name in ('Mail','Friends','Reed','Tank','Oxide','Ceramic','Limewash','Patina','Crack','Stain'):
    m=surface(name)
    tex=mel.create_material_expression(m,u.MaterialExpressionTextureSample,-180,0)
    setp(tex,texture=texture(name))
    if name in ('Oxide','Ceramic','Limewash'):
        pos=mel.create_material_expression(m,u.MaterialExpressionWorldPosition,-690,0)
        uv={'Oxide':'return P.xy/168.0;','Ceramic':'return P.yz/75.0;',
            'Limewash':'return float2(P.x+P.y,P.z)/155.0;'}[name]
        assert mel.connect_material_expressions(custom(m,pos,'','P',uv,2),'',tex,'UVs')
    assert mel.connect_material_property(tex,'RGB',mp.MP_BASE_COLOR)
    rough=mel.create_material_expression(m,u.MaterialExpressionConstant,-220,260)
    setp(rough,r=.54 if name=='Oxide' else .82)
    channel(rough,mp.MP_ROUGHNESS)
    materials[name]=save(m)
# A replaceable texture and a separate lens response. No changes to cabinet materials.
m=surface('Receiver')
setp(m,shading_model=u.MaterialShadingModel.MSM_UNLIT)
uv=mel.create_material_expression(m,u.MaterialExpressionTextureCoordinate,-810,0)
lens=custom(m,uv,'','Coords','float2 d=Coords-.5; return .5+d*(.943+.27*dot(d,d));',2)
sample=mel.create_material_expression(m,u.MaterialExpressionTextureSampleParameter2D,-110,0)
setp(sample,texture=load('/Game/Phase1B/Surfaces/T_Marina'),parameter_name='Programme')
assert mel.connect_material_expressions(lens,'',sample,'UVs')
crt=custom(m,sample,'RGB','Broadcast','''
float2 v=Parameters.TexCoords[0].xy;
float2 d=abs(v-.5);
float corner=1-smoothstep(.064,.084,length(max(d-.418,0)));
float scan=.85+.15*cos(6.28318*v.y*49);
return (.045+Broadcast*float3(3.85,5.1,5.9))*scan*corner*(1-.65*dot(d,d));''')
channel(crt,mp.MP_EMISSIVE_COLOR)
feeds=list(director.get_editor_property('feeds'))[:4]
feeds[1]=save(m)
director.set_editor_property('feeds',feeds+looks)
meshes={}
for name in json.loads((src/'extras.json').read_text()):
    path=dest+'/Meshes/SM_'+name
    mesh=load(path) if lib.does_asset_exist(path) else ingest(src/('SM_'+name+'.fbx'))
    for i,slot in enumerate(mesh.get_editor_property('static_materials')):
        k=str(slot.get_editor_property('material_slot_name'))
        if k=='Daily': mat=materials['Friends' if name=='Friends' else 'Mail']
        elif k=='Mat': mat=materials['Reed']
        elif name=='RainLines': mat=load('/Game/Phase1C1/Surfaces/M_RainSilver')
        elif k in ('Plum','Hair','Jade','Red','Turmeric','Denim'): mat=load('/Game/Production/Surfaces/M_'+k)
        else: mat=load('/Game/Phase1B/Surfaces/M_'+k)
        mesh.set_material(i,mat)
    assert lib.save_loaded_asset(mesh,False)
    meshes[name]=mesh
def put(key,name,x,y,z,yaw=0,tags=(),hidden=False,scale=1):
    a=actors.spawn_actor_from_class(u.StaticMeshActor,V(x,y,z),u.Rotator(roll=0,pitch=0,yaw=yaw))
    a.set_actor_label('Marina_'+key)
    a.tags=['EveningProp',key]+list(tags)
    a.static_mesh_component.set_mobility(u.ComponentMobility.MOVABLE)
    a.static_mesh_component.set_static_mesh(meshes[name])
    a.static_mesh_component.set_collision_profile_name('NoCollision')
    a.set_actor_scale3d(V(scale,scale,scale))
    a.set_actor_hidden_in_game(hidden)
    return a
critical={b.get_editor_property('target') for b in director.get_editor_property('bindings') if str(b.get_editor_property('role')) in ['TV','News','Phone','Fuse','Door','Exit']}
for a in placed:
    label=a.get_actor_label()
    if label.startswith('Marina_'):
        assert actors.destroy_actor(a)
        continue
    if isinstance(a,u.PointLight):
        power={'B_Corridor_':24,'B_Living_':58,'B_Window_':82,'B_Stove_':54,'B_Telecast_':11}
        for key,v in power.items():
            if label.startswith(key):setp(a.get_component_by_class(u.PointLightComponent),intensity=v)
    if not isinstance(a,u.StaticMeshActor):continue
    c=a.static_mesh_component
    if not c.static_mesh:continue
    n=c.static_mesh.get_name()[3:]
    tags=set(map(str,a.tags))
    p=a.get_actor_location()
    if n in ['PanelOxide','PanelTile','PanelLime']:
        c.set_material(0,materials[dict(PanelOxide='Oxide',PanelTile='Ceramic',PanelLime='Limewash')[n]])
    if label=='Home_Portrait':
        c.set_static_mesh(meshes['Friends'])
        tags.add('Photo')
    if label=='Home_Mat':c.set_static_mesh(meshes['Reed'])
    if n=='Paper' and p.x<400:
        c.set_static_mesh(meshes['Edition'])
        c.set_material(0,materials['Mail'])
        c.set_collision_profile_name('NoCollision')
        tags.add('Headline')
    if n=='Television': c.set_material(3,feeds[1])
    if n=='Print' and p.x>900:c.set_material(3,materials['Tank'])
    if n=='VHS' and p.x==311:a.set_actor_location(V(293,462,78),False,True)
    if n=='Gather':tags.add('Curtain')
    if n=='Fan':
        c.set_mobility(u.ComponentMobility.MOVABLE)
        c.set_collision_profile_name('NoCollision')
        tags.add('Spinning')
    if n in ('Tube','Lamp','Television'):tags.add('Emitter')
    if n in ('Chair','Kudam','Pot','Plates','Tin','Pillow','Tumbler','Radio','Friends') or 'Photo' in tags:
        tags.add('Movable')
        if n!='Chair':tags.add('Floatable')
        if n in ('Tin','Pillow','Tumbler'):tags.add('Throwable')
    if a in critical or 'HomeStack' in tags or tags.intersection(['Prep','Box','Veg','Mat','Wire','Hand','Photo']):
        tags.add('Critical')
    if n in ('Door','Table','Cot','Almirah','Grille') or n.startswith('Panel'):tags.add('ProtectPath')
    if not tags.intersection(['Movable','Critical','ProtectPath']):tags.add('Fixed')
    # HomeProp keys must remain at tags[1].
    a.tags=list(a.tags)+sorted(tags-set(map(str,a.tags)))
put('Shoes','Chappals',39,192,1,-18,['Fixed'])
put('Veshti','Laundry',844,-119,68,14,['Movable'])
put('Dabba','Tiffin',965,459,88,-6,['Movable'])
put('KitchenRack','Ladles',999,478,145,0,['Floatable'])
put('LastSnack','Leftovers',324,435,78,17,['Movable'])
put('TVGuide','Remote',488,50,67,-8,['Movable'])
put('Jug','Water',958,289,0,-9,['Fixed'])
put('Chai','Tray',309,390,78,18,['Movable','Breakable'])
put('Pieces','TrayBroken',309,390,78,18,['Damaged'],True)
for i in range(5): put('Face'+str(i),'Scribble',112+i*13.55,482,173,90,['Overlay'],True)
for i,(x,y,z,yaw) in enumerate([(402,488,11,90),(528,399,10,0),(130,2,10,-90),(1009,59,13,0),(856,167,9,-90),(2,253,11,180)]):
    put('Wear'+str(i),'Flakes',x,y,z,yaw,['Fixed'])
for i,(x,y,yaw) in enumerate([(237,-19,-90),(701,-229,-90),(1028,245,0),(702,711,90)]):
    rain=put('Shower'+str(i),'RainLines',x,y,158,yaw,['RainB'])
    rain.static_mesh_component.set_cast_shadow(False)
landing=actors.spawn_actor_from_class(u.PointLight,V(-85,140,206))
landing.set_actor_label('Marina_Landing')
landing.tags=['LandingGlow']
lamp=landing.get_component_by_class(u.PointLightComponent)
lamp.set_mobility(u.ComponentMobility.MOVABLE)
setp(lamp,intensity_units=u.LightUnits.CANDELAS,intensity=19,attenuation_radius=370,cast_shadows=True)
lamp.set_light_color(u.LinearColor(.97,.71,.39,1),True)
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
u.log('HOME_AUTHORED Evening checked=%d missing=0 meshes=%d'%(len(seen),len(meshes)))
