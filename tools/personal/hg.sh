#!/bin/bash
# Run the host giac binary (tools/hostgiac, built in WSL) with arguments, from Windows Git Bash.
#   tools/personal/hg.sh -k -p -e "expr"        the calculator's do_run path, answer printed
#   tools/personal/hg.sh -S -e "expr"           the steps as text
# Arguments go through a file: wsl.exe re-parses its command line.
REPO="$(cd "$(dirname "${BASH_SOURCE[0]}")/../.." && pwd)"
W="/mnt/$(echo "${REPO:1:1}" | tr 'A-Z' 'a-z')${REPO:2}"
f="$REPO/tools/personal/.args_$$"
printf '%s\0' "$@" > "$f"
MSYS_NO_PATHCONV=1 wsl.exe -d "${FLOWCE_WSL:-Ubuntu-24.04}" -- bash -c "xargs -0 -a $W/tools/personal/.args_$$ \$HOME/flowce/hostgiac/bin/hostgiac-\${HGV:-worktree}" 2>&1 | tr -d '\0'
rc=${PIPESTATUS[0]}; rm -f "$f"; exit $rc
