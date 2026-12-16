"""Original tile fields and hand-drawn prop graphics. Run with system Python and Pillow/NumPy."""
from pathlib import Path
import json, shutil
import numpy as np
from PIL import Image, ImageDraw, ImageFilter

root=Path(__file__).resolve().parents[2]
out=root/'Saved/Phase1B'
out.mkdir(exist_ok=True,parents=True)
assert shutil.disk_usage(root).free>16*1024**3
rng=np.random.default_rng(1998)
spec={}
N=512
Y,X=np.mgrid[:N,:N]
def noise(n,m=None):
    # Smoothly crossfade two independent noise regions across the tile edges.
    raw=rng.normal(size=(n,m or n)).astype('float32')
    if n==N and (m is None or m==N):
        return raw
    padded=np.pad(raw,((2,2),(2,2)),mode='wrap')
    w,h=raw.shape[1],raw.shape[0]
    return np.asarray(Image.fromarray(padded).resize((N,N),Image.Resampling.BICUBIC,
                      box=(2,2,w+2,h+2)))
def save(name,arr,rough=.78,metal=0,glow=0):
    arr=np.asarray(arr,dtype=float)+noise(N)[:,:,None]*2.8
    Image.fromarray(np.uint8(np.clip(arr,0,255))).save(out/('T_'+name+'.png'))
    spec[name]=[rough,metal,glow]
def surface(name,color,family='paint',rough=.78,metal=0,glow=0):
    grain=noise(7)*4+noise(50)*2+noise(512)*2
    if family=='plaster':
        grain+=noise(24)*4+noise(220)*3-np.maximum(noise(8)+noise(80)*.44-1.2,0)*22
        grain-=np.maximum(noise(18,230)-1.55,0)*10
    if family=='wood':
        grain+=noise(7,143)*9+noise(19,410)*6+noise(3,26)*7
        grain+=np.sin(.43*X+noise(6)*3)*5
        grain-=((X%128)<2)*18
    if family=='cloth':
        grain+=((X%3==0)+(Y%3==0))*6+noise(230)*4
    if family=='metal':
        grain+=noise(220,4)*6+noise(12,2)*9
    if family=='floor':
        grain+=noise(14)*7+noise(82)*5+noise(180)*4
        grain-=np.maximum(noise(4)+noise(120)*.35-1.2,0)*18
        grain-=((X<2)|(Y<2))*24
    arr=grain[:,:,None]+np.array(color)
    if family=='check':
        arr*=np.where((X%128<49)^(Y%128<49),.78,1)[:,:,None]
        arr[(X%128<5)|(Y%128<5)]=[222,186,122]
        arr[(X%128==12)|(Y%128==12)]=[82,64,52]
    if family=='tile':
        arr[(X%128<6)|(Y%128<6)]=[104,113,99]
        r=abs(X%128-64)+abs(Y%128-64)
        arr[(r<35)&(r>27)]=[52,108,103]
        arr[r<16]=[174,117,67]
    save(name,arr,rough,metal,glow)

surface('Lime',(194,181,144),'plaster')
surface('Sea',(66,109,99),'plaster')
surface('Indigo',(63,87,102),'plaster')
surface('Oxide',(126,61,48),'floor',.51)
surface('Oak',(107,58,34),'wood',.5)
surface('Teak',(65,34,24),'wood',.52)
surface('Iron',(36,42,42),'metal',.58,.38)
surface('Alloy',(181,185,174),'metal',.31,.68)
surface('Brass',(187,135,63),'metal',.41,.48)
surface('Charcoal',(35,32,29),'paint',.52)
surface('Milk',(211,195,154),'paint',.48)
surface('Cane',(173,75,44),'paint',.48)
surface('Lagoon',(30,106,108),'paint',.42)
surface('Quilt',(119,61,48),'check')
surface('Cotton',(205,183,140),'cloth')
surface('Drape',(187,125,62),'cloth')
surface('Tile',(177,191,162),'tile',.35)
surface('Stone',(49,59,53),'floor',.43)
surface('Lamp',(255,225,156),'paint',.42,0,5)
surface('Fluor',(201,241,222),'paint',.4,0,4)
surface('Signal',(252,49,13),'paint',.35,0,4)

# Tiny in-house bitmap alphabet for the calendar, clock and printed ephemera.
glyphs=dict(zip('0123456789ABCDEFGHIJKLMNOPQRSTUVWXYZ.-:',[
'75557','26227','71747','71717','55711','74717','74757','71111','75757','75717',
'25755','65656','74447','65556','74647','74644','74557','55755','72227','11157','55655','44447','57755','57555','75557','75744','75571','75655','74717','72222','55557','55552','55775','55255','55222','71247','00002','00700','02020']))
def text(x,y,word,size,ink,center=False):
    if center: x-=len(word)*size*2
    for letter in word:
        for row,bits in enumerate(glyphs.get(letter,'00000')):
            for col in range(3):
                if int(bits)&(4>>col):
                    i,j=x+col*size,y+row*size
                    d.rectangle((i,j,i+size-1,j+size-1),ink)
        x+=4*size
def canvas(bg):
    global im,d
    im=Image.new('RGB',(512,512),bg)
    d=ImageDraw.Draw(im)
