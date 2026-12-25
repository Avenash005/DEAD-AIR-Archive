"""Collect installed tool names, access modes and parameter names from the lab."""
import re,json
from phase0 import OUT,save
from probe import MCP,check_lab
check_lab()
m=MCP()
names=sorted(set(re.findall(r'^- (\w+(?:\.\w+)+):',m.call('list_toolsets'),re.M)))
catalog={}
for i in range(0,len(names),6):
    result=m.call('describe_toolsets',toolset_names=names[i:i+6],include_schemas=True)
    for k,group in result['toolsets'].items():
        catalog[k]={t['name'].removeprefix(k+'.'):[t.get('annotations',{}).get('accessMode'),list(t['inputSchema'].get('properties',{}))] for t in group['tools']}
assert set(catalog)==set(names)
save('catalog.json',catalog)
print(len(names),sum(map(len,catalog.values())))
