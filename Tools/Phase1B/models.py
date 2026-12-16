"""Generate independent FBX props. Design coordinates in UE centimetres, local front faces -X."""
import bpy, bmesh, json, shutil, math, hashlib
from math import sin, cos, pi, tau
from mathutils import Vector
from pathlib import Path

root=Path(__file__).resolve().parents[2]
out=root/'Saved/Phase1B'
assert shutil.disk_usage(root).free>16*1024**3
bpy.ops.wm.read_factory_settings(use_empty=True)
scene=bpy.context.scene
scene.unit_settings.scale_length=.01
surfaces=json.loads((out/'surfaces.json').read_text())
mats={name:bpy.data.materials.new(name) for name in surfaces}
models={}
verts,faces,keys=[],[],[]
def solid(mat,vs,fs):
    base=len(verts)
    verts.extend((x,-y,z) for x,y,z in vs)
    faces.extend([tuple(i+base for i in f) for f in fs])
    keys.extend([mat]*len(fs))
def box(mat,x,y,z,a,b,c,angle=0):
    co,si=cos(angle),sin(angle)
    vs=[(x+i*co-j*si,y+i*si+j*co,z+k) for k in (-c/2,c/2)
        for i,j in [(-a/2,-b/2),(a/2,-b/2),(a/2,b/2),(-a/2,b/2)]]
    solid(mat,vs,[(0,3,2,1),(4,5,6,7),(0,1,5,4),(1,2,6,5),(2,3,7,6),(3,0,4,7)])
def pipe(mat,p,q,r,s=None,n=12):
    p,q=Vector(p),Vector(q)
    axis=(q-p).normalized()
    u=axis.cross(Vector((0,0,1)) if abs(axis.z)<.95 else Vector((1,0,0))).normalized()
    v=axis.cross(u)
    vs=[pt+rad*(cos(i*tau/n)*u+sin(i*tau/n)*v) for pt,rad in [(p,r),(q,s or r)] for i in range(n)]
    solid(mat,vs,[list(reversed(range(n))),list(range(n,2*n))]+[(i,(i+1)%n,n+(i+1)%n,i+n) for i in range(n)])
def post(mat,x,y,z,r,h,s=None,n=16):
    pipe(mat,(x,y,z),(x,y,z+h),r,s,n)
def lathe(mat,x,y,z,profile,n=20):
    vs=[(x+r*cos(i*tau/n),y+r*sin(i*tau/n),z+h) for h,r in profile for i in range(n)]
    fs=[(j+i,j+(i+1)%n,j+n+(i+1)%n,j+n+i) for j in range(0,len(vs)-n,n) for i in range(n)]
    solid(mat,vs,[list(reversed(range(n))),list(range(len(vs)-n,len(vs)))]+fs)
def end(name,bevel=.32):
    mesh=bpy.data.meshes.new('SM_'+name)
    mesh.from_pydata(verts,[],faces)
    mesh.update()
    slots=list(dict.fromkeys(keys))
    for k in slots:
        mesh.materials.append(mats[k])
    for f,key in zip(mesh.polygons,keys):
        f.material_index=slots.index(key)
    bm=bmesh.new()
    bm.from_mesh(mesh)
    bmesh.ops.recalc_face_normals(bm,faces=bm.faces[:])
    if bevel:
        bmesh.ops.bevel(bm,geom=bm.edges[:],offset=bevel,segments=1,affect='EDGES',clamp_overlap=True)
    bm.to_mesh(mesh)
    bm.free()
    mesh.update()
    uv=mesh.uv_layers.new(name='TileUV')
    for f in mesh.polygons:
        k=slots[f.material_index]
        axis=max(range(3),key=lambda i:abs(f.normal[i]))
        points=[]
        for idx in f.loop_indices:
            x,y,z=mesh.vertices[mesh.loops[idx].vertex_index].co
            points.append([(-y,z),(x,z),(-y,x)][axis])
        scale={'Oak':65,'Teak':60,'Tile':88,'Oxide':120,'Lime':210,'Sea':160,'Indigo':160,'Quilt':78}.get(k,80)
        for idx,(u,v) in zip(f.loop_indices,points):
            if k in {'Date','Dial','Daily','Static','Rain','Mat','Marina','Kolam','Watcher'}:
                us,vs=zip(*points)
                u=(u-min(us))/max(.001,max(us)-min(us))
                v=(v-min(vs))/max(.001,max(vs)-min(vs))
            else:
                u,v=u/scale,v/scale
            uv.data[idx].uv=(u,v)
    obj=bpy.data.objects.new(mesh.name,mesh)
    scene.collection.objects.link(obj)
    obj.select_set(True)
    bpy.context.view_layer.objects.active=obj
    file=out/(mesh.name+'.fbx')
    bpy.ops.export_scene.fbx(filepath=str(file),use_selection=True,bake_anim=False,add_leaf_bones=False,
                             use_tspace=False,mesh_smooth_type='FACE',use_triangles=True)
    models[name]=dict(slots=slots,triangles=sum(len(f.vertices)-2 for f in mesh.polygons),
                      size_cm=[round(d,2) for d in obj.dimensions],sha256=hashlib.sha256(file.read_bytes()).hexdigest())
    bpy.data.objects.remove(obj,do_unlink=True)
    verts.clear()
    faces.clear()
    keys.clear()

