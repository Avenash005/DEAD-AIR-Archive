# Test gates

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
