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
MSYS_NO_PATHCONV=1 wsl.exe -d "${FLOWCE_WSL:-Ubuntu-24.04}" -- bash -c "cd $W && bash site/build.sh releases/$REL/FlowCE.b84 $REL && python3 tools/personal/site_personalize.py _site $REL '$URL'" 2>&1 | tr -d '\0'
python tools/personal/verify_bundle.py _site/files/FlowCE.b84 --expect calc3 --expect-not physics
if [ -f _site/files/FlowCE-Physics.b84 ]; then python tools/personal/verify_bundle.py _site/files/FlowCE-Physics.b84 --expect physics --expect-not calc3; fi
cat _site/files/editions.json
python -c "import json; j=json.load(open('_site/files/packs.json')); print('packs.json:', j['packs'], 'default', j['default']); [print(' ', c, b['file'], b['size']) for c, b in sorted(j['builds'].items())]"
