#!/usr/bin/env python3
"""Generates MATCHING.md (per-function match status) and doc/progress.svg (the README graphic).

Requires the per-function objects first:  ./configure.py -c --objects && ninja -j3
(then restore the matching build with     ./configure.py -c && ninja -j3, see doc/decomp_workflow.md).

For each unit it diffs obj/target against obj/current with objdiff and classifies every function as
  Matching     the way tools/check_func.py --unit does (match_rules.compare plus check_strings), so the report
               and the checker always agree;
  Partial      has C++ under #ifdef SKIP_ASM that does not match yet (objdiff's percentage is shown);
  Not started  still only an INCLUDE_ASM stub.
`--without-libraries <file>` is for a machine that can't build EA's library units (no Wine or SN compiler): it leaves them
out, lists them in the report, and writes that to <file> only. MATCHING.md and the graphic need every unit.
Sony's SDK, the compiler's runtime and the C library aren't in the totals (tools/not_counted.py): the files that hold them are
listed apart, and so are the functions with no source file (asm gaps between files, the SDK's crt0).
"""
import datetime
import json
import os
import re
import subprocess
import sys
import tempfile
from collections import defaultdict
from pathlib import Path

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import check_strings
import match_rules
import type_info
import inline_copies
import check_vtables
import check_bytes
import name_progress
import not_counted

ROOT = Path(__file__).resolve().parent.parent
OBJDIFF = ROOT / "tools" / "objdiff" / "objdiff-cli-linux-x86_64"
OBJDIFF_JSON = ROOT / "objdiff.json"
YAML = ROOT / "config" / "us" / "ssxdvd.yaml"
OUTPUT = ROOT / "MATCHING.md"
GRAPHIC = ROOT / "doc" / "progress.svg"
PLACEHOLDER_DIR = "_Unknown/"
COPIES = set()           # (unit, name) of the copies that tools/inline_copies.py proved


def diff_unit(unit, tmp):
    """objdiff's JSON for one unit: target against the C++ build, or the target alone for a unit with no source."""
    if "base_path" in unit:
        cmd = [str(OBJDIFF), "diff", "-p", str(ROOT), "-u", unit["name"], "-o", tmp, "--format", "json"]
    else:
        cmd = [str(OBJDIFF), "diff", "-1", str(ROOT / unit["target_path"]), "-o", tmp, "--format", "json"]
    if os.path.exists(tmp):
        os.unlink(tmp)
    res = subprocess.run(cmd, capture_output=True, text=True)
    if res.returncode != 0 or not os.path.exists(tmp):
        sys.exit(f"objdiff failed on {unit['name']}: {res.stderr or res.stdout}")
    return json.loads(Path(tmp).read_text())


BYTE_FAILS = {}      # (unit, name) -> what tools/check_bytes.py found different


