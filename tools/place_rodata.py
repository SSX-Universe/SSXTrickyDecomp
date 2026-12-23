#!/usr/bin/env python3
"""Add INCLUDE_RODATA lines for a unit whose .rodata piece is its own (`.rodata, <unit>` in the yaml).

With rodata migration, splat moves constants used by a single function into that function's .s file
(emitted where its INCLUDE_ASM is). Every other symbol in the piece needs an INCLUDE_RODATA line, and the
unit's .rodata only comes out byte-identical if all of them are emitted in address order. This script
takes the undefined data symbols from a failed link (or --syms), finds the migrated symbols in the unit's
function files, and inserts each INCLUDE_RODATA just before the INCLUDE_ASM of the function that owns the
next migrated symbol (or at the end of the file).

    python3 tools/place_rodata.py <unit> --syms D_0048DD40,D_0048DDD8,...
    python3 tools/place_rodata.py <unit> --from-link /tmp/nj.log [--range 0xLO,0xHI]
--range keeps only the symbols inside the unit's own piece (needed when the link log covers several units).
Then run ./configure.py -c (splat emits the INCLUDE_RODATA files) and ninja: it must end with out/SLUS_203.26: OK.
"""
import glob, os, re, sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))


_named = {}


def addr(sym):
    m = re.search(r"_([0-9A-F]{8})$", sym)
    if m:
        return int(m.group(1), 16)
    if not _named:        # a named constant (a vtable, a table): its address is in symbol_addrs.txt
        for line in (l for f in ("symbol_addrs.txt", "sdk_symbol_addrs.txt", "eac_symbol_addrs.txt")
                     for l in open(os.path.join(ROOT, "config", "us", f), encoding="utf-8", errors="replace")):
            n = re.match(r"\s*(\S+)\s*=\s*0x([0-9A-Fa-f]+)\s*;", line)
            if n:
                _named[n.group(1)] = int(n.group(2), 16)
    return _named.get(sym)


def main():
    unit = sys.argv[1]
    if "--syms" in sys.argv:
        syms = sys.argv[sys.argv.index("--syms") + 1].split(",")
    else:
        log = open(sys.argv[sys.argv.index("--from-link") + 1], encoding="utf-8", errors="replace").read()
        syms = sorted(set(re.findall(r"undefined reference to `([^']+)'", log)))
        syms = [s for s in syms if addr(s)]
    if "--range" in sys.argv:      # keep only the symbols inside the unit's piece: --range 0xLO,0xHI (VRAM)
        lo, hi = (int(x, 16) for x in sys.argv[sys.argv.index("--range") + 1].split(","))
        syms = [s for s in syms if lo <= addr(s) < hi]
    # migrated symbols: glabels inside the .rodata block of each function file
    migrated = []   # (addr, sym, function)
    src_path = os.path.join(ROOT, "src", unit + ".cpp")
    if not os.path.exists(src_path):
        src_path = src_path[:-2]
    src_text = open(src_path, encoding="utf-8").read()
    funcs = set(re.findall(r'^INCLUDE_ASM(?:_FILE)?\("[^"]+", (?:[\w$]+, )?([^)]+)\);', src_text, re.M))
    for p in glob.glob(os.path.join(ROOT, "asm", "nonmatchings", unit, "*.s")):
        func = os.path.basename(p)[:-2]
        if func not in funcs:          # an INCLUDE_RODATA file, not a function
            continue
        in_rodata = False
        for line in open(p, encoding="utf-8", errors="replace"):
            if line.startswith(".section"):
                in_rodata = ".rodata" in line
            m = re.match(r"(?:glabel|dlabel|jlabel) (\S+)", line)
            if m and in_rodata and addr(m.group(1)):
                migrated.append((addr(m.group(1)), m.group(1), func))
    migrated.sort()
    src = open(src_path, encoding="utf-8").read()
    order = [m.group(1) for m in re.finditer(r'^INCLUDE_ASM(?:_FILE)?\("[^"]+", (?:[\w$]+, )?([^)]+)\);', src, re.M)]
    pos = {f: i for i, f in enumerate(order)}
    # the migrated symbols must already be in function order, or no placement can work
    seq = [pos[f] for _, _, f in migrated]
    if seq != sorted(seq):
        sys.exit("migrated rodata isn't in function order; the piece boundaries are probably wrong")
    # anchors: every rodata symbol already emitted, with the source line it's emitted at (a migrated one at
    # its function's INCLUDE_ASM, an included one at its INCLUDE_RODATA line). Each new symbol goes just
    # before the anchor with the next higher address, so repeated runs keep the address order.
    existing = set(re.findall(rf'^INCLUDE_RODATA\("{re.escape(unit)}", ([^)]+)\);', src, re.M))
    syms = [s for s in syms if s not in existing]
    added_end = 0
    for s in sorted(syms, key=addr):
        anchors = [(a, f'INCLUDE_ASM("{unit}", {f});') for a, _, f in migrated]
        anchors += [(addr(e), f'INCLUDE_RODATA("{unit}", {e});')
                    for e in re.findall(rf'^INCLUDE_RODATA\("{re.escape(unit)}", ([^)]+)\);', src, re.M)]
        nxt = min((x for x in anchors if x[0] > addr(s)), default=None)
        line = f'INCLUDE_RODATA("{unit}", {s});\n\n'
        if nxt:
            src = src.replace(nxt[1], line + nxt[1], 1)
        else:
            src = src.rstrip("\n") + "\n\n" + line
            added_end += 1
    open(src_path, "w", encoding="utf-8", newline="\n").write(src)
    print(f"{len(syms)} INCLUDE_RODATA lines added ({added_end} at the end); {len(migrated)} migrated symbols")


if __name__ == "__main__":
    main()
