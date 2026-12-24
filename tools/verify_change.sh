#!/bin/sh
# Gate for a change: nothing that matched may stop matching, and the full build must stay byte-identical.
#
# usage: tools/verify_change.sh [base]      (repo root; base = the commit you started from, default HEAD)
# JOBS=<n> sets how many compiles, and how many of the checks, run at once (default 2: other worktrees build too)
#
# 0. stops at once if a declaration differs from the definition of the same thing (tools/declarations.py: file, line and the
#    header it belongs in), or if that tool misses one of the wrong declarations its self-test plants. Two seconds;
# 1. builds the per-function objects and regenerates MATCHING.md;
# 2. compares it with the base commit's MATCHING.md (tools/funcs_lost.py): DROP = a file has fewer Matching
#    functions, not counting those that match in another file now (by address), LOST-MATCH = a function was Matching
#    and isn't now, LOST-COPY = the same for a copy the compiler wrote (tools/inline_copies.py); names that vanished
#    are listed so a rename can be checked by hand;
# 3. checks that every function the compiled objects call exists (tools/check_callees.py), while they are complete,
#    and that no function that matches has a wrong switch jump table (tools/check_jumptables.py) or a wrong value in its own
#    data (tools/check_data.py): objdiff doesn't compare those. Differences in partials are only listed. Every
#    address in a function that matches must be retail's (tools/check_addresses.py), but for the findings explained in
#    doc/evidence/addresses_known.tsv, whose rows must all still occur. Every vtable
#    must be retail's, slot by slot, but for the slots in doc/evidence/vtables_known.tsv, a list that can only shrink
#    (tools/check_vtables.py), and a function with inline asm needs its row of evidence (tools/check_asm_rows.py). The rules
#    that count the compiler's copies must reject every wrong pairing planted in these objects (tools/inline_copies.py
#    --selftest);
# 4. builds and links the full executable, which must end with "out/SLUS_203.26: OK".
# Where EA's library units can't be built (no SN compiler, see tools/cc/README.md), it says so and checks the
# rest: their functions count neither as matching nor as lost, and MATCHING.md and the graphic stay as they are.
# Where game code can't be compiled (no Wine or 991111b) or lib/spch can't (no 990721), it fails at once. The matching
# build needs none of them: `./configure.py -c && ninja` must still end with "out/SLUS_203.26: OK".
# Exit status 0 only when there is no DROP, no LOST-MATCH, no LOST-COPY, no unknown callee, no wrong jump table,
# data value, address or vtable slot, no declaration that differs from its definition, no inline asm without evidence, no wrong
# copy accepted, and the link is OK.
BASE="${1:-HEAD}"
cd "$(dirname "$0")/.." && . .venv/bin/activate || exit 1
T=$(mktemp -d)
trap 'rm -rf "$T"' EXIT
STATUS=0
NOTE=
git show "$BASE:MATCHING.md" > "$T/base.md" && git show "$BASE:config/us/symbol_addrs.txt" > "$T/base_symbols.txt" || exit 1
python3 tools/declarations.py --selftest || { echo "FAIL: tools/declarations.py misses a wrong declaration, or could not run"; exit 1; }
python3 tools/declarations.py || {
    echo "FAIL: the declarations above differ from the definition. There is one declaration for each thing, in the header of the"
    echo "      file that defines it: take yours out and include that header. A case that has to stay needs a row with its reason in"
    echo "      doc/evidence/declarations_known.tsv"
    exit 1
}
configure() { ./configure.py -c "$@" >"$T/configure.log" 2>&1 || { tail -5 "$T/configure.log"; echo "FAIL: configure.py stopped"; exit 1; }; }
configure --objects
if grep -q "^warning: ee-gcc 2.9-991111b" "$T/configure.log"; then
    grep -A4 "^warning: ee-gcc 2.9-991111b" "$T/configure.log"
    echo "FAIL: game code can't be compiled here, so no function was checked. The matching build doesn't need that compiler:"
    echo "      ./configure.py -c && ninja"
    exit 1
fi
if grep "^warning: ee-gcc 2.9-ee-990721" "$T/configure.log"; then
    echo "FAIL: tools/cc/ee-990721 is missing, so lib/spch can't be compiled here and no function was checked. How to install it:"
    echo "      tools/cc/README.md. The matching build doesn't need that compiler: ./configure.py -c && ninja"
    exit 1
