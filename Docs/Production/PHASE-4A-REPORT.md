# DEAD AIR | Phase 4A

**PARTIAL overall.** The Windows Development visual foundation is playable. Human evaluation, encounter visibility and frame pacing remain open. The developer's last ratings remain 4/10 graphics, 4/10 horror and 4.7/10 overall. The scripted route cannot establish whether the game is frightening.

[Paired scenes and presets](Phase4A-Evidence/index.html) · [Gameplay recording](Phase4A-Evidence/StandaloneEnding.mp4) · [Review route and questionnaire](DISTORTED-REALITY-DESIGN.md) · [Timing and hitches](PHASE-4A-PERFORMANCE.md)

## Launch

From Command Prompt, run the following or double-click [Play-Phase4A.cmd](../../Play-Phase4A.cmd).

```bat
cd /d D:\Main001
Play-Phase4A.cmd
```

Enter starts the game. Move with WASD and the mouse. Use E for actions, F for the bandage and lighter, I for the wrap, Esc for settings, arrows to change settings and Enter to save. F5 saves and F9 restores. Run `Play-Phase4A.cmd resume` to load the current local FinalAir_v1 save. The new package has a separate Saved directory. It does not copy saves from the old package. Existing preferences in the active user directory retain their picture index.

For isolated review run `powershell.exe -NoProfile -ExecutionPolicy Bypass -File Tools\Phase4A\review.ps1 Entrance`. Substitute Opening, Window, Board, Storm, Blackout, Hall, Lighter, Prediction, Possession, Entity or Street. Each run refreshes a private copy. A clean checkout needs Git LFS assets, the UE 5.9 toolchain, a Development stage and a completed Walk to create the review fixtures. No checkpoint picker appears in normal play.

## Recovery

The last verified production state was `production/phase-2h` at `b3dfb43fb8139ebd41144b345ec7d7629e7b9472`, tagged `phase2h-ending`. The existing `production/phase-4a` branch and `phase4a-start` recovery tag pointed to the same commit. There was no Phase 3 branch, tag or completion report. Phase 3 remains unverified, including the intended human play duration. No separate AGENTS.md or defect register was found. Open defects are recorded here.

The session resumed with five authored materials, runtime changes, partial tools and notes, a successful file cook, baseline and early comparison runs. The executable in the stage lagged the newer compiled game. The stage was refreshed without recooking unchanged content. The earlier FinalAir executable matched its published SHA-256. The old maps and packages remain available. All work stayed in D:\Main001 and local build-tool caches. D:\Main01 was excluded.

## What changed

* [Rendering architecture](RENDERING-ARCHITECTURE.md) reuses the first-person camera and receiver settings. Distorted PSX is the fresh default. A 640 × 360 sampling grid at 16:9, ordered colour reduction, quantized movement, UV drift, analog interference and stronger edge shading replace the static old look. Clean Retro and Nightmare retain the clearer and stronger options. The UI remains on the native Canvas.
* The [controller](VISUAL-CORRUPTION-CONTROLLER.md) reconstructs the six stages from story facts. The ordinary opening stays spatially steady. The board, death, search, possession and escape build pressure. The laugh and restored electricity give temporary relief. No new save field controls story progress.
* Shared plaster, floor and tile wear covers 33 panels. Four thin sheets add rain and edge grime. Characters retain the same rigs and motion. Only possessed Arun receives extra vertex rounding. The two optional figures and final silhouette use local light. No final replacement models were created.
* The wick throws a short warm shadow with moving falloff. The drawer pickup and fuse fitting shift the source toward the visible face of the flower. The final breath still owns extinction. The open landing casts white light through the entrance, then goes dark on closure.
* Mani stops advancing during the chair slide and faces it until Selva screams. The chair path and encounter selection remain unchanged. No story rewrites, timed extinction, destruction system, new voices, character redesign or Phase 4B work.

## Packaged evidence

The [unrecorded walk](Phase4A-Evidence/After-Walk.txt) passed 116 checks. The route entered from the landing, completed preparation, dinner, the single note, ritual, four-second reprieve, blackout, lighter, first death, clue changes, door attempts, chair, call, missing money, search, discovery, fuse, prediction, possession, struggle, recovery, final blackout, escape attempt, encounter, forced exit and monsoon aftermath. Credits began at 571.167 seconds. The game returned to the menu and started a new arrival. This measures a scripted route. It gives no estimate of human completion time.

The walk reached stages 0 through 5 and reset to 0 on menu travel. It averaged 132.31 FPS with a 47.07 FPS 1% low and a 143.67 ms maximum frame. See [performance](PHASE-4A-PERFORMANCE.md) for version boundaries and effect comparisons. The walk came before the last drawer and socket lighting change. No story logic changed after that run.

The [gallery](Phase4A-Evidence/index.html) pairs 2H Clean Retro with 4A Distorted PSX. The ten fixed room views match by logged pawn position and control rotation. The two versions use the same fixed-step story scripts. The 2H binary did not log each story camera, so exact matches for moving shots cannot be established independently. The landing outside the apartment and the exterior aftermath are separate views. The [camera record](Phase4A-Evidence/Cameras.txt) includes the new poses, story flags, preset and comfort setting. The 24 normal-motion checkpoint captures match across presets at eight saved poses. The bedroom row shows the approach during the rise. The [dedicated possession shot](Phase4A-Evidence/After-Wake-05-Float.png) frames Arun directly.

