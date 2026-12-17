# DEAD AIR | Phase 2D | PARTIAL

The playable slice runs from apartment arrival to the discovery that both doors are locked. The all-male cast, ordered story, persistent damage and ending are implemented. Performance, authored motion, sound and human acceptance have open issues. Production stops before Phase 2E.

## Launch

From D:\Main001 in Command Prompt, run `Play-Phase2D.cmd standalone` for the staged Windows Development build. Keep the whole `Saved\Phase2D\CastStage\Windows` directory together. It is local and ignored by Git. Double-click [Play-Phase2D.cmd](../../Play-Phase2D.cmd) to play via UE 5.9 instead. Both select `/Game/Ritual/L_Iravu`. The default project map is unchanged. Launch a fresh process to pick up this module.

For a source checkout, fetch Git LFS media, install the UE C++ prerequisites and set DEADAIR_UE_ROOT if needed. The default local path is D:\Unreal Engine Properties\UE_5.9. Build the editor module using the launcher first. To stage again, run `powershell.exe -NoProfile -ExecutionPolicy Bypass -File Tools\Phase2D\retry.ps1` from the project root. The script checks for 20 GiB before starting and stops below 17 GiB.

### Player controls

Press Enter to start. Move with WASD, look with the mouse and interact with E. F wraps the cut finger. I inspects it. Esc opens settings, arrows change values and Enter saves. F5 saves, F9 reloads and R starts again. Use F9 after Enter to continue a saved game. Saves are separate from Phase 2C.

Ask Mani for work, rinse and chop the vegetables, then open the bedroom. The first-aid box is on the quilt at the foot of the bed. Bring Ravi the charger beside the paper, get the kitchen plates and serve at the mat. Look down when Ravi asks for your finger. Press E on the board. After the cut to darkness, F retrieves and lights the pocket lighter. Press F again to extinguish or relight it. Follow the sounds into the passage beyond the TV. Watch Ravi. Look around after the impact. Try the front door and Arun's bedroom in either order. The photograph and paper are optional. Mani's final line confirms the end of the slice. There is no end banner.

## Cast and story

The Phase 2C companion was female. The new working name is Mani. A new male model, clothing, haircut, moustache, original rig export, group print, prompts, pronouns and male recording cues replace that identity in Iravu. The historical maps and their hidden interaction names remain intact. [The Unreal lineup](Phase2D-Evidence/Lineup.jpg) shows Karthik, Arun, Selva, Ravi and Mani from left to right. [Cast checks](Phase2D-Evidence/Audit.txt) match the five loaded meshes and voice reservations. The later apparition and entity never appear.

[Choreography](RITUAL-CHOREOGRAPHY.md) gives stage durations and recovery details. The group eats and jokes, discusses the block and a fatal fall, clears the mat, then asks questions. The pointer moves alone. The board spins, three friends retreat, objects rise, a plate breaks and a burnt arrow selects Ravi. The four-second return to normal ends in a power cut. The CRT stays on. After the search, Ravi's dance stops in thunder. An unseen force pulls him into the hall. The body and stain persist. The five-person print and newspaper change separately when out of view. The first death and both locks are the last events.

## Evidence

[Continuous game take with stereo mix](Phase2D-Evidence/Ritual.mp4) runs from the clearing of the mat through the aftermath. The camera belongs to the first-person pawn. QA steers aim and movement. No showcase cuts or pawn teleports occur within this excerpt. The recording uses 320 timestamped 1080p samples, repeated to 1,540 H.264 frames at 24 FPS. The effective visual rate is about five samples per second. The 48 kHz stereo mix lasts 64.149 seconds. [Decode and peak](Phase2D-Evidence/Take.txt) and [run log](Phase2D-Evidence/Record.txt) document the take. Review timing in live play.

| Event | In-engine stills |
|---|---|
| Gathering | [Dinner](Phase2D-Evidence/Dinner.jpg), [board](Phase2D-Evidence/Board.jpg), [contact](Phase2D-Evidence/Touch.jpg), [retreat](Phase2D-Evidence/Retreat.jpg) |
| Disturbance | [Floating utensils](Phase2D-Evidence/Flight.jpg), [fire](Phase2D-Evidence/Fire.jpg), [arrow](Phase2D-Evidence/Arrow.jpg), [relief](Phase2D-Evidence/Relief.jpg) |
| Search | [Blackout](Phase2D-Evidence/Blackout.jpg), [lighter](Phase2D-Evidence/Lighter.jpg), [dance](Phase2D-Evidence/Dance.jpg) |
| Death | [Drag](Phase2D-Evidence/Drag.jpg), [aftermath](Phase2D-Evidence/Aftermath.jpg) |
| Discovery | [Ravi marked](Phase2D-Evidence/Photo.jpg), [changed headline](Phase2D-Evidence/Warning.jpg), [bedroom](Phase2D-Evidence/Bedroom.jpg), [entrance](Phase2D-Evidence/Locked.jpg) |

