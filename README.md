# Scales for OP-1 Field

A scale quantizer and chord generator for the Teenage Engineering OP-1 Field, ported from the [Open-XY Scales player](https://github.com/MartinfraDD/scales/tree/47986121f401f7c95722626f5eae591918002d92) to [open-field](https://github.com/LaP0573/open-field).

## Download

**[Download scales.pack (v49)](https://github.com/iofthebehodler/scales-open-field/releases/download/v49/scales.pack)** · [Releases](https://github.com/iofthebehodler/scales-open-field/releases) · [User manual](manual.md)

Requires OP-1 Field OS 1.7.3 with open-field and a compatible `base.pack`. Copy the pack to the `packs` directory in USB disk mode and restart. Back up the previous pack first. If a faulty pack prevents booting, use the open-field HELP-button recovery procedure and remove it. No compilation is needed for the supplied pack.

## Screenshots

SCALE — WHITE

![WHITE](docs/images/scale-white.png)

SCALE — MUTE

![MUTE](docs/images/scale-mute.png)

CHORD

![CHORD](docs/images/chord.png)

Actual v49 OP-1 Field screenshots supplied after hardware testing.

## Features and controls

Twelve scales, two fitting modes, nine chord types, six qualities, fifteen context-sensitive voicing candidates, live chord regeneration, silent fingering practice, exact-note feedback, out-of-range dots and automatic settings persistence.

| Encoder | SCALE | CHORD |
|---|---|---|
| Blue | KEY | CHORD |
| Ochre | SCALE | QUALITY |
| Grey | FIT | VOICE |
| Red | PLAY | PLAY |

WHITE is the default FIT. MUTE preserves native pitches. See the [manual](manual.md) for detailed musical behavior, graphics and voicing descriptions.

## Related OP-XY version

[Scales Plus for Open-XY](https://github.com/iofthebehodler/scales-plus-open-xy) is a separate port with its own controls and release history.

## Build from source

Prepare the SDK and Blackfin toolchain using the [open-field setup documentation](https://github.com/LaP0573/open-field).

```sh
bash ./build_scales.sh /path/to/open-field
```

The script builds `/path/to/open-field/out/scales.pack` and rejects unexpected external symbols. Install only a successful build. See [pack documentation](https://github.com/LaP0573/open-field/blob/main/docs/packs.md).

## Tests

```sh
for t in engine integration render persist; do
  g++ -std=c++11 -O2 -Itests "test_$t.cpp" -o "/tmp/scales_$t" && "/tmp/scales_$t" || exit 1
done
```

All four desktop suites passed for the v49 source. They do not substitute for native compilation and hardware testing.

## Build identification

Release v49 uses internal pack version 49. The supplied compiled pack was tested on hardware by its maintainer and is included byte-for-byte.

SHA-256: `9a7edb74160952401068e4cfaf19b30a52abfd800cf3277bd901e99151a26fed`.

## Credits and license

Original [MartinfraDD/scales](https://github.com/MartinfraDD/scales/tree/47986121f401f7c95722626f5eae591918002d92), copyright 2026 Open-XY contributors. SDK and runtime: [LaP0573/open-field](https://github.com/LaP0573/open-field). Distributed under the [MIT license](LICENSE). See [development history](docs/development-history.md). Unofficial community project, not affiliated with Teenage Engineering.

## Changes since v20

- Independent SCALE and CHORD operation; WHITE and MUTE fitting retained, arpeggiator and DIAT removed.
- Context-sensitive 15-preset chord voicing engine, with live regeneration and silent supplementary fingering.
- Full-width rounded keyboard, exact-pitch highlights and out-of-range dots.
- Revised encoder assignments: CHORD, QUALITY, VOICE, PLAY.
- v44 darkens available non-root SCALE notes from #D8D8D8 to #D2D2D2.

## Changes since v44

- Reduced keyboard brightness: root and other sounding chord tones #D6D6D6, ordinary scale notes #A0A0A0.
- Increased visual distinction between tonic and other scale notes; held-key blue #72A9D6 unchanged.
- Refined native menu value size to 18 pixels and adjusted vertical spacing; label size unchanged.
- Updated screenshots and documentation. Musical controls and engine unchanged.
