"""Check invariants from recorded MCP results without needing a running editor."""
import sys,json,re
from phase0 import OUT,inventory

def verify(name):
    if not re.fullmatch('[a-zA-Z0-9_]+',name):
        raise ValueError('Run name must be alphanumeric or underscore')
    data={}
    for suffix in ('','_extra','_systems'):
        rows=json.loads((OUT/(name+suffix+'.json')).read_text())
        for k,v in rows.items():
            if 'error' in v:
                raise ValueError((k,v['error']))
        data[suffix]={k:v['result'] for k,v in rows.items()}
    a,x,y=data.values()
    config=lambda cl:json.loads(x[cl+'_check'])
    cases={
      'level':a['created'].endswith('/L_Empty') and a['duplicate'] and a['duplicate_class']=='World',
      'location':a['moved']['translation']==dict(x=100,y=200,z=300),
      'mesh':a['SM_Block_class']=='StaticMesh' and a['triangles']==12,
      'rig':a['SK_Rig_class']=='SkeletalMesh' and 'Bone' in a['bones'],
      'blueprint':a['compiled']==[] and any(v['name']=='AuditCount' for v in a['variables']),
      'graph':'AuditPulse' in a['graph']['dsl'],
      'play':a['playing'] and not a['stopped'] and any(w['worldType']=='PIE' and w['playerCount']==1 for w in a['worlds']),
      'material':json.loads(a['parent'])['Parent']==a['M_Test'],
      'collision':a['collision_check']=='CTF_UseSimpleAndComplex',
      'widget':a['widget_compiled'] and a['text']['widgetName']=='Audit',
      'tree':'BehaviorTreeGraphNode_Root' in a['root']['refPath'],
      'input':json.loads(x['input'])[2:]==['J',True] and json.loads(x['input'])[1]==json.loads(x['input'])[0]+1,
      'saves':json.loads(x['roundtrip'])==[True,True,42],
      'texture/decal':a['T_Tile_class']=='Texture2D' and config('DecalActor')['decalSize']==dict(x=10,y=15,z=30),
      'light':config('PointLight')==dict(intensity=1234,castShadows=False),
      'post':config('PostProcessVolume')['bUnbound'] and abs(config('PostProcessVolume')['blendWeight']-0.6)<1e-4,
      'landscape':json.loads(x['landscape'])==dict(x=64,y=64),
      'physics':x['physics_check']=='Kinematic',
      'camera':config('CameraActor')['fieldOfView']==75,
      'audio':a['S_Tone_class']=='SoundWave' and config('AmbientSound')['sound']==a['S_Tone'][0] and config('AmbientSound')['bAllowSpatialization'],
      'animation inspection':float(x['clip'])>0 and 'CopyPoseFromMesh' in x['anim_bp']['dsl'],
      'memory':x['memory']['usedPhysicalBytes']>0,
      'timeline':(y['start'],y['end'],y['fps_check'])==(0,72,dict(numerator=24,denominator=1)),
      'pcg asset':len(y['pcg_check']['nodes'])==2,
      'niagara asset':y['summary']['systemName']=='NS_Test' and len(y['summary']['emitters'])>0
    }
    failed=[k for k,v in cases.items() if not v]
    if failed:
        raise SystemExit('Failed checks: '+', '.join(failed))
    print(name,len(cases),'checks passed across',sum(map(len,data.values())),'recorded operations')
    inventory()

if __name__=='__main__':
    verify(sys.argv[1] if len(sys.argv)>1 else 'confirm')
