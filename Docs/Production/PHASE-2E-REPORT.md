# DEAD AIR | Phase 2E | Osai

**PARTIAL** · [Open the local playback and still gallery](Phase2E-Evidence/index.html) · [Director design and recovery](HORROR-DIRECTOR-IMPLEMENTATION.md) · [Performance](PHASE-2E-PERFORMANCE.md) · [Evidence](Phase2E-Evidence/)

**The final Windows Development route and checkpoint recovery passed.** The unrecorded walk averaged 94.44 FPS with a 36.81 FPS 1% low at the upscaled 1080p preset. No audio underrun warnings appeared on that walk. Startup still hit 499 ms, the death segment regressed, and audio warnings remained in other runs. Character contacts and human playtesting remain open.

The playable route ends with Mani suggesting a call to the electricity office. Selva is alive in the kitchen, Ravi is dead, Arun is asleep and both exits are locked. No telephone investigation, kitchen death, fuse repair, awakening or ending has been added.

## Play on this machine

Open Command Prompt in `D:\Main001` and run `Play-Phase2E.cmd standalone`. Keep the entire local `Saved\Phase2E\EchoStage\Windows` directory together. For an editor game process, double-click [Play-Phase2E.cmd](../../Play-Phase2E.cmd). Use a fresh process to load the rebuilt module. Both launchers select `/Game/Echo/L_Osai`. Earlier maps, their launchers and the project default remain available.

For a fresh checkout, fetch Git LFS content and install the UE 5.9 Windows C++ prerequisites. Set `DEADAIR_UE_ROOT` if Unreal is outside the default installation. Build the editor module using the launcher first, then close that game. Recreate the ignored Windows Development stage with `powershell.exe -NoProfile -ExecutionPolicy Bypass -File Tools\Phase2E\retry.ps1` from the root. The incremental cook checks for 18 GiB free before starting and stops below 17 GiB.

Enter starts play. WASD moves, mouse looks and E interacts. F wraps the cut or operates the lighter. I inspects the bandage. Esc opens settings, arrows adjust values and Enter saves. F5 saves and F9 reloads. Press Enter then F9 to continue. R restarts the evening. The story uses Osai_Night_v1. QA uses separate slots.

### Route with spoilers

1. Ask Mani for work, rinse and chop vegetables and treat the cut with the box on the bedroom quilt. Bring Ravi the charger by the paper and serve the kitchen plates at the mat.
2. Look down when prompted and touch the pointer with E. Wait through the blackout, then use F to reach into the pocket. Follow the sounds past the television and watch Ravi. Check the newspaper and group photograph if desired. Try both the bedroom and the entrance.
3. Follow the conversation, explore the hall and kitchen, or stay behind. Selva retreats. Mani can investigate a sound, check the dining area and call attention to missed clues. Try the switch, bars, broken board, loose cup, cupboard, TV or locks. There is no objective banner or imposed camera turn.
4. Listen for the chair scraping through the passage and Selva’s cry. Approach him in the kitchen corner, look down and press E. Let him finish. When Mani asks about water, use E on the steel cup by the counter, then E on Selva. Staying close for 13 seconds after the question also works. Mani’s electricity-office suggestion is the stopping point.

## What changes between plays

Sixteen optional rows cover spatial dogs, three knocking locations, passage footsteps, whispers, an empty room, curtains, a spare chair, a displaced tin, cupboard, utensils, a thrown tumbler, a falling print, a window figure and a single girl rush. Only accepted dog cues advance the count. A short route may miss the third bark or either apparition. The chair incident is independent of those rolls.

The visibility test combines camera bounds, physical occlusion, close inspection and time unseen. Essential objects never enter the displacement list. The separate print can fall while the marked group picture remains usable. The companion uses room waypoints, personal space, sound targets and a fallback for invalid coordinates. Selva looks back, crouches, trembles, breathes and gradually settles. The [78-cue recording manifest](DIALOGUE-MANIFEST.md) includes 22 new Tanglish lines and optional English translations. Voice acting remains outstanding. The effects are synthesized locally.

## Verification

[Authoring](Phase2E-Evidence/Author.txt) visited 288 game packages with zero missing hard dependencies. The Windows Development cook processed 915 packages with zero cook errors or warnings. See [audit](Phase2E-Evidence/Audit.txt), [test procedure](TEST-PLAN.md) and [source hashes](Phase2E-Evidence/SourceHashes.json).

| Run | Coverage |
|---|---|
| [Prototype](Phase2E-Evidence/Prototype.txt), [Cast](Phase2E-Evidence/Cast.txt), [Iravu](Phase2E-Evidence/Baseline.txt) | 77, 58 and 49 passing checks respectively on the earlier routes |
| [Initial editor walk](Phase2E-Evidence/Walk.txt) and [restore](Phase2E-Evidence/Recover.txt) | 57 and 7 passes. Seed 1998 drew Dogs and Steps. |
| [First Windows walk](Phase2E-Evidence/FirstWalk.txt) | 57 passes through the decision before refining companion placement. Seed 4071 drew Dogs, Vanish and Steel. |
| [Final editor still suite](Phase2E-Evidence/Test.txt) | 90 passes. Seed 870312 drew Dogs, Wall and Steel. Both final conversation spacing and unavailable prompt checks passed. |
| [Final Windows walk](Phase2E-Evidence/StandaloneWalk.txt) and [restore](Phase2E-Evidence/StandaloneRecover.txt) | 59 and 7 passes. Seed 4071 again drew Dogs, Vanish and Steel. No required beat waited for a draw. |
| [Final packaged capture](Phase2E-Evidence/StandaloneTake.txt) | Six checks. [Watch the 45-second player view](Phase2E-Evidence/StandaloneKitchen.mp4) with stereo game sound. The automated late-game fixture ran at 58.71 FPS with recording. The source sampled about 17.38 frames/s. |

