# Phase 0 report • 16 December 2026

**Decision requested — approve an isolated Windows readiness trial only.** Keep the installed Unreal 5.9 and Blender 5.3 toolchain. Do not install an additional MCP plugin or buy generation credits. The first useful milestone is a repeatable offline Windows build that opens the existing test map, displays correctly and accepts input. Game production, concept choice and style selection remain on hold.

## What was verified

| Question | Finding |
|---|---|
| Which project? | D:\Main001 is the writable workspace. It was empty on discovery. The original editor points to D:\Main01\Main01.uproject, a separate Blueprint First Person project. D:\Main001\Lab is a test copy created by another process during this audit. |
| Which machine? | Windows 11 26H2, i7-13650HX, about 32 GB RAM, RTX 4060 Laptop with 8,188 MiB VRAM, driver 621.14. Free space snapshot C 19.25, D 34.70, E 40.86 GiB. |
| Which software? | UE 5.9.0 CL 61469031, embedded Python 3.13.17, Blender 5.3.0 with Python 3.13.13. System Python 3.14.0 plus 3.10.11, 3.12.10 and 3.13.5 per user. Git 2.50.1 and LFS 3.7.0 installed, neither project root under Git at discovery. |
| Can Windows compile? | VS 2022 Build Tools compiled, linked and ran a C++20 x64 probe. Win64 SDK 10.0.26100.0 passed Turnkey. No UE module, package or standalone game tested. VS 2026 registration is incomplete. |
| Is MCP usable? | **Yes in the lab via direct loopback HTTP. Original editor blocked.** Initial 8765 connection refused. Original attempted occupied port 8000. Lab later answered on 8765 and reported the exact test project path. No native Unreal functions in this Codex session. The rendered lab exited at 20:06 IST. The original editor remained open. |
| What did it expose? | Four discovery and dispatch tools, 120 toolsets, 2,357 entries and 85 listed skill records. The interactive editor logged 317 mounted plugins. Presence alone proves no workflow. |
| What changed? | This reporting session wrote documentation, evidence and a read-only verifier. It ran an isolated compiler check. It made no edits to the original project, engine, maps, settings or integrations. No purchase or production work. |

## How much automation can we rely on?

The [30-row capability matrix](MCP-CAPABILITY-MATRIX.md) separates static and skeletal imports. **22 narrowly verified, 6 partial, 2 without dedicated MCP support.** No requested row was left at discovery-only status. Verification is limited to the operation described in each row.

* Direct reads confirmed the map, PlayerStart, input assets, graphs, mesh properties, widgets, material relationships, transform and light, camera, decal, spatial audio and volume settings. Separate local fixture records show creation, import, graph edits, save/load, sequence timing and one-player PIE. These are lab observations. Our session independently read back many results and checked the stored evidence. It did not issue the fixture writes.
* Partial areas are Niagara, PCG, physics, character animation, Animation Blueprints and navigation. PCG graph creation alone proves no scattering. The rendered lab [movement test](Phase0-Evidence/play.json) recorded 175.12 cm displacement from injected IA_Move. Discovery of 21,782 tests does not mean the suite ran.
* No dedicated MCP action was identified for gameplay class scaffolding or package generation. Local C++ build tools and UAT are alternative routes. The rendered lab subsequently produced a [direct editor capture](Phase0-Evidence/direct-editor.png), [game view](Phase0-Evidence/play.png) and [live frame data](Phase0-Evidence/render-reads.json). These show the template, not approved art. Fixture lighting and sound quality remain unjudged.

## Risks and unsuccessful checks

