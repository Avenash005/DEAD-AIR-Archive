# Runtime contracts

## Phase 4A | Picture ownership

[Rendering architecture](RENDERING-ARCHITECTURE.md) describes the camera blendable, shared materials, private cook and UI. The [corruption controller](VISUAL-CORRUPTION-CONTROLLER.md) reads UHomeSave after story updates. It cannot move collision, choose encounters or advance the ending. Keep the three picture indices stable. Receiver preferences store four independent effect gains. The placed director retains its serialized layout. Review scripts use isolated user directories.

Production map /Game/Production/L_Home inherits placed geometry and authored references from the Monsoon map. A production tag selects a separate opening component. Keep map-specific dialogue, interaction state and presentation outside prototype observation rules. Reuse the visitor, receiver, camera, pause interface, storm, spatial playback and door clearance. The default template map stays unchanged.

Persist stable story facts and inventory, not pointers. Reconstruct doors, props and cast from facts at checkpoint boundaries. Separate QA, production and prototype saves. Guard prerequisites and make repeated verbs harmless. Derive prompts from the nearby subject. Character routes are authored waypoints for this compact set.

Later chapters should each own a state machine and expose eligible actions and durable consequences. Cinematics reserve actors, lights, sound and interaction until release. A single story clock handles hard timing. Store the director seed, draw count, cooldowns and environment deltas together. Validate loads before applying them. No online AI services or Level Blueprint logic required.

## Phase 2D

The Ritual director tag selects FRitual inside UHomeOpening. Earlier maps keep their own scripts and saves. Iravu_Night_v1 and Iravu_QA_v1 serialize ENight, elapsed game time, witnessed dance time, inventory and ignition, disturbance seed, arrow yaw, face mask, headline, clue reads, two door attempts and pawn view. Stable map anchors reconstruct the scene. The script stores no UObject addresses. Dinner seating hands control back during retreat. F5 and F9 preserve free movement after seating. Transitions carry fractional overrun and checkpoint changes. Restoring a stage suppresses earlier audio edges. A mid-caption restore can lose the rest of that caption.

Ritual.cpp owns timing, prompts, observation tests and dialogue. Disturbance.cpp rebuilds power, props, impacts and lighting. NightMotion.cpp drives FFriends. NightQA.cpp contains development-only gameplay checks. The household storm controller suppresses power-dependent audio and fan motion during outage. The ordinary map gate keeps the prototype puzzle disabled. The entrance and bedroom physically close after the dinner transfer. Reading either clue remains optional. The final response leaves the player free to look around and save.

## Phase 2E | Osai

The Echo tag composes FHorror with UHomeOpening on a separate Iravu derivative. FEchoSave extends UHomeSave. Slots Osai_Night_v1, Osai_QA_v1, Osai_Study_v1 and Osai_Take_v1 isolate story, traversal, fixtures and recording. The [director reference](HORROR-DIRECTOR-IMPLEMENTATION.md) documents the embedded event rows, room masks, sight queries, random state, material and audio ownership, pose hooks and checkpoint policies. Comfort.cpp advances the mandatory sequence independently of event selection. EchoQA.cpp and EchoStudy.cpp provide Development fixtures. The Windows stage is local to Saved/Phase2E/EchoStage.

## Phase 2F | Minsaram

The Line tag on /Game/Line/L_Minsaram composes FLineStory with FHorror and FRitual. UHomeSave stores FLineSave by value. ELineBeat and elapsed time reconstruct handset motion, caption remainder during the timed conversation, drawer position, ownership, emotional cues and power. Shown, Empty, Silent and ReadBoth capture independent facts. The earlier save continues to own locks, room damage, the portrait bitmask, paper and director history. The Minsaram_v1 slot is separate from Minsaram_QA_* and Minsaram_Proof_*.

LineStory.cpp dispatches transitions and dialogue through the existing subtitle and sound channels. LineMotion.cpp supplies camera-space poses and world transforms. Monsoon.cpp maintains fan and rain layers. The map references every required mesh and effect. EchoQA.cpp records the viewport. LineQA.cpp drives the extension and checks fresh-process restores. Game code has no external inference dependency.

## Phase 2G | Arun at the door

The Line tag and ?Wake option on /Game/Line/L_Minsaram select the new route. R and F9 retain the option. An ordinary map launch keeps the 2F endpoint. Both use the same cooked assets.

UHomeSave embeds FWakeSave. Beat and time reconstruct the door, bodies, prop, electricity, reaction and possession. Seen tracks viewing time. Origin and Direction preserve displacement. The parent retains damage, marks, empty pocket, headline and Echo history. Wake_v1, Wake_QA_* and Wake_Proof_* isolate player, traversal and recovery fixtures. Entry saves use the home serializer. Restores reconstruct remaining caption time without replaying earlier sound edges.

FLineStory advances FAwakening only during Power. Movement and view ownership derive from Attack and Struggle. Still has no transition. This clock lets the [CRT](TELEVISION-PREDICTION.md) and actual event share the same joint curves without a second Sequencer timeline or an animation instance.

## Phase 2H | Final blackout

The FinalAir option on /Game/Line/L_Minsaram enables Wake and FEnding. Plain Line and Wake retain their original stops. FLineStory dispatches to the ending only at Power and Still. FFinalSave stores beat, time, witnessed exposure, ignition remainder, origin, view and completion. The parent keeps the marks, ordinary facts, player position, lighter, damage seed and Echo history. The player slot is FinalAir_v1. FinalAir_Completed_v1 preserves a separate completion snapshot. Automated saves use FinalAir_QA_ or FinalAir_Proof_.

A clock and explicit transitions suit two player-controlled waits, a sight gate and a door approach. Sequencer would still require the interaction and restoration state. Montages would require new clips and could give the existing poseable components a second pose owner. The chosen controller derives the visible poses, door, disturbance and camera from the saved state. Ending.cpp advances beats and handles sound edges. Aftermath.cpp reconstructs meshes and camera. SignalHUD.cpp draws static, title and credits. Menus pause the world and level travel releases camera ownership. The earlier serialized paths remain available. No new map, Level Blueprint, external runtime process or network inference is required.
