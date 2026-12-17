#!/bin/bash
# The Calc 3: Extrema & Optimization bundle (Math unit, its own app: the guide's engine with the quiz menu at launch):
# builds en-steps-q0000010001-i30b-v15 (-i30 and Barrett's reduction: it fits at 2,818,045 B no other way) and bundles
# it as releases/<release>/FlowCE-extrema.b84, its version in versions.txt.
#   bash tools/personal/cx_bundle.sh personal-7 extrema-1
set -eu
REL=$1 VER=$2
cd "$(dirname "$0")/../.."
OUT=releases/$REL V=en-steps-q0000010001-i30b-v15
w() { echo "/mnt/$(echo "${1:1:1}" | tr 'A-Z' 'a-z')${1:2}"; }
R=$(pwd)
bash tools/personal/ce_build.sh $V | grep "OK in\|TOO BIG\|rror"
python -c "import zipfile; open('$OUT/artific2.8xp','wb').write(zipfile.ZipFile('releases/upstream-v3.0/FlowCE.b84').read('artific2.8xp'))"
MSYS_NO_PATHCONV=1 wsl.exe -d "${FLOWCE_WSL:-Ubuntu-24.04}" -- bash -c "CEDEV15=\$HOME/flowce/cedev15/CEdev bash $(w "$R")/tools/dev/wsl_bundle.sh \$HOME/flowce/kb/out/$V $(w "$R")/$OUT/artific2.8xp $(w "$R")/app_tools/INST.8xp $(w "$R")/$OUT/FlowCE-extrema.b84" 2>&1 | tr -d '\0' | tail -1
rm -f "$OUT/artific2.8xp"
grep -v "^FlowCE-extrema.b84 " "$OUT/versions.txt" > "$OUT/versions.tmp" || true
echo "FlowCE-extrema.b84 $VER" >> "$OUT/versions.tmp"; mv "$OUT/versions.tmp" "$OUT/versions.txt"
sha256sum "$OUT/FlowCE-extrema.b84"
