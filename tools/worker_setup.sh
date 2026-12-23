#!/usr/bin/env bash
# Prepare a git worktree of this repository for decomp work: link the git-ignored pieces from the main
# checkout, then split and build the objects so tools/check_func.py works.
# usage: tools/worker_setup.sh [main checkout]      (run from the worktree root; default: the repository's main worktree)
# JOBS=<n> sets how many compiles run at once (default 2: other worktrees build too)
set -euo pipefail
MAIN="${1:-$(git worktree list --porcelain | sed -n '1s/^worktree //p')}"
[ "$(realpath .)" = "$(realpath "$MAIN")" ] && { echo "run this in a worktree, not the main checkout"; exit 1; }

link() {  # link <path>: point the worktree's <path> at the main checkout's real one, unless it already exists
    if [ -L "$MAIN/$1" ]; then
        echo "$MAIN/$1 is a symlink, not the real thing: fix the main checkout first"; exit 1
    fi
    if [ ! -e "$1" ] && [ -e "$MAIN/$1" ]; then
        mkdir -p "$(dirname "$1")"
        ln -s "$MAIN/$1" "$1"
    fi
}
link disc
link .venv
link tools/binutils
link tools/cc/ee-991111-01
link tools/cc/ee-991111              # game code: preprocessor and assembler
link tools/cc/ee-991111b             # game code: cc1plus, run with Wine
link tools/cc/ee-990721              # lib/spch: compiler and assembler
link tools/cc/eegcc-2.95.3-V1.14     # EA library units only; run with Wine
link tools/objdiff
[ -e tools/cc/eegcc-2.95.3-V1.14 ] || echo "no SN compiler in $MAIN/tools/cc/eegcc-2.95.3-V1.14: EA library units will not build, see tools/cc/README.md"

for c in ee-991111 ee-991111b; do
    [ -e "tools/cc/$c" ] || { echo "no $MAIN/tools/cc/$c: game code can't be compiled without it, see tools/cc/README.md"; exit 1; }
done
[ -e tools/cc/ee-990721 ] || { echo "no $MAIN/tools/cc/ee-990721: lib/spch can't be compiled without it, see tools/cc/README.md"; exit 1; }

. .venv/bin/activate
./configure.py -c --objects > /dev/null
ninja -j"${JOBS:-2}" | tail -3
[ -f disc/SLUS_203.26 ] || { echo "disc/SLUS_203.26 is missing"; exit 1; }
echo "worktree ready: tools/check_func.py <unit> <symbol> works"
