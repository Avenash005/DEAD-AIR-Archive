# Phase 0 • Unreal lab results

16 December 2026 · Windows · Engine 5.9.0, changelist 61469031

**Use the lab for automation trials.** The original editor failed to start its MCP listener. A separate copy proved the installed integration can create gameplay assets and run a one-player smoke test. The tests have no bearing on a packaged build. The most useful next milestone is a Win64 build that boots the default map.

**Cache incident.** At 19:41 IST the first copy's default launch requested shutdown of the existing Zen process on port 8558. Its replacement could not use the per-user data directory under the workspace restrictions. The interactive editor remained open. The cache folder still exists. At 20:06 the port was still offline. The normal editor can try to recover on a subsequent cache request. If the cache remains unavailable, save outstanding work and reopen the original project normally. Verify a fresh healthy ZenLocal line in its startup log. No lab rerun requires Zen.

**Latest results.** This report includes the later rendered run and clean replay. A separate audit in Docs was written during the same session and may show earlier results. Both test editors have exited. The original editor was left open.

## What was inspected

| Item | Local evidence |
|---|---|
| Project identity | The writable folder D:\Main001 started empty. D:\Main01\Main01.uproject matches the interactive process startup time, current log and first-person map. Other projects found include port and The_Local. Only Main01 was audited. |
| Project shape | Blueprint project with no Source, Modules or local Plugins. Config has five INIs. Content includes a World Partition INI, 237 uassets and one umap. Keep the external actor and object directories. Saved, Intermediate and DerivedDataCache are generated. No project AGENTS.md or authored Markdown at discovery. Global Codex AGENTS.md was empty. |
| Gameplay | Both startup maps use /Game/FirstPerson/Lvl_FirstPerson. BP_FirstPersonGameMode, Enhanced Input classes, two mapping contexts and four input actions. Existing PlayerStart works for one PIE player. No main navigation data was reported. |
| Rendering | Desktop maximum, DX12 and SM6, Lumen, virtual shadows, mesh distance fields, hardware ray tracing option and Substrate configured. Static lighting disabled. Repeated DX12 and exposure settings left intact. |
| Engine | D:\Unreal Engine Properties\UE_5.9\Engine. Build.version, executable version, original log and MCP initialization agree. |
| OS and CPU | Windows 11 26H2 build 26300.10251. i7-13650HX, 14 cores, 20 logical processors. Windows memory API returned 31.63 GiB usable, consistent with 32 GB installed. CIM queries were denied. |
| Graphics | NVIDIA GeForce RTX 4060 Laptop GPU, 8,188 MiB total, 3,998 MiB free at initial sample, driver 621.14, compute 8.9. D3D12 chose NVIDIA adapter 0 with feature level 12_2 and SM 6.7. Intel UHD also present. |
| Storage | Initial available space in GiB was C 18.56, D 34.39, E 41.05. Recheck before cooking or installing anything. |
| Python | C:\Python314\python.exe 3.14.0 is the shell default. Per-user Python 3.10.11, 3.12.10 and 3.13.5 also run. The editor loads 3.13.17 from Engine\Binaries\ThirdParty\Python3\3.13\Win64. Node 22.18.0. uv executable found but launch denied. |
| Art | E:\3D_Properties\blender\blender.exe 5.3.0 ran with factory settings in background. [Fixtures](fixtures.py) generated two FBX files, a PNG and WAV. |
| Build | VS Build Tools 2022 17.14.37906.3 complete. [Compiler check](compiler.cmd) built, linked and ran a C++20 x64 console program with cl 19.44.35230 and linker 14.44.35230. VS Community 2026 registration is incomplete. Turnkey reported valid Win64 SDK 10.0.26100.0. RunUAT, UBT, UnrealInsights and Win64 UnrealGame binaries exist. |
| Version control | Git 2.50.1.windows.1, LFS 3.7.0. Neither folder was a Git repository on discovery. No remote, commit, install or global settings change made here. |
| Agent tools | Codex configuration lists node_repl, openaiDeveloperDocs and unreal. No native Unreal or Blender tools exposed in this session. Shell, file patches, image inspection, GitHub and agent interfaces were available. General skills include plugin management, image generation, video, computer use, document production and skill authoring. [85 Unreal skill entries](evidence/skills.json) include editor authoring, headless runs, PCG, Niagara and Sequencer. |

