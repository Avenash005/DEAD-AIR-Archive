"""Offscreen movement and profiling check on the original template map in the lab."""
from capture import request,check_lab,m,OUT,save,base64
import time,math

def invoke(group,name,**args):
    return m.call('call_tool',toolset_name=group,tool_name=name,arguments=args)['returnValue']

def editor(name):
    return invoke('EditorToolset.EditorAppToolset',name)

if __name__=='__main__':
    if invoke('EditorToolset.LevelToolset','GetCurrentLevel')!='/Game/FirstPerson/Lvl_FirstPerson':
        raise RuntimeError('Expected lab template level')
    if editor('IsPIERunning'):
        raise RuntimeError('Use a fresh session')
    editor('StartPIE')
    try:
        world=next(x['world'] for x in request('ListWorlds')[0] if x['worldType']=='PIE' and x['bCanCapture'])
        def view():
            return next(v for v in request('ListViews',world=world)[0] if v['source']=='PlayerCamera')
        data={'before':view(),'frames':[]}
        for i in range(8):
            time.sleep(.11)
            data['frames'].append(invoke('PerfToolset.StatsToolset','GetFrameTimings'))
        shot,images=request('CaptureGameViewport',world=world,maxResolution=1024)
        png=base64.b64decode(images[0])
        if not png.startswith(b'\x89PNG\r\n\x1a\n'):
            raise ValueError('No PNG')
        (OUT/'play.png').write_bytes(png)
        data['capture']=shot
        data['input']=invoke('InputToolset.InputToolset','ApplyInput',request=dict(world=world,durationSeconds=.45,
            entries=[dict(action={'refPath':'/Game/Input/Actions/IA_Move.IA_Move'},value=dict(x=0,y=1,z=0))]))
        time.sleep(.35)
        data['after']=view()
        start,end=[data[k]['camera']['location'] for k in ('before','after')]
        data['horizontal_cm']=math.hypot(end['x']-start['x'],end['y']-start['y'])
        save('play.json',data)
        print('Movement cm',data['horizontal_cm'],'timing samples',len(data['frames']))
        if data['horizontal_cm']<=1:
            raise ValueError('No horizontal movement')
    finally:
        editor('StopPIE')
        print('PIE active after stop',editor('IsPIERunning'))
