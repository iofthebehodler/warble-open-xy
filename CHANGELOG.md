# Changelog

## v2 — development

- Restored WARBLE's original blue left-channel and light grey right-channel pitch traces, retaining the native parameter header.
- Incorporated the Blackfin 32-bit pointer compatibility correction from the working v1 hardware build.
- No changes to DSP, parameter mapping, scope timebase or effect ID.
- All three host tests passed; color and revision-bound hardware profiling are pending.

## v1 — development

- Ported the OP-1 Field v20 wow, flutter, drift, surge, stereo and modulation-intensity DSP.
- Native eight-control page switching and independent stereo send instances.
- Live pitch scope, fixed 86.13 Hz sampling and 128 points per channel.
- SDK preview and host tests passed. The pointer-corrected Blackfin build was installed and reported working on OP-XY OS 1.2.1.
