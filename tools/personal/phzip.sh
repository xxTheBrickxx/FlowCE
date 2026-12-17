#!/bin/bash
# Regenerate src/steps_ph_z.inc (the Physics rows, compressed) from src/steps_ph_rows.inc and src/steps_ph_ucm.inc,
# and src/steps_ae_z.inc (the Aerospace edition's rows, its own grammar) from src/steps_ae_rows.inc.
# Run after any change to those rows; the host build's tests (tests/physics) stop while the generated file is stale.
# Each unit's rows dumped by a small program built in WSL, then tools/personal/phzip.py compresses them.
#   bash tools/personal/phzip.sh          (from Git Bash; inside WSL it runs directly)
set -euo pipefail
REPO="$(cd "$(dirname "${BASH_SOURCE[0]}")/../.." && pwd)"
if [ -z "${WSL_DISTRO_NAME:-}" ]; then
  W="/mnt/$(echo "${REPO:1:1}" | tr 'A-Z' 'a-z')${REPO:2}"
  MSYS_NO_PATHCONV=1 exec wsl.exe -d "${FLOWCE_WSL:-Ubuntu-24.04}" -- bash "$W/tools/personal/phzip.sh"
fi
T=$(mktemp -d)
cat > "$T/d.cc" <<'EOF'
#include <cstdio>
#include <cstring>
struct phprob { const char * ax, * fl, * pl, * an, * cd; };
#include ROWS
int main(){ for (const phprob & p : PH_SRC){ const char * f[5]={p.ax,p.fl,p.pl,p.an,p.cd}; for (const char * s : f) fwrite(s,1,strlen(s)+1,stdout); } }
EOF
for u in MOM UCM; do g++ -std=c++17 -DROWS='"steps_ph_rows.inc"' -DFLOWCE_PH_$u -I"$REPO/src" -o "$T/d" "$T/d.cc"; "$T/d" > "$T/$u.bin"; done
python3 "$REPO/tools/personal/phzip.py" "$REPO/src/steps_ph_z.inc" MOM="$T/MOM.bin" UCM="$T/UCM.bin"
g++ -std=c++17 -DROWS='"steps_ae_src.inc"' -DFLOWCE_PH_AE -I"$REPO/src" -o "$T/d" "$T/d.cc"; "$T/d" > "$T/AE.bin"
python3 "$REPO/tools/personal/phzip.py" "$REPO/src/steps_ae_z.inc" AE="$T/AE.bin"
g++ -std=c++17 -DROWS='"steps_cx_src.inc"' -I"$REPO/src" -o "$T/d" "$T/d.cc"; "$T/d" > "$T/CX.bin"
python3 "$REPO/tools/personal/phzip.py" "$REPO/src/steps_cx_z.inc" CX="$T/CX.bin"
rm -rf "$T"
