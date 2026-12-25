"""Blender 5.3, centimetres. Preserve all legacy bind frames and extend the hierarchy."""
import bpy as b, json, math
from math import pi,cos,sin
from pathlib import Path
root=Path(__file__).resolve().parents[2]
out=root/'ArtSource/Phase4B'
tmp=root/'Saved/Phase4B'
tmp.mkdir(exist_ok=True,parents=True)
names=['Mani','Ravi','Selva','Arun','Karthik','Hands']
# Inspect the actual editable baseline and derive the original bind pivots.
b.ops.wm.open_mainfile(filepath=str(root/'ArtSource/Phase2D/Friends.blend'),load_ui=False)
bind={}
for name in names:
    obj=b.data.objects[name]
    m=obj.data
    bind[name]={j.name:(list(j.head_local),j.parent.name if j.parent else None) for j in obj.parent.data.bones}
    uv=m.uv_layers.active.data
    (tmp/('old'+name+'.json')).write_text(json.dumps(dict(v=[list(p.co) for p in m.vertices],
        f=[list(p.vertices) for p in m.polygons],uv=[[list(uv[l].uv) for l in p.loop_indices] for p in m.polygons],b=bind[name])))
legacy=(root/'Tools/Phase2D/rig.py').read_text()
exec(legacy[legacy.index('b.ops.wm.read_factory_settings'):legacy.index('def loft')])

def loft(g,c,rings,n=10,axis=False):
    start=len(v)
    for k,(x,y,z,a,d) in enumerate(rings):
        for j in range(n):
            t=2*pi*j/n
            v.append((z,y+d*sin(t),-x-a*cos(t)) if axis else (x+a*cos(t),y+d*sin(t),z))
            groups.append(g[k] if isinstance(g,list) else g)
    def poly(ids,k=0):
        faces.append(ids)
        colors.append(c[k] if isinstance(c,list) else c)
    poly(list(range(start+n-1,start-1,-1)))
    for k in range(len(rings)-1):
        for j in range(n):
            l=start+k*n+j
            r=start+k*n+(j+1)%n
            poly([l,r,r+n,l+n],k)
    top=start+(len(rings)-1)*n
    poly(list(range(top,top+n)))
def oval(g,c,x,y,z,a,d,h,n=8):
    loft(g,c,[(x,y,z+t*h,a*r,d*r) for t,r in [(-1,.27),(-.35,.95),(.28,1),(1,.32)]],n)
def stroke(g,c,points,r=.2,n=6):
    from mathutils import Vector
    start=len(v)
    for k,(x,y,z,w) in enumerate(points):
        u=Vector(points[min(k+1,len(points)-1)][:3])-Vector(points[max(k-1,0)][:3])
        a=u.cross(Vector((1,0,0))).normalized()
        if not a.length:a=u.cross(Vector((0,0,1))).normalized()
        d=u.cross(a).normalized()
        for j in range(n):
            t=2*pi*j/n
            v.append(tuple(Vector((x,y,z))+(a*cos(t)+d*sin(t))*r*w))
            groups.append(g)
    faces.append(list(range(start+n-1,start-1,-1)))
    for k in range(len(points)-1):
        for j in range(n):
            l=start+k*n+j
            q=start+k*n+(j+1)%n
            faces.append([l,q,q+n,l+n])
    end=len(v)
    faces.append(list(range(end-n,end)))
    colors.extend([c]*(2+n*(len(points)-1)))

