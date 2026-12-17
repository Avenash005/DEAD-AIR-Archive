# DEAD AIR | Phase 2C | PARTIAL

The new opening runs through dinner with four rigged friends and Karthik's first-person hands. Automated progression, new-process checkpoint restoration and the sampled navigation checks passed. The motion still needs human direction. The tests do not establish production-ready animation or sustained 60 FPS. This phase ends before the ritual.

## Launch

From a Windows checkout with Git LFS content, double-click [Play-Phase2C.cmd](../../Play-Phase2C.cmd) in the project root. This uses UE 5.9 game mode and the explicit map `/Game/Cast/L_Kootam`. Set DEADAIR_UE_ROOT to the installation directory if discovery fails. A source checkout needs the UE C++ build prerequisites. The final local editor module is UnrealEditor-Main01-0217.dll. Start a fresh instance so an older open editor does not keep the previous code.

For the local standalone build, open Command Prompt in the project root and run `Play-Phase2C.cmd standalone`. Keep the complete Saved/Phase2C/CastStage/Windows directory together. The development stage is local and excluded from Git. On another checkout, build the editor module first, then run `powershell -NoProfile -ExecutionPolicy Bypass -File Tools/Phase2C/retry.ps1` to recreate the stage before using the standalone option. The script enforces a 16-minute limit and a 17 GiB free-space cutoff. Avoid launching the executable without the map argument because the project default map remains unchanged.

Press Enter and walk forward with WASD. Look with the mouse and interact with E. Ask Meena for work, rinse the vegetables and use the board. Open the bedroom, take a dressing and wrap with F. Use I to inspect the hand. Bring Ravi the coiled charger beside the paper, take the plates from the kitchen and set the mat by the TV once Arun settles. Talk to Selva by the window and inspect the group photo along the way. Esc opens settings. Arrow keys adjust them and Enter saves. F5 saves the evening, F9 restores and R starts over. The Cast map uses Kootam_Evening_v1, separate from Kootam_QA_v1 and earlier story saves. Existing preferences carry over.

## What changed

- [Asset manifest](CHARACTER-ASSET-MANIFEST.md) lists the shared skeleton and atlas, four NPCs, Karthik and his separate wrist rig. Original Blender sources, six FBXs, texture sources, geometry counts and voice cues live under ArtSource/Phase2C. Content/Cast adds 14 packages, including the opening, L_Rehearsal, two skeletons, six skeletal meshes, two materials and two textures. The evening apartment and underlying interactions are reused.
- [Animation library](ANIMATION-LIBRARY.md) describes FFriends and FFriendRig, the procedural pose system, authored routes, ordinary behaviour, defensive poses and isolated tests. Friends.cpp/.h, Home.cpp/.h, Broadcast.h and HomeQA.cpp integrate the rigs and development checks. Prior rigid meshes remain hidden interaction anchors on the new map.
- [21-line dialogue manifest](DIALOGUE-MANIFEST.md) preserves the established Tanglish and optional English captions. Text drives head, pupil and mouth cues. No verified cast recording or authorized Chennai Tamil voice set was available. Phase 4 recording and direction remain open.
- Tools/Phase2C contains authoring, simulation launch, packaging, recording-sheet and evidence scripts. The [AI ledger](AI-CONTRIBUTION-LEDGER.md) and [asset rights record](ASSET-LICENSES.md) describe generation and reuse. No online AI calls, supernatural encounters, new music, deaths or ritual were added to the opening.

## Visual evidence

[Unreal lineup](Phase2C-Evidence/Lineup.jpg) · [Group photo](Phase2C-Evidence/04-photo.jpg) · [Cooking](Phase2C-Evidence/06-kitchen.jpg) · [Bandage](Phase2C-Evidence/Bandage.jpg) · [Sleeping](Phase2C-Evidence/09-sleep.jpg) · [Dinner](Phase2C-Evidence/13-dinner.jpg)

| Capture | What to look for |
|---|---|
| [Full opening](Phase2C-Evidence/Opening.mp4) | 45.21 s of automated play with real stereo mix. Entry, preparation, injury, bedroom, phone charger, plates and dinner. The first viewport image holds for about 6.6 s during startup. |
| [Ordinary animation showcase](Phase2C-Evidence/Showcase.mp4) | 22.63 s edited from that take. Watch the turns, sleep transition and seated gestures. |
| [Cooking interaction](Phase2C-Evidence/Cooking.mp4) | 4.71 s excerpt from the kitchen. |
| [Companion movement](Phase2C-Evidence/Companion.mp4) | 9.08 s excerpt of Meena crossing the hall and settling into dinner. |
| [Rehearsal](Phase2C-Evidence/Rehearsal.mp4) | 12.38 s silent low-light study. Development camera and scripted abnormal poses only. |

All five 1080p files decoded end to end. The opening uses 385 timestamped viewport captures and a 45.23 s game mix. Rehearsal uses 50 captured stills. Encoding at 24 FPS repeats source frames. The scripted route moves the pawn for some legs and repositions it for others. Camera cuts and abbreviated captions limit subjective review. The individual front, side and wire views in the asset manifest are generated from mesh data, separate from the Unreal screenshots.

