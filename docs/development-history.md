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
