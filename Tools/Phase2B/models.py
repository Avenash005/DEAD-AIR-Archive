"""New nonblocking prop clusters. Centimetres and a -X local front."""
from pathlib import Path
root=Path(__file__).resolve().parents[2]
out=root/'Saved/Phase2B'
out.mkdir(exist_ok=True,parents=True)
common=(root/'Tools/Phase1B/models.py').read_text().split('# Unit modules')[0]
exec(common.replace("out/'surfaces.json'","root/'ArtSource/Phase1B/surfaces.json'").replace('Saved/Phase1B','Saved/Phase2B'))
for k in ('Jade','Turmeric','Plum','Red','Denim','Hair'):mats[k]=bpy.data.materials.new(k)
# Teak frame, brass clips, ivory mount and cord. Use the kit's normalized UV slots.
box('Teak',0,0,0,4,78,55)
box('Cotton',-2,0,0,1,74,51)
box('Daily',-3,0,0,1,69,46)
for y in (-37,37):
    box('Oak',-2,y,0,4,4,54)
    pipe('Iron',(0,y,21),(0,0,37),.2)
    for z in (-25,25):box('Brass',-4,y,z,1,3,3)
pipe('Brass',(-1,0,37),(-4,0,37),1)
end('Friends',.12)
for s in (-1,1):pipe('Red',(0,-5,6*s),(0,5,-6*s),.45,n=5)
end('Scribble',0)
# Two loose folded sections under the top sheet.
for j in range(3):box('Cotton',j*.5,-j*.3,.15+j*.22,44,33,.21,j*.028)
box('Daily',0,0,.92,44,34,.42)
end('Edition',0)
box('Mat',0,0,.35,147,118,.7)
for i in range(-57,58,2):
    for j in (-1,1):box('Cotton',j*74,i,.38,3+sin(i)*2,.41,.5)
end('Reed',0)
for k,x,y,theta in [('Plum',0,0,.22),('Jade',30,-10,-.2),('Hair',58,4,.03)]:
    for s in (-1,1):
        a=x+6*s
        box(k,a,y+s*3,1.2,10,24,2,theta)
        for d in (-1,1):pipe('Cotton',(a+d*4,y+s*3,2),(a,y+s*3-7,4),.65,n=5)
end('Chappals',.8)
# Folded veshti and cotton shirts, offset edges and woven trim.
for i,k in enumerate(('Milk','Plum','Jade','Cotton')):
    box(k,i*.85,0,i*4+2,29,41,4,.06*i)
    box('Brass' if i==0 else 'Milk',i*.85,11,i*4+4.1,28,1.8,.3,.06*i)
    box('Teak',-14+i*.85,0,i*4+2,.6,39,.35,.06*i)
end('Laundry',.7)
# Steel dabba, drain spoons, onions, chillies and two condiment jars.
for z in (0,8,16):
    post('Alloy',0,0,z,8,7.6)
    post('Iron',0,0,z+7,8.5,.9)
for s in (-1,1):
    box('Iron',0,s*8,14,1,1,26)
box('Iron',0,0,27,1,17,1)
for i in range(5):
    x,y=13+sin(i)*6,-10+6*i
    post('Plum' if i%2 else 'Red',x,y,0,3,5,2)
    pipe('Leaf',(x,y,4),(x-2,y+1,6),1,.25)
for i,k in enumerate(('Turmeric','Red')):
    post(k,-2,18+i*10,0,4,10)
    post('Milk',-2,18+i*10,4,4.1,3)
    post('Teak',-2,18+i*10,10,4.5,2)
end('Tiffin',.12)
for i in range(3):
    y=i*12
    pipe('Alloy',(0,y,0),(0,y,32),.85)
    pipe('Alloy',(0,y,0),(-4,y,-4),4,3,9)
    box('Brass',0,y,29,2,2,6)
box('Iron',1,12,32,2,44,2)
end('Ladles',.08)
lathe('Alloy',0,0,0,[(0,12),(2,14),(3,14),(2,12),(1,10)])
for i in range(13):
    post('Turmeric',6*sin(17*i),9*cos(i),1.2,.25+i*.075,.42,n=5)
pipe('Alloy',(-4,-4,2),(4,15,4),.7)
post('Alloy',-4,-4,2,2.8,.6)
end('Leftovers',0)
# Small domestic odds and ends.
for i,k in enumerate(('Jade','Cotton','Plum')):
    box(k,0,0,i*2+1,17,26,2,.14*i)
    box('Milk',0,0,i*2+1,17.3,25,1.3,.14*i)
box('Hair',0,-3,8,4,18,3,.28)
for i in range(6):box('Milk',-1+i%2*2,i//2*2-6,9.6,1,1,.5,.28)
end('Remote',.1)
# Low stool and jug in the corner of the corridor.
for x in (-14,14):
    for y in (-14,14):pipe('Teak',(x,y,0),(.8*x,.8*y,44),2,2.8)
box('Oak',0,0,44,36,36,4)
lathe('Jade',0,0,46,[(0,10),(5,12),(20,10),(24,8),(26,8)])
post('Milk',0,0,72,9,2)
pipe('Cotton',(0,10,65),(0,17,64),1)
pipe('Cotton',(0,17,64),(0,11,51),1)
end('Water',.25)
for k in range(3):
    box('Oak',0,k*6,0,11,6,1)
end('Tray')
for k in range(3):
    box('Oak',k*7,k*8,-k,10,5,1,.64*k)
end('TrayBroken')
for i in range(75):
    y=52*sin(i*64)
    z=1+abs(sin(i*.19))**6*11
    box('Stone' if i%3 else 'Oak',0,y,z,.2,1+abs(sin(i))*4,.4+abs(cos(i))*2)
end('Flakes',0)
# A second, broader rain layer for readability against silhouettes.
for i in range(125):
    x,y,z=25+19*sin(17*i),110*cos(i*74),320*((i*.618034)%1)
    for j in (-1,0,1):
        a=z+j*320
        pipe('Milk',(x,y,a),(x,y+2.7,a+18),.15,.052,4)
end('RainLines',0)
(out/'extras.json').write_text(json.dumps(models))