## Verification

[Authoring](Phase2D-Evidence/Author.txt) checked 262 dependencies with no missing hard references. [Lineup](Phase2D-Evidence/Lineup.txt) loaded five full rigs and the hands. [Walk](Phase2D-Evidence/Walk.txt) passed 49 checks using movement input, aim and key presses. It traverses the whole game without stage commands or positioning fixtures. Normal dinner seating still moves the pawn. [Prototype](Phase2D-Evidence/Prototype.txt) passed 77 checks through stage 5. [Record](Phase2D-Evidence/Record.txt) passed 67 checks. Test and Record use repositioning for some opening and inspection views and call interaction handlers directly at several opening steps. Walk is the traversal test.

[Standalone walk](Phase2D-Evidence/StandaloneWalk.txt) passed 49 checks in the staged Main01 executable. A [second launch](Phase2D-Evidence/StandaloneRecover.txt) passed four checks for the locks, lighter, clues and death with damage intact. It averaged 83.75 FPS over the route. The ritual averaged 70.13 FPS with a 12.10 FPS 1% low. The full-route worst frame measured 294.79 ms near startup. Audio buffer underruns occurred in the offscreen test. These results leave frame pacing and playback quality open.

[Opening regression](Phase2D-Evidence/CastRegression.txt) passed 58 checks on L_Kootam. All 80 [Iravu tests](Phase2D-Evidence/Test.txt) passed. They cover the ordinary opening, reduced flashes, witness timing, both physical clues and locks. [Editor recovery](Phase2D-Evidence/Recover.txt) passed four checks after reloading the locked ending. [Audit](Phase2D-Evidence/Audit.txt) checks ordered stage transitions, relief timing, the HUD branch, current roster and prior map integrity. The story threshold is 4.000 seconds. The standalone estimate from logged float ages and residuals is 4.000033 seconds. Actual presentation is frame-quantized.

Initial inspection caught the cross on Arun and the warning under the visible news sheet. Reversing the wall-space order and changing the printed material fixed both. The first path to the dressing was obstructed by the bed, chair and open door. The new map moves that chair and puts the box in reach. Updated dialogue and the continuous run cover this change.

[Packaging](Phase2D-Evidence/Package.txt) completed in 152.98 seconds with 893 cooked packages and none remaining. [Performance and storage](PHASE-2D-PERFORMANCE.md) reports measured frame times, build size and limitations. Only Windows Development was produced. Shipping, installer and clean-machine testing remain outstanding.

## Known limits and human review

- The poses are procedural. Fingers and the lighter grip can float, elbows can intersect legs, feet can slide, and a player can intersect the nonblocking actors. The drag passes very close to the viewer. Distant Ravi can be visible against the window before the player reaches the passage.
- Kinematic throws, a mesh swap, pooled flame meshes, a simple stain and synthesized reactions stand in for finished effects. The CRT uses a still programme and a short signal loss. The current companion can call attention to clues from a distance. Review whether his staging makes the call clear.
- [56 dialogue cues](DIALOGUE-MANIFEST.md) have text and direction only. No voice actor recordings. Have Chennai speakers review register, timing and period details. Check laughter, sudden silence, thunder and the lighter on speakers and headphones.
- Play blind with English off, reduced flashes and alternate FOVs. Review player comfort and visibility in darkness. Test interruption at each transition, looking away during the drag, both lock orders and both clue sightlines. Scripted passes cover selected cases. Human play and exhaustive interruption testing remain pending.

## Recovery

Branch `production/phase-2d`. Recovery tag `phase2d-start` and `phase2c-cast` both identify `2fbad82a126c1edfac4b6d9c653ec67f5df022df`. Final evidence tag `phase2d-iravu`. Playable implementation checkpoint `901c1d3d6b229da58a946f5cf05a529620089abd`. Prior tracked maps and Config match the recovery point. The original untracked root utilities were left alone. All production changes are in D:\Main001. No purchases or voice services. Total spent ₹0.
