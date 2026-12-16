# From a reference to a playable 3D space

A single image leaves scale, hidden geometry and camera parameters ambiguous. Mark each deduction as observed, estimated or invented. Treat the reference as direction for original geometry. Keep genre, visual style and game concept open.

## Twelve steps per room

| Step | Action | Evidence to keep |
|---|---|---|
| 1. Analyze | Record reference permission, dominant silhouettes, vanishing lines, focal contrast, light direction, depth layers, color ratios and landmark screen positions. | Annotated shot and confidence notes |
| 2. Decompose | Sketch ground plane, height, modular bays, openings, circulation, foreground framing and background vista. Infer scale from a door or human-size object. | Top-down layout with uncertain dimensions labeled |
| 3. Specify | Enumerate kit parts, focal objects, moving pieces, surface families, lighting, sound and interactions. Distinguish essential and optional. | Count, size, reuse and memory estimate per item |
| 4. Source | Use original procedural kit first. Resolve rights before acquiring any outside resource. | Approved [asset records](ASSET-GENERATION-PIPELINE.md) |
| 5. Import | Automate FBX, texture and WAV import in a new revision. Check bounds, pivot, material slots, collisions, color space and class. | Import log plus calibration screenshot |
| 6. Build | Validate an initial greybox route and camera clearance. Replace it with finished floor, ceiling, wall panels, frames, corners, transitions and trim. | Route test and modular seam check |
| 7. Place | Reserve traversal and interactive zones. Anchor large semantic props first, then seeded clusters and restrained wear. | Placement manifest and rejection reasons |
| 8. Surface | Share parent materials, vary finish by use, align grain and tile scale, add trim and localized decals where physically justified. | Neutral-light surface comparison |
| 9. Light | Establish readable key, soft fill, local accents and restrained atmosphere. Set a stable exposure reference before grading. | Lit, unlit and silhouette checks |
| 10. Capture | Use fixed player-height and reverse shots, a close detail and the worst rendering angle. Capture actual play view separately. | PNGs, map, seed, camera, FOV, resolution, quality and engine build |
| 11. Inspect | Compare framing, focal readability, path legibility, material response, aliasing, contact, repetition and GPU cost. | Scored review with marked defects |
| 12. Correct | Fix one variable group at a time. Re-run navigation, overlap, frame cost and identical cameras. | Before/after pair and accept or revert decision |

## Placement algorithm

Use centimeter coordinates. Generate the shell from snapped wall segments, subtract opening intervals, place end caps and align floors. Start with a 160 cm clear corridor as a design target and validate against the actual pawn's capsule, step height, camera and interaction reach. Reserve the spawn volume, door swing, exit, sightlines and camera transitions.

Sort candidates by fixed anchor, purpose, screen importance and size. Derive independent random seeds from room seed and semantic ID so minor edits leave other clusters stable. Sample support surfaces, trace downward, align to valid normals and test oriented bounds against reserved space. Reject floating, intersecting, repetitive or obstructing placements. Use a fixed attempt limit, log omissions and leave optional space empty when no safe fit exists. Repeat meshes via instances where they do not need individual gameplay state.

After placement, sweep a capsule between route waypoints and trace every required interaction from a reachable point. If AI is present, also project endpoints onto rebuilt nav data and test path completion. A screenshot cannot prove traversability. Plain primitives are allowed for the first scale test only. The visual gate requires textured surfaces, finished edges, material contrast, contact shadows or an intentional equivalent, a unique focal feature and coherent scale.

## Style trials, no winner selected

Test each treatment on the same short route and camera. Compare clarity in motion, time to produce one finished module and measured frame cost. Do not disguise unclear gameplay with post-processing.

| Direction | Distinctive treatment | Main risk and test |
|---|---|---|
| Stylized retro | Designed value groups, painted gradients, selective dithering | Palette loses cues. Compare in grayscale and at a distance. |
| PS1-inspired | Deliberate low-resolution atlases, strong angular silhouettes and limited lighting | Shimmer and distortion. Test slow pans, keep text crisp and allow reduced jitter. |
| VHS | Subtle color bleed, noise and scanline modulation as an optional layer | Eye strain and hidden clues. Offer an off switch and keep UI after the effect. |
| Low-poly | Custom profiles, bevel highlights, flat or weighted normals and a shared palette | Generic kit appearance. Compare silhouettes and require a distinctive handmade detail. |
| Cinematic horror | Motivated pools of light, negative space, restrained fog and precise sound perspective | Shadow cost, crushed darks and heavy art demand. Test low settings and bright-room readability. |

## Repeatable visual QA protocol

1. Require a rendered RHI, completed shader compilation, resolved textures and the correct world. Query ListWorlds, ListViews and ListModes. If the editor has no active viewport, select a known camera and explicit world for Capture. CaptureEditorViewport or CaptureGameViewport is appropriate when actual viewport output is needed.
2. Freeze the review pose, time, exposure and random seed. Record a 1920×1080 reference where possible and capture three identical frames after settling. Name by build, room, camera, mode and quality. Keep HUD-free and in-game variants. Exclude personal desktop information.
3. Inspect actual pixels using local image viewing. Compare the focal center and horizon against a normalized reference grid, approximate median luminance by region and review clipping, seams, hovering props, shadow noise and UI occlusion. Use available depth, shader-complexity and quad-overdraw views for diagnosis. Never score a blank or missing image as a pass.
4. Score composition, readable action, silhouette, material coherence and motion stability from 0 to 2 each. Proposed pass is at least 8/10 with no zero, no route failure and frame costs within [budget](PERFORMANCE-BUDGET.md). Human playtesting decides mood, comfort and comprehension. Save unresolved differences as explicit choices.
