# DEAD AIR | Silhouette at the rail

The upper back bends away from the face. The head projects forward, slightly off centre. A tapered jaw, two unequal arms ending below the knees and narrow legs give the body a recognisable outline in a small pool of light. There are no eye lamps, speech, clothing seams, insignia or identifiable facial features.

[First view](Phase2H-Evidence/30-Figure.jpg) · [Breath](Phase2H-Evidence/31-Breath.jpg) · [Above the street](Phase2H-Evidence/38-Balcony.jpg) · [Turn](Phase2H-Evidence/39-Turn.jpg)

## Authoring

The editable [Blender scene](../../ArtSource/Phase2H/Neighbours.blend) contains four collections. [figures.py](../../Tools/Phase2H/figures.py) writes both that scene and [FinalFigures.inl](../../Source/Main01/FinalFigures.inl). Edit the rings in the generator to keep the two outputs aligned. Rebuilding overwrites both outputs. Changes made only to the Blender preview do not flow back into the game.

The first collection supplies one figure at both distances. Aftermath.cpp triangulates eight-sided rings once per world, computes flat face normals and addresses the darkest swatch of the existing Cloth palette. The first-person flame can put a warm highlight on the face. The rail shot lights the wall behind it. The figure is hidden at flame extinction and reused for the high shot. It carries no collision, AI, combat or random behaviour.

The remaining collections are neighbours in a shawl, veshti and sari with different heights, hair and colour blocks. Their motion uses staggered approaches and body inclination. Their reactions use a low indistinct murmur. They have no narrative identities. The figure in the earlier optional apparition remains a separate asset and event.
