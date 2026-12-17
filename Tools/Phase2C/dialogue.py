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
lines=re.findall(r'Tell\(TEXT\("([A-Za-z]+)   /   ([^"]+)"\),TEXT\("([^"]+)"\)\)',src)
assert len(cues)==len(lines)
rows=[]
doc=['# Opening dialogue | recording manifest','','[Machine-readable cues](../../ArtSource/Phase2C/dialogue.json) mirror the Tanglish lines and optional English subtitles in Home and HomeStage. The JSON is a recording handoff. Runtime still dispatches the original strings. The filenames reserve takes and no voice files are shipped. The interrupt flag indicates whether another player action can replace the caption. Direction and gesture are performance notes for recording. Duration estimates follow the current subtitle timer. Review with Chennai Tamil speakers and performers before recording.','','| ID | Actor | Spoken | Subtitle | Trigger | Direction and gesture | Seconds |','|---|---|---|---|---|---|---:|']
for (speaker,text,sub),(id,trigger,emotion,gesture) in zip(lines,cues):
    id=speaker+'_'+id
    seconds=round(max(3.2,min(6,1.5+len(sub)*.078)),2)
    rows.append(dict(speaker=speaker,id=id,spoken=text,subtitle=sub,direction=emotion,animation=gesture,audio='VO_'+id+'.wav',trigger=trigger,interruptible=True,duration_seconds=seconds))
    doc.append(f'| {id} | {speaker} | {text} | {sub} | {trigger} | {emotion}, {gesture} | {seconds} |')
(root/'ArtSource/Phase2C/dialogue.json').write_text(json.dumps(rows,indent=2)+'\n')
(root/'Docs/Production/DIALOGUE-MANIFEST.md').write_text('\n'.join(doc)+'\n',encoding='utf8')
print('Recording cues',len(rows))
