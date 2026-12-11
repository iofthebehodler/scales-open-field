# Scales

Scale quantizer, chord generator and tempo-synchronized arpeggiator for OP-1 Field.

![Scales main page](docs/images/scales-screenshot.png)

## Main page

Select Scales from the sequencer selection interface. Press any encoder to switch between the main and arpeggiator pages.

- `blue`: KEY, the root note
- `ochre`: SCALE, the musical scale
- `grey`: MODE, the chord quality
- `red`: CHORD, the chord type

## Scales and note fitting

Choose from major, minor, Dorian, Phrygian, Lydian, Mixolydian, Locrian, harmonic minor, melodic minor, major pentatonic, minor pentatonic and blues.

Hold `shift`, turn `grey`

The FIT heading becomes brighter while shift is held.

- NEAR: nearest scale note, preferring the lower note in a tie.
- DOWN: nearest scale note at or below the input.
- UP: nearest scale note at or above the input.
- MUTE: silence notes outside the scale.
- WHITE: map successive white keys to successive scale degrees; black keys are disabled.

WHITE is the factory default. The keyboard diagram labels mapped pitches; blue identifies the root and green indicates sounding pitches.

## Chords

MODE selects SCALE (diatonic), MAJ, MIN, DIM, AUG, SUS2 or SUS4.

CHORD selects OFF, 3RD, TRIAD, 7TH, 6TH, MAJ7, 9TH, ADD9, 11TH or 13TH.

SCALE builds chords from scale degrees, with conventional intervals for named extensions. Fixed qualities use chromatic intervals and can produce notes outside the selected scale. OFF plays single mapped notes.

## Arpeggiator

Press any encoder to open the arpeggiator page.

- `blue`: RATE, from OFF through quarter, eighth, sixteenth and thirty-second notes with triplets, plus 1/64.
- `ochre`: DIRECTION, UP, DOWN, UP/DN, U/R/D, RAND or ORDER.
- `grey`: LENGTH, STAC (about 25%), NORM (about 55%) or LEG (full step). Short rates round to whole clock ticks.
- `red`: RANGE, one to four octaves.

Hold keys to arpeggiate their mapped notes or generated chords. RATE OFF disables arpeggiation. LENGTH changes articulation, not tempo.

## Settings

Musical settings save automatically after about 750 ms without adjustments and restore on restart. The player opens on the main page.

## Credits

Ported from [Scales for Open-XY](https://github.com/MartinfraDD/scales/tree/47986121f401f7c95722626f5eae591918002d92), copyright 2026 Open-XY contributors, MIT license. Built with [open-field](https://github.com/LaP0573/open-field).
