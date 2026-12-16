"""Run inside Unreal Editor via run.py. Each FBX contains one mesh with a fixed pivot."""
from pathlib import Path
import json, shutil
import unreal as u

root = Path(__file__).resolve().parents[2]
src = root/'Saved/Phase1B'
dest = '/Game/Phase1B'
lib = u.EditorAssetLibrary
tools = u.AssetToolsHelpers.get_asset_tools()
mes = u.get_editor_subsystem(u.StaticMeshEditorSubsystem)
mel = u.MaterialEditingLibrary
assert shutil.disk_usage(root).free > 16*1024**3
assert u.get_editor_subsystem(u.UnrealEditorSubsystem).get_editor_world().get_path_name().startswith(dest+'/L_LastBroadcast.')
def setp(obj, **props):
    for key,value in props.items():
        obj.set_editor_property(key,value)

def ingest(file):
    mesh = file.suffix=='.fbx'
    folder = dest+('/Meshes' if mesh else '/Surfaces')
    task = u.AssetImportTask()
    setp(task,filename=str(file), destination_path=folder, automated=True, replace_existing=True, save=True)
    if mesh:
        ui = u.FbxImportUI()
        setp(ui,automated_import_should_detect_type=False, import_mesh=True,import_as_skeletal=False,
             mesh_type_to_import=u.FBXImportType.FBXIT_STATIC_MESH, import_textures=False, import_materials=False)
        setp(ui.static_mesh_import_data,combine_meshes=True,auto_generate_collision=False,
             generate_lightmap_u_vs=False,transform_vertex_to_absolute=True)
        setp(task,options=ui)
    tools.import_asset_tasks([task])
    asset = lib.load_asset(folder+'/'+file.stem)
    assert asset, file
    return asset

def material(name,spec):
    tex = ingest(src/('T_'+name+'.png'))
    path = dest+'/Surfaces/M_'+name
    mat = lib.load_asset(path) if lib.does_asset_exist(path) else tools.create_asset('M_'+name,dest+'/Surfaces',u.Material,u.MaterialFactoryNew())
    mel.delete_all_material_expressions(mat)
    def node(kind,y,**props):
        exp=mel.create_material_expression(mat,kind,-400,y)
        setp(exp,**props)
        return exp
    mp=u.MaterialProperty
    sample=node(u.MaterialExpressionTextureSample,0,texture=tex)
    assert mel.connect_material_property(sample,'RGB',mp.MP_BASE_COLOR)
    rough,metal,glow=spec
    for index,(field,value) in enumerate([(mp.MP_ROUGHNESS,rough),(mp.MP_METALLIC,metal)]):
        scalar=node(u.MaterialExpressionConstant,310+index*130,r=value)
        assert mel.connect_material_property(scalar,'',field)
    if glow:
        mul=node(u.MaterialExpressionMultiply,-180,const_b=glow)
        mel.connect_material_expressions(sample,'RGB',mul,'A')
        assert mel.connect_material_property(mul,'',mp.MP_EMISSIVE_COLOR)
    mel.recompile_material(mat)
    lib.save_loaded_asset(mat,False)
    return mat

def mesh_asset(name,materials):
    mesh=ingest(src/('SM_'+name+'.fbx'))
    slots=[]
    for index,slot in enumerate(mesh.get_editor_property('static_materials')):
        key=str(slot.get_editor_property('material_slot_name'))
        slots.append(key)
        if materials:
            mesh.set_material(index,materials[key])
    mes.remove_collisions(mesh)
    body=mesh.get_editor_property('body_setup')
    setp(body,collision_trace_flag=u.CollisionTraceFlag.CTF_USE_COMPLEX_AS_SIMPLE)
    lib.save_loaded_asset(mesh,False)
    b=mesh.get_bounds()
    return dict(slots=slots,center=list(b.origin.to_tuple()),size=[2*x for x in b.box_extent.to_tuple()],
                vertices=mes.get_number_verts(mesh,0) if hasattr(mes,'get_number_verts') else 0,
                uv=mes.get_num_uv_channels(mesh,0))

spec=json.loads((src/'queue.json').read_text())
materials={name:material(name,setting) for name,setting in spec['surfaces'].items()}
if spec.get('existing'):
    materials={name:lib.load_asset(dest+'/Surfaces/M_'+name) for name in spec['existing']}
checks={}
for name in spec['meshes']:
    checks[name]=mesh_asset(name,materials)
    (src/'checked.json').write_text(json.dumps(checks,indent=2))
