# Scales — user manual (v59)

Select Scales in the OP-1 Field sequencer selection interface. Turn the red encoder to move between SCALE, TONES, CHORD and FIND. Each mode has a single menu page.

| Encoder | SCALE | TONES | CHORD | FIND |
|---|---|---|---|---|
| Blue | KEY | CHORD | CHORD | CHORD (readout) |
| Ochre | SCALE | QUALITY | QUALITY | QUALITY (readout) |
| Grey | FIT | ROOT | VOICE | ROOT (alternate matches) |
| Red | PLAY | PLAY | PLAY | PLAY / NAME (chord symbol) |

## SCALE

KEY selects the tonic. SCALE offers major, minor, Dorian, Phrygian, Lydian, Mixolydian, Locrian, harmonic minor, melodic minor, major pentatonic, minor pentatonic and blues.

FIT: WHITE (default) maps successive physical white keys to successive scale degrees, anchored at physical C; black keys are muted. MUTE preserves native pitches and silences notes outside the selected scale. For scales with fewer than seven degrees WHITE may span a different audible range than the physical keyboard.

![WHITE mapping](docs/images/scale-white.png)

![MUTE mapping](docs/images/scale-mute.png)

Light grey marks tonic notes, medium grey other available notes, dark grey muted keys, and blue sounding notes. The labels show mapped pitches; disabled keys have no label.

## TONES

![TONES operation](docs/images/tones.webp)

CHORD and QUALITY select the same chord settings as CHORD mode. ROOT selects the harmonic root. ROOT also follows the most recently triggered chord in CHORD mode; silent supplementary fingering does not alter it.

The white keys play individual pitches drawn from the selected chord, in ascending order relative to the root, across the keyboard. Extensions are reduced to distinct pitch classes; black keys are silent. Physical C anchors the root in the same register convention as WHITE. TONES ignores the CHORD VOICE setting but preserves it for use in CHORD mode. A held note retains its original sounding pitch until released. The root and other tones use the same palette as SCALE.

## CHORD

![CHORD operation](docs/images/chord.png)

The pressed pitch determines the harmonic root, independently of SCALE settings. CHORD selects 3RD, TRIAD, 7TH, 6TH, MAJ7, 9TH, ADD9, 11TH or 13TH. QUALITY selects MAJ, MIN, DIM, AUG, SUS2 or SUS4; HDIM is available exclusively with 7TH. DIM produces a fully diminished seventh (1–b3–b5–bb7); HDIM produces a half-diminished seventh (1–b3–b5–b7). Leaving 7TH with HDIM selected changes QUALITY to DIM. These qualities set third and fifth intervals where applicable; named extensions use fixed intervals. VOICE selects a context-sensitive arrangement:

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

Unavailable and duplicate arrangements are skipped; an invalid selection returns to ROOT. Turning CHORD, QUALITY or VOICE while holding a trigger regenerates the chord using the original root and velocity. Up to eight notes can sound for a full 13th with added bass. Notes are not folded into the displayed range; pitches outside MIDI 0–127 are omitted.

The diagram represents the physical F-to-E two-octave keyboard. Blue marks physically held keys and sounding root pitch classes; pale grey marks other sounding chord tones; dark grey marks inactive keys. Pressing an already-sounding chord tone while its trigger is held allows silent fingering practice; this supplementary key does not generate another chord. Dots beneath the keyboard show distinct sounding pitches below (left) or above (right) the displayed range, capped at three per side. The first dot is blue if that side includes a sounding root; other dots are pale grey.

## FIND

![FIND operation](docs/images/find.webp)

Play arbitrary combinations of chromatic notes. FIND passes them through unchanged and compares the distinct held pitch classes with its chord library. When recognized, the CHORD, QUALITY and ROOT readouts describe the current interpretation and the red heading changes from PLAY to NAME, with its conventional chord symbol underneath. Examples: Am7, AbM7, Asus2, B°7 (fully diminished seventh) and Bø7 (half-diminished seventh). With no match, PLAY / FIND returns, the other values show dashes and the inversion readout disappears. At least three distinct pitch classes are required. Octave doubling does not affect matching.

Held notes become grey; held instances of the recognized harmonic root become blue. Inversions are recognized, so the blue root is not necessarily the lowest held note. The grey readout beneath the fourth menu column displays ROOT or INV 1–INV 6, indicating the bass note’s harmonic degree within the selected chord. For instance the screenshot shows Dm6 with A as its bass (INV 2). Numbering follows chord-degree order, not sorted pitch class; upper extensions are counted after the ordinary chord tones, and duplicated pitch classes use the earliest matching degree. The lowest note is preferred as a candidate root when valid. If multiple interpretations match, the centered dots indicate the count and current selection. Turn grey to choose another interpretation; the preferred interpretation returns when the pitch-class set or lowest pitch class changes. Blue and ochre are readouts only in FIND.

FIND does not generate additional notes or change shared CHORD/TONES settings. The TONES root and other mode settings never restrict chord discovery.

## Settings and installation

Settings are saved automatically after about 750 ms without changes, with USB disk mode excluding writes. SCALE retains its own settings; TONES and CHORD share CHORD and QUALITY, while retaining ROOT and VOICE respectively. The selected PLAY mode is remembered. New versions read valid legacy settings; older versions may not understand new mode or quality selections.

The screenshots for SCALE and CHORD are from v49 and predate the latest palette refinements; the TONES screenshot is from v58 and the FIND screenshot is from v59. Current palette: root #C0C0C0, other SCALE/TONES notes #909090, CHORD/FIND sounding-note grey #B8B8B8, blue #72A9D6. See the [README](README.md) for installation, compatibility and recovery.

## Credits

Ported from [Scales for Open-XY](https://github.com/MartinfraDD/scales/tree/47986121f401f7c95722626f5eae591918002d92), copyright 2026 Open-XY contributors, MIT license. Built with [open-field](https://github.com/LaP0573/open-field).
