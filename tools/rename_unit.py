#!/usr/bin/env python3
"""Rename units: the source file, its own header and data, and every place that names the unit.

    python3 tools/rename_unit.py doc/evidence/unit_names.tsv            # every row of the map
    python3 tools/rename_unit.py --check doc/evidence/unit_names.tsv    # only say what it would do
    python3 tools/rename_unit.py doc/evidence/unit_names.tsv _Unknown/tu_00106500    # only these old units

The map has one row per unit, tab-separated: old unit, new unit (src paths without extension), `real` (a name with evidence:
SSX 3's file of the same class and functions) or `descriptive` (ours), and the source of the name. `#` starts a comment.

For each row it
  - moves src/<old>.cpp or .c, and <old>.h and <old>_data.inc if the unit has them (git mv), and renames the header's guard;
  - replaces the old name, with and without its directory, in src/, include/, config/, tools/, configure.py, the tables of
    doc/evidence and the documents of LIVE_DOCS: INCLUDE_ASM and INCLUDE_RODATA paths, #include lines, the rows of
    ssxdvd.yaml, the linked_* and static_inits lists, comments. Dated reports keep the old names;
  - marks a descriptive name with `# descriptive` on the unit's code row in ssxdvd.yaml;
  - adds the unit to the table in doc/name_sources.md.
It stops before changing anything if a target file exists, if two units would have the same file name (obj/current has one
directory), or if a unit is unknown. Several old units may have the same new one only if they are joined already: the new
file exists and the old ones don't. It can run again, and on another branch with the same map: a unit that has its new name
already is not moved, only the old name is replaced where a merge brought it back.
It ends with an error if any #pragma implementation or interface in the tree names a folder (GCC matches the bare file name only).
Afterwards: ./configure.py -c --objects && ninja, and the full check (tools/verify_change.sh). Code and data don't change.
"""
import re
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
YAML = "config/us/ssxdvd.yaml"
NAMES = "doc/name_sources.md"
LIVE_DOCS = ("doc/data_sections.md", "doc/decomp_workflow.md", "doc/problematic_functions.md", "doc/styleguide.md",
             "doc/evidence/text_gap_borders.md")
SKIP = ("doc/evidence/split_proposals_2026-12-24.tsv",)       # says what the units were called when it was written
HEADING = "## Units with a file name since 2026-12-24"
INTRO = f"""{HEADING}

Written by `tools/rename_unit.py` from its map, `doc/evidence/unit_names.tsv`. "real" is a file name with evidence (SSX 3 has a file
with the same class and functions), "descriptive" is ours.

| Placeholder | File | Name | Source |
|---|---|---|---|
"""


def git(*args):
    return subprocess.run(["git", *args], cwd=ROOT, capture_output=True, text=True, check=True).stdout


def source(unit):
    """The unit's source file, or None."""
    for ext in (".cpp", ".c"):
        if (ROOT / "src" / (unit + ext)).exists():
            return "src/" + unit + ext
    return None


def read_map(path, only):
    rows = []
    for n, line in enumerate(Path(path).read_text(encoding="utf-8").splitlines(), 1):
        if not line.strip() or line.startswith("#"):
            continue
        f = line.split("\t")
        if len(f) != 4 or f[2] not in ("real", "descriptive"):
            sys.exit(f"{path}:{n}: needs old unit, new unit, real or descriptive, source")
        if not only or f[0] in only:
            rows.append(tuple(f))
    for name in only:
        if name not in [r[0] for r in rows]:
            sys.exit(f"{name} isn't in {path}")
    return rows


def plan(rows):
    """[(old file, new file)] to move. Stops at the first thing that can't be done."""
    moves, problems = [], []
    olds, news = [r[0] for r in rows], [r[1] for r in rows]
    for name in olds + news:
        joined = name in news and name not in olds and source(name) and not any(source(o) for o, n, _, _ in rows if n == name)
        if (olds + news).count(name) > 1 and not joined:
            problems.append(f"{name} is in the map more than once")
    stems = {}
    for f in git("ls-files", "src/*.c", "src/*.cpp").split():
        if (ROOT / f).exists():
            stems.setdefault(Path(f).stem, []).append(f)
    for old, new, _, _ in rows:
        here, there = source(old), source(new)
        if here is None and there is None:
            problems.append(f"{old}: no source file, and none under the new name")
            continue
        if here and there:
            problems.append(f"{old}: {there} exists")
            continue
        if here is None:
            continue
        files = [(here, "src/" + new + Path(here).suffix)]
        files += [(f"src/{old}{end}", f"src/{new}{end}") for end in (".h", "_data.inc") if (ROOT / f"src/{old}{end}").exists()]
        problems += [f"{old}: {b} exists" for _, b in files if (ROOT / b).exists()]
        problems += [f"{old}: {f} has the same file name" for f in stems.get(Path(new).name, [])]
        stems.setdefault(Path(new).name, []).append("src/" + new)
        moves += files
    if problems:
        sys.exit("nothing changed:\n  " + "\n  ".join(problems))
    return moves


