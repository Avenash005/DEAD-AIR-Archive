"""Produce an offline index of the actual Development captures."""
from pathlib import Path
from html import escape
folder=Path(__file__).resolve().parents[2]/'Docs/Production/Phase2H-Evidence'
groups=[
 ('Recovery', ['Arun asks what happened','Loss of power','The hanging silhouette','Arun in the lighter beam','Above the floor','The fourth mark']),
 ('The entrance', ['Dinnerware rises','Opening outward','Light from the landing','The door slams','Silence']),
 ('The second flame', ['The second strike','Light returns','The figure appears','A breath at the flame','Extinction','The living-room window','Beyond the opening']),
 ('Below the flat', ['Residents gather','Karthik in the street','The camera looks up','The balcony','Turning','Empty rail']),
 ('End of transmission', ['Interference','Title','Credits'])]
files=sorted(folder.glob('*.jpg'))
assert len(files)==sum(len(labels) for _,labels in groups)
html="""<!doctype html><html lang="en"><meta charset="utf-8">
<meta name="viewport" content="width=device-width, initial-scale=1">
<title>DEAD AIR | Phase 2H screenings</title>
<style>
:root{color-scheme:dark;background:#090e10;color:#efe4cc;font:16px/1.55 system-ui}
body{margin:4vw auto 6em;width:min(1160px,92vw)}
header{border-top:3px solid #e6ac61;padding:2rem 0 0}
h1{font:800 clamp(3rem,9vw,7rem)/1 monospace;letter-spacing:.03em;margin:1rem 0}
small,h2,nav{font:600 .92rem/1.6 monospace;letter-spacing:.09em;text-transform:uppercase;color:#e6ac61}
h2{border-top:1px solid #374749;padding-top:1em;margin-top:3em}
a{color:#8fd7ba}p{max-width:76ch}nav{display:flex;flex-wrap:wrap;gap:1.2em}
section{display:grid;grid-template-columns:repeat(auto-fit,minmax(min(100%,300px),1fr));gap:1.25rem}
figure{margin:0}figcaption{margin-top:.5em}img,video{width:100%;aspect-ratio:16/9;background:#000;display:block}
img{outline:1px solid #303b39}a:hover img{outline-color:#8fd7ba}video{max-width:850px}
</style><header><small>Chennai &nbsp; / &nbsp; 23 October 1998 &nbsp; / &nbsp; Windows Development</small>
<h1>DEAD AIR</h1>
<p>Ending spoilers. Includes a non-graphic death, darkness and sudden loud sounds. The two films show automated game input. Capture cadence varies. Use the unrecorded walk for frame timing.</p>
<nav><a href="#film">Ending</a><a href="#full">Arrival to credits</a><a href="#stills">Stills</a><a href="StandaloneWalk.txt">Walk log</a><a href="Audit.txt">Checks</a></nav></header>"""
for key,title,file,info in [('film','From the question','StandaloneEnding','StandaloneCapture'),('full','Arrival to credits','FullStory','FullStoryCapture')]:
    assert (folder/(file+'.mp4')).exists()
    html+=f'<h2 id="{key}">{title}</h2><video controls preload="metadata" src="{file}.mp4"></video><p>{escape((folder/(info+".txt")).read_text())}</p>'
html+='<p id="stills">The stills use a separate reduced-motion test with an alternate approach and an inspection position for the photograph. Select a frame for its full resolution. Solid black frames document deliberate transitions.</p>'
i=0
for heading,labels in groups:
    html+=f'<h2>{heading}</h2><section>'
    for label in labels:
        f=files[i].name
        i+=1
        html+=f'<figure><a href="{f}"><img loading="lazy" src="{f}" alt="{label}"></a><figcaption><small>{i:02d}</small> &nbsp; {label}</figcaption></figure>'
    html+='</section>'
(folder/'index.html').write_text(html+'</html>',encoding='utf8')
