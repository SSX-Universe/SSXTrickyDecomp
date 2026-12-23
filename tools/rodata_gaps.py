#!/usr/bin/env python3
"""Find the bytes of each owned .rodata piece that no emitted symbol covers, and give them labels.

A unit that owns its .rodata piece (`[0x..., .rodata, <unit>]` in the yaml) emits only the symbols splat has
labels for: constants migrated into its functions' asm files and its INCLUDE_RODATA lines. Bytes that no label
starts (nothing in the executable refers to them) are part of no file, so the piece links short and every
address after it moves. The type-name strings that GCC writes behind a unit's own data for the classes of its
headers (13cSoundManager...) are the usual case.

This reads the asm files splat wrote for each unit and the retail executable, and lists every run of bytes in the
unit's piece that no file covers and that isn't alignment padding the next symbol's `.align` puts back.
--write adds a D_<address> label for each run to config/us/rodata_labels.txt (one of splat's symbol files);
run ./configure.py -c, then tools/place_rodata.py <unit> --syms ... (printed) to add the INCLUDE_RODATA lines.

    python3 tools/rodata_gaps.py [unit ...]           print the runs
    python3 tools/rodata_gaps.py --write [unit ...]   and write the labels
"""
import glob, os, re, sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
YAML = os.path.join(ROOT, "config", "us", "ssxdvd.yaml")
ELF = os.path.join(ROOT, "disc", "SLUS_203.26")
LABELS = os.path.join(ROOT, "config", "us", "rodata_labels.txt")
DELTA = 0xFF000

LINE = re.compile(r"/\* ([0-9A-F]+) ([0-9A-F]{8})(?: [0-9A-F]+)? \*/\s+\.(\w+)\s*(.*)")
SIZE = {"word": 4, "float": 4, "dword": 8, "double": 8, "short": 2, "half": 2, "hword": 2, "byte": 1}


def pieces():
    rows = []
    for line in open(YAML, encoding="utf-8"):
        m = re.match(r"\s*- \[0x([0-9a-f]+), ([.\w]+)(?:, ([^\]#]+))?\]", line)
        if m:
            rows.append((int(m.group(1), 16), m.group(2), (m.group(3) or "").strip()))
        else:
            m = re.match(r"\s*- \{.*start: 0x([0-9a-f]+)", line)
            if m:
                rows.append((int(m.group(1), 16), "other", ""))
    return [(s + DELTA, rows[i + 1][0] + DELTA, u) for i, (s, k, u) in enumerate(rows) if k == ".rodata"]


def asciz_size(arg):
    s = arg.strip()[1:-1]
    n, i = 0, 0
    while i < len(s):
        if s[i] == "\\":
            i += 1
            if s[i] in "01234567":
                j = i
                while j < len(s) and j < i + 3 and s[j] in "01234567":
                    j += 1
                i = j
            elif s[i] == "x":
                i += 1
                while i < len(s) and s[i] in "0123456789abcdefABCDEF":
                    i += 1
            else:
                i += 1
        else:
            i += 1
        n += 1
    return n + 1


def covered(unit):
    """(start, end) VRAM ranges of every data line in the unit's asm files that sits in a .rodata block"""
    out = []
    for p in glob.glob(os.path.join(ROOT, "asm", "nonmatchings", unit, "*.s")):
        section = ".text"
        for line in open(p, encoding="utf-8", errors="replace"):
            if line.startswith(".section"):
                section = line.split()[1]
                continue
            if section != ".rodata":
                continue
            m = LINE.search(line)
            if not m:
                continue
            vram, kind, arg = int(m.group(2), 16), m.group(3), m.group(4)
            if kind in SIZE:
                size = SIZE[kind] * (arg.count(",") + 1)
            elif kind in ("asciz", "string"):
                size = asciz_size(arg)
            elif kind == "ascii":
                size = asciz_size(arg) - 1
            elif kind == "space":
                size = int(arg.split(",")[0], 0)
            else:
                continue
            out.append((vram, vram + size))
    return sorted(out)


def gaps(lo, hi, unit, data):
    runs, pos = [], lo
    for a, b in covered(unit) + [(hi, hi)]:
        if a > pos:
            chunk = data[pos - DELTA:a - DELTA]
            # zeros up to the next 8-byte boundary are padding that the next symbol's .align 3 puts back (splat
            # aligns every data symbol to 8 unless it follows another symbol of the same kind)
            if any(chunk) or a - pos >= 8:
                start = pos
                while start < a and data[start - DELTA] == 0 and start % 4:      # a string starts after its padding
                    start += 1
                if start < a:
                    runs.append((start, a))
        pos = max(pos, b)
    return runs


def main():
    write = "--write" in sys.argv
    only = [a for a in sys.argv[1:] if not a.startswith("--")]
    data = open(ELF, "rb").read()
    existing = set()
    if os.path.exists(LABELS):
        existing = set(re.findall(r"^D_([0-9A-F]{8}) ", open(LABELS).read(), re.M))
    new, per_unit = [], {}
    for lo, hi, unit in pieces():
        if only and unit not in only:
            continue
        for a, b in gaps(lo, hi, unit, data):
            print(f"{unit}: 0x{a:08X}-0x{b:08X} ({b - a} bytes) {bytes(data[a - DELTA:min(b, a + 24) - DELTA])!r}")
            if f"{a:08X}" not in existing:
                new.append(a)
                per_unit.setdefault(unit, []).append(a)
    print(f"{len(new)} runs without a label")
    if write and new:
        with open(LABELS, "a", encoding="utf-8") as f:
            if not existing:
                f.write("// Labels for .rodata bytes nothing refers to (tools/rodata_gaps.py), so that an owned piece emits them\n")
            for a in sorted(new):
                f.write(f"D_{a:08X} = 0x{a:08X};\n")
        for unit, addrs in per_unit.items():
            print(f"python3 tools/place_rodata.py {unit} --syms " + ",".join(f"D_{a:08X}" for a in addrs))


if __name__ == "__main__":
    main()
