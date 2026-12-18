# Osai | Performance and recording

**PARTIAL.** The final standalone walk exceeded the 60 FPS average target. The 1% low rose from 16.71 to 36.81 FPS overall and from 12.10 to 40.42 during the ritual. First-death performance regressed from 133.36 / 67.71 to 99.98 / 45.91 FPS. The worst frame grew to 499.17 ms. One successful run cannot establish stable 60 FPS or attribute the improvement to a specific change.

## Method

Intel Core i7-13650HX, RTX 4060 Laptop with 8 GB VRAM, 32 GB RAM, Windows 11, UE 5.9 Development, D3D12. Walk requests a 1920 × 1080 offscreen viewport with VSync off and no FPS cap. Clean Retro preset 0 requests **75% internal resolution**. This measures the upscaled 1080p presentation. Native 1080p rendering, foreground input latency, battery use and sustained thermal performance remain unverified.

[Windows walk](Phase2E-Evidence/StandaloneWalk.txt) is the primary benchmark. Automated movement and normal interaction inputs take the player from the landing through dinner, ritual, death, both locks, 55 seconds of exploration, the kitchen chair and water exchange to the EB decision. No screenshots or video recording in Walk. The previous editor session was left open. GPU sampling with nvidia-smi runs once per second and includes every process. The companion CAST gpuMeanMs field is unpopulated. Use the separate COST counters.

NightQA measures elapsed wall time between updates. The 1% low divides 1,000 by the mean duration of the slowest ceil(N/100) frames in ms. Median and percentiles index sorted samples. Ritual spans the questions through the dark pocket search. Death spans the dance through two seconds of aftermath. Exploration starts when the second lock has been tried. Full includes early gameplay frames. Different route lengths affect the comparison with [Phase 2D](PHASE-2D-PERFORMANCE.md).

## Unrecorded measurements

| Session and window | Mean FPS | 1% low FPS | Median ms | p95 ms | p99 ms | Worst ms |
|---|---:|---:|---:|---:|---:|---:|
| 2D Windows full | 83.75 | 16.71 | — | 21.15 | 32.45 | 294.79 |
| 2D Windows ritual | 70.13 | 12.10 | — | 23.64 | 56.41 | 123.95 |
| 2D Windows death | 133.36 | 67.71 | — | 10.44 | 13.23 | 18.95 |
| Iravu editor replay full | 112.04 | 38.29 | 8.36 | 13.35 | 20.59 | 99.82 |
| Iravu editor replay ritual | 101.42 | 43.87 | 9.27 | 15.74 | 20.50 | 37.95 |
| Iravu editor replay death | 126.60 | 57.55 | 7.57 | 10.60 | 15.04 | 31.37 |
| Osai initial editor full | 85.20 | 19.73 | 10.08 | 22.84 | 34.11 | 182.35 |
| Osai initial editor ritual | 67.55 | 18.98 | 13.04 | 27.10 | 39.36 | 137.19 |
| Osai initial editor death | 81.33 | 21.80 | 10.78 | 23.53 | 30.09 | 74.89 |
| Osai initial editor exploration | 97.12 | 26.11 | 9.09 | 18.79 | 26.84 | 122.70 |
| **Osai Windows full** | **94.44** | **36.81** | 9.56 | 18.24 | 21.59 | 499.17 |
| Osai Windows ritual | 81.63 | 40.42 | 11.01 | 20.40 | 23.22 | 30.77 |
| Osai Windows death | 99.98 | 45.91 | 9.08 | 16.92 | 20.03 | 28.59 |
| Osai Windows exploration | 104.51 | 48.06 | 8.84 | 15.93 | 19.33 | 29.83 |

The first packaged diagnostic run measured 67.09 FPS and a 13.32 FPS low overall. The ritual measured 62.75 and 8.38 FPS. That run recorded no audio underrun warnings but did show 312 wall-time samples over 33 ms. No loading flag or collection within 50 ms accompanied those spikes. A change in buffer size alone cannot establish causality.

The [Iravu replay](Phase2E-Evidence/Baseline.txt) ran before the new disturbances. The [first editor walk](Phase2E-Evidence/Walk.txt) used one queued audio buffer and preceded the light cache and final companion staging. A packaging job started during the last section. The [first packaged walk](Phase2E-Evidence/FirstWalk.txt) overlapped an editor rebuild after the blackout. These are diagnostic samples.

## Thread, motion and rendering costs

COST records means from previously completed frame counters. CPU game, render and GPU work can overlap. Render time can include waits. Summing the columns would overstate frame time. Stage numbers 3–5 are the retreat, storm and fire. Stage 7 is the blackout. Stages 15 and 16 are free exploration and the kitchen chair.

| Window | Game ms | Render ms | GPU ms | Peak GPU ms |
|---|---:|---:|---:|---:|
| Iravu editor retreat | 3.952 | 10.170 | 8.271 | 9.930 |
| Iravu editor storm | 3.635 | 9.511 | 7.623 | 9.575 |
| Iravu editor fire | 3.779 | 9.837 | 8.198 | 9.783 |
| Iravu editor blackout | 4.249 | 8.998 | 4.821 | 8.302 |
| Osai Windows retreat | 3.857 | 12.304 | 8.502 | 9.870 |
| Osai Windows storm | 3.711 | 11.984 | 7.813 | 9.745 |
| Osai Windows fire | 3.759 | 12.618 | 8.281 | 9.990 |
| Osai Windows blackout | 3.656 | 9.661 | 4.884 | 8.932 |
| Osai Windows exploration stage | 3.342 | 9.671 | 5.305 | 6.906 |
| Osai Windows chair | 3.288 | 9.498 | 5.316 | 6.471 |

