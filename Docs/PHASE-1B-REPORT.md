# Phase 1B | Last Broadcast

**Technical checks passed. Director review is pending.** Open `/Game/Phase1B/L_LastBroadcast` in `D:\Main001\Main01.uproject` and press Play to enter the apartment. The 8 GiB GPU showed memory pressure with two editors open. The lower-memory test profile produced four clear gameplay captures.

[Living room](Phase1B-Evidence/final/living.png) · [Bedroom](Phase1B-Evidence/final/bedroom.png) · [Kitchen](Phase1B-Evidence/final/kitchen.png) · [Corridor](Phase1B-Evidence/final/corridor.png) · [CRT](Phase1B-Evidence/final/broadcast.png) · [Dining table](Phase1B-Evidence/final/table.png) · [First-person view](Phase1B-Evidence/compact/gameplay.png)

![Unreal editor view of the apartment with the TV and corridor window](Phase1B-Evidence/final/living.png)

## Scene and visual review

The calendar reads 23 October 1998. A power-cut headline, VHS tapes, a portable radio and a glowing CRT lead the eye toward a silhouette behind the corridor grille. Red oxide floors, two-tone plaster, pleated curtains, a Marina print, plastic chairs, a steel cupboard, cookware and water pots anchor the Chennai setting. This is a stylized interpretation. The exterior and silhouette are painted window textures. The open passages are traversable, and the door leaves, fans and appliances are static props.

The 5.30 × 4.90 m living room connects to a 1.60 m-wide corridor with separate bedroom and kitchen openings. The ceiling is 2.85 m above the floor. Walls are 14 cm thick. Trim leaves approximately 1.21 m clear at the living room opening. A fixed exposure, warm lamps, cool window lights and mild vignette and color fringing keep the space readable.

I inspected six editor angles across the first build and two refinements, plus the captured first-person views.

- The [first bedroom capture](Phase1B-Evidence/v1/bedroom.png) lost visible geometry while the [PIE view](Phase1B-Evidence/v1/bed_play.png) showed the bed. Real-time viewport refresh, a second frame and reframing produced a complete [revised bedroom](Phase1B-Evidence/v2/bedroom.png). The first refinement also added a bedside lamp, wall details, plants and the coastal print and adjusted the light balance.
- The [second living room](Phase1B-Evidence/v2/living.png) exposed texture seams and a crowded TV stand. The final pass wrapped the surface noise, changed prop positions, replaced repeated prints with utensils and a fuse box, and added a radio, tapes and the window silhouette. The six final editor images are 1440 × 860. Gameplay images are direct 619 × 370 PIE captures.
- The plants still have angular leaves, the windows lack exterior parallax, and thin grilles and bright tubes show aliasing. The backsplash motif stretches across the counter. Some tiny text is soft. A future visual pass should refine these details and review the bedside furniture and corridor silhouette with the director.

## Production and recovery

The [asset manifest](Phase1B-Evidence/manifest.json) records original procedural sources, SHA-256 hashes, package paths, material slots, sizes, placement counts and rights. Blender 5.3 generated **54 FBX meshes** with 41,488 source triangles in total. Local NumPy and Pillow scripts generated **32 textures** at 512 × 512. Unreal imported all 86 files and created **32 materials**. The 119 project packages include the map. It contains 258 static mesh actors using 49 distinct meshes, 12 lights, one post-process volume and one player start. Four panel variants and the one-metre calibration mesh remain available in the kit.

The editor verified dimensions, UV channels, material assignments, static collision settings, texture sizes and zero unresolved hard game package references from the Phase 1B folder after reopening. The project uses the existing First Person template for input and movement. No new third-party art, plugins, purchases or manual modelling and placement were required. Additional spending was ₹0.

- The starting tag `phase1b-start` points to `d8ec10c`. The only changed map is `Content/Phase1B/L_LastBroadcast.umap`. The original project passed its 245 source hash checks.
- Implementation checkpoint `16cc6ad9497fcf78b148360e69ba0b1b71c707f4`. Evidence and GPU profile checkpoint `b7b76cb867cbda021eb0befbd05acad204890db5`. Git and LFS integrity checks passed. The restore check initially failed because Windows added carriage returns to filenames. The NUL-delimited retry restored and verified 261 files including the binary assets, with text line endings normalized.
- The restored files occupied 43,542,177 bytes (41.5 MiB), including 13,567,913 bytes of Unreal content. D had 35,420,848,128 bytes free (32.99 GiB) after verification. The observed drive-wide decrease from the start was about 301 MiB including scratch files, LFS, cache activity and other disk use.

