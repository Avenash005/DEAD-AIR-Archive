"""Unreal Python commandlet. Generate only the isolated Signal4A graphs."""
from pathlib import Path
import unreal as u
import shutil
root=Path(__file__).resolve().parents[2]
assert Path(u.Paths.convert_relative_path_to_full(u.Paths.get_project_file_path())).resolve()==root/'Main01.uproject'
assert shutil.disk_usage(root).free>18*2**30
lib=u.EditorAssetLibrary
mel=u.MaterialEditingLibrary
mp=u.MaterialProperty
dest='/Game/Signal4A'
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

graph('M_Signal',material_domain=u.MaterialDomain.MD_POST_PROCESS)
scene=node('SceneTexture',-850,-300,scene_texture_id=u.SceneTextureId.PPI_POST_PROCESS_INPUT0)
inputs={'Pic':(scene,'Color')}
for i,k in enumerate('Lines ClockSec Shake Warp Grade Curse Analog Steps Dither'.split()):
    inputs[k]=scalar(k,i,360 if k=='Lines' else 31 if k=='Steps' else 0)
link(custom(Path(__file__).with_name('Signal.hlsl').read_text(),inputs),mp.MP_EMISSIVE_COLOR)
finish()

# Original coordinate systems, nearest textures, joint wear and low-frequency seepage.
graph('M_Masonry')
pos=node('WorldPosition',-1500,-330)
inputs=dict(P=pos,Surface=scalar('Surface',0),Wear=scalar('Wear',1),Drift=scalar('Drift',2))
uv=custom("""
float2 v=Surface<.5?float2(P.x+P.y,P.z)/155.:(Surface<1.5?P.xy/168.:P.yz/75.);
v.x+=Drift*.006*sin(floor(v.y*21.)*.71+Drift*3.);
return floor(v*192.)/192.;
""",inputs,2,-800)
tex=node('TextureSampleParameter2D',-510,0,texture=lib.load_asset('/Game/Evening/Surfaces/T_Limewash'),parameter_name='Paint')
assert mel.connect_material_expressions(uv,'',tex,'UVs')
link(custom("""
float2 v=Surface<.5?float2(P.x+P.y,P.z):(Surface<1.5?P.xy:P.yz);
float2 q=floor(v*.44);
float grain=frac(52.982*frac(dot(q,float2(.06711,.005837))));
float tide=sin(v.x*.071+sin(v.x*.33)*.53)+.37*sin(v.x*.82);
float rim=Surface<.5?1-smoothstep(0.,47.,min(abs(P.z-113.),abs(279.-P.z))+8*tide+5*grain):.17;
float stain=saturate(rim*(.64+.36*tide)+.22*grain);
return Base*(1-(.38+Wear*.42)*stain*float3(1,.91,.74));
""",dict(Base=(tex,'RGB'),P=pos,Surface=inputs['Surface'],Wear=inputs['Wear']),x=-190),mp.MP_BASE_COLOR)
link(node('Constant',-190,360,r=.81),mp.MP_ROUGHNESS)
finish()

# Poseable meshes all use the existing 8 x 8 palette. Never move the ordinary rig.
graph('M_Cast',used_with_skeletal_mesh=True)
fabric=node('TextureSample',-880,-380,texture=lib.load_asset('/Game/Ritual/Surfaces/T_Cloth'))
power=scalar('Possession',0)
link(custom("""
float value=dot(Dye,float3(.28,.6,.12));
float hair=1-smoothstep(.014,.047,value);
float skin=saturate((Dye.r-Dye.b)*5.)*smoothstep(.045,.12,value);
float3 cloth=Dye*float3(.91,.98,.95);
float3 flesh=Dye*float3(1.05,.98,.96);
return lerp(lerp(cloth,flesh,skin),Dye*.81,hair)*lerp(float3(1,1,1),float3(.66,1.02,.92),Possession);
""",dict(Dye=(fabric,'RGB'),Possession=power)),mp.MP_BASE_COLOR)
link(node('Constant',-300,400,r=.84),mp.MP_ROUGHNESS)
link(custom("""
return (round(P*1.4)/1.4-P)*Amount;
""",dict(P=node('WorldPosition',-840,510),Amount=scalar('Instability',2)),y=600),mp.MP_WORLD_POSITION_OFFSET)
finish()

# Unlit portal and wick share a tintable emission graph.
graph('M_Lumen',shading_model=u.MaterialShadingModel.MSM_UNLIT,two_sided=True)
link(custom('return Brightness*lerp(float3(1,.97,.89),float3(1,.32,.035),Amber);',
            dict(Brightness=scalar('Brightness',0,9),Amber=scalar('Amber',1))),mp.MP_EMISSIVE_COLOR)
finish()
graph('M_Monsoon',shading_model=u.MaterialShadingModel.MSM_UNLIT,blend_mode=u.BlendMode.BLEND_TRANSLUCENT,two_sided=True)
coord=node('TextureCoordinate',-950,-210)
link(custom("""
float edge=smoothstep(.24,.5,max(abs(V.x-.5),abs(V.y-.5)));
float column=floor(V.x*84);
float seed=frac(sin(column*23.1)*481.97);
float track=frac(V.x*84+.08*sin(V.y*14+seed));
float wet=1-smoothstep(.015,.12,abs(track-.5));
float run=frac(V.y-Seconds*(.06+.17*seed)+seed*9.);
float drops=wet*smoothstep(.73,1.,run)*step(.32,seed);
return (.023+.14*edge*seed)+(.065+.23*edge)*drops;
""",dict(V=coord,Seconds=node('Time',-990,215)),1),mp.MP_OPACITY)
link(node('Constant3Vector',-300,-260,constant=u.LinearColor(.115,.215,.285,1)),mp.MP_EMISSIVE_COLOR)
finish()
u.log('SIGNAL author complete')
