from pathlib import Path
from PIL import Image
import numpy as np
root=Path(__file__).resolve().parents[2]
tmp=root/'Saved/Phase4B'
tmp.mkdir(exist_ok=True,parents=True)
out=root/'ArtSource/Phase4B'
out.mkdir(exist_ok=True,parents=True)
palette='1c151d 35242a f6e4bc f7bc44 c18156 a86242 97593e c6865d e09932 a73535 297c66 546681 992c32 ef9256 9fc1a0 9fbbce 782735 29374b 493240 393544 552745 542924 b51d23 bbc3c0 a34778 b37753 d49679 b7c6bd 754434 d2bba0 894338 b46151'.split()
rng=np.random.default_rng(41)
pixels=np.zeros((1024,1024,3))
y,x=np.mgrid[:128,:128]/128
for i,p in enumerate(palette):
    c=np.array(list(bytes.fromhex(p)))
    a=1+rng.normal(0,.035,x.shape)
    if i in (4,5,6,7,25):
        for u,v,r,d,g in [(.5,.36,.15,.17,.08),(.5,.82,.29,.17,-.22),(.5,.61,.08,.04,-.16),(.28+i%3*.21,.55,.009,.01,-.52)]:
            a+=g*np.exp(-((x-u)/r)**2-((y-v)/d)**2)
        for u in (.33,.67):
            a-=.32*np.exp(-((x-u)/.099)**2-((y-.46)/.057)**2)
            a+=.081*np.exp(-((x-u)/.11)**2-((y-.574)/.059)**2)
    elif i in (8,9,10,11,24):
        a+=.042*np.sin(95*x+13*y)+.04*np.cos(y*63)+.029*np.sin(302*y)
    else:a+=.04*np.sin(x*37+y*18)
    pixels[i//8*128:i//8*128+128,i%8*128:i%8*128+128]=c*a[:,:,None]
for n in (256,512,1024):
    tex=Image.fromarray(pixels.clip(0,255).astype('uint8')).resize((n,n),Image.Resampling.BOX)
    tex.save(tmp/f'{n}.png')
    if n==512:tex.save(out/'T_Cloth.png')
