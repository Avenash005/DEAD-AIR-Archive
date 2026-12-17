"""Blender 5.3 background authoring. Dimensions in centimetres, facing X."""
import bpy as b, json, math
from math import pi,cos,sin
from pathlib import Path
root=Path(__file__).resolve().parents[2]
out=root/'ArtSource/Phase2C'
out.mkdir(exist_ok=True,parents=True)
tmp=root/'Saved/Phase2C'
tmp.mkdir(exist_ok=True,parents=True)
b.ops.wm.read_factory_settings(use_empty=True)
b.context.preferences.filepaths.save_version=0
sc=b.context.scene
sc.unit_settings.system='METRIC'
sc.unit_settings.scale_length=.01
mat=b.data.materials.new('Madras')
mat.use_nodes=True
img=b.data.images.load(str(out/'T_Cloth.png'))
node=mat.node_tree.nodes.new('ShaderNodeTexImage')
node.image=img
node.interpolation='Closest'
mat.node_tree.links.new(node.outputs[0],mat.node_tree.nodes.get('Principled BSDF').inputs[0])
img.pack()
stats={}
def joint(name,p,parent=None):
    bones[name]=(p,parent)
def loft(bone,c,rings,n=10):
    # Centre X, Y, height, front radius, lateral radius
    start=len(v)
    for x,y,z,a,d in rings:
        for i in range(n):
            t=2*pi*(i+.5)/n
            v.append((x+a*cos(t),y+d*sin(t),z))
            groups.append(bone)
    def face(ids):
        faces.append(ids)
        colors.append(c)
    face(list(range(start+n-1,start-1,-1)))
    for k in range(len(rings)-1):
        for j in range(n):
            l=start+k*n+j
            r=start+k*n+(j+1)%n
            face([l,r,r+n,l+n])
    top=start+(len(rings)-1)*n
    face(list(range(top,top+n)))
def oval(bone,c,x,y,z,w,d,h,n=8):
    loft(bone,c,[(x,y,z+h*t,w*s,d*s) for t,s in [(-1,.38),(-.35,1),(.38,1),(1,.4)]],n)
def rect(bone,c,x,y,z,w,d,h):
    loft(bone,c,[(x,y,z+t*h,w*1.414,d*1.414) for t in (-1,1)],4)