# Unit modules. All wall and trim extents are centred for explicit opening cuts.
for m in ['Lime','Sea','Indigo','Oxide','Oak','Teak','Tile','Stone','Milk','Iron','Brass','Charcoal','Cotton','Rain','Lagoon']:
    box(m,0,0,0,100,100,100)
    end('Panel'+m,0)
box('Oak',50,10,25,100,20,50)
end('Sill',0)
box('Teak',0,0,107,5,105,214)
for z,h in [(51,75),(151,97)]:
    box('Oak',-3,0,z,2,85,h)
    box('Teak',-4.2,0,z,.8,75,h-10)
    box('Oak',-4.8,0,z,.7,70,h-15)
for y in (-46,46):
    for z in (20,99,194):
        pipe('Brass',(-4,y,z),(-6,y,z),1.1)
box('Brass',-6,36,105,2,6,17)
pipe('Brass',(-6,36,107),(-11,36,107),1.6)
pipe('Brass',(-11,36,107),(-11,24,107),1.7)
end('Door',.25)
for y in (-79,0,79):
    box('Teak',0,y,65,12,6,130)
for z in (2,127):
    box('Oak',0,0,z,13,164,6)
for y in range(-70,71,14):
    pipe('Iron',(-3,y,4),(-3,y,125),.8,n=8)
for z in (28,88):
    box('Iron',-4,0,z,2,154,2)
for y in range(-63,64,28):
    for sign in (-1,1):
        pipe('Iron',(-4,y,58),(-4,y+sign*7,43),.65,n=6)
        pipe('Iron',(-4,y,58),(-4,y+sign*7,73),.65,n=6)
box('Stone',-5,0,-2,29,177,5)
end('Grille',.16)
for i in range(14):
    box('Drape',3*(i%2),i*3.25,75,1.5,5,150+2*sin(i*1.2),(-1)**i*.72)
    box('Teak',3*(i%2)-.8,i*3.25,10,1.7,5,2,(-1)**i*.72)
    if not i%2:
        post('Brass',1,i*3.25,150,.9,5)
end('Curtain',.13)
# Television, inset screen, stepped case, ribbed speaker and twin antennae.
box('Teak',0,0,24,44,73,48)
box('Charcoal',-22,0,24,5,70,45)
box('Iron',-25,-6,24,3,54,40)
box('Charcoal',-26.6,-6,24,1.7,52,38)
box('Static',-27.55,-6,24,.6,49,35)
for z in (36,26):
    pipe('Alloy',(-24,27,z),(-27,27,z),3.5)
    box('Charcoal',-27.4,27,z,.9,1.1,5)
for z in range(6,20,2):
    box('Iron',-25,27,z,1,11,1)
