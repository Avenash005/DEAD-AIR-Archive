# Character assets | Phase 2C

[Friends.blend](../../ArtSource/Phase2C/Friends.blend) keeps the six editable armature and mesh pairs with a packed palette. Each character has a single material slot. The table uses Blender triangulation and the loaded Unreal mesh resource estimate reported by the [lineup run](Phase2C-Evidence/Lineup.txt). These estimates include resources counted by Unreal, and do not measure incremental VRAM.

| Actor and source views | Visual identity | Triangles | Vertices | Bones | Estimated bytes |
|---|---|---:|---:|---:|---:|
| [Meena](Phase2C-Evidence/Meena.png) | Saffron kurta, plum scarf, braid, earrings, bindi, spoon | 2932 | 1580 | 20 | 257526 |
| [Ravi](Phase2C-Evidence/Ravi.png) | Russet stripes, wider shoulders, high curls | 2616 | 1400 | 20 | 240286 |
| [Selva](Phase2C-Evidence/Selva.png) | Jade, spectacles, moustache, chest pocket | 2268 | 1236 | 20 | 206638 |
| [Arun](Phase2C-Evidence/Arun.png) | Indigo stripes, uncombed fringe, heavy eyelids | 2328 | 1244 | 20 | 205990 |
| [Karthik](Phase2C-Evidence/Karthik.png) | Plum overshirt and dark fringe, full body for the photo and studio | 2280 | 1228 | 20 | 202122 |
| [Karthik's hands](Phase2C-Evidence/Hands.png) | Separate wrists, fingers, cuffs and right index wrap | 1144 | 624 | 4 | 97050 |

The individual sheets are orthographic projections of the generator's vertices, faces and bone origins. The right panels show polygon edges and parent links. They are distinct from the [Unreal lineup](Phase2C-Evidence/Lineup.jpg). Skinning uses rigid unit weights on overlapping low-poly sections. Shoulders and knees can show seams at large bends. The common Meena_Skeleton uses root, hips, chest, head, lip, eyes, pupils, spoon and paired arm, elbow, wrist, thigh, shin and foot tracks. Hands_Skeleton has root, Left, Right and wrap. Use the same bind pivots for shared poses. Wrist articulation is simplified and the fingers are sculpted together.

A single 256² T_Cloth palette serves all rigs. T_Beach is a 512² print generated from the five heads in the original overlay order. Together they require 1.25 MiB as uncompressed RGBA8 base levels. Runtime compression and mip residency vary. Keep the five hidden overlay actors separate for later use. Clothing is built into each mesh. Alternate outfits, IK retarget assets and additional LODs are deferred for this small, close interior.

## Rebuild

Run Python on Tools/Phase2C/art.py, then Blender 5.3 in background mode with --factory-startup --python-exit-code 1 -P Tools/Phase2C/rig.py. Run art.py proof to project the meshes and print the photo. Preserve ArtSource/Phase2C in Git LFS. The editor Author mode creates missing FBXs as skeletal mesh packages from those exports and saves both skeletons. Existing mesh packages are reused. Use explicit reimport for edited geometry. Start from the tracked maps for routine play.

## Current cast in Phase 2D

[Unreal lineup](Phase2D-Evidence/Lineup.jpg) reads from left to right as Karthik, Arun, Selva, Ravi and Mani. The print uses the reverse order. All five roles are young adult Indian men. The Phase 2C table above is historical. Mani replaces the earlier companion for all current gameplay, portrait, dialogue and planned recording. He has short hair, a moustache, a saffron pocket shirt and dark trousers. The shared rig uses Mani_Skeleton. His mesh has 2,556 triangles and 1,380 vertices. The wrist rig is separate. See [source counts](../../ArtSource/Phase2D/stats.json) and [the new blend file](../../ArtSource/Phase2D/Friends.blend).

## Phase 2E | Osai

The five men retain their existing rigs. Selva and Mani use additional procedural poses. SM_Visitor is a separate low-poly girl with a stitched dress, asymmetric fringe and reaching hands. SM_Watcher is an unreadable silhouette for the hall window. Both are static meshes moved by the event controller, with no character collision, name reveal, dialogue, group membership or implied relationship. Neither is a model of the final entity.
