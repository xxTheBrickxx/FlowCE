#!/bin/bash
# The Physics edition's bundles: one per combination of its units (makefile PHMOM, PHUCM: the 7th and 8th digits of
# the variant), each built at -i20 (then -i30 if it doesn't fit) and bundled, named for its units:
#   FlowCE-Physics-collisions.b84, FlowCE-Physics-circular.b84, FlowCE-Physics-collisions-circular.b84,
#   and FlowCE-Physics.b84 = the default (both units; the link earlier releases gave keeps working).
#   tools/personal/physics_build.sh <release> <version>     e.g. personal-5 physics-2
# Output: releases/<release>/ (the bundles, physics-sizes.txt: every combination's size, too-big ones included)
set -u
REPO="$(cd "$(dirname "${BASH_SOURCE[0]}")/../.." && pwd)"
cd "$REPO"
REL=${1:?release}; VER=${2:?version}
OUT="releases/$REL"; UP="releases/upstream-v3.0"; MAX=2818045
DISTRO="${FLOWCE_WSL:-Ubuntu-24.04}"
mkdir -p "$OUT"
python -c "import zipfile; open('$OUT/artific2.8xp','wb').write(zipfile.ZipFile('$UP/FlowCE.b84').read('artific2.8xp'))"
w() { local p; p=$(cd "$1" && pwd); echo "/mnt/$(echo "${p:1:1}" | tr 'A-Z' 'a-z')${p:2}"; }
: > "$OUT/physics-sizes.txt"
for u in 10:collisions 01:circular 11:collisions-circular; do
  c=${u%%:*}; n=FlowCE-Physics-${u#*:}.b84; size=""
  for i in 20 30; do
    v="en-steps-q000001$c-i$i-v15"
    line=$(bash tools/personal/ce_build.sh "$v" 2>&1 | grep -E '\[build\] (OK|FAILED|REFUSED)' | tail -1)
    size=$(printf '%s' "$line" | grep -o '_DEMO.bin=[0-9]*' | cut -d= -f2)
    [ -n "$size" ] && [ "$size" -le "$MAX" ] && break
  done
  if [ -z "$size" ]; then echo "$c FAILED ($line)" | tee -a "$OUT/physics-sizes.txt"; continue; fi
  fits=$([ "$size" -le "$MAX" ] && echo fits || echo too-big)
  echo "$c $size -i$i $fits $n" | tee -a "$OUT/physics-sizes.txt"
  [ "$fits" = fits ] || continue
  MSYS_NO_PATHCONV=1 wsl.exe -d "$DISTRO" -- bash -c "CEDEV15=\$HOME/flowce/cedev15/CEdev bash $(w tools/dev)/wsl_bundle.sh \$HOME/flowce/kb/out/$v $(w "$OUT")/artific2.8xp $(w app_tools)/INST.8xp $(w "$OUT")/$n" 2>&1 | tr -d '\0'
  grep -v "^$n " "$OUT/versions.txt" 2>/dev/null > "$OUT/versions.tmp"; echo "$n $VER" >> "$OUT/versions.tmp"; mv "$OUT/versions.tmp" "$OUT/versions.txt"
done
rm -f "$OUT/artific2.8xp"
if [ -f "$OUT/FlowCE-Physics-collisions-circular.b84" ]; then
  cp "$OUT/FlowCE-Physics-collisions-circular.b84" "$OUT/FlowCE-Physics.b84"
  grep -v "^FlowCE-Physics.b84 " "$OUT/versions.txt" > "$OUT/versions.tmp"; echo "FlowCE-Physics.b84 $VER" >> "$OUT/versions.tmp"; mv "$OUT/versions.tmp" "$OUT/versions.txt"
fi
cat "$OUT/physics-sizes.txt"; ls -la "$OUT"/FlowCE-Physics*
