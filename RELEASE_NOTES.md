# Scales v60

Reorders the harmonic-mode menu columns and swaps their encoder assignments.

- TONES: blue ROOT, ochre QUALITY, grey CHORD.
- CHORD: blue VOICE, ochre QUALITY, grey CHORD.
- FIND: blue ROOT (alternate matches), ochre QUALITY and grey CHORD (readouts).
- SCALE and the red PLAY/NAME column are unchanged.
- All four device screenshots, README, manual and change history updated.
- No changes to musical behavior, colors or saved settings.

Requires OP-1 Field OS 1.7.3 with open-field and a compatible base.pack. All four desktop regression suites passed. Internal pack version: 60.

SHA-256 of `scales.pack`: `3afa36491ae6a198ab4dfa4d88008064d371b952cdd13d8bf1e1699152f653be`.

## Previous release: v59

Brings FIND into feature parity with SCALES+ v7 for Open-XY, confirmed by the maintainer on the OP-1 Field.

- PLAY changes to NAME while a recognized chord's notation is displayed.
- A subdued grey ROOT or INV 1–INV 6 readout appears beneath the fourth menu column; it follows the lowest held pitch and selected interpretation.
- The centered ambiguity dots are retained, and the indicator clears when no match exists or leaving FIND.
- No changes to the musical engine, keyboard palette, existing settings format or other modes.
- Updated FIND screenshot, manual, README and changelog.

Requires OP-1 Field OS 1.7.3 with open-field and a compatible base.pack. All four desktop regression suites passed, including 2,316 chord/bass inversion cases. Internal pack version: 59.

SHA-256 of `scales.pack`: `da42c5a98065ebb697e0fbe64709b6e20c8392ac45d91bbccb3b5cd371a4423f`.

## Previous release: v58

New musical modes and refined visual design, confirmed on OP-1 Field by the maintainer.

- Four modes: SCALE → TONES → CHORD → FIND.
- TONES maps the selected chord's pitches to successive white keys, with a shared CHORD/QUALITY setting and manual or last-played ROOT.
- CHORD and TONES now support half-diminished seventh chords (HDIM).
- FIND identifies held chromatic chords, including inversions and multiple root interpretations. The PLAY value shows conventional chord notation; centered dots indicate alternate matches, selectable with grey.
- Diminished and half-diminished symbols (° and ø7), case-sensitive chord notation, adaptive letter spacing and a refined red menu color.
- Darker SCALE and CHORD note highlights; held-key blue unchanged.
- Updated user manual, changelog and actual TONES/FIND screenshots; existing SCALE/CHORD screenshots retained.

Requires OP-1 Field OS 1.7.3 with open-field and a compatible base.pack. All four desktop regression suites passed. Internal pack version: 58.

SHA-256 of `scales.pack`: `1155accad0ac7d774bc878ef5431295c5670472dddd9c6835aa681ee7b3aaa56`.
