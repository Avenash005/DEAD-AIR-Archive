# DEAD AIR | Phase 2H

**PARTIAL overall. The canonical story and Windows Development traversal are complete.** The player reaches the false escape, forced window exit, rainy aftermath, title and credits, and can return to the menu. Human playtesting, performance consistency and final audiovisual approval remain open. No Shipping build or later phase was started.

[Ending video](Phase2H-Evidence/StandaloneEnding.mp4) · [Full walk](Phase2H-Evidence/FullStory.mp4) · [Offline gallery](Phase2H-Evidence/index.html) · [Verification](FULL-STORY-VERIFICATION.md) · [Frame timing](PHASE-2H-PERFORMANCE.md) · [Audit](Phase2H-Evidence/Audit.txt)

## Play locally

From D:\Main001 double-click [Play-Phase2H.cmd](../../Play-Phase2H.cmd) or run it in Command Prompt. Enter starts a new game. Use WASD and the mouse, E for nearby interactions, F for the bandage and lighter, and I for the wrap. Esc opens settings. Use arrows to adjust and Enter to save. F5 saves and F9 restores. R restarts. Run **Play-Phase2H.cmd resume** to load the latest FinalAir_v1 checkpoint. Earlier saves are separate. There is no automatic migration of a Wake save.

After Arun's question, approach him. Strike the lighter after the power fails. Stay close enough to see him, then follow the open doorway. Relight after the impact and silence. At credits, Enter returns to the menu, R starts over, Esc opens settings and X quits. The title menu also accepts X.

The executable is Saved\Phase2F\LineStage\Windows\Main01\Binaries\Win64\FinalAir.exe. Keep it beside the existing binaries and content. It runs /Game/Line/L_Minsaram?FinalAir with the same cook as 2F and 2G. The launcher builds a missing executable using Tools\Phase2H\build.ps1. A source checkout needs Git LFS, the local UE 5.9 toolchain and an existing Line cook. Tools\Phase2F\retry.ps1 -LocalCook is the earlier stage creation path. No duplicate package was created. The ignored local stage is required to play.

## Continuity and implementation

The incoming [Wake walk](Phase2H-Evidence/IncomingWalk.txt) passed 99 checks. Karthik remained inside after the hallway impact. Ravi, Selva and Mani were dead. Marks 0–2 were set, with Arun and Karthik clear. Arun regained awareness and dropped the kitchen tool. The entrance still blocked passage. The household lights, fan, hum and ordinary radio returned. The missing fifty, warning, shards, ash and displaced chair persisted. No continuity repair was required.

* [Ending choreography](ENDING-CHOREOGRAPHY.md) keeps Arun's two questions and the player's approach. The blackout stops household power and audio. The same hand, ignition and pilot light return. A motionless suspended pose and mask 15 replace the previous state behind black. No act, method or injury is shown. The player can leave the picture alone.
* Three dishes move. The entrance opens outward into the landing and becomes the only source of household light. Approach closes it before the capsule can cross. No objective HUD or alternate escape appears.
* The [dark figure](BLACK-ENTITY-DESIGN.md) inclines toward the flame. A breath disturbs it before extinction. The force carries Karthik through the living-room window. The choice of this opening follows the existing layout. The canon leaves the room unspecified. The reduced setting gives a black cut instead of a rapid crossing.
* Three neighbours gather below. The camera rises to the same figure at the rail. It turns back inside. The receiver interference, DEAD AIR title, credits and saved completion end the story. The question of who paid, the note, the photograph, the forecast and both apparitions remain unexplained.

## Verification status