def collect(units):
    """[(unit, name, demangled, size, status, percent)] over every function of every code unit."""
    retail = Path(check_strings.ELF).read_bytes()
    type_infos = type_info.Retail(retail)
    tmp = tempfile.mktemp(suffix=".json")
    rows = []
    for unit in units:
        if unit["name"].startswith("data/"):            # data-only splits have no code
            continue
        if not (ROOT / unit["target_path"]).exists():
            sys.exit(f"{unit['target_path']} is missing: run ./configure.py -c --objects && ninja -j3")
        has_src = "base_path" in unit
        if has_src and not (ROOT / unit["base_path"]).exists():
            sys.exit(f"{unit['base_path']} is missing: run ./configure.py -c --objects && ninja -j3 "
                     "(EA library units need SN's compiler and Wine, see tools/cc/README.md)")
        data = diff_unit(unit, tmp)
        secs = check_strings.sections(str(ROOT / unit["base_path"])) if has_src else None
        right = {s["name"]: s for s in data.get("right", {}).get("symbols", []) if s.get("kind") == "SYMBOL_FUNCTION"}
        proved = type_info.check_unit(type_infos, data, ROOT / unit["base_path"]) if has_src else {}
        copied = inline_copies.check_unit(type_infos, data, unit) if has_src else {}
        for left in data.get("left", {}).get("symbols", []):
            name = left.get("name")
            if left.get("kind") != "SYMBOL_FUNCTION" or not name or name.endswith(".NON_MATCHING"):
                continue
            size = int(left.get("size") or 0)
            if not size:           # a branch target inside hand-written asm: `alabel` marks it as a function, without a size
                continue
            r = right.get(name)
            # check_func.py --unit only looks at functions the C++ defines (they have instructions)
            if name in proved and r is None and not proved[name]:          # a copy of a type-info function
                match_rules.claim_copy(type_info.placeholder(name), unit["name"])
                rows.append((unit["name"], name, left.get("demangled_name"), size, "Matching", 100.0))
                continue
            if name in copied:                                             # a copy the compiler wrote
                match_rules.claim_copy(type_info.placeholder(name), unit["name"])
                COPIES.add((unit["name"], name))
                rows.append((unit["name"], name, left.get("demangled_name"), size, "Matching", 100.0))
                continue
            if r is None or not r.get("instructions"):
                rows.append((unit["name"], name, left.get("demangled_name"), size, "Not started", None))
                continue
            matched, pct, _ = match_rules.compare(left, r, data["right"]["symbols"])
            if matched and check_strings.wrong_literals(left, r, secs, retail):
                matched = False
            if name in proved:                    # a type-info function: type_info.py compares more, and knows the copies
                matched = not proved[name]
            rows.append((unit["name"], name, left.get("demangled_name"), size,
                         "Matching" if matched else "Partial", 100.0 if matched else pct))
    if os.path.exists(tmp):
        os.unlink(tmp)
    # A function objdiff's rules count as matching must also give retail's bytes once linked: every relocation
    # resolved to its retail address and the data it points at compared (tools/check_bytes.py).
    bad = check_bytes.failures({u["name"] for u in units})
    for i, r in enumerate(rows):
        if r[4] == "Matching" and (r[0], r[1]) in bad:
            BYTE_FAILS[(r[0], r[1])] = bad[(r[0], r[1])]
            rows[i] = r[:4] + ("Partial", 99.99)
    return rows


def handwritten_functions():
    """(unit, name) of the functions doc/evidence/handwritten_asm.tsv says are hand-written as a whole: kept as asm."""
    out = set()
    with open(ROOT / "doc" / "evidence" / "handwritten_asm.tsv", encoding="utf-8") as f:
        next(f)
        for line in f:
            c = line.rstrip("\n").split("\t")
            if len(c) > 3 and c[3].startswith("the whole function"):
                out.add((c[2], c[1]))
    return out


def descriptive_units():
    """Unit names whose yaml line is marked `# descriptive` (a file name made up from its contents)."""
    out = set()
    for line in YAML.read_text().splitlines():
        m = re.match(r"\s*- \[0x[0-9A-Fa-f]+,\s*\w+,\s*([^\]\s]+)\s*\]\s*#.*\bdescriptive\b", line)
        if m:
            out.add(m.group(1))
    return out


def tag(unit, desc):
    if unit.startswith(PLACEHOLDER_DIR):
        return "placeholder"
    return "descriptive" if unit in desc else ""


