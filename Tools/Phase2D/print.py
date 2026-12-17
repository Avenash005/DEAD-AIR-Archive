from pathlib import Path
from math import sin,pi
base=Path(__file__).resolve().parents[1]
code=(base/'Phase2B/art.py').read_text().split("canvas('#27424b')")[0]
exec(code.replace('Saved/Phase2B','ArtSource/Phase2D').replace('MORE RAIN','YOU ALL ARE').replace('AHEAD','GOING TO DIE').replace(',13,red',',10,red').replace(',12,red',',9,red').replace("'Mail'","'Warning'"))
canvas('#e0ab64')
for j in range(512):
    if j%4==0:d.line((0,j,512,j),fill='#d89f56')
for r in [8,16,24]:d.rounded_rectangle((r,r,512-r,512-r),24,outline=ink,width=3)
for i in range(2):
    for j in range(13):
        text(64+32*j,int(178+82*i-70*sin(pi*j/12)),chr(65+i*13+j),7,ink,True)
text(95,52,'YES',8,red,True)
text(408,52,'NO',8,red,True)
text(256,317,'0123456789',9,ink,True)
text(256,419,'GOODBYE',7,red,True)
for x,y in [(256,70),(80,420),(432,420)]:
    for r in (22,15,5):d.ellipse((x-r,y-r,x+r,y+r),outline=red,width=4)
finish('Spirit',512)
