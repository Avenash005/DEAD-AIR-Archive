# Phase 4A | Windows Development frame timing

**The measured story exceeded the 60 FPS average target. Frame pacing still needs work.** Distorted PSX averaged 132.31 FPS over 76,100 intervals. The 1% low fell from 48.76 to 47.07 FPS and P99 rose from 16.27 to 17.62 ms. The worst interval was shorter than in the earlier run.

## Story comparison

| Run or segment | Frames | Average FPS | 1% low FPS | Median ms | P95 ms | P99 ms | Worst ms |
|---|---:|---:|---:|---:|---:|---:|---:|
| [2H Clean Retro](PHASE-2H-PERFORMANCE.md) | 70,795 | 123.09 | 48.76 | 7.85 | 10.99 | 16.27 | 238.60 |
| [4A Distorted PSX](Phase4A-Evidence/After-Walk.txt) | 76,100 | 132.31 | 47.07 | 7.08 | 11.16 | 17.62 | 143.67 |
| 4A ritual | 4,225 | 119.98 | 39.94 | 7.79 | 12.65 | 20.35 | 48.99 |
| 4A telephone | 7,690 | 141.18 | 57.29 | 6.69 | 10.14 | 13.47 | 44.32 |
| 4A investigation | 14,157 | 135.18 | 47.18 | 6.90 | 11.02 | 18.17 | 46.94 |
| 4A prediction | 783 | 116.76 | 56.72 | 8.22 | 12.09 | 14.94 | 25.65 |
| 4A possession | 4,569 | 112.73 | 47.20 | 8.38 | 13.08 | 18.91 | 25.96 |
| 4A attack | 762 | 123.78 | 37.91 | 7.60 | 11.71 | 23.16 | 34.74 |
| 4A ending | 8,849 | 144.26 | 62.95 | 6.64 | 9.80 | 12.90 | 23.46 |
| 4A exterior | 2,938 | 154.59 | 85.24 | 6.29 | 8.75 | 10.57 | 16.87 |

Both walks use the same route, seed 4071, 1920 × 1080 offscreen presentation, no VSync or frame cap, null mixer output and three audio buffers. The 1% low uses the mean duration of the slowest rounded-up 1% of intervals. Segments overlap and timing excludes return travel to the menu. The 2H ending and exterior averaged 136.24 and 133.72 FPS. That build requested 75% resolution and FXAA. Distorted PSX requests 50% with no AA and a 360-line sampling grid. These results compare the two defaults. The cook, background workload and internal resolution differ. The per-effect comparisons below hold the view and preset constant.

The 4A walk used SHA-256 `34CE6D7506627DA4F6A728B28F073A9A4AC108ADBB8BC4E0070D97FFDA78EEFC`. This precedes the small lighter offset and clue focus change for the drawer and socket, plus the additional Development fixtures. No capture or other game suite ran concurrently. Unreal Editor was open and project inspection was active. Frame times are single-run observations.

## Frame pacing and memory

The test machine has an i7-13650HX, RTX 4060 Laptop GPU and 32 GB RAM. [System GPU memory](Phase4A-Evidence/Walk-GPU.csv) reached 4,612 of 8,188 MiB across 578 polls at roughly one-second intervals. Phase 2H recorded 2,432 MiB. Other processes contribute to both totals. Per-process peak allocation is unknown.

[Closed timing windows](Phase4A-Evidence/Hitches.txt) cover 75,471 frames. Weighted means were 2.661 ms on the game thread, 7.571 ms on the render thread and 4.332 ms on the GPU. These overlap. The final unclosed window is excluded from those thread averages. The whole-route interval statistics above include it.

