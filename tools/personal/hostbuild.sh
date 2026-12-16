#!/bin/bash
# Rebuild the host test binary (tools/hostgiac, no sanitizer) in WSL from the working tree. HGV=aero: the
# Aerospace edition's (bin/hostgiac-aero; hg.sh with HGV=aero runs it).
REPO="$(cd "$(dirname "${BASH_SOURCE[0]}")/../.." && pwd)"
W="/mnt/$(echo "${REPO:1:1}" | tr 'A-Z' 'a-z')${REPO:2}"
MSYS_NO_PATHCONV=1 wsl.exe -d "${FLOWCE_WSL:-Ubuntu-24.04}" -- bash -c "cd $W && SAN= HG_BUILD=\$HOME/flowce/hostgiac JOBS=8 bash tools/hostgiac/build.sh ${HGV:-worktree}" 2>&1 | tr -d '\0' | grep -v "^  CXX" 
exit "${PIPESTATUS[0]}"
