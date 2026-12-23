#!/usr/bin/env python3
"""Find where retail holds a stage B unit's compiled data, and cut the unit's piece out of an unnamed entry
(doc/data_sections.md, "Stage B"; SSX 3's scripts/unit_link_carve.py).

For each unit, its compiled section (obj/current, the -DSKIP_ASM build) is searched for in the retail section, with
the relocated words left out of the compare. Each place it occurs is printed with the yaml entry that holds it.
With --write, a unit whose bytes occur in exactly one place inside an unnamed (no unit) undotted entry gets its own
undotted entry there: `[start, rodata, <unit>]`, followed by an unnamed entry for the rest. Undotted entries are
files splat extracts from retail, so the INCLUDE_ASM build doesn't change; the link must still say OK.

    tools/unit_link_carve.py [--section rodata|data] [--write] <unit>...
Run after `./configure.py -c --objects && ninja`.
"""
import argparse
import os
import re
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import check_bytes as cb  # noqa: E402

ROOT = cb.ROOT
YAML = os.path.join(ROOT, "config", "us", "ssxdvd.yaml")
SECTIONS = {"rodata": (0x260700, 0x2BC790), "data": (0x21E300, 0x2606D0)}       # file offsets


def yaml_entries():
    out = []
    for n, line in enumerate(open(YAML).read().split("\n")):
        m = re.match(r"(\s*)- \[(0x[0-9A-Fa-f]+)(?:, *([.\w]+))?(?:, *([^\]]+))?\]", line)
        if m:
            out.append((int(m.group(2), 16), m.group(3) or "", (m.group(4) or "").strip(), n, m.group(1)))
            continue
        m = re.match(r"\s*- \{.*?start: *(0x[0-9A-Fa-f]+)", line)
        if m:
            out.append((int(m.group(1), 16), "", "", n, ""))
    return out


def compiled(unit, section):
    obj = cb.Obj(os.path.join(ROOT, "obj", "current", os.path.basename(unit) + ".o"))
    idx = [i for i, n in enumerate(obj.names) if n == "." + section]
    if not idx:
        return None, set()
    data = obj.section_bytes(idx[0])
    masked = {off for off, _t, _s in obj.rel.get(idx[0], [])}
    return data, masked


def find(data, masked, section):
    lo, hi = SECTIONS[section]
    blob = cb.RETAIL
    # anchor on the longest run of unmasked bytes
    best, run, start = (0, 0), 0, 0
    for i in range(0, len(data), 4):
        if i in masked:
            run = 0
            continue
        if run == 0:
            start = i
        run += 4
        if run > best[1]:
            best = (start, run)
    a0, alen = best
    key = data[a0:a0 + alen]
    hits = []
    p = blob.find(key, lo, hi)
    while p >= 0:
        base = p - a0
        if base % 8 == 0 and all(blob[base + i:base + i + 4] == data[i:i + 4]
                                 for i in range(0, len(data) - len(data) % 4, 4) if i not in masked) \
                and blob[base + len(data) - len(data) % 4:base + len(data)] == data[len(data) - len(data) % 4:]:
            hits.append(base)
        p = blob.find(key, p + 4, hi)
    return hits


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("units", nargs="+")
    ap.add_argument("--section", default="rodata", choices=sorted(SECTIONS))
    ap.add_argument("--write", action="store_true")
    args = ap.parse_args()
    lines = open(YAML).read().split("\n")
    edits = []
    for unit in args.units:
        data, masked = compiled(unit, args.section)
        if not data:
            print(f"{unit}: no .{args.section}")
            continue
        hits = find(data, masked, args.section)
        ents = yaml_entries()
        desc = []
        for h in hits:
            i = max(k for k, e in enumerate(ents) if e[0] <= h)
            e, nxt = ents[i], ents[i + 1]
            desc.append(f"0x{h:X} in [0x{e[0]:X}, {e[1]}, {e[2] or '-'}] (to 0x{nxt[0]:X})")
        print(f"{unit}: .{args.section} 0x{len(data):X} bytes: " + ("; ".join(desc) if desc else "not found"))
        if args.write and len(hits) == 1:
            h = hits[0]
            i = max(k for k, e in enumerate(ents) if e[0] <= h)
            e, nxt = ents[i], ents[i + 1]
            end = h + ((len(data) + 7) & ~7)
            if e[1] != args.section or e[2] or end > nxt[0]:
                print(f"  not written: the place is in a named or dotted entry, or past its end")
                continue
            new = []
            if h > e[0]:
                new.append(f"{e[4]}- [0x{e[0]:x}, {args.section}]")
            new.append(f"{e[4]}- [0x{h:x}, {args.section}, {unit}]")
            if end < nxt[0]:
                new.append(f"{e[4]}- [0x{end:x}, {args.section}]")
            if any(n == e[3] for n, _ in edits):
                print("  not written: another unit is cut from the same entry in this run; run again")
                continue
            edits.append((e[3], new))
    for n, new in sorted(edits, reverse=True):
        lines[n:n + 1] = new
    if edits:
        open(YAML, "w").write("\n".join(lines))
        print(f"{len(edits)} entries cut")


if __name__ == "__main__":
    main()
