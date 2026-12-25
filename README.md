# DEAD AIR
### A psychological horror game set in late-1990s Chennai

> **Status: Development paused · Phase 4B archived (December 2026)**  
> This repository preserves the Unreal Engine project, original production assets, source code, test tooling, and development evidence. It is **not** a finished commercial release or a prebuilt game download.

![DEAD AIR — apartment interior](Docs/Production/Phase4A-Evidence/After-Gallery-Living.png)

## About the game

**DEAD AIR** is a first-person psychological and supernatural horror project set during a monsoon night in a late-1990s Chennai apartment. Five friends gather for an ordinary evening. Dinner, conversation, a storm, and an Ouija board gradually give way to a blackout, disappearances, and an increasingly unreliable sense of reality.

The horror is built around familiar domestic spaces: a CRT television, rain against barred windows, a kitchen, narrow corridors, and the uneasy feeling that something in the apartment has changed.

## Gameplay and design

- **Story-led exploration:** everyday interactions gradually turn into supernatural events without a conventional objective checklist.
- **Atmosphere-first horror:** thunder, rain, spatial audio, flickering light, and periods of silence.
- **First-person interaction:** contextual actions, household props, a lighter, and investigative sequences.
- **Changing reality:** retro-inspired pixelation, texture degradation, and controlled visual instability across the story.
- **Characters and narrative:** a five-friend cast, staged encounters, a predictive television sequence, and an authored ending.
- **Accessibility-oriented settings:** adjustable audio and viewing controls, optional subtitles, and flash-reduction options documented in production notes.

Some features remain subject to human playtesting and polish.

## Development gallery

| Apartment | Kitchen | Television |
|:--:|:--:|:--:|
| ![Living room](Docs/Production/Phase4A-Evidence/After-Gallery-Living.png) | ![Kitchen](Docs/Production/Phase4A-Evidence/After-Gallery-Kitchen.png) | ![CRT television](Docs/Production/Phase4A-Evidence/After-Gallery-TV.png) |

| Character lineup | Ouija board | Blackout |
|:--:|:--:|:--:|
| ![Characters](Docs/Production/Phase4B-Evidence/Lineup.png) | ![Board sequence](Docs/Production/Phase4A-Evidence/After-Test-Board.png) | ![Blackout sequence](Docs/Production/Phase4A-Evidence/After-Test-Blackout.png) |

More visuals and recorded test footage are available in [Phase 4A evidence](Docs/Production/Phase4A-Evidence), [Phase 4B evidence](Docs/Production/Phase4B-Evidence), and [Phase 2H evidence](Docs/Production/Phase2H-Evidence). These are development captures rather than a public trailer.

## Technology

| Area | Tools |
| --- | --- |
| Game engine | **Unreal Engine 5.9** |
| Gameplay | **C++** / Unreal project content |
| 3D content | Blender and procedural asset-generation tools |
| Production automation | Python and PowerShell |
| Asset versioning | Git and Git LFS |
| Verification | Scripted gameplay checks, checkpoint tests, performance captures |

## Project structure

```text
Main01.uproject          Unreal Engine project entry point
Source/                 C++ game systems
Content/                Maps, materials, assets, and in-engine content
Config/                 Unreal project configuration
ArtSource/              Editable/source art assets
Tools/                  Build, content generation, and test tools
Docs/                   Game design, production notes, reports, and evidence
Play-Phase4B.cmd        Phase 4B launcher/build helper
```

## Restoring the project

**Requirements:** Windows, Unreal Engine **5.9**, Git, Git LFS, and the C++/Windows build dependencies required by Unreal Engine.

```powershell
git clone --branch production/phase-4b https://github.com/Avenash005/DEAD-AIR-Archive.git
cd DEAD-AIR-Archive
git lfs install
git lfs pull
git lfs fsck
```

Then open `Main01.uproject` with Unreal Engine 5.9 and allow the engine to generate any missing build files or caches. Build the C++ module as needed.

`Play-Phase4B.cmd` is the archived phase launcher; it references a generated executable under `Saved/` and may need to rebuild it. **The repository intentionally excludes generated builds, cook outputs, caches, and local saves**, so the game may not run immediately after cloning. The archive has not been independently certified as a clean-machine, playable distribution.

## Development and validation

Development progressed through apartment/environment work, interactions and dinner, character rigs, the board ritual, blackout and investigation, the television/possession sequence, the ending, and the later retro-visual/character passes.

The [Phase 2H automated full-story verification](Docs/Production/FULL-STORY-VERIFICATION.md) records a continuous traversal with **116 passing checks** and a scripted completion of approximately **9 minutes 35 seconds**. This is **not** a measured human playtime, a full usability test, or a guarantee of final-release quality.

Production design targets a longer first-time experience, while human visual approval, fear pacing, language delivery, accessibility and further playtesting remained open when work was paused.

## Documentation

- [Master game design](Docs/Production/MASTER-GAME-DESIGN.md)
- [Canonical story](Docs/Production/CANONICAL-STORY.md) — **story spoilers**
- [Full-story verification](Docs/Production/FULL-STORY-VERIFICATION.md)
- [Asset inventory](Docs/Production/ASSET-INVENTORY.md)
- [Asset provenance and license notes](Docs/Production/ASSET-LICENSES.md)
- [AI contribution ledger](Docs/Production/AI-CONTRIBUTION-LEDGER.md)

## Project status

**DEAD AIR is on hiatus**, not cancelled. This archive exists to preserve the work and make future development possible without keeping Unreal Engine and all generated project data installed locally.

The archived development branch is `production/phase-4b`. Historical phase branches and tags document earlier milestones.

## Credits and usage

**Project direction and story:** Avenash V.  
**Development assistance:** OpenAI Codex and supporting AI-assisted programming workflows; contributions and human review boundaries are documented in the [AI contribution ledger](Docs/Production/AI-CONTRIBUTION-LEDGER.md).

Project-specific procedural assets and code were developed for this prototype. Unreal Engine and any bundled engine/template components remain subject to their own licenses. **This repository does not grant an explicit license for third-party reuse or redistribution.** Review the [rights and asset provenance notes](Docs/Production/ASSET-LICENSES.md) before reusing any content.

---

*An ordinary evening. Five friends. One storm. And a silence that should never have answered.*
