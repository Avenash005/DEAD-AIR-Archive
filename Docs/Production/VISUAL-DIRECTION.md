# DEAD AIR | Evening picture guide

## Phase 4A | FinalAir

Use [the picture guide and review route](DISTORTED-REALITY-DESIGN.md) for the current Windows Development stage. Start with Distorted PSX. Look for warm plaster, a deep blue window, a clearly separated cast and fresh wear near the painted band. The regularity of the opening gives the ritual something to disturb. Keep the silhouettes still enough to read in the four-second reprieve. Restore a nearly steady picture with power. Let white landing light draw the eye without a route marker. Use the [paired frames](Phase4A-Evidence/index.html) to check the effect on clues and faces.

The following 2B targets describe the preserved earlier stage. The newer grade, sampling and comfort settings are specific to the new package.

The ordinary evening should feel like five people have come in from the rain. Keep the ochre light above the green dado, the red oxide floor and cool light through the grilles. Use the colour of a surface to show age. Leave a few bright edges on steel. Keep food, the first-aid box, phone and electrical fittings within the same palette as the rest of the room.

## Scene and display

Use Play-Phase2B.cmd for the dedicated game viewport. Esc → Picture changes the stored preset. In the editor's shared PIE world the material still applies but the code avoids changing the editor's resolution. All three looks use a post-tonemap material and a static ordered 4×4 pattern. The menu, contextual prompts and captions draw afterward on the full-size canvas.

| Picture | Requested scene scale at 1080p | Colour steps per channel | Intended use |
|---|---|---|---|
| Clean Retro | 75%, 1440×810 | 64 | Default. Strongest letter edges and least breakup on wires |
| Classic PSX | 50%, 960×540 | 32 | Larger pixels and more visible ordered shading |
| Distorted Horror | 40%, 768×432 | 24 | Optional static lens warp and small row offsets. Check edges for shimmer |

Evening.cpp requests FXAA and nearest spatial upscale. These are requested settings, not a GPU capture of intermediate buffer dimensions. The heavier looks trade distant sign detail for coarser shapes. The native crop comparison favoured Clean Retro for MORE RAIN AHEAD and the lighthouse lettering. Reduced flashing also suppresses the strongest preset's fringe. Avoid global vertex jitter, random grain, moving tape noise and aggressive channel splitting. Confine scanlines and rounded glass edges to the CRT.

## Authoring boundaries

L_Marina derives from L_Home. Tools/Phase2B/art.py and models.py write only to scratch. The editor Author mode creates or refreshes Evening assets. Imported meshes and most textures are cached by package name. Explicitly reimport changed sources when iterating. Apply wear by world position on the floor, ceramic backsplash and plaster, so scaling a wall does not stretch its motif. Keep the shaded monsoon skyline, rooftop structures, wires, palm silhouettes and wet surfaces from Phase 1C.1. RainLines adds a second size of streak on heavy rain. Curtain movement is a small rigid offset. Fan rotation is independent.

The receiver's Programme texture parameter feeds the lens graph on the screen slot. A future broadcast can supply a compatible texture or replace that slot with a media material. The newspaper keeps its interaction binding and swaps the top sheet via material slot zero. The photograph remains a movable actor. Face0 through Face4 are separately hidden overlay actors. Attach them to the frame before animating it in a later phase.

Fixed, Movable, Floatable, Throwable and Breakable are authoring tags. Critical and ProtectPath take precedence over any potential motion. Never select those items in a future random disturbance pass. Movable describes planned eligibility, not current physics simulation. Chai and Pieces demonstrate intact and hidden damaged states. Patina, Crack and Stain are dormant material swatches. Nothing in the opening schedules destruction or reveals marks. New decorative props have no gameplay collision.

## Lighting study

Profiles is an isolated development QA pass. Only the ordinary household lights and monsoon run in normal play. Compare the same living-room view under ordinary, outage, restored and blackout conditions. The lighter study aims at nearby objects to evaluate falloff. The escape study faces the landing. The two latter views are different camera positions by design. These are lighting tests, not playable narrative events. Review shadow detail on a calibrated screen before making navigation depend on it.
