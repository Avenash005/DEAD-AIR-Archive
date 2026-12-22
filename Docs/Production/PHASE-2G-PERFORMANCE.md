# Windows Development | Frame pacing

**Average target met. Frame stability remains open.** The [full walk](Phase2G-Evidence/StandaloneWalk.txt) averaged 122.71 FPS. The 1% low was 42.31 FPS. The largest sampled frame was 120.31 ms. The new section alone averaged 105.30 FPS with a 37.31 FPS low.

## Method

Both unrecorded runs used the same L_Minsaram cook, Windows Development, 1920 × 1080 offscreen window, preset 0 (75% internal scale), VSync and cap off, seed 4071, mixer null output, three 1,024-frame buffers and the ordinary walking and interaction route. Hardware was the local i7-13650HX, RTX 4060 Laptop with 8 GiB VRAM and 32 GB system RAM. The editor was already open. Frame deltas come from the monotonic wall clock between QA updates, including early play. Startup here means an early gameplay spike, excluding process creation and loading before the first sample. Low 1% is 1,000 divided by mean milliseconds of the slowest ceil(N / 100) samples. Percentiles index the sorted array. The through-fuse comparison ends six seconds into restored power. That boundary frame is included in both subsets.

The incoming 2F report and performance sheet were absent. Saved/Phase2F/StandaloneWalk.log ended mid-investigation. The available 2F Test summary logged 80.38 FPS, 8.39 low, 9.67 median, 22.53 P95, 65.91 P99, 672.64 worst and seven underrun lines. That fixture includes still capture. I reran the original staged Main01.exe for [a matched baseline](Phase2G-Evidence/Baseline.txt). Compilation overlapped its later part. The new walk had no concurrent build or recording. Treat these as single samples and avoid attributing differences to a particular code change.

| Segment | Frames | FPS | 1% low | Median ms | P95 | P99 | Worst |
|---|---:|---:|---:|---:|---:|---:|---:|
| 2F rerun | 51,834 | 121.39 | 35.10 | 7.68 | 12.33 | 20.04 | 1,060.39 |
| 2G through fuse | 53,806 | 126.25 | 43.72 | 7.51 | 11.07 | 18.36 | 120.31 |
| 2G complete | 62,939 | 122.71 | 42.31 | 7.76 | 11.56 | 18.81 | 120.31 |
| 2G extension | 9,134 | 105.30 | 37.31 | 8.96 | 13.40 | 21.19 | 70.87 |
| Prediction | 656 | 97.89 | 35.23 | 9.17 | 17.48 | 26.98 | 32.70 |
| Door through turn | 4,061 | 100.15 | 34.72 | 9.18 | 15.35 | 22.96 | 59.12 |
| Throw and struggle | 739 | 119.94 | 77.28 | 8.30 | 11.03 | 12.30 | 14.67 |
| Ritual | 3,692 | 104.85 | 30.69 | 8.87 | 16.56 | 22.00 | 97.39 |
| First death | 1,956 | 129.90 | 48.31 | 7.10 | 12.25 | 18.81 | 25.05 |

## Where time went

| Beat | Game ms | Render ms | GPU ms | Peak GPU ms |
|---|---:|---:|---:|---:|
| CRT, 81 updates | 2.819 | 10.212 | 8.399 | 12.158 |
| Recognition | 3.001 | 9.551 | 7.962 | 10.532 |
| Bedroom hinge | 2.841 | 9.778 | 8.412 | 10.128 |
| Elevation and descent | 3.084 | 10.399 | 8.098 | 9.919 |
| Kitchen walk | 2.946 | 9.855 | 8.106 | 10.154 |
| Pickup | 2.829 | 9.135 | 7.738 | 8.965 |
| Displacement | 3.145 | 9.103 | 7.094 | 8.705 |
| Flickering struggle | 2.814 | 8.177 | 6.448 | 9.079 |
| Blackout | 2.777 | 7.020 | 4.275 | 8.559 |
| Lights return | 2.701 | 8.826 | 7.584 | 9.433 |

These counters overlap. Each row includes the whole view. The live prediction cost about 0.44 ms more mean GPU time than recognition in this sample. The images and camera differ. No isolated rendering cost was measured. Whole-system GPU memory peaked at 6,336 MiB sampled once a second. The cast counter averaged 90.86 microseconds of pose work per update and 7.89 for behaviour. It excludes the new early-return poses. The inclusive ritual work counter averaged 78.38 microseconds. The route sampled zero simulated flight bodies. The independent cast obstruction sweep runs only in Test. Walk verifies actual capsule traversal and the landing location. No isolated Chaos or joint timing is available.

## Contact and audio diagnostics

The separate [1080p fixed-step test](Phase2G-Evidence/StandaloneTest.txt) passed the early capsule check but recorded 137 later contact samples. The first contact, StaticMeshActor_635 at (444.52, 45.26), occurred in retreat before the storm. The incoming 2F Test logged 335 samples with the same first actor at (444.42, 45.33). The number of checks varies with frame rate. These are repeated swept-path samples, not counts of unique collisions. No permanent player blockage occurred. The custom Wake poses bypass this older diagnostic. The exact clearances for the kitchen route and cast remain a manual check.

The fixed-step test counted 162 tracked one-shot references and zero reporting foreground voices. Benchmark mode changes audio servicing. OneShots counts valid weak component references, including any that have not completed destruction, so it cannot establish simultaneous playback. Use the ordinary wall-clock walk for concurrency observations.

## Investigation

The old walk logged 54 frames over 33 ms, including a 111.28 ms opening spike and a late 1,060.39 ms search stall. The latter did not match the reported game, render or GPU counters. The new walk logged 36 such frames. Neither walk showed an async loading flag or a GC less than 50 ms before any such sample. On the new walk the worst frame paired with 120.17 ms render, 2.05 ms game and 9.39 ms GPU. The next two were 110.94 and 108.78 ms with elevated render counters. The raw log has 52 PSO miss lines. These counters suggest checking render waits and pipeline creation with a trace. They cannot establish the cause.

The 2F rerun logged three underruns. The new unrecorded walk logged zero with the same queue. Three foreground horror channels and five director one-shots were the recorded peaks in separate counters. A preliminary reduced-mode still run logged six underruns. The retained reduced-mode still run and the Study run each logged one. The recording and still tests synchronously read back frames, so their timings are separate. The final recording logged zero underruns across 1,870 viewport samples averaging 20.42 samples per second. Check the actual device and headphones in foreground play before changing buffer latency. See [audit](Phase2G-Evidence/Audit.txt) and [recording cadence](Phase2G-Evidence/StandaloneCapture.txt).
