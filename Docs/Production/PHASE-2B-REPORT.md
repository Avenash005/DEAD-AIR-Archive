# DEAD AIR | Phase 2B | PARTIAL

The opening plays through dinner in the new apartment. The 1080p average meets the target. Frame pacing and Windows distribution still need work. This checkpoint ends before the ritual. Character production and later chapters have not begun.

## Launch on Windows

1. From the UE 5.9 working copy with Git LFS content present, double-click `Play-Phase2B.cmd` in the project root. For an unregistered engine set DEADAIR_UE_ROOT to its installation directory first. A fresh checkout needs the C++ build tools. This launches `/Game/Evening/L_Marina` in a separate game window. An editor already open on the old DLL will continue showing the earlier version.
2. Press Enter, walk inside with WASD and look with the mouse. Use E to interact, F to wrap the dressing, F5 to save, F9 to load and R for a fresh evening. The companion gives hints when idle. Follow the conversation through setting four places by the television.
3. Esc opens settings. Select Picture with up/down, use left/right to change it and Enter to save and return. Marina has separate gameplay and QA slots. Preferences carry across sessions.

## Picture and place

[Visual direction](VISUAL-DIRECTION.md) describes the post-tonemap material, requested resolution scales, nearest upscale and full-size Canvas layer. Clean Retro won the close text comparison. The two heavier looks soften fine lettering and increase shimmer. Compare the living room, weather headline and glass curvature across the following captures.

| Picture | Room | Paper | CRT |
|---|---|---|---|
| Clean Retro | [Room](Phase2B-Evidence/Preset0-0.jpg) | [Paper](Phase2B-Evidence/Preset0-1.jpg) | [CRT](Phase2B-Evidence/Preset0-2.jpg) |
| Classic PSX | [Room](Phase2B-Evidence/Preset1-0.jpg) | [Paper](Phase2B-Evidence/Preset1-1.jpg) | [CRT](Phase2B-Evidence/Preset1-2.jpg) |
| Distorted Horror | [Room](Phase2B-Evidence/Preset2-0.jpg) | [Paper](Phase2B-Evidence/Preset2-1.jpg) | [CRT](Phase2B-Evidence/Preset2-2.jpg) |

Each pair shows Home on the left and Marina on the right, resized from 1080p. The [before](Phase2B-Evidence/Before-Gallery.txt) and [after](Phase2B-Evidence/Gallery.txt) camera transforms match at all ten positions. Rain, fabric and idle motion can vary.

- [Living room](Phase2B-Evidence/Compare-Living.jpg), [kitchen](Phase2B-Evidence/Compare-Kitchen.jpg), [bedroom](Phase2B-Evidence/Compare-Bedroom.jpg), [landing](Phase2B-Evidence/Compare-Entry.jpg) and [hall](Phase2B-Evidence/Compare-Hall.jpg) show the worn oxide grid, chipped plaster, smaller ceramic repeats, reed mat, domestic lighting and folded laundry.
- [Table](Phase2B-Evidence/Compare-Table.jpg), [paper](Phase2B-Evidence/Compare-Paper.jpg), [portrait](Phase2B-Evidence/Compare-Portrait.jpg) and [television](Phase2B-Evidence/Compare-TV.jpg) show the used crockery, relocated clutter, ordinary MORE RAIN AHEAD headline, five original placeholder faces and independent CRT programme.
- [Window](Phase2B-Evidence/Compare-Window.jpg) retains the Phase 1C.1 rooftops, tanks, wires and wet exterior. Added heavy rain streaks and small curtain offsets complement the existing storm. Light backgrounds can still swallow droplets.

The [ordinary](Phase2B-Evidence/Ordinary.jpg), [failure](Phase2B-Evidence/Failure.jpg), [lighter](Phase2B-Evidence/Lighter.jpg), [restored](Phase2B-Evidence/Restored.jpg), [blackout](Phase2B-Evidence/Blackout.jpg) and [escape](Phase2B-Evidence/Escape.jpg) stills are isolated lighting comparisons. Only ordinary evening runs in play. The tabletop lighter and landing tests use their own views. Dark traversal remains untested.

## Production changes

- `Content/Evening` holds a separate derived map, 15 new Blender mesh groups, original procedural print and surface textures and Unreal materials. Reused the apartment shell, basic furnishings, cookware, calendar, switches, telephone, charger, grilles, friends, soundscape and interactions. New tiffin boxes, hanging utensils, chappals, water stand, remote, laundry and snacks have no blocking collision.
- `Source/Main01` changes span Broadcast.h, Evening.cpp, Home.cpp, HomeQA.cpp, Monsoon.cpp and SignalHUD.cpp. The Evening tag scopes the picture menu and presentation. The phase preserves the hidden opening state machine. Meena's line now refers to the mat without assuming its previous colour.
- `Tools/Phase2B` contains generators, editor authoring, launch, cook and evidence scripts. Authored states include a breakable tea prop with hidden pieces, wear/crack/stain materials, protected paths and critical items. Face overlays are hidden and require attachment before later movement. No physics destruction, predictions, altered headline, scare triggers or new character rigs run here.
- See [asset origins](ASSET-LICENSES.md) and the [AI ledger](AI-CONTRIBUTION-LEDGER.md). Evidence images and video use Git LFS.

