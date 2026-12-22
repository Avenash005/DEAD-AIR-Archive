"""Audit the Windows Development route, retained cook and recovery evidence."""
import hashlib
import re
import subprocess
import sys
from evidence import root, work, out, stage, read

notes = []
def check(pass_condition, message):
    if not pass_condition:
        raise ValueError(message)
    notes.append(message)

def costs(name, log):
    samples = re.findall(r'COST stage=(\d+) n=(\d+) gameMs=([\d.]+) renderMs=([\d.]+) gpuMs=([\d.]+) peakGpu=([\d.]+) rigid=(\d+)', log)
    spikes = re.findall(r'COST hitch stage=(\d+) gameMs=([\d.]+) renderMs=([\d.]+) gpuMs=([\d.]+).*?\n[^\n]*?IRAVU slow stage=\d+ ms=([\d.]+) gcAge=([\d.]+) loading=(\d)', log)
    notes.append(f'{name}   paired hitches {len(spikes)}   PSO miss lines {log.count("PSOPrecacheState: Missed")}')
    for row in sorted(spikes, key=lambda x:-float(x[4]))[:6]:
        notes.append('  stage {} GT {} RT {} GPU {} wall {} ms GC age {} s async {}'.format(*row))
    for label,lo,hi in [('opening',0,0),('first death',9,11),('prediction',40,40),('hinge',42,42),('levitation',43,43),('walk',47,47),('pickup',48,48),('displacement',50,50),('struggle',51,51),('black',52,52),('reset',53,53),('blackout',61,61),('discovery',62,63),('dishes',64,64),('door',65,67),('figure',69,69),('flight',71,71),('residents',72,72),('balcony',73,74)]:
        rows=[r for r in samples if lo<=int(r[0])<=hi]
        if not rows: continue
        count=sum(int(r[1]) for r in rows)
        avg=[sum(int(r[1])*float(r[i]) for r in rows)/count for i in (2,3,4)]
        notes.append(f'  {label} n={count} mean GT RT GPU ms '+' '.join(f'{x:.3f}' for x in avg))
    notes.append(f'  {sum("Underrun" in line and "LogAudio" in line for line in log.splitlines())} audio underrun lines')

def assets():
    git=['git','-c','safe.directory='+root.as_posix(),'-C',str(root)]
    check(not subprocess.check_output([*git,'diff','--name-only','phase2h-start','--','Content','ArtSource/Phase2D','ArtSource/Phase2F']), 'All tracked content and prior rig and Line sources unchanged')
    maps=subprocess.check_output([*git,'ls-files','Content/*.umap'],text=True).splitlines()
    check(len(maps)>=8 and all((root/p).stat().st_size>160 for p in maps),f'{len(maps)} maps present beyond pointer size')
    records=(root/'Saved/Phase2F/Author.log').read_text(errors='replace')
    check('HOME_AUTHORED Line checked=314 missing=0' in records,'Earlier author log reports 314 hard references checked in the same Line map')
    for p in ['ArtSource/Phase2H/Neighbours.blend','ArtSource/Phase2D/Friends.blend','Content/Line/L_Minsaram.umap','Content/Line/Meshes/SM_KitchenTool.uasset']:
        check((root/p).stat().st_size>160,p+' present')
    for p in ['pak','ucas','utoc']:
        f=stage.parent/'Content/Paks'/('Main01-Windows.'+p)
        check(f.stat().st_size>0,f.name+' present')
    exe=stage.parent/'Binaries/Win64/FinalAir.exe'
    def digest(path):
        with path.open('rb') as stream:
            return hashlib.file_digest(stream,'sha256').hexdigest()
    h=digest(exe)
    check(h==digest(root/'Binaries/Win64/Main01.exe'),'Matching staged executable SHA256 '+h)
    check(len(re.findall(r'^    \{"', (root/'Source/Main01/Horror.cpp').read_text(),re.M))==16,'Sixteen existing director rules')
    dependencies=(work/'Dependencies.txt').read_text()
    check('Line project packages 314, direct engine dependencies 1, missing 0' in dependencies,dependencies.splitlines()[0])
    (out/'Dependencies.txt').write_text(dependencies)
    check('DEADAIR PASS existing window and facade kit bound' in (work/'StandaloneWalk.log').read_text(errors='replace'),'Window, existing architectural materials and runtime components resolved')
    mixer=(out/'Mixer.txt').read_text()
    check(mixer.count('digital zero')>=3, 'Digital silence sampled during two blackouts and credits')