The earlier image review caught Mani crossing the window and hiding Selva. He now turns in place during apparitions and stands beside the kitchen corner. Timed listening, the chair and the rush hide unusable interaction prompts. The stare test traces to the pane because the exterior mesh sits beyond collision. The late-return fixture moves the hint deadline with its simulated jump in time, then waits for an admitted event. Directly activated test effects exercise presentation, interruption and cleanup. Only the walk and scheduler checks demonstrate actual admission. Seed replay controls the candidate set and advances simulated history. It cannot predict a free player's route.

[Editor](Phase2E-Evidence/Study.txt) and [packaged](Phase2E-Evidence/StandaloneStudy.txt) director probes passed **54 checks each**. In each case the first two barks were 420.1 cm away and the third came from 52 cm behind the player. Both studies tested seeds 1998, 4071 and 870312 with two matching 12-draw traces per seed. Both selected Approach in the delayed-return setup. That probe advances time, rearms the major rule for a fresh scenario and fixes the test viewpoint. Repeated apparition tests in the log are independent setups.

### Evidence guide

| Scene | Evidence |
|---|---|
| Clues after death | [Ravi marked](Phase2E-Evidence/Photo.jpg) and [headline](Phase2E-Evidence/Warning.jpg) |
| Mani and Selva | [Following](Phase2E-Evidence/Follow.jpg), [kitchen](Phase2E-Evidence/Corner.jpg), [late return](Phase2E-Evidence/Return.jpg) |
| Chair and reassurance | [Chair entering](Phase2E-Evidence/Slide.jpg), [scream](Phase2E-Evidence/Scream.jpg), [listening](Phase2E-Evidence/Comfort.jpg), [water](Phase2E-Evidence/Water.jpg), [decision](Phase2E-Evidence/Decision.jpg) |
| Bark positions and seeded decisions | [Editor probe](Phase2E-Evidence/Study.txt), [Windows probe](Phase2E-Evidence/StandaloneStudy.txt), [third bark overlay](Phase2E-Evidence/Spatial.jpg) |
| Observation | [Window](Phase2E-Evidence/Window.jpg), [stare](Phase2E-Evidence/Stare.jpg), [relocated tin](Phase2E-Evidence/Displaced.jpg), [developer overlay](Phase2E-Evidence/Debug.jpg) |
| Visitor | [Quiet](Phase2E-Evidence/Quiet.jpg), [appearance](Phase2E-Evidence/Visitor.jpg), [approach](Phase2E-Evidence/Approach.jpg), [reduced mode](Phase2E-Evidence/ReducedRush.jpg), [return of light](Phase2E-Evidence/Restored.jpg) |

## Limits and human acceptance

* Check game feel with a mouse in a foreground window. Confirm subtitle timing, clue readability, the water prompt, awareness of the chair from other rooms, fear pacing on slow routes and whether a player can infer the stopping point.
* Review Chennai Tamil with native speakers. Listen to the spatial mix with headphones and speakers, particularly the near bark, scream, thunder, silence and return. The null-mixer argument and gain checks do not establish the listening experience.
* The final editor Test counted 6,031 positive character sweep samples. The first occurred in the ritual retreat near (393, 76). This counts frames with a contact, including repeats. The dinner clearance assertion passed earlier. Walk has these probes disabled, so its zero contacts cannot establish clearance. The actual player route stayed traversable.
* Inspect elbows, feet and chair crossings. Nonblocking actors can overlap. The girl uses a tilted glide, the cup handoff is conveyed by interaction, sound and captions, and the route logic is specific to this apartment. No full-body contact solve or general navigation mesh was added.
* Verify the reduced mode, peripheral visibility, fast turns, extreme field of view, multiple graphics presets, saving during a rush or slide and resuming while carrying water. Automated fixture coverage is narrower than all possible play orders.

## Disk and recovery

The local Windows stage occupied about 1.11 GiB before the raw movie cache. The packaged and editor viewport caches were compressed in place with NTFS. Free space measured 16.71 GiB immediately after the Windows take and 17.85 GiB after compression, before the final Git objects. The shipping package was outside scope. Reuse the last successful cook with the optional `-ReuseCook` switch only for a code-only restage with the same cooked assets. The final Windows build reused the validated cook.


Local branch `production/phase-2e`. The original `phase2d-iravu` and the recovery tag `phase2e-start` both point to `22e6ef12b06d44e770ad76a1ac1137381fd478bf`. Initial implementation commit `413c0a555cb74c3674a985db18b10b318af0c989`. The staging and QA revision is `e08f071f1a3d0bd6b2f871d40015c364276e25a0`. The delivery tag is `phase2e-osai`. No push. No changes to D:\Main01. **₹0 spent.**