box('Signal',-25.4,24,21,1,1.5,1)
post('Iron',6,0,48,5,4)
for s in (-1,1):
    pipe('Alloy',(6,0,51),(8,s*28,82),.45,n=8)
    post('Charcoal',8,s*28,81,1,2)
for y in (-30,30):
    box('Charcoal',0,y,-1,30,4,2)
end('Television',.23)
for x in (-21,21):
    for y in (-52,52):
        post('Teak',x,y,0,3,16,4)
for z in (16,42,63):
    box('Oak',0,0,z,54,122,4)
for y in (-58,-28,28,58):
    box('Teak',0,y,39,50,3,47)
box('Teak',24,0,39,3,116,46)
for y in (-43,43):
    box('Oak',-25,y,39,3,28,43)
    box('Teak',-27,y,39,1.5,21,36)
    box('Brass',-29,y,47,2,2,10)
box('Iron',-6,0,21,37,48,6)
box('Charcoal',-25,0,21,1,26,3)
for i in range(4):
    box(['Milk','Cane','Sea','Charcoal'][i],-3,i*6-16,52,32,5,16)
end('Stand',.52)
for x in (-18,18):
    for y in (-18,18):
        pipe('Milk',(x*1.25,y*1.25,1.1),(x,y,44),2.35,3.25,8)
box('Milk',0,0,44,46,46,5)
for y in (-21,21):
    pipe('Milk',(18,y,44),(28,y,87),3.4,3.0,8)
    pipe('Milk',(-15,y,44),(-18,y,65),2.3)
    box('Milk',2,y,65,43,5,3)
for y in range(-15,16,5):
    pipe('Milk',(18,y,45),(28,y,85),1.8,n=8)
box('Milk',27,0,85,6,48,8)
end('Chair',.65)
for x in (-34,34):
    for y in (-55,55):
        post('Teak',x,y,0,3.4,69,4.6,8)
        post('Oak',x,y,6,4,6)
for x in (-34,34):
    box('Teak',x,0,66,5,116,12)
box('Oak',0,0,75,86,134,6)
end('Table',1)
box('Daily',0,0,.5,42,33,1)
end('Paper',.14)
box('Mat',0,0,.35,150,215,.7)
end('Rug',0)
for x in (-90,90):
    for y in (-69,69):
        box('Teak',x,y,19,8,8,38)
box('Teak',0,0,30,201,155,17)
box('Oak',94,0,56,8,156,86)
for y in range(-65,66,13):
    box('Teak',89,y,78,3,7,29)
box('Cotton',0,0,47,184,147,18)
box('Quilt',-27,0,55,133,150,7)
for y in (-75,75):
    box('Quilt',-27,y,42,133,3,28)
box('Drape',28,0,60,16,150,4)
end('Cot',1.35)
box('Cotton',0,0,7,40,62,14)
end('Pillow',5.4)
box('Sea',0,0,98,57,119,186)
for y in (-29,29):
    box('Lagoon',-29,y,99,3,56,178)
    box('Iron',-31,y,171,1,35,1)
    for z in (157,160,163):
        box('Sea',-31,y,z,.8,23,1)
    box('Brass',-33,y*.26,98,4,3,19)
for y in (-49,49):
    box('Iron',0,y,4,48,6,8)
box('Indigo',0,0,192,61,124,5)
end('Almirah',.34)
for s in (-1,1):
    box('Teak',0,s*61,55,30,4,110)
for z in (3,40,75,108):
    box('Oak',0,0,z,33,128,4)
    box('Brass',-17,0,z+2,1.5,126,2)
end('Shelf',.42)
lathe('Alloy',0,0,0,[(0,10),(2,13),(12,15),(18,13),(19,15),(21,15),(21.5,12),(22,10)])
post('Iron',0,0,22,3,3)
for s in (-1,1):
    box('Iron',0,s*16,15,6,9,3)
end('Pot',.18)
lathe('Alloy',0,0,0,[(0,5),(1,5.6),(15,7),(16,7.6),(16,6.8),(2,4.7)])
end('Tumbler',.08)
for z in range(0,12,3):
    lathe('Alloy',0,0,z,[(0,9),(2,13),(3,13.5),(3,12),(1,9)])
