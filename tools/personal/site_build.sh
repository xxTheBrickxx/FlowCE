#!/bin/bash
# Build the personal edition's installer page into _site/ (Windows Git Bash; runs upstream's site/build.sh in WSL,
# where python3 and sha1sum are), from releases/<release>/ (tools/personal/packs_build.sh), then personalize it
# (tools/personal/site_personalize.py) and check its FlowCE.b84 has the units.
#   tools/personal/site_build.sh <release name> [repo url]
set -euo pipefail
REPO="$(cd "$(dirname "${BASH_SOURCE[0]}")/../.." && pwd)"
cd "$REPO"
REL=${1:?release name}; URL=${2:-}
[ -f "releases/$REL/FlowCE.b84" ] || { echo "no releases/$REL/FlowCE.b84: run tools/personal/packs_build.sh $REL first"; exit 1; }
W="/mnt/$(echo "${REPO:1:1}" | tr 'A-Z' 'a-z')${REPO:2}"
MSYS_NO_PATHCONV=1 wsl.exe -d "${FLOWCE_WSL:-Ubuntu-24.04}" -- bash -c "cd $W && FLOWCE_INEQUALZ_FILE=${FLOWCE_INEQUALZ_FILE:-} bash site/build.sh releases/$REL/FlowCE.b84 $REL && python3 tools/personal/site_personalize.py _site $REL '$URL'" 2>&1 | tr -d '\0'
python tools/personal/verify_bundle.py _site/files/FlowCE.b84 --expect calc3 --expect-not physics
if [ -f _site/files/FlowCE-Physics.b84 ]; then python tools/personal/verify_bundle.py _site/files/FlowCE-Physics.b84 --expect physics --expect-not calc3; fi
for u in collisions circular collisions-circular; do # (the Physics units' bundles: each has its units, no other)
  f=_site/files/FlowCE-Physics-$u.b84; [ -f "$f" ] || continue
  a=(--expect physics --expect-not calc3)
  for x in collisions circular; do case "-$u-" in *"-$x-"*) a+=(--expect $x) ;; *) a+=(--expect-not $x) ;; esac; done
  python tools/personal/verify_bundle.py "$f" "${a[@]}" | tail -1
done
if [ -f _site/files/FlowCE-Aerospace.b84 ]; then python tools/personal/verify_bundle.py _site/files/FlowCE-Aerospace.b84 --expect aero1 --expect-not calc3 --expect-not collisions --expect-not circular | tail -1; fi
if [ -f _site/files/FlowCE-extrema.b84 ]; then python tools/personal/verify_bundle.py _site/files/FlowCE-extrema.b84 --expect extrema --expect-not calc3 --expect-not collisions --expect-not circular --expect-not aero1 | tail -1; fi
python tools/personal/catalog_check.py _site # (release check: no unit or file of the live page dropped)
cat _site/files/editions.json
python -c "import json; j=json.load(open('_site/files/packs.json')); print('packs.json:', j['packs'], 'default', j['default']); [print(' ', c, b['file'], b['size']) for c, b in sorted(j['builds'].items())]"