## Connection diagnosis

1. Codex points to http://127.0.0.1:8765/mcp. The original POST failed with WinError 10061. The original Main01 log reports a bind failure on 127.0.0.1 port 8000. A separate Manager process held that port. It was left alone.
2. The installed ModelContextProtocolSettings.cpp supports -ModelContextProtocolStartServer and -ModelContextProtocolPort=8765. The lab uses those flags, a private file cache and a local user directory. The first launch with default Zen storage exited 3 because no writable cache was available.
3. [Handshake](evidence/meta.json) negotiated 2025-06-18 with unreal-mcp 5.9.0-61469031. Direct loopback HTTP worked. The four entry points are list_toolsets, describe_toolsets, describe_tools and call_tool. Pass toolset_name and tool_name separately. The fully qualified name alone failed dispatch.
4. [Catalog](evidence/catalog.json) has 120 toolsets, 2,357 tools, 970 read, 1,297 write and 90 execute declarations. Each entry gives access mode and parameter names. Discovery alone proves no edit. Existing approval settings were left intact. No editor is kept running by this audit.
5. To use the same port in the interactive editor on a future launch, use the two flags above with the intended project and ensure the lab is closed. Confirm the project path before editing. This does not establish that the current Codex process can dynamically register a native connector.

The optional [Open-Main01.cmd](Open-Main01.cmd) launches **the original project** with those flags. Use it from the desktop after saving and closing the open editor. It checks for an existing interactive Unreal process and an occupied port first. The already-open guard was tested. The actual interactive launch and Zen recovery have not been tested. The automation scripts target only the lab.

## Assets and risks

- [Plugin inventory](evidence/plugins.json) lists the same 317 distinct startup mounts in the original and headless lab. The descriptor explicitly enables ModelingToolsEditorMode for Editor, GameplayStateTree, ControlRig and FullBodyIK. Mounted tools include ModelContextProtocol, PythonScriptPlugin, EditorScriptingUtilities, EnhancedInput, PCG, Interchange and Niagara.
- The [asset registry](evidence/assets.json) lists 238 packages including 97 animation sequences, 13 static meshes, two skeletal meshes, eight regular Blueprints, two Animation Blueprints, two widgets, five materials, 11 instances, 15 textures and one Niagara system. References include Engine, Script, Niagara, ACLPlugin and ControlRig.
- [Seven unresolved paths](evidence/references.json) were checked by hard/soft and game/editor flags. **BP_WobbleTarget has a hard game reference to /Game/DemoTemplate/_Core/MI_Intro_Colorway.** Check that Blueprint before reuse or a full-content cook. The other six targets are soft editor references to SKM_Quinn, SKM_Manny and four editable sequences. None of the referrers were reached by following recorded dependencies from the startup map and default mode. World Partition packages, dynamic loads and cook rules can include additional assets. No repair was applied.
- The lab excludes generated directories from the source, removes an Android file-server token and disables that service in the copy. The [SHA-256 manifest](evidence/baseline.json) tracks 245 authored files. It can detect changes but cannot restore files. Keep the original and lab separate. Do not commit raw credentials, generated folders or crash logs.

## Capability matrix

The request stopped midway through its status list. These labels are provisional. **VERIFIED WORKING** applies only to the operation shown. **PARTIALLY SUPPORTED** records a narrower result where a key part remains unverified. **AVAILABLE BUT UNTESTED** identifies an installed route without an end-to-end result. **BLOCKED** marks an observed obstacle.

