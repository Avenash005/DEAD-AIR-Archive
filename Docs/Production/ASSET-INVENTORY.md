# Production inventory

| Source | Reuse | Boundary |
|---|---|---|
| Phase1B | Apartment, furniture, phone, pot, papers, dishes, prints and lighting | See ../Phase1B-Evidence/manifest.json |
| Phase1C | Native interactions, TV and door bindings, effects | Prototype puzzle stays in its map |
| Phase1C1 | Monsoon apartment, skyline, weather, settings and layered audio | See ../Phase1C1-Evidence/audio.json |
| Production | Opening map, proxy poses, portrait, food, medical and household props | Regenerate from Tools/Phase2A only when necessary |
| FirstPerson and DemoTemplate | Historical template assets | Exclude unused content from eventual build |

Retain centimetre scale, pivots and shared surfaces. Use authored references so cooking can discover dependencies. Replace proxies after blocking and sight lines pass review.

## Phase 2D

Content/Ritual contains L_Iravu, L_Five, six rigged meshes, two skeletons, the shared atlas, beach print, warning edition and board textures, eight new static meshes, materials and 15 mono sound effects. The map also reuses the Phase 2B face overlays, edition mesh, disturbance tags, storm, furnishings and CRT. ArtSource/Phase2D keeps FBX exports, editable cast, source artwork, recording cues and WAVs. The source scripts are in Tools/Phase2D. Run art.py, Blender rig.py, art.py proof, Blender props.py, print.py, audio.py and dialogue.py before the editor Author pass on a clean checkout. Run Blender 5.3 in background with factory settings. Reimport changed skeletal meshes explicitly. The two maps are separate from the earlier Cast packages.
