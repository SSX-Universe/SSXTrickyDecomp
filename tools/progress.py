#!/usr/bin/env python3
"""Prints the headline progress numbers without writing MATCHING.md or doc/progress.svg.

Needs the per-function objects (`./configure.py -c --objects && ninja -j3`), like tools/matching_report.py,
whose classification it uses, so the numbers equal the ones in MATCHING.md.
"""
import json
import os
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import matching_report as mr
import not_counted


def main():
    if not mr.OBJDIFF_JSON.exists() or not (mr.ROOT / "obj" / "current").exists():
        sys.exit("obj/target, obj/current or objdiff.json missing. Run `./configure.py -c --objects && ninja -j3` first.")
    os.chdir(mr.ROOT)
    units = json.loads(mr.OBJDIFF_JSON.read_text())["units"]
    no_src = {u["name"] for u in units if "base_path" not in u}
    left_out = no_src | set(not_counted.units())       # as MATCHING.md does
    rows = [r for r in mr.collect(units) if r[0] not in left_out]
    total, tb = len(rows), sum(r[3] for r in rows)
    for status in ("Matching", "Partial", "Not started"):
        n = sum(1 for r in rows if r[4] == status)
        print(f"{status:12} {n:6} functions ({n / total * 100:5.2f}%)")
    mb = sum(r[3] for r in rows if r[4] == "Matching")
    print(f"Code matched: {mb:,} of {tb:,} bytes ({mb / tb * 100:.2f}%)")


if __name__ == "__main__":
    main()
