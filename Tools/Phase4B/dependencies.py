"""Read the project registry without loading or resaving levels."""
from pathlib import Path
import unreal as u
root=Path(__file__).resolve().parents[2]
assert Path(u.Paths.convert_relative_path_to_full(u.Paths.get_project_file_path())).resolve()==root/'Main01.uproject'
reg=u.AssetRegistryHelpers.get_asset_registry()
reg.search_all_assets(True)
reg.wait_for_completion()
options=u.AssetRegistryDependencyOptions(include_hard_package_references=True,include_soft_package_references=False,
    include_searchable_names=False,include_soft_management_references=False,include_hard_management_references=False)
seen=set()
missing=set()
engine=set()
queue=['/Game/Line/L_Minsaram']+['/Game/Signal4A/M_'+k for k in ['Cast','Signal','Lumen','Monsoon','Masonry']]
queue += ['/Game/Signal4A/Human/'+k for k in 'Mani Ravi Selva Arun Karthik Hands Shawl Veshti Sari M_Cast M_Beach M_Cloth'.split()]
while queue:
    current=queue.pop()
    if current in seen:continue
    seen.add(current)
    for dep in reg.get_dependencies(current,options) or []:
        ref=str(dep)
        if ref.startswith('/Game/'):queue.append(ref)
        elif ref.startswith('/Engine/'):engine.add(ref)
for package in seen|engine:
    if not reg.get_assets_by_package_name(package):missing.add(package)
assert len(seen)>200, 'Registry incomplete'
result=sorted(['Missing '+x for x in missing]+list(seen|engine))
summary=f'Line project packages {len(seen)}, direct engine dependencies {len(engine)}, missing {len(missing)}'
(root/'Saved/Phase4B/Dependencies.txt').write_text(chr(10).join([summary]+result)+chr(10))
u.log(summary)
assert not missing,sorted(missing)



