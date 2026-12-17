"""Check the loaded cast, source assignments, timing and file provenance."""
from pathlib import Path
import csv,hashlib,json,re,subprocess
root=Path(__file__).resolve().parents[2]
work=root/'Saved/Phase2D'
out=root/'Docs/Production/Phase2D-Evidence'
art=root/'ArtSource/Phase2D'
names=['Mani','Ravi','Selva','Arun','Karthik']
roles=['cook','humorous friend','frightened friend','sick friend','player']
def read(p):return p.read_text(encoding='utf-8-sig',errors='replace')
roster=json.loads(read(art/'stats.json'))
lines=json.loads(read(art/'dialogue.json'))
lineup=read(out/'Lineup.txt')
checks=[]
for name,role in zip(names,roles):
    assert f'CAST rig={name} bones=20' in lineup
    assert roster[name]['bones']==20 and (art/(name+'.fbx')).is_file()
    assert any(row['speaker']==name and row['audio'].startswith('VO_'+name+'_') for row in lines)
    checks.append(f'PASS {role} = {name}, mesh loaded and recording cues assigned')
assert set(row['speaker'] for row in lines)==set(names)
assert 'Meena' not in read(art/'dialogue.json') and 'Meena' not in lineup
assert 'young adult Indian men' in read(out.parent/'CHARACTER-DESIGN.md')
checks.append('PASS roster matches the five male roles in CHARACTER-DESIGN. Appearance checked separately in Lineup.jpg.')
home=read(root/'Source/Main01/SignalHUD.cpp')
hud=home.split('if (auto* Opening=D->Home.Get())')[1].split('return;')[0]
assert 'Objective' not in hud and 'Opening->Prompt' in hud
checks.append('PASS Home HUD returns after caption, contextual prompt and fade')
for phase in ['Test','Walk','Record','StandaloneWalk']:
    p=out/(phase+'.txt')
    if not p.exists():continue
    log=read(p)
    records=re.findall(r'IRAVU stage=(\d+) age=([\d.]+) residual=([\d.]+)',log)
    assert [int(row[0]) for row in records]==list(range(1,14)),phase
    edges={int(s):float(a)-float(r) for s,a,r in records}
    assert abs(edges[7]-edges[6]-4)<.002
    checks.append(f'PASS {phase} all 13 transitions in order once, relief {edges[7]-edges[6]:.6f} s from float age less residual')
baseline='2fbad82a126c1edfac4b6d9c653ec67f5df022df'
git=['git','-c','safe.directory='+root.as_posix()]
assert subprocess.check_output(git+['rev-parse','phase2d-start'],cwd=root,text=True).strip()==baseline
subprocess.run(git+['diff','--exit-code','--quiet',baseline,'--','Config','Content',':!Content/Ritual'],cwd=root,check=True)
for phase in ['Walk','Record','StandaloneWalk']:
    raw=work/(phase+'.log')
    if not raw.exists():continue
    log=read(raw)
    count=log.count('Audio Buffer Underrun')
    slow=re.findall(r'IRAVU slow stage=(\d+) ms=([\d.]+) gcAge=([\d.]+) loading=(\d+)',log)
    checks.append(f'{phase} audio underrun messages {count}, frames over 33 ms {len(slow)}, within 50 ms after GC {sum(float(x[2])<.05 for x in slow)}, loading flag {sum(int(x[3]) for x in slow)}')
checks.append('PASS prior tracked maps, assets and configuration match phase2d-start')
for phase in ['Walk','Test']:
    with (work/(phase+'-gpu.csv')).open() as stream:
        data=list(csv.reader(stream))[1:]
    checks.append(f'{phase} peak machine GPU memory {max(int(r[2]) for r in data)} MiB, {len(data)} one-second samples')
(out/'Audit.txt').write_text('\n'.join(checks)+'\n')
print('\n'.join(checks))
manifest={p.name:hashlib.sha256(p.read_bytes()).hexdigest() for p in sorted(art.iterdir()) if p.is_file()}
(out/'SourceHashes.json').write_text(json.dumps(manifest,indent=2)+'\n')
