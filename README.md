# Scales for OP-1 Field

A scale quantizer, chord generator and arpeggiator for the Teenage Engineering OP-1 Field, ported from the [Open-XY Scales player](https://github.com/MartinfraDD/scales/tree/47986121f401f7c95722626f5eae591918002d92) to the [open-field](https://github.com/LaP0573/open-field) SDK.

![Scales interface on OP-1 Field: E-flat major pentatonic, augmented chord mode, chords off, with mapped keyboard labels](docs/images/scales-screenshot.png)

## Related OP-XY version

The enhancements developed for this OP-1 Field port have also been ported back to OP-XY as [Scales Plus for Open-XY](https://github.com/iofthebehodler/scales-plus-open-xy), a direct fork of MartinfraDD's original Scales. It uses an independent machine ID and can coexist with the original player. See its [user manual](https://github.com/iofthebehodler/scales-plus-open-xy#user-manual) for OP-XY controls and installation.

## Download

**[Download scales.pack (v20)](https://github.com/iofthebehodler/scales-open-field/releases/download/v20/scales.pack)** · [Release notes](https://github.com/iofthebehodler/scales-open-field/releases/tag/v20)

Requires OP-1 Field OS 1.7.3 with open-field and a compatible `base.pack`. Copy the downloaded file into the `packs` directory in USB disk mode and restart. No compilation is required.

## Features

- Twelve scales and five note-fitting modes, including white-key remapping.
- Diatonic and fixed-quality chords, including sixths, sevenths, ninths, elevenths and thirteenths.
- Tempo-synchronized arpeggiator with six directions, straight and triplet rates, three gate lengths and up to four octaves.
- Redesigned color-coded interface with live note feedback and labeled keyboard mapping.
- Automatic persistence of musical settings across power cycles.

## Controls

On the main page:

| Encoder | Parameter | Function |
|---|---|---|
| Blue | KEY | Root note |
| Ochre | SCALE | Scale selection |
| Grey | MODE | Diatonic (SCALE) or fixed chord quality |
| Grey + SHIFT | FIT | NEAR, DOWN, UP, MUTE or WHITE |
| Red | CHORD | Chord type or OFF |

Press any encoder to toggle between the main page and the arpeggiator page. On the latter, the four encoders control RATE, DIRECTION, LENGTH and RANGE, respectively. RATE OFF disables arpeggiation. LENGTH selects STAC (short), NORM (medium) or LEG (full step). WHITE is the default FIT setting; it maps white keys to scale degrees and disables black keys.

## Build and installation

This source snapshot is v20 and targets OP-1 Field OS 1.7.3 with the open-field loader and compatible base.pack. It is not a standalone stock-firmware installation. Follow the [open-field setup documentation](https://github.com/LaP0573/open-field) to prepare the SDK and Blackfin toolchain.

From the root of this repository, run:

```sh
bash ./build_scales.sh /path/to/open-field
```

The script copies the player sources into the SDK's examples/scales directory, builds the pack and checks imported symbols. The resulting file is `/path/to/open-field/out/scales.pack`.

With open-field already installed, enter USB disk mode, copy `scales.pack` to the `packs` directory, and restart the unit. Keep a backup of any existing Scales pack before replacing it. Select Scales from the sequencer selection interface. See the [pack documentation](https://github.com/LaP0573/open-field/blob/main/docs/packs.md) for loader details and recovery instructions.

## Tests

The desktop regression suites exercise the scale and chord engines, arpeggiator, mock SDK integration, rendering state and persistence:

```sh
for t in engine arp integration render persist; do
  g++ -std=c++11 -O2 -Itests "test_$t.cpp" -o "/tmp/scales_$t" && "/tmp/scales_$t" || exit 1
done
```

All five suites pass for this source snapshot. Desktop tests do not replace Blackfin compilation or testing on the device. The compiled pack is available separately from the GitHub release linked above.

## Credits and license

Original Scales player: [MartinfraDD/scales](https://github.com/MartinfraDD/scales/tree/47986121f401f7c95722626f5eae591918002d92), copyright (c) 2026 Open-XY contributors. The Open-Field port adapts its musical behavior and extends the player with the features above.

Open-Field SDK and runtime: [LaP0573/open-field](https://github.com/LaP0573/open-field).

This project is distributed under the original [MIT license](LICENSE). See [development history](docs/development-history.md) for notes from the port's iterations. This is an unofficial community project, not affiliated with Teenage Engineering.
