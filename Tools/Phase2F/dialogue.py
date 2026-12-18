"""Generate the recording sheet from runtime captions and reviewed cue directions."""
from pathlib import Path
import json,re
root=Path(__file__).resolve().parents[2]
rows=json.loads((root/'ArtSource/Phase2E/dialogue.json').read_text(encoding='utf-8-sig'))
old={'Selva_Dinner_00','Ravi_Dinner_01','Mani_Dinner_02','Mani_osai_repeat','Mani_osai_decision'}
rows=[r for r in rows if r['id'] not in old]
source=(root/'Source/Main01/LineStory.cpp').read_text(encoding='utf8')
def add(who,words,sub,seconds,key,trigger,direction,pose,optional=False):
    ident=f'{who}_line_{key}'
    rows.append(dict(speaker=who,id=ident,spoken=words,subtitle=sub,direction=direction,
        animation=pose,audio=f'VO_{ident}.wav',trigger=trigger,interruptible=optional,duration_seconds=float(seconds)))
pairs=re.findall(r'R\.Talk\(TEXT\("(\w+)   /   ([^"]+)"\),TEXT\("([^"]+)"\),([\d.]+)f?\)',source)
cues=[
('tea','Dinner +3 s','teasing','look across the mat'),
('fifty','Dinner +5.8 s','casual','lift note and put it away'),
('treat','Dinner +10 s','warm','nod at Ravi'),
('quiet','early panel return','uneasy','turn towards kitchen'),
('stay','speak before panel','thin voice','draw knees up'),
('arun','bedroom check','worried','turn to door'),
('call','after reassurance','tentative','face Karthik'),
('lamp','phone delay','gently prompt','wait by phone'),
('passage','panel delay','uncertain','watch passage'),
('table','drawer delay','low','check hall'),
('corner','delayed return','pleading','look back'),
('photo','missed second mark','shaken','look over shoulder'),
('fit','delayed fit','hesitant','stay close')]
assert len(cues)==len(pairs),(len(pairs),len(cues))
for line,cue in zip(pairs,cues):
    add(*line,*cue,optional=cue[0] not in ('tea','fifty','treat','call'))
timing=re.findall(r'\{Beat::(\w+),([\d.]+),TEXT\("(\w+)   /   ([^"]+)"\),TEXT\("([^"]+)"\),([\d.]+)f?\}',source)
actions={
'Lift':('distracted','pick up receiver'),'Speak':('ordinary request','listen'),
'Visit':('incredulous','hold receiver'),'Payment':('matter of fact','phone only'),
'Pocket':('disoriented','show empty palm'),'Search':('trying to make sense of it','stay close'),
'Missing':('puzzled','look at the recess'),'Drawer':('recognition','raise the spare'),
'Return':('call softly','turn to kitchen'),'Grief':('stunned, leave the pauses','lean towards Selva'),
'Ready':('shaken','hesitate'),'Power':('exhale','lower shoulders')}
for beat,delay,who,words,sub,seconds in timing:
    direction,pose=actions[beat]
    if who=='Electrician':
        direction='ordinary, slightly puzzled. No menace'
        pose='voice on line only'
    if beat=='Pocket':
        pose='freeze and look at Karthik' if who=='Mani' else 'check pocket' if delay=='0' else 'listen' if delay=='15' else pose
    add(who,words,sub,seconds,beat.lower()+'_'+delay.replace('.','_'),f'{beat} +{delay} s',direction,pose)
assert len({r['id'] for r in rows})==len(rows) and len(timing)==26
(root/'ArtSource/Phase2F/dialogue.json').write_text(json.dumps(rows,ensure_ascii=False,indent=2)+'\n',encoding='utf8')
doc=root/'Docs/Production/DIALOGUE-MANIFEST.md'
header="""# Phase 2F dialogue and recording sheet

[Current recording cues](../../ArtSource/Phase2F/dialogue.json) include take names, interruptibility and duration estimates. [Osai cues](../../ArtSource/Phase2E/dialogue.json) retain the alternate dinner and electricity office lines for the earlier map. The runtime uses Tanglish captions with optional English. VO filenames reserve future takes. No actor or synthesized voice is included. Record conversational Chennai Tamil after native speaker review. Keep the electrician ordinary and lightly puzzled. Apply telephone filtering only to his takes in the mix.

| ID | Actor | Spoken | Subtitle | Trigger | Direction and gesture | Seconds |
|---|---|---|---|---|---|---:|
"""
doc.write_text(header+''.join('| {id} | {speaker} | {spoken} | {subtitle} | {trigger} | {direction}, {animation} | {duration_seconds} |\n'.format(**r) for r in rows),encoding='utf8')
print(len(rows),'recording entries')
