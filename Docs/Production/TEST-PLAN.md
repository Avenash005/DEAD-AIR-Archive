# Test gates

## Phase 4A | Windows Development

Run from D:\Main001. For local PowerShell scripts use `powershell.exe -NoProfile -ExecutionPolicy Bypass -File` followed by the script path and arguments. Keep at least 15 GiB free. Existing earlier builds supply the independent comparison executable and older map cooks.

1. Preserve `phase4a-start`. With the 2H FinalAir.exe use `Tools\Phase4A\run.ps1 Gallery -Before` and repeat with Presets, Test, Wake, Probe and Study. Verify the ten LOOK rows match after capture. Keep both builds and the user's saves separate.
2. For changed materials run `Tools\Phase4A\author.ps1` and `Tools\Phase4A\build.ps1`. For C++ alone on a populated stage use `build.ps1 -CodeOnly`. Run `Tools\Phase4A\dependencies.ps1` and require all five graphs plus the map graph. Check shader compilation, bindings, asserts and the executable hash.
3. Run `Tools\Phase4A\verify.ps1` for the unrecorded walk, effect tests, recording, fixed scenes, three pictures, eight restored scenes, 16:10 check, fresh-process recovery matrix and story fixtures. Use `-UseWalk` only with a completed walk and its proof saves. Run `Tools\Phase4A\regression.ps1` separately for earlier maps. Exclude other runs and recording from timings.
4. Run `Tools\Phase4A\run.ps1 Costs -Profile` separately, then `python Tools/Phase4A/evidence.py walk perf profile film gallery audit`. Require an end marker without failures, correct stages on reload, agreement between saved camera poses across presets, a decodable recording and working local links. Check the sample rate and longest gap. Inspect every wall time above 100 ms against nearby thread, GPU, collection, loading and pipeline messages.
5. Use the [short review route](DISTORTED-REALITY-DESIGN.md) on the target display. Check the lighter against a wall and down the hall, contact around the chair, note, paper and photo, frame stability, visibility through the bars, attack and white doorway. Compare the saved presets with all four effects at zero, reduced motion, subtitles off, both FOV limits and different audio gains. Test speaker output and manual F5/F9. Record human findings separately from scripted assertions.

## Earlier test gates

Start clean and walk across the threshold. Check that only relevant verbs appear. Try first aid and plates early. Revisit completed interactions and read the paper and photograph. Test the charger before and after kitchen work. Follow the cook's request, prepare vegetables, open the bedroom, retrieve and apply the bandage. Verify persistence after restore and fresh restart. Watch Arun reach bed and the others sit around four plates. No supernatural event or objective list may appear.

Exercise input gain, pause, subtitle visibility, audio settings and recovery. Use real view traces and movement when possible. Separate repositioned test steps from continuous navigation. Inspect rendered images for intersections. Measure 1080p outside capture, monitor machine GPU usage and free space, and compare original packages against phase2a-start. Report errors, missing dependencies, skipped cases and packaging limits.

Human acceptance requires blind navigation, Chennai language and period review, audio on speakers and headphones, comfort and collision testing. Later test all canonical timings with saved seeds and recovery during each chapter.

## Iravu acceptance

Use Tools/Phase2D/launch.ps1 with Lineup, Test, Recover, Walk and Record. Recover needs a completed QA save. Test exercises opening misuse and a bandage reload, reduced flashes, the dialogue, pointer, retreat, plate, selection, relief clock, lighting, lighter toggles, interrupted observation, damaged props, photo placement, newspaper material and the two locks. Walk uses movement input and interaction keys. Record writes the stereo game mix and viewport frames. The staged Development executable uses Tools/Phase2D/standalone.ps1.

Human checks still required include approaching the hall backwards, standing near Ravi during the drag, testing both orders of doors, turning away from the paper and photo separately, pausing and reloading at every transition, navigating with no English captions, and checking lamp range and comfort at different FOVs. Review whether the jokes and pauses feel natural with Chennai speakers. Compare stereo on headphones and speakers. Confirm readability without exposure adjustment.

## Phase 2E | Osai

From the project root run powershell.exe -NoProfile -ExecutionPolicy Bypass -File Tools\Phase2E\launch.ps1 with a mode from the table. Use standalone.ps1 with Walk, Recover, Study and Take for the Windows stage. Run Recover immediately after a successful Walk. Each writes a log under Saved/Phase2E.

| Mode | Coverage |
|---|---|
| Walk -Baseline | Original Iravu through both locks with updated timing counters |
| Walk -Seed 1998 | Continuous movement and inputs, no recording, quick arrival and delayed exploration, approach, water and decision |
| Recover | New process with persisted chair, counters, damage, lighter, clues and final chapter |
| Study | Post-lock fixtures, seeded repeats, history, cooldowns, barking, focus, missed clues, window, stare, corridor and hall rush, protected prop checks, three chair positions, staying nearby, delayed return after a live scheduler draw and companion spacing |
| Test | Interaction fixtures and still captures before and after the locks |
| Take | Late exploration fixture with timestamped player camera and submix capture |

Use python Tools/Phase2E/evidence.py save after Test and Study. Run python Tools/Phase2E/evidence.py film for editor footage or add standalone for the Windows capture. The latter reads raw frames and WAV output from the local stage. Repackaging can clear that cache. Run python Tools/Phase2E/audit.py after collecting the required logs. The HTML index uses local files and requires no server.

