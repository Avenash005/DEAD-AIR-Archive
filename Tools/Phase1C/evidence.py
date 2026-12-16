"""Export scoped logs and gameplay screenshots after successful Test and Resume runs."""
import csv
import json
import re
import shutil
import struct
from pathlib import Path

root=Path(__file__).resolve().parents[2]
temp=root/'Saved/Phase1C'
out=root/'Docs/Phase1C-Evidence'
out.mkdir(exist_ok=True,parents=True)
assert shutil.disk_usage(root).free > 16*1024**3
rows=[]
for name in ('Test','Resume'):
    lines=(temp/(name+'.log')).read_text(encoding='utf8',errors='replace').splitlines()
    matches=[line for line in lines if 'LogTemp: Display: DEADAIR ' in line]
    assert matches and 'END errors=0' in matches[-1],matches[-1:]
    assert not any('DEADAIR FAIL' in line for line in matches)
    assert not any('Fatal error:' in line or 'LogLinker: Error:' in line for line in lines)
    (out/(name+'.txt')).write_text('\n'.join(matches)+'\n',encoding='utf8')
    print(name,sum('DEADAIR PASS' in l for l in matches),'passed checks')
    for line in matches:
        if 'DEADAIR TIMING' in line:
            metrics=dict(re.findall(r'(\w+)=([\w.]+)',line))
            rows.append({k:float(v) if k!='view' else v for k,v in metrics.items()})
assert len(rows)==3
shutil.copyfile(temp/'Test-gpu.csv',out/'gpu.csv')
samples=list(csv.reader((out/'gpu.csv').read_text().splitlines()))[1:]
usage=[int(r[2]) for r in samples]
metrics={'timings':rows,'gpu_total_mib':int(samples[0][1]),'gpu_peak_used_mib':max(usage),
         'gpu_sample_count':len(samples),'scope':'Machine-wide during Test launch, gameplay and shutdown'}
(out/'timing.json').write_text(json.dumps(metrics,indent=2)+'\n')
print(metrics)
for name in ('01-arrival','01b-absent','02-feed','03-inspect','04-kitchen','05-panel','06-door','07-complete'):
    file=temp/'Shots'/(name+'.png')
    data=file.read_bytes()
    assert data[:8]==b'\x89PNG\r\n\x1a\n' and struct.unpack('>II',data[16:24])==(1920,1080)
    shutil.copyfile(file,out/file.name)
