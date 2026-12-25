"""Check creation and readback only, no rendering."""
import smoke as s
from smoke import run,ref,base,OUT,json
s.tag+='_systems'
if (OUT/(s.tag+'.json')).exists():
    raise SystemExit('Choose a new run name')
seq=run('sequence','LevelSequenceEditorBlueprintLibrary.CreateLevelSequence',packagePath=base,assetName='LS_Test')
if seq:
    run('fps','MovieSceneSequenceExtensions.SetDisplayRate',sequence=seq,displayRate=dict(numerator=24,denominator=1))
    run('range','MovieSceneSequenceExtensions.SetPlaybackRange',sequence=seq,startFrame=0,endFrame=72)
    run('fps_check','MovieSceneSequenceExtensions.GetDisplayRate',sequence=seq)
    run('start','MovieSceneSequenceExtensions.GetPlaybackStart',sequence=seq)
    run('end','MovieSceneSequenceExtensions.GetPlaybackEnd',sequence=seq)
graph=run('pcg','PCGToolset.CreateGraph',name='PCG_Test',path=base)
run('pcg_check','PCGToolset.GetGraphStructure',graph=ref(base+'/PCG_Test.PCG_Test'))
path=next(k for k,v in json.loads((OUT/'assets.json').read_text()).items() if k.endswith('/NS_JumpPad') and v[0]=='NiagaraSystem')
ns=run('niagara','NiagaraToolset_System.CreateNiagaraSystem',assetName='NS_Test',assetPath=base,templateSystem=ref(path+'.NS_JumpPad'))
for name,fn in [('summary','GetSystemSummary'),('compile','GetSystemCompileState')]:
    run(name,'NiagaraToolset_System.'+fn,system=ref(base+'/NS_Test.NS_Test'))
