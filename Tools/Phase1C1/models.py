"""Window-facing scenery. Axes in cm, local X towards street."""
from pathlib import Path
import random
root=Path(__file__).resolve().parents[2]
common=(root/'Tools/Phase1B/models.py').read_text().split('# Unit modules')[0]
exec(common.replace("out/'surfaces.json'","root/'ArtSource/Phase1B/surfaces.json'").replace('Saved/Phase1B','Saved/Phase1C1'))
out.mkdir(exist_ok=True,parents=True)
rng=random.Random(231098)
r=rng.uniform
choice=rng.choice
for name in 'Mist Far Middle Plaster Teal Band Shade Black Glow Amber Wet LeafDark LeafBlue RainSilver Glass'.split():
    mats[name]=bpy.data.materials.new(name)
# Angular skyline with isolated lights. Distant layer is cool and lower contrast.
box('Mist',5000,0,0,80,60000,28000)
for j in range(-15,16):
    h=r(100,1450)
    y=j*810
    box('Far',3600,y,h-1500,300,835,3000)
    box('Far',3570,y,h+80,245,210,160)
    for i in range(6):
        box(choice(['Middle','Middle','Amber']),3430,y+r(-320,320),h-r(100,1200),8,70,55)
end('Horizon',0)
for j in range(-7,8):
    y=j*585
    z=choice([115,345,420,650])
    box('Middle',2100,y,z-990,370,572,1980)
    post('Middle',2090,y+90,z,74,141)
    for h in range(z-150,-450,-270):
        for k in range(-2,3):
            box(choice(['Far','Far','Middle','Amber']),1910,y+k*100,h,4,53,86)
end('District',0)
for i in range(3):
    # Stepped terraces, sunshades, verandas, pipe runs and black ribbed water tanks.
    wall=['Plaster','Teal','Band'][i]
    h=[342,630,300][i]
    box(wall,200,0,h-520,400,650,1040)
    for z in range(h,-601,-287):
        box('Band',-39,0,z,103,664,16)
        box('Shade',-2,0,z-31,6,647,43)
        for y in (-213,0,213):
            light=choice(['Shade','Glow','Amber','Black'])
            box('Black',-9,y,z-139,16,126,148)
            box(light,-18,y,z-138,4,112,128)
            for a in (-35,0,35):
                box('Black',-21,y+a,z-139,5,4,141)
            box('Black',-22,y,z-140,5,118,5)
            box('Band',-26,y,z-61,57,154,9)
            box(wall,-40,y+99,z-142,75,19,282)
        for a in (0,34,84):
            box('Black',-87,0,z-270+a,6,648,5)
        for y in range(-310,311,24):
            box('Black',-87,y,z-228,4,4,87)
        for y in (-298,287):
            post('Shade',-59,y,z-275,18,32,24)
            for t in range(5):
                pipe('LeafDark',(-59,y,z-245),(-59+r(-15,15),y+r(-24,24),z-r(176,218)),8,.3,4)
        if i!=2:
            for y in (-149,-85):
                box(choice(['Teal','Band','Shade']),-91,y,z-220,5,53,83)
        post('Shade',-8,-305,z-286,6,285)
    box(wall,0,0,h+29,21,657,57)
    box('Band',0,0,h+58,27,668,6)
    box(wall,189,159,h+58,196,199,114)
    for y in ([-92] if i else [-204,-51]):
        post('Black',118,y,h,65,145)
        for a in (13,47,86,122,145):
            post('Shade',118,y,h+a,69,6)
        post('Black',118,y,h+145,36,13)
    post('Black',111,211,h+80,3,184)
    for a in range(210,268,18):
        box('Black',111,211,h+a,4,106,3)
    end('Terrace'+str(i),0)
box('Wet',800,0,-475,2500,5300,10)
for i in range(260):
    box(choice(['Shade','Middle','Band']),r(0,950),r(-1500,1500),-469, r(6,95),r(2,10),1,.03)
for y in (-785,112,1020):
    post('Shade',410,y,-470,12,882,6)
    for z in [319,395]:
        box('Black',410,y,z,125,7,6)
    pipe('Black',(410,y,43),(323,y,98),5)
    box('Black',309,y,99,57,29,9)
    box('Glow',309,y,91,53,26,9)
    for j in range(4):
        x=366+j*27
        post('Black',x,y,395,5,14)
for j in range(5):
    x=366+j*27
    for y in (-1682,-785,112,1020):
        def wire(t): return x,y+t*(908 if y==112 else 897),(409 if j<4 else 319)-(44+j*10)*sin(pi*t)
        for a in range(10):
            pipe('Black',wire(a/10),wire((a+1)/10),1.4,n=4)
