"""Validate persisted Phase 1B assets and record the local procedural source manifest."""
import unreal as u
import json, hashlib, shutil
from pathlib import Path
root=Path(__file__).resolve().parents[2]
src=root/'Saved/Phase1B'
out=root/'Docs/Phase1B-Evidence'
folder='/Game/Phase1B'
world=u.get_editor_subsystem(u.UnrealEditorSubsystem).get_editor_world()
assert world.get_path_name()==folder+'/L_LastBroadcast.L_LastBroadcast'
assert shutil.disk_usage(root).free>16*1024**3
actors=u.get_editor_subsystem(u.EditorActorSubsystem)
mes=u.get_editor_subsystem(u.StaticMeshEditorSubsystem)
reg=u.AssetRegistryHelpers.get_asset_registry()
reg.wait_for_completion()
models=json.loads((src/'models.json').read_text())
spec=json.loads((src/'surfaces.json').read_text())
packages={str(a.package_name) for a in reg.get_assets_by_path(folder,recursive=True)}
layout=json.loads((src/'layout.json').read_text())
def digest(file):
    return hashlib.sha256(file.read_bytes()).hexdigest()
def path(name):
    return folder+('/Meshes/' if name.startswith('SM_') else '/Surfaces/')+name
for key,model in models.items():
    asset=u.load_asset(path('SM_'+key))
    assert asset and asset.get_class().get_name()=='StaticMesh',key
    assert digest(src/('SM_'+key+'.fbx'))==model['sha256']
    actual=[round(d*2,2) for d in asset.get_bounds().box_extent.to_tuple()]
    assert max(abs(a-b) for a,b in zip(actual,model['size_cm']))<.1,(key,actual,model['size_cm'])
    assert mes.get_num_uv_channels(asset,0)>=1,key
    body=asset.get_editor_property('body_setup')
    assert body.get_editor_property('collision_trace_flag')==u.CollisionTraceFlag.CTF_USE_COMPLEX_AS_SIMPLE,key
    slots=asset.get_editor_property('static_materials')
    assert len(slots)==len(model['slots']),key
    for i,s in enumerate(slots):
        m=str(s.get_editor_property('material_slot_name'))
        assert m in model['slots'] and asset.get_material(i).get_name()=='M_'+m,(key,m)
    model.update(package=path('SM_'+key),instances=sum(a[0]==key for a in layout),collision='complex as simple, static only')
surfaces={}
for name,values in spec.items():
    t=u.load_asset(path('T_'+name))
    m=u.load_asset(path('M_'+name))
    assert t and m and t.blueprint_get_size_x()==512 and t.blueprint_get_size_y()==512,name
    assert t in u.MaterialEditingLibrary.get_used_textures(m),name
    surfaces[name]=dict(texture=path('T_'+name),material=path('M_'+name),sha256=digest(src/('T_'+name+'.png')),
                        roughness=values[0],metallic=values[1],emission=values[2])
opt=u.AssetRegistryDependencyOptions(include_soft_package_references=False,include_hard_package_references=True,
    include_game_package_references=True,include_editor_only_package_references=False)
missing=sorted({str(dep) for pkg in packages for dep in reg.get_dependencies(pkg,opt) or []
                if str(dep).startswith('/Game/') and not reg.get_assets_by_package_name(str(dep))})
assert not missing,missing
items=[a for a in actors.get_all_level_actors() if 'Phase1BGenerated' in [str(t) for t in a.tags]]
assert len(items)==len(layout),(len(items),len(layout))
assert len([a for a in items if isinstance(a,u.PlayerStart)])==1
assert all(a.static_mesh_component.static_mesh for a in items if isinstance(a,u.StaticMeshActor))
record=dict(project='Main01',map=folder+'/L_LastBroadcast',source='Original procedural meshes by Tools/Phase1B/models.py in Blender 5.3.0 and textures by surfaces.py. Seed 1998. No third-party art inputs.',
    rights='Project-created environment assets. No external asset license or new distribution grant. Existing First Person movement and input are Unreal template content subject to the project engine license. Event eligibility pending.',
    units='centimetres',texture_size=[512,512],mesh_count=len(models),surface_count=len(spec),package_count=len(packages),
    placed_actors=len(items),static_mesh_actors=sum(isinstance(a,u.StaticMeshActor) for a in items),missing_hard_game_dependencies=missing,
    meshes=models,surfaces=surfaces)
(out/'manifest.json').write_text(json.dumps(record,indent=2)+'\n')