* The first map load took 0.173 s. Sixteen gameplay intervals exceeded 33 ms. One exceeded 100 ms at frame 6. The 143.673 ms wall interval coincided with samples of 2.55 ms game, 8.99 ms render and 6.10 ms GPU. No async load was active. The last collection was 609 ms earlier. The font load took 0.555 ms. Graphics pipeline misses occurred around startup. None of these measurements isolates the stall. An Unreal Insights trace with task waits and pipeline creation would help attribute it.
* The earlier prediction spike of 238.60 ms did not recur. Prediction peaked at 25.65 ms in this walk. No audio underruns were logged. Repeated cold starts and human listening remain necessary.

## Matched effect comparisons

Final staged executable `1328DD90924F927D025E97D7484EDF3D580ADC5704F933FF9DEBCAC302983A4F`. Each test ran forward and then in reverse order. Each pass discards the first 60 updates and measures the next 180. The [means](Phase4A-Evidence/Means.csv) include game and render threads. Raw samples cover the [living room](Phase4A-Evidence/Costs-samples.csv), [lighter](Phase4A-Evidence/LightCosts302-samples.csv) and [entrance](Phase4A-Evidence/LightCosts206-samples.csv).

The living-room test fixes the camera at (93, 243, 165), pitch −9°, yaw −17°, with the default picture, 360 lines and a forced 0.9 envelope. This stress setting occurs only in Costs. The same view in ordinary play has no supernatural motion. Each row changes one input relative to full. Setting a gain to zero can leave shader arithmetic in place.

| Living-room variant | Wall ms | GPU ms |
|---|---:|---:|
| Full | 7.395 | 5.586 |
| Picture blend weight zero | 7.728 | 5.599 |
| Jitter zero | 8.486 | 5.637 |
| Masonry drift zero | 7.026 | 5.560 |
| Interference zero | 8.275 | 5.686 |
| Screen warp zero | 7.824 | 5.579 |
| Fringe zero | 7.168 | 5.587 |
| Dither zero | 7.715 | 5.581 |
| Baseline wear | 7.407 | 5.580 |
| Living glass hidden | 7.937 | 5.639 |

Whole-frame GPU time varied enough to obscure the camera pass. The full version averaged 0.013 ms less total GPU time than the zero-weight run. A separate [Unreal GPU profile](Phase4A-Evidence/PostProcessing.csv) measured the exclusive GPU/Postprocessing counter at **0.273 ms full and 0.237 ms with zero blend weight**. The observed difference was 0.035 ms before rounding. Forward and reverse full means were 0.273 and 0.272 ms, compared with 0.239 and 0.236 ms at zero weight.

This separate profile captured 4,700 frames. It uses indices 80 through 129 within each 240-update pass, giving 100 samples per case across both orders. This avoids startup and pass boundaries and keeps the truncated last pass comparable. Case numbers match [Means.csv](Phase4A-Evidence/Means.csv). The counter covers exclusive busy and wait time in Unreal's post-processing group. It cannot isolate a single shader instruction. Separate shader permutations and the possessed mesh alone remain unmeasured.

The fixed-step [screenshot run](Phase4A-Evidence/ScreenshotIntervals.csv) had 17 intervals above 100 ms. Each followed a screenshot request in the preceding twelve log lines. The largest was 214.567 ms after Lighter. No asynchronous loading was active in those samples. Readback is a likely contributor. The separate director study also logged [two 100 ms pipeline creation waits](Phase4A-Evidence/PipelineWaits.txt) at startup. The unrecorded walk did not log those waits.

| Restored view | Full GPU ms | Shadows off GPU ms | Light off GPU ms | Full minus off |
|---|---:|---:|---:|---:|
| Hallway, lighter | 3.946 | 3.507 | 3.496 | +0.450 ms |
| Threshold, landing light | 3.691 | 3.386 | 3.351 | +0.340 ms |

LightCosts loads private copies of actual saves, holds the actor and camera pose after 0.75 s and toggles only the selected lamp and its shadows. The emissive mesh remains. Most of the observed difference comes from shadowing. Both lights retain shadows during gameplay. Recording, fixed-step images and concurrent regression runs are excluded from these figures.
