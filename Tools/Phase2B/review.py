"""Contact sheets for local review of actual viewport captures."""
from PIL import Image
from pathlib import Path
import sys
p=Path(__file__).resolve().parents[2]/'Saved/Phase2B'
names='Living Kitchen Table Paper Portrait TV Window Entry Bedroom Hall'.split()
folder=sys.argv[1]
if len(sys.argv)>2:names=sys.argv[2:]
im=Image.new('RGB',(1024,288*((len(names)+1)//2)))
for i,k in enumerate(names):
    im.paste(Image.open(p/folder/(k+'.png')).resize((512,288)),(512*(i%2),288*(i//2)))
im.save(p/(folder+'.jpg'),quality=95)