end('Street',0)
def frond(p,a,length,m,drop):
    def pt(t,s=0):
        d=length*t
        return Vector(p)+Vector((d*cos(a)-s*sin(a),d*sin(a)+s*cos(a),length*(.37*sin(pi*t)+t*drop)-abs(s)*.8))
    for j in range(12):
        t=j/12
        pipe(m,pt(t),pt(t+.085),length*.009,n=4)
        for side in (-1,1):
            w=side*length*(.045+.129*sin(pi*t))
            solid(m,[pt(t),pt(t+.16,w),pt(t+.069),pt(t+.14,w*.56)+Vector((0,0,length*.031))],
                  [(0,1,3),(3,1,2),(0,3,2),(2,1,0)])
for j in range(13):
    z=-470+j*58
    pipe('Black',(j*6,0,z),(j*6+6,0,z+59),15-j*.5,14-j*.5)
for j in range(16):
    frond((78,0,284),j*2.4,r(145,249),choice(['LeafDark','LeafBlue']),r(-.69,.39))
end('Coconut',0)
# Separate repeatable sheets. Drift is restricted to the plane parallel to each opening.
for name,count,span,depth,period in [('Squall',390,720,155,320),('Trickle',64,158,0,145)]:
    glass=name=='Trickle'
    for i in range(count):
        x,y,z=r(0,depth),r(-span/2,span/2),r(0,period)
        h=r(.35,6) if glass else r(6,23)
        w=r(.041,.13) if glass else r(.095,.22)
        for repeat in (-1,0,1):
            a=z+period*repeat
            pipe('Glass' if glass else 'RainSilver',(x,y,a),(x,y+h*(.02 if glass else .17),a+h),w,w*.36,3)
    end(name,0)

def fabric(cols,rows,point,cloth):
    for j in range(rows):
        for i in range(cols):
            q=[point(x/cols,y/rows) for x,y in [(i,j),(i+1,j),(i+1,j+1),(i,j+1)]]
            solid(cloth(j),q,[(0,1,2),(2,3,0),(2,1,0),(0,3,2)])
def fold(u,v):
    return (3*sin(38*u+1.9*sin(5*v))+2*sin(10*u)-5*(1-v)**2,
            42*u*(1-.36*sin(v*pi))+6*sin(v*pi),153*v+(1-v)*(3*sin(16*u)-6))
fabric(74,25,fold,lambda j:'Teak' if j in (1,3,23) else 'Drape')
end('Gather',0)
def cover(u,v):
    y=196*v-98
    return (133*u-94+2*sin(12*v)*u, min(79,max(-79,y))+.9*sin(26*u),
            64-max(abs(y)-73,0)*1.24+2*sin(24*u+5*v)+sin(31*v+u*7)+3*sin(6*v+u*9)**4)
fabric(55,50,cover,lambda j:'Drape' if j in [2,4,45,47] else 'Quilt')
end('Kantha',0)
lathe('Drape',0,0,0,[(0,11),(26,17),(27,19),(30,19),(30,15),(26,15)])
post('Teak',0,0,26,16,1)
for j in range(10):
    a=j*2.4
    p=(13*cos(a),13*sin(a),r(44,97))
    pipe('Leaf',(0,0,25),p,.52,n=5)
    frond(p,a,r(22,44),'Leaf',r(-1,.45))
end('Fern',0)
# Hall shelf with tapes, letters, binocular case and brass oil lamp
box('Oak',-10,0,0,23,112,4)
for y in (-44,44):
    pipe('Iron',(0,y,-21),(-20,y,-1),1.1)
for j in range(9):
    box(choice(['Teak','Lagoon','Drape','Oak']),-9,-36+j*3,12,14,2.9,r(18,22))
    box('Milk',-16.2,-36+j*3,8,.5,2.6,1.5)
for j in range(5):
    box('Cotton',-11,6,2.4+j*.8,14,22,.65,r(-.18,.18))
lathe('Brass',-11,33,0,[(2,7),(4,7),(6,2),(18,1),(21,6),(25,8),(25,7),(22,4)])
end('Shelf',.12)
# Framed group of landscape print, miniature souvenir and old snapshots
for y,z,w,h,m in [(0,0,59,44,'Marina'),(52,11,26,22,'Kolam'),(49,-17,19,19,'Marina'),(-53,-6,30,39,'Kolam')]:
    box('Teak',-1,y,z,3,w,h)
    box('Cotton',-3,y,z,1,w-4,h-4)
    box(m,-4,y,z,.6,w-10,h-10)
end('Frames',0)
for j in range(3):
    box(['Lagoon','Drape','Oak'][j],0,0,1.4+2.8*j,23,16,2.8,j*.14)
    box('Cotton',-.34,0,1.4+2.8*j,23,15,2,j*.14)
lathe('Alloy',1,15,0,[(0,4),(10,5),(10,4.7),(1,3)])
for i in range(4):
    pipe(choice(['Teak','Brass','Iron']),(1,15,1),(r(-6,8),r(10,20),r(16,21)),.48,n=6)
end('Homework',.09)
for i in range(70):
    y=r(-55,55)
    box(choice(['Stone','Teak','Oak']),-.2,y,r(0,5),.35,r(.4,4),r(.1,1.6))
end('Scuff',0)
(out/'models.json').write_text(json.dumps(models,indent=2))