def write_markdown(rows, apart, kept, date, desc, output, unbuilt):
    def grouped(some):
        units = defaultdict(list)
        for unit, name, dem, size, status, mp in some:
            units[unit].append((name, dem, size, status, mp))
        return units

    by_unit = grouped(rows)
    cnt = lambda s: sum(1 for r in rows if r[4] == s)
    total = len(rows)
    mat, par, nst = cnt("Matching"), cnt("Partial"), cnt("Not started")
    L = []
    L += ["# Function matching report", ""]
    L += ["Auto-generated from [objdiff](tools/objdiff) by diffing every unit's `obj/target` against `obj/current`. "
          "Regenerate with the per-function build (`./configure.py -c --objects && ninja -j3`) followed by "
          "`python3 tools/matching_report.py`, then restore the matching build with `./configure.py -c && ninja -j3`; "
          "see [doc/decomp_workflow.md](doc/decomp_workflow.md).", ""]
    L += [f"Snapshot as of {date}.", ""]
    L += ["**Status definitions:**",
          "- **Matching**: the C++ compiles to the same instructions as retail, by the rules of `tools/check_func.py` "
          "(`tools/match_rules.py`; it also counts a function whose only differences are the retail alignment nop "
          "after it, or the name of a data symbol that hasn't been split out yet, and fails one with a wrong string "
          "literal), and once linked it gives retail's bytes: `tools/check_bytes.py` resolves every relocation to its "
          "retail address and compares the data the code points at.",
          "- **Partial**: has C++ under `#ifdef SKIP_ASM`, but it doesn't match yet. The percentage is objdiff's match "
          "score.",
          "- **Not started**: still only an `INCLUDE_ASM` stub.", ""]
    L += ["| | Count | % of total |", "|---|---|---|"]
    for label, n in (("Matching", mat), ("Partial", par), ("Not started", nst)):
        L.append(f"| {label} | {n:,} | {n / total * 100:.2f}% |")
    L += [f"| **Total** | **{total:,}** | |", ""]
    mb = sum(r[3] for r in rows if r[4] == "Matching")
    tb = sum(r[3] for r in rows)
    infos = type_info.Retail()
    made = [r for r in rows if r[4] == "Matching" and infos.address(r[1]) in infos.functions]
    copied = sum(1 for r in made if type_info.placeholder(r[1]) is not None)
    L += [f"Of the matching functions, {len(made)} are type info: the compiler writes them from the class declarations, so "
          f"they aren't decompiled code. {copied} of those are further copies of a class's type-info function, counted by "
          "the rule in `tools/type_info.py`.", ""]
    made = [r for r in rows if (r[0], r[1]) in COPIES]
    L += [f"**Copies the compiler wrote:** another {len(made)} of the matching functions ({sum(r[3] for r in made):,} bytes) "
          "are further copies of inline functions, which GCC writes into every object file that needs one. They come from "
          "the one body in the header (`tools/inline_copies.py` has the rule) and are marked `Matching (inline copy)` below.", ""]
    hand = handwritten_functions()
    made = [r for r in rows if r[4] == "Matching" and (r[0], r[1]) in hand]
    L += [f"**Hand-written asm:** {len(made)} of the matching functions are the game's own hand-written assembly, kept as "
          "assembly because no compiler output gives it (each has a row in "
          "[doc/evidence/handwritten_asm.tsv](doc/evidence/handwritten_asm.tsv) with the signs). They are marked "
          "`Matching (hand-written asm)` below.", ""]
    n_type = sum(1 for r in rows if r[4] == "Matching" and infos.address(r[1]) in infos.functions)
    n_dec = mat - n_type - len(COPIES & {(r[0], r[1]) for r in rows if r[4] == "Matching"}) - len(made)
    L += [f"**Decompiled:** that leaves {n_dec:,} matching functions written as C++ by hand.", ""]
    if BYTE_FAILS:
        L += [f"**Byte check:** {len(BYTE_FAILS)} functions that objdiff's rules accept are counted as Partial (99.99%), "
              "because once linked they would not give retail's bytes (`tools/check_bytes.py`): "
              + "; ".join(f"`{u}` {n}" for u, n in sorted(BYTE_FAILS)[:20])
              + (" ..." if len(BYTE_FAILS) > 20 else "") + ".", ""]
    L += [f"Code matched: {mb:,} of {tb:,} bytes ({mb / tb * 100:.2f}%).", ""]
    wrong, tables = check_vtables.summary(json.loads(OBJDIFF_JSON.read_text())["units"])
    if wrong:
        L += [f"{wrong} of {tables} vtables differ from retail (`tools/check_vtables.py`; the slots are in "
              "[doc/evidence/vtables_known.tsv](doc/evidence/vtables_known.tsv)).", ""]
    kb = sum(r[3] for r in kept)
    whose = not_counted.units()
    parts = []
    for who in (not_counted.SONY, not_counted.RUNTIME):
        some = [r for r in apart if whose[r[0]] == who]
        parts.append(f"{len(some):,} functions ({sum(r[3] for r in some):,} bytes) of {who}")
    L += [f"**Not counted:** code that EA didn't write and that stays assembly: {parts[0]} and {parts[1]}, in "
          f"{len({r[0] for r in apart})} files (listed at the end), and {len(kept):,} more functions ({kb:,} bytes) of both kinds in "
          "asm segments with no source file. `tools/not_counted.py` has the borders, `doc/evidence/libsplit_2CFEB0_end.md` "
          "the evidence. The data, name and file figures leave the same code out. The data figure also leaves out "
          f"{sum(hi - lo for lo, hi in not_counted.LINKER)} bytes that the linker writes: its lists of the functions that "
          "run at startup and at exit, and the table of exception-frame tables in front of them.", ""]
    n_ph = sum(1 for u in by_unit if u.startswith(PLACEHOLDER_DIR))
    n_desc = sum(1 for u in by_unit if u in desc)
    ph_rows = [r for r in rows if r[0].startswith(PLACEHOLDER_DIR)]
    L += [f"**File names:** {len(by_unit) - n_ph - n_desc} of {len(by_unit)} source files have a real name, "
          f"{n_desc} a descriptive one (marked `# descriptive` in the yaml, a name made up from the contents), and "
          f"{n_ph} are placeholders under `src/_Unknown/` ({len(ph_rows):,} of the {total:,} functions, awaiting "
          "proper splits).", ""]
    if unbuilt:
        L += ["**Not built here, so not counted above:**", *(f"- not built: `{unit}`" for unit in unbuilt), ""]
    L += ["## Per-file summary", ""]
    L += ["Only files with at least one Matching or Partial function are listed; the full breakdown below has every "
          "file. *Name*: `placeholder` is a unit under `src/_Unknown/`, `descriptive` a made-up file name.", ""]
    L += ["| File | Name | Matching | Partial | Not started | Total |", "|---|---|---|---|---|---|"]
    summary = []
    for unit in sorted(by_unit):
        it = by_unit[unit]
        m = sum(1 for x in it if x[3] == "Matching")
        p = sum(1 for x in it if x[3] == "Partial")
        summary.append((unit, m, p, len(it) - m - p, len(it)))
    for unit, m, p, n, t in sorted(summary, key=lambda x: (-(x[1] + x[2]), x[0])):
        if m or p:
            L.append(f"| `{unit}` | {tag(unit, desc)} | {m} | {p} | {n} | {t} |")
    L += ["", "## Full per-file breakdown", ""]
    L += ["Every file. Matching and Partial functions are listed individually with their match percentage; Not started "
          "functions are only counted.", ""]
    summary = [(unit, by_unit) for unit in sorted(by_unit)]
    others = grouped(apart)
    summary += [(unit, others) for unit in sorted(others)]
    for unit, group in summary:
        if group is others and unit == min(others):
            L += ["## Not counted: Sony's SDK, the compiler's runtime and the C library", "",
                  "These files aren't in any figure above.", ""]
        it = group[unit]
        m, p, n = (sum(1 for x in it if x[3] == s) for s in ("Matching", "Partial", "Not started"))
        t_ = tag(unit, desc)
        L += [f"### `{unit}`" + (f" ({t_})" if t_ else ""), "", f"{m} matching, {p} partial, {n} not started ({len(it)} total)", ""]
        att = [x for x in it if x[3] != "Not started"]
        if att:
            L += ["| Function | Status | Match % | Size |", "|---|---|---|---|"]
            for name, dem, size, status, mp in sorted(att, key=lambda x: (-x[4], x[0])):
                label = status + (" (inline copy)" if (unit, name) in COPIES else
                                  " (hand-written asm)" if status == "Matching" and (unit, name) in hand else "")
                L.append(f"| `{(dem or name).replace('|', chr(92) + '|')}` | {label} | {mp:.2f}% | {size} |")
            L.append("")
    output.write_text("\n".join(L) + "\n")
    print(f"Wrote {output.name}: {mat} matching, {par} partial, {nst} not started")


