#!/bin/bash
# Personal edition: build the pack combinations that include this edition's units, bundle the ones that fit,
# and add upstream's own v3.0 bundles (the combinations without the units: the previous working release).
# Pack codes: one digit per pack, in site/packs.py's order: series vectors stats diffeq calc3.
#   tools/personal/packs_build.sh <release name> [codes...]       (Windows Git Bash, from anywhere)
#   e.g. tools/personal/packs_build.sh personal-1 00001 00011 00101 01001 10001
# Output: releases/<release name>/FlowCE*.b84 (FlowCE.b84: site/packs.py's DEFAULT) and sizes.txt.
# Each combination is linked at inline threshold -10, then -20, -30, then -20/-30 with Barrett's reduction
# (upstream's fallbacks, tools/dev/packs_build.sh) until it fits in 2,818,045 B (43 flash pages: INST's limit).
set -u
REPO="$(cd "$(dirname "${BASH_SOURCE[0]}")/../.." && pwd)"
cd "$REPO"
REL=${1:?release name}; shift
codes=${*:-00001 00011 00101 01001 10001}
OUT="releases/$REL"; UP="releases/upstream-v3.0"
MAX=2818045
DEFAULT=$(python -c "import sys; sys.path.insert(0,'site'); import packs; print(packs.DEFAULT)")
DISTRO="${FLOWCE_WSL:-Ubuntu-24.04}"
mkdir -p "$OUT"
[ -f "$UP/FlowCE.b84" ] || { echo "no upstream v3.0 bundles in $UP (see CLAUDE.md)"; exit 1; }
python -c "import zipfile; open('$OUT/artific2.8xp','wb').write(zipfile.ZipFile('$UP/FlowCE.b84').read('artific2.8xp'))"
name() { # 00011 -> FlowCE.b84 when it is the default, else FlowCE-diffeq-calc3.b84; 00000 -> FlowCE-core.b84
  [ "$1" = "$DEFAULT" ] && { echo FlowCE.b84; return; }
  local n="" i p=(series vectors stats diffeq calc3)
  for i in 0 1 2 3 4; do [ "${1:$i:1}" = 1 ] && n="$n-${p[$i]}"; done
  echo "FlowCE${n:--core}.b84"
}
w() { local p; p=$(cd "$1" && pwd); echo "/mnt/$(echo "${p:1:1}" | tr 'A-Z' 'a-z')${p:2}"; }
: > "$OUT/sizes.txt"
for c in $codes; do
  size="" inl=""
  for i in 10 20 30 20b 30b; do
    v="en-steps-q$c-v15"; [ "$i" = 10 ] || v="en-steps-q$c-i$i-v15"
    line=$(bash tools/personal/ce_build.sh "$v" 2>&1 | grep -E '\[build\] (OK|FAILED|REFUSED)' | tail -1)
    size=$(printf '%s' "$line" | grep -o '_DEMO.bin=[0-9]*' | cut -d= -f2)
    inl=$i
    [ -n "$size" ] && [ "$size" -le "$MAX" ] && break
    [ -n "$size" ] && [ "$size" -gt $((MAX + 40000)) ] && break # (far too big: less inlining saves about 25 KB)
  done
  if [ -z "$size" ]; then echo "$c FAILED ($line)" | tee -a "$OUT/sizes.txt"; continue; fi
  fits=$([ "$size" -le "$MAX" ] && echo fits || echo too-big)
  echo "$c $size -$inl $fits $(name "$c")" | tee -a "$OUT/sizes.txt"
  [ "$fits" = fits ] || continue
  MSYS_NO_PATHCONV=1 wsl.exe -d "$DISTRO" -- bash -c "CEDEV15=\$HOME/flowce/cedev15/CEdev bash $(w tools/dev)/wsl_bundle.sh \$HOME/flowce/kb/out/$v $(w "$OUT")/artific2.8xp $(w app_tools)/INST.8xp $(w "$OUT")/$(name "$c")" 2>&1 | tr -d '\0'
done
# upstream's v3.0 bundles: the combinations without this edition's units (calc3 0), renamed for their codes
for f in "$UP"/FlowCE*.b84; do
  b=$(basename "$f"); [ "$b" = FlowCE.b84 ] && b=FlowCE-stats-diffeq.b84 # (upstream's standard: statistics, differential equations)
  [ -e "$OUT/$b" ] || cp "$f" "$OUT/$b"
done
rm -f "$OUT/artific2.8xp"
echo "default $DEFAULT: $(name "$DEFAULT")"; ls -la "$OUT"
