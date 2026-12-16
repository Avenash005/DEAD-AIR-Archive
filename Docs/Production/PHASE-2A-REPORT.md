# DEAD AIR | Phase 2A | 17 December 2026

**PASS for the automated opening slice. Human acceptance pending.** A player can enter the apartment, help prepare dinner and sit down with three friends while the fourth sleeps. Production stops there. No ritual, supernatural event, objective checklist or subsequent chapter is active.

## Launch on Windows

1. Open D:\Main001 on branch `production/phase-2a`. Double-click [Play-Phase2A.cmd](../../Play-Phase2A.cmd). Alternatively run `powershell.exe -NoProfile -ExecutionPolicy Bypass -File .\Tools\Phase2A\launch.ps1 Play` from the project root. This targets /Game/Production/L_Home. The default editor startup map was left alone.
2. Press Enter and walk forward. WASD moves, mouse looks, E interacts and F wraps the bandage when prompted. Esc opens settings. Use arrows and Enter to save and return. English translations are optional. Tanglish text stands in for voices.
3. F5 saves, F9 restores, R starts over. Enter the game before using F9. Actions also autosave. Production uses Home_Evening_v1, QA uses Home_QA_v1. The existing Monsoon_Preferences slot carries control and audio preferences across the two maps.
4. At dinner the player is seated and can look around. R replays the slice. Alt+F4 closes the window.

The launcher uses UE 5.9 editor binaries in game mode. On another workstation install the project prerequisites, fetch LFS objects and set DEADAIR_UE_ROOT to the engine installation if detection fails. A missing or outdated module triggers a two-job Development Editor build. A running editor held the standard DLL open here, so the tested module is UnrealEditor-Main01-0203.dll, selected through UnrealEditor.modules. Use a new game session. An already open editor may retain old code.

## Route for a second playthrough

Check the forecast with Selva, the five-person portrait, newspaper and television. Speak to Meena in the kitchen. Rinse the bowl of vegetables and chop at the board. After the accidental cut, enter the unlocked bedroom and take a bandage beside the lamp. Wrap it and watch Arun go to bed. Bring the coiled charger beside the paper to Ravi by the television. It can also be delivered earlier. Collect the stacked plates at the kitchen window and serve on the blue mat after Arun settles.

## Implementation and recovery

- Base tag `phase2a-start` identifies 231f63208ab8ded4c50bdfb679cf943bc0a22bcb. The playable checkpoint is `9afdc0e1f7d0f2155168d15c214b4529bca45957`. The final report checkpoint is tagged `phase2a-opening`. Git LFS integrity passed. No tracked differences in Phase1B, Phase1C, Phase1C1 or Config against the base. Unrelated untracked root scripts remain outside this work.
- MCP was initially offline. The bounded local handshake on 8765 matched PID 25624, Main001, UE 5.9.0-61469031 and L_Monsoon. The temporary editor exited. The original project and port 8000 were left alone.
- Added Home.h, Home.cpp, HomeStage.cpp and HomeQA.cpp under Source/Main01. UHomeOpening separates hidden preparation and inventory facts, dialogue, contextual focus, stage presentation and development-only tests. UHomeSave restores story facts, pose, position and view. Updated Broadcast.h/.cpp, Monsoon.cpp and SignalHUD.cpp to select the Home path, bypass prototype reality changes and adapt menus and prompts. Reused movement, settings, spatial storm layers, audio gain, circuits, door sweep and camera.
- Content/Production contains 32 packages including the derived map, 17 meshes, palette, weather edition and three new sounds. The final authoring log counts 16 generated meshes in that pass. The existing Karthik proxy is unused in first person. The visible hand uses its sleeve colour. Tools/Phase2A contains Blender and surface generators, audio synthesis, map authoring, launcher and evidence export. Added Play-Phase2A.cmd, LFS rules, ten design and provenance records, and Evidence. See [asset rights](ASSET-LICENSES.md) and [AI ledger](AI-CONTRIBUTION-LEDGER.md).
- Initial test failures exposed first-aid placement and a short entry test interval. The rerun used supported placement and a longer walk. A second staging pass adjusted sleeping arms, plate spacing, the seated viewpoint and household sounds.

