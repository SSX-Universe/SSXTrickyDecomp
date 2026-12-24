#!/bin/bash
# Renames our cAIUnknown730 to EA's cGame, and gives __ti11cGameModule its address. Run it in the root of a clean checkout:
#   bash ~/tricky-workers/notes/rename_cgame.sh
# Evidence: the vtable at 0x00386980 has cGame's type-info function (0x00181DE8), and all four copies of __tf11cGameModule load
# the type_info object at 0x003BBB58. The script changes files and regenerates asm/; it doesn't commit. Afterwards: a build from
# an empty obj/current, then `python3 tools/check_vtables.py --write`.
set -e
OLD=cAIUnknown730; NEW=cGame; DIRS="src include config doc"
[ -f configure.py ] || { echo "run it in the root of the project"; exit 1; }
[ -z "$(git status --porcelain --untracked-files=no)" ] || { echo "the checkout has changes: commit them first"; exit 1; }
# Nothing else may be called cGame yet: no declaration, and no mangled name but the type-info functions and the vtable.
if git grep -nE "\b(class|struct|union|enum|typedef)\b[^;(]*\b$NEW\b" -- $DIRS | grep -v "//.*\b$NEW\b"; then echo "$NEW is declared already"; exit 1; fi
if git grep -nE "[0-9A-Za-z_]*5$NEW\b" -- config | grep -vE "__tf5$NEW |__ti5$NEW |_vt\\\$5$NEW "; then echo "a symbol of $NEW exists already"; exit 1; fi
before=$(grep -c ' = 0x' config/us/symbol_addrs.txt)
FILES=$(git grep -lE "$OLD" -- $DIRS)
# The mangled form first: ${#OLD} is the length prefix in every position (class, argument, pointer, after T1 or N).
sed -i "s/${#OLD}$OLD/${#NEW}$NEW/g; s/\b$OLD\b/$NEW/g" $FILES
. .venv/bin/activate
grep -q "^__ti11cGameModule = " config/us/symbol_addrs.txt || python3 tools/rename_symbol.py --data 0x003BBB58 __ti11cGameModule --size 0x8
echo "== files changed"; git diff --stat | tail -1
echo "== entries in symbol_addrs.txt: $before before, $(grep -c ' = 0x' config/us/symbol_addrs.txt) now (one more: __ti11cGameModule)"
echo "== names given twice (must be none)"; grep -oE '^[^ ]+ = 0x' config/us/symbol_addrs.txt | sort | uniq -d
echo "== wrong length prefix (must be none)"; git grep -nE "(^|[^0-9])([0-46-9]|[0-9]+[0-46-9])$NEW\b" -- $DIRS || true
echo "== left over (must be none)"; git grep -n "$OLD" -- $DIRS tools configure.py || true
echo "== comments and lines that may need a look"; git diff -U0 | grep -E "^\+.*(//|unnamed|unknown).*\b$NEW\b" || true
python3 configure.py -c --objects > /dev/null; echo "== asm regenerated"
