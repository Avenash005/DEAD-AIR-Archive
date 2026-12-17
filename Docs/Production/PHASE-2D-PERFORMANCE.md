# Iravu | Windows Development performance

**PARTIAL.** The measured average exceeded 60 FPS in each sampled window. Short stalls remain visible, particularly near the retreat. One run per executable does not establish sustained performance.

## Scope

i7-13650HX, RTX 4060 Laptop 8 GB, 32 GB RAM. UE 5.9, D3D12, offscreen game viewport requested at 1920 × 1080 with VSync and frame cap disabled. Clean Retro preset 0 uses 75% internal screen percentage and viewport upscaling. The UI and captured stills are 1080p. The packaged run uses an audio mixer with a null output device. Verify a foreground session on the actual display and speakers.

[Editor walk](Phase2D-Evidence/Walk.txt) and [packaged walk](Phase2D-Evidence/StandaloneWalk.txt) used normal character movement and interaction inputs under automated control. Both include the entrance, kitchen, bedroom, dinner, ritual, missing friend, first death, clues and lock attempts. The editor run overlapped the incremental Development build for part of the route. The packaged walk ran separately. The record and still passes incur synchronous capture cost and are excluded.

| Process and window | Frames | Mean FPS | 1% low FPS | p95 ms | p99 ms | Worst ms |
|---|---:|---:|---:|---:|---:|---:|
| Editor full | 14,745 | 102.04 | 32.60 | 17.12 | 22.49 | 97.14 |
| Editor ritual | 3,186 | 90.46 | 29.96 | 19.34 | 24.16 | 95.50 |
| Editor death | 1,450 | 96.22 | 31.28 | 18.81 | 22.90 | 90.68 |
| Development full | 12,104 | 83.75 | 16.71 | 21.15 | 32.45 | 294.79 |
| Development ritual | 2,471 | 70.13 | 12.10 | 23.64 | 56.41 | 123.95 |
| Development death | 2,008 | 133.36 | 67.71 | 10.44 | 13.23 | 18.95 |

NightQA samples wall time between updates. Mean FPS divides frame count by total elapsed time. The low is the reciprocal of mean frame time across the slowest 1%, rounded up to a whole number of frames. Ritual includes the questions through the pocket retrieval. Death includes dance through the first two seconds of aftermath. Full traversal includes startup frames after the first game update. Its largest packaged stall was on frame 4. The 123.95 ms ritual spike occurred during retreat. A 119.25 ms spike followed during the object storm. The shorter Phase 2C route measured 103.85 / 37.42 FPS in editor and 86.02 / 32.92 FPS standalone with a 69.50 ms standalone maximum. Differences in coverage prevent attributing the delta to any one feature.

## Cost and limits

| Area | Observation |
|---|---|
| Characters | Four NPC pose rigs and hands in play. Mean pose work per update was 121.36 µs editor and 152.51 µs packaged. Position and behaviour work averaged 10.87 and 12.22 µs respectively. |
| Story and effects | The controller averaged 105.46 µs editor and 103.55 µs packaged after seating. This includes interaction, material and transform updates. |
| Motion and damage | Nine selected objects, cap 12. Zero new simulated rigid bodies. One breakable ceramic plate swaps to one shard mesh. Flight is deterministic. Collision is disabled for affected props. |
| Lights and fire | The scene controller found 13 lamps and six powered emitters. One short-range shadowed lighter, one CRT spill and one temporary fire light are added. Fourteen reusable emissive meshes animate the fire. No independent GPU pass timings were captured. The zero GPU field in the walk logs is an unpopulated counter. |
| Audio | Peak of five tracked one-shots on both walks, separate from the ambience and carrier loops. Five underrun messages on the packaged walk and one during Record before the exported excerpt. No underrun messages on the editor walk. Device playback needs human review. |
| Loading and collection | Of the 118 packaged frames over 33 ms, none reported async loading or a collection within the previous 50 ms. Of 34 slow editor frames, two were close to a collection. No loading flag was set. These samples do not identify the cause of the other hitches. |
| Graphics memory | The one-second editor walk sampler peaked at 4,734 MiB machine-wide. This includes other applications. No isolated VRAM measurement. |

[Audit](Phase2D-Evidence/Audit.txt) records timing, frame flags and rig checks. Use an Unreal Insights CPU and GPU trace around the first retreat, the first material change and the three fault windows before changing quality settings. Repeat with audio hardware, normal window focus and representative background applications. Confirm pacing under the player's typical laptop power profile.

## Storage and build

[BuildCookRun](Phase2D-Evidence/Package.txt) reused the local package store. It found 907 packages and finished the requested 893 with none pending. The final Development stage is 1,184,946,757 bytes across 48 files. Content/Ritual is 6,325,841 bytes in 44 packages. The editable source folder is 3,087,726 bytes. Temporary recording PNGs total 395,485,938 bytes. Drive D had about 21.03 GiB before work and 20.11 GiB after staging and capture. Prior stages remain separate. Spend was ₹0.
