"""Import the new shared skeleton and portrait in isolation."""
from pathlib import Path
import unreal as u, shutil
root=Path(__file__).resolve().parents[2]
assert Path(u.Paths.convert_relative_path_to_full(u.Paths.get_project_file_path())).resolve()==root/'Main01.uproject'
assert shutil.disk_usage(root).free>16*2**30
src=root/'ArtSource/Phase4B'
dest='/Game/Signal4A/Human'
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
for name in ('Mani','Ravi','Selva','Arun','Karthik','Hands','Shawl','Veshti','Sari'):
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
mp=u.MaterialProperty
def setp(obj,**kw):
    for k,v in kw.items(): obj.set_editor_property(k,v)
    return obj
def graph(name,**kw):
    global mat
    path=dest+'/'+name
    mat=lib.load_asset(path) if lib.does_asset_exist(path) else u.AssetToolsHelpers.get_asset_tools().create_asset(name,dest,u.Material,u.MaterialFactoryNew())
    mel.delete_all_material_expressions(mat)
    setp(mat,**kw)
def node(cls,x=-800,y=0,**kw):
    return setp(mel.create_material_expression(mat,getattr(u,'MaterialExpression'+cls),x,y),**kw)
def custom(code,inputs,n=3,x=-320,y=0):
    args=[setp(u.CustomInput(),input_name=k) for k in inputs]
    c=node('Custom',x,y,code=code,inputs=args,output_type=getattr(u.CustomMaterialOutputType,'CMOT_FLOAT'+str(n)))
    for k,v in inputs.items():
        a,b=v if isinstance(v,tuple) else (v,'')
        assert mel.connect_material_expressions(a,b,c,k),k
    return c
def scalar(k,i,v=0):
    return node('ScalarParameter',-1100,i*175,parameter_name=k,default_value=v)
def link(exp,p):
    assert mel.connect_material_property(exp,'',p)
def finish():
    mel.recompile_material(mat)
    assert lib.save_loaded_asset(mat,False)
    u.log('SIGNAL saved '+mat.get_path_name())

graph('M_Cast',used_with_skeletal_mesh=True)
fabric=node('TextureSample',-880,-380,texture=lib.load_asset('/Game/Signal4A/Human/Surfaces/T_Cloth'))
power=scalar('Possession',0)
link(custom("""
float value=dot(Dye,float3(.28,.6,.12));
float hair=1-smoothstep(.014,.047,value);
float skin=saturate((Dye.r-Dye.b)*5.)*smoothstep(.045,.12,value);
float3 cloth=Dye*float3(.91,.98,.95);
float3 flesh=Dye*float3(1.05,.98,.96);
cloth=lerp(cloth,cloth.brg,Resident); return lerp(lerp(cloth,flesh,skin),Dye*.81,hair)*lerp(float3(1,1,1),float3(.66,1.02,.92),Possession);
""",dict(Dye=(fabric,'RGB'),Possession=power,Resident=scalar('Resident',3))),mp.MP_BASE_COLOR)
link(node('Constant',-300,400,r=.84),mp.MP_ROUGHNESS)
link(custom("""
return (round(P*1.4)/1.4-P)*Amount;
""",dict(P=node('WorldPosition',-840,510),Amount=scalar('Instability',2)),y=600),mp.MP_WORLD_POSITION_OFFSET)
finish()