def guard(unit):
    return re.sub(r"\W", "_", unit).upper() + "_H"


def pattern(old):
    """The old name with or without its directory, also in front of `_data.inc`, but not inside a longer name."""
    folder, stem = old.rsplit("/", 1)
    return re.compile(rf"(?<![\w/])(?:src/)?(?:{re.escape(folder)}/)?{re.escape(stem)}(?=_data\.inc|\W|$)", re.M)


def live_files():
    out = []
    for f in git("ls-files", "--cached", "--others", "--exclude-standard", "src", "include", "config", "tools", "configure.py",
                 "doc/evidence/*.tsv").split("\n"):
        if f and f not in SKIP and (ROOT / f).is_file() and Path(f).suffix in (".c", ".cpp", ".h", ".inc", ".txt", ".yaml", ".tsv", ".py", ".sh"):
            out.append(f)
    return out + [f for f in LIVE_DOCS if (ROOT / f).exists()]


def pragmas_with_a_path():
    """The #pragma implementation and interface lines that name a folder. GCC compares the bare file name only."""
    out = []
    for f in live_files():
        if Path(f).suffix in (".c", ".cpp", ".h", ".inc"):
            for n, line in enumerate((ROOT / f).read_text(encoding="utf-8", errors="surrogateescape").split("\n"), 1):
                if re.match(r'\s*#\s*pragma\s+(?:implementation|interface)\s+"[^"]*/', line):
                    out.append(f"{f}:{n}: {line.strip()}")
    return out


def main():
    args = sys.argv[1:]
    check = "--check" in args
    args = [a for a in args if a != "--check"]
    if not args or args[0].startswith("-"):
        sys.exit(__doc__)
    rows = read_map(args[0], args[1:])
    this_map = Path(args[0]).resolve()
    moves = plan(rows)
    for a, b in moves:
        print(f"{a} -> {b}")
        if not check:
            (ROOT / b).parent.mkdir(parents=True, exist_ok=True)
            git("mv", a, b)
    changed = 0
    patterns = [(pattern(old), old.rsplit("/", 1)[1], new) for old, new, _, _ in rows]
    for f in live_files():
        path = ROOT / f
        if path.resolve() in (this_map, Path(__file__).resolve()):
            continue
        raw = path.read_bytes()
        text = raw.decode("utf-8", "surrogateescape")
        before = text
        for pat, stem, new in patterns:
            if stem in text:
                # GCC compares the bare file name in this line: with a folder the class's copies vanish from the object.
                text = re.sub(rf'^(#pragma (?:implementation|interface) "){re.escape(stem)}(?=\.h")', rf"\g<1>{new.rsplit('/', 1)[1]}", text, flags=re.M)
                text = pat.sub(lambda m: ("src/" if m.group(0).startswith("src/") else "") + new, text)
        for old, new, _, _ in rows:
            if f == f"src/{new}.h":
                text = re.sub(rf"\b(?:{guard(old)}|{guard(old.rsplit('/', 1)[1])}|UNKNOWN_{guard(old.rsplit('/', 1)[1])})\b", guard(new), text)
        if f == YAML:
            for _, new, kind, _ in rows:
                if kind == "descriptive":
                    text = re.sub(rf"^(\s*- \[0x[0-9A-Fa-f]+, (?:cpp|c), {re.escape(new)}\])[ \t]*$", r"\1  # descriptive", text, flags=re.M)
        if text != before:
            changed += 1
            if not check:
                path.write_bytes(text.encode("utf-8", "surrogateescape"))
    names = ROOT / NAMES
    text = names.read_text(encoding="utf-8")
    if HEADING not in text:
        text = text.rstrip("\n") + "\n\n" + INTRO
    lines = [f"| `{old.rsplit('/', 1)[1]}` | `src/{new}` | {kind} | {why} |" for old, new, kind, why in rows]
    lines = [line for line in lines if line not in text]
    if lines and not check:
        at = text.index("|---|---|---|---|\n", text.index(HEADING)) + len("|---|---|---|---|\n")
        end = at
        while text[end:].startswith("|"):
            end = text.index("\n", end) + 1
        names.write_text(text[:end] + "\n".join(lines) + "\n" + text[end:], encoding="utf-8")
    print(f"{len(moves)} files moved, {changed} files name the units, {len(lines)} rows for {NAMES}" + (" (nothing written)" if check else ""))
    bad = pragmas_with_a_path()
    if bad:
        sys.exit("a #pragma implementation or interface must name the bare file, GCC ignores it with a folder:\n  " + "\n  ".join(bad))


if __name__ == "__main__":
    main()
