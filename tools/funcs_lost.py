#!/usr/bin/env python3
"""Compare two MATCHING.md reports: python3 tools/funcs_lost.py <base MATCHING.md> <new MATCHING.md>

Prints DROP <file> <before> <after> for a file whose Matching count went down, LOST-MATCH <function> for a
function that was Matching and is now Partial, and the Matching functions whose name no longer appears
(usually a rename or a file move: check them by hand). Units the new report lists as "not built" (EA libraries on a
machine without Wine, see matching_report.py) are left out of the comparison. Used by tools/verify_change.sh.
"""
import re, sys


def parse(path, skip=()):
    funcs, files, unit = {}, {}, None
    for l in open(path, encoding="utf-8"):
        m = re.match(r"^### `([^`]+)`", l)
        if m:
            unit = m.group(1) if m.group(1) not in skip else None
            continue
        m = re.match(r"^\| `([^`]+)` \| (Matching|Partial)\b", l)
        if m and unit:
            funcs[m.group(1)] = m.group(2)
            if m.group(2) == "Matching":
                files[unit] = files.get(unit, 0) + 1
    return funcs, files


unbuilt = set(re.findall(r"^- not built: `([^`]+)`", open(sys.argv[2], encoding="utf-8").read(), re.M))
(fa, ua), (fb, ub) = parse(sys.argv[1], unbuilt), parse(sys.argv[2])
if unbuilt:
    every = sum(parse(sys.argv[1])[1].values())
    print("not built, so not compared: %d units with %d matching functions in the base" % (len(unbuilt), every - sum(ua.values())))
for u in sorted(ua):
    if ub.get(u, 0) < ua[u] and u in ub:
        print("DROP %s %d %d" % (u, ua[u], ub[u]))
for k, v in sorted(fa.items()):
    if v == "Matching" and fb.get(k) == "Partial":
        print("LOST-MATCH", k)
gone = [k for k, v in fa.items() if v == "Matching" and k not in fb]
total_a, total_b = sum(ua.values()), sum(ub.values())
print("matching: %d -> %d" % (total_a, total_b))
if gone:
    print("renamed, moved or gone (were Matching, check by hand): %d" % len(gone))
    for k in sorted(gone):
        print("  ", k)
