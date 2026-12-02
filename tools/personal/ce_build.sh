#!/bin/bash
# Personal-edition CE build (Windows Git Bash -> WSL Ubuntu-24.04, CE toolchain v15.0).
# Snapshots the working tree (uncommitted edits included, as tools/dev/build.sh does) and runs
# upstream's tools/dev/wsl_build_v15.sh with this machine's paths.
#   tools/personal/ce_build.sh <variant>      e.g. en-steps-p0011-v15 (upstream default),
#   append -nightly for the CE nightly toolchain (clang 22, ~/flowce/cedevn): what upstream releases use
# Output: \wsl$\Ubuntu-24.04\home/<user>/flowce/kb/out/<variant>/ (AppIns*.8xv, _DEMO.bin, DEMO.map)
set -euo pipefail
REPO="$(cd "$(dirname "${BASH_SOURCE[0]}")/../.." && pwd)"
VARIANT="${1:?variant}"
NL=""
case "$VARIANT" in *-nightly) VARIANT="${VARIANT%-nightly}"; NL="NIGHTLY=1 CEDEVN=\$HOME/flowce/cedevn/CEdev" ;; esac
DISTRO="${FLOWCE_WSL:-Ubuntu-24.04}"
snapshot() {
  local dir="$1" idx tree commit
  idx="$(mktemp -u)"
  tree=$(cd "$dir" && GIT_INDEX_FILE="$idx" git read-tree HEAD && GIT_INDEX_FILE="$idx" git add -A . && GIT_INDEX_FILE="$idx" git write-tree)
  rm -f "$idx"
  commit=$(cd "$dir" && git commit-tree "$tree" -p HEAD -m "devbuild snapshot")
  git -C "$dir" update-ref refs/devbuild/snapshot "$commit"
  echo "$commit"
}
giac=$(snapshot "$REPO/src/giac")
super=$(snapshot "$REPO")
[ -n "$giac" ] && [ -n "$super" ] || { echo "[build] snapshot failed"; exit 1; }
echo "[build] snapshot repo=${super:0:10} giac=${giac:0:10} variant=$VARIANT"
W="/mnt/$(echo "${REPO:1:1}" | tr 'A-Z' 'a-z')${REPO:2}"
MSYS_NO_PATHCONV=1 wsl.exe -d "$DISTRO" -- bash -c "$NL ${PAD_TO:+PAD_TO=$PAD_TO} KB=\$HOME/flowce/kb CEDEV15=\$HOME/flowce/cedev15/CEdev bash $W/tools/dev/wsl_build_v15.sh $W $VARIANT $super $giac" 2>&1 | tr -d '\0'
exit "${PIPESTATUS[0]}"