## Verification

| Check | Observed result |
|---|---|
| [Author](Phase2B-Evidence/Author.txt) | 228 references checked, zero missing. No missing game package or failed material compile matched the evidence log scan. This covers the tested maps and paths. |
| [Test](Phase2B-Evidence/Test.txt) | 43 checks passed. Walked in, received greeting and weather lines, inspected the photo and paper, toggled ordinary TV, refused early plates and repeated the request. Rinsed and chopped vegetables, cut finger, entered unlocked bedroom, retrieved and applied dressing and restored it. Saw idle guidance, Arun asleep, charger handoff, plates placed and four seated. |
| Controls | Test adjusted sensitivity and ambience, toggled subtitles and reloaded picture, subtitle and gain preferences in the QA slot. Checked captions in the renders. No complete matrix of every audio, accessibility or graphics combination. |
| [Resume](Phase2B-Evidence/Resume.txt) | Three checks passed, including seating restored in a new process. |
| [Route](Phase2B-Evidence/Route.txt) | 49 checks passed, including eight movement legs out and back through the kitchen and the bedroom threshold. Other interaction checks use positioned traces. No full collision sweep. |
| [Prototype](Phase2B-Evidence/Prototype.txt) | Phase 1C.1 reached stage 5 with zero errors and consistent 48-degree mouse rotations. The 90 cap achieved 66.36 FPS. Home also completed its baseline route. Prior map and config paths have no tracked differences from phase2a-opening. |

The observed run shows contextual prompts and dialogue without a checklist, uses the ordinary receiver path and stops at [dinner](Phase2B-Evidence/13-dinner.jpg). No supernatural event appeared. The timed route and resume test preceded the final subtitle-only fix. Test and recording used the revised text.

[Performance comparison and hitch investigation](PERFORMANCE-BASELINE.md) cover the measured 94.22 to 99.31 FPS average, 22.19 to 25.69 FPS lows, worse P95, 98.53 ms worst new frame and 6,216 MiB sampled machine GPU peak. The timing evidence does not establish a single cause or sustained 60 FPS.

## Windows packaging

[Cook excerpt](Phase2B-Evidence/Package.txt) from the bounded Win64 Development BuildCookRun attempt. The native game build completed before the final subtitle edit. The seven-minute guard then reported `Stopped package probe at resource limit` during cooking. The last update was `Cooked packages 673 Packages Remain 177 Total 850`. The drive still had 23.65 GiB free. The cooker also reported `Available virtual memory 914MiB is less than 2048MiB` and ongoing shader compilation. This is a timeout. No missing Win64 dependency or fatal compiler error was identified. Staging, packaged launch and packaged interaction remain unverified.

For a separate packaging session, retain shader caches, close unused editors after saving work, run without parallel QA, allow a longer monitored first cook in Tools/Phase2B/package.ps1 and recheck memory. Rebuild from the checkpoint for the revised subtitle. Launch the staged executable with the explicit map URL and verify entry, interaction, save and reload before distribution. No build was uploaded.

## Recording and review

[Opening recording](Phase2B-Evidence/Marina.mp4) runs 38.46 seconds. The scripted in-engine sequence reached dinner with [34 checks](Phase2B-Evidence/Record.txt). It uses explicit view changes and includes the live game mix. FFmpeg encoded 547 timestamped frames at a constant 24 FPS with repeats, yielding 923 H.264 frames at 1920×1080 and 38.44 seconds of AAC stereo. Full audio and video decode exited 0. Peak measured level was −11.9 dB. The cast still uses proxy poses and text dialogue. Have a human review speech pacing, sound balance, synchronisation, period details, caption size, controller-free mouse comfort, pointing at the charger, reading the paper at play distance and the uninterrupted walk to dinner. Recheck aliasing, repeated wear, stiff laundry and curtains, dark visibility and flashing on target displays.

To reproduce, invoke `powershell -NoProfile -ExecutionPolicy Bypass -File Tools/Phase2B/launch.ps1 Test` from the root. Substitute Resume after Test, or Gallery, Presets, Profiles, Route and Record individually. See the performance protocol for the baseline option. The evidence exporter expects a baseline Gallery and Route archived under Saved/Phase2B/Base. Run `python Tools/Phase2B/evidence.py clip` immediately after Record while the raw frames are available.

## Recovery and resources

Branch `production/phase-2b`, completed snapshot `phase2b-evening`. Both `phase2b-start` and `phase2a-opening` identify f27f62f5e6be0161b6df0889fc808ff37294fe9b. Retain the corresponding LFS objects. Use Play-Phase2A.cmd for the preserved Home opening. No changes to the separate original project.

₹0 spent. 40 new Unreal packages total 2,880,957 bytes. The 55 evidence files total 63,513,402 bytes. Saved/Phase2B held about 111 MiB after removing 4.23 GiB of this run's raw capture frames. Free space was 19.51 GiB with those frames present and 23.73 GiB after cleanup, before the final LFS checkpoint. Engine caches and local build outputs are outside these tracked totals.

Stop here for human art and play review. Prioritize a clean standalone launch and hitch trace before scheduling character work.
