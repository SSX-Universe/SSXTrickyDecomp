#!/usr/bin/env python3
"""How much of SSX Tricky has names: functions and variables, each split into original and created names.

The same measure as the SSX 3 decomp's progress graph (its scripts/matching_report.py, name_progress()):

  * Functions: every function of the report (MATCHING.md's rows). Named = not a `func_XXXXXXXX` placeholder.
  * Variables: every object in .data/.sdata/.sbss/.bss that code refers to (a %hi/%lo/%gp_rel symbol or a
    $gp-relative offset in asm/), plus the data entries of the symbol files there, plus the named .rodata objects
    (vtables, named tables). Literal pools, string literals and jump tables aren't counted: they never get names.
    A reference inside an object of known size (`size:` in the symbol files) counts as that object.
    Named = a non-placeholder name (not D_/jtbl_/lit_/literal_XXXXXXXX) in the symbol files.
  * Created names: marked `descriptive` in the symbol files, or naming an unknown class or member
    (cUnknown..., tUnknown..., UnknownXX). Every other non-placeholder name counts as original: a real name from
    RTTI, SSX 3, strings or the libraries' symbols (doc/name_sources.md).

    python3 tools/name_progress.py      prints the figures (needs MATCHING.md)
tools/matching_report.py draws them on doc/progress.svg.
Sony's SDK, the compiler's runtime and the C library aren't counted (tools/not_counted.py): neither their functions, nor their
data, nor a variable that only their code refers to.
"""
import re
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import not_counted

ROOT = Path(__file__).resolve().parent.parent
SYMBOL_FILES = [ROOT / "config" / "us" / f for f in
                ("symbol_addrs.txt", "eac_symbol_addrs.txt", "sdk_symbol_addrs.txt", "rodata_labels.txt")]
# Data sections of the retail ELF (its section headers): real variables live in these.
DATA_SECTIONS = [(0x0031D300, 0x0031D300 + 0x423D0),   # .data
                 (0x003BB900, 0x003BB900 + 0x1C9),     # .sdata
                 (0x003BBB00, 0x003BBB00 + 0x1A4),     # .sbss
                 (0x003BBD00, 0x003BBD00 + 0x50474)]   # .bss
RODATA = (0x0035F700, 0x0035F700 + 0x5C090)
GP = 0x003C38F0
PLACEHOLDER_FUNC = re.compile(r"^func_[0-9A-Fa-f]{8}")
PLACEHOLDER_DATA = re.compile(r"^(D|jtbl|lit|literal)_[0-9A-Fa-f]{8}$")
ENTRY = re.compile(r"\s*(\S+)\s*=\s*0x([0-9A-Fa-f]+)\s*;(.*)")


def symbol_lines():
    for path in SYMBOL_FILES:
        if path.exists():
            yield from path.read_text(errors="replace").splitlines()


def descriptive_names():
    out = set()
    for line in symbol_lines():
        m = ENTRY.match(line)
        if m and re.search(r"\bdescriptive\b", m.group(3)):
            out.add(m.group(1))
    return out


def created(name, descriptive):
    return name in descriptive or "Unknown" in name


def function_names(function_rows):
    """(named, created, total) over the report's functions: function_rows is a list of mangled names."""
    descriptive = descriptive_names()
    named = [n for n in function_rows if not PLACEHOLDER_FUNC.match(n)]
    return len(named), sum(1 for n in named if created(n, descriptive)), len(function_rows)


def variable_names():
    """(named, created, total) over the data objects code refers to."""
    descriptive = descriptive_names()
    names, by_name, sized = {}, {}, []
    for line in symbol_lines():
        m = ENTRY.match(line)
        if not m or "type:func" in m.group(3).replace(" ", ""):
            continue
        a = int(m.group(2), 16)
        by_name[m.group(1)] = a
        names.setdefault(a, m.group(1))
        if PLACEHOLDER_DATA.match(names[a]) and not PLACEHOLDER_DATA.match(m.group(1)):
            names[a] = m.group(1)                  # a real name wins over a placeholder at the same address
        sz = re.search(r"size:0x([0-9A-Fa-f]+)", m.group(3))
        if sz:
            sized.append((a, a + int(sz.group(1), 16)))

    def in_data(a):
        return any(lo <= a < hi for lo, hi in DATA_SECTIONS)

    refs, elsewhere = set(), set()                 # what counted code refers to, and what only the libraries do
    libraries = set(not_counted.units())
    sym = re.compile(r"%(?:hi|lo|gp_rel)\(([^)+]+)")
    gp_off = re.compile(r"(-?0x[0-9A-Fa-f]+)\(\$gp\)|\$gp, (-?0x[0-9A-Fa-f]+)")
    for path in (ROOT / "asm").rglob("*.s"):
        if path.parent.name == "data":
            continue                               # the data files themselves: labels, not references
        into = elsewhere if library_file(path, libraries) else refs
        text = path.read_text(errors="replace")
        for m in sym.finditer(text):
            n = m.group(1).strip()
            a = int(n[2:], 16) if re.match(r"D_[0-9A-Fa-f]{8}$", n) else by_name.get(n)
            if a is not None:
                into.add(a)
        for m in gp_off.finditer(text):
            into.add((GP + int(m.group(1) or m.group(2), 16)) & 0xFFFFFFFF)

    objects = set()
    for a in refs | (set(names) - (elsewhere - refs)):
        if not_counted.data(a):
            continue
        if in_data(a):
            objects.add(next((lo for lo, hi in sized if lo <= a < hi), a))
        elif RODATA[0] <= a < RODATA[1] and a in names and not PLACEHOLDER_DATA.match(names[a]):
            objects.add(a)                         # named rodata: vtables, tables
    named = [names[a] for a in objects if a in names and not PLACEHOLDER_DATA.match(names[a])]
    return len(named), sum(1 for n in named if created(n, descriptive)), len(objects)


def library_file(path, libraries):
    """Whether a file under asm/ holds code that isn't counted"""
    parts = path.relative_to(ROOT / "asm").parts
    if parts[0] in ("bx", "lib"):                  # the gaps with no source file, all of them such code
        m = re.fullmatch(r"text_([0-9A-F]{8})\.s", parts[-1])
        return not m or not_counted.owner(int(m.group(1), 16)) is not None
    return "/".join(parts[1:-1]) in libraries


def report_functions():
    """The mangled names of MATCHING.md's functions can't be read back from it (it shows demangled names), so
    this uses the report's own rows when called from matching_report.py; standalone, the symbol files' functions."""
    out = []
    for line in symbol_lines():
        m = ENTRY.match(line)
        if m and "type:func" in m.group(3).replace(" ", "") and not not_counted.owner(int(m.group(2), 16)):
            out.append(m.group(1))
    return out


if __name__ == "__main__":
    fn, fc, ft = function_names(report_functions())
    vn, vc, vt = variable_names()
    print(f"functions (symbol files): {fn:,} of {ft:,} named, {fn - fc:,} original, {fc:,} created")
    print(f"variables: {vn:,} of {vt:,} named, {vn - vc:,} original, {vc:,} created")