# Initialised data sections of the retail ELF (file offset, size), from its section headers.
DATA_FIGURE_SECTIONS = ((0x21E300, 0x423D0),   # .data
                        (0x260700, 0x5C090),   # .rodata
                        (0x2BC900, 0x1C9))     # .sdata
# Segment types whose bytes come from C/C++: a source file, or a data subsegment linked to one (`.data` etc.).
C_DATA_TYPES = {"c", "cpp", ".data", ".rodata", ".sdata", ".lit4", ".lit8"}


def data_progress():
    """(initialised data bytes owned by C/C++ segments, total initialised data bytes), as SSX 3's report counts it,
    but without the data of Sony's SDK, the compiler's runtime and the C library, and without the linker's own lists
    (tools/not_counted.py).

    Counts .data, .rodata and .sdata from the yaml: a byte is done when the segment that holds it is a C/C++ unit
    or a data subsegment linked to one. An undotted `data`/`rodata`/`sdata` entry of a unit in config/linked_cxx.txt
    counts too: the link takes those bytes from the unit's compiled C++ (stage B, doc/data_sections.md)."""
    linked = set()
    table = ROOT / "config" / "linked_cxx.txt"
    if table.exists():
        linked = {l.split("#", 1)[0].strip() for l in table.read_text().splitlines()} - {""}
    entries = []
    for line in (ROOT / "config" / "us" / "ssxdvd.yaml").read_text().splitlines():
        m = re.match(r"\s*- \[(0x[0-9A-Fa-f]+),\s*(s?data|rodata),\s*([^\]]+)\]", line)
        if m and m.group(3).strip() in linked:
            entries.append((int(m.group(1), 16), "." + m.group(2)))
            continue
        m = re.match(r"\s*- \[(0x[0-9A-Fa-f]+),\s*([\w.]+)", line)
        if not m:
            m = re.match(r"\s*- \{\s*type:\s*([\w.]+),.*?start:\s*(0x[0-9A-Fa-f]+)", line)
            if m:
                entries.append((int(m.group(2), 16), m.group(1)))
            continue
        entries.append((int(m.group(1), 16), m.group(2)))
    entries.sort(key=lambda e: e[0])  # stable: a subsegment at its section's start offset wins over the section line
    end = max(start + size for start, size in DATA_FIGURE_SECTIONS)
    base = not_counted.FILE_TO_ADDRESS
    ranges = [(lo - base, hi - base) for start, size in DATA_FIGURE_SECTIONS
              for lo, hi in not_counted.data_ranges(start + base, start + size + base)]
    done = 0
    for (off, typ), (next_off, _) in zip(entries, entries[1:] + [(end, None)]):
        if typ not in C_DATA_TYPES:
            continue
        for start, end in ranges:
            done += max(0, min(next_off, end) - max(off, start))
    return done, sum(end - start for start, end in ranges)


