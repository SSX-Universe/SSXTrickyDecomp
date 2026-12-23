#!/usr/bin/env python3
"""List the symbols the C++ refers to that exist nowhere: misspelt, wrongly mangled or since renamed names.

check_func.py doesn't fail on a call to a wrong name, and the full build links the retail asm, so a
stale prototype goes unnoticed. This looks at the undefined symbols of every obj/current object and reports
those that none of these have:
  - config/us/*symbol_addrs.txt and splat's config/undefined_*_auto.txt;
  - the retail side: the objects assembled from asm/ (what the executable is linked from) and, when a matching
    build left one, the linked .elf itself;
  - the project's own code: any symbol another obj/current object defines.

    python3 tools/check_callees.py                 every unit
    python3 tools/check_callees.py <unit> [...]    only these units (e.g. sound/bxaudio)
    python3 tools/check_callees.py --vtables       also the names that only fill a vtable slot

Run after `python3 configure.py -c --objects && ninja`. Delete obj/current first if a header changed: ninja doesn't track headers.
Prints one line per symbol the code uses, with its units, and exits non-zero if there is any. A name that is only in a
vtable (a virtual function declared in a header under a placeholder name) is counted but isn't an error.
"""
import glob, json, os, re, subprocess, sys
from collections import defaultdict

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import match_rules

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
NM = os.path.join(ROOT, "tools", "binutils", "mips-ps2-decompals-nm")
OBJDUMP = os.path.join(ROOT, "tools", "binutils", "mips-ps2-decompals-objdump")
CODE = re.compile(r"\.(text|gnu\.linkonce\.t\.)")
ASSIGNMENT = re.compile(r"^\s*([^\s=/]+)\s*=\s*0x[0-9A-Fa-f]+\s*;", re.M)


def symbols(paths, undefined):
    """{path: names} of the undefined (or the defined) symbols of these objects."""
    found = {}
    flag = ["-u"] if undefined else ["--defined-only"]
    for path in paths:
        res = subprocess.run([NM, "-P", *flag, path], capture_output=True, text=True)
        if res.returncode != 0:
            sys.exit(f"nm failed on {path}: {res.stderr.strip()}")
        found[path] = {line.split()[0] for line in res.stdout.splitlines() if line.strip()}
    return found


def references(path):
    """[(section, symbol)] of every relocation in the object."""
    res = subprocess.run([OBJDUMP, "-r", path], capture_output=True, text=True)
    if res.returncode != 0:
        sys.exit(f"objdump failed on {path}: {res.stderr.strip()}")
    found, section = [], ""
    for line in res.stdout.splitlines():
        if line.startswith("RELOCATION RECORDS FOR ["):
            section = line[line.index("[") + 1:line.index("]")]
        elif len(line.split()) == 3 and line.split()[1].startswith("R_MIPS"):
            found.append((section, line.split()[2]))
    return found


def main():
    units = match_rules.buildable(json.load(open(os.path.join(ROOT, "objdiff.json")))["units"])
    current = {os.path.join(ROOT, u["base_path"]): u["name"] for u in units if "base_path" in u}
    missing = [name for path, name in current.items() if not os.path.exists(path)]
    if missing:
        sys.exit(f"{len(missing)} objects are missing (e.g. {missing[0]}): run ./configure.py -c --objects && ninja")
    show_vtables = "--vtables" in sys.argv
    wanted = {arg for arg in sys.argv[1:] if arg != "--vtables"}
    if wanted - set(current.values()):
        sys.exit("no such unit: " + ", ".join(sorted(wanted - set(current.values()))))

    known = set()
    for path in glob.glob(os.path.join(ROOT, "config", "us", "*symbol_addrs.txt")) + \
            glob.glob(os.path.join(ROOT, "config", "undefined_*_auto.txt")):
        known.update(ASSIGNMENT.findall(open(path).read()))
    retail = [p for p in glob.glob(os.path.join(ROOT, "obj", "**", "*.o"), recursive=True)
              if not p.startswith(os.path.join(ROOT, "obj", "current") + os.sep)]
    retail += glob.glob(os.path.join(ROOT, "obj", "**", "*.elf"), recursive=True)
    for names in symbols(retail + list(current), undefined=False).values():
        known |= names

    calls, slots = defaultdict(set), defaultdict(set)
    chosen = [path for path, name in current.items() if not wanted or name in wanted]
    for path, names in symbols(chosen, undefined=True).items():
        if names - known:
            for section, name in references(path):
                if name in names - known:
                    (calls if CODE.match(section) else slots)[name].add(current[path])
    for name in sorted(calls):
        print(f"{name}  ({', '.join(sorted(calls[name]))})")
    slots = {name: users for name, users in slots.items() if name not in calls}
    if show_vtables:
        for name in sorted(slots):
            print(f"vtable slot: {name}  ({', '.join(sorted(slots[name]))})")
    print(f"{len(calls)} unknown symbols used by code, {len(slots)} only in vtables, in {len(chosen)} units")
    return 1 if calls else 0


if __name__ == "__main__":
    sys.exit(main())
