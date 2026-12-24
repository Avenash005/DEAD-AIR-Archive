# Production inventory

## Phase 4A | FinalAir

| Package under /Game/Signal4A | Source and use |
|---|---|
| M_Signal | [Point-sampled camera shader](../../Tools/Phase4A/Signal.hlsl), one dynamic instance shared with the ending camera |
| M_Masonry | Limewash, Oxide and Ceramic instances reuse Evening textures across 33 panels |
| M_Cast | Cloth palette from Ritual on the six poseable components, with a separate instance for Arun |
| M_Monsoon | Four nonblocking glass sheets over existing window openings |
| M_Lumen | Existing flame geometry and the false exit panel, with separate tints |

[Graph source](../../Tools/Phase4A/author.py) and [bindings](../../Source/Main01/Signal4A.cpp) are editable. All twelve tracked levels, original meshes, rigs and motion sources remain in place. The [review gallery](Phase4A-Evidence/index.html) contains output from the game.

## Earlier production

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

## Phase 2E | Osai

[Echo](../../Content/Echo) contains L_Osai, five materials (Gaze, Ivory, Mist, Rust and Soot), SM_Visitor, SM_Watcher, SM_Leaf and 14 imported mono sounds. The new map reserves a hall chair, reuses the original weather, TV, door and apartment kit, and adds a water tumbler, a spare chair, loose vessels, spare print, switch, cupboard leaf and interaction anchors. The group photograph and readable newspaper remain distinct from the falling print. [Source inventory](Phase2E-Evidence/SourceHashes.json) and [recording handoff](../../ArtSource/Phase2E/dialogue.json).

## Phase 2F | Minsaram

[Editable generators](../../Tools/Phase2F/) and [exports](../../ArtSource/Phase2F/) supply eight meshes and thirteen mono effects for /Game/Line/L_Minsaram. Meshes are Fifty, Receiver, Cradle, Flex, Drawer, Socket, Rosette and KitchenTool. The map retains the Osai actors and materials. Recording references live in dialogue.json. See [source hashes](Phase2F-Evidence/SourceHashes.json).

## Phase 2G | Arun at the door

Reuse L_Minsaram, the Phase 2D cast and hands, CRT Programme parameter, KitchenTool, five portrait overlays and the existing sound banks. A colour target, material instance, two body proxies, tool proxy and scene capture exist only during prediction. No new baked mesh, audio, movie or Blender scene in the cook. [Evidence](Phase2G-Evidence/) stays outside it.

## Phase 2H | Final blackout

[Neighbours.blend](../../ArtSource/Phase2H/Neighbours.blend) and [FinalFigures.inl](../../Source/Main01/FinalFigures.inl) share the original [loft generator](../../Tools/Phase2H/figures.py). Four meshes use the Phase 2D Cloth palette. Existing panels provide the lower storeys, rail and doorway. The street, rain sheets, CRT material, lighter, faces, dinnerware, hands and five original rigs stay in the existing Line cook. The HUD draws interference and uses the receiver bitmap alphabet. Trip, Breath, Cloth, Scrape, Chink, Hinge, Rush, DropRoom, Knot, Pant, Smash, Susurrus, Arc and Snap come from the project banks.
