"""Small authored additions only. Model coordinates in centimetres, face towards -X."""
from pathlib import Path
root=Path(__file__).resolve().parents[2]
exec((root/'Tools/Phase2B/models.py').read_text().split('# Teak frame')[0].replace('Saved/Phase2B','ArtSource/Phase2F'))
# A fictional teal and ochre paper chit. Two large stencil numerals and a rising sun.
box('Milk',0,0,0,.065,16,7.3)
for side in (-1,1):
    def mark(y,z,w,h,mat='Jade',layer=.05):
        box(mat,side*layer,y*side,z,.022,w,h)
    for a in (-1,1):
        mark(0,3.29*a,15.38,.35)
        mark(7.55*a,0,.34,6.35)
        mark(0,2.89*a,14.8,.055)
        for j in range(31):mark(j*.48-7.2,2.61*a,.22,.16,'Turmeric')
    for i in range(4):
        for j in range(21):
            mark(3.9+.62*i,-2+.19*j,.41,.072,'Jade')
    for i in range(16):
        angle=i*pi/8
        pipe('Turmeric',(side*.09,side*(4.7+cos(angle)*1.15),sin(angle)*1.15),(side*.09,side*(4.7+cos(angle)*2.1),sin(angle)*2.1),.046,n=4)
    pipe('Plum',(side*.09,side*4.7,0),(side*.13,side*4.7,0),1.05,n=12)
    for j in (-1,1):
        mark(.95,j*1.83,2.29,.52)
        mark(-2.25,j*1.83,2.29,.52)
        mark(-2.25+j*.94,0,.52,3.68)
    mark(.95,0,2.29,.48)
    mark(1.88,.94,.51,1.9)
    mark(.03,-.94,.51,1.9)
    for j in range(7):
        mark(-5.25,-1.74+j*.49,2.85-j*.35,.38,'Turmeric')
    mark(-5.25,-2.02,3,.18)
    mark(-5.25,1.46,.15,.6,'Plum')
    for j in range(9):mark(-.23+j*.32,2.22,.21,.085,'Plum')
end('Fifty',0)
# Split the exact kit handset from its cradle.
source=(root/'Tools/Phase1B/models.py').read_text()
phone=source[source.index("box('Enamel',0,0,4,22,24,8)"):source.index("end('Phone'")]
exec(phone[:phone.index("pipe('Enamel'")])
end('Cradle',.2)
exec(phone[phone.index("pipe('Enamel'"):phone.index('prev=')])
for j in (-11,11):
    pipe('Charcoal',(6,j,11),(6,j,12),3.85)
    pipe('Brass',(6,j,14),(6,j,14.6),4.04)
end('Receiver',.15)
pipe('Charcoal',(0,0,0),(1,0,0),.32,n=6)
end('Flex',0)
# Unwired pattern inset, no real-world repair parts.
for x,w,h,k in [(0,23,19,'Iron'),(-1,21,17,'Brass'),(-2,19,15,'Charcoal')]:
    box(k,x,0,0,1,w,h)
for i in range(8):
    th=i*pi/4
    pipe('Milk',(-2.66,cos(th)*4,sin(th)*4),(-2.66,cos(th)*6,sin(th)*6),.36,n=6)
for j in (-1,1):box('Red',-2.56,j*8,-4,.3,1.3,4)
end('Socket',.1)
pipe('Brass',(-1,0,0),(1,0,0),6.5,n=8)
pipe('Jade',(-1.6,0,0),(-1,0,0),5.8,n=8)
for i in range(8):
    th=i*pi/4
    pipe('Milk',(-1.7,cos(th)*1.6,sin(th)*1.6),(-1.7,cos(th)*4.5,sin(th)*4.5),.55,n=6)
pipe('Turmeric',(-1.9,0,0),(-1.7,0,0),1.6,n=8)
end('Rosette',.06)
box('Teak',0,0,0,3,43,20)
box('Oak',-2,0,0,1,40,17)
for j in (-1,1):box('Brass',-3,j*16,0,1,1,12)
pipe('Brass',(-3,0,0),(-6,0,0),2.4,n=8)
box('Teak',15,0,-9,30,42,1)
for j in (-1,1):box('Oak',15,j*20,0,30,1,18)
end('Drawer',.1)
box('Oak',0,0,0,1.9,3,12)
box('Iron',0,0,14,1,4.4,16)
end('KitchenTool',.08)

