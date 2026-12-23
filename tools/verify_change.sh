#!/bin/sh
# Gate for a change: nothing that matched may stop matching, and the full build must stay byte-identical.
#
# usage: tools/verify_change.sh [base]      (repo root; base = the commit you started from, default HEAD)
#
# 1. builds the per-function objects and regenerates MATCHING.md;
# 2. compares it with the base commit's MATCHING.md (tools/funcs_lost.py): DROP = a file has fewer Matching
#    functions, LOST-MATCH = a function was Matching and isn't now; names that vanished are listed so a rename
#    can be checked by hand;
# 3. checks that every function the compiled objects call exists (tools/check_callees.py), while they are complete,
#    and that no function that matches has a wrong switch jump table (tools/check_jumptables.py) or a wrong value in its own
#    data (tools/check_data.py): objdiff doesn't compare those. Differences in partials are only listed;
# 4. builds and links the full executable, which must end with "out/SLUS_203.26: OK".
# Exit status 0 only when there is no DROP, no LOST-MATCH, no unknown callee, no wrong jump table or
# data value, and the link is OK.
BASE="${1:-HEAD}"
cd "$(dirname "$0")/.." && . .venv/bin/activate || exit 1
T=$(mktemp -d)
git show "$BASE:MATCHING.md" > "$T/base.md" || exit 1
./configure.py -c --objects >/dev/null 2>&1
ninja -j3 2>&1 | grep -E "error|FAILED" -A2 | head -20
python3 tools/matching_report.py | head -1
python3 tools/funcs_lost.py "$T/base.md" MATCHING.md | tee "$T/lost.txt"
CALLEES=0
python3 tools/check_callees.py || CALLEES=1
TABLES=0
python3 tools/check_jumptables.py || TABLES=1
VALUES=0
python3 tools/check_data.py || VALUES=1
./configure.py -c >/dev/null 2>&1
LINK=$(ninja -j3 2>&1 | tail -1); echo "$LINK"
STATUS=0
grep -qE '^(DROP|LOST-MATCH)' "$T/lost.txt" && STATUS=1
[ $CALLEES = 0 ] || { echo "FAIL: compiled code calls symbols that nothing defines"; STATUS=1; }
[ $TABLES = 0 ] || { echo "FAIL: a matching function has a wrong jump table, or the tables could not be checked"; STATUS=1; }
[ $VALUES = 0 ] || { echo "FAIL: a matching function has a wrong value in its data, or the data could not be checked"; STATUS=1; }
case "$LINK" in *"out/SLUS_203.26: OK"*) ;; *) echo "FAIL: the linked executable is not byte-identical"; STATUS=1;; esac
rm -rf "$T"
[ $STATUS = 0 ] && echo "PASS" || echo "FAIL"
exit $STATUS