| Area | Result |
|---|---|
| Canonical story | PASS through credits and return to the main menu |
| Automated gameplay | PASS for the scripted route. 116 checks in the unrecorded walk and 116 in the separately recorded walk. Credits at 9m 31s, completion check at 9m 35s. Human duration unknown. |
| Recovery | PASS for 42 fresh-process checkpoint loads with 182 checks and a separate completed-slot reload with four checks |
| Earlier maps | PASS for Cast 58, Iravu 49, Osai 59 and Line 86. All 12 tracked maps unchanged. |
| Director | PASS for 54 checks across three seeded traces. All 16 original rules retained. |
| Development fixtures | PASS for 147 checks in the [1080p settings and route test](Phase2H-Evidence/StandaloneTest.txt), 21 in reduced mode and 21 in the revised ending recording. |
| Dependencies | PASS for 314 project packages, one direct engine dependency and runtime bindings |
| Performance | PARTIAL. 123.09 FPS average, 48.76 FPS 1% low, 238.60 ms worst. The ending averaged 136.24 FPS and the exterior averaged 133.72 FPS. |
| Human playtesting | Pending, including hardware controls, comfort, pacing and audio |
| Final audiovisual quality | Pending, including speech, blocking, scene transitions and credits review |
| Shipping readiness | Pending. Development only. No Shipping build or distribution. |

## Evidence limits and defects

The [ending recording](Phase2H-Evidence/StandaloneCapture.txt) begins at the recovery question and averages 22.31 viewport samples/s over 68.62 seconds. Its longest gap, 390 ms, was at startup. The [full traversal](Phase2H-Evidence/FullStoryCapture.txt) averages 13.92 samples/s and includes a 400 ms gap. Both 640 × 360 recordings hold frames at 24 fps with stereo game audio. They stop in credits. The logs cover menu travel and the new-game check. Neither recording demonstrates smooth performance. The 27 screenshots use a separate reduced-motion fixture.

The unrecorded benchmark and revised ending recording logged zero underruns, the incoming rerun logged three and the long capture logged six. The television capture had a render-thread spike. See [performance and mixer review](PHASE-2H-PERFORMANCE.md). Earlier compiler errors came from colliding names in Unreal unity compilation and a format string check. The first new-game assertion caught the fixture reapplying itself. The initial geometry pass also had inverted faces. Those problems were corrected before the passing walk.

The first-person rigs remain nonblocking, so intersections are possible, particularly on the full automated walk. The revised short route avoids the closest pass. Contact, resident gliding, doorway visibility, the disappearing grille, the balcony panel and comfort at FOV extremes need human review. The film uses code-authored poses and a minimal exterior set. The dialogue is captioned. Original synthesized effects stand in for crowd voices and breath. There are no actor takes. Final contributor names and distribution attribution are pending. Test the separate player completion archive, physical R and X controls, reduced settings, manual mid-action saves and audio on speakers and headphones.

## Recovery and resources

| Item | Value |
|---|---|
| Incoming branch and tag | production/phase-2g, phase2g-arun |
| Recovery tag | phase2h-start at 548d1cbe647caab231966ce90fd4abb591fbc5f5 |
| Working branch | production/phase-2h |
| Playable and primary benchmark | phase2h-playable at 6cb860953786f42cd5281d46116b60ab1ca2e786 |
| Final gameplay source | c34a699. The only C++ delta after the benchmark adjusts the Take and Probe cameras and screenshot timing in EndingQA.cpp. |
| Evidence revision | Local tag phase2h-ending identifies the commit containing this report. Resolve it with git rev-parse phase2h-ending. |
| Primary executable SHA-256 | 2915700ece51d95f4cbac329e418cc9593d1966608769d718a38bf9045b62d99 |
| Final staged executable SHA-256 | 18737d0f91f771d4f4f356c316945d08351c5a7adad0a9e1ccd358f47e1def03 |
| Initial free space on D | 34,861,801,472 bytes, 32.47 GiB |
| D free after evidence staging | 27,888,283,648 bytes, 25.97 GiB |
| Repository integrity | Git object, LFS object and LFS pointer checks passed. |
| Reserve and spending | 15 GiB protected. Spent INR 0. |

No change to D:\Main01, no unrelated cleanup, no publishing and no external purchase. The unrelated untracked scripts at the project root remain outside the commits.
