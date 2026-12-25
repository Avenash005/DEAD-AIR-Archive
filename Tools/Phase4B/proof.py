"""Orthographic source checks. Each triangle is depth tested and nearest sampled."""
from pathlib import Path
import json,numpy as np
from PIL import Image,ImageDraw
from functools import lru_cache
root=Path(__file__).resolve().parents[2]
tmp=root/'Saved/Phase4B'
out=root/'ArtSource/Phase4B'
ev=root/'Docs/Production/Phase4B-Evidence'
ev.mkdir(exist_ok=True,parents=True)
names=['Mani','Ravi','Selva','Arun','Karthik','Hands']
@lru_cache(None)
def model(key):
    data=json.loads((tmp/(key+'.json')).read_text())
    f=[]; uv=[]
    for p,u in zip(data['f'],data['uv']):
        for j in range(1,len(p)-1):
            f.append([p[0],p[j],p[j+1]])
            uv.append([u[0],u[j],u[j+1]])
    return np.array(data['v']),np.array(f),np.array(uv),data['b']
def render(key,size,origin,scale,degrees=0,wire=False,res=512,top=False):
    v,f,uv,b=model(key)
    a=np.radians(degrees)
    c,s=np.cos(a),np.sin(a)
    rot=np.array([[-s,-c,0],[0,0,-1],[c,-s,0]]) if not top else np.array([[0,1,0],[-1,0,0],[0,0,1]])
    def xf(v):return (v@rot.T)*[scale,scale,1]+[*origin,0]
    tex=np.asarray(Image.open(root/'ArtSource/Phase2D/T_Cloth.png' if key.startswith('old') else tmp/f'{res}.png').convert('RGB'))
    w,h=size
    z=np.full((h,w),-1000.)
    im=np.zeros((h,w,4),dtype='uint8')
    p=xf(v)[f]
    normal=np.cross(p[:,1]-p[:,0],p[:,2]-p[:,0])
    normal[:,:2]*=scale
    shade=.59+.54*(normal@np.array([-.35,-.45,.82]))/np.maximum(1.e-6,np.linalg.norm(normal,axis=1))
    lo=np.maximum(np.floor(p[:,:,:2].min(axis=1)).astype(int),0)
    hi=np.minimum(np.ceil(p[:,:,:2].max(axis=1)).astype(int)+1,size)
    for j in np.where((normal[:,2]>.0001)&(hi>lo).all(axis=1))[0]:
        (x0,y0),(x1,y1)=lo[j],hi[j]
        A,B,C=p[j]
        Y,X=np.ogrid[y0:y1,x0:x1]
        u=((X-A[0])*(C[1]-A[1])-(Y-A[1])*(C[0]-A[0]))/normal[j,2]
        q=((Y-A[1])*(B[0]-A[0])-(X-A[0])*(B[1]-A[1]))/normal[j,2]
        r=1-u-q
        d=A[2]*r+B[2]*u+C[2]*q
        mask=(u>=-1e-6)&(q>=-1e-6)&(r>=-1e-6)&(d>z[y0:y1,x0:x1])
        if not mask.any():continue
        z[y0:y1,x0:x1][mask]=d[mask]
        pt=np.stack([r[mask],u[mask],q[mask]],axis=1)@uv[j]
        x,y=(pt*tex.shape[0]).astype(int).T
        rgb=np.clip(tex[-1-y,x]*shade[j],0,255)
        if wire:rgb[np.min([r[mask],q[mask],u[mask]],axis=0)<.075]=[68,201,193]
        im[y0:y1,x0:x1,:3][mask]=rgb
        im[y0:y1,x0:x1,3][mask]=255
    pic=Image.fromarray(im)
    if wire:
        draw=ImageDraw.Draw(pic)
        for val,parent in b.values():
            xy=tuple(xf(np.array(val))[:2])
            if parent:draw.line([xy,tuple(xf(np.array(b[parent][0]))[:2])],'#faac34',2)
            x,y=xy
            draw.ellipse((x-3,y-3,x+3,y+3),'#fff4bb')
    return pic
def paste(bg,im,pos):bg.paste(im,pos,im)
if __name__=='__main__':
    photo=Image.new('RGB',(512,512),'#628e98')
    d=ImageDraw.Draw(photo)
    d.ellipse((311,28,434,151),'#efb568')
    d.rectangle((0,245,512,365),'#457281')
    for i,n in enumerate(names[:-1]):
        paste(photo,render(n,(240,420),(120,[837,811,850,820,845][i]),4.05),(54+101*i-120,0))
    d.rectangle((0,411,512,512),'#efd5ae')
    d.text((256,460),'MARINA    .    MAY 98',fill='#463239',anchor='mm',font_size=32)
    photo.save(out/'T_Beach.png')
    test=Image.new('RGB',(1050,400),'#394950')
    for j,n in enumerate([256,512,1024]):
        paste(test,render('Mani',(350,400),(175,2030),11.5,18,res=n),(350*j,0))
    test.save(ev/'Textures.png')
    for prefix in ('old',''):
        lineup=Image.new('RGB',(1500,740),'#394950')
        for i,n in enumerate(names):
            key=prefix+n
            sheet=Image.new('RGB',(1680,740),'#394950')
            for j,deg in enumerate([0,90,38,0,12]):
                hand=i==5
                crop=j==4
                p=render(key,(480 if crop else 300,740),(240 if crop else 150,370 if hand else 3100 if crop else 719),
                         (11 if crop else 7) if hand else 17 if crop else 3.88,deg,j==3,top=hand and j in (0,3,4))
                paste(sheet,p,(j*300,0))
            sheet.save(ev/(key+'.png'))
            if not hand:lineup.paste(sheet.crop((0,0,300,740)),(i*300,0))
        lineup.save(ev/(prefix+'Lineup.png'))

