# Scales for OP-1 Field

A four-mode musical player for the Teenage Engineering OP-1 Field, ported from the [Open-XY Scales player](https://github.com/MartinfraDD/scales/tree/47986121f401f7c95722626f5eae591918002d92) to [open-field](https://github.com/LaP0573/open-field).

## Download

**[Download scales.pack (v58)](https://raw.githubusercontent.com/iofthebehodler/scales-open-field/main/scales.pack)** · [Releases](https://github.com/iofthebehodler/scales-open-field/releases) · [User manual](manual.md)

Requires OP-1 Field OS 1.7.3 with open-field and a compatible `base.pack`. Install or update Scales through the [open-field catalog](https://lap0573.github.io/open-field/), or copy the pack to the `packs` directory in USB disk mode and restart. Back up the previous pack first. If a faulty pack prevents booting, use the open-field HELP-button recovery procedure and remove it. No compilation is needed for the supplied pack.

## Four modes

Turn the red encoder to select SCALE → TONES → CHORD → FIND.

| Mode | Function |
|---|---|
| SCALE | Quantize notes to one of 12 scales with WHITE or MUTE fitting. |
| TONES | Play individual notes of a selected chord across the white keys in ascending pitch order. Shares CHORD and QUALITY with CHORD mode; ROOT tracks the last triggered chord or can be set manually. |
| CHORD | Generate chords through 13ths from individual keys, with context-sensitive voicings, live chord regeneration and silent supplementary fingering. |
| FIND | Play chromatically and identify held chords, including inversions and alternate interpretations. The PLAY value displays the chord symbol; turn grey to select another match when dots appear. |

| Encoder | SCALE | TONES | CHORD | FIND |
|---|---|---|---|---|
| Blue | KEY | CHORD | CHORD | CHORD (readout) |
| Ochre | SCALE | QUALITY | QUALITY | QUALITY (readout) |
| Grey | FIT | ROOT | VOICE | ROOT (alternate matches) |
| Red | PLAY | PLAY | PLAY | PLAY / chord symbol |

Seven chord qualities including half-diminished for 7TH, 15 voicing candidates, live note feedback and automatic settings persistence. See the [manual](manual.md) for detailed controls and musical behavior.

## Screenshots

**SCALE — WHITE**

![SCALE WHITE](docs/images/scale-white.png)

**SCALE — MUTE**

![SCALE MUTE](docs/images/scale-mute.png)

**TONES**

![TONES](docs/images/tones.webp)

**CHORD**

![CHORD](docs/images/chord.png)

**FIND**

![FIND](docs/images/find.webp)

Actual OP-1 Field screenshots: SCALE and CHORD from v49; TONES and FIND from v58. The SCALE and CHORD screenshots predate the latest palette refinements.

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

All four desktop regression suites passed for v58. The supplied compiled pack has been tested on OP-1 Field by the maintainer and is included byte-for-byte.

Internal pack version: 58. SHA-256: `1155accad0ac7d774bc878ef5431295c5670472dddd9c6835aa681ee7b3aaa56`.

See [release notes](RELEASE_NOTES.md), [changes](changes.json) and [development history](docs/development-history.md).

## Credits and license

Original [MartinfraDD/scales](https://github.com/MartinfraDD/scales/tree/47986121f401f7c95722626f5eae591918002d92), copyright 2026 Open-XY contributors. SDK and runtime: [LaP0573/open-field](https://github.com/LaP0573/open-field). Distributed under the [MIT license](LICENSE). Unofficial community project, not affiliated with Teenage Engineering.
