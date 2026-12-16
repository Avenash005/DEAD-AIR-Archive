# Unreal MCP capability matrix

**16 December 2026 • UE 5.9.0 CL 61469031 • isolated Lab only.** The original interactive editor's MCP connection is **BLOCKED** by a port conflict. Results below describe what the installed integration demonstrated in another process on the same machine. No general production readiness follows from a fixture.

## How to read the evidence

* [Tool inventory](Phase0-Evidence/lab-tools.json) records 120 toolsets with 2,357 distinct qualified entries. The declared access modes are 970 read, 1,297 write and 90 execute. Four discovery/dispatch tools are additional. [Initial calls](Phase0-Evidence/reads.json) with a fully qualified tool_name alone failed. Splitting toolset_name from tool_name worked. No native Codex to Unreal tool registration verified. A subsequent DX12 lab process (PID 24036) supplied [direct timing and world reads](Phase0-Evidence/render-reads.json) and [our editor capture](Phase0-Evidence/direct-editor.png). The separate [playtest record](Phase0-Evidence/play.json) and [game viewport](Phase0-Evidence/play.png) come from a concurrent process.
* **R** denotes our direct read-only calls. [World and assets](Phase0-Evidence/reads-split.json), [asset probes](Phase0-Evidence/asset-checks.json), [inspection](Phase0-Evidence/inspection.json), [corrected inputs](Phase0-Evidence/inspection-retry.json), [fixture readback](Phase0-Evidence/corroboration.json), [graph and widget readback](Phase0-Evidence/corroboration-extra.json) and [component readback](Phase0-Evidence/component-reads.json).
* **A** and **C** are snapshots of another process's [audit](Phase0-Evidence/observed-audit.json) and [confirmation](Phase0-Evidence/observed-confirm.json) results. **X** is its [extended confirmation](Phase0-Evidence/observed-confirm_extra.json). These are locally observed records, not writes performed by this reporting session. **S** denotes the [separate systems fixture](Phase0-Evidence/observed-systems.json). Keys in the table are searchable in the JSON. R corroborates many of the resulting objects. X-only rows depend on the recorded return values. Retest from a clean copy before production.
* VERIFIED WORKING means the stated narrow operation has concrete successful results. AVAILABLE BUT UNTESTED means a named direct tool exists. PARTIALLY SUPPORTED means only a subset has a demonstrated path. UNSUPPORTED means no dedicated operation identified in this MCP catalog for the task. BLOCKED means a specific condition prevents meaningful evaluation. Rendering, persistence across restarts and packaged behavior require independent checks.

## All 30 requested areas

