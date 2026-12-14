# Scales — user manual (v49)

Select Scales in the OP-1 Field sequencer selection interface. Turn the red encoder to choose SCALE or CHORD. There is one menu page; the arpeggiator has been removed.

| Encoder | SCALE | CHORD |
|---|---|---|
| Blue | KEY | CHORD |
| Ochre | SCALE | QUALITY |
| Grey | FIT | VOICE |
| Red | PLAY | PLAY |

## SCALE

KEY selects the tonic. SCALE offers major, minor, Dorian, Phrygian, Lydian, Mixolydian, Locrian, harmonic minor, melodic minor, major pentatonic, minor pentatonic and blues.

FIT: WHITE (default) maps successive physical white keys to successive scale degrees, anchored at physical C; black keys are muted. MUTE preserves native pitches and silences notes outside the selected scale. For scales with fewer than seven degrees WHITE may span a different audible range than the physical keyboard.

![WHITE mapping](docs/images/scale-white.png)

![MUTE mapping](docs/images/scale-mute.png)

Pale grey (#D6D6D6) marks tonic notes, medium grey (#A0A0A0) other available notes, dark grey muted keys, and blue sounding notes. The labels show mapped pitches; disabled keys have no label.

## CHORD

![CHORD operation](docs/images/chord.png)

The pressed pitch determines the harmonic root, independently of SCALE settings. CHORD selects 3RD, TRIAD, 7TH, 6TH, MAJ7, 9TH, ADD9, 11TH or 13TH. QUALITY selects MAJ, MIN, DIM, AUG, SUS2 or SUS4. These set third and fifth intervals where applicable; named extensions use conventional fixed intervals. VOICE selects a context-sensitive arrangement:

| VOICE | Function |
|---|---|
| ROOT | Root position |
| INV1–INV3 | Successive inversions |
| OPEN, OPEN1, OPEN2 | Open voicings of root position or inversions |
| LOW | Root down an octave |
| BASS, BASS1, BASS2 | Additional low root with root position or inversions |
| WIDE | Low root and raised inner tone |
| DBL | Additional upper root |
| DROP2, DROP3 | Lower second- or third-highest tone by an octave |

Unavailable and duplicate arrangements are skipped; an invalid selection returns to ROOT. Turning CHORD, QUALITY or VOICE while holding a trigger regenerates the chord using the original root and velocity. Up to eight distinct notes can sound for a full 13th with added bass. Notes are not folded into the keyboard range; pitches outside MIDI 0–127 are omitted.

The diagram represents the physical F-to-E two-octave keyboard. Blue marks physically held keys and sounding root pitch classes; pale grey (#D6D6D6) marks other sounding chord tones; dark grey marks inactive keys. Pressing an already-sounding chord tone while its trigger is held allows silent fingering practice; this supplementary key does not generate another chord. Dots beneath the keyboard show distinct sounding pitches below (left) or above (right) the displayed range, capped at three per side. The first dot is blue if that side includes a sounding root; other dots are pale grey. No dots appear when no notes are outside the range or in SCALE operation.

## Settings and installation

Settings are automatically saved after about 750 ms without changes, with USB disk mode excluding writes. SCALE and CHORD retain their respective parameters. See the [README](README.md) for installation, compatibility and recovery.

## Credits

Ported from [Scales for Open-XY](https://github.com/MartinfraDD/scales/tree/47986121f401f7c95722626f5eae591918002d92), copyright 2026 Open-XY contributors, MIT license. Built with [open-field](https://github.com/LaP0573/open-field).