## Gameplay and performance

The automation used the local Unreal MCP endpoint on port 8765, confirmed the project and process, and injected the existing `IA_Move` action in PIE. The player started in the living room, crossed the corridor, entered the [bedroom](Phase1B-Evidence/compact/bed_play.png), returned through the [hall](Phase1B-Evidence/compact/hall_play.png), entered the [kitchen](Phase1B-Evidence/compact/cook_play.png), reached the east end, and returned to the living room. All sampled camera heights were 167.52 cm. Two consecutive forward inputs at the east end stopped at the same position (949.93, 270.32) cm. PIE ended successfully. This tests the specified route and obstruction, with static triangle collision on blocking meshes.

| PIE run | Median frame time | Median GPU time | Whole GPU used / total | Observation |
| --- | ---: | ---: | ---: | --- |
| [After editor captures](Phase1B-Evidence/after-captures/play.json) | 50 ms | 19.21 ms | 7,848 / 8,188 MiB | [Memory warning](Phase1B-Evidence/after-captures/gameplay.png) |
| [Fresh editor](Phase1B-Evidence/final/play.json) | 50 ms | 18.10 ms | 7,736 / 8,188 MiB | [Warning reproduced](Phase1B-Evidence/final/hall_play.png) |
| [Reduced allocations](Phase1B-Evidence/compact/play.json) | 50 ms | 4.77 ms | 7,900 / 8,188 MiB | Four reviewed views clear of warnings |

Each run sampled 12 frames at spawn in an offscreen editor capped at 20 FPS. The GPU memory reading is a single machine-wide NVIDIA sample per run. A second Unreal editor was running. The [session profile](Phase1B-Evidence/compact/profile.json) reduced shadow pages, streaming budgets and Lumen atlas size and disabled Lumen reflections. Memory headroom remains uncertain. Repeat on a single editor with uncapped frame timing before deciding performance targets. Packaged performance remains untested.

The first spawn assertion was too strict for the offset between camera and player start. The test now checks a 22 cm horizontal tolerance and the eye height. An earlier session logged a nonfatal viewport override ensure. The fresh session completed validation and traversal. Human visual approval is the remaining acceptance step.

## Reproduction

Use the existing development launcher and local MCP connection from the project root. To reopen the saved apartment with the startup map active, run `python -B Tools/Phase1B/run.py load`. For an optional session-only GPU adjustment run `python -B Tools/Phase1B/run.py compact.py`. Restarting the editor restores its default render settings.

For a rebuild use a working copy. [The scripts](../Tools/Phase1B) reimport matching Phase1B assets and replace only actors tagged `Phase1BGenerated` in the apartment. Keep PIE stopped. Run the following in PowerShell with the development editor connected. The first two commands regenerate the source kit under Saved. To use the exact archived files instead, copy the contents of [ArtSource/Phase1B](../ArtSource/Phase1B) into `Saved/Phase1B` and start at the load step.

```powershell
python Tools/Phase1B/surfaces.py
& E:\3D_Properties\blender\blender.exe -b --factory-startup --disable-autoexec --python-exit-code 1 -P Tools/Phase1B/models.py
python -B Tools/Phase1B/run.py load
python -B Tools/Phase1B/run.py import_assets.py
python -B Tools/Phase1B/run.py scene.py
python -B Tools/Phase1B/run.py validate.py
python -B Tools/Phase1B/views.py review
python -B Tools/Phase1B/run.py compact.py
python -B Tools/Phase1B/play.py review
```

Use `init` in place of `load` only for first creation with an absent Phase1B content folder. Validation rewrites the manifest. The review commands save new views and a movement trace under `Docs/Phase1B-Evidence/review`. The high-resolution editor pass uses the output name `final` and overwrites those captures.
