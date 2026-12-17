from pathlib import Path
from PIL import Image,ImageDraw
import random,json,sys
root=Path(__file__).resolve().parents[2]
out=root/'ArtSource/Phase2C'
out.mkdir(exist_ok=True,parents=True)
tmp=root/'Saved/Phase2C'
colors='261b23 392834 f6e4bc f7bc44 ba744f 9a553a 8c5038 bd7c52 e09932 a73535 297c66 546681 992c32 ef9256 9fc1a0 9fbbce 782735 29374b 493240 393544 6d2952 63292d b51d23 bbc3c0 a34778 b37753 d49679 b7c6bd'.split()
palette=[tuple(bytes.fromhex(c)) for c in colors]
im=Image.new('RGB',(256,256))
rng=random.Random(491)
for i,c in enumerate(palette):
    for y in range(32):
        for x in range(32):
            d=rng.randint(-6,6)+(12 if i==10 and (x%9<2 or y%9<2) else 0)
            im.putpixel((i%8*32+x,i//8*32+y),tuple(max(0,min(255,k+d)) for k in c))
im.save(out/'T_Cloth.png')
if 'proof' not in sys.argv:quit()
names=['Meena','Ravi','Selva','Arun','Karthik']
def draw(d,name,x,y,scale,side=False,wire=False):
    data=json.loads((tmp/(name+'.json')).read_text())
    def project(p):return (x+(p[0] if side else -p[1])*scale,y-p[2]*scale)
    polys=[]
    for ids,c in zip(data['f'],data['c']):
        ps=[data['v'][i] for i in ids]
        depth=sum(p[1 if side else 0] for p in ps)/len(ps)
        polys.append((depth,[project(p) for p in ps],c))
    for z,p,c in sorted(polys):
        d.polygon(p,palette[c],outline='#68dbce' if wire else None)
    if wire:
        for p,parent in data['b'].values():
            if parent:d.line((project(p),project(data['b'][parent][0])),fill='#ffac31',width=3)
            a,b=project(p)
            d.ellipse((a-3,b-3,a+3,b+3),'#ffea9a')
evidence=root/'Docs/Production/Phase2C-Evidence'
evidence.mkdir(exist_ok=True,parents=True)
sheet=Image.new('RGB',(1500,740),'#344452')
for i,n in enumerate(names+['Hands']):
    w=Image.new('RGB',(900,740),'#344452')
    for j in range(3):
        draw(ImageDraw.Draw(w),n,150+j*300,715 if i<5 else 380,3.8 if i<5 else 7,j==1,j==2)
    w.save(evidence/(n+'.png'))
    if i<5:sheet.paste(w.crop((0,0,300,740)),(300*i,0))
sheet.save(tmp/'cast.jpg',quality=96)
# Project the authored heads into the existing mount, in face-overlay order.
im=Image.new('RGB',(512,512),'#517882')
d=ImageDraw.Draw(im)
d.ellipse((311,28,434,151),'#efb568')
for i,n in enumerate(names):
    draw(d,n,54+101*i,[837,811,850,820,845][i],4.05)
d.rectangle((0,411,512,512),'#efd5ae')
d.text((256,460),'MARINA    .    MAY 98',fill='#463239',anchor='mm',font_size=32)
im.save(out/'T_Beach.png')
