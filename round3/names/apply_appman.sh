#!/bin/sh
# apply_appman.sh <worktree>: D_00337C58 becomes cAppMan::TheAppMan (a class static, which apply.py doesn't do); w08's script and evidence:
# ~/tricky-workers/notes/rename_globals.py, notes/global_names.md. Does nothing in a tree without the old name.
cd "$1" && T=$(mktemp -d) && echo 'D_00337C58 _7cAppMan$TheAppMan cAppMan::TheAppMan' > "$T/map" || exit 1
grep -rq '\bD_00337C58\b' src || { rm -r "$T"; echo "no D_00337C58 left"; exit 0; }
python3 -B "$HOME/tricky-workers/notes/rename_globals.py" "$T/map"; r=$?; rm -r "$T"; exit $r
