#!/usr/bin/env bash
# Prepare a git worktree of this repository for decomp work: link the git-ignored pieces from the main
# checkout, then split and build the objects so tools/check_func.py works.
# usage: tools/worker_setup.sh [main checkout]      (run from the worktree root; default /home/glitcher/ssxtricky)
set -euo pipefail
MAIN="${1:-/home/glitcher/ssxtricky}"
[ "$(realpath .)" = "$(realpath "$MAIN")" ] && { echo "run this in a worktree, not the main checkout"; exit 1; }

link() {  # link <path>: point the worktree's <path> at the main checkout's, unless it already exists
    if [ ! -e "$1" ] && [ -e "$MAIN/$1" ]; then
        mkdir -p "$(dirname "$1")"
        ln -s "$MAIN/$1" "$1"
    fi
}
link disc
link .venv
link tools/binutils
link tools/cc/ee-991111-01
link tools/objdiff

. .venv/bin/activate
./configure.py -c --objects > /dev/null
ninja -j3 > /dev/null
echo "worktree ready: tools/check_func.py <unit> <symbol> works"
