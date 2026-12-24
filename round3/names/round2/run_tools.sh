#!/bin/sh
# run_tools.sh <worktree>: the tools' part of round 2 of the names. follow2.sh runs it in a worker's tree; refs/names/r2-tools was made with it.
HERE=$(cd "$(dirname "$0")" && pwd); W=$(cd "$1" && pwd) || exit 1
WORK=$(mktemp -d "$(git -C "$W" rev-parse --absolute-git-dir)/members.XXXXXX") || exit 1
python3 -B "$HERE/../apply.py" --follow --desc "$W" "$HERE/globals.tsv" "$HERE/functions.tsv" &&
python3 -B "$HERE/../apply_members.py" --desc -j4 --work "$WORK/w" "$W" "$HERE/members.tsv" &&
python3 -B "$HERE/../apply_classes.py" --follow "$W" "$HERE/classes.tsv"
r=$?; rm -rf "$WORK"; exit $r