Repeat with other seeds and move slowly away from the corner. In person try both door orders, stare at clues during the death, save mid-slide, reload during darkness and while carrying water, approach Selva with the lighter off and retest after changing subtitle, reduced flash, volume and picture settings. Listen on headphones and speakers. Check that footsteps, thunder, knocking and the close bark are distinguishable. Confirm that a player who misses the chair sees the change and understands Mani without a marker. Verify the same checkpoints on a fresh checkout after fetching LFS objects. Review [measured coverage](PHASE-2E-REPORT.md) before signing off.

## Phase 2F | Minsaram

Run Tools/Phase2F/regression.ps1 for the older prototype, cast and two narrative routes. Use launch.ps1 Probe for accelerated input from the telephone, Test for opening fixtures, controls, contacts and stills, and Study for director replays. The quick fixture uses time dilation. Use retry.ps1 for the guarded Development package. Run standalone.ps1 Walk before Recover or Recall. Walk starts at the landing. It tries the drawer early, repeats the phone, waits during the search, attempts premature restoration, returns to the kitchen, inspects the photograph and restores power.

Use standalone.ps1 Recall -Beat N for 90 (dinner), 0 through 15 (beat entries) and 91 (after the unseen transition). Run standalone.ps1 Study and Take separately. Use python Tools/Phase2F/evidence.py film standalone and python Tools/Phase2F/evidence.py save, then python Tools/Phase2F/audit.py. Review [the report](PHASE-2F-REPORT.md) for availability. Reject any FAIL line even if the exit status is zero. Human checks should include hearing the disconnect, looking directly at the photograph, ignoring the clues, approaching the kitchen from different angles, turning the lighter off, and saving mid-sentence with English disabled.

## Phase 2G | Arun at the door

Run Tools/Phase2G/build.ps1 and standalone.ps1 Walk with seed 4071 before recovery.ps1 and standalone.ps1 Recover. Inspect LINE and WAKE order, missed-set call, restored control, markings and terminal count. Reject missing end markers and FAIL lines. Use Probe for reduced mode, Take for recording, Study for director replays, Test for the fixed-step 1080p settings suite and regression.ps1 for earlier cooks. Fixed-step regressions provide no performance data.

In person ignore the set for 24 seconds, stare at the photo, stand in the bedroom swing, walk in front of Arun and remain behind the kitchen chair. F5 mid-turn, mid-throw and just before the clink. F9 and verify a single prop and remaining line. Check all picture presets, flash modes, FOV and mouse gain extremes, English off and scare gain zero. Verify the entrance stays locked and approaching Arun cannot advance the story. Listen on speakers and headphones.

## Phase 2H | Final blackout

Run from D:\Main001 with Unreal Engine 5.9 installed and the existing Line stage present. For each PowerShell script use powershell.exe -NoProfile -ExecutionPolicy Bypass -File followed by the script path and arguments. Keep 15 GiB free. The full recording needs an additional 10 GiB available before launch.

1. Tools\Phase2H\incoming.ps1 Walk checks the preserved Wake executable. Tools\Phase2H\build.ps1 compiles Development and adds FinalAir.exe beside it. Tools\Phase2H\dependencies.ps1 reads the Line registry graph. Verify the earlier maps against phase2h-start.
2. Use Tools\Phase2H\standalone.ps1 Walk for the unrecorded traversal, then Recover and Tools\Phase2H\recovery.ps1. Reject any failure, missing end marker, missing saved beat, missing binding, fatal error, unexpected mark or premature return. IDs 201–217 run from the approach blackout to credits. IDs 100–118 cover the earlier episode. IDs 90, 5, 6, 7, 91 and 14 cover the note, call, discovery and repair.
3. Use standalone.ps1 Probe for reduced motion, a near approach facing away, premature F, delayed attention and a repositioned photo inspection. Use Study for earlier optional events and Test for 1080p interaction, settings and full fixed-step fixtures. Run Tools\Phase2H\regression.ps1 against the earlier cooks.
4. Use standalone.ps1 Take and standalone.ps1 Walk -FullFilm separately. Run python Tools/Phase2H/evidence.py film and python Tools/Phase2H/evidence.py film full, then python Tools/Phase2H/evidence.py save, python Tools/Phase2H/audio_check.py and python Tools/Phase2H/audit.py. The local gallery generator is Tools/Phase2H/gallery.py. Inspect actual frames and capture intervals.
5. In person, approach from the kitchen, side passage and bedroom. Wait close to Arun during his second line. Try looking up, leaving during the reveal, cycling F, holding forward at the jamb and returning after a long detour. Check the player's ability to notice the fourth mark without an instruction. Test mouse smoothing, both FOV extremes, English off, reduced motion and zero scare volume. Review the sound gap, exterior cut and screen comfort on real equipment.
6. Use F5 and F9 before and during the strike, fourth mark, door arc, slam, breath, flight, resident gathering, turn and credits. Pause and resume. Confirm one figure and one irreversible transition. Verify the four credits actions, the separate completion snapshot and a clean new arrival on the landing. Human sign-off remains pending.