end('Plates',.13)
lathe('Lagoon',0,0,0,[(0,12),(3,14),(23,19),(31,17),(38,9),(43,9),(44,11)])
post('Cane',0,0,44,11.5,3)
for z in (11,16,21):
    post('Lagoon',0,0,z,16+z*.16,1)
end('Kudam',.15)
post('Brass',0,0,0,8,20)
post('Teak',0,0,20,8.4,3)
box('Milk',-8,0,11,1,8,6)
end('Tin',.23)
box('Alloy',0,0,6,42,74,12)
for y in (-21,21):
    post('Iron',0,y,12,13,2)
    pipe('Charcoal',(-21,y,6),(-25,y,6),3)
    for a in range(4):
        box('Charcoal',10*cos(a*pi/2),y+10*sin(a*pi/2),15,9,2,3,a*pi/2)
end('Hob',.45)
pipe('Teak',(0,0,0),(-6,0,0),21,n=40)
pipe('Brass',(-6,0,0),(-7,0,0),19.5,n=40)
pipe('Dial',(-7,0,0),(-7.3,0,0),18.5,n=40)
end('Clock',.08)
box('Cotton',0,0,0,1.6,38,51)
box('Date',-1,0,0,.55,37,50)
box('Iron',-1,0,25,2,40,1)
end('Calendar',.12)
box('Teak',0,0,0,3,21,14)
box('Milk',-1.7,0,0,1.3,19,12)
for y in (-6,-2,2,6):
    box('Charcoal',-2.6,y,0,1,2.7,6)
    box('Milk',-3,y,1,1.5,2.2,3)
end('Switch',.18)
box('Milk',0,0,0,6,125,7)
pipe('Fluor',(-5,-58,0),(-5,58,0),2.25)
end('Tube',.34)
post('Teak',0,0,-9,10,9,6)
post('Iron',0,0,-41,1.7,35)
lathe('Teak',0,0,-46,[(0,6),(3,13),(10,14),(12,8)])
post('Brass',0,0,-42,14.4,1.4)
for i in range(3):
    a=i*tau/3+.3
    box('Teak',38*cos(a),38*sin(a),-40,57,12,1.35,a)
    box('Brass',17*cos(a),17*sin(a),-39,13,4,1.3,a)
end('Fan',.4)
box('Teak',0,0,0,4,86,65)
box('Brass',-2.3,0,0,1,79,58)
box('Cotton',-3,0,0,1,77,56)
box('Marina',-3.7,0,0,.6,70,49)
end('Print',.12)
box('Kolam',0,0,.1,94,94,.2)
end('Threshold',0)
lathe('Cane',0,0,0,[(0,10),(24,15),(25,17),(29,17),(29,14),(26,14)])
post('Teak',0,0,26,14,1)
for i in range(13):
    a=i*2.4
    h=57+(i%4)*10
    r=13+(i%3)*6
    tip=(r*cos(a),r*sin(a),h)
    pipe('Sea',(0,0,26),tip,.55,n=6)
    p=Vector(tip)
    along=Vector((cos(a),sin(a),0))
    side=Vector((-sin(a),cos(a),0))
    for j in (-1,1):
        mid=p+along*10+side*j*4
        solid('Leaf',[p,mid+side*7,mid+along*15-Vector((0,0,13)),mid-side*7,mid+Vector((0,0,5)),mid-Vector((0,0,1))],
              [(0,1,4),(1,2,4),(2,3,4),(3,0,4),(5,1,0),(5,2,1),(5,3,2),(5,0,3)])
end('Palm',0)
box('Oak',0,0,5,46,49,8)
box('Teak',0,0,30,43,46,44)
box('Oak',0,0,54,49,51,5)
for z in (20,41):
    box('Oak',-22,0,z,2,41,18)
    pipe('Brass',(-23,0,z),(-26,0,z),2)
end('Sideboard',.65)
post('Brass',0,0,0,10,2)
post('Brass',0,0,2,1.4,29)
post('Lamp',0,0,23,14,16,8)
for z,r in [(23,14.3),(39,8.5)]:
    post('Brass',0,0,z,r,1)
