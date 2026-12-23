#!/usr/bin/env python3
"""Find the retail addresses that a stage B unit's compiled object needs in the link (doc/data_sections.md, "Stage
B"). The part of SSX 3's scripts/unit_link_place.py that Tricky needs.

For each unit, every relocation of its compiled functions (obj/current) is paired with retail's instruction words by
tools/check_bytes.py, which learns the address each name resolves to. From that:
  * a COMMON symbol of the object (the type info objects `__ti...`, uninitialised globals) gets a line
    `<unit> =<symbol> <address>`: configure.py assigns it outright in the linker script;
  * a non-empty .bss/.sbss section gets `<unit> .bss <address>` when every reference agrees on one base: configure.py
    places it there as an INFO section (the binary holds no bss bytes);
  * an undefined name with no address in the symbol files is listed for config/linked_cxx_symbols.txt.

    tools/unit_link_place.py <unit>...            print the lines
    tools/unit_link_place.py --write <unit>...    merge them into config/linked_cxx_sections.txt
Run after `./configure.py -c --objects && ninja`.
"""
import os
import re
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import check_bytes as cb  # noqa: E402

ROOT = cb.ROOT
TABLE = os.path.join(ROOT, "config", "linked_cxx_sections.txt")


def object_path(unit):
    return os.path.join(ROOT, "obj", "current", os.path.basename(unit) + ".o")


def known(name):
    return cb.address_of(name) is not None


def bss_bases(obj, unit):
    """{section name: {base addresses}} for the object's .bss/.sbss, from retail's words at each reference."""
    out = {}
    names = {i: n for i, n in enumerate(obj.names) if n in (".bss", ".sbss") and obj.sh[i][5]}
    if not names:
        return out
    local_syms = {i: s for i, s in enumerate(obj.syms)}
    for tsec, rels in obj.rel.items():
        if not obj.names[tsec].startswith(".text"):
            continue
        func_at = sorted((s[1], s[0]) for s in obj.syms if s[5] == tsec and s[3] == 2)
        for k, (off, typ, si) in enumerate(rels):
            sym = obj.syms[si]
            if sym[5] not in names or typ != cb.R_HI16:
                continue
            lo = next(((o, t, x) for o, t, x in rels[k + 1:] if x == si and t == cb.R_LO16), None)
            if lo is None:
                continue
            fn = [f for f in func_at if f[0] <= off]
            if not fn:
                continue
            fstart, fname = fn[-1]
            ext = cb.retail_extent(unit, fname)
            if ext is None:
                continue
            raddr = ext[0]
            hi_r = cb.retail_word(raddr + off - fstart)
            lo_r = cb.retail_word(raddr + lo[0] - fstart)
            target = ((hi_r & 0xFFFF) << 16) + cb.sext16(lo_r & 0xFFFF)
            hi_c = obj.word(tsec, off)
            lo_c = obj.word(tsec, lo[0])
            addend = ((hi_c & 0xFFFF) << 16) + cb.sext16(lo_c & 0xFFFF) + sym[1]
            out.setdefault(names[sym[5]], set()).add((target - addend) & 0xFFFFFFFF)
    return out


def place(unit):
    lines, unknown = [], []
    cb.failures([unit])
    obj = cb.Obj(object_path(unit))
    commons = {s[0] for s in obj.syms if s[5] == 0xFFF2}
    for name in sorted(commons):
        addrs = cb.LEARNED.get(name)
        if known(name):
            addrs = {cb.address_of(name)} | (addrs or set())
        if addrs and len(addrs) == 1:
            lines.append(f"{unit} ={name} 0x{next(iter(addrs)):08X}")
        elif addrs:
            unknown.append(f"{name}: references disagree " + ", ".join(f"0x{a:08X}" for a in sorted(addrs)))
        else:
            unknown.append(f"{name}: COMMON, no reference from a compiled function")
    for sec, bases in sorted(bss_bases(obj, unit).items()):
        if len(bases) == 1:
            lines.append(f"{unit} {sec} 0x{next(iter(bases)):08X}")
        else:
            unknown.append(f"{sec}: bases " + ", ".join(f"0x{a:08X}" for a in sorted(bases)))
    for s in obj.syms:
        if s[5] == 0 and s[0] and s[4] == 1 and not known(s[0]) and s[0] not in commons:
            addrs = cb.LEARNED.get(s[0])
            if addrs and len(addrs) == 1:
                print(f"{s[0]} = 0x{next(iter(addrs)):08X};  # for config/linked_cxx_symbols.txt ({unit})")
            else:
                unknown.append(f"{s[0]}: undefined" + (" (retail " + ", ".join(f"0x{a:08X}" for a in sorted(addrs))
                                                        + ")" if addrs else ""))
    return lines, unknown


def main():
    args = sys.argv[1:]
    write = "--write" in args
    units = [a for a in args if not a.startswith("--")]
    new = []
    for unit in units:
        lines, unknown = place(unit)
        for l in lines:
            print(l)
        for u in unknown:
            print(f"# {unit}: {u}")
        new += lines
    if write and new:
        old = open(TABLE).read().split("\n") if os.path.exists(TABLE) else []
        keep = [l for l in old if l.strip()]
        keys = {tuple(l.split()[:2]) for l in new}
        keep = [l for l in keep if l.startswith("#") or tuple(l.split()[:2]) not in keys]
        head = [l for l in keep if l.startswith("#")]
        body = sorted(set(l for l in keep if not l.startswith("#")) | set(new))
        with open(TABLE, "w") as f:
            f.write("\n".join(head + body) + "\n")


if __name__ == "__main__":
    main()