Across 2,876 packaged ritual frames the weighted game, render and GPU means were 3.816, 12.248 and 7.850 ms. From chair start through reassurance they were 3.345, 9.552 and 5.424 ms. Per-update mean pose work was 126.52 microseconds, behaviour 10.68 and ritual controller work 94.38. Peak tracked one-shots were five, with two additional active director components at their own peak. Peaks need not coincide.

The final 23,836-frame walk recorded 13 frames over 33 ms, nine in the opening and four after the death. No sampled async load or GC in the preceding 50 ms coincided with them. The 499.17 ms startup spike paired with 492.83 ms render, 3.98 ms game and 8.39 ms GPU counters. The next spike was 139.20 ms with 139.94 ms on the render counter. Investigate render waits, pipeline creation and driver stalls with Unreal Insights. The counters cannot distinguish those causes. The [audit](Phase2E-Evidence/Audit.txt) lists the paired samples and the executable hash.

The ritual already used staggered kinematic trajectories. Iravu selected nine props. Osai reserves the original hall chair for the kitchen, leaving eight in the ritual. Stage-entry samples found zero simulated flight actors. Optional movement is exclusive and uses preplaced meshes. Settled objects and the chair cannot block the route. A physics pool would add work without replacing a measured rigid-body burst. These checks do not isolate Chaos or character sweep milliseconds.

There are 13 lamp components, six powered emitters, a temporary fire light, CRT spill and a shadowed lighter. The fourteen reusable fire meshes are updated while burning and on state changes. Lamp and emitter switching is cached. The apparition uses one short-range unshadowed light. Stage averages include other work, so they cannot establish the cost of individual particle, shadow, material or lighting passes. The prescribed four-second relief and the visual fault windows are preserved.

## Audio, collection and loading

The original Windows report counted five audio underrun warnings. The new Iravu editor baseline logged zero. Of 18 frames longer than 33 ms, one followed a collection within 50 ms. The first Osai editor walk logged seven warnings, three before the ritual. Four of 244 slow samples followed a recent collection. Neither run reported async loading at a slow sample. Their system VRAM peaks were 4,814 and 5,084 MiB.

**Final Windows walk** recorded zero audio buffer underrun warnings with three buffers. Peak machine VRAM use was 5,645 MiB. The earlier Windows stage and final packaged take also logged zero. The final editor director study logged zero warnings and the concurrent packaged screenshot study logged one. The Osai launchers request three 1,024-frame mixer buffers at 48 kHz in place of one. That increases nominal queued duration by about 43 ms and can increase latency. Three reusable spatial components limit concurrent foreground events. Sound assets are referenced by the map. Tests request AudioMixerNull. Device initialization and actual audibility still require checking on the intended speakers. Underrun messages are rate-limited warnings. Their count cannot establish an exact dropout count or duration.

## Capture overhead

The [2D recording](Phase2D-Evidence/Record.txt) logged 4.47 FPS during the ritual with synchronous PNG reads. Its unrecorded packaged benchmark was already separate. The [initial editor take](Phase2E-Evidence/Take.txt) uses a late-game fixture, renders the player camera, downsamples the captured viewport to 960 × 540 and records the Unreal mixer. The camera and interactions are automated. This pass overlapped packaging. The game averaged 35.09 FPS with a 4.71 FPS 1% low, median 5.67 ms, p95 80.99 ms, p99 142.38 ms, worst 642.27 ms and two underrun warnings. [Kitchen.mp4](Phase2E-Evidence/Kitchen.mp4) contains 698 source samples over 45.537 seconds of request time with 44.651 seconds of stereo. The last fraction of a second is trimmed to the shorter mix. Audio timing may drift. The 24 FPS output holds frames according to [timestamps](Phase2E-Evidence/Take-times.csv). Source sampling was about 15.3 Hz. This video documents the actions and sound only.

The final [Windows recording](Phase2E-Evidence/StandaloneKitchen.mp4) starts eight seconds before the chair. The player walks to the kitchen, observes the incident and comforts Selva. The captured game averaged **58.71 FPS** with 7.70 FPS 1% low, median 5.24 ms, p95 51.28 ms, p99 101.31 ms and worst 268.35 ms. Compare the unrecorded exploration window at 104.51 / 48.06 FPS. The narrower unrecorded chair-to-decision interval processed 3,804 updates in 36.34 game seconds. The windows differ in lead-in and duration. Large capture stalls are visible. Use the video to review the sequence. Use Walk for performance.

[Capture details](Phase2E-Evidence/StandaloneCapture.txt) and [frame requests](Phase2E-Evidence/StandaloneTake-times.csv) show 787 samples over 45.236 seconds, about 17.38 samples/s, maximum gap 268 ms. The 45-second 960 × 540 encode uses the same held-frame method with the 45.013-second stereo export. The last 0.22 seconds of request time exceed the mix. Both videos passed full decode.

The separate [editor still pass](Phase2E-Evidence/Test.txt) includes repositioned fixtures, synchronous screenshots and overlap with build and test activity. It averaged 84.81 FPS, 8.49 FPS 1% low, 697.70 ms worst, two audio warnings and 7,772 MiB peak total VRAM. Avoid concurrent captures for profiling. Check repeated warm and cold runs with a foreground window and a real output device before performance sign-off.
