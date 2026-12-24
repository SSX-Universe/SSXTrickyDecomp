"""What the progress figures leave out: the code and data EA didn't write (Sony's SDK, the compiler's runtime, the C library)
and what the linker writes itself.

The project keeps this code as assembly, so it would only blur how much of the game is done. The linker put it in one block
at the end of .text and of each data section, but for the two functions of libgcc/ctors, so an address says whose it is
(doc/evidence/libsplit_2CFEB0_end.md has the units in address order). EA's own libraries (REAL, SND, SPCH, STREAM) lie before these blocks and are counted.
Used by tools/matching_report.py, tools/progress.py and tools/name_progress.py.
"""
import re
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
SONY = "Sony's SDK"
RUNTIME = "the compiler's runtime and the C library"
FILE_TO_ADDRESS = 0xFF000           # the same for .text, .data, .rodata and .sdata
# (first address, end, whose)
CODE = ((0x2BAC00, 0x2BAC78, RUNTIME),    # libgcc/ctors: registers the exception-frame tables at startup, between game and EA code
        (0x2E55B0, 0x2F44C0, SONY),       # libgraph to libm
        (0x2F44C0, 0x3063C0, RUNTIME),    # libgcc, libstdc++, newlib
        (0x3063C0, 0x30E4D8, SONY),       # libkernl
        (0x30E4D8, 0x30F960, RUNTIME))    # libgcc's long long routines
DATA = ((0x35AD40, 0x35F6D0),             # .data from libgraph's to its end
        (0x3B91E8, 0x3BB790))             # .rodata from libdma's to its end
# The linker's lists of the functions that run at startup and at exit: a count, the addresses in ascending order, and a 0.
# No source file has them. Checked against retail's bytes: 137 startup functions, 123 of them the _GLOBAL_$I$ ones of the
# symbol files, and 11 at exit, 10 of them _GLOBAL_$D$. The functions themselves are counted, except the last one of each
# list: libgcc/ctors, which hands the table of exception-frame tables before the lists to the C++ runtime.
LINKER = ((0x348678, 0x348698),           # 7 exception-frame tables and a 0
          (0x348698, 0x3488C8),           # __CTOR_LIST__, with 4 bytes to the next 8-byte boundary
          (0x3488C8, 0x3488FC))           # __DTOR_LIST__


def owner(address):
    """Whose code is at an address, or None for the game's and EA's own"""
    return next((who for lo, hi, who in CODE if lo <= address < hi), None)


def data(address):
    return any(lo <= address < hi for lo, hi in DATA + LINKER)


def data_ranges(lo, hi):
    """The parts of the address range lo to hi that are counted"""
    out = []
    for start, end in sorted(DATA + LINKER):
        if end <= lo or start >= hi:
            continue
        if start > lo:
            out.append((lo, start))
        lo = end
    if lo < hi:
        out.append((lo, hi))
    return out


def units():
    """{unit: whose} for the source files that hold only such code. Stops if a file reaches across a border."""
    starts = []
    for line in (ROOT / "config" / "us" / "ssxdvd.yaml").read_text().splitlines():
        m = re.match(r"\s*- \[(0x[0-9A-Fa-f]+),\s*(?:c|cpp),\s*([^\]\s]+)\s*\]", line)
        if m:
            starts.append((int(m.group(1), 16) + FILE_TO_ADDRESS, m.group(2)))
            continue
        m = re.match(r"\s*- \{\s*type:\s*(?:asm|databin),\s*start:\s*(0x[0-9A-Fa-f]+)", line)
        if m:
            starts.append((int(m.group(1), 16) + FILE_TO_ADDRESS, None))
    starts.sort(key=lambda s: s[0])
    out = {}
    for (start, name), (end, _) in zip(starts, starts[1:] + [(CODE[-1][1], None)]):
        if name is None:
            continue
        if owner(start) != owner(end - 1):
            raise SystemExit(f"tools/not_counted.py: {name} (0x{start:X}-0x{end:X}) reaches across the border of a library block")
        if owner(start):
            out[name] = owner(start)
    return out
