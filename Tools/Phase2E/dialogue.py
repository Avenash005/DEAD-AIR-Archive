"""Extend the previous recording handoff with the playable Osai captions."""
from pathlib import Path
import json,re
root=Path(__file__).resolve().parents[2]
records=json.loads((root/'ArtSource/Phase2D/dialogue.json').read_text(encoding='utf-8-sig'))
source=(root/'Source/Main01/Comfort.cpp').read_text(encoding='utf-8-sig')
lines=re.findall(r'Talk\(TEXT\("(\w+)   /   ([^"]+)"\),TEXT\("([^"]+)"\)(?:,([\d.]+)f?)?\)',source)
beats=[
 ('refuse','early approach','guarded, tuck in'),
 ('stay','waiting for water','small voice, glance up'),
 ('repeat','ask again after decision','hesitant, nod'),
 ('grill','window check','frustrated, shake head'),
 ('leave','retreat','swallow breath, check shoulder'),
 ('exit','search for exits','tentative, look outside'),
 ('cry','impact','cracked shout, flinch'),
 ('answer','after impact','call out, turn'),
 ('kitchen','find Selva','urgent, lean forward'),
 ('eye','first contact','quiet, keep still'),
 ('chair','listening','words catch, look away'),
 ('breathe','slow his breathing','low and even, lean in'),
 ('sip','offer water','gentle, offer cup'),
 ('beside','stay close','steady, stay low'),
 ('alone','settling','tired, glance up'),
 ('together','reassurance','soft, lower hand'),
 ('decision','phase boundary','uncertain, glance away'),
 ('call','late approach','quiet urgency, turn'),
 ('counter','wait for water','hushed, glance across'),
 ('face','missed photo','uneasy, look back'),
 ('print','missed warning','stunned, look down'),
 ('hear','waiting in corner','hoarse, listen')]
assert len(lines)==len(beats),(len(lines),len(beats))
for (who,spoken,subtitle,seconds),(key,trigger,action) in zip(lines,beats):
    direction,gesture=action.split(', ')
    ident=f'{who}_osai_{key}'
    records.append(dict(speaker=who,id=ident,spoken=spoken,subtitle=subtitle,direction=direction,
        animation=gesture,audio=f'VO_{ident}.wav',trigger=trigger,interruptible=key in
        'refuse stay repeat grill call counter face print hear'.split(),duration_seconds=float(seconds or 3.5)))
assert len(set(r['id'] for r in records))==len(records)
(root/'ArtSource/Phase2E/dialogue.json').write_text(json.dumps(records,indent=2,ensure_ascii=False)+'\n',encoding='utf8')
doc=root/'Docs/Production/DIALOGUE-MANIFEST.md'
header=doc.read_text(encoding='utf8').split('| Mani_invite |')[0]
header=header.replace('Phase 2D','Phase 2E').replace('Phase2D','Phase2E').replace('HomeStage and Ritual','HomeStage, Ritual and Comfort')
rows=['| {id} | {speaker} | {spoken} | {subtitle} | {trigger} | {direction}, {animation} | {duration_seconds} |'.format(**r) for r in records]
doc.write_text(header+'\n'.join(rows)+'\n',encoding='utf8')
print(len(records),'total,',len(lines),'new')