| # | Area | Status | Evidence, limits and next acceptance check |
|---|---|---|---|
| 1 | Level creation and duplication | VERIFIED WORKING | A created /Game/Phase0/audit/L_Empty and duplicate_class World. R GetCurrentLevel and GetAssetClass confirmed L_Empty and L_Copy. Reopen both after saves before relying on persistence. No template map duplicated. |
| 2 | Actor spawn and manipulation | VERIFIED WORKING | A CameraActor, move and moved. R read its transform at (100,200,300) cm. Check persisted GUID after restart. |
| 3 | Static mesh import | VERIFIED WORKING | A SM_Block_class StaticMesh, R GetTriangleCount returned 12. Test normals, scale, UVs and LOD on a representative mesh. |
| 4 | Skeletal mesh import | VERIFIED WORKING | A SK_Rig_class SkeletalMesh. R GetBoneNames returned Rig and Bone. Separate skeleton and mesh handles. Verify weights with a moving clip. |
| 5 | Blueprint creation and modification | VERIFIED WORKING | A BP_Test, field and compiled returned no diagnostics. R ListVariables found writable AuditCount. Reopen and execute a function. |
| 6 | Blueprint node graph editing | VERIFIED WORKING | A event created K2Node_CustomEvent_0. R BlueprintDslToolset.Read returned AuditPulse. Multi-node pin wiring and runtime behavior untested. |
| 7 | C++ gameplay classes | UNSUPPORTED | No first-class class scaffolding or full UBT build tool found. LiveCodingToolset exists, R IsLiveCodingReady false. Use reviewed source plus separate UBT only after a build gate. |
| 8 | Enhanced Input | VERIFIED WORKING | X input_copy and input report 12 to 13 mappings, J bound to intended action in a duplicate. R confirmed InputMappingContext and InputAction classes. The separate rendered IA_Move injection produced movement. Physical J-key handling remains untested. |
| 9 | Materials and instances | VERIFIED WORKING | A M_Test and MI_Test. R confirmed parent M_Test and listed original material parameters. Shader compilation and pixels pending. |
| 10 | Textures and decals | VERIFIED WORKING | A T_Tile_class and R Texture2D plus DecalComponent. X and R decal size (10,15,30). Texture size failed under NullRHI. A subsequent rendered probe returned 512×512. Projection and color pending. |
| 11 | Lighting and shadows | VERIFIED WORKING | A point light and X PointLight_check. R intensity 1234, castShadows false. A extended run had true. Config only, shadow rendering unverified. |
| 12 | Post-processing | VERIFIED WORKING | X and R unbound volume, weight approximately 0.6. Compare actual output at locked exposure. |
| 13 | Niagara | PARTIALLY SUPPORTED | S created NS_Test and read Glow_Base. Both headless checks reported Unknown. The separate [rendered recheck](Phase0-Evidence/observed-render-checks.json) returned UpToDate with no errors for template and duplicate. Particle appearance and lifetime still untested. |
| 14 | Procedural Content Generation | PARTIALLY SUPPORTED | S pcg and pcg_check returned PCG_Test and its default nodes. No edges or generation tested. Compare seeded output and path exclusions on two runs. |
| 15 | Landscape generation | VERIFIED WORKING | X landscape returned 64 by 64 via LandscapeEditorSubsystem in MCP Python. No sculpt, layers or render proved. |
| 16 | Collision configuration | VERIFIED WORKING | A collision_write and R GetCollisionComplexity returned CTF_UseSimpleAndComplex. Seven object channels listed. Test player sweep separately. |
| 17 | Physics systems | PARTIALLY SUPPORTED | X physics_copy, physics_write and physics_check show Kinematic on copied body. No simulation, constraints or stability run. |
| 18 | Character animation | PARTIALLY SUPPORTED | X clip length 7.567 s and R mannequin skeleton with 161 bones. IK and Control Rig tools present. Check retarget, pose and playback. |
| 19 | Animation Blueprints | PARTIALLY SUPPORTED | R ListGraphs on ABP_FP_Copy showed AnimGraph and EventGraph. X anim_bp read DSL. Edit, compile and transition test pending. |
| 20 | AI navigation | PARTIALLY SUPPORTED | R ListWorlds and GetNavigationSystemInfo found NavigationSystemV1 but no main nav data. Add bounds in an isolated test, rebuild and verify a path. |
| 21 | Behavior Trees | VERIFIED WORKING | A tree created BT_Test. R GetRootGraphNode confirmed BehaviorTreeGraphNode_Root_0. Blackboard, task and AI execution pending. |
| 22 | UI and UMG widgets | VERIFIED WORKING | A W_Test, text and widget_compiled true. R GetWidgets found one TextBlock root. DPI, focus and controller navigation untested. |
| 23 | Audio and spatial sound | VERIFIED WORKING | A S_Tone_class SoundWave. X and R AmbientSound with the imported wave and spatialization enabled. NoSound prevents listening or attenuation verification. |
| 24 | Sequencer and cinematics | VERIFIED WORKING | S sequence, fps_check, start and end returned LS_Test, 24 fps, 0 to 72 frames. Verify binding, cuts, playback and frame export. |
| 25 | Camera systems | VERIFIED WORKING | A camera transform plus X and R fieldOfView 75. No runtime possession or blending verified. |
| 26 | Save and load | VERIFIED WORKING | X BP_AuditSave, editable, compile and roundtrip returned true, true, 42 for save, existence and reloaded value. Editor-only fixture. Retest after packaged restart. |
| 27 | Automated gameplay testing | VERIFIED WORKING | R ListTests returned 3 of 21,782. C shows one PIE player. The rendered playtest injected IA_Move for 0.45 s and measured 175.12 cm horizontal camera movement, passing the >1 cm assertion. No full suite run. |
| 28 | Performance profiling | VERIFIED WORKING | R GetProcessMemory reported 3,008,417,792 physical bytes used. Zero headless thread and GPU timings were superseded by DX12 GetFrameTimings with GPU 15.16 ms and game thread 9.09 ms at a 20 fps cap. No benchmark claim. |
| 29 | Packaging and executable generation | UNSUPPORTED | No dedicated packaging action identified. External UAT is AVAILABLE BUT UNTESTED. Use external RunUAT BuildCookRun. Tool files and SDK checks alone cannot prove cook or launch. |
| 30 | Editor screenshots and visual inspection | VERIFIED WORKING | NullRHI initially blocked capture. Direct SceneCaptureToolset.CaptureEditorViewport on the DX12 lab returned a 619×370 PNG. Inspected grid, yellow cylinder, flanking ramps and sky. Editor axis is absent in the separate play view. |

## Visual proof from the rendered lab

![Editor capture of the template courtyard with a center cylinder and ramps](Phase0-Evidence/direct-editor.png)

The scene is a template test area. Dither is visible in the clouds. A screenshot establishes that the capture path works. Final art, target-resolution quality and audio remain unevaluated. The play image was taken before the movement injection. Recorded coordinates establish displacement.

## Failure log and retries

[First fixture pass](Phase0-Evidence/observed-smoke.json) recorded a transform key mismatch, skeleton in place of mesh, missing navigation argument, no material dependency readback, an event absent from graph output and a rendering requirement. Later A and R evidence resolves the first five using valid inputs, exact asset classes, component or parent reads and a custom event. [First extended pass](Phase0-Evidence/observed-audit_extra.json) failed key attribute access and SaveGame property editing. X used editor property access and an instance-editable field.

GetCurrentLevel also failed while PIE was active. ListWorlds returned both map paths. The connection checker now branches on IsPIERunning and was tested successfully with PIE stopped. Our initial HTTP request failed, then the lab bound successfully. Eight dotted dispatch attempts returned tool not found. One intermediate schema parser expected an object and received a string. Separate schema calls and split dispatch succeeded. FindActors rejected maxResults. We retried by name and obtained PlayerStart_0. Empty ListWidgetBlueprints, ListParameters and GetSystemCompileState calls failed schema validation. Required folderPath, material and system arguments produced responses. These errors remain in R evidence. Do not bypass a rejected operation by sending arbitrary Python. See [audit](AI-STUDIO-AUDIT.md) and [next tests](INSTALLATION-PLAN.md).
