"""Original blocking models, centimetres, facing local -X."""
from pathlib import Path
root=Path(__file__).resolve().parents[2]
out=root/'Saved/Phase2A'
out.mkdir(parents=True,exist_ok=True)
common=(root/'Tools/Phase1B/models.py').read_text().split('# Unit modules')[0]
exec(common.replace("out/'surfaces.json'","root/'ArtSource/Phase1B/surfaces.json'").replace('Saved/Phase1B','Saved/Phase2A'))
palette=dict(Skin=(.43,.18,.095),Copper=(.30,.104,.053),Hair=(.026,.017,.022),
             Turmeric=(.96,.45,.036),Red=(.65,.048,.035),Jade=(.035,.4,.34),
             Blue=(.105,.23,.58),Plum=(.38,.09,.24),Denim=(.046,.065,.104))
for k in palette: mats[k]=bpy.data.materials.new(k)
names=['Meena','Ravi','Selva','Arun','Karthik']
shirts=['Turmeric','Red','Jade','Blue','Plum']
for i,name in enumerate(names):
    skin='Copper' if i in (1,2) else 'Skin'
    shirt=shirts[i]
    for pose in (['','Sit'] if i<3 else ['','Rest'] if i==3 else ['']):
        seated=pose=='Sit'
        h=12 if seated else 86
        tall=[0,4,7,1,3][i]
        neck=h+49+tall
        lathe(shirt,0,0,h-5,[(0,18),(28,15),(neck-h-2,20),(neck-h+3,9)],10)
        post(skin,0,0,neck-4,6,10)
        lathe(skin,0,0,neck,[(3,6),(11,11),(23,11),(27,8)],10)
        post('Hair',1,0,neck+21,12,8,9,10)
        box('Hair',8,0,neck+17,8,17,13)
        if i==0:
            post('Hair',13,0,neck-16,5,36,6)
            post('Red',13,0,neck+13,6,2)
            box('Red',-11.2,0,neck+20,.7,1,1)
        if i==2:
            box('Hair',-10,0,neck+11,2,8,1.5)
        if i==1: post('Hair',0,0,neck+27,10,6,7)
        for s in [-1,1]:
            box('Hair',-10.7,s*4,neck+16,1,2,.55 if pose=='Rest' else 1.7)
            box('Hair',-10.4,s*4,neck+18.9,1,4,.75)
            box(skin,0,s*10,neck+13,4,3,6)
            elbow=(-9,s*23,h+19)
            pipe(shirt,(0,s*15,neck-6),elbow,7,5,8)
            hand=(-29,s*10,h+(15 if seated else 25 if i==0 else 3))
            if pose=='Rest': hand=(-12,s*15,h-3)
            pipe(skin,elbow,hand,4.4,3.1,8)
            pipe(skin,hand,(hand[0]-6,hand[1],hand[2]-2),4,3,7)
            knee=(-27,s*26,14) if seated else (-4,s*10,45)
            heel=(-39,-s*6,7+s*2) if seated else (0,s*12,6)
            pipe('Denim',(0,s*9,h+3),knee,10,8,8)
            pipe('Denim',knee,heel,8,6,8)
            box(skin,heel[0]-6,heel[1],heel[2]-2,20,10,6)
        box(skin,-11,0,neck+13,4,3,4)
        box('Hair',-10,0,neck+9,1,4,.7)
        box('Milk',-18,0,h+32,3,10,3)
        end(name+pose,0)
# Raised portrait in a narrow wooden frame.
box('Oak',0,0,0,3,63,42)
box('Milk',-2,0,0,1,58,37)
box('Indigo',-3,0,0,1,54,33)
for i,shirt in enumerate(shirts):
    y=10*(i-2)
    box(shirt,-4,y,-7,1.5,9,15)
    box('Skin',-4,y,5,2,7,10)
    box('Hair',-4.6,y,10,2,8,4+i%3)
    for j in (-1,1): box('Hair',-5.3,y+1.6*j,5,1,.85,.9)
    box('Hair',-5.3,y,2,1,2,.45)
end('Portrait',.05)
box('Milk',0,0,7,15,25,14)
box('Red',-7.7,0,7,1,11,3)
box('Red',-7.7,0,7,1,3,11)
box('Red',0,0,14,8,3,1)
box('Red',0,0,14,3,8,1)
end('FirstAid')
box('Hair',0,0,3,10,7,6)
for s in [-2,2]: pipe('Alloy',(5,s,3),(8,s,3),.55)
for i in range(40):
    def cord(t):return (-9+6*cos(t),7*sin(t),1+t*.105)
    pipe('Hair',cord(i*.46),cord((i+1)*.46),.46,n=5)
box('Hair',-10,-8,1,4,3,2)
end('Charger',0)
for cut in (False,True):
    box('Oak',0,0,1,37,44,2)
    for x in (-10,0,10):
        if cut:
            for y in range(-12,14,4): pipe('Red' if x else 'Jade',(x,y,5),(x,y+2,5),3,n=8)
        else: pipe('Red' if x else 'Jade',(x,-13,5),(x,11,5),3,2,8)
        post('Leaf',x,13,3,3,4,1)
    end('Chopped' if cut else 'Board')
for y in (-8,0,8):
    post('Red',0,y,3,4,5,3,9)
lathe('Alloy',0,0,0,[(0,7),(7,14),(8,13),(2,6)])
end('Bowl',0)
lathe('Alloy',0,0,0,[(0,13),(2,16),(3,16),(3,15),(1,13)],24)
post('Milk',0,-4,1.1,7,3,5)
post('Turmeric',2,7,1.1,4,2)
post('Red',-7,6,1.1,2,2)
end('Meal',0)
box('Skin',0,0,0,11,9,4)
for i in range(4):
    box('Skin',8,i*2.2-3,0,8,2,2.8)
box('Milk',8,-3,0,5,2.6,3.4)
box('Skin',2,-5,0,7,3,3,.6)
pipe('Plum',(-4,0,0),(-26,3,-11),5,7)
end('Hand')
(out/'models.json').write_text(json.dumps(models))
(out/'palette.json').write_text(json.dumps(palette))
