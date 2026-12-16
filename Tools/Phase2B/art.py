"""Original pixel graphics using the apartment's existing bitmap alphabet."""
from pathlib import Path
s=(Path(__file__).resolve().parents[1]/'Phase1B/surfaces.py').read_text()
exec(s[:s.index("surface('Lime'")].replace("Saved/Phase1B","Saved/Phase2B"))
exec(s[s.index('glyphs='):s.index('canvas(paper)')])
def finish(k,n=256):
    im.resize((n,n),Image.Resampling.BOX).save(out/('T_'+k+'.png'))
canvas('#ecdaaf')
text(256,15,'MADRAS MAIL',10,ink,True)
d.rectangle((14,73,497,78),ink)
text(23,86,'FRIDAY  23 OCTOBER 1998',4,ink)
text(418,86,'RS 2',4,ink)
text(256,128,'MORE RAIN',13,red,True)
text(256,205,'AHEAD',12,red,True)
for i in range(3):
    x=17+162*i
    for y in range(290,490,10):
        d.rectangle((x,y,x+int(rng.integers(101,151)),y+4),ink)
d.rectangle((169,284,339,414),'#667268')
for i in range(7):
    x=174+i*22
    d.rectangle((x,int(rng.integers(310,370)),x+21,410),ink)
    for y in (372,391):d.rectangle((x+6,y,x+10,y+7),paper)
finish('Mail',512)
canvas('#27424b')
for y in range(16,490,24):
    d.line((0,y,512,y),'#385c60',3)
d.ellipse((327,15,426,114),'#e4ad68')
for i,(shirt,skin) in enumerate(zip(['#eeac32','#bc4236','#278b76','#446799','#974872'],['#ba724a','#915739','#925635','#cd8961','#b77950'])):
    x=53+101*i;y=[192,170,146,180,160][i]
    d.ellipse((x-62,y+72,x+62,510),shirt)
    d.rectangle((x-19,y+62,x+19,y+98),skin)
    d.rounded_rectangle((x-40,y-55,x+40,y+73),24,skin)
    d.rounded_rectangle((x-43,y-80,x+43,y-12),16,ink)
    for j in (-1,1):
        d.rectangle((x+j*18-4,y+8,x+j*18+4,y+16),ink)
        if i==4:d.rectangle((x+j*18-13,y,x+j*18+13,y+24),outline=ink,width=4)
    d.arc((x-15,y+24,x+16,y+48),0,180,ink,4)
    if i==0:
        d.ellipse((x-4,y-5,x+4,y+3),red)
        d.rectangle((x-42,y+66,x-28,y+178),ink)
    if i==1:d.ellipse((x-9,y-102,x+35,y-56),ink)
    if i==2:d.rectangle((x-18,y+27,x+18,y+35),ink)
    if i==3:d.polygon([(x-36,y-32),(x-16,y+2),(x+19,y-29)],ink)
    d.rectangle((x-19,y+150,x+18,y+158),paper)
d.rectangle((0,413,511,512),'#eedba5')
text(256,449,'MARINA  .  MAY 98',6,ink,True)
finish('Friends')
canvas('#bb9165')
for y in range(0,512,8):
    d.line((0,y,511,y),'#926843',3)
    for x in range(y%16,512,16):d.line((x,y,x+6,y+4),'#d6b681',2)
for r in (7,14,35,40,48):
    d.rectangle((r,r,511-r,511-r),outline='#28515a' if r!=35 else red,width=5)
for x in range(64,460,42):
    for y in (29,482):d.polygon([(x-10,y),(x,y-9),(x+10,y),(x,y+9)],red)
finish('Reed')
canvas('#31505a')
d.ellipse((225,60,369,212),'#e39955')
for i in range(7):
    x=i*82-20
    y=184+int(36*np.sin(i*5))
    d.rectangle((x,y,x+75,390),'#132931')
    d.rectangle((x+11,y-25,x+34,y),'#132931')
    for j in range(3):d.rectangle((x+9+j*20,y+20,x+19+j*20,y+37),'#e6b267')
for i in range(8):
    y=280+i*15
    d.line((0,y,511,y),'#467075' if i%2 else '#1f4351',14)
    d.line((242-i*4,y,342+i*4,y),'#e3a360',4)
text(256,429,'MYLAPORE',10,paper,True)
finish('Tank')
for name in ['Oxide','Ceramic','Limewash','Patina','Crack','Stain']:
    a,b=X%128,Y%128
    c={'Oxide':[128,62,47],'Ceramic':[182,184,144],'Limewash':[196,171,127],
       'Patina':[102,85,62],'Crack':[139,125,99],'Stain':[92,26,23]}[name]
    data=np.array(c)+np.stack([noise(12)*5+noise(71)*4]*3,-1)
    if name in ['Oxide','Ceramic']:
        data+=rng.uniform(-13,13,(4,4))[Y//128,X//128,None]
        data[(a<3)|(b<3)]*=.48
        data[(a==4)|(b==4)]+=16
        if name=='Ceramic':
            diamond=abs(a-64)+abs(b-64)
            data[(diamond<34)&(diamond>27)]=[43,99,101]
            data[diamond<14]=[169,80,42]
    data[noise(36)+.7*noise(164)>2.1]*=.86 if name=='Limewash' else .73
    im=Image.fromarray(np.clip(data,0,255).astype('uint8'))
    if name=='Crack':
        d=ImageDraw.Draw(im)
        for i in range(7):
            d.line([(256,256),(int(rng.integers(100,390)),int(rng.integers(60,421))),(int(rng.integers(0,512)),i%2*510)],ink,3)
    finish(name)