fi
UNBUILT=$(grep -c '"not_built": true' objdiff.json)
REPORT=MATCHING.md
if [ "$UNBUILT" = 0 ]; then
    ninja -j"${JOBS:-2}" 2>&1 | grep -E "error|FAILED" -A2 | head -20
    python3 tools/matching_report.py > "$T/report.log" || STATUS=1
else
    grep -A4 "^warning: SN ee-gcc" "$T/configure.log"
    echo "NOT BUILT: $UNBUILT EA library units. Their matches are not counted below, and neither checked nor lost."
    REPORT="$T/new.md"
    ninja -j"${JOBS:-2}" $(ninja -t targets all | sed -e '/_sn_ee_as$/d' -e 's/: [a-z0-9_]*$//') 2>&1 | grep -E "error|FAILED" -A2 | head -20
    python3 tools/matching_report.py --without-libraries "$REPORT" > "$T/report.log" || STATUS=1
fi
head -1 "$T/report.log"
sed -n '/without a row/,$p' "$T/report.log"        # listed only: the rows are written with the reports
[ $STATUS = 0 ] || echo "FAIL: no matching report"
LOST=0
python3 tools/funcs_lost.py "$T/base.md" "$REPORT" "$T/base_symbols.txt" config/us/symbol_addrs.txt \
    > "$T/lost.txt" || LOST=1       # no pipe: it would hide a crash
cat "$T/lost.txt"
# The checks of step 3 only read the build, so JOBS of them run at once, the slowest first. Each has its own files for what it
# prints and for its exit code, and all of them have ended before the first is shown. inline_copies.py comes behind them,
# because it starts JOBS processes itself.
CHECK='out=$0/$2 base=$1 tool=$3; shift 3; [ "$1" != --base ] || set -- --base "$base"
    python3 "tools/$tool" "$@" > "$out.out" 2> "$out.err"; echo $? > "$out.code"'
printf '%s\n' "addresses check_addresses.py" "data check_data.py" "vtables check_vtables.py --base" \
    "jumptables check_jumptables.py" "callees check_callees.py" "asm_rows check_asm_rows.py" |
    xargs -L 1 -P "${JOBS:-2}" sh -c "$CHECK" "$T" "$BASE"
sh -c "$CHECK" "$T" "$BASE" copies inline_copies.py --selftest
show() {        # without an exit code it never ended: that fails too
    cat "$T/$1.out"
    cat "$T/$1.err" >&2
    [ "$(cat "$T/$1.code")" = 0 ]
}
CALLEES=0
show callees || CALLEES=1
TABLES=0
show jumptables || TABLES=1
VALUES=0
show data || VALUES=1
ADDRESSES=0
show addresses || ADDRESSES=1
VTABLES=0
show vtables || VTABLES=1
ASMROWS=0
show asm_rows || ASMROWS=1
COPIES=0
show copies || COPIES=1
configure
LINK=$(ninja -j"${JOBS:-2}" 2>&1 | tail -1); echo "$LINK"
grep -qE '^(DROP|LOST-MATCH|LOST-COPY)' "$T/lost.txt" && STATUS=1
[ $LOST = 0 ] || { echo "FAIL: the two reports could not be compared (tools/funcs_lost.py)"; STATUS=1; }
[ $CALLEES = 0 ] || { echo "FAIL: compiled code calls symbols that nothing defines"; STATUS=1; }
[ $TABLES = 0 ] || { echo "FAIL: a matching function has a wrong jump table, or the tables could not be checked"; STATUS=1; }
[ $VALUES = 0 ] || { echo "FAIL: a matching function has a wrong value in its data, or the data could not be checked"; STATUS=1; }
[ $ADDRESSES = 0 ] || { echo "FAIL: a matching function uses another address than retail, or they could not be checked"; STATUS=1; }
[ $VTABLES = 0 ] || { echo "FAIL: a vtable has a wrong slot, or the list of known ones isn't right, or they could not be checked"; STATUS=1; }
[ $ASMROWS = 0 ] || { echo "FAIL: a function with inline asm has no row in doc/evidence/handwritten_asm.tsv"; STATUS=1; }
[ $COPIES = 0 ] || { echo "FAIL: tools/inline_copies.py accepts a wrong pairing, or its selftest could not run"; STATUS=1; }
case "$LINK" in *"out/SLUS_203.26: OK"*) ;; *) echo "FAIL: the linked executable is not byte-identical"; STATUS=1;; esac
[ "$UNBUILT" = 0 ] || NOTE=" (without the $UNBUILT EA library units, which were not built)"
[ $STATUS = 0 ] && echo "PASS$NOTE" || echo "FAIL$NOTE"
exit $STATUS