## Verification

| Evidence | Outcome |
|---|---|
| [Map authoring](Phase2C-Evidence/Author.txt) and [lineup](Phase2C-Evidence/Lineup.txt) | 242 packages visited, zero missing in the hard-reference walk. Explicitly saving generated skeletons fixed a persistence issue. Fresh runtime loaded all six meshes with the expected bone counts. |
| [Opening](Phase2C-Evidence/Test.txt) | 53 checks passed. Includes picture save/load, sensitivity, volume and subtitle controls, optional subjects, early and repeated actions, cooking, the accident, bedroom access, bandage restoration, short follow, charger, serving and three eating NPCs. |
| [Checkpoint](Phase2C-Evidence/Resume.txt) | Three checks passed across process launch, restart and restore. |
| [Movement](Phase2C-Evidence/Route.txt) | 58 checks passed through dinner, including eight player movement legs. A separate development sweep initially caught a kitchen jamb. Moving the approach to the opening centre produced zero sampled contacts in the corrected Test run. The interrupted test that crossed a system pause is excluded. |
| [Recorded path](Phase2C-Evidence/Record.txt) | 43 checks passed, ending with four places and the group seated. No visible task list. |
| [Rehearsal](Phase2C-Evidence/Lab.txt) | Studio loaded, ran through the low-light sequence and exited with zero test errors. Character pose quality needs review. |
| [Prototype](Phase2C-Evidence/Prototype.txt) and [Marina](Phase2C-Evidence/Marina.txt) | The old observation puzzle reached stage 5 with zero errors. Mouse yaw and pitch both measured 48 degrees at each requested cap. Marina passed 49 checks through dinner after system memory recovered. Git comparisons against phase2b-evening found no differences under Config or the earlier prototype, Home and Marina content paths. |

[Performance and frame-time report](PHASE-2C-PERFORMANCE.md) covers the 103.85 FPS AC average, 37.42 FPS 1% low, 42.07 ms maximum and the mixed-power outlier. One-second machine-wide usage peaked at 2,894 MiB during the AC route. Timed C++ regions averaged 119.50 µs for poses and 15.26 µs for behaviour and positioning. The estimated mean GPU difference was 0.456 ms. Cross-run variation prevents precise attribution.

## Windows packaging

The earlier cook stopped at the seven-minute budget while shader work was still active, with memory warnings and 177 packages pending. The [retry log](Phase2C-Evidence/UAT.txt) shows that Unreal rejected incremental reuse of those cooked packages because global settings differed. It reused the previous executable, cooked all 851 packages and completed staging in 399.18 s. The [Phase 2B staged executable](Phase2C-Evidence/Packaged.txt) passed 49 checks and reached dinner at 89.29 FPS average.

Phase 2C Win64 Development compilation succeeded. [BuildCookRun](Phase2C-Evidence/CastUAT.txt) found the previous 851 packages, accepted incremental reuse and completed 863 packages with zero remaining in 172.14 s including build and stage. [Standalone route](Phase2C-Evidence/CastPackaged.txt) launched the staged Main01 executable offscreen with the explicit map URL, loaded the new cast and passed 58 checks through dinner. It exited 0. The packaged sample averaged 86.02 FPS with 32.92 FPS for the 1% low and a 69.50 ms maximum. This is a local Development build. Shipping, installer, clean-machine and human input validation are pending.

## Limits and human review

- Check the cook's utensil contact, angular shoulders, cross-legged foot placement, hand scale, moving between furniture and the approach to the bed. The last bedding transition still slides and body sections can intersect. Rehearsal approximates covering the face. No authored IK, per-finger grip or lip synchronization.
- The short follow stays in the kitchen lane. Character bodies are nonblocking so the player may overlap them. The clearance test samples authored routes. It does not prove general navigation, obstruction recovery or comfortable spacing in all positions.
- Play from the doorstep without directions, check hints without captions, then replay at different FOVs with captions and reduced flashes. Review Tamil register and character personalities with local speakers. Test on a second Windows machine before distribution.
- The isolated map is a pose and camera test. Its low capture rate and fixed viewpoint cannot establish cinematic quality. No Phase 2D work has begun.

## Recovery and resources

Branch `production/phase-2c`. The prior playable map remains at `phase2b-evening` and `phase2c-start`, both 17497e0a906aee3d577ca6c925e28d0cc101281c. The cast implementation and initial evidence are in c2fde74dd7d338ae9a893a94aabafcab71421bcf. The completed report and evidence checkpoint is tagged `phase2c-cast`. Keep the LFS objects. No changes were made to the other project or unrelated applications.

₹0 spent. The new Unreal content totals 4,223,861 bytes. Editable art, exports and recording data total 862,918 bytes. The 42 evidence files total 67,544,041 bytes. The verified full recording was retained after removing 385 temporary BGRA frames, reclaiming about 2.97 GiB. The new development stage totals 1,183,876,831 bytes across 52 files. The earlier Windows stage remains separate. Approximately 21 GiB remained free after staging.
