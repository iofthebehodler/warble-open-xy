# WARBLE — OP-XY

Wow & flutter pitch modulation with granular speed / depth / drift controls, stereo movement and realtime visual feedback. WARBLE is a community send effect for the OP-XY running Open-XY.

**Development version v2** — v1 compiled and was reported working on OP-XY OS 1.2.1. The v2 source restores the original blue/grey traces; on-device v2 color verification and revision-bound CPU profiling are pending. Not yet in the Open-XY catalog.

Derived from iofthebehodler's [WARBLE v20 for OP-1 Field](https://github.com/iofthebehodler/warble-open-field).

## Playing

Select WARBLE on either send effect track (FX I or FX II), open its M1 page and turn up that send on a source track. For the original fully processed sound, set the send to 100%, leave the other send at zero, and use a neutral send filter. WARBLE declares fixed Dry=0 so a fully sent source has no parallel dry signal. Lower send amounts preserve some dry path in the OP-XY mixer; MIX inside WARBLE is always modulation intensity, not wet/dry blending.

| Encoder | Page 1 | Page 2 |
|---|---|---|
| 1 | WOW 0–100%, default 50% | WOW RATE 0.1–6.0 Hz, default 2.0 Hz |
| 2 | FLUTTER 0–100%, default 50% | FLUT HZ 1–40 Hz, default 30 Hz |
| 3 | DRIFT 0–100%, default 50% | SURGE 0–100%, default 50% |
| 4 | MIX 0–100%, default 50% | STEREO 0–100%, default 50% |

Press any encoder to switch the complete parameter page. Shift retains the OP-XY's normal finer editing; rates and percent settings are mapped to the discrete v20 ranges. All eight values use stock effect parameter slots and persistence (device recall still to be checked). The first four have native send LFO destinations. The native FX header limits titles to eight characters, so the flutter-rate caption is FLUT HZ.

WOW is periodic pitch variation; FLUTTER is the faster oscillator; DRIFT shifts the pitch center at one quarter of WOW RATE (0.05 Hz minimum); SURGE randomizes the main WOW trajectory. STEREO introduces left/right phase and random-motion differences without narrowing existing stereo at zero. MIX scales excursions together; zero has a short fixed 64-frame delay. Very slow and deep modulation may have audible latency, as in the OP-1 version.

The scope displays the measured pitch-motion contributions from the audio callback, not the audio waveform. Blue is left; light grey is right when stereo width is nonzero. It uses a fixed 86.13 Hz sampling interval, 128 points per trace (roughly 1.49 seconds instead of OP-1's 2.97 seconds), the original independent drift emphasis and flutter scaling. This conforms to the SDK's extended stereo drawing limit. The native OP-XY header stays in place; no custom bypass-popup behavior is included because the OP-1 toggle mechanism is not the same.

## Installation and development

This repository contains a source machine, not a standalone firmware image. WARBLE must be selected in an Open-XY build. Follow the [Open-XY build guide](https://github.com/etcetc000/open-xy/blob/staging/docs/build.md), retain your existing collection and layout, and keep proprietary stock firmware and build outputs out of this repository. Once the catalog entry is published it will be selectable in the builder.

### Local test / preview

Requires open-xy SDK 1.27 or newer; the reference was staging commit 6c9b82d01344bd1827b926a1e80a15bec2391b44, OS 1.2.1. Use your existing compatible SDK checkout and toolchain, not a replacement firmware. From its root:

```sh
bash /path/to/warble-open-xy/test_warble.sh "$PWD"
```

This runs the official machine test. For the SDK preview and host compiler options see the SDK build guide. It does not access the device or replace your firmware. To build the standalone machine module (no firmware):

```sh
python sdk.py compile --machine /path/to/warble-open-xy --out /path/outside/sdk/warble-xy-v2-compile
```

To audition, use the SDK effect preview beside a synth, following the SDK preview guide. For actual installation, add this machine to your existing collection with the previous layout; preserve the collection and its CPU/memory settings. Use a fresh private firmware output directory. Do not install a WARBLE-only firmware if you want to keep the other custom machines.

## Changes in v2

Restored the original OP-1 Field trace colors (left #78ACDE, right #AFB5BB), kept the native header grayscale, and incorporated the device-tested v1 Blackfin pointer type correction. No DSP, control mapping or scope timebase changes. The v1 combined firmware was reported working; v2 color rendering still requires a device check.

## Development validation

- Compiled and tested the DSP and drawing callbacks against the SDK's retrieved public headers.
- Passed the original SDK definition validator including the stock content identity check, and SVG safety validation and open path geometry checks.
- Original WARBLE v20 DSP audio/read-head checksum matches on 1,536,000 stereo frames (defaults, extremes, resets, automated controls): ac3bd963dead445a.
- Host tests: no stale scratch output, safe absent buffer, zero MIX fixed delay, stereo and two independent sends, bounds, telemetry and valid drawing frames. All three tests also passed with undefined-behavior sanitization.
- Per-send scratch: 262,144 bytes, two 32,768-frame Q31 delay lines. Audio state: 204 bytes. No allocation or clearing large buffers in reset. Audio context telemetry uses 129 words. Each snapshot is phase-velocity based, with no global shared audio state.
- v1 passed official SDK preview and three host tests, then compiled and linked into an OP-XY combined firmware after the Blackfin pointer type correction. The device user reported that it worked. v2 incorporates that correction and changes only trace artwork; its host tests pass. The exact v2 commit still needs native CI, on-device color and complete QA, and measured CPU timing.
- The v1 SDK host estimate was about 42,100 Blackfin instructions per effect block at its heaviest setting (not a hardware measurement); the recommended aim was 30,000. Optimization and real device profiling remain priorities.
- Machine is not submitted to the catalog. Establish a device-tested baseline and collect the revision-bound CPU report before submission.

MIT license, matching the OP-1 Field version. Original DSP by iofthebehodler; port uses the public open-xy SDK interfaces.

## Contributing

See [QA.md](QA.md) for the device checklist and [CHANGELOG.md](CHANGELOG.md) for version history. The GitHub Actions workflow runs the SDK preview/host checks and native module compile against a pinned SDK revision.
