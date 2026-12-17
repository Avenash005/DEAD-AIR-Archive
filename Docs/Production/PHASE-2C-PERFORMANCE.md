# Phase 2C | 1080p performance

All editor routes ran in game mode at 1920×1080 uncapped with the same movement legs, positioned interactions and dinner wait. Marina and Kootam use the Clean Retro default and its requested 75% scene scale. Capture and clearance sweeps are excluded. The original Phase 2B row comes from the retained checkpoint. The new Marina pass used the same route instrumentation as Kootam after system memory recovered. It completed 49 checks. Kootam averaged 13.27 FPS less than that repeat and 4.54 FPS more than the historical result. Different background resource use and single samples limit causal comparisons.

| Route | Frames | Average FPS | 1% low FPS | Median ms | P95 ms | P99 ms | Max ms | Peak GPU MiB |
|---|---:|---:|---:|---:|---:|---:|---:|---:|
| [2B original](Phase2B-Evidence/Route.txt) | 3362 | 99.31 | 25.69 | 9.228 | 15.95 | 24.19 | 98.53 | 6216 |
| [2B AC repeat](Phase2C-Evidence/Marina.txt) | 3954 | 117.12 | 47.29 | 8.168 | 11.55 | 17.23 | 82.25 | 4699 |
| [2C AC](Phase2C-Evidence/Route.txt) | 3518 | 103.85 | 37.42 | 9.030 | 13.34 | 22.58 | 42.07 | 2894 |
| [2C AC, cast hidden](Phase2C-Evidence/Bare.txt) | 3210 | 93.95 | 21.17 | 9.400 | 18.56 | 29.59 | 97.29 | 2895 |
| [2C power change](Phase2C-Evidence/Mixed.txt) | 2015 | 52.72 | 2.99 | 13.939 | 32.51 | 104.56 | 2278.14 | 3489 |
| [2B staged Windows](Phase2C-Evidence/Packaged.txt) | 3027 | 89.29 | 31.87 | 10.491 | 15.86 | 22.30 | 92.44 | unmeasured |
| [2C staged Windows](Phase2C-Evidence/CastPackaged.txt) | 2929 | 86.02 | 32.92 | 11.004 | 17.00 | 23.41 | 69.50 | unmeasured |

The 1% low is 1000 divided by the mean of the slowest ceil(1% of sampled intervals) in milliseconds. GPU allocation is the machine-wide peak sampled once per second by nvidia-smi. The active cast clears the average target on AC. The 1% low and P99 preclude any claim of stable 60 FPS. The battery-to-AC pass includes an outlier while moving through the kitchen. Timing alone cannot attribute it to the power switch.

## Cost and spikes

The longest staged 2C frame occurred in the kitchen round trip. It coincided with 70.27 ms on the RHI counter, 12.55 ms on the render counter and 7.44 ms on the GPU counter. This differs from the long render samples at dinner in editor game mode. Counters from asynchronous threads do not sum to frame time.

- C++ pose generation and submission including hands averaged 119.50 µs per update. State selection, authored movement and component positioning averaged 15.26 µs. These measure the instrumented regions on the game thread. They omit downstream renderer work and the existing opening logic. There were 14,660 NPC pose submissions over 3,665 updates.
- The average GPU cycle counter was 7.695 ms with characters versus 7.239 ms with meshes hidden and behaviour disabled. The 0.456 ms difference is a rough whole-frame estimate. The control retains loaded meshes and hidden source components. The control also had 20 frames over 33.33 ms versus three on the active route. Run-to-run differences dominate the FPS comparison. No isolated skinning pass was captured.
- [Profiling excerpts](Phase2C-Evidence/Profiling.txt) show that all three slow AC frames had a render thread counter over 30 ms. The worst was 42.07 ms at seating with render 40.73, RHI 24.78, game 13.35 and GPU 8.45 ms. These counters overlap and can lag. No active async loading was sampled. The last GC was 35.245 s earlier. No PSO wait notice coincided with this run. A single snapshot cannot exclude completed streaming work or isolate physics.
- During the separate recording, D3D12 explicitly logged waits for pipeline state creation of up to 3,200 ms. The first captured frame persisted for approximately 6.60 s. This explains a credible source of cold-start delay. The amount attributable to compilation versus other startup work remains unmeasured. Inspect PSO precaching, then trace render tasks and presentation around dinner with Insights before changing animation budgets.
- The first extra Marina attempt reported a 4 MiB allocation failure and insufficient paging file. A retry reported D3D12 E_OUTOFMEMORY. About 5 GiB of system commit capacity remained after exit. The later successful pass started after available commit capacity recovered above 12 GiB. We left unrelated processes and OS settings alone. This does not establish VRAM exhaustion.

To repeat with sufficient system memory, run Tools/Phase2C/launch.ps1 with Route, Bare, then Route -Baseline in separate processes. Archive the logs before repeating. Keep AC power, background applications, settings and output resolution constant. Compare at least three warm runs and record startup separately.
