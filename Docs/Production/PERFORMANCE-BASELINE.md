# Phase 2B | Comparison protocol

Base phase2a-opening, L_Home. Development editor game, 1920×1080 uncapped, RTX 4060 Laptop, 8 GiB. Another editor session was open. The measurement changes in HomeQA.cpp add ten fixed poses, slow-frame observations and distribution statistics without changing scene content. Test captures and Gallery run separately from Route. Use Tools/Phase2B/launch.ps1 Route -Baseline and Gallery -Baseline, then repeat without -Baseline. Archive the first set before rerunning. See the paired camera logs in Phase2B-Evidence.

The base route measured 3,206 intervals, 94.22 FPS, 9.941 ms median, 13.59 ms p95, 24.15 ms p99 and 143.53 ms maximum. The slowest ceil(1% of frames) averaged 45.07 ms or 22.19 FPS. Peak machine GPU allocation was 6,040 MiB. Entry, the kitchen round trip and bedroom threshold use movement. Other interactions use positioned traces. Do not infer continuous human movement or stable 60 FPS.

A similar stall to the previous 139.59 ms sample occurred in step 32 after seating. The GPU cycle counter reported 9.84 ms, last GC age 35.545 seconds and no active async loading. The counter can lag wall time and point samples can miss completed work. No conclusive attribution. Inspect slow-frame markers and the route logs before assigning blame to rendering, streaming, compilation or simulation.

## Visual audit before edits

The warm rooms, monsoon skyline, steel utensils, grilles and rotary-style domestic fittings are a usable base. No modern touchscreen was evident. Verify the charger and telephone era with a local reviewer. The floor is nearly uninterrupted, the blue dinner surface reads as a slab, the splashback diamonds stretch with the wall, and a cabinet repeats along the kitchen. The bedroom repeats the same beach print. The landing is black beside an overbright cool hall. The paper competes with tapes and the portrait repeats near-identical block faces. Rain is faint over light areas. Existing ordinary surface materials mostly use one texture with constant roughness and metallic. The main complexity concerns are repeated actors, movable lights, virtual shadows and emissive storm layers, not elaborate surface graphs.

## Measured comparison

One run per map, same 1080p output. The Marina route used Clean Retro throughout. Picture switching was tested in a separate run. Capture and packaging workloads were excluded. The final subtitle edit followed these measurements.

| Route | Frames | Average FPS | 1% low FPS | Median ms | P95 ms | P99 ms | Longest ms | Over 33.33 ms | Peak GPU MiB |
|---|---:|---:|---:|---:|---:|---:|---:|---:|---:|
| [Home](Phase2B-Evidence/Before-Route.txt) | 3206 | 94.22 | 22.19 | 9.941 | 13.59 | 24.15 | 143.53 | 15 | 6040 |
| [Marina](Phase2B-Evidence/Route.txt) | 3362 | 99.31 | 25.69 | 9.228 | 15.95 | 24.19 | 98.53 | 13 | 6216 |

Both runs clear the preferred average. P95 worsened by 2.36 ms, P99 barely changed and each run had visible stalls. A single pass cannot establish a speedup. One-second nvidia-smi sampling includes other processes and can miss peaks. The observed high left about 1.93 GiB of the 8 GiB outside the measured allocation. Recheck with full character and physics workloads before budgeting that space.

Eight slow frames occurred in step 22 around the bedroom wait and companion hint. Another 97.89 ms frame occurred during gathering. The 98.53 ms sample showed 9.09 ms on the GPU counter, 23.898 s since GC and loading=0. The route log showed shader setup and a loading flush at startup with no corresponding compiler burst or flush logged at the stall. The worst frame moved between beats. This weakens a single seating-event explanation. Thread waits, OS scheduling, presentation and uncached pipeline creation remain hypotheses. Repeat three warm passes with the other editor closed and trace CPU, GPU, frame, load and task channels in Insights across the two waits. Use the step markers for correlation. No stable 60 FPS claim.
