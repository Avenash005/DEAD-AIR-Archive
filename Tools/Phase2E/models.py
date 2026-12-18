# Centimetres. Facing +X. Static theatrical figures with off-axis joints.
from pathlib import Path
root=Path(__file__).resolve().parents[2]
exec((root/'Tools/Phase2B/models.py').read_text().split('# Teak frame')[0].replace('Saved/Phase2B','ArtSource/Phase2E'))
for k in ('Mist','Soot','Ivory','Rust','Gaze'):mats[k]=bpy.data.materials.new(k)
def ell(k,x,y,z,a,b,c,n=10):
    vs=[(x+a*cos(i*tau/n)*sin(j*pi/6),y+b*sin(i*tau/n)*sin(j*pi/6),z+c*cos(j*pi/6)) for j in range(7) for i in range(n)]
    fs=[(j+i,j+(i+1)%n,j+n+(i+1)%n,j+n+i) for j in range(0,6*n,n) for i in range(n)]
    solid(k,vs,fs)
# A waterlogged outline behind the bars. No facial features.
pipe('Soot',(0,0,66),(1,4,148),19,23,9)
ell('Soot',0,8,162,12,11,16)
for i in (-1,1):
    pipe('Soot',(0,i*10,80),(-4,i*14,0),10,6,7)
    pipe('Soot',(0,5+i*17,144),(6,i*32,68),7,4,7)
end('Watcher',0)
# Girl in a washed cotton frock, split fringe, uneven sleeves and stitched hem.
lathe('Mist',0,0,0,[(28,27),(33,26),(67,13),(78,13),(95,16),(99,8)],12)
for h,r in [(31,26.9),(36,25.1),(69,13.7),(72,13.6)]:
    post('Rust',0,0,h,r,1.4,r-.34,12)
for i in range(4):ell('Rust',14,0,78+i*4,.8,1,1)
pipe('Ivory',(0,0,94),(6,1,109),5)
ell('Soot',0,1,115,15,14,17,12)
ell('Ivory',6,1,113,11,11,14,12)
ell('Soot',16,1,107,1.7,3.5,4.9)
ell('Rust',17,1,104,1,1.9,1.1)
for side in [-1,1]:
    ell('Soot',16,1+side*4.7,115,1.5,3.4,2.55)
    ell('Gaze',17.6,1+side*4.7,115,.45,1.05,1.25)
    pipe('Soot',(16,1+side*5,114),(14,1+side*6,109),.8,.15,5)
    pipe('Ivory',(0,side*9,32),(-5,side*12,4),4.7,2.7)
    ell('Ivory',0,side*12,3,8,3.9,3)
    pipe('Mist',(0,side*12,94),(12,side*19,87+side*6),7,6)
    pipe('Ivory',(11,side*19,87+side*6),(29,side*22,79+side*9),4,3)
    pipe('Ivory',(29,side*22,79+side*9),(46,side*16,94+side*12),3,2)
    ell('Ivory',48,side*16,96+side*12,4,3,4)
    for j in range(4):pipe('Ivory',(49,side*16+j-1,97+side*12),(54+j*.6,side*17+j*1.7-2,100+side*12),.75,.35,5)
    for j in range(5):
        pipe('Soot',(-5+j*4,1+side*11,121),(j*4-6,side*(15+sin(j)),70+j*6+side*6),4,1.3,6)
for j in range(-4,5):pipe('Soot',(7,j*2.6,128),(17,j*2.35+2,118+abs(j)%3),3.6,.5,6)
end('Visitor',0)
box('Oak',0,17,0,2,34,48)
box('Teak',-1.3,17,0,1,29,42)
pipe('Brass',(-3,29,3),(-3,29,-7),1)
end('Leaf',.15)
