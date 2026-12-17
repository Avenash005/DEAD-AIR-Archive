"""Build the recording sheet from speaker-tagged opening lines. Fail on an unassigned cue."""
import re,json
from pathlib import Path
root=Path(__file__).resolve().parents[2]
cues=[
('invite','after serving, fallback','warm','beckon'),
('rinse','kitchen help requested','brisk','stir and glance'),
('chop','washed vegetables','matter of fact','look to board'),
('accident','cut on chopping board','startled','break from stove'),
('wrap','first aid taken','reassuring','nod'),
('charger','wrapped and charger missing','casual','tilt from TV'),
('pass','holding charger','easy','open palm'),
('collect','charger delivered','brisk','look to window'),
('places','plates collected','soften on four','small nod'),
('thanks','charger handed over','teasing','hand wave'),
('ask','talk before charger delivery','hopeful','turn from TV'),
('match','talk after delivery','amused','smile'),
('forecast','talk by window','quiet','glance from rain'),
('fever','ask about health','tired','lower chin'),
('ready','serve food','call across room','leave stove'),
('welcome','cross entrance','familiar','cook and call'),
('rest','bandage applied','weary','turn toward bedroom'),
('find_kitchen','idle before helping','patient','glance to hall'),
('find_box','second injury hint','calm','indicate bedroom'),
('find_cable','second charger hint','plain','look toward table'),
('dinner','seated','gentle','start eating')]
src='\n'.join((root/('Source/Main01/'+name+'.cpp')).read_text() for name in ('Home','HomeStage'))
src=src.replace('Meena','Mani').replace('lamp pakkam','kattil pakkam').replace('By the bedroom lamp','On the end of the bed').replace('Look beside the lamp','Look on the quilt')
lines=re.findall(r'Tell\(TEXT\("([A-Za-z]+)   /   ([^"]+)"\),TEXT\("([^"]+)"\)\)',src)
assert len(cues)==len(lines)
rows=[]
doc=['# Phase 2D dialogue | recording manifest','','[Machine-readable cues](../../ArtSource/Phase2D/dialogue.json) mirror the Tanglish lines and optional English subtitles in Home, HomeStage and Ritual. All five roles are young adult Indian men. Record in colloquial Chennai Tamil. The cook is Mani. The JSON is a recording handoff. Runtime still dispatches the original strings. The filenames reserve takes and no voice files are shipped. The interrupt flag indicates whether another player action can replace the caption. Direction and gesture are performance notes for recording. Duration estimates follow the current subtitle timer. Review with Chennai Tamil speakers and performers before recording.','','| ID | Actor | Spoken | Subtitle | Trigger | Direction and gesture | Seconds |','|---|---|---|---|---|---|---:|']
for (speaker,text,sub),(id,trigger,emotion,gesture) in zip(lines,cues):
    id=speaker+'_'+id
    seconds=round(max(3.2,min(6,1.5+len(sub)*.078)),2)
    rows.append(dict(speaker=speaker,id=id,spoken=text,subtitle=sub,direction=emotion,animation=gesture,audio='VO_'+id+'.wav',trigger=trigger,interruptible=True,duration_seconds=seconds))
    doc.append(f'| {id} | {speaker} | {text} | {sub} | {trigger} | {emotion}, {gesture} | {seconds} |')
script=(root/'Source/Main01/Ritual.cpp').read_text(encoding='utf-8-sig')
fixed=re.findall(r'\{N::(\w+),([\d.]+),TEXT\("(\w+)   /   ([^"]+)"\),TEXT\("([^"]+)"\),([\d.]+)f?\}',script)
extra=re.findall(r'Speak\(TEXT\("(\w+)   /   ([^"]+)"\),TEXT\("([^"]+)"\)\)',script)
assert len(fixed)==script.count('{N::') and extra
direction={'Dinner':('casual, quieter on the fall','eat and turn to speaker'),'Ready':('tease','look down'),'Questions':('playful to uneasy','release pointer'),'Retreat':('shout','back away'),'Fire':('disbelief','look at Mani'),'Relief':('nervous, quick','laugh at 2.48 s'),'Dark':('urgent','feel ahead'),'Search':('calling out','scan hall'),'Dance':('hushed','watch Ravi'),'Drag':('panic','reach out'),'After':('in shock','recoil'),'Trapped':('breathless','turn to door'),'Context':('worried','look toward clue or door')}
for i,(stage,at,speaker,text,sub,length) in enumerate(fixed+[('Context','',*x,'3.5') for x in extra]):
    trigger=stage+(' + '+at+' s' if at else ' interaction or idle hint')
    emotion,gesture=direction[stage]
    key=f'{speaker}_{stage}_{i:02}'
    rows.append(dict(speaker=speaker,id=key,spoken=text,subtitle=sub,direction=emotion,animation=gesture,audio='VO_'+key+'.wav',trigger=trigger,interruptible=True,duration_seconds=float(length)))
    doc.append(f'| {key} | {speaker} | {text} | {sub} | {trigger} | {emotion}, {gesture} | {length} |')
assert set(x['speaker'] for x in rows)=={'Mani','Selva','Ravi','Arun','Karthik'}
(root/'ArtSource/Phase2D/dialogue.json').write_text(json.dumps(rows,indent=2)+'\n')
(root/'Docs/Production/DIALOGUE-MANIFEST.md').write_text('\n'.join(doc)+'\n',encoding='utf8')
print('Recording cues',len(rows))