def write_graphic(rows, date, desc):
    total = len(rows)
    mat = sum(1 for r in rows if r[4] == "Matching")
    par = sum(1 for r in rows if r[4] == "Partial")
    tb = sum(r[3] for r in rows) or 1
    mb = sum(r[3] for r in rows if r[4] == "Matching")
    pb = sum(r[3] for r in rows if r[4] == "Partial")
    units = {r[0] for r in rows}
    ph = sum(1 for u in units if u.startswith(PLACEHOLDER_DIR))
    de = sum(1 for u in units if u in desc)
    real = len(units) - ph - de
    width, bx, bw = 640, 24, 592

    def bar(y, label, done, part, whole, detail, cls="partial", both=False, rest=0):
        dw, pw, rw = bw * done / whole, bw * part / whole, bw * rest / whole
        pct = (done + part + rest if both else done) / whole * 100
        return f"""
  <text x="{bx}" y="{y}" class="label">{label}</text>
  <text x="{bx + bw}" y="{y}" class="pct" text-anchor="end">{pct:.2f}%</text>
  <rect x="{bx}" y="{y + 10}" width="{bw}" height="18" rx="4" class="track"/>
  <rect x="{bx}" y="{y + 10}" width="{dw:.1f}" height="18" rx="4" class="done"/>
  <rect x="{bx + dw:.1f}" y="{y + 10}" width="{pw:.1f}" height="18" class="{cls}"/>
  <rect x="{bx + dw + pw:.1f}" y="{y + 10}" width="{rw:.1f}" height="18" class="compiler"/>
  <text x="{bx}" y="{y + 42}" class="detail">{detail}</text>"""

    def names(y, label, named, ours, whole, compiler, what):
        found = named - compiler
        label += f' <tspan class="note">· {found / (whole - compiler) * 100:.2f}% without the names the compiler makes</tspan>'
        return bar(y, label, found - ours, ours, whole, f"{named:,} of {whole:,} named · {found - ours:,} original (green) · "
                   f"{ours:,} created (blue) · {compiler:,} {what} (grey)", "created", True, compiler)

    dd, dt = data_progress()
    fn, fc, ft, fk = name_progress.function_names([r[1] for r in rows])
    vn, vc, vt, vk = name_progress.variable_names()
    mn, mt = name_progress.member_names()
    height = 540
    svg = f"""<svg xmlns="http://www.w3.org/2000/svg" width="{width}" height="{height}" viewBox="0 0 {width} {height}">
  <style>
    .bg {{ fill: #0d1117; }}
    .title {{ font: 600 18px sans-serif; fill: #e6edf3; }}
    .sub {{ font: 12px sans-serif; fill: #8b949e; }}
    .label {{ font: 600 14px sans-serif; fill: #e6edf3; }}
    .pct {{ font: 600 14px sans-serif; fill: #3fb950; }}
    .detail {{ font: 12px sans-serif; fill: #8b949e; }}
    .track {{ fill: #21262d; }}
    .done {{ fill: #3fb950; }}
    .partial {{ fill: #d29922; }}
    .created {{ fill: #388bfd; }}
    .compiler {{ fill: #6e7681; }}
    .note {{ font: 12px sans-serif; fill: #8b949e; }}
    .members {{ fill: #a371f7; }}
    .section {{ font: 600 13px sans-serif; fill: #8b949e; letter-spacing: 1px; }}
  </style>
  <rect width="{width}" height="{height}" rx="10" class="bg"/>
  <text x="24" y="34" class="title">SSX Tricky decompilation progress</text>
  <text x="24" y="54" class="sub">NTSC-U SLUS_203.26 · matching C++ · without Sony's SDK and the compiler's libraries · updated {date}</text>{bar(76, "Total matching", mb, pb, tb, f"{mb:,} of {tb:,} bytes of code matched (functions in split source files)")}{bar(136, "Functions", mat, par, total, f"{mat:,} of {total:,} functions matched · {par:,} partial")}{bar(196, "Data", dd, 0, dt, f"{dd:,} of {dt:,} bytes of initialised data (.data, .rodata, .sdata) in C++ source files · data not split yet" if dd == 0 else f"{dd:,} of {dt:,} bytes of initialised data (.data, .rodata, .sdata) in C++ source files")}
  <text x="24" y="270" class="section">Names</text>{names(292, "Function names", fn, fc, ft, fk, "type info, constructors of files")}{names(352, "Variable names", vn, vc, vt, vk, "vtables, type info")}{bar(412, "Class and struct members", 0, mn, mt, f"{mn:,} of {mt:,} members with an offset named, original and created together · {mt - mn:,} Unknown", "members", True)}{bar(472, "Files", real, de, len(units), f"{len(units)} source files · {real} real names (green) · {de} descriptive (blue) · {ph} placeholders", "created", True)}
</svg>
"""
    GRAPHIC.parent.mkdir(exist_ok=True)
    GRAPHIC.write_text(svg)
    print(f"Wrote {GRAPHIC.relative_to(ROOT)}")


