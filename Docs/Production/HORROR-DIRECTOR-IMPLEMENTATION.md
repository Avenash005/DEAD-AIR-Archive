# Osai | Director and companion implementation

## Ownership

`/Game/Echo/L_Osai` introduced the Echo tag. The opening still owns the save, character poses, interaction ray and subtitle channel. The ritual still owns dinner, the four-second interval, power loss, Ravi, both locks, the paper and photograph. Its aftermath uses the new visibility test. The scheduler advances only from Trapped, once the two doors have been tried. It draws nothing in dinner, the ritual, blackout search or first death.

`Source/Main01/Horror.h` defines FEchoRule. The compiled table at the top of Horror.cpp is the single tuning surface for optional choices. To add an event, bind an actor with an EchoProp tag and a unique second tag in Tools/Phase2E/author.py, import a sound, choose a presentation and restore policy, then add a row. IDs are save keys. Keep them stable. The table includes room and chapter masks, blackout and lighter requirements, live flame flag, range in cm, sight, intensity, cap, priority, spacing, duration, interruption, dimming and reduced-effects flags. New presentation types need an implementation in EchoEffects.cpp. There is no Blueprint editor for the rows.

| IDs | What can happen | Protection and recovery |
|---|---|---|
| Dogs | Exterior by room, with a short third bark behind the player | 32 s cooldown, both recent IDs excluded, count on admission only |
| Wall, Bedroom, Entrance | Knocks at switch wall, locked door or landing | Per-anchor distance, entrance limited to hall and passage |
| Steps, Whisper, Empty | Footfalls approach along passage, whisper by photograph, noise behind closed door | Audio only, no required reveal |
| Curtains | Cloth pulls inward when visible | Weather resumes ownership |
| SeatShift, Vanish | Spare chair or small tin relocates when unseen | Both ends checked, final pose saved |
| Cupboard, Tumbler, PrintFall, Steel | Hinge opens, cup arcs, separate print falls, dishes strike floor | Authored transforms, one each, settle on interruption |
| Bars | Silhouette outside the barred hall opening | Hidden admission, closer than 125 cm retires it, 1.85 s direct stare can provoke one knock, 13 s timeout, two sightings maximum |
| Approach | Apparition appears in darkness and surges at the last player position | Lit lighter, two clear rays, shallow pitch, room bounds, at most once per save |

## Scheduling

Room codes 1, 2 and 4 identify hall, passage and kitchen. Chapter bits 1, 2 and 4 permit exploration, delayed approach to Selva and seeking water. The remaining chapters are protected. A focused prompt, caption or lighter input holds off selection for a further 2.2 seconds. No scheduling while another event plays. The last seconds of exploration reserve room for the whole cue plus three seconds. Near Selva during the comfort sequence, the safe radius is 200 cm. The separate story clock has priority over every optional effect.

Tension rises by 0.009/s at rest or 0.014/s in motion and clamps to [0,1]. More intense events require over 0.29. Any selection reduces the stored value. The first moderate opportunity is at 38 s and the first major opportunity at 92 s, subject to eligibility. Minor events leave 15–27 s after their duration. Moderate events reserve 42–70 s from onset. A major event reserves 36 s of quiet and 145 s before another major could qualify. The chair resets tension and reserves 36 s. The short direct route can miss both apparitions. Waiting away from the kitchen after the scream provides more opportunities. Nothing requires waiting for a particular draw.

Weights favour overdue barks and a clear major opportunity. FRandomStream stores the post-draw state. Replay requires the same eligible set and timings, including camera position and dialogue. Ordinary games use a new seed. The deterministic probe holds circumstances fixed, samples a candidate, advances simulated history and cooldowns and repeats. Its trace is distinct from the actual choices logged on a walk.

## Presentation

Notice uses the eye transform and field of view, a conservative projected margin and up to five visibility-channel rays per target. It differentiates outside, occluded, visible and inspected. Unseen requires over 650 ms continuously away or behind cover. Restoring a game restarts this grace interval. Thin occluders, peripheral views and fast reversals need human checking.

