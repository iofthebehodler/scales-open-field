## v60

Swap blue and grey menu roles in TONES, CHORD and FIND: blue selects ROOT, VOICE or alternate interpretations respectively; grey selects/displays CHORD. Flat root labels render in blue. SCALE, QUALITY, PLAY, musical engine, colors and saved settings are unchanged. New device screenshots for all four modes.

## v59

- Feature parity with SCALES+ v7: FIND displays NAME instead of PLAY when recognized and ROOT or INV 1–INV 6 below column four.
- Alternate interpretation dots stay centered. Musical engine and settings unchanged.
- Maintainer-provided v59 pack and actual device screenshot; four regression suites passed, including 2,316 chord/bass inversion cases.

## v50–v58

- v50: HDIM quality for 7TH, preserving DIM as fully diminished.
- v51: TONES mode, shared CHORD/QUALITY, manual or last-played ROOT, and darker SCALE/TONES and CHORD highlights.
- v52: FIND mode; four-mode order SCALE → TONES → CHORD → FIND; exact pitch-class chord recognition and alternate root selection.
- v53–v55: case-sensitive chord notation, iterative ambiguity-dot placement, slightly more saturated red menu color.
- v56: chord notation replaces PLAY value in FIND when recognized; centered ambiguity dots.
- v57–v58: conventional ° and ø7 glyphs; adaptive full-height chord typography and letter spacing.
- Public v58 pack supplied and confirmed on OP-1 Field; all four desktop regression suites passed. Existing v49 SCALE/CHORD screenshots retained and new TONES/FIND screenshots added.

## v49

- Reduced keyboard brightness: root and other sounding chord tones #D6D6D6, ordinary scale notes #A0A0A0.
- Increased visual distinction between tonic and other scale notes; held-key blue #72A9D6 unchanged.
- Refined native menu value size to 18 pixels and adjusted vertical spacing; label size unchanged.
- Updated screenshots and documentation. Musical controls and engine unchanged.

## v44
- Slightly darkened non-root in-scale notes in SCALE mode for improved contrast.

# Scales v20 for OP-1 Field / open-field

Based on hardware-validated v13. Build: `bash ./build_scales.sh ~/op1-development/open-field`. Install out/scales.pack only if build succeeds. Keep v13 as rollback. Automatic persistence added in v18.

Basic page: blue root, ochre scale, grey chord quality (SCALE, MAJ, MIN, DIM, AUG, SUS2, SUS4), red chord type (OFF, 3RD, TRIAD, 7TH, 6TH, MAJ7, 9TH, ADD9, 11TH, 13TH). Shift+grey turn changes FIT; the grey display shows MODE / FIT with the active heading brighter; FIT value appears only while Shift is physically held (frame shift state). Any encoder click toggles page. Arp page: RATE, DIRECTION, LENGTH, RANGE. Original SCALE (diatonic) OFF/3RD/TRIAD/7TH behavior preserved. Explicit qualities use chromatic intervals from the quantized root, possibly outside scale; named extensions use fixed conventional intervals (6=9, maj7=11, other extended seventh=10, ninth=14, eleventh=17, thirteenth=21). Full seven-tone 13th, internal six-voice limit applies. Near MIDI ceiling notes are omitted. Settings persist across power cycles in v18.

Native font for main letters; lowercase flat suffix is a separate vector glyph because the native text API uppercases b. Fallback draws the b separately. Not an exact copy of Maestro's glyph implementation. Top captions and sizes unchanged from v11; values moved up 8 px (15 px nominal gap reduced to 7 px). Native flat suffix and fallback renderer moved to match. Black keys widened from 20 to 24 pixels, borders widened to match; center positions and heights unchanged. No page indicators.

Desktop tests: `for t in engine arp integration render persist; do g++ -std=c++11 -O2 -Itests test_$t.cpp -o /tmp/scales_$t && /tmp/scales_$t || break; done`. Mock SDK only; real Blackfin build, SVG renderer, shifted event routing and hardware polyphony require verification. MIT license as included.

V13: move chord lookup tables to static read-only storage and explicitly clear seven-note scratch buffers through volatile byte writes to avoid compiler-generated memset. Strict external symbol allowlist in build script. V12 layout retained. Blackfin validation pending.

V14: frame-driven Shift display, no new SDK symbols; black key width increased 4 px in both renderers.

V15: rename the displayed DIAT quality to SCALE (same internal setting and musical behavior); move top values down 3 px, nominal native gap 7 to 10 px; move the top flat stem right 3 px and the root letter left 3 px, thin the vector stroke from 2.28 to 1.5 px; update fallback top spacing and flat glyph. Keyboard glyphs unchanged. Based on v14.

V16: keyboard flat-letter anchors moved left 2 px and flat suffixes right 1 px, increasing separation by 3 px. Black keys widened from 24 to 26 px around unchanged centers, including borders. Fallback labels spaced and centered accordingly. Top bar and musical engine unchanged.

V17: played-note green #72BD94 in both renderers; dual MODE / FIT heading with inactive text #555555, active #A2A4A6; arpeggiator unchanged. No new external symbols.

V18: FIT defaults to WHITE (0x400). All five basic settings and four arp settings are stored together in a private user/pf/scales/current.bin, using a 16-byte format with version magic, two settings words and integrity check. The frame callback restores once and saves 750 ms after the last change, or on the power popup if available. USB disk mode suppresses I/O; failed writes are retried. Invalid or missing files leave defaults intact. Page selection and active notes are not persisted. The build allowlist adds only op1f_read and op1f_write. Desktop mock tests passed; hardware build and storage behavior remain unverified.

V20: played-note green changed to #5A9878 (RGB 90,152,120) in both native SVG and fallback renderer. No other functional changes from v19; persistence format and WHITE default retained.

## v24

Align all ten black-key border shapes with their relocated v23 fill and label layers. No musical or persistence changes.

## v25

Brighten neutral keys to #E0E0E0; change live highlights to #5890BC. Use a native chromatic keyboard view whenever CHORD is enabled; keep FIT-dependent mapping in CHORD OFF. No change to musical behavior.

- v27: detached filled accidental circles, rounded natural-key capsules, relocated accidental labels and matching canvas fallback.


V35: single menu page; remove arpeggiator implementation, tick callback, settings controls and tests. Hide SCALE heading/value and ignore ochre turns in fixed-quality CHORD operation. Preserve scale/chord settings through existing record format; unused word written as zero. Four desktop suites pass. Native compilation and hardware verification pending.

V36: replace DIAT chord operation with context-sensitive VOICE presets (18 candidate arrangements). Preserve SCALE selection in SCALE operation. Add signed voicing offsets, eight-tone capacity, exact root tracking independent of inversion, live regeneration, and persisted voice ID. Legacy DIAT settings read as MAJ. No display range folding; MIDI boundary pitches omitted. Four desktop suites pass; native build and hardware pending.

## v43

Renamed MODE to QUALITY in CHORD operation; SCALE unchanged.

## v41–v44

## Changes since v20

- Independent SCALE and CHORD operation; WHITE and MUTE fitting retained, arpeggiator and DIAT removed.
- Context-sensitive 15-preset chord voicing engine, with live regeneration and silent supplementary fingering.
- Full-width rounded keyboard, exact-pitch highlights and out-of-range dots.
- Revised encoder assignments: CHORD, QUALITY, VOICE, PLAY.
- v44 darkens available non-root SCALE notes from #D8D8D8 to #D2D2D2.

The v44 test archive retained recipe version 43; corrected for the public source. The original supplied test pack retains its internal version.
