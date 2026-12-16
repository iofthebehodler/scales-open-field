#!/bin/bash
set -euo pipefail
sdk="${1:?Usage: bash build_scales.sh /path/to/open-field}"
here="$(cd "$(dirname "$0")" && pwd)"
cd "$sdk"
mkdir -p examples/scales out
/bin/cp -f "$here/examples/scales/scales.cpp" "$here/examples/scales/recipe.json" "$here/examples/scales/scale_engine.h" "$here/examples/scales/find_symbol_art.h" "$here/examples/scales/scales.svg" examples/scales/
python3 -I tools/pack_build.py card --recipe examples/scales/recipe.json --out examples/scales/scales_card.s
python3 -I tools/pack_build.py pictures --recipe examples/scales/recipe.json --out examples/scales/scales_pictures.s
python3 -I tools/pack_build.py build3 --recipe examples/scales/recipe.json --profile profiles/op1f-1.7.3.json --out out/scales.pack
report="$(python3 -I tools/pack_build.py check --pack out/scales.pack)"
printf '%s\n' "$report"
# Only explicitly approved SDK symbols are permitted.
want_line="$(printf '%s\n' "$report" | grep '^wants:' || true)"
if [[ -z "$want_line" ]]; then
  echo 'ERROR: missing dependency report; do not install.' >&2; mv out/scales.pack out/scales.pack.rejected; exit 1
fi
for symbol in ${want_line#wants:}; do
  symbol="${symbol%,}"
  case "$symbol" in
    op1f_read|op1f_write|op1f_level_5|op1f_mask|op1f_node|op1f_note_off|op1f_note_on|op1f_page_stand_in|op1f_paint_box|op1f_paint_text|op1f_picture|op1f_show|op1f_text_set|op1f_unmask) ;;
    *) echo "ERROR: unexpected external symbol $symbol; do not install this pack." >&2; mv out/scales.pack out/scales.pack.rejected; exit 1;;
  esac
done