| Finding | Effect and response |
|---|---|
| Port conflict, temporary server and duplicate project name | Never bind to the unrelated Manager process. Verify absolute project path and PID after every handshake. Use the approved isolated launch procedure. |
| First lab cache failure and two rendered launch failures | Installed cache had no writable node. Subsequent headless launch worked with isolated storage. Render logs show XGE and shader transfer file creation failures. A later offscreen launch succeeded. A 619×370 viewport and 20 fps cap preclude a 1080p performance conclusion. EOS SDK configuration logged offline warnings. |
| Tool errors and incomplete checks | Fully qualified dispatch, malformed actor filter, missing schema arguments, wrong mesh handle, transform field, event readback, key property and save field issues are detailed with retries in the matrix. Texture dimensions required rendering. Live Coding was inactive. No main navigation data. The [rendered recheck](Phase0-Evidence/observed-render-checks.json) resolved the headless Niagara Unknown status to UpToDate and returned 512×512 for the texture probe. |
| Unresolved dependencies | Six soft editor links plus one hard game link from BP_WobbleTarget to absent MI_Intro_Colorway. Outside the recorded startup graph. Avoid that optional Blueprint until targeted cooking and load tests. |
| Environment | CIM and uv execution denied. Drive information required a Python fallback. No reliance on uv or incomplete VS 2026. Limited disk and shared GPU capacity constrain local models and simultaneous editors. |
| Unverified delivery | No proof of physical key handling, audible mix, persistent map edits after reopening, GPU budget, Shipping cook, clean-machine or cross-platform launch. Linux and macOS remain conditional. |
| Eligibility | Rules, dates, official judging criteria, permitted AI and external assets, template reuse, source delivery and rights disclosures are unknown. No game direction selected. |

## Recommended plan and costs

**Estimated new spend ₹0.** Use existing Codex access and installed native Unreal MCP, editor scripting, Blueprint tools, local Blender Python, Git/LFS, Automation, Insights and UAT. Existing subscriptions, storage, electricity and labor excluded. If external content becomes eligible, begin with a single provenance-checked CC0 sample. Only investigate a second bridge for a measured gap. Optional examples are approximately ₹1,800 for one Meshy Pro month or ₹18 per example Tripo API request at an assumed ₹90/USD. These are estimates before fees and taxes. No service authorized.

**Director time** — approximately 25–45 minutes during setup for scope, event rules, visual review, playtest and final approval. Later budget 10–20 minutes per eligible day for creative choices and hands-on playtesting, with extra time for final judging materials. Codex should handle repetitive creation, import, testing and reporting after authorization.

**Next phase in order, approximately 2.6–5.6 hours plus any shader, storage or build remediation**

1. Confirm event constraints, approve a fresh private working copy and validate backup restoration. Review sensitive configuration and prepare project-local Git/LFS.
2. Connect one rendered editor on a free loopback port. Check identity, plugin set, current map and storage. Do not install anything.
3. Build one disposable technical fixture with a new map, mesh, tested material, collision, Blueprint and input. Save, reopen and verify. Prove camera capture and player movement on a rendered process.
4. Cook the approved template map into a new Win64 Development archive. Launch offline, check input, audio, restart and clean exit. Retain the logs, screenshots, timing CSV and checksum. Keep failed builds separate.
5. Return the evidence for director review. Once rules permit, compare three concepts with the internal scorecard. Production and distribution require separate approval.

## Handoff and verification

[Environment and dependencies](AI-STUDIO-AUDIT.md) · [Operating roles](AI-STUDIO-ARCHITECTURE.md) · [Tool research and price sources](TOOL-COMPARISON.md) · [Asset workflow](ASSET-GENERATION-PIPELINE.md) · [Visual development](VISUAL-DEVELOPMENT-WORKFLOW.md) · [Setup and rollback](INSTALLATION-PLAN.md) · [Security and licensing](SECURITY-AND-LICENSING.md) · [Performance gates](PERFORMANCE-BUDGET.md) · [Internal scorecard and 20-day schedule](HACKATHON-STRATEGY.md)

From D:\Main001, `python -I -B Docs\Phase0-Evidence\verify_audit.py` checks source hashes, [sanitized checkpoint](../Checkpoints/Main01-local.zip), tool counts, recorded outcomes, all eleven documents, local links and rubric weights. It does not launch the editor or retest a live connection. The separate [connection checker](Phase0-Evidence/check_connection.py) verified the lab path and current level when PIE was stopped. See the setup guide for usage. The archive is a separate process's local checkpoint, on the same disk, with original Android token removed and service disabled. Keep it private. Do not distribute the lab, raw logs or source archive as a submission.
