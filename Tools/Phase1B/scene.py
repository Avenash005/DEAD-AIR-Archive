"""Rebuild only tagged actors in L_LastBroadcast. Coordinates are centimetres."""
import unreal as u
import json, shutil
from pathlib import Path
root=Path(__file__).resolve().parents[2]
source=root/'Saved/Phase1B'
assert shutil.disk_usage(root).free>16*1024**3
actors=u.get_editor_subsystem(u.EditorActorSubsystem)
levels=u.get_editor_subsystem(u.LevelEditorSubsystem)
world=u.get_editor_subsystem(u.UnrealEditorSubsystem).get_editor_world()
assert world.get_path_name()=='/Game/Phase1B/L_LastBroadcast.L_LastBroadcast'
assets={name:u.load_asset('/Game/Phase1B/Meshes/SM_'+name) for name in json.loads((source/'models.json').read_text())}
assert all(assets.values())
tag='Phase1BGenerated'
for obj in actors.get_all_level_actors():
    if tag in [str(t) for t in obj.tags]:
        assert actors.destroy_actor(obj)
V=u.Vector
def props(obj,**kw):
    for k,v in kw.items():
        obj.set_editor_property(k,v)
placements=[]
def spawn(cls,name,x,y,z,yaw=0):
    a=actors.spawn_actor_from_class(cls,V(x,y,z),u.Rotator(roll=0,pitch=0,yaw=yaw))
    a.tags=[tag]
    a.set_actor_label('B_'+name+'_'+str(len(placements)))
    placements.append([name,x,y,z,yaw])
    return a

def add(name,x,y,z,yaw=0,scale=(1,1,1),block=True):
    a=spawn(u.StaticMeshActor,name,x,y,z,yaw)
    c=a.static_mesh_component
    c.set_mobility(u.ComponentMobility.STATIC)
    c.set_static_mesh(assets[name])
    a.set_actor_scale3d(V(*scale))
    c.set_collision_profile_name('BlockAll' if block else 'NoCollision')
    placements[-1].extend([scale,block])
    return a
def slab(m,x,y,z,w,d,h,block=True):
    return add('Panel'+m,x,y,z,scale=(w/100,d/100,h/100),block=block)
def light(name,x,y,z,power,rgb,radius,shadow=True,bulb=12):
    actor=spawn(u.PointLight,name,x,y,z)
    c=actor.get_component_by_class(u.PointLightComponent)
    c.set_mobility(u.ComponentMobility.MOVABLE)
    props(c,intensity_units=u.LightUnits.CANDELAS,intensity=power,attenuation_radius=radius,
          source_radius=bulb,cast_shadows=shadow)
    c.set_light_color(u.LinearColor(*rgb,1),True)
    placements[-1].extend([power,rgb,radius,shadow])

# Living room and the east wing share a floor level and 14 cm masonry.
for x,y,w,d in [(265,245,530,490),(777,241,466,904),(537,245,14,490)]:
    slab('Oxide',x,y,-7,w,d,14)
    slab('Lime',x,y,292,w,d,14)

def wall(axis,fixed,start,end,base='Sea',opening=None):
    def segment(a,b,lo,hi):
        for z,t,m in [(0,12,'Teak'),(12,108,base),(108,112,'Milk'),(112,114,base),(114,274,'Lime'),(274,285,'Milk')]:
            l,r=max(z,lo),min(t,hi)
            if l>=r or a>=b: continue
            width=15 if z in (0,274) else 14
            mid=(a+b)/2
            pos=(fixed,mid,(l+r)/2,width,b-a,r-l) if axis=='x' else (mid,fixed,(l+r)/2,b-a,width,r-l)
            slab(m,*pos)
    if opening:
        a,b,lo,hi=opening
        segment(start,a,0,285)
        segment(b,end,0,285)
        segment(a,b,0,lo)
        segment(a,b,hi,285)
    else:
        segment(start,end,0,285)
wall('x',-7,-14,504)
wall('y',-7,0,530,opening=(155,319,94,224))
wall('y',497,0,530)
wall('x',537,-225,707,opening=(180,310,0,225))
wall('x',1017,-225,707,opening=(172,318,94,224))
wall('y',-218,544,1010,'Indigo',(619,783,94,224))
wall('y',700,544,1010,'Sea',(620,784,94,224))
for y in (158,332):
    wall('y',y,544,1010,'Indigo' if y==158 else 'Sea',(600,730,0,225))
    for x in (600,730):
        slab('Oak',x,y,112,8,23,224)
    slab('Teak',665,y,225,140,25,10)
for y in (180,310):
    slab('Teak',537,y,112,25,9,224)
slab('Teak',537,245,225,25,141,10)
def window(x,y,angle,curtain=True,scale=1):
    add('Grille',x,y,94,angle,(1,scale,1))
    if angle==-90:
        slab('Rain',x,y-7.6,159,164,1,130)
        if curtain:
            for i in (-90,50):
                add('Curtain',x+i,y+21,83,angle)
            slab('Brass',x,y+20,238,205,3,3,False)
    elif angle==90:
        slab('Rain',x,y+7.6,159,164,1,130)
    else:
        add('RainFigure',x+7.6,y,159)
window(237,-7,-90)
window(701,-218,-90)
window(702,700,90,False)
window(1017,245,0,False,.89)

# Domestic focal groups, with a clear path down the middle.
add('Door',4,123,0,180)
for y in (67,179):
    slab('Teak',6,y,109,15,8,218)