def route():
    for name in ['IncomingWalk','StandaloneWalk','FullWalk']:
        log=read(name)
        for prefix,n in [('LINE beat',15),('WAKE beat',18),('IRAVU stage',13)]:
            check(list(map(int,re.findall(prefix+r'=(\d+)',log)))==list(range(1,n+1)),name+' ordered '+prefix)
        for event in ['continuous arrival to dinner','single note pocketed','exact four second story interval','death and lasting damage','optional events selected in live traversal','prior call and repair','personal payment before pocket check','empty pocket revealed','disconnect and silence','discovery precedes power with two marks','lights fan hum radio and fitted flower','released tool and confused Arun']:
            check('DEADAIR PASS '+event in log,name+' '+event)
        if name!='FullWalk': costs(name,log)
    for name in ['StandaloneWalk','StandaloneTake','StandaloneProbe','FullWalk','StandaloneTest']:
        log=read(name)
        check('EVENING preset=0 requestedPercentage=75' in log,name+' 75 percent preset at start')
        check(not re.search(r"Failed to (load|find).*?/Game/|LogStreaming: Error|LogLinker: Error|Fatal error|Assertion failed|LogMaterial: Error|Ensure condition failed",log),name+' clean asset load and assertions')
        entries=re.findall(r'FINAL beat=(\d+) time=[\d.]+ marks=(\d+)',log)
        check(entries==[(str(i),'7' if i==1 else '15') for i in range(1,18)],name+' all ending transitions once in order, fourth mark after blackout')
        for event in ['early strike blocked','suspended Arun four marks','only the landing','silence and entrance sealed','flame extinguished','forced through living room window','figure returns inside','completed credits saved','main menu returned','new game on landing']:
            check('DEADAIR PASS '+event in log,name+' '+event)
    for prefix in ('Standalone','FullStory'):
        check('decode passed' in (out/(prefix+'Capture.txt')).read_text(),prefix+' decoded')
    check(len(list(out.glob('*.jpg')))>=27,'Ending stills present')
    settings=read('StandaloneTest')
    for label in ('1080p','gain adjustment','ambience adjustment','subtitle toggle','picture save and reload with existing controls','reduced flashes'):
        check('DEADAIR PASS '+label in settings,'Settings '+label)
    study=read('StandaloneStudy')
    check('scare volume zero' in study and 'rush uninterrupted' in study and 'stare triggers knock' in study,'Director audio and interruption controls')
    check(len(set(re.findall('OSAI replay seed=[0-9]+ (.*)',study)))==3,'Three seeded director traces')
    for name in ['StandaloneRecover']+['StandaloneRecall'+str(i) for i in [90,5,6,7,91,14,*range(100,119),*range(201,218)]]:
        log=read(name)
        check('DEADAIR PASS' in log, f'{name} {log.count("DEADAIR PASS")} passing checks')
        if name=='StandaloneRecall112':
            check('interrupted throw reaches unlocked aftermath' in log,'Continued from mid-throw through power reset')
    for name in ['Cast','Iravu','Osai','Line']:
        log=read('Legacy'+name)
        check('DEADAIR PASS' in log,f'{name} {log.count("DEADAIR PASS")} passing legacy checks')

if __name__=='__main__':
    assets()
    if 'assets' not in sys.argv:
        route()
        (out/'Audit.txt').write_text('\n'.join(notes)+'\n',encoding='utf8')
    print('\n'.join(notes))