ink='#292522'
red='#992e20'
paper='#e4d4a6'
canvas(paper)
for t in range(60):
    a=t*np.pi/30
    point=lambda r:(256+r*np.sin(a),256-r*np.cos(a))
    d.line([point(212 if t%5 else 199),point(231)],ink,4 if t%5 else 9)
    if t%5==0:
        i,j=point(162)
        text(i,j-16,str(t//5 or 12),7,ink,True)
d.line((256,256,201,151),ink,17)
d.line((256,256,394,175),ink,10)
d.line((239,230,348,424),red,4)
d.ellipse((244,244,268,268),red)
save('Dial',im)
canvas(paper)
d.rectangle((0,0,512,119),red)
text(256,17,'MALABAR',12,paper,True)
text(256,88,'COFFEE WORKS',4,paper,True)
text(256,139,'OCT 1998',10,ink,True)
text(261,217,'23',40,red,True)
text(256,457,'FRIDAY',7,ink,True)
save('Date',im)
canvas('#c4b793')
text(256,23,'MADRAS MAIL',10,ink,True)
d.line((16,91,495,91),ink,5)
text(256,105,'POWER CUTS AGAIN',7,red,True)
for x in (21,181,341):
    for y in range(163,485,8):
        d.line((x,y,x+rng.integers(86,145),y),ink,3)
d.rectangle((181,163,327,308),'#615849')
d.polygon([(183,273),(202,255),(225,273),(273,226),(327,245),(327,306),(183,306)],'#312d25')
save('Daily',im)
canvas('#345964')
for i in range(512):
    c=int(rng.uniform(59,94))
    d.line((0,i,512,i),(c-24,c+6,c+17))
d.rectangle((0,202,512,301),'#162930')
text(256,233,'NO SIGNAL',8,'#abdfd2',True)
arr=np.array(im).astype(float)+noise(N)[:,:,None]*16
arr[::3]*=.64
save('Static',arr,.26,0,2.6)
canvas('#344354')
for i in range(11):
    x=i*52
    y=int(rng.integers(120,349))
    d.rectangle((x,y,x+56,512),'#1c2d37')
    for j in range(y+14,512,32):
        if rng.random()<.36:
            d.rectangle((x+8,j,x+21,j+12),'#aa8a52')
arr=np.array(im,dtype=float)+noise(16,230)[:,:,None]*4
arr+=np.maximum(0,1-Y/360)[:,:,None]*[10,30,45]
save('Rain',arr,.74,0,1.9)
# A single disquieting silhouette in the rain behind the corridor grille.
mask=Image.new('L',(N,N),0)
brush=ImageDraw.Draw(mask)
brush.ellipse((286,142,354,240),214)
brush.polygon([(301,213),(336,214),(341,245),(399,275),(424,512),(217,512),(243,273),(294,247)],227)
occlusion=np.asarray(mask.filter(ImageFilter.GaussianBlur(6)),float)[:,:,None]/255
save('Watcher',arr*(1-occlusion)+occlusion*[9,17,23],.86,0,2.7)
canvas('#8c4931')
for i in range(10):
    inset=6+i*6
    d.rectangle((inset,inset,511-inset,511-inset),outline=[paper,'#2f504c',ink][i%3],width=4)
for i in range(9):
    for j in range(7):
        x,y=85+43*i,100+52*j
        d.polygon([(x-16,y),(x,y-21),(x+16,y),(x,y+21)],'#284541')
        d.ellipse((x-5,y-5,x+5,y+5),paper)
save('Mat',im)
# Sepia Marina promenade print. In-house silhouette, three bands of surf and a lighthouse.
canvas('#cf9d65')
d.ellipse((263,74,382,193),'#efd392')
for i in range(8):
    d.rectangle((0,260+i*32,512,294+i*32),[(45,87,87),(54,95,94),(60,98,91)][i%3])
for i in range(148):
    x,y=rng.integers(0,510),rng.integers(270,480)
    d.line((x,y,x+int(rng.integers(7,65)),y),'#bcac79',2)
d.polygon([(0,380),(150,318),(302,342),(512,420),(512,512),(0,512)],'#926143')
d.polygon([(336,305),(360,76),(384,305)],'#642c1f')
for i in range(3):
    y=130+i*51
    d.rectangle((350-i*5,y,370+i*5,y+20),paper)
d.rectangle((344,77,376,103),ink)
d.rectangle((350,80,370,94),'#f7c57b')
for x,y in [(94,119),(155,181),(51,79)]:
    d.line((x-23,375,x+8,236,x,y),ink,10)
    for a in np.linspace(-3.3,.33,10):
        tx,ty=x+np.cos(a)*98,y+np.sin(a)*45+10
        d.polygon([(x,y),((x+tx)/2,(y+ty)/2-19),(tx,ty+30),((x+tx)/2,(y+ty)/2+3)],ink)
d.rectangle((0,437,512,512),'#313d35')
text(262,456,'MARINA  -  MADRAS',6,paper,True)
save('Marina',im)
canvas('#663123')
for i in range(5):
    for j in range(5):
        x,y=128+i*64,128+j*64
        d.ellipse((x-4,y-4,x+4,y+4),paper)
for a in range(4):
    points=[]
    for t in np.linspace(0,2*np.pi,501):
        u=181*np.cos(t)
        v=48*np.sin(5*t)
        co,si=np.cos(a*np.pi/4),np.sin(a*np.pi/4)
        points.append((256+u*co-v*si,256+u*si+v*co))
    d.line(points,paper,5)
save('Kolam',im)
surface('Leaf',(48,89,45),'cloth')
surface('Enamel',(141,39,25),'metal',.38)
(out/'surfaces.json').write_text(json.dumps(spec,indent=2))
