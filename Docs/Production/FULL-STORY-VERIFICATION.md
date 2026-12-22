# DEAD AIR | Windows Development verification

The [continuous traversal](Phase2H-Evidence/StandaloneWalk.txt) passed **116 checks** on the existing Line cook with FinalAir.exe. It reached credits at 571.122 seconds and checked the completed save at 575.326 seconds. The next world loaded the title menu and began a new game on the landing. This is an automated completion of about 9 minutes 35 seconds. The 30–40 minute design target has no measured human completion time yet.

## What the walk did

| Section | Evidence in the run |
|---|---|
| Arrival and food | Walk legs 0–24 take the player from outside through washing, chopping, the accidental cut, bedroom bandage, wrapping, charger pickup and return, plates and dinner. Seating requires the delivered cable, wrapped hand and meal. |
| Dinner and board | The ordinary opening suppresses the director. The fifty appears once and goes back in the pocket. Conversation precedes the contextual board input. The pointer moves, the board turns, the friends retreat, dishes fly and the arrow chooses Ravi. |
| First blackout | The joke and normal household sounds last four game seconds. The set stays on when the power goes out. F strikes the lighter. Looking at the passage advances Ravi's disappearance, distorted movement, drag and death. Permanent damage and both lock attempts survive. |
| Selva | The walk admits optional disturbances. Selva retreats alive. The chair moves to the kitchen. Mani clears the view for comfort. Water precedes the decision to call. |
| Call and investigation | The drawer is tried too early. The visitor claims a prior call, a repair and payment. The note is absent and the line dies. The repeated phone and early repair attempts cannot advance the story. The flower and kitchen discovery precede two marks and restoration. |
| Broadcast | The future appears only on the CRT. Recognition precedes the door, rise, landing, turn, rush, nonfatal interior throw, struggle and Mani's death. Mask 6 becomes 7 during the opaque interval. The radio, fan, hum and lamps return before the dropped knife and question. |
| Final blackout | The walk enters range from the east at (817, 247). Early F is refused. The lit discovery shows the elevated Arun pose. Four faces are marked and Karthik remains clear. Damage, missing money and the headline persist. |
| False escape | The plates move without collision. Only the landing supplies environmental light inside. The approach has no objective prompt. The leaf closes with the player inside. Silence precedes relighting and a single figure. |
| Window and aftermath | The flame goes out. The controlled crossing takes the pawn and camera through the living-room window to negative Y. Karthik lies below with three neighbours in rain. The figure watches from the rail, turns and disappears. Interference, title and credits occur once in that order. |
| Completion | The saved completion flag and credits beat reload. Enter travels to the menu. The menu's normal Enter handler starts on the landing. |

The harness applies movement vectors, view rotation and normal interaction inputs. The walk starts on the landing and bypasses the initial title wait. It uses no chapter-setting command, prerequisite injection or QA teleport. The game's scripted seating and displacements remain part of play. Development flags enable the harness and remove the frame cap. The player launcher needs neither a console nor QA flags.

## Other checks and limits

* The final executable passed 147 checks in the [fixed-step 1080p run](Phase2H-Evidence/StandaloneTest.txt). The run exercised gain, ambience, subtitles, picture persistence and flash reduction, then completed the story, returned to the menu and started again. It reported zero audio underruns. Fixed-step timing is excluded from the benchmark.
* [Incoming Wake](Phase2H-Evidence/IncomingWalk.txt) passed 99 checks at the prior endpoint. The [reduced fixture](Phase2H-Evidence/StandaloneProbe.txt) uses the opposite side at (546, 245), a delayed look and a separate photo position. The [ending recording](Phase2H-Evidence/StandaloneEnding.mp4) begins at the question. These fixtures intentionally bypass earlier chapters.
* [Director replay](Phase2H-Evidence/StandaloneStudy.txt) passed 54 checks. The same 16 optional rules remain in the source. [Unreal registry traversal](Phase2H-Evidence/Dependencies.txt) found 314 project packages and one direct engine dependency, all present. A text search also found three old developer paths in the template mannequin control rig. Those strings were absent from this hard-dependency graph.
* [Checkpoint audit](Phase2H-Evidence/Audit.txt) covers 42 fresh processes with 182 successful checks. The 17 ending entries contributed 68 checks. The other 25 covered the note, office, discovery, repair and all Wake beats. [Recover](Phase2H-Evidence/StandaloneRecover.txt) added four checks on the completed walk slot. The slam and extinction saves advanced into silence and flight on the first large update. The fixtures accept this one-step continuation. They check early reconstructed state, without playing every individual restore all the way to credits.
* The extra completion archive for normal player sessions, direct R from credits, X to quit, real-device audio and physical keyboard and mouse play remain manual checks. Director eligibility, save flags and screen captures support the presentation review. They cannot measure player understanding, surprise, distress, ease of finding the door or whether the absence of guidance feels natural.

## Capture coverage

The [full story](Phase2H-Evidence/FullStory.mp4) follows the automated walk from the landing through credits. The menu transition happens after the recording stops and is verified in the log. The original automation passes close to nonblocking character rigs. Expect close intersections on that route. The revised ending-only path gives Arun more space and looks down at the floor. See [performance notes](PHASE-2H-PERFORMANCE.md) for sampling, audio and the distinction between game and capture rates.

## Earlier map regressions

The executable at phase2h-playable ran each existing cook in a separate QA directory at a fixed 30 Hz game step. Each process ended with zero failed checks.

| Launch | Checks | Stop |
|---|---:|---|
| [Kootam](Phase2H-Evidence/LegacyCast.txt) | 58 | Meal and cast |
| [Iravu](Phase2H-Evidence/LegacyIravu.txt) | 49 | Two locked doors |
| [Osai](Phase2H-Evidence/LegacyOsai.txt) | 59 | Comfort and call decision |
| [Plain Minsaram](Phase2H-Evidence/LegacyLine.txt) | 86 | Restored power |

The [prior Wake executable](Phase2H-Evidence/IncomingWalk.txt) supplied a separate 99-check run. All 12 tracked map files were compared to the incoming commit. The earlier standalone and template maps outside the table were preserved on disk without a separate playthrough.
