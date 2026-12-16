# Phase 1C | Dead Air

**Ready for human playtesting.** Run [Play-Phase1C.cmd](../Play-Phase1C.cmd) from the project root. It starts the installed Unreal 5.9 runtime in a 1920 × 1080 window on `/Game/Phase1C/L_DeadAir`. It builds the editor module if the DLL is absent. The first objective appears in the upper left.

[Gameplay clip](Phase1C-Evidence/DeadAir.mp4) · [Arrival](Phase1C-Evidence/01-arrival.png) · [Table before tuning](Phase1C-Evidence/01b-absent.png) · [CRT feed](Phase1C-Evidence/02-feed.png) · [Inspection](Phase1C-Evidence/03-inspect.png) · [Changed kitchen](Phase1C-Evidence/04-kitchen.png) · [Panel](Phase1C-Evidence/05-panel.png) · [Bedroom door](Phase1C-Evidence/06-door.png) · [Ending](Phase1C-Evidence/07-complete.png)

![The CRT showing an alternate apartment](Phase1C-Evidence/02-feed.png)

## Playtest

Move with WASD and aim with the mouse. E interacts or puts an object back. Q cycles channels while aiming at the powered CRT, or cancels a panel or inspection. A and D rotate an inspected object. Use the top-row digits and Backspace at the panel. F5 saves, F9 restores, and R restarts. Checkpoints preserve puzzle progress, channel, circuits, door intent and reality states. Restoring starts the player at the safe entrance. Automation uses a separate save slot.

The five-step puzzle links the broadcast, two recoverable clues, a date puzzle, a bedroom relay and a final phone call. The ending displays **Transmission complete**. The design target is about three minutes. A human first-play time, physical input feel and audible spatial balance remain to be evaluated. The automated walkthrough repositions the player between test locations.

## Implementation and limits

- [Gameplay module](../Source/Main01/Broadcast.cpp) uses a first-person character and camera, a [contextual HUD](../Source/Main01/SignalHUD.cpp), 25 map bindings, per-object reach, line-of-sight checks, four switch circuits, pickup previews and a hinged bedroom door. The door pauses its sweep near the player. The front door gives locked-exit feedback.
- [Observation component](../Source/Main01/Reality.cpp) checks the actual view frustum against expanded bounds, including hidden props. A transition requires the whole box to be outside the frustum or behind a single recognized opaque masonry panel. Grilles, partial views and ambiguous obstructions conservatively delay changes. The default rules use 0.30 s unseen, 0.65 s cooldown, a 16 m change radius and player bounds clearance. A deterministic channel selection coordinates the cooker, backsplash and kitchen lighting in the same level.
- The CRT uses two authored images from Phase 1B and the original static material. There is no continuous secondary camera or scene-capture render pass. The view timings below include normal material shading. They do not isolate the cost of a texture sample.
- [Seven original mono sounds](../Tools/Phase1C/audio.py) cover rain, static, a switch, hinge, directional cue, error and telephone. The runtime uses spatial attenuation and event playback. Tests verified the active spatial static component and its stop on retuning. The 9.58 s silent clip uses 115 actual game frames encoded at 12 FPS, with scripted camera movement and retimed playback.
- The project now includes a C++ runtime module. The [authoring script](../Tools/Phase1C/author.py) duplicated the Phase 1B map and set a map-specific game mode. Git comparison found no changes to the 416 pre-existing tracked paths checked under Content, Config, the Phase 1B tooling and its evidence. The starting tag is `phase1c-start` at `5130c04`. The local implementation checkpoint is `b09fc1a3e566fbc321f5a27bdbf9258880e40547`. Additional cost was ₹0.

## Verification

The final [walkthrough](Phase1C-Evidence/Test.txt) and [fresh-process restoration test](Phase1C-Evidence/Resume.txt) finished with zero reported failures. They contain 63 and 3 distinct passing assertion messages respectively. Some checks repeat across frames. Tests covered reach, blocked interaction, occlusion, partial field of view, cooldown, collision state, out-of-order actions, incorrect code and retry, all switch groups, door movement, the hall event, completion, restart and restore. Controller-level W and E input exercised movement and TV power. Other actions used the gameplay handlers and traced targets. This coverage does not rule out every softlock.

The first parallel build exhausted Windows commit space. A single-worker build succeeded after correcting compile errors. The initial duplicate required an explicit save before reopening. A sight test failed when nearby clutter intercepted rays to a fully hidden radio. Testing the eight corners against the same solid wall corrected that failure. The initial standalone launch attempted occupied port 8000. The launcher now specifies 8765.

## Performance

Uncapped offscreen Unreal `-game` runs used a verified 1920 × 1080 viewport with VSync disabled. Each fixed view sampled 240 frames outside screenshot readback. Another editor for the original project was open. It was left running. Machine-wide GPU memory peaked at **4,822 of 8,188 MiB** across 45 samples. The other editor and desktop contribute to that total. [Frame measurements](Phase1C-Evidence/timing.json) · [GPU samples](Phase1C-Evidence/gpu.csv)

| View | FPS | Mean frame | P95 | P99 | Median GPU | Mean director tick |
| --- | ---: | ---: | ---: | ---: | ---: | ---: |
| Entrance | 110.43 | 9.06 ms | 10.43 ms | 10.68 ms | 8.24 ms | 17.60 µs |
| CRT | 103.93 | 9.62 ms | 11.46 ms | 13.25 ms | 8.62 ms | 40.66 µs |
| Blue kitchen | 117.74 | 8.49 ms | 9.85 ms | 10.27 ms | 7.55 ms | 41.76 µs |

Director tick time covers interaction checks, visibility and state logic. Character movement, HUD drawing, audio mixing and GPU rendering are separate. The three measured windows stayed below 16.67 ms at P99. Full-route 60 FPS stability and packaged-game performance remain unverified. D retained over 30 GiB free during validation.

## Reproduction

Use the installed UE 5.9 Windows toolchain. From the project root run the following after source changes. The Test and Resume commands use the saved map. Reauthoring is optional and replaces generated Phase 1C media and bindings. For that operation run `python Tools/Phase1C/audio.py` followed by the launcher in Author mode.

```powershell
& 'D:\Unreal Engine Properties\UE_5.9\Engine\Build\BatchFiles\Build.bat' Main01Editor Win64 Development -Project=D:\Main001\Main01.uproject -WaitMutex -NoHotReloadFromIDE -MaxParallelActions=1 -NoXGE
powershell.exe -NoProfile -ExecutionPolicy Bypass -File Tools/Phase1C/launch.ps1 -Mode Test
powershell.exe -NoProfile -ExecutionPolicy Bypass -File Tools/Phase1C/launch.ps1 -Mode Resume
python Tools/Phase1C/evidence.py
```

The [test driver](../Source/Main01/Walkthrough.cpp) also supports Record mode. It writes sequential PNG frames to `Saved/Phase1C/Shots`. The only remaining intervention is the director's playtest.