Evidence comes from [core tests](evidence/confirm.json), [extended tests](evidence/confirm_extra.json) and [asset tests](evidence/confirm_systems.json). The 25 independent checks in [verify.py](verify.py) cover 93 recorded operations. A check can verify only one part of a row. NullRHI uses no graphics output and the lab disabled sound. Most edits were checked in memory and discarded on exit.

| # | Capability | Status | Result and limit |
|---|---|---|---|
| 1 | Level creation and duplication | VERIFIED WORKING | Created and opened L_Empty. Copied it and read L_Copy as World. Existing World Partition map duplication untested. |
| 2 | Actor spawning and manipulation | VERIFIED WORKING | Spawned five actor types. Camera translation read back at (100, 200, 300). |
| 3 | Static and skeletal mesh imports | VERIFIED WORKING | Blender FBX produced a 12-triangle StaticMesh and a SkeletalMesh with Rig and Bone plus a skeleton and physics asset. |
| 4 | Blueprint creation and modification | VERIFIED WORKING | Created Actor Blueprint, added writable integer AuditCount, compiled without diagnostics. |
| 5 | Blueprint graph editing | VERIFIED WORKING | Created a custom event node and read AuditPulse in graph DSL. Complex wiring untested. |
| 6 | C++ gameplay classes | AVAILABLE BUT UNTESTED | MSVC compiled a standalone program. UBT and LiveCodingToolset present. Project module, reflection and editor load untested. |
| 7 | Enhanced Input | VERIFIED WORKING | Cloned IMC_Default, mapped J to IA_Jump and read 13 mappings, up from 12. Separately injected IA_Move in PIE and measured camera displacement. |
| 8 | Materials and material instances | VERIFIED WORKING | Created M_Test and MI_Test and confirmed the parent reference. No shader appearance claim. |
| 9 | Textures and decals | VERIFIED WORKING | Imported PNG as Texture2D and read back decal dimensions (10, 15, 30). No projection test. |
| 10 | Lighting and shadows | VERIFIED WORKING | Read point light intensity 1234 and shadow casting off after writing. No shadow quality assessment. |
| 11 | Post-processing | VERIFIED WORKING | Set and recovered unbound volume with blend weight 0.6. |
| 12 | Niagara | VERIFIED WORKING | Cloned NS_JumpPad and read three emitters. Status was Unknown without rendering. The rendered session returned UpToDate on the original system and a fresh clone. Particle appearance unverified. |
| 13 | Procedural Content Generation | PARTIALLY SUPPORTED | Created a PCG graph and read its default input/output nodes. No generation or scattering run. |
| 14 | Landscape | VERIFIED WORKING | Created a flat one-component landscape via editor Python. Queried 64×64 vertices. |
| 15 | Collision | VERIFIED WORKING | Set and retrieved simple-and-complex collision on the imported static mesh. |
| 16 | Physics | PARTIALLY SUPPORTED | Found 22 mannequin bodies. Changed pelvis to Kinematic on a duplicate and queried it. No dynamics test. |
| 17 | Character animation | PARTIALLY SUPPORTED | Loaded MM_Idle and read 7.567 seconds. No retarget or pose playback test. |
| 18 | Animation Blueprints | PARTIALLY SUPPORTED | Read ABP_FP_Copy graph including CopyPoseFromMesh and ControlRig. DSL edit and compile untested. |
| 19 | AI navigation | PARTIALLY SUPPORTED | NavigationSystemV1 present, zero nav data in editor and PIE. No route tested. |
| 20 | Behavior Trees | VERIFIED WORKING | Created BT_Test and retrieved root graph node. No AI execution test. |
| 21 | UI and UMG | VERIFIED WORKING | Created widget, inserted TextBlock and compiled successfully. Layout not inspected. |
| 22 | Audio and spatial sound | PARTIALLY SUPPORTED | WAV imported as SoundWave and assigned to AmbientSound with spatialization enabled. Playback and attenuation untested. |
| 23 | Sequencer and cinematics | VERIFIED WORKING | Created LevelSequence and read 24 fps and frames [0, 72). No cinematic rendering test. |
| 24 | Camera systems | VERIFIED WORKING | Camera component returned 75° FOV after edit. Camera transitions untested. |
| 25 | Save and load | VERIFIED WORKING | SaveGame Blueprint stored integer 42 in a unique local slot. File existence and loaded value confirmed. |
| 26 | Automated gameplay testing | VERIFIED WORKING | MCP started PIE, confirmed one player, exercised movement and stopped PIE. 21,782 tests discovered, not run as a suite. |
| 27 | Performance profiling | VERIFIED WORKING | Read memory and sampled eight rendered PIE frames with nonzero game, render, RHI and GPU times. No representative performance benchmark. |
| 28 | Packaging and executable generation | AVAILABLE BUT UNTESTED | Turnkey and UAT available locally. No dedicated package command confirmed in the catalog. No UE cook, stage or packaged launch performed. |
| 29 | Editor screenshots and visual inspection | VERIFIED WORKING | Captured and visually inspected both a perspective editor view and a PIE frame. See below. |

