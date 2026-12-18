# Device QA — WARBLE v2

Prerequisite: a verified open-xy development firmware, including this machine and the existing collection. Use a fresh build folder and preserve existing layout. No device operation is performed by this source archive.

- [ ] Boot; select WARBLE on FX I and FX II, then open M1. No hang, exception or missing artwork; left trace is blue and right trace light grey, native header unchanged.
- [ ] Confirm page 1 labels and 50% defaults; press any encoder to switch to page 2 and verify its default values (2.0 Hz, 30 Hz, 50%, 50%). Press again; pages switch together.
- [ ] Send a sustained sound at 100% to WARBLE only. Listen for modulation; turn MIX 0, 50, 100. No independent dry signal at full send; zero MIX retains fixed delay, not pitch warble.
- [ ] With SURGE, DRIFT and FLUTTER zero, vary WOW and WOW RATE (0.1–6.0 Hz). Check smooth extremes, including no static.
- [ ] With WOW zero, verify independent DRIFT. At WOW/DRIFT 100%, visually confirm the slow baseline remains pronounced.
- [ ] With WOW/DRIFT zero, vary FLUTTER and FLUT HZ (1–40 Hz). Confirm audio response and no scope clearing around 25 Hz.
- [ ] Use headphones; compare STEREO 0 and 100 on a mono sustained source. At zero the traces coincide; at high width they separate. Original stereo remains stereo.
- [ ] Turn all encoders repeatedly while playing; no graphical spikes, freezes, note-dependent resets or audio glitches.
- [ ] Silence input and switch the two sends between effects; no stale scratch noise, no cross-send scope or audio leakage.
- [ ] Save a project with distinct settings on each send and reopen; all eight values recall correctly.
- [ ] Run the SDK's hardware profiling workflow, record average and peak percentages and verify sustained multi-track operation. No inferred CPU percentage from host testing.
