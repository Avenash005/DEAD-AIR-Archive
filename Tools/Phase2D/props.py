from pathlib import Path
root=Path(__file__).resolve().parents[2]
exec((root/'Tools/Phase2B/models.py').read_text().split('# Teak frame')[0].replace('Saved/Phase2B','ArtSource/Phase2D'))
for k in ('Coal','Ember','Blood'):mats[k]=bpy.data.materials.new(k)
box('Teak',0,0,1,48,76,2)
box('Daily',0,0,2,46,74,.2)
for x in (-22,22):
    for y in (-36,36):post('Brass',x,y,2,.7,.3)
end('Spirit',0)
for i in range(14):
    a,b=tau*i/14,tau*(i+1)/14
    pipe('Brass',(4*cos(a),4*sin(a),1),(4*cos(b),4*sin(b),1),1.15)
for j in (-1,1):pipe('Oak',(0,4*j,1),(9,0,1),.85)
end('Pointer',0)
for i in range(35):
    post('Coal',sin(i*37)*17,cos(i*7)*28,0,1+i%5,.7,n=6)
for x,y in [(-26,0),(7,15),(7,-15)]:
    pipe('Coal',(26,0,1.5),(x,y,1.5),2.2)
    pipe('Brass',(26,0,3.4),(x,y,3.4),.65)
end('Ash',0)
box('Red',0,0,0,1.65,3.4,6.5)
box('Brass',0,0,3.8,1.8,3.45,1.6)
pipe('Iron',(0,0,4.7),(0,1.6,4.7),.58)
for i in range(4):box('Iron',-.93,-1.4+i*.36,3.9,.1,.18,.8)
end('Lighter',.09)
post('Ember',0,0,0,.6,.8,1,7)
post('Ember',0,0,.8,1,3,.02,7)
end('Flame',0)
for i in range(27):
    x=sin(i*3.3)*i*1.57
    post('Blood',x,cos(i*8)*i*.83,.1+i*.009,max(1,19-i),.15,n=9)
end('Pool',0)
lathe('Cotton',0,0,0,[(0,7),(2.5,13),(3,13),(1,7)],20)
end('China',0)
for i in range(14):
    a=i*2.4
    post('Cotton',sin(a)*i*2,cos(a)*i*2,0,3+i%4,.6,n=3)
end('Shards',0)