end('Lamp',.21)
box('Enamel',0,0,4,22,24,8)
for i in range(3):
    for j in range(4):
        box('Milk',-8+j*3.3,i*4-4,8.4,2.6,3,1)
for j in (-10,10):
    post('Charcoal',6,j,8,3.8,5)
pipe('Enamel',(6,-12,13),(6,12,13),2.6)
for j in (-11,11):
    pipe('Enamel',(6,j,12),(6,j,15),4)
prev=(7,12,13)
for i in range(1,29):
    pt=(7-i*.88,13+i*.22+sin(i*2),13-i*.41)
    pipe('Charcoal',prev,pt,.46,n=6)
    prev=pt
end('Phone',.22)
lathe('Enamel',0,0,0,[(0,13),(4,13),(7,16),(11,17),(43,17),(49,14),(52,6),(55,6)])
post('Brass',0,0,55,3,4)
for i in range(4):
    a=i*pi/2
    post('Enamel',10*cos(a),10*sin(a),50,1,13)
lathe('Enamel',0,0,61,[(0,11),(3,11),(3,9),(0,9)])
end('Cylinder',.25)
for y in (-36,36):
    box('Teak',0,y,0,7,4,27)
box('Oak',0,0,0,4,73,24)
for y in range(-32,33,5):
    box('Iron',-2,y,0,1,3,19)
end('Vent',.14)
# Surface-mounted conduit and a long switched drop.
box('Milk',0,0,0,2,2,126)
for z in (-55,0,55):
    box('Iron',-.5,0,z,2.5,3,1.5)
end('Wire',.16)
box('Watcher',0,0,0,1,146,130)
end('RainFigure',0)
box('Charcoal',0,0,1.35,10.5,18.8,2.7)
for y in (-5,5):
    post('Iron',0,y,2.7,3.35,.17)
    post('Milk',0,y,2.87,1.9,.12)
    post('Charcoal',0,y,3,1,.09)
box('Cotton',0,0,2.9,6.6,3.5,.3)
box('Enamel',-3,0,3.1,.6,3.5,.18)
end('VHS',.08)
box('Teak',0,0,12,13,37,24)
box('Iron',-7,0,12,2,34,21)
for i in range(10):
    box('Charcoal',-8,i*1.5-15,12,1,.74,18)
box('Milk',-8.2,8,17,.5,14,4)
for i in range(8):
    box('Iron',-8.6,2+i*1.7,17,.4,.32,2)
for y in (4,12):
    pipe('Alloy',(-8,y,8),(-10,y,8),2.5)
for y in (-11,11):
    post('Charcoal',0,y,24,1,7)
box('Charcoal',0,0,31,3,24,2)
pipe('Alloy',(4,-13,24),(4,-26,44),.35,n=8)
end('Radio',.14)
box('Oak',0,0,0,3,67,6)
for i in range(4):
    y=-24+i*16
    box('Brass',-3,y,0,6,1,1)
    pipe('Alloy',(-5,y,1),(-5,y,-23-i*3),.8)
    if i%2:
        pipe('Alloy',(-5,y,-24-i*3),(-7,y,-24-i*3),5)
    else:
        box('Alloy',-5,y,-25-i*3,1,7,9)
end('Utensils',.14)
box('Iron',0,0,0,12,53,45)
box('Lagoon',-6,0,0,2,50,42)
box('Charcoal',-7,0,4,2,40,15)
for i in range(5):
    box('Milk',-9,-15+i*7.5,4,3,6,12)
    box('Enamel' if i==3 else 'Iron',-11,-15+i*7.5,6 if i==3 else 2,2,4,5)
box('Cotton',-8,0,-10,1,27,4)
end('FuseBox',.23)
(out/'models.json').write_text(json.dumps(models,indent=2))
(out/'queue.json').write_text(json.dumps(dict(meshes=list(models),surfaces=surfaces,existing=list(surfaces))))
print('Exported',len(models),'meshes')