The [ending video](Phase4A-Evidence/StandaloneEnding.mp4) uses the packaged game from Arun's question through credits. The engine supplied 1,573 viewport samples over 68.614 seconds at **22.91 samples/s**. The largest gap was 227 ms. The 640 × 360 output holds frames on a 24 FPS timeline with a 68.437 s stereo mixer track. The clocks differ by about 0.18 s. Decoding passed. See [capture statistics](Phase4A-Evidence/StandaloneCapture.txt) and [sample times](Phase4A-Evidence/StandaloneTake-times.csv). A separate reduced-motion run supplies the paired ending stills.

## Verification boundaries

| Check | Result |
|---|---|
| [Final stage story and settings](Phase4A-Evidence/After-Test.txt) | 148 checks passed through credits, menu return and new game. The fixed-step run checks preparation, cut, bandage, clues, lighter, telephone, investigation, fuse, subsequent canonical events, sensitivity, ambience, subtitles, preset save and the four distortion controls saved at zero. [The held flower](Phase4A-Evidence/After-Test-Flower.png) is visible in the revised capture. |
| [Recovery](Phase4A-Evidence/Recovery.csv) | 42 fresh launches passed 182 checks. The completed QA slot passed four more. Initial stages matched each expected checkpoint, including the return of power and the final blackout. |
| [Reduced ending](Phase4A-Evidence/After-Probe.txt), [Wake](Phase4A-Evidence/After-Wake.txt), [director](Phase4A-Evidence/After-Study.txt) | 21, 15 and 54 checks passed respectively. The ending video run separately passed 21. |
| [Picture choices](Phase4A-Evidence/index.html#presets) | Three current and three earlier presets, four sampling grids, 24 matched restored views, 1080p and 1280 × 800 Canvas. All 18 settings rows fit at both sizes. |
| [Dependency check](Phase4A-Evidence/Dependencies.txt) | The existing registry walk covered 319 project packages and one direct engine dependency with zero missing. Runtime logs show 33 panels and four panes. |
| Earlier stages | The resumed workspace had successful [Cast](Phase4A-Evidence/LegacyCast.txt), [Iravu](Phase4A-Evidence/LegacyIravu.txt), [Osai](Phase4A-Evidence/LegacyOsai.txt) and [Line](Phase4A-Evidence/LegacyLine.txt) logs with 58, 49, 59 and 86 checks. These predate the final executable. All 12 tracked maps are unchanged relative to the recovery tag. |
| Local build | Unreal Engine 5.9.0 Windows Development. The separate file cook and package succeeded. C++ updates used the same cook. [Binary hashes](Phase4A-Evidence/Builds.txt) distinguish the reference build, walk and final stage. No Shipping test. |

The executable is `Saved\Phase4A\Stage\Windows\Main01\Binaries\Win64\Main01.exe`. Keep the surrounding stage intact. [Evidence checksums](Phase4A-Evidence/SHA256.txt) apply to local files before any text line-ending conversion. The branch is `production/phase-4a`. Implementation commit `417f9f6` contains the game, launcher and tests. Resolve `phase4a-distorted` for the local report and evidence commit. No remote publication. Spending was ₹0.

After staging the evidence, D had 26.64 GiB free. The 15 GiB reserve remained intact. The gallery includes 140 packaged PNGs. All 181 files listed in the evidence manifest passed local SHA-256 verification. The earlier game and support scripts outside the Phase 4A changes were left in place.

## Open defects and human review

| Finding | Evidence and next check |
|---|---|
| Optional figures missed | Seed 4071 did not select either during the walk. [Study](Phase4A-Evidence/After-Study.txt) explicitly triggers them. The running face and raised hand are visible. The watcher against the grille reads mostly as a silhouette. Check real encounter frequency and distance before future character work. |
| Companion during the chair | The route remains open after the impact. Check Mani's gaze, feet and timing from the kitchen and hall. Route completion alone cannot confirm the performance. |
| Character shapes and movement | Blocky faces, hands and the final placeholder head remain conspicuous. Close intersections are possible. Preserve the rigs for the separate redesign. |
| Darkness and clues | The first drawer comparison left the rosette too dark. The revised capture separates the green inset and gold spokes. Check the bright nearby sleeve, off-axis newspaper, portrait marks, backlit hallway and doorway on the actual laptop. Confirm no wall spill or loss of navigation. |
| Comfort and pacing | Test real controls, subtitles, FOV extremes, audio on speakers and headphones, manual mid-action F5/F9 and the completed player slot. The 1% low misses 60 FPS. Investigate startup waits and repeat with a quiet desktop. |

Use the [questionnaire](DISTORTED-REALITY-DESIGN.md) before assigning another rating. The developer's 8/10 goal is for the full overhaul. Human approval, Shipping verification and distribution are outside this record.
