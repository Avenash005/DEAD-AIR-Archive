# Asset pipeline for a 20-day project

**Proposed policy** — until organizers answer, keep third-party and generative output outside the submission. Treat the existing template as a test fixture. Do not build a critical path around cloud generation. The [tool comparison](TOOL-COMPARISON.md) lists providers, rights and costs.

## Intake and traceability

1. Convert each scene into a kit list with dimensions, visible distance, material slots, collision, animation, priority and reuse count. Classify as structural, interactive, focal, repeat or optional. Reserve unique geometry and texture memory for the most visible objects.
2. Prefer original deterministic assets. If rules permit, compare existing cleared project content and CC0 assets before considering a model service. For a distinctive focal piece, author silhouette and surface details locally. Reject inputs with uncertain rights before download or upload.
3. Place cleared sources in a future private ArtSource folder outside Content. Quarantine imports separately. Reject executables, plugins, macros, unsafe archive paths, unexpected symlinks and untrusted embedded scripts. Inspect scale, normals, faces, bones and texture dimensions before opening the target project.
4. Maintain one manifest record per source and derivative. Use SHA-256, exact file and version, author, URL, license snapshot, access date, modifications, consent, model and prompts where applicable, event-rule clause, attribution, intended package, dependencies and review state. Link every derived file to its parent. Keep secrets and private prompts out of public archives.

Example planned record, deliberately ineligible for import until approved.

```json
{
  "id": "kit.edge.01",
  "source": "ArtSource/Kit/Edge01.blend",
  "sourceSha256": null,
  "origin": "original-procedural",
  "rightsEvidence": null,
  "eventStatus": "pending",
  "sizeCm": [200, 15, 12],
  "pivot": "bottom-left",
  "collision": "simple",
  "materialSlots": ["paint"],
  "destination": "/Game/Studio/QA/R001/Meshes/SM_Edge01"
}
```

## Blender authoring and QA

Use the installed Blender 5.3 in background factory mode with auto-execution disabled, a reviewed local Python file, explicit output root and nonzero Python exception exit. No add-on needed for the initial trial. The operator checks in the [audit](AI-STUDIO-AUDIT.md) verify registration only.

| Pass | Automated operations to implement | Reject or repair |
|---|---|---|
| Modeling | Generate profiles, sweeps, modular corners, recesses, trim, bevels and weighted normals. Apply scale and set snapping pivots. Seed variant offsets. | Inverted faces, open structural shells where solid collision is required, inconsistent snap points |
| UV | Mark deliberate seams on focal assets. Use smart projection for simple props, pack with padding and reserve tiling/trims for repeats. | Severe stretching, unintended overlaps, inconsistent texel density. Add a separate lightmap UV only if baking is planned. |
| Surface | Author procedural masks and tileable material families. Bake to active UV targets with padding. Export base color, tangent normal and packed occlusion/roughness/metallic. | Lighting baked into color, seams, reversed normal Y or sRGB on data channels |
| Optimization | Remove interior faces where safe, simplify distant detail, preserve silhouettes and seams, compare LODs at actual distance. | Large silhouette jumps, too many material slots, decimation breaking deformation |
| Collision | Use fitted boxes or separate simple convex hulls named UCX_SM_Edge01_00 etc. Keep door voids clear and separate walkable surfaces. | Convex bridge across an opening, blocking trims, high-poly dynamic collision |
| Skeleton | Prefer a single validated rig. Normalize weights, verify root, bind pose, axes and clip range. Use Control Rig and IK retargeting only as needed. | Extra root, scale drift, broken fingers, foot slide, root motion mismatch |
| Export | FBX for first static and skeletal tests. GLB as interchange or preview after an independent import trial. Export selection only with recorded settings. | Missing textures, embedded cameras or lights, unexpected animation tracks or wrong units |

Use a 1 m calibration object and require 100 cm in UE within 1 cm. Verify origin, up direction, front, UV orientation and one known material swatch. Repeat the calibration per format. Do not assume a Blender shader graph transfers intact.

## Unreal ingestion

* Use a new revision path. Prefixes SM, SK, T, M, MI, BP, ABP, NS, WBP, S and LS identify type. Check that neither package nor file exists. Import only manifest-listed sources. Keep source files, licensing evidence and export receipts outside cooked content.
* Query live ImportFile schemas for StaticMesh, SkeletalMesh, Texture and SoundWave. Resolve returned objects by exact class and name. FBX may return a skeleton, mesh and physics asset together. Confirm counts and bounds before attaching anything. GLB support through this path remains unverified.
* Choose normal-map compression and linear sampling for normals. Keep packed masks linear, color textures sRGB. Create a small parent material family and instances with measured scale, roughness and color variations. Verify slot order and parent links.
* Apply simple collision before placement, validate capsule sweeps and line-of-sight. Use instancing for repeated static meshes. Preserve actor identity for interactions. Test a loaded clip and a short preview sequence with the actual runtime skeleton.
* For audio, export original dry mono sources for positional cues and stereo where direction is unnecessary. Start with 48 kHz WAV. Check peak clipping, loop ends, attenuation, obstruction and subtitles. Generate variation with MetaSounds only after testing CPU and audibility.
* Save only newly owned packages after verification. Reopen, run validation and test a targeted cook. Compare registry dependencies against approved roots and the rights ledger. Capture a lit close-up and a gameplay-distance view.

## Failure handling

On an import timeout, query the destination before retrying. On an invalid import, mark that revision rejected and return to the previous manifest. Never replace an existing asset to clear an error. If a generated mesh needs more than one focused repair pass, simplify its silhouette or use an original procedural alternative. No generator, API key or network dependency belongs in gameplay.
