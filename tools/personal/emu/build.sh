#!/bin/bash
# Build the headless CEmu (WSL side; called from Git Bash with the repo's WSL path):
#   MSYS_NO_PATHCONV=1 wsl.exe -d Ubuntu-24.04 -- bash /mnt/c/.../tools/personal/emu/build.sh /mnt/c/.../emu/CEmu
# CEmu v2.0's source (emu/CEmu, git-ignored) is copied to ~/flowce/CEmu, patched (upstream's patch_cemu.py:
# the dbg_printf console; trace_patch.py: the instruction ring), and its core linked with cemu_headless.c
# into ~/flowce/CEmu/cemu-headless, where tools/emu/cemu.py looks for it (KB=~/flowce/kb: $KB/CEmu).
set -euo pipefail
HERE=$(cd "$(dirname "$0")" && pwd); REPO=$(cd "$HERE/../../.." && pwd)
SRC=${1:?CEmu source dir}
DST=$HOME/flowce/kb/CEmu
mkdir -p "$DST"
rsync -a --delete --exclude .git "$SRC/" "$DST/"
# (upstream's tools/emu/patch_cemu.py targets an older CEmu: not applied)
python3 "$HERE/trace_patch.py" "$DST"
make -s -C "$DST/core" -j8 CFLAGS='-Wall -fPIC -O2 -std=gnu11 -w' lib
mkdir -p "$DST/tests/autotester"
gcc -O2 -w -I"$DST" -o "$DST/tests/autotester/cemu-headless" "$HERE/cemu_headless.c" "$DST/core/libcemucore.a" -lm -lpthread
echo "built $DST/tests/autotester/cemu-headless"