slab('Teak',6,123,217,15,120,8)
add('Stand',493,92,0)
add('Television',494,92,67)
add('Clock',527,94,198)
add('Calendar',528,385,171)
add('Switch',528,334,132)
add('Tube',528,397,244)
add('Fan',262,237,285)
add('Rug',343,110,.15,scale=(1,.85,1),block=False)
add('Chair',197,80,0,163)
add('Chair',82,186,0,-153)
add('Table',305,418,0,90)
add('Paper',280,407,78,60,block=False)
add('Tumbler',319,402,78)
add('Tin',260,453,78)
add('Chair',304,337,0,-85)
add('Chair',406,419,0,18)
add('Kudam',484,436,0)
add('Fan',786,-25,285)
add('Cot',895,-73,0)
for y in (-106,-39):
    add('Pillow',952,y,56)
add('Almirah',576,-109,0,180)
add('Switch',760,149,137,90)
add('Tube',1007,-73,232)
add('Rug',730,-50,.12,0,(.67,.74,1),False)
add('Chair',813,99,0,49)
add('Print',1006,-74,160,0,(1,.95,.95))
add('Sideboard',957,37,0)
add('Lamp',959,38,56.5)
add('Palm',958,109,0,scale=(.82,.82,1.12))
add('Wire',763,149,206,90,block=False)
add('Door',792,145,0,90)
add('Switch',559,148,134,90)
# Counter, tile splashback, spice rack, storage and dish drain.
slab('Sea',979,515,41,62,342,82)
slab('Stone',976,516,85,68,349,6)
slab('Tile',1008,516,149,4,350,122)
for y in range(375,690,69):
    slab('Oak',945,y,43,4,64,65)
    slab('Teak',942,y,43,3,56,57)
    slab('Brass',939,y,62,4,20,3)
add('Shelf',988,576,138)
for z,row in [(143,['Plates','Tin','Tin','Tin']),(180,['Pot','Plates','Tumbler']),(215,['Tin','Tin','Tin','Tin'])]:
    for j,item in enumerate(row):
        add(item,983,533+j*(28 if len(row)==4 else 42),z,0,(.8,.8,.78))
add('Hob',975,420,88)
add('Pot',975,399,104.5)
add('Plates',966,628,88)
add('Tumbler',960,580,88)
add('Tumbler',969,558,88)
add('Tube',1004,427,236)
add('Kudam',594,628,0)
add('Kudam',593,582,0,0,(.85,.85,.8))
add('Shelf',562,458,96,180)
for z in (101,138,173):
    for y in (419,457,497):
        add('Tin' if z==173 else 'Pot' if y==419 else 'Plates',564,y,z)
add('Switch',755,343,132,-90)
add('Tube',815,323,239,90)
add('FuseBox',882,174,168,-90)
for x in (867,881,895):
    add('Wire',x,167,232,-90,(1,1,.65),False)
add('Radio',354,420,78,75)
add('VHS',311,447,78,118,block=False)
add('VHS',252,391,78,64,block=False)
add('Vent',527,245,254)
add('Vent',665,169,254,-90)
add('Vent',665,321,254,90)
add('Wire',527,334,202,block=False)
add('Wire',755,342,202,-90,block=False)
add('Threshold',76,99,.3,block=False)
add('Palm',404,28,0,scale=(.82,.82,1.17))
add('Sideboard',55,352,0,180)
add('Phone',59,341,56.5,175,(.85,.85,.85))
add('Lamp',47,367,56.5)
add('Palm',59,431,0)
add('Cylinder',885,657,0)
add('Utensils',865,690,181,90)
add('Paper',498,138,65,22,(.65,.65,.75),False)
add('VHS',492,45,65,72,(.85,.85,1),False)
add('Palm',954,201,0,scale=(.52,.52,.67))
add('Kudam',789,656,0)

light('Living',426,385,219,63,(1,.57,.29),469)
light('Reading',378,82,210,24,(1,.50,.24),320)
light('Window',230,41,174,108,(.21,.56,1),392)
light('EntryLamp',68,373,110,18,(1,.48,.16),210)
light('Telecast',432,89,95,17,(.20,.83,1),189,False)
light('Corridor',836,261,225,38,(.48,.83,.72),329)
light('CorridorWindow',963,245,172,10,(.17,.51,1),216,False)
light('Bedroom',863,-67,222,46,(1,.48,.20),408)
light('BedLamp',921,35,107,22,(1,.44,.14),244)
light('BedWindow',701,-172,162,82,(.22,.55,1),351)
light('Stove',870,432,217,73,(1,.85,.56),405)
light('KitchenWindow',701,634,169,88,(.29,.64,1),341)
pp=spawn(u.PostProcessVolume,'Grade',250,240,140)
props(pp,unbound=True)
settings=pp.get_editor_property('settings')
for key,val in dict(auto_exposure_min_brightness=2.8,auto_exposure_max_brightness=2.8,auto_exposure_bias=0.,
                    vignette_intensity=.42,bloom_intensity=.33,scene_fringe_intensity=.38,motion_blur_amount=0.).items():
    props(settings,**{'override_'+key:True,key:val})
props(pp,settings=settings)
spawn(u.PlayerStart,'PlayerStart',93,249,99)
actors.set_selected_level_actors([])
assert levels.save_current_level()
(source/'layout.json').write_text(json.dumps(placements))
