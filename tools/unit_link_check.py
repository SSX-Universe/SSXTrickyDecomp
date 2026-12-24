#!/usr/bin/env python3
"""Pre-check units for config/linked_cxx.txt (stage B, doc/data_sections.md). SSX 3's scripts/unit_link_check.py.

For each unit, compares the sections of its compiled object (obj/current, the -DSKIP_ASM build) with the retail
ranges its yaml entries cover, the way configure.py's place_linked_cxx_sections links them:

    .text                 against the unit's cpp/c entry
    .data                 against its .data / data entries
    .rodata               against its .rodata / rodata entries
    .sdata                against its sdata entries (SN library units only: the game is built with -G0)

This compiler writes no .gnu.linkonce sections: inline copies are weak symbols in the unit's own .text, vtables are
in its .data or .rodata, and type info objects are COMMON. A size difference, a section with no retail range, or an
extra section (.sbss, .bss, .lit4, ...) is reported; COMMON symbols are listed (they need a retail address, see
configure.py). OK means only that the sizes agree: the link's SHA-1 is the real test.

    tools/unit_link_check.py ai/control/spincontrol ui/uivector    # these units
    tools/unit_link_check.py --all                               # every unit with a source file
    tools/unit_link_check.py --matching                          # every unit whose functions all match (MATCHING.md)
Run after `./configure.py -c --objects && ninja`.
"""
import argparse
import re
import subprocess
import sys
from collections import defaultdict
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
YAML = ROOT / "config" / "us" / "ssxdvd.yaml"
READELF = "mips-linux-gnu-readelf"

SECTION_OF = {"cpp": ".text", "c": ".text", ".data": ".data", "data": ".data", ".rodata": ".rodata",
              "rodata": ".rodata", ".sdata": ".sdata", "sdata": ".sdata"}
IGNORED = (".reginfo", ".mdebug", ".pdr", ".comment", ".gnu.attributes", ".MIPS.abiflags")


def yaml_ranges():
    """{unit: {section: [(start, size, dotted)]}} from the main segment's subsegments (file offsets)."""
    entries = []
    for line in YAML.read_text().splitlines():
        m = re.match(r"\s*- \[(0x[0-9A-Fa-f]+)(?:, *([.\w]+))?(?:, *([^\]]+))?\]", line)
        if m:
            entries.append((int(m.group(1), 16), m.group(2), (m.group(3) or "").strip()))
            continue
        m = re.match(r"\s*- \{.*?start: *(0x[0-9A-Fa-f]+)", line)
        if m:
            entries.append((int(m.group(1), 16), None, ""))
    out = defaultdict(lambda: defaultdict(list))
    for i, (start, kind, unit) in enumerate(entries[:-1]):
        if unit and kind in SECTION_OF:
            out[unit][SECTION_OF[kind]].append((start, entries[i + 1][0] - start, kind.startswith(".")))
    return out


def object_sections(obj: Path):
    """[(name, size, align)] of an object's allocated sections, and its COMMON symbols."""
    text = subprocess.run([READELF, "-S", "-W", str(obj)], capture_output=True, text=True).stdout
    secs = []
    for line in text.splitlines():
        m = re.match(r"\s*\[\s*\d+\]\s+(\S+)\s+(\S+)\s+\S+\s+\S+\s+([0-9a-f]+)\s+\S+\s+(\S*)\s+\S+\s+\S+\s+(\d+)", line)
        if m and "A" in m.group(4):
            secs.append((m.group(1), int(m.group(3), 16), int(m.group(5))))
    syms = subprocess.run([READELF, "-s", "-W", str(obj)], capture_output=True, text=True).stdout
    common = [l.split()[-1] for l in syms.splitlines() if " COM " in l or "SCOM" in l]
    return secs, common


def check(unit, ranges):
    obj = ROOT / "obj" / "current" / (Path(unit).name + ".o")
    if not obj.exists():
        return "NO-OBJECT", []
    secs, common = object_sections(obj)
    have = defaultdict(int)
    problems = []
    for name, size, align in secs:
        if name in (".text", ".data", ".rodata", ".sdata"):
            have[name] += size
        elif name.startswith(IGNORED):
            continue
        elif size:
            problems.append(f"{name}:{size:#x}")
    r = ranges.get(unit, {})
    for section in (".text", ".data", ".rodata", ".sdata"):
        want = sum(s for _, s, _ in r.get(section, ()))
        got = have.get(section, 0)
        if len(r.get(section, ())) > 1:
            problems.append(f"{section}:{len(r[section])}-ranges")
        # retail pads a unit's sections to 8 (pad_owned_data puts that back)
        if got != want and not (want and got <= want < got + 8 and want % 4 == 0):
            problems.append(f"{section}:{got:#x}!={want:#x}")
    notes = [f"COMMON:{len(common)}"] if common else []
    return ("OK" if not problems else "DIFF"), problems + notes


def matching_units():
    """The units MATCHING.md lists with no Partial and no Not started function."""
    out = []
    for line in (ROOT / "MATCHING.md").read_text().splitlines():
        f = [c.strip() for c in line.split("|")]
        if len(f) > 6 and f[1].startswith("`") and f[4] == "0" and f[5] == "0":
            out.append(f[1].strip("`"))
    return out


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("units", nargs="*")
    ap.add_argument("--all", action="store_true")
    ap.add_argument("--matching", action="store_true")
    args = ap.parse_args()
    ranges = yaml_ranges()
    units = args.units
    if args.all:
        units = sorted(u for u in ranges if (ROOT / "src" / (u + ".cpp")).exists() or (ROOT / "src" / (u + ".c")).exists())
    if args.matching:
        units = matching_units()
    for unit in units:
        status, problems = check(unit, ranges)
        print(f"{status}\t{unit}\t{' '.join(problems)}")


if __name__ == "__main__":
    sys.exit(main())
