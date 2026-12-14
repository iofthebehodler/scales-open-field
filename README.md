# Scales for OP-1 Field

A scale quantizer and chord generator for the Teenage Engineering OP-1 Field, ported from the [Open-XY Scales player](https://github.com/MartinfraDD/scales/tree/47986121f401f7c95722626f5eae591918002d92) to [open-field](https://github.com/LaP0573/open-field).

## Download

**[Download scales.pack (v44)](https://github.com/iofthebehodler/scales-open-field/raw/main/scales.pack)** · [Releases](https://github.com/iofthebehodler/scales-open-field/releases) · [User manual](manual.md)

Requires OP-1 Field OS 1.7.3 with open-field and a compatible `base.pack`. Copy the pack to the `packs` directory in USB disk mode and restart. Back up the previous pack first. If a faulty pack prevents booting, use the open-field HELP-button recovery procedure and remove it. No compilation is needed for the supplied pack.

## Screenshots

SCALE — WHITE

![WHITE](docs/images/scale-white.png)

SCALE — MUTE

![MUTE](docs/images/scale-mute.png)

CHORD

![CHORD](docs/images/chord.png)

These supplied screenshots illustrate the v43/v44 interface.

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

All four desktop suites passed for the v44 source. They do not substitute for native compilation and hardware testing.

## Build identification

The supplied v44 test binary retains internal pack version 43 because the v44 test archive inadvertently retained the v43 recipe. The public source recipe now specifies 44; rebuilding produces an internally versioned v44 pack. The supplied binary is preserved byte-for-byte, not modified or independently rebuilt.

SHA-256 of supplied pack: `805f030178e76ee7e0c4baaa942f2ea7f678e3df012217954c9242a4b2fc4442`.

## Credits and license

Original [MartinfraDD/scales](https://github.com/MartinfraDD/scales/tree/47986121f401f7c95722626f5eae591918002d92), copyright 2026 Open-XY contributors. SDK and runtime: [LaP0573/open-field](https://github.com/LaP0573/open-field). Distributed under the [MIT license](LICENSE). See [development history](docs/development-history.md). Unofficial community project, not affiliated with Teenage Engineering.

## Changes since v20

- Independent SCALE and CHORD operation; WHITE and MUTE fitting retained, arpeggiator and DIAT removed.
- Context-sensitive 15-preset chord voicing engine, with live regeneration and silent supplementary fingering.
- Full-width rounded keyboard, exact-pitch highlights and out-of-range dots.
- Revised encoder assignments: CHORD, QUALITY, VOICE, PLAY.
- v44 darkens available non-root SCALE notes from #D8D8D8 to #D2D2D2.
