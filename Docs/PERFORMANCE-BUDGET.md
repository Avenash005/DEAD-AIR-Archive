# Performance and release budget

**Provisional targets, no benchmark yet.** Development hardware is an RTX 4060 Laptop GPU with 8,188 MiB total VRAM, an i7-13650HX and 31.63 GiB usable memory. Roughly half the VRAM was free with the editor open. The NullRHI lab returned zero GPU and thread timings. A 16.67 ms headless frame interval does not demonstrate 60 fps.

A later [rendered lab read](Phase0-Evidence/render-reads.json) recorded one PIE frame at 50.00 ms, GPU 15.16 ms, game thread 9.09 ms and render thread 7.71 ms. A separate [movement probe](Phase0-Evidence/play.json) logged eight frame samples. Offscreen DX12, a 619×370 viewport and t.MaxFPS 20 make these smoke tests only. They establish that the measurement path works.

## Measurable targets

| Measure | Proposed gate | Response when exceeded |
|---|---|---|
| Windows 1080p, plugged in | 60 fps target, 16.67 ms nominal. Uncapped warm p95 frame ≤16.7 ms and p99 ≤25 ms across three 90 s runs | Identify game, render or GPU bottleneck before reducing quality |
| Fallback | Stable 30 fps, p95 ≤33.3 ms at medium with identical readable cues | Reduce costly effects and internal resolution, protect interaction feedback |
| GPU and CPU | GPU p95 ≤14 ms, game thread ≤8 ms, render thread ≤9 ms. Parallel budgets overlap | Inspect shadow, translucency, lighting and Blueprint traces separately |
| Hitches | No recurring >50 ms frame during control. Track first-load stalls separately | Warm assets, investigate shader pipeline and blocking loads |
| VRAM | Aim ≤6 GiB dedicated usage in standalone with light system load. No persistent texture pool overrun | Close unused tools through owner, reduce texture sizes, shadows and render targets |
| RAM | Game working set ≤6 GiB, total development working use ≤25 GiB | Avoid simultaneous inference and editor sessions. Check memory growth on ten resets |
| Content | Typical props 512–1024 px. Focal assets up to 2048. Start with ≤2 material slots per repeat prop | Atlas compatible surfaces, reuse instances and tune mip streaming |
| Geometry | Starting guide per prop 0.5–5k triangles, focal 10–40k. Review if view exceeds 1.5M visible triangles or 1,500 draw calls | Use measured cost for Nanite, LODs, instancing and occlusion decisions |
| Lighting | Start with one dominant source and at most two overlapping shadowed local lights near player | Limit radii, cut shadow casting on accents, reduce fog and transparent layers |
| Build | Aim ≤2 GiB compressed, first control ≤15 s on target storage, retry ≤3 s | Cut unused maps and references, measure cold and warm loads |
| Disk | Check free space before every cook. Reserve expected stage, archive and cache growth plus 10 GiB safety margin per affected drive | If estimate unavailable, budget 20 GiB work area plus margin. Use a fresh approved output path and avoid downloads |

These are project planning targets. Actual judging hardware, submission size cap and required resolution remain unknown. Measured free space was roughly C 19, D 35, E 41 GiB. C has limited room for shader scratch or global caches. Do not move or clear existing caches without director consent.

## Measurement protocol

1. Record build hash, map and seed, machine, driver, AC power, thermal state, RHI, resolution, screen percentage, upscaler, quality, VSync and frame cap. Use a packaged Development run for diagnosis. Confirm the final Shipping experience separately.
2. Start cold once. Time launch to control. Let texture and shader activity settle for 30 seconds. Run the same route three times with fixed camera turns, worst-light overlap, interaction, FX burst, UI transition, save and reset. Record each run separately. Include a ten-minute soak on a release candidate.
3. Capture [stat unit and GPU commands](https://dev.epicgames.com/documentation/unreal-engine/stat-commands-in-unreal-engine), streaming data, CSV and [Unreal Insights](https://dev.epicgames.com/documentation/unreal-engine/unreal-insights-in-unreal-engine) CPU traces as appropriate. Match traces to timestamped screenshots. Record worst run, p50/p95/p99 in milliseconds, frames above 50 ms, memory peaks and any loading errors. Averages cannot certify the gate.
4. If GPU-bound, compare one change at a time, starting with local shadow overlap, reflections, fog, translucency and internal resolution. The template enables Lumen, virtual shadows, ray tracing and Substrate. Check the active paths before assuming cost. Static lighting is disabled, so a baked fallback needs a separate project test. If CPU-bound, reduce per-frame Blueprint work, actor count and collision frequency.
5. Reject changes that erase essential cues, produce visible streaming failures or regress worst-case timing. Keep a dated baseline and new sample after each accepted change.

## Platform and ship gates

Windows is the first proposed target. Launch the archived executable outside the editor with no AI service, network dependency or local developer paths. Verify start, controls, audio, pause, saves after relaunch, completion, replay and clean exit. Repeat on a clean second machine if available. Verify distribution prerequisites, no editor-only modules, correct default map, license bundle and matching checksum.

Linux remains conditional on a compatible toolchain, Vulkan, packaging and runtime tests. macOS requires an appropriate Mac and developer toolchain, Metal validation, distribution/signing review and actual launch. No portability promise. Drop optional ports first if they endanger a dependable Windows delivery.