def build(name,offset):
    mesh=b.data.meshes.new(name)
    mesh.from_pydata(v,[],faces)
    mesh.update()
    mesh.calc_loop_triangles()
    uv=mesh.uv_layers.new(name='Cloth')
    for p,c in zip(mesh.polygons,colors):
        for k in p.loop_indices:
            x,y,z=v[mesh.loops[k].vertex_index]
            if c in (4,5,6,7,25) and z>145:
                u=.5+.047*y
                w=.5-.036*(z-158)
            else:
                u=.5+.44*sin(.13*y+.09*x)
                w=.5+.44*cos(.155*z+.09*x)
            uv.data[k].uv=((c%8+max(.06,min(.94,u)))/8,1-(c//8+max(.06,min(.94,w)))/8)
    obj=b.data.objects.new(name,mesh)
    sc.collection.objects.link(obj)
    mesh.materials.append(mat)
    arm=b.data.armatures.new(name+'Bones')
    rig=b.data.objects.new('Armature',arm)
    sc.collection.objects.link(rig)
    b.ops.object.select_all(action='DESELECT')
    rig.select_set(True)
    b.context.view_layer.objects.active=rig
    b.ops.object.mode_set(mode='EDIT')
    for k,(p,parent) in bones.items():
        e=arm.edit_bones.new(k)
        e.head=p
        e.tail=(p[0],p[1]+4,p[2])
        if parent:e.parent=arm.edit_bones[parent]
    b.ops.object.mode_set(mode='OBJECT')
    arm.display_type='STICK'
    rig.show_in_front=True
    obj.parent=rig
    obj.modifiers.new('Bind','ARMATURE').object=rig
    slots={k:obj.vertex_groups.new(name=k) for k in bones}
    for j,g in enumerate(groups):
        if isinstance(g,str):slots[g].add([j],1,'REPLACE')
        else:
            a,d,w=g
            slots[a].add([j],1-w,'REPLACE')
            slots[d].add([j],w,'REPLACE')
    assert all(abs(sum(g.weight for g in p.groups)-1)<.0001 for p in mesh.vertices)
    obj.select_set(True)
    b.ops.export_scene.fbx(filepath=str(out/(name+'.fbx')),use_selection=True,object_types={'MESH','ARMATURE'},
        use_mesh_modifiers=False,add_leaf_bones=False,bake_anim=False,axis_forward='-Y',axis_up='Z',use_custom_props=False)
    stats[name]=dict(triangles=len(mesh.loop_triangles),vertices=len(v),bones=len(bones),blended=sum(type(g)==tuple for g in groups),slots=1)
    (tmp/(name+'.json')).write_text(json.dumps(dict(v=v,f=faces,uv=[[list(uv.data[l].uv) for l in p.loop_indices] for p in mesh.polygons],b=bones)))
    rig.name=name+'Rig'
    rig.location.y=offset

def face(i,s,who):
    H='head'
    w=[8.75,9.15,8.2,7.96,8.55][i]
    jaw=[7.65,8.1,6.9,6.48,7.18][i]
    chin=[146.3,147,146,145.4,146.6][i]
    # Sculpt a flatter facial plane with recessed orbits, a cheek ridge and a projecting chin.
    rings=[(4,chin,4.6,jaw*.54),(2,148,7.6,jaw*.86),(1,150.4,8.8,jaw),
           (.6,153,9.2,w*.92),(0,156.8,9.9,w),(-.4,159,9.7,w*.985),
           (-.7,161.25,10.6,w),(-1,165,10.5,w*.99),(-1,169,9.2,w*.91),(-2,172,5.5,w*.62)]
    start=len(v)
    loft(H,s,[(x,0,z,a,d) for x,z,a,d in rings],20)
    for k,(x,z,a,d) in enumerate(rings):
        for j in range(20):
            t=2*pi*j/20
            if cos(t)>0:v[start+k*20+j]=(x+a*cos(t)**.56,d*sin(t),z)
    # Dorsum, alae and columella
    tip=[12.1,11.8,12.3,12,11.97][i]
    loft(H,s,[(10.1,0,154.55,.68,.69),(10.42,0,155.25,tip-10.42,1.69),(10.75,0,156.1,tip-10.7,1.26),
              (9.32,0,159.4,1.25,.83),(9.37,0,161,.69,1.15)],10)
    for side,k in ((1,'L'),(-1,'R')):
        def line(g,c,pts,r):stroke(g,c,[(x,y*side,z,p) for x,y,z,p in pts],r)
        oval(H,s,.15,side*w,156.7,1.68,1.38,3.2)
        oval(H,28,1.1,side*(w+.42),156.9,.82,.77,1.91)
        oval(H,s,10.19,side*1.28,155.27,.9,.87,.73)
        oval(H,21,10.85,side*1.11,154.94,.37,.45,.21,6)
        # Recessed lid, sclera, iris and catchlight. Child pupil receives separate blink.
        e=[3.65,3.74,3.43,3.47,3.56][i]
        h=[.59,.64,.54,.49,.62][i]
        oval('eyes',28,8.99,e*side,158.93,.49,2.05,h+.45,10)
        oval('eyes',29,9.26,e*side,159,.44,1.62,h,10)
        oval('pupils',0,9.67,e*side,159,.18,.66,h,10)
        oval('pupils',2,9.85,e*side+.22,159.22,.06,.105,.105,5)
        line('eyes',1,[(9.63,e-1.7,158.94,.23),(9.68,e-.45,159+h,.95),(9.57,e+.61,159+h*.94,1),(9.19,e+1.91,159.13,.2)],.18)
        joint('brow'+k,(9,e*side,161),'head')
        line('brow'+k,0,[(9.96,1.46,160.94,.47),(9.81,2.64,161.34,1),(9.22,4.97,161.58+.27*sin(i+side),.91),(8.21,6.21,160.92,.16)],.43 if i!=3 else .33)
        if i==2 and who<0:
            line(H,0,[(10.5,1,159.9,1),(10.4,2,160.68,1),(10,6.01,160.7,1),(9.9,7,160,1),(9.82,6.54,157.74,1),(10,5.56,157.1,1),(10.3,2.51,157.11,1),(10.51,1.14,158.3,1),(10.5,1,159.94,1)],.185)
            line(H,0,[(10.51,0,159.7,1),(10.5,1.1,159.57,1)],.22)
            line(H,0,[(9.92,6.88,159.89,1),(5.4,8.3,160,1),(0,8.91,159.23,1)],.16)
        if (who<0 and i in (0,2)) or who==1:
            line(H,0,[(10.33,.15,153.71,.44),(10.33,1.17,153.51,1),(9.92,2.66,153.13,.83),(9.44,3.7,152.28,.22)],.78 if i==0 else .54)
        line(H,30,[(10.09,0,152.21,.8),(10.1,.83,152.38,1),(9.74,2.71,151.87,.19)],.37)
    stroke(H,21,[(9.61,-2.9,151.79,.13),(10.13,0,151.86,1),(9.61,2.9,151.79,.13)],.26)
    stroke('lip',31,[(9.68,-2.64,151.74,.2),(10.14,0,151.39,1),(9.68,2.64,151.74,.2)],.36)
    # The cap's lower rim follows nape, sideburns and five distinct hairlines.
    start=len(v)
    lift=[1.1,1.7,.2,.5,1.35][i]
    loft(H,23 if who==1 else 0,[(-1,0,z,a,d) for z,a,d in [(164,11,w+.4),(167,11.46,w+1),(170,10.34,w+.5),(172+lift,7,w*.71),(173+lift,3,3)]],20)
    for j in range(20):
        t=2*pi*j/20
        x,y,z=v[start+j]
        v[start+j]=(x,y,155.5+9.5*max(0,cos(t))**.42+1.22*sin(3*t+i))
    for side in (-1,1):
        loft(H,23 if who==1 else 0,[(2,side*(w-.2),157+i*.46,1,.63),(1.8,side*(w-.37),162,2.46,1.3),(-.7,side*(w-.7),167,4.7,2)],7)
    if who>=0:return
    if i==1:
        for j in range(15):
            t=j*2*pi/15
            oval(H,1 if j%4==1 else 0,8.7*cos(t)-1,8*sin(t),166+sin(5*t)*1.25,3.82,3.23,4.5,7)
    else:
        for j in range(8):
            y=(j-3.5)*2
            d=[2.9,-1,-1.32,-3.9,1 if j>4 else -2.7][i]
            z=[164.8,0,166.2,162.1,164.2][i]+1.42*sin(j*1.71+i)
            loft(H,1 if (j+i)%4==0 else 0,[(10.25-.078*y*y,y,z,.28,.35),(9.42-.068*y*y,y*.91+.32*d,167,2,1.87),(5.7-.046*y*y,y*.78+.56*d,171+lift-.052*y*y,3.44,2.15),(2,y*.54+.65*d,172+lift-.031*y*y,2.9,.68)],7)

def person(i,who=-1):
    skin=25 if i==4 else 4+i
    shirt=24 if i==4 else 8+i
    trim=20 if i==4 else 12+i
    pant=[17,17,18,19,20][i]
    w=[18.4,19.2,16.7,16.2,17.8][i]
    C='chest'
    if who>=0:
        skin,shirt,trim=[(5,10,3),(6,11,17),(4,16,8)][who]
    face(i,skin,who)
    if who>=0:
        if who!=1:
            oval("head",0,-11,0,155,6.4,7.3,7.1,10)
            oval("head",12,9.98,0,162,.21,.41,.44)
            for t in (-1,1):oval("head",3,1.13,9.16*t,153.54,.74,.6,1.16)
        # Each hem follows a weighted average of both legs. Three stitched panels.
        def panel(z,r,d,g,c):
            loft(g,c,[(.4,0,h,a,b) for h,a,b in zip(z,r,d)],16)
        panel([7,10,13,27,54,77,94,100],[15.2,15.6,15.2,14.66,13.71,13.7,13.9,12],
              [21.21,21.1,21,20.53,18.66,17.97,17.66,16.51],
              [('shinL','shinR',.5)]*4+[('thighL','thighR',.5)]*2+['hips']*2,
              [[shirt,3,shirt,shirt,shirt,shirt,shirt],[2,17,2,2,2,2,2],[16,8,16,16,16,16,16]][who])
        if who!=1:
            loft(['hips',('hips','chest',.6),'chest','chest','chest'],trim,
                 [(11,-11,81,2.8,5.96),(13,-7,97,2.78,6.2),(13,1,115,3.6,7.12),(11,8,132,3.53,7.4),(0,13,139,7.6,5.3)],9)
    loft(['hips','hips',('hips',C,.4),C],pant,[(0,0,78,7,13),(0,0,85,11,17),(0,0,92,11.8,16),(0,0,98,10.4,15)],14)
    rows=[(90,11.9,max(w-.6,17.3)),(92,12.25,max(w,17.4)),(98,11.76,w-1.1),(100,11.28,w-1.2),
          (103,11.81,w-1.1),(110,11.52,w-1.55),(116,12,w-.67),(123,12.87,w),(129,12.56,w+.7),(134,10.14,w+.4),(137,8.94,w-3),(140,6.29,7)]
    loft([('hips',C,.2),('hips',C,.25),('hips',C,.49),('hips',C,.8)]+[C]*8,[trim]+[shirt]*10,[(0,0,z,a,d) for z,a,d in rows],16)
    loft([C,C,(C,'head',.64),'head'],skin,[(-1,0,135,6,6.48),(-1,0,141,5.52,5.6),(0,0,146,5.1,5.1),(0,0,151,5.43,5.3)],12)
    loft(C,trim,[(0,0,136,9.82,9.74),(0,0,138,9,9),(0,0,141,6.31,7)],14)
    if i in (1,3):
        for z,a,d in rows[5:9:2]:
            loft(C,trim,[(0,0,z+t,a+.43,d+.53) for t in (-.71,.83)],16)
    else:
        stroke(C,trim,[(a+.15,0,z,1) for z,a,d in rows[4:]],.39)
        for z,a,d in rows[4:10]:oval(C,2,a+.48,0,z,.26,.48,.48,6)
        loft(C,shirt,[(11.71,6,117,.61,1),(11.42,6,119,1,4),(11.71,6,126,1.03,4)],8)
        stroke(C,trim,[(12.8,2,125.6,1),(12.42,6,125.36,1),(11.55,10,125.74,1)],.38)
        for t in (-1,1):
            loft(C,trim,[(12.6,t*5,130,.31,.39),(11.45,t*5.5,134,1.07,3.84),(7.72,t*4.5,140,1.16,3.27)],6)
    for t,k in ((1,'L'),(-1,'R')):
        a,e,h,f,th,cal,foot=[n+k for n in ['arm','elbow','wrist','curl','thigh','shin','foot']]
        joint(f,(0,22*t,72),h)
        loft([a,a,a,a,(a,C,.19),(a,C,.47),(a,C,.74)],[trim,shirt,shirt,shirt,shirt,shirt],
             [(0,t*y,z,r,r*.92) for y,z,r in [(22,110,6.71),(22,112,6.79),(21.8,113,6.36),(21,123,6.85),(19,130,7.65),(18,135,6.88),(15,137,4.31)]],12)
        loft([(h,e,.27),(h,e,.71),e,e,(e,a,.21),(e,a,.5),(e,a,.79),a,a],skin,
             [(x,22*t,z,r,d) for x,z,r,d in [(0,78,3.07,2.31),(0,81,3.46,2.69),(.4,87,3.86,3.17),(.32,96,4.89,4.16),(-.32,101,4.5,4.1),(-.69,104,4.32,3.9),(-.38,107,4.65,4.21),(0,112,5.24,4.79),(0,119,5.65,5.3)]])
        loft([f,(h,f,.44),h,h],skin,[(.51,22*t,70,3.9,1.49),(.49,22*t,73,4.19,1.97),(0,22*t,77,3.42,2.24),(0,22*t,81,2.86,2.18)])
        for j in range(4):
            x=3.27-1.86*j
            z=[64.4,63.6,64.6,66.1][j]
            loft(f,skin,[(x,t*20.2,z,.57,.6),(x,t*20.65,z+.97,.77,.84),(x,t*21.66,68.5,.84,.92),(x,t*22,72,.94,1.19)],7)
        stroke(h,skin,[(3.68,19.36*t,69,.66),(4.8,20*t,72,1.03),(3,21.8*t,76,1.5)],1.14)
        if who<0:
            loft([foot,(foot,cal,.75),cal,cal,cal,cal,cal,(cal,th,.2),(cal,th,.53),(cal,th,.78),th,th,th,(th,'hips',.31),(th,'hips',.8)],pant,
                 [(x,t*y,z,r,d) for x,y,z,r,d in [(0,10,7,5.6,5),(0,10,10,6.11,5.38),(0,10,12,5.73,5.17),(-.48,10,17,5.67,5.54),(-1.31,10,31,7.29,6.42),(-.65,10,40,6.91,6.1),(0,10,43,6.6,6.21),(.1,10,46,7,6.44),(.62,10,48,7.38,6.4),(.12,10,51,7.2,6.62),(0,10,54,7.76,6.91),(.23,9.8,66,9.06,7.4),(0,9,77,10.36,8.25),(-.5,9,86,10.86,8.86),(0,8,92,9.61,8)]],12)
        loft(foot,[1,0,0,0],[(x,10*t,z,r,d) for x,z,r,d in [(6,.2,13.44,5.03),(6,1.9,13.5,5.27),(6,4.1,13.01,5.02),(2.5,7,9.31,4.76),(0,10,5.87,4.26)]],12)
        for x,z in ((9,6.39),(11,5.68)):
            stroke(foot,23,[(x,(10+t*q)*t,z-abs(q)*.21,1) for q in (-3,0,3)],.26)
    if i==0:
        loft('spoon',23,[(.3,-20.6,z,.62,.62) for z in (50,78)],8)
        oval('spoon',23,.3,-20.6,48,2.07,3.5,3.74)
def hands():
    for t,k in ((1,'Left'),(-1,'Right')):
        y=t*11
        f='curl'+k
        joint(f,(6,y,0),k)
        loft(k,[24,24,24,20,24,20],[(0,y,x,r,d) for x,r,d in [(-24,5.57,6.15),(-12,4.66,5.16),(-9,4.94,5.21),(-7,4.1,4.79),(-6,4.26,4.9),(-3,3.86,4.37),(-2,3.94,4.38)]],14,True)
        loft([k,k,k,k,(k,f,.39),f],25,[(0,y,x,r,d) for x,r,d in [(-6,2.82,3.76),(-1,2.2,3.14),(1,2.07,3.47),(4,1.96,4.35),(6,1.59,4.27),(7,1.26,3.97)]],14,True)
        stroke(k,25,[(1,y-t*1.7,0,1.53),(4,y-t*4,-.56,1.4),(6,y-t*5.48,-1,1),(8.34,y-t*5.4,-1.8,.71)],1.19,9)
        for j in range(4):
            yy=y+t*(j*2.01-3)
            end=[13.11,13.91,13.32,11.58][j]
            loft(f,25,[(z,yy+t*(j-1.51)*.032*(x-6),x,r,d) for x,z,r,d in [(5.51,0,1.41,1.13),(7,-.1,1.27,1.02),(8.7,0,1.04,.88),(9.29,0,1.05,.96),(end-1,.65,.91,.8),(end,1.1,.61,.62)]],9,True)
            oval(f,26,end-1,yy+t*(j-1.5)*.15,.25,.84,.63,.18)
            oval(f,30,9.18,yy,1.03,.135,.58,.075,6)
        if t<0:
            bones['wrap']=((9,-8,0),f)
            loft('wrap',[2,27,2,27,2],[(.14,-8,x,1.38,1.17) for x in (7.73,8.2,8.53,9.64,9.88,10.37)],12,True)
import sys
if '--residents' in sys.argv:
    for who,name in enumerate(['Shawl','Veshti','Sari']):
        v,groups,faces,colors,bones=[],[],[],[],dict(bind['Mani'])
        person([4,2,3][who],who)
        build(name,who*85)
    b.ops.wm.save_as_mainfile(filepath=str(out/'Residents.blend'),compress=True)
    (out/'residents.json').write_text(json.dumps(stats,indent=2)+'\n')
    print('RESIDENT',stats)
else:
    for i,name in enumerate(names):
        v,groups,faces,colors,bones=[],[],[],[],dict(bind[name])
        if i<5:person(i)
        else:hands()
        if name=='Hands':bones['wrap']=bones.pop('wrap')
        build(name,i*85)
    b.ops.wm.save_as_mainfile(filepath=str(out/'Friends.blend'),compress=True)
    (out/'stats.json').write_text(json.dumps(stats,indent=2)+'\n')
    print('CAST',stats)

