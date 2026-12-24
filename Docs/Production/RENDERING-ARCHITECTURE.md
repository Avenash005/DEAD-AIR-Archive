# Rendering architecture | Phase 4A

The Windows Development stage uses the existing Line map with FinalAir. The Wake option also supports the new pictures to allow the original prediction probe. Earlier maps and packages retain their original feed selection. The camera remains the only owner of the scene picture. No viewport capture is used for the effect. The television prediction still uses its dedicated scene capture. Canvas renders the prompts, subtitles and menus after the scene.

## From source to viewport

1. The isolated [authoring script](../../Tools/Phase4A/author.py) creates five graphs under /Game/Signal4A. [Signal.hlsl](../../Tools/Phase4A/Signal.hlsl) is imported into the post-process graph. Edit the source, run author.ps1, then build.ps1 when changing a graph. Direct C++ iteration uses build.ps1 -CodeOnly on an existing Phase 4A stage.
2. Broadcast.cpp checks the package before loading M_Signal. The director holds a non-owning reference to the dynamic instance in the first-person camera's weighted blendables. Adding a reflected field to this placed actor broke the existing unversioned map layout during testing. Keep new render data on UHomeOpening or in camera-owned instances. The package build uses the existing local editor module and a separate file cook. Rebuild Main01Editor before cooking any future changed level schema.
3. Evening.cpp applies a single blendable on the game camera. It requests no AA, nearest upscale, 75% scene scale for Clean and 50% otherwise. The post material takes the viewport aspect and a requested grid height to build a point-sampling grid. These are effective sampling resolutions. Actual internal targets can be larger, padded or clamped. The Canvas size never changes. The final camera reuses the same instance and receives updated settings after travel through the window.
4. [Signal4A.cpp](../../Source/Main01/Signal4A.cpp) owns the grade table, envelope and parameter writes. A camera instance and three surface instances keep settings local and avoid cross-world state in a global collection. A collection would add global coupling for a few recipients. The shared masonry and cast graphs serve all participating components. No per-object graph duplication or level edits are needed.
5. M_Masonry maintains world-aligned coordinates for oxide, tile and plaster, applies quantized UVs, small row drift and darkening near plaster boundaries. The dynamic wear scalar is an appearance input only. Other furniture, exterior walls, painted bands, wood, steel and textiles retain their authored surfaces under shared light and colour treatment. Vertical walls cannot split because the lattice perturbs sample coordinates. The possessed rig alone uses additional world-position rounding in M_Cast. The original palette, mesh, joints and animations remain.
6. M_Monsoon uses four thin two-sided sheets fitted to the original masonry openings. None casts shadows or collides. The flight removes the living sheet. The window frame, existing bead geometry, rain groups and skyline are retained. M_Lumen provides two tints for the existing flame and the thin white panel beyond the entrance. The shadowed landing light scales with the door aperture. Closing the aperture disables both emissions. The aperture never changes its collision logic.

## Review limits

The lattice emulates coarse projected geometry. It does not snap vertices on structural meshes, doors or clues. The UV disturbance approximates perspective errors without replacing perspective interpolation. The cast graph uses palette colour as a proxy for skin, hair and cloth, with a separate Arun instance. Fine material separation and improved anatomy need new authoring. The panel uses smooth light spill and bloom without volumetric fog. The storm, its flash suppression, the TV capture gate, the ritual switches and the final hard black remain authoritative.

## Lighting ownership

| State | Source and constraints |
|---|---|
| Arrival, dinner, storm | The ritual collects the house lights, scales intensity to 82% and limits specular response to 0.48. The existing monsoon clock owns the storm. The opening has no lattice or UV motion. |
| Board and electrical faults | The board fire stays local. Reduced flashes suppress fire variation, lightning pulses and the authored circuit interruptions. The four-second relief resets the corruption amount. |
| TV blackout and investigation | The receiver pool has a 428 cm radius. The existing shadowed pilot reaches 176 cm. Three sine terms move its source by less than 2 cm and vary the emissive flame's height. The lower light remains available for the pocket check. |
| Restored power and possession | House lights resume. Only Arun receives palette loss and vertex rounding. A cold short-range key follows the rising head. The struggle still controls the lamps. |
| Final blackout and false escape | Household sources, TV glow and storm flashes stop. The white panel occupies the jamb. A shadowed source behind it follows the same aperture as the door up to an intensity of 112000 in engine units. Bloom follows aperture. The panel and spill are off when the 0.29 s closure ends. |
| Encounter and street | A warm key follows the encounter flame and dies with the breath. The existing street and balcony lamps take over after the flight. The glass clears for the crossing. |

The glass uses a dim emissive film with time-based drops. The centre stays nearly clear. The frame and rain retain the original geography. No reflection capture or full-room fog was added. Placement and shadow control limit spill. Review the wall edges on the target display before signing off leakage or darkness.