The girl sequence fades the weather and carrier, stops active effects and suppresses thunder and footfalls. Darkness takes 0.48 s or 0.95 s in reduced mode. The figure becomes visible after 1.45 s. Its last 1.15 s of motion use a smooth accelerated approach toward a point 62 cm short of the sampled player position. Wind and wail begin at 2.21 and 2.32 s. The figure vanishes by 3.42 s and the room recovers by 4.8 s. The camera stays under player control. An E action during the rush is consumed. Try it again once the room returns. There is no damage, chase or explanation.

Three non-auto-destroying spatial components handle the foreground cue, secondary movement and breath or cup. Reusing a channel stops the previous sound. The far bark has its own waveform, a 1,150 Hz low-pass and 1,470 cm falloff. The near sound uses a different dry waveform and ordinary 945 cm falloff. Scare volume multiplies the effects and master gains at onset. Reduced mode also softens the sudden knock, light and wail. Spoken script remains captioned. No voice service or runtime AI is involved.

## Story, movement and saves

Comfort.cpp owns the lock exchange, 10-second retreat and 55-second exploration window. The reserved chair travels through both openings over 3.12 seconds. Its sound follows the chair. The impact and cry have a saved one-shot flag. Mani calls the player into the kitchen. A conversation near Selva starts listening. Bring the steel cup or stay within 164 cm for 13 continuous seconds after Mani asks about water. Reassurance ends in the suggestion to call the electricity office. No call is placed.

Mani follows at a nominal 118 cm, samples sounds for four seconds, can return to the table and uses intermediate goals through the doorways. On approaching the kitchen corner he stands to one side of Selva. He turns in place during the apparition events. During the chair sequence he heads to Selva. A corrupt horizontal position resets to the hall. Companions and moving props do not physically impede the player. These are authored routes in one apartment. They can intersect visually and do not provide general obstacle avoidance.

FEchoSave in Home.h persists chapter clocks, both positions, hints, tension, counters, cooldown deadlines, recent IDs, seed and stream, origin, destination, active progress, stare, water, chair and landed transforms. The parent retains lighter, clue and damage state. The map rebuilds the chair and characters from those facts. Saved airborne objects settle on reload, apparitions dismiss, and temporary audio events can run out their remaining time silently. One-shots are never replayed to catch up. Active subtitle text is transient. Ask Selva again at the end to hear Mani’s suggestion in text.

## Developer interface

Run `powershell.exe -NoProfile -ExecutionPolicy Bypass -File Tools\Phase2E\launch.ps1 Study -Seed 1998`. Study uses a separate fixture with the developer overlay. In a Development QA process add `-DeadAirQA -AirMode=Walk -EchoDebug -EchoSeed=4071` to display seed, room, tension, current event, dog count and remaining quiet time on eligible chapters. No overlay is drawn in ordinary play. Read OSAI lines for actual choices, spatial coordinates, story transitions and synthetic replays. See [test plan](TEST-PLAN.md) for the distinction between fixture, traversal and human checks.

## Phase 2F | Minsaram

The Line map inherits the Echo tag and all 16 rules. While the office decision is active, FLineStory::Free admits only Search after 14 seconds, Missing after 8.7 seconds and Ready after 4.6 seconds. The director applies the water-stage mask and limits intensity to 1 in those windows. Recent history, focus, room, visibility, distance, time and the bark counter continue unchanged. Cut, the silent return, Grief, Fit and Power exclude events. Entering a required beat settles pending movement. The drawer, inset, rosette, note, handset assembly and kitchen tool are protected outside the rule anchors.

## Phase 2G | Arun at the door

Office plus Power keeps FLineStory::Free false. FHorror advances its clock and follow route, settles active movement and returns before optional selection. History, cooldowns and seed stay serialized. Signal through Question suppress thunder and ordinary footsteps. Authored sounds use the three existing channels and Scares gain. Reduced flashes suppress CRT cuts and struggle flicker, shorten visible displacement and slow the light return. The opaque blackout still occurs.

## Phase 2H | Final blackout

Office and Power keep FLineStory::Free false. FHorror::Tick settles any active selection and retains the seed, counters and cooldowns. FLineStory::Locked also suppresses the ordinary E prompt during the ending. LineQuiet blocks footsteps, lightning pulses and thunder. Ending.cpp uses the same three FHorror spatial channels and scare volume control. The ignition remains on the original effects path. Monsoon keeps the rain geometry moving while RoomGain silences its ordinary audio. The aperture and exterior shots bring rain back separately. No additional random rule can trigger the ending.