## Verification

| Evidence | Outcome |
|---|---|
| [Map](Evidence/Author.txt) | 197 game packages visited from the map. Zero missing hard game or engine references encountered. Engine package internals and soft references were outside the walk. |
| [Opening](Evidence/Test.txt) | 42 passed. Entry, prompts, forecast, optional interactions, TV input, repeated help, early plate refusal, kitchen actions, bedroom walk, F input, bandage reload, idle guidance, charger, plates and seating. Gain, ambience and subtitle controls exercised. |
| [Restore](Evidence/Resume.txt) | Three passed. Fresh process loaded dinner, restart cleared the session, restore recovered it. Also repeated with the final launcher. |
| [Route](Evidence/Route.txt) | 49 passed including eight continuous character-movement segments from living room through the hall to the kitchen and back. Entry and bedroom use injected movement. Most individual subjects use scripted positions and a real focus test with direct interaction dispatch. |
| [Prototype](Evidence/Prototype.txt) | Monsoon still reached stage five with zero errors. Shared mouse code produced 48° on both axes at measured 29.99, 60.01 and 90.01 FPS. |
| [Recording](Evidence/Record.txt) | 34 passed. Engine result files for authoring, gameplay, restore, route and recording reported ok and zero logged errors. Warnings remain, including the deprecated local cache. |

At uncapped 1920×1080 the route sampled 2,963 frames at **86.83 FPS average**. Frame times reached 19.14 ms at p95, 33.31 ms at p99 and 139.59 ms maximum. Machine-wide GPU memory peaked at 6,119 of 8,188 MiB with another editor open. These measurements include scripted camera relocations. Consistent 60 FPS remains unverified.

[38.9-second gameplay recording](Evidence/Home.mp4) uses 541 timestamped frames resampled to 24 FPS and actual Unreal stereo output. FFmpeg measured −32.2 dB mean and −12.6 dB peak. This accelerated QA tour cuts between locations. It does not establish playtime or listening quality. Thirteen [screenshots](Evidence/) include [entry](Evidence/01-entry.jpg), [weather](Evidence/03-weather.jpg), [photo](Evidence/04-photo.jpg), [kitchen](Evidence/06-kitchen.jpg), [bedroom](Evidence/09-sleep.jpg) and [dinner](Evidence/13-dinner.jpg). The raw temporary frames were removed after export.

UAT BuildCookRun help returned success and UnrealBuildTool generated the Win64 Development Game makefile and ran header processing with -SkipBuild. Standalone compilation, cooking, staged map selection, packaging and launch are unverified. No submission or public upload took place. No official organizer brief was found in local project documentation.

Free disk went from 28.41 to about 28.00 GiB after cleanup. Content is 2.68 MiB and evidence about 14.55 MiB. Drive-wide changes include caches and other applications. Additional cost ₹0.

## Limits and handoff

The cast uses nonblocking rigid poses, sliding waypoint movement, simple turns and a pose swap at the bed. Bodies and furniture can intersect. Dinner uses a brief fade and seated viewpoint change. The portrait is a stylized relief, the TV uses a still local programme image, cooking and the cut use object changes, sounds and text, and the hand is a camera-relative proxy. No recorded dialogue, final rigs or facial animation. English can be hidden while the primary text remains. No full manual playthrough, subjective mix approval, exhaustive action permutations or packaged test.

Human review should cover unaided discovery of the kitchen, charger and plates, language and period accuracy, collision, character staging, bandage visibility at extreme FOVs, volume balance, comfort and the dinner transition. After review the recommended next step is Phase 2B visual identity and environmental refinement. It has not started.
