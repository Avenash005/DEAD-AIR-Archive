# DEAD AIR | Phase 2G | Arun at the door

**PARTIAL** · [Player recording](Phase2G-Evidence/StandalonePrediction.mp4) · [Local gallery](Phase2G-Evidence/index.html) · [Performance](PHASE-2G-PERFORMANCE.md) · [Checks](Phase2G-Evidence/Audit.txt)

The Windows Development walk passed from arrival through Arun dropping the knife and asking what happened. It ended with Karthik and Arun alive, Ravi, Selva and Mani dead, the entrance locked and the apartment lit. The player can move, save and inspect the picture. Approaching Arun does nothing further. No Phase 2H logic or ending was added.

The build exceeds the average frame target. Inconsistent pacing, temporary speech, contact animation and human verification keep this slice open. No Shipping build was produced.

## Play

From D:\Main001 double-click **Play-Phase2G.cmd**. Press Enter to begin. WASD moves, mouse looks and E interacts. Use F for the bandage and lighter, I to inspect the wrap. Esc opens settings. Arrows adjust, Enter saves. F5 saves, F9 restores, R restarts. To go directly to the latest Phase 2G save, run **Play-Phase2G.cmd resume** in that directory. The player slot is Wake_v1. QA slots are separate.

1. Help Mani prepare dinner, treat the cut, return the charger and set out plates. Touch the pointer when invited. After the lights go, find the lighter and watch the passage. Try both doors.
2. Follow the chair into the kitchen. Reassure Selva with water or by staying. Call the electrician. Inspect the panel beyond the bedroom, open the drawer under the phone and return to Selva. Fit the flower into the panel.
3. Follow Mani back to the set. Listen for the bedroom door. Give Arun room to pass and follow him toward the kitchen. No weapon or combat input is available. After the household sounds return, wait for Arun to finish speaking. The photo remains where it fell.

The launcher opens Saved\Phase2F\LineStage\Windows\Main01\Binaries\Win64\Wake.exe with /Game/Line/L_Minsaram?Wake. This is a second Development executable in the existing valid stage, sharing its unmodified cooked content. Play-Phase2F.cmd standalone still opens the original executable. A clean checkout needs the UE 5.9 toolchain and LFS objects. Build the editor module first if missing, then run Tools\Phase2F\retry.ps1 -LocalCook to recreate the ignored Line stage. Run Tools\Phase2G\build.ps1 to build and copy the new target. The checkout does not contain a redistributable Windows package.

## Recovered inputs

| Item | Verified value |
|---|---|
| Original branch | production/phase-2f |
| Tip and new starting tag phase2g-start | 3a442c341714700bf16324e1a0ec9d67440d9fa3 |
| Latest preexisting 2F recovery tag | phase2f-resume at 066a7774824f88bba5347786d317e33ab4fca7ee |
| Earlier tag | phase2f-start at a612da2 |
| Incoming work | phase2g-input at 55766d6 preserves the previously uncommitted Phase 2F production notes and evidence separately. Unrelated loose root scripts remain outside these commits. |
| New branch | production/phase-2g |
| Playable checkpoint | phase2g-playable at d4134e825074da50adb8cee17ae6c2daf3feb22c |
| Final revision | Resolve the local release tag with `git rev-parse phase2g-arun`. The tag identifies the commit containing this report. |

The tip was later than the last 2F tag. There was no final 2F tag, completion report, storage report or standalone performance sheet in the workspace or branch history. The incoming standalone log stopped in the search. I used the implementation, [telephone notes](TELEPHONE-CHOREOGRAPHY.md), [investigation notes](INVESTIGATION-DESIGN.md), earlier Test summary and a fresh [original packaged walk](Phase2G-Evidence/Baseline.txt). No project AGENTS.md or local SKILL.md was present. Git fsck reported dangling blobs only. LFS object and pointer checks passed. No prior tag, map, editable source or original executable was replaced.

## Continuity and delivery

The original walk passed 86 checks. The dinner cue in FLineStory::Tea shows a single fifty and LineMotion returns it to the pocket. Visit records the recent visit, previous call and fuse repair. Payment names Karthik as payer and says the man just left. Pocket exposes the loss. Cut stops the line. The player checks the flower recess, obtains the spare and discovers Selva after an unseen change. The second portrait bit joins Ravi's bit only out of view. Fit requires both deaths and the changed newspaper before Power. The new walk also refused the early drawer, repeated telephone and premature fit. The mystery remains unresolved.

[Prediction](TELEVISION-PREDICTION.md) reuses the apartment, CRT and pose functions. The broadcast leaves both real friends alive. [Choreography](AWAKENING-CHOREOGRAPHY.md) covers the slow door, suspension, landing, head turn, whisper, walk, floor pickup, rush, indoor displacement and interrupted struggle. The original knife stays noninteractive. In the primary run Karthik went from (780, 246) to (918, 245) inside the hall. The mask stayed 6 through entry to darkness and reached 7 before power returned. The room retained its warning, empty pocket, chair and damage. The radio, fan, lamps, weather and hum resumed before the question. A captioned Tanglish performance and optional English remain in the [dialogue manifest](DIALOGUE-MANIFEST.md).

