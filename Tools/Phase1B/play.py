"""PIE validation using the template's Enhanced Input action and camera readback."""
from run import *
import math, statistics, subprocess, struct

def view():
    views=tool(m.CAPTURE,'ListViews',world=world)
    return next(v['camera'] for v in views if v['source']=='PlayerCamera')

def position():
    loc=view()['location']
    return [round(loc[k],2) for k in 'xyz']

def move(x,y,seconds):
    tool('InputToolset.InputToolset','ApplyInput',request=dict(world=world,durationSeconds=seconds,
          entries=[dict(action={'refPath':'/Game/Input/Actions/IA_Move.IA_Move'},value=dict(x=y,y=x,z=0))]))
    time.sleep(.32)
    pt=position()
    print('input',round(x,2),round(y,2),round(seconds,2),'camera',pt,flush=True)
    assert 105<pt[2]<210,pt
    return pt

def walk(name,x,y):
    pt=position()
    for i in range(9):
        dx,dy=x-pt[0],y-pt[1]
        dist=math.hypot(dx,dy)
        if dist<21: break
        previous=pt
        pt=move(dx/dist,dy/dist,max(.12,min(1.15,(dist+42)/550)))
        data['path'].append(pt)
        if math.dist(previous,pt)<1: break
    data['reached'][name]=pt
    assert math.hypot(x-pt[0],y-pt[1])<26,(name,pt)

def capture(name):
    time.sleep(.65)
    png=tool(m.CAPTURE,'CaptureGameViewport',world=world,maxResolution=1280,image=True)
    assert png.startswith(b'\x89PNG')
    (folder/(name+'.png')).write_bytes(png)
    data['captures'][name]=dict(dimensions=struct.unpack('>II',png[16:24]),camera=view())

if __name__=='__main__':
    folder=OUT/sys.argv[1]
    folder.mkdir(exist_ok=True)
    assert not tool(app,'IsPIERunning') and level()==LEVEL
    data=dict(level=LEVEL,path=[],reached={},captures={},frames=[])
    tool(app,'StartPIE')
    try:
        time.sleep(2)
        world=next(w['world'] for w in tool(m.CAPTURE,'ListWorlds') if w['worldType']=='PIE' and w['bCanCapture'])
        assert 'L_LastBroadcast' in world['refPath']
        data['spawn']=position()
        print('spawn',data['spawn'],flush=True)
        assert math.dist(data['spawn'][:2],[93,249])<22 and 145<data['spawn'][2]<190
        capture('gameplay')
        for i in range(12):
            data['frames'].append(tool('PerfToolset.StatsToolset','GetFrameTimings'))
            time.sleep(.12)
        data['gpu_total_used_MiB']=subprocess.check_output(['nvidia-smi','--query-gpu=memory.total,memory.used','--format=csv,noheader,nounits'],text=True).strip()
        walk('hall',662,245)
        capture('hall_play')
        walk('bedroom',664,-35)
        capture('bed_play')
        walk('return',665,245)
        walk('kitchen',665,487)
        capture('cook_play')
        walk('hall_again',665,245)
        walk('east',910,245)
        blocked=move(1,0,.65)
        second=move(1,0,.35)
        data['east_wall_stop']=[blocked,second]
        assert 918<blocked[0]<1009 and math.dist(blocked,second)<3
        walk('living',342,245)
        data['passed']=True
    finally:
        tool(app,'StopPIE')
        data['pie_stopped']=not tool(app,'IsPIERunning')
        (folder/'play.json').write_text(json.dumps(data,indent=2))
