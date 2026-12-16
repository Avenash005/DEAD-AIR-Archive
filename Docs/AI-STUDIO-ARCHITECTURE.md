# Operating the studio

**Proposal for approval.** One Codex session coordinates work, one process owns editor writes, and the director owns creative decisions. These are responsibilities that can run sequentially. The session has collaboration interfaces. No stand-alone game team, background worker pool or unattended deployment is assumed.

## Responsibilities and handoffs

| Owner | Delivers | Acceptance |
|---|---|---|
| Human game director | Rules, desired experience, references with rights, approvals and blind playtest observations | Signs scope, style, any installation or spend, and release candidate |
| Creative design | Three concept cards, core verbs, narrative beats, puzzle clues, progression and recovery | Player can explain goal and first action without a walkthrough |
| Gameplay engineering | Blueprint components, input contexts, interactions, state transitions, save schema, debugging. Add C++ only for a measured need | Each transition has an observable result and a restart path |
| Environment | Room shell, modular kit, path graph, prop anchors, collision and optional navigation | Player capsule reaches every mandatory interaction without obstruction |
| Technical art | Material families, lighting, color script, VFX, post-processing and scalability | Reference comparison passes at low and target settings |
| Asset generation | Rights ledger, deterministic Blender sources, UVs, LODs, imports, skeleton and naming checks | Each placed item resolves to a reviewed source and import receipt |
| Audio | Ambient layers, original effects, music rights, spatial falloff, dialogue consent and subtitles | Offline mix is intelligible, critical cues also visible |
| Cinematic | Camera marks, Sequencer bindings, transitions, skip logic, trailer capture | Skip restores gameplay input and state. Footage matches build |
| QA | Regression map, automation reports, screenshots, performance, packaging and bug triage | Independent launch, complete loop twice, restart and offline exit |

## From one sentence to a reviewable scene

For example, “Make a small practice room with a clear route to the far door, a warm light on the left and space to turn.” This is a validation example only. The following is a proposed input contract, not a script or an approved design.

```json
{
  "revision": 1,
  "scene": "QA_Room",
  "seed": 1907,
  "units": "cm",
  "interior": [800, 600, 340],
  "spawn": [100, 300, 100],
  "goal": [760, 300, 100],
  "clearPathWidth": 160,
  "lighting": [{"anchor": "left_wall", "temperatureK": 3200}],
  "kit": ["wall_a", "floor_a", "door_trim"],
  "views": ["spawn", "reverse", "turn"],
  "maxOptionalProps": 8
}
```

1. Codex records the brief, reference provenance and explicit constraints. Infer dimensions only as visible assumptions. Resolve the kit against a local, cleared manifest. Unknown IDs, unsafe paths, unlicensed inputs or a missing playable route fail planning.
2. Validate numeric bounds and unique IDs. Produce a dry run listing proposed object paths, transforms, cost and dependencies. The director reviews material creative choices together. Routine placement stays automated.
3. Lock the isolated project by canonical path, process ID and run ID. Recheck MCP identity before every batch. Require a new map path such as /Game/Studio/QA/R001/L_Room. Stop on any existing destination, external actor conflict, unexpected dirty package or changed baseline.
4. Run reviewed Blender scripts separately if needed. Import into a fresh revision folder, resolve class and parent, and apply deterministic placements. Use bounded MCP tools first. Permit reviewed editor Python for missing operations after code review. Never forward scene text directly to Python, console or shell.
5. Build the playable route before optional decoration. Spawn by stable semantic ID, attach generator version and seed as metadata. Batch changes by room. Verify counts, transforms, bounds and dependencies after each batch. Replaying the same specification should produce the same sorted manifest. Use a fresh revision for corrections.
6. QA runs movement and interaction assertions, captures repeatable shots and reports frame costs. Compare with the last accepted revision. A failure retains evidence, releases the lock and leaves the previous map intact. Retry transient reads once. After a timed-out write, inspect before deciding whether a retry is safe.
7. Present the director with a short playable build, three annotated shots, measured regressions and one decision at a time. Record accept, revise or reject with the revision ID. Promotion requires an explicit approved reference change.

## Boundaries and reproducibility

| Stage | Proposed record | Failure behavior |
|---|---|---|
| Plan | brief, assumptions, rules revision, scene JSON and source hashes | Return missing rights or inconsistent dimensions |
| Build | engine and Blender versions, content hashes, seed, actor IDs, status and sanitized tool errors | No implicit save-all, replacement or cleanup |
| Verify | map path, actual tool arguments without secrets, expected versus observed values, screenshots, CSV, test exit codes | Block promotion on missing or inconclusive evidence |
| Release | build ID, target, configuration, archive checksum, licenses, credits and test device | Keep previous accepted archive and source checkpoint |

Keep source assets outside Content until imported. Keep editor scripts, MCP, network credentials and all AI generation out of the shipped runtime. Gameplay uses cooked assets and native Unreal runtime systems. Use a clean local backup and version control with binary tracking before assigning work. Reserve separate folders for parallel art tasks if later authorized. Serialize map, configuration, shared Blueprint and redirector changes.

For outages, use reviewed offline editor commandlets on a fresh copy, or consume the last approved manifest without regenerating art. If tooling fails during a deadline, cut optional scope and restore the last playable archive. [Setup and rollback](INSTALLATION-PLAN.md) · [Asset process](ASSET-GENERATION-PIPELINE.md) · [QA budgets](PERFORMANCE-BUDGET.md)
