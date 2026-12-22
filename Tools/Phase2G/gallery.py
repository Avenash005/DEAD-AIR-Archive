"""Build a local viewing sheet from checked evidence. No external resources."""
from evidence import out
from html import escape
import re

names = [
    "Power returns", "The interrupted broadcast", "Mani recognizes himself", "The bedroom opens",
    "Above the floor", "Landing", "Head turn", "Mani's whisper",
    "Through the kitchen", "The reach", "The slow turn", "The rush begins",
    "At the hall window", "The struggle", "Mani collapses", "Blackout",
    "The room returns", "Release", "Arun asks what happened", "Three marks"
]
images=sorted(out.glob('*.jpg'))
assert len(images)==len(names)
record=(out/'StandaloneCapture.txt').read_text()
rate=re.search(r'([\d.]+) samples/s',record)[1]
parts=['''<!doctype html>
<html lang="en"><meta charset="utf-8"><meta name="viewport" content="width=device-width,initial-scale=1">
<title>DEAD AIR | Arun at the door</title>
<style>
*{box-sizing:border-box}body{background:#0a1719;color:#f3e5c9;font:16px/1.5 system-ui;margin:auto;max-width:1120px;padding:4vw}
header{border-top:4px solid #dc9252;padding:18px 0;display:flex;justify-content:space-between;letter-spacing:.14em;font:600 13px monospace;color:#ebb172}
h1,h2{font-family:Georgia,serif;font-weight:normal;line-height:1.04}h1{font-size:clamp(42px,7vw,88px);margin:40px 0 20px}h2{font-size:36px;margin:48px 0 12px}
p{max-width:75ch;color:#c9d7cf}a{color:#9bd6bd} video{background:black;width:100%;max-height:78vh;display:block;margin-top:28px}
section{display:grid;grid-template-columns:repeat(auto-fit,minmax(min(100%,400px),1fr));gap:28px 18px;margin:30px 0}
figure{margin:0}img{display:block;width:100%;aspect-ratio:16/9}figcaption{margin-top:10px}b{color:#ecad76;font:15px monospace;padding-right:12px}
small{display:block;color:#b1c5be;margin:12px 0}footer{padding:25px 0;border-top:1px solid #49635a}
</style><header><span>D E A D &nbsp; A I R</span><span>02G / WINDOWS</span></header>
<main><h1>Arun at the door</h1>
<p>The set shows a struggle in the passage. Mani is still here. The bedroom door is closed.</p>
<p>First-person Windows Development capture with automated input, starting at the fuse. Includes flickering lights, a sudden camera movement and a stylized death. The stills below use reduced flashing.</p>
<video controls preload="metadata" poster="02-Prediction.jpg" src="StandalonePrediction.mp4"></video>''',
f'<small>Captured at {rate} samples per second on average. The 24 fps file holds frames to preserve timing. Use the <a href="StandaloneCapture.txt">capture log</a> to check sampling gaps.</small>',
'''<h2>Sequence stills</h2><p>Open a frame for the full 1080p view. The last image uses a separate inspection position after control returns.</p><section>''']
for i,(path,title) in enumerate(zip(images,names),1):
    parts.append(f'<figure><a href="{path.name}"><img loading="lazy" src="{path.name}" alt="{escape(title)}"></a><figcaption><b>{i:02}</b>{escape(title)}</figcaption></figure>')
parts.append('</section></main><footer><a href="StandaloneWalk.txt">Full walk</a> &nbsp; / &nbsp; <a href="Audit.txt">Checks</a> &nbsp; / &nbsp; <a href="StandaloneTake-times.csv">Sample times</a></footer></html>')
(out/'index.html').write_text('\n'.join(parts),encoding='utf8')
