#!/bin/bash
# Git Bash wrapper: run tools/personal/emu/run.py in WSL on the user's ROM (kept in WSL ~/flowce/rom, never in the repo).
#   tools/personal/emu/emu.sh <rom|state.ce> <shot subdir> step [step ...]
# Screens: \\wsl.localhost\Ubuntu-24.04\home\<user>\flowce\shots\<subdir>\*.png; states: ~/flowce/states.
REPO="$(cd "$(dirname "${BASH_SOURCE[0]}")/../../.." && pwd)"
W="/mnt/$(echo "${REPO:1:1}" | tr 'A-Z' 'a-z')${REPO:2}"
src=$1 sub=$2; shift 2
f="$REPO/tools/personal/.steps_$$"; printf '%s\n' "$@" > "$f"
MSYS_NO_PATHCONV=1 wsl.exe -d "${FLOWCE_WSL:-Ubuntu-24.04}" -- bash -c "KB=\$HOME/flowce/kb KHICAS_ROM=\$(ls \$HOME/flowce/rom/*.rom | head -1) python3 $W/tools/personal/emu/run.py $src \$HOME/flowce/shots/$sub @$W/tools/personal/.steps_$$" 2>&1 | tr -d '\0'
rc=${PIPESTATUS[0]}; rm -f "$f"; exit $rc