## Verification

| Evidence | Result |
|---|---|
| [Walk](Phase2G-Evidence/StandaloneWalk.txt) | 99 checks, zero failures. Offscreen Windows Development traversal using movement and keys from the landing. No phase skip, combat input or narrative console command. Human foreground completion remains unverified. |
| [Reduced mode](Phase2G-Evidence/StandaloneProbe.txt) | 15 checks. Separate fixture from power, delayed TV attention, kitchen starting position for the throw, reduced flicker and movement, final photo inspection. |
| [Director](Phase2G-Evidence/StandaloneStudy.txt) | 54 checks. Three seeds, event exclusion, scare gain zero, cooldowns and interruption. |
| [End save](Phase2G-Evidence/StandaloneRecover.txt) | Four checks. New process, final state, restored history and free movement. |
| [Mid-throw](Phase2G-Evidence/StandaloneRecall112.txt) and other recalls | 25 fresh-process loads, 114 checks. IDs 90, 5, 6, 7, 91, 14 and 100–118. The interrupted displacement continued through the death, blackout and power return. |
| [Earlier Cast](Phase2G-Evidence/LegacyCast.txt) and [Iravu](Phase2G-Evidence/LegacyIravu.txt) | 58 and 49 checks against their existing cooks. |
| [Earlier Osai](Phase2G-Evidence/LegacyOsai.txt) | 59 checks on the new Development target and prior cook. |
| [Minsaram](Phase2G-Evidence/LegacyLine.txt) | 86 checks, ordinary Line launch without Wake. Verified the original restored-power stop. |
| [1080p Test](Phase2G-Evidence/StandaloneTest.txt) | 130 checks including mouse gain, ambience, picture persistence, subtitle toggle, reduced flashing, saved bandage and the extended route. Fixed-step fixture. |
| [Recording](Phase2G-Evidence/StandalonePrediction.mp4) | 14 checks. Continuous first-person capture, 1,870 samples at 20.42 per second on average, 0.203 s largest gap. The 640 × 360 H.264 file holds frames at 24 fps and includes 91.328 s of stereo. Decode passed. |
| Asset integrity | All 12 tracked maps unchanged. Prior authoring traversal reported 314 checked and zero missing. Current staged loads, required rig bindings and log scans supplement that earlier check. No fresh editor-wide cook or dependency traversal. |

The main benchmark, reduced-mode screenshots, recovery and previous-route tests used phase2g-playable. The only C++ revision afterward changes automated Take movement to wait for Mani and step aside for Arun. The runtime player route is unchanged. The SHA-256 of the benchmark executable was a866b3c85d4d8599119ebcffd13429af05cc77f47c44ecbafc0ac75f3c4b589c. The separate final executable digest is in the [audit](Phase2G-Evidence/Audit.txt). Code and verification tools for the final recording are at e539656. Prior runs used the same stage. A low-resolution diagnostic failed its 1080p precondition and was stopped. A recording retry launched against a still-locked older copy and was discarded.

## Human review and limits

- Walk across the door, stay away from the television, obstruct the kitchen route and check limited visibility at different fields of view. The cast remains nonblocking. A player can cross through an actor or miss the one-time prediction. Test manual F5/F9 inside the motion, side-room cuts and the hallway landing.
- Approve the silhouettes, character identity, knee and wrist contact, chair clearance, head rotation and fall timing. The poses are procedural on existing editable rigs. The fixed-step contact diagnostic logged 137 samples beginning at the same prior retreat obstacle. See the performance notes. The fingers, gaze and floor contact need direction. The blackout and reduced-flash recovery need comfort review.
- Review the Tanglish, whisper and confused delivery with native speakers. There are no spoken takes. Effects are timed from existing original banks. Check stereo on a real output device. The mixer null device cannot validate hardware latency or clipping on speakers.
- The gallery uses actual Development viewport images. The recording uses an automated camera route from a restored-power fixture. The photo still uses a separate inspection position. Sampled footage cannot establish animation smoothness. No synthetic frames or external game assets were used.
- See [test plan](TEST-PLAN.md) for reproduction and manual cases. The earlier Monsoon prototype is preserved in Git. It was not separately played with the new executable.

## Resources

UE 5.9.0-61469031 on the local Windows laptop. D: started at 37,130,940,416 bytes (34.58 GiB). The initial 5 GiB working allowance included no new baked animation or source video, up to 2 GiB of raw viewport samples and roughly 3 GiB for build intermediates, executable, stills and evidence. The existing cook was reused. The protected reserve is 15 GiB. D: still had 34,882,699,264 bytes (32.49 GiB) after final capture. No destructive cleanup, modifications to the sibling project, external service, publishing or paid asset. **Spent ₹0.**
