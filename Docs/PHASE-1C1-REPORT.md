# Dead Air · Phase 1C.1 playtest build

Run **Play-Phase1C1.cmd** from the project root with the Development Editor module built. Enter starts the demo. Esc or P pauses. Use the arrow keys to adjust options and Enter to save and return. WASD moves, E interacts, Q tunes or cancels, A/D rotates inspected objects, F5 saves, F9 restores and R restarts.

The demo uses /Game/Phase1C1/L_Monsoon and separate Monsoon_Checkpoint and Monsoon_Preferences slots. Phase 1C remains at cefdcd8bf5892e790e4622dc7344bef4af723897. The original maps are unchanged. Early tests reused the old automation slot. The final build separates QA saves too. No packaging or external service purchases. Spend ₹0. Free space after capture was 28.4 GiB.

## Playtest priorities

Human visual, listening and gameplay approval remains open. Check mouse comfort with your actual DPI, rain audibility at the entrance and windows, visibility of streaks against bright panes, clue readability, and any stalls during lightning or room changes. The benchmark missed a sustained 60 FPS frame budget.

## Changes and evidence

- The old pawn multiplied already processed GetInputMouseDelta values by 0.115. The [legacy test](Phase1C1-Evidence/Before.txt) measured 3.0176° yaw for 400 counts. The new controller accumulates mouse event displacements once at 0.12° per count by default. Only the optional smoothing filter uses time. Motion blur is disabled. Paused motion is discarded. The range is 0.1–5× with FOV 70–110°. [Test](Phase1C1-Evidence/Test.txt) measured 48° on both axes at 29.99, 59.98 and 90.06 FPS using injected events. [Resume](Phase1C1-Evidence/Resume.txt) verified 1.1× after a process restart.
- The initial Blender and Unreal pass added window-facing terraces, skyline layers, rooftop tanks, cables, palms, warm windows, wet surfaces, folded fabric, books and family details. Compare the [street](Phase1C1-Evidence/pair-1.jpg), [bedroom](Phase1C1-Evidence/pair-4.jpg) and [dining area](Phase1C1-Evidence/pair-6.jpg). All seven pairs place Phase 1C on the left and the new map on the right. Rain uses repeating exterior meshes with independent pane streaks. The authoring log recorded 16 meshes, 19 sound bindings and zero missing direct hard package references. No exhaustive room-by-room leak or UV check was performed.
- After inspecting the renders, one refinement pass replaced enlarged blurry headings with a pixel grid and tightened the objective panel. See [title](Phase1C1-Evidence/Title.jpg), [pause](Phase1C1-Evidence/Pause.jpg) and [ending](Phase1C1-Evidence/07-complete.jpg). A second concentrated the rain sheets around the openings, offset wind motion and increased the filtered downpour and local pane gains. Rain remains fine against some backgrounds. The storm includes moving palms, light pulses, reduced flashing and delayed near and far thunder.
- The controller and HUD preserve observation gates and channel changes. Added tuning feedback, inspection lift and rotation, contextual clues, keypad feedback and fades. The existing eased door swing and player clearance checks remain. The main run passed 82 checks, restore passed four and the route passed 77. The scripts exercise wrong-order interactions, wrong code recovery, all five stages, restart and restore. Most interactions use scripted positioning. QA bypasses the manual restart fade. These tests cannot exclude every softlock.
- [Gameplay clip](Phase1C1-Evidence/Monsoon.mp4) covers the TV, radio and window in 8.58 seconds. It uses 154 timestamped Unreal frames resampled to 30 FPS and the actual stereo mixer output. The first muted take was discarded. The final AAC track measured −31.3 dB mean and −10.5 dB peak with FFmpeg. This is a signal check only.

## Performance

Uncapped 1920×1080 offscreen editor game mode, RTX 4060 Laptop. Another editor session was open. Fixed samples use 240 frames per view. [Prior results](Phase1C-Evidence/timing.json) have no equivalent full route.

| View | Phase 1C FPS | Phase 1C.1 FPS | New p95 ms |
|---|---:|---:|---:|
| Arrival | 110.43 | 105.19 | 10.80 |
| Broadcast | 103.93 | 96.63 | 12.74 |
| Kitchen | 117.74 | 87.17 | 21.10 |

The [first route](Phase1C1-Evidence/Route-first.txt) averaged 83.71 FPS with p95 21.36 ms and a 184.35 ms maximum. Switching from repeated GPU sampler launches to a continuous sampler gave [95.17 FPS](Phase1C1-Evidence/Route.txt) across 2,241 frames in 23.55 seconds, p95 14.46 ms, p99 24.59 ms and maximum 91.30 ms. Frames during flashes reached 46.35 ms and those within 350 ms of transformations reached 19.61 ms. These windows show coincidence only. The cause of the stalls remains unresolved. Machine-wide peak GPU usage was 4,796 MiB during Route and 4,907 MiB during Test versus 4,822 MiB in the prior Test.

## Audio and authorship

[Manifest](Phase1C1-Evidence/audio.json) lists 12 new synthesized sources and seven inherited project cues. Eleven continuous components cover downpour, four windows, roof, wind, two fans, ballast and drips. Spatial effects include footsteps, static, ringing, hinge, tuning, thunder and spectral cues. The former rain loop is disabled. Master, ambience, effects and dialogue have separate controls. No spoken voice ships. To stage a future licensed ElevenLabs cue locally, run Tools/Phase1C1/audio.py with --voice and --rights paths to a mono 32 kHz PCM16 WAV up to 12 seconds and its provenance and reuse terms. Run Author with the generated assets present to import Voice. No API or code redemption was used.

The human playtester identified weak ambience, sparse exterior views, low sensitivity and unfinished presentation and set the scope and budget. OpenAI Codex (GPT-6) continued existing work, reviewed renders, edited C++ input, UI, storm, saves and QA, added mixer capture and evidence generation, and ran the build and tests. Earlier partial work had no confirmed model identifier. Blender Python generated geometry, Unreal Python authored assets, NumPy and SciPy synthesized sound, and Pillow and FFmpeg assembled evidence. No human sign-off is implied.

To reproduce, use Tools/Phase1C1/launch.ps1 with Before, Test, Resume, Route, Views and Record in that order, then run Tools/Phase1C1/evidence.py. Record enables background sound for that process and writes about 1.3 GB of scratch frames under Saved.