def list_missing_rows(rows):
    """Every partial needs a row in doc/problematic_functions.md; prints the ones without."""
    named = set()
    for line in (ROOT / "doc" / "problematic_functions.md").read_text().splitlines():
        if line.startswith("| `"):
            named.update(re.findall(r"`([^`]+)`", line.split("|")[1]))
    missing = [f"{unit}: {name}" for unit, name, _, _, status, _ in rows if status == "Partial" and name not in named]
    if missing:
        print(f"{len(missing)} partial(s) without a row in doc/problematic_functions.md:", *missing, sep="\n  ")


def main():
    if not OBJDIFF_JSON.exists() or not (ROOT / "obj" / "target").exists() or not (ROOT / "obj" / "current").exists():
        sys.exit("obj/target, obj/current or objdiff.json missing. Run `./configure.py -c --objects && ninja -j3` first.")
    output = OUTPUT
    if len(sys.argv) == 3 and sys.argv[1] == "--without-libraries":
        output = Path(sys.argv[2]).resolve()
    elif len(sys.argv) > 1:
        sys.exit(__doc__)
    os.chdir(ROOT)
    units = json.loads(OBJDIFF_JSON.read_text())["units"]
    unbuilt = []
    if output != OUTPUT:
        unbuilt = [u["name"] for u in units if u["metadata"].get("not_built")]
        units = [u for u in units if u["name"] not in unbuilt]
    rows = collect(units)
    no_src = {u["name"] for u in units if "base_path" not in u}
    kept = [r for r in rows if r[0] in no_src]
    rows = [r for r in rows if r[0] not in no_src]
    others = not_counted.units()
    apart = [r for r in rows if r[0] in others]
    rows = [r for r in rows if r[0] not in others]
    date = datetime.date.today().isoformat()
    desc = descriptive_units()
    write_markdown(rows, apart, kept, date, desc, output, unbuilt)
    if output == OUTPUT:
        write_graphic(rows, date, desc)
    list_missing_rows(rows + apart)


if __name__ == "__main__":
    main()