## Rendered evidence

![First Person level in the editor](evidence/viewport.png)

The [editor viewport](evidence/viewport.json) shows a gridded floor, ramps on both sides of a yellow cylinder, walls and sky. It used the perspective level viewport, 90° FOV, near-zero rotation, camera near (−13.46, 0, 367.77) cm. The [PIE frame](evidence/play.png) shows the same scene at player start without the editor axis. Both are 619×370 PNGs with no capture warnings. This is the existing template, with no new art direction.

The [movement trace](evidence/play.json) recorded a 0.45 s IA_Move injection in the First Person PIE world. Eight of nine held ticks reached a handler. The player camera moved 175.12 cm horizontally. PIE was stopped and checked inactive. Eight separate timing samples before capture showed GPU times from 6.05 to 10.38 ms. The editor was capped at 20 fps at a small resolution alongside another editor. These figures only establish that telemetry works. [Additional reads](evidence/render_checks.json) confirm a 512×512 grid texture and both Niagara compile states.

The first two render starts failed to write XGE and shader transfer files. Disabling the XGE controller and setting TMP and TEMP for the child process to Lab/Temp fixed those errors. A cold start took about ten minutes. The successful render session exited 0. For a repeat, launch **python phase0.py render** in a terminal. In another terminal in the same folder, use **python capture.py** and **python playtest.py** once the level is ready. Run the latter with PIE stopped. The launch is bounded to 19 minutes with a 20-minute outer timeout.

## Reproduction

From D:\Main001, run **python verify.py** to check the recorded outcomes and compare current source files with the baseline. This needs no editor. **python recheck.py** starts an isolated headless run under Replay, creates fresh fixtures, repeats the tests and closes its own process. It uses loopback port 18765 so the configured port 8765 remains free. The [independent replay](evidence/run_20261216_200016.json), [extension](evidence/run_20261216_200016_extra.json) and [systems](evidence/run_20261216_200016_systems.json) passed all 25 checks, with editor exit 0. Use **python verify.py run_20261216_200016** to check that record.

The [local checkpoint](Checkpoints/Main01-local.zip) contains exactly 245 baseline entries. All match the source by SHA-256 except DefaultEngine.ini, where the Android file server is disabled and its token removed. UE regenerates a different token on launch, so the checkpoint generator strips it again. Extract only to a new empty folder. No generated directories or fixture assets are included. **python checkpoint.py** verifies the archive. Its SHA-256 is `47deb1a47271d58e218cd31e3697a7c692717950895d1b735714b469fb2ee288`.

The first [smoke run](evidence/smoke.json) and [extended attempt](evidence/audit_extra.json) preserve errors. The successful run uses scale3D, selects the actual mesh instead of the skeleton, supplies the navigation flag, reads the instance parent property, creates a custom event, reads Key via get_editor_property and enables editing of the saved field. The rendering-only texture size query was excluded from headless verification.