def build(name,offset):
    mesh=b.data.meshes.new(name)
    mesh.from_pydata(v,[],faces)
    mesh.update()
    mesh.calc_loop_triangles()
    uv=mesh.uv_layers.new(name='Cloth')
    for p,c in zip(mesh.polygons,colors):
        for k in p.loop_indices:
            x,y,z=v[mesh.loops[k].vertex_index]
            uv.data[k].uv=((c%8+.5+.46*sin(.18*y+.08*x))/8,1-(c//8+.5+.46*cos(.11*z))/8)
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
    for k in bones:
        ids=[i for i,g in enumerate(groups) if g==k]
        if ids:obj.vertex_groups.new(name=k).add(ids,1,'REPLACE')
    assert set(groups)<=set(bones)
    obj.select_set(True)
    b.ops.export_scene.fbx(filepath=str(out/(name+'.fbx')),use_selection=True,object_types={'MESH','ARMATURE'},
        use_mesh_modifiers=False,add_leaf_bones=False,bake_anim=False,axis_forward='-Y',axis_up='Z',use_custom_props=False)
    stats[name]=dict(triangles=len(mesh.loop_triangles),vertices=len(v),bones=len(bones),slots=1)
    (tmp/(name+'.json')).write_text(json.dumps(dict(v=v,f=faces,c=colors,b=bones)))
    rig.name=name+'Rig'
    rig.location.y=offset
def person(i):
    skin=25 if i==4 else 4+i
    shirt=24 if i==4 else 8+i
    trim=20 if i==4 else 12+i
    pant=16+i
    width=[18,21,18,17,19][i]
    joint('root',(0,0,0))
    joint('hips',(0,0,88),'root')
    joint('chest',(0,0,99),'hips')
    joint('head',(0,0,144),'chest')
    joint('lip',(10,0,151),'head')
    joint('eyes',(10,0,159),'head')
    joint('pupils',(11,0,159),'eyes')
    oval('hips',pant,0,0,89,12,16,10)
    loft('chest',shirt,[(0,0,83 if i==0 else 92,13,18),(0,0,101,11,15),(0,0,123,14,width),(0,0,136,10,width+1),(0,0,140,7,10)],12)
    loft('chest',skin,[(0,0,137,6,6),(0,0,150,5,5)])
    loft('chest',trim,[(0,0,136,10,11),(0,0,139,9,9),(0,0,141,7,8)])
    if i in (1,3):
        for z,a in [(110,12.6),(115,13.1),(128,13.1)]:
            loft('chest',trim,[(0,0,z-1,a+.65,width),(0,0,z+1,a+.65,width)],12)
    else:
        for z in range(105,136,6):rect('chest',2,13.6-abs(z-123)*.17,0,z,.55,.7,.65)
        rect('chest',trim,12,7,124,.8,4.1,4.3)
    if i==0:
        loft('chest',trim,[(0,0,80,14,19),(0,0,84,14,19)])
        for s in (-1,1):
            loft('chest',20,[(13,s*9,91,1,2),(13,s*8,129,2,4),(4,s*12,141,6,4)])
    # Tapered jaw, temple, bridge and offset fringe
    jaw=[6,8.3,7.2,6.7,7][i]
    loft('head',skin,[(2,0,146,6,jaw*.66),(1,0,151,9.5,jaw),(0,0,158,11,10),
                      (-1,0,166,11.5,10.5),(-2,0,171,9,8),(-2,0,174,4,4)],12)
    loft('head',skin,[(11,0,154,1.5,1.6),(11.7,0,155,2.1,1.6),(10,0,160,.8,1)],6)
    oval('lip',21,10.25,0,151.6,.7,3 if i!=1 else 4,.58)
    for s in (-1,1):
        oval('head',skin,0,9.9*s,156,2.4,1.5,3.3)
        oval('eyes',2,10.35,4.35*s,159,.78,2.57,1.22 if i!=3 else .82)
        oval('pupils',0,11,4.25*s,159,.64,1,1.06 if i!=3 else .73)
        loft('head',0,[(10,4.7*s,161.1,.62,2.95),(10,4.3*s,162.35,.6,2.5)],6)
        if i==0:oval('head',3,.5,10.6*s,152,1,1,1.7,6)
        if i==2:
            for t in (-1,1):
                rect('head',0,11.8,s*4.6,159+t*2.45,.35,3.65,.32)
                rect('head',0,11.8,s*4.6+t*3.45,159,.35,.34,2.6)
    if i==2:
        rect('head',0,12,0,159,.34,1,.35)
        oval('head',0,10.85,0,153,.85,4.6,.88)
    if i==0:oval('head',22,10.2,0,163,.65,.77,.8,6)
    loft('head',0,[(-6,0,154,5,10),(-4,0,164,14,11.5),(-1,0,169,13,12),(-3,0,174,10,9),(-3,0,176,5,5)],12)
    if i==0:
        for j in range(5):oval('head' if j<2 else 'chest',0,-12,j%2,158-j*7,5-j*.4,5-j*.34,5)
        oval('head',2,-12,0,158,5.7,5.4,2)
    elif i==1:
        for j in range(9):oval('head',1 if j%3==0 else 0,6*cos(j*2.4),8*sin(j*2.4),171+j%3,7,5,5,7)
    elif i in (3,4):
        for j in range(3):oval('head',0,9,-5+3*j,166-j,3,2.4,5)
    for s,side in ((1,'L'),(-1,'R')):
        def limb(k):return k+side
        a,e,h=map(limb,['arm','elbow','wrist'])
        joint(a,(0,19*s,133),'chest')
        joint(e,(0,22*s,104),a)
        joint(h,(0,22*s,80),e)
        loft(a,shirt,[(0,s*22,111,6.5,6.5),(0,s*21,131,7.6,7.2),(0,s*18,138,5,4.5)])
        loft(a,trim,[(0,s*22,110,7,6.8),(0,s*22,113,7,6.8)])
        oval(a,skin,0,s*22,108,5,5,8)
        loft(e,skin,[(0,s*22,78,3.5,3.5),(0,s*22,98,5.4,5.4),(0,s*22,107,4.9,5)])
        if i==0:oval(e,3,0,s*22,84,4.5,4.5,1.4)
        oval(h,skin,.2,s*22,74,4.1,3,8)
        oval(h,skin,4,s*22,75,1.75,2,4)
        th,cal,foot=map(limb,['thigh','shin','foot'])
        joint(th,(0,s*9,87),'hips')
        joint(cal,(0,s*10,48),th)
        joint(foot,(0,s*10,8),cal)
        loft(th,pant,[(0,s*10,44,8,7),(0,s*10,65,10,8),(0,s*9,92,11,9)])
        loft(cal,pant,[(0,s*10,8,6,6),(0,s*10,32,8,7),(0,s*10,51,8.3,7)])
        oval(foot,skin,5,s*10,5,12.5,5.5,5)
    # A serving spoon in the cook's hand
    if i==0:
        joint('spoon',(1,-22,73),'wristR')
        rect('spoon',23,0,-22,63,1,1,13)
        oval('spoon',23,0,-22,48,2.4,4.3,4)
    else:joint('spoon',(1,-22,73),'wristR')
def hands():
    joint('root',(0,0,0))
    for sign,k in ((1,'Left'),(-1,'Right')):
        y=sign*11
        joint(k,(0,y,0),'root')
        rect(k,24,-13,y,0,10,5,4)
        rect(k,20,-5,y,0,1,5.2,4.2)
        oval(k,25,2,y,0,6,4.5,2.5)
        oval(k,25,5,y-sign*4,0,4,1.9,1.8)
        for j in range(4):
            yy=y+sign*(j*2.1-3)
            oval(k,25,8.3,yy,0,4.3-abs(j-1)*.54,1.06,1.33)
            oval(k,26,11.2-abs(j-1)*.54,yy,1,.94,.74,.28,6)
        if sign<0:
            joint('wrap',(9,yy+6,0),k)
            rect('wrap',2,9.2,yy+6,0,2,1.22,1.64)
            rect('wrap',27,9.2,yy+6,1.7,.55,1.19,.13)
for i,name in enumerate(['Meena','Ravi','Selva','Arun','Karthik','Hands']):
    v,groups,faces,colors,bones=[],[],[],[],{}
    if i<5:person(i)
    else:hands()
    build(name,i*85)
b.ops.wm.save_as_mainfile(filepath=str(out/'Friends.blend'),compress=True)
(out/'stats.json').write_text(json.dumps(stats,indent=2)+'\n')
print('CAST',stats)
