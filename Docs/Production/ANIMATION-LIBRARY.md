# Phase 2C | Motion and behaviour

[Ordinary showcase](Phase2C-Evidence/Showcase.mp4) • [Cooking](Phase2C-Evidence/Cooking.mp4) • [Companion movement](Phase2C-Evidence/Companion.mp4) • [Rehearsal](Phase2C-Evidence/Rehearsal.mp4)

## Runtime

L_Kootam retains the Home facts, interaction anchors, subtitle controls and transition clock. The Cast tag enables FFriends in Source/Main01/Friends.cpp. The original rigid actors provide focus targets and save compatibility while their mesh components are hidden. Six placed rig sources provide hard package references. The runtime creates poseable meshes with no blocking collision. A rehearsal flag and the development Lab mode are both required for the abnormal movement.

Each update combines a shared bind pose with local rotation deltas and offsets about each joint. The skeleton hierarchy carries chest motion into the shoulders and head. Walking and sitting use the same skeleton. Far or recently invisible subjects can skip pose submission for up to 90 ms while route clocks keep advancing. Locomotion is independent of the pawn and does not require an animation service, an AI service or a Level Blueprint.

| Situation | Implemented presentation | Limit |
|---|---|---|
| Ordinary idle and wait | Distinct breathing phase, weight and head motion, eye blinks | Similar base proportions and idle loops |
| Talk, listen and look | Read the active speaker, ease head and chest toward a nearby player or speaker, shift pupils and pulse mouth | Text-driven cadence, no phonemes or performance audio |
| Stove | Meena leans, works a spoon, looks up while talking and stops to react to the cut | Spoon and wrist use approximate contact |
| Movement | Turn toward each leg, vary foot swing and body rise, ease into sitting, return to the stove after the injury | Authored routes, no foot planting or general obstacle avoidance |
| Follow and sound | Meena follows within a short kitchen lane. TV, bedroom door and prep actions cue glances | Event cues, no general acoustic perception or unrestricted follow |
| Window and TV | Selva faces the rain, Ravi sits cross-legged facing the set, turns toward dinner | TV attention uses the authored location |
| Sleep | Arun walks through the bedroom opening, pivots and reclines, closes eyes and breathes | Stylized slide onto mattress, no mattress deformation |
| Dinner | Meena and Selva lower to sit. Three NPCs lift their hands from the steel plates at staggered intervals | No food transfer or finger IK |
| First person | Reach, chop and recoil, carry the real charger or plate mesh, move the other hand across the injury, retain the index wrap and inspect with I | No individually articulated fingers or grasp constraints |

During development Test, moving routes use an independent swept 19 cm radius, 82 cm half-height clearance check against the pawn channel. It catches blocked segments in this layout. A player can still overlap an NPC. Inspect corners, joint seams and extreme FOV play in person before approving.

## Rehearsal

L_Rehearsal stages the same rigs away from the playable rooms using an ACameraActor, warm face light and blue backlight. In the Lab pass Meena backs up, lifts her arms and crouches with a tremor. Ravi moves asymmetrically, Selva turns abruptly over his shoulder and Arun rises and lowers. The defensive gesture only approximates covering the face. Crouching is tested against a backdrop, without a furnished corner. No death, ritual or narrative trigger is present. The single camera establishes basic framing. Sequencer cuts and animation retargeting remain untested.

Run Tools/Phase2C/launch.ps1 with Lineup for an ordinary studio still or Lab for low-light poses. Run Tools/Phase2C/evidence.py lab after Lab. The rehearsal video uses timestamps and repeated stills with no audio. Its low sampling rate limits assessment of rapid transitions.

## Phase 2D

NightMotion.cpp layers movement onto the shared 20-bone male cast. Mani, Ravi and Selva ease toward the mat, lean over the pointer, stand at staggered offsets, retreat and turn toward the selection. The first-person hand targets the board in component space. The sleeves, elbow arcs and fingers remain approximate. Laughter ends with the power cut. Search uses separate routes and head sweeps. The dance repeats a 2.35 s asymmetric shoulder and neck phrase with short snaps and held shapes. Thunder holds the same pose while the story waits for a sightline. The pull lowers the hips and translates Ravi toward the hall. Selva crouches and Mani retreats toward the entrance. These are authored procedural poses with no per-finger IK, foot planting or physical ragdoll. Earlier rehearsal clips remain isolated in their original map.

## Phase 2E | Osai

Comfort.cpp layers Selva's shoulder check, crouch, shaking, arm guard and relaxation and Mani's listening turns and forward lean onto the existing joint controls. The chair follows a timed path. EchoEffects.cpp controls the toss, fall, cloth movement, hinge, apparition tilt and approach. The latter is a rigid supernatural glide. Human review is required for hand contact, foot sliding, doorway clearance and camera crossings.

## Phase 2F | Minsaram

LineMotion.cpp reuses the wrist rig for a two-hand note lift and return, left-hand receiver hold, empty right palm, drawer reach and flower seating. The receiver interpolates from the original phone transform to a camera-relative listening pose and back. The flex is a straight scaled mesh. Mani turns toward sounds, glances back and leans into the discovery. Selva's live shoulder tremor gives way to a still pose with closed eyes after the observation gate. These are procedural joint and prop transforms. Review finger contact, motion near walls, extreme FOV, lighter continuity and doorway crossings in a foreground session.

## Phase 2G | Arun at the door

[Arun at the door](AWAKENING-CHOREOGRAPHY.md) uses the Phase 2D bind hierarchy. FFriends lowers Karthik's hands and raises them to brace. WakeMotion.cpp controls Mani's relief, recognition, guard and collapse, Arun's suspended posture, isolated head turn, interrupted gait, floor reach, wrist-driven prop, rush and recovery. The TV shares Strain with the actual event. Check wrist correction and knee contact by eye. These are code-authored poses on the existing editable rigs.

## Phase 2H | Final blackout

The player controls the cautious approach. WakeMotion.cpp uses Arun's recovered posture and a separate motionless elevated pose with lowered head and arms. Friends.cpp and Disturbance.cpp resume the original lighter hand, strike and flame, with a short lateral gust. Ending.cpp sequences three dishes and the outward door arc. Aftermath.cpp poses the figure around the torso, animates three neighbours as whole bodies, uses Karthik's original rig on the ground and drives a first-person window crossing plus a separate reduced-motion cut. The departure reuses the close figure. Body lean and foot sliding still need review. See [source and blocking](BLACK-ENTITY-DESIGN.md).
