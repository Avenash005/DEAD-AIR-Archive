# Windows Development | Frame timing

**The 60 FPS average target passed. Frame pacing remains uneven.** The [walk](Phase2H-Evidence/StandaloneWalk.txt) ran without gameplay capture. The full route reached a 48.76 FPS 1% low and a 238.60 ms worst frame. Even the final segment exceeded 16.67 ms on its worst frame.

## Measured results

| Segment | Samples | Average FPS | 1% low FPS | Median ms | P95 ms | P99 ms | Worst ms |
|---|---:|---:|---:|---:|---:|---:|---:|
| 2G published walk | 62,939 | 122.71 | 42.31 | 7.76 | 11.56 | 18.81 | 120.31 |
| [2G rerun](Phase2H-Evidence/IncomingWalk.txt) | 59,136 | 115.29 | 40.85 | 8.18 | 13.12 | 19.74 | 129.75 |
| 2H arrival through credits | 70,795 | 123.09 | 48.76 | 7.85 | 10.99 | 16.27 | 238.60 |
| Through fuse | 53,028 | 124.43 | 49.79 | 7.77 | 10.76 | 16.27 | 160.79 |
| Television prediction | 638 | 95.06 | 13.53 | 9.16 | 15.45 | 31.98 | 238.60 |
| Possession | 4,224 | 104.19 | 42.54 | 9.20 | 12.49 | 18.44 | 53.51 |
| Final blackout through credits | 8,358 | 136.24 | 62.12 | 7.05 | 10.13 | 13.71 | 21.88 |
| Street through departure | 2,542 | 133.72 | 62.17 | 7.20 | 10.29 | 14.72 | 21.88 |

Same Line cook, Windows Development on the Intel Core i7-13650HX and NVIDIA RTX 4060 Laptop GPU system, 1920 × 1080 offscreen, preset 0 at 75%, VSync and frame limit disabled. Seed 4071. Mixer null output, three 1,024-frame buffers. NightQA measures monotonic time between updates and sorts frame durations. The low is 1,000 divided by mean milliseconds for the slowest rounded-up 1% of samples. The segments overlap. Timing stops before world travel to the main menu. The [2G published run](PHASE-2G-PERFORMANCE.md) and the new baseline have different background loads. Compilation overlapped the rerun. No benchmark comparison establishes a repeatable improvement.

## Where the frames went

* The map loaded in 0.141 s. The first large gameplay hitch was 160.788 ms at frame 5. The wall interval exceeded the sampled thread timings. Process startup precedes the sample window.
* The worst spike occurred on entering the prediction, with 239.48 ms on the render thread, 5.30 ms on the game thread and 8.09 ms GPU. Multiple graphics pipeline cache misses occurred beside the first capture. A repeat with pipeline tracing would be needed to assign causality.
* 19 frames exceeded 33 ms. None had an active asynchronous load or a collection in the preceding 50 ms. The peak sampled system GPU allocation was 2,432 MiB of 8,188 MiB at one-second intervals. This includes other processes.
* Character pose work averaged 86.13 microseconds per reported update. The ritual controller averaged 82.98 microseconds. Three audio channels were active at peak in the director. The one-shot list peaked at five. No simultaneous rigid simulations were recorded in the sampled ritual flight set. The three final dishes use transforms.
* The earlier unrecorded rerun logged three starvation warnings. The 2H primary walk logged zero. The same buffer configuration was used for both. These results cannot establish real-device latency, output levels or a general fix.

| Scene | Mean game ms | Mean render ms | Mean GPU ms | Peak GPU ms |
|---|---:|---:|---:|---:|
| Lighter discovery | 2.93 | 8.73 | 4.74 | 6.22 |
| Plates | 2.51 | 7.52 | 4.86 | 6.37 |
| Opening and dynamic light | 2.72 | 7.94 | 5.07 | 6.72 |
| Figure by flame | 2.53 | 7.64 | 4.67 | 6.05 |
| Window flight | 2.20 | 6.78 | 5.49 | 7.10 |
| Rain and residents | 2.58 | 7.64 | 5.50 | 7.16 |
| Balcony watch | 2.49 | 7.43 | 5.17 | 6.41 |

These timings cover the entire scene at each beat. They do not isolate a mesh, light, voice or shader. Recording runs and fixed-step fixtures are excluded from these numbers.

## Recording overhead and audio review

The [full-story capture](Phase2H-Evidence/FullStoryCapture.txt) requested 8,008 viewport samples over 575.234 seconds. The 24 fps file holds frames from 13.92 samples per second. Its largest gap was 400 ms. The raw mixer track lasted 574.592 seconds. The encoder uses that track as the output duration, ending within credits. The 0.642 second difference between the clocks can affect synchronization. The later menu checks are in the [recorded walk log](Phase2H-Evidence/FullWalk.txt).

This second walk ran alongside separate dependency and recovery tests and some earlier-map tests. It averaged 50.20 gameplay FPS under capture with 8,009 intervals over 33 ms. Its six mixer starvation warnings occurred near long frames. The first four followed intervals of approximately 74, 80, 72 and 85 ms. The primary walk had no competing test or capture process. The observations justify keeping recording and performance tests separate. They do not identify a single audio fault. Physical sound hardware still needs listening tests.

The [stereo measurements](Phase2H-Evidence/Mixer.txt) use raw 16-bit samples before AAC encoding, aligned approximately to game time. The checks distinguish deliberate silent intervals from the nearby ignition, impact, breath and rain.
