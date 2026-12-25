#!/usr/bin/env python3
"""How much of SSX Tricky has names: functions and variables, each split into original and created names, and class members.

Like the SSX 3 decomp's progress graph (its scripts/matching_report.py, name_progress()), but the names in the C++ count too:

  * Functions: every function of the report (MATCHING.md's rows).
  * Variables: every object in .data/.sdata/.sbss/.bss that code refers to (a %hi/%lo/%gp_rel symbol or a $gp-relative offset
    in asm/) or that the symbol files list, every variable that the compiled C++ defines, and the named .rodata objects of the
    symbol files. Each address counts: a header's constant once for each file that has a copy, whether code uses it or not.
    A reference into an object of known size (`size:` in the symbol files, or the C++ object's) counts as that object.
    Named = the symbol files or the C++ (cxx_objects()) have a name for it.
    Not variables, so not counted: string and number literals and jump tables; and the compiler's temporaries (_$tmp_N), which hold
    an initialiser's value for the one place that copies it: nobody declared them, so they can't get a name.
  * No names (unnamed()): the placeholders func_/D_/jtbl_/lit_/literal_XXXXXXXX, and any other name with an address or "unknown"
    in it, wherever it stands: _GLOBAL_$I$D_003381E8, unknownSlot2__10cFogVolume, a parameter of an unknown class.
  * The compiler's own: vtables and type info objects, type-info functions (__tf...), and the functions that run a file's
    constructors and destructors (_GLOBAL_$I$..., _GLOBAL_$D$...). They count, as in SSX 3's measure, but as a group of their own:
    nobody had to find these names. The graph gives the percentage without them too.
  * Created names: marked `descriptive` in the symbol files or in the C++ (marked_descriptive()). A function's own static counts as
    created even without the mark, because retail can't tell its name. Every other name counts as original: a real name from
    RTTI, SSX 3, strings or the libraries' symbols (doc/name_sources.md).
  * Members of classes and structs with their offset in front: named = without "unknown" (member_names()).

    python3 tools/name_progress.py      prints the figures
tools/matching_report.py draws them on doc/progress.svg.
It needs the per-function objects, like the report: ./configure.py -c --objects && ninja -j3. The matching build has no obj/current.
Sony's SDK, the compiler's runtime and the C library aren't counted (tools/not_counted.py): neither their functions, nor their
data, nor a variable that only their code refers to.
"""
import json
import re
import sys
from collections import defaultdict
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
if __name__ == "__main__" and not (Path(__file__).resolve().parent.parent / "obj" / "current").exists():
    sys.exit("obj/current is missing: run ./configure.py -c --objects && ninja -j3")
import check_addresses
import check_bytes
import not_counted

ROOT = Path(__file__).resolve().parent.parent
SYMBOL_FILES = [ROOT / "config" / "us" / f for f in
                ("symbol_addrs.txt", "eac_symbol_addrs.txt", "sdk_symbol_addrs.txt", "rodata_labels.txt")]
YAML = ROOT / "config" / "us" / "ssxdvd.yaml"
LINKED_UNITS = ROOT / "config" / "linked_cxx.txt"
LINKED_SECTIONS = ROOT / "config" / "linked_cxx_sections.txt"
OBJDIFF_JSON = ROOT / "objdiff.json"
# Data sections of the retail ELF (its section headers): real variables live in these.
DATA_SECTIONS = [(0x0031D300, 0x0031D300 + 0x423D0),   # .data
                 (0x003BB900, 0x003BB900 + 0x1C9),     # .sdata
                 (0x003BBB00, 0x003BBB00 + 0x1A4),     # .sbss
                 (0x003BBD00, 0x003BBD00 + 0x50474)]   # .bss
RODATA = (0x0035F700, 0x0035F700 + 0x5C090)
GP = 0x003C38F0
PLACEHOLDER = re.compile(r"(?:func|D|jtbl|lit|literal)_[0-9A-Fa-f]{8}|[0-9A-F]{8}|unknown|Unknown")
COMMON = (0xFFF2, 0xFF03)                    # section numbers of common symbols
TEMPORARY = re.compile(r"_\$tmp_\d+")         # the compiler's own, for an initialiser: not a variable of the source
COMPILERS = re.compile(r"_vt\$|__t[if][\dQ]|_GLOBAL_\$[ID]\$")      # vtables, type info, static constructors and destructors
VARIABLE = re.compile(r"\s*(?!(?:return|else|delete|goto|case|new)\b)(?:[A-Za-z_][\w:<>]*[\s*&]+)+(?:\w+::)*(\w+)\s*"
                      r"(?:\[|=|;|,|\{|\(|__attribute__|$)")
MEMBER = re.compile(r"(?:[\w:<>,]+[\s*&]+)+?(?:\(\*\s*)?(\w+)\)?\s*[\[:;,(=]")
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


def unnamed(name):
    """Whether a name is no name: a placeholder, or one with an address or "unknown" in it"""
    return bool(PLACEHOLDER.search(name))


def function_names(function_rows):
    """(named, created, total, made by the compiler) over the report's functions: function_rows is a list of mangled names. The
    last are among the named, but not among the created."""
    descriptive = descriptive_names()
    named = [n for n in function_rows if not unnamed(n)]
    own = [n for n in named if not COMPILERS.match(n)]
    return len(named), sum(1 for n in own if n in descriptive), len(function_rows), len(named) - len(own)


def section_places(unit, obj):
    """{section: [(offset in our section, retail's address - that offset)]} of a unit, from the instructions of its functions that
    are the same as retail's but for the addresses."""
    places = defaultdict(list)
    for name, value, size, kind, _, where in obj.syms:
        extent = kind == 2 and size and where < len(obj.names) and check_bytes.retail_extent(unit, name)
        n = size // 4
        if not extent or not (extent[1] == n or extent[1] == n + 1 and check_bytes.retail_word(extent[0] + n * 4) == 0):
            continue                               # retail's may have one nop more, for the alignment of the next function
        relocs = {offset - value: (kind, s) for offset, kind, s in obj.rel.get(where, []) if value <= offset < value + size}
        words = [(obj.word(where, value + i * 4), check_bytes.retail_word(extent[0] + i * 4)) for i in range(n)]
        free = {check_bytes.R_26: 0x3FFFFFF, check_bytes.R_32: 0xFFFFFFFF}
        if any((a ^ b) & ~(free.get(relocs[i * 4][0], 0xFFFF) if i * 4 in relocs else 0) for i, (a, b) in enumerate(words)):
            continue
        high = {}                                  # register -> the symbol and the two halves of the last `lui` into it
        for i, (ours, theirs) in enumerate(words):
            kind, s = relocs.get(i * 4, (0, 0))
            if kind == check_bytes.R_HI16:
                high[ours >> 16 & 31] = (s, ours & 0xFFFF, theirs & 0xFFFF)
            elif kind == check_bytes.R_LO16 and high.get(ours >> 21 & 31, (None,))[0] == s:
                _, a, b = high[ours >> 21 & 31]
                offset = obj.syms[s][1] + (a << 16) + check_bytes.sext16(ours & 0xFFFF)
                places[obj.syms[s][5]].append((offset, (b << 16) + check_bytes.sext16(theirs & 0xFFFF) - offset))
    return places


def cxx_objects():
    """The variables that the compiled C++ (obj/current) defines, at their retail addresses: [(address, name, size, unit)]. And
    [(start, end)] of the units' .data and .sdata: what has no name in there is a string or a number of the code's own.

    In a unit that config/linked_cxx.txt links, .data, .sdata and .rodata begin where its entry in ssxdvd.yaml says; .bss, .sbss
    and the type info objects are at the addresses of config/linked_cxx_sections.txt. The identical link proves all of them.
    In the few units that aren't linked, the code says where a section is (section_places()): all instructions that refer to
    it must agree, or for .rodata all that refer to the object or to the ones before and behind it. What stays uncertain is
    left out."""
    linked = {line.strip() for line in LINKED_UNITS.read_text().splitlines()}
    starts, fixed = defaultdict(dict), {}
    for line in YAML.read_text().splitlines():
        m = re.match(r"\s*- \[(0x[0-9A-Fa-f]+),\s*\.?(data|sdata|rodata),\s*([^\]\s]+)\s*\]", line)
        if m:
            starts[m.group(3)].setdefault("." + m.group(2), int(m.group(1), 16) + not_counted.FILE_TO_ADDRESS)
    for line in LINKED_SECTIONS.read_text().splitlines():
        f = line.split("#")[0].split()
        if len(f) == 3:
            fixed[f[0], f[1].lstrip("=")] = int(f[2], 16)
    others, out, covered = not_counted.units(), [], []
    for entry in json.loads(OBJDIFF_JSON.read_text())["units"]:
        unit, path = entry["name"], entry.get("base_path")
        if not path or unit in others:
            continue
        obj = check_bytes.Obj(ROOT / path)
        places = {} if unit in linked else section_places(unit, obj)
        sections = defaultdict(list)
        for name, value, size, kind, _, section in obj.syms:
            if not name or kind > 1:               # functions, sections and files
                continue
            if section in COMMON:
                address = fixed.get((unit, name)) or check_addresses.named_address(name)
                if address:
                    out.append((address, name, size, unit))
            elif 0 < section < len(obj.names) and obj.names[section] in (".data", ".sdata", ".rodata", ".bss", ".sbss"):
                sections[section].append((value, name, size))
        for section, objects in sections.items():
            kind = obj.names[section]
            objects.sort()
            ends = [o[0] for o in objects[1:]] + [obj.sh[section][5]]
            objects = [(o[0], o[1], o[2] or end - o[0]) for o, end in zip(objects, ends)]        # .lcomm gives no size
            if unit in linked:
                start = fixed.get((unit, kind), starts[unit].get(kind))
                where = [start] * len(objects)
            else:
                said = places.get(section, [])
                where = [{place for offset, place in said if o[0] <= offset < o[0] + max(o[2], 1)} for o in objects]
                if kind != ".rodata":
                    where = [{place for _, place in said}] * len(objects)
                where = [next(iter(w)) if len(w) == 1 else None if w else 0 for w in where]      # 0: nothing says it
                for i, w in enumerate(where):      # between two that agree
                    before = next((x for x in where[i::-1] if x != 0), None)
                    if w == 0 and before == next((x for x in where[i:] if x != 0), 0):
                        where[i] = before
            out += [(start + o[0], o[1], o[2], unit) for start, o in zip(where, objects) if start]
        for section, kind in enumerate(obj.names):
            if unit in linked and kind in (".data", ".sdata") and starts[unit].get(kind):
                covered.append((starts[unit][kind], starts[unit][kind] + obj.sh[section][5]))
    return out, covered


def marked_descriptive(names, listed):
    """Which of these C++ variables have "descriptive" in the comment of a declaration: behind it or above it. Above a group of
    declarations it holds for all of them, up to an empty line, if it says "names"; but not for a name that the symbol files
    list: they have a mark of their own, so a real name may stand in such a group."""
    wanted = {}
    for n in names:
        wanted.setdefault(n.rpartition("$")[2], set()).add(n)           # a static member: _<class>$<member>
    out = set()
    for path in source_files():
        block, fresh, group = "", False, ""        # the comment above, whether nothing is between, what holds for the group
        for line in path.read_text(errors="replace").splitlines():
            text = line.strip()
            if re.match(r"//|/\*(?!.*\*/\s*\w)|\*\s", text):
                block = block + " " + text if fresh else text
                fresh = True
                continue
            if fresh and re.search(r"\bnames\b", block, re.I):
                group = block
            if not text or text.startswith("}") and not fresh:
                group = ""
            m = VARIABLE.match(line)
            if m and m.group(1) in wanted:
                behind = line.partition("//")[2]
                if re.search(r"descriptive names\b", behind, re.I):
                    group = behind
                own = re.search("descriptive", behind + (block if fresh else ""), re.I)
                if own or re.search("descriptive", group, re.I):
                    out |= {n for n in wanted[m.group(1)] if own or n not in listed}
            fresh = False
    return out


def source_files():
    """The C++ and C files of src/ and include/, without the headers of Sony's SDK and of the compiler"""
    for folder in ("src", "include"):
        for path in sorted((ROOT / folder).rglob("*")):
            if path.suffix in (".h", ".cpp", ".c", ".inc") and not {"sdk", "gcc"} & set(path.relative_to(ROOT).parts):
                yield path


def member_names():
    """(named, total) over the members of classes and structs that have their offset in front (`/* 0x1C */ int Lives;`). A nested
    struct or union counts by the name behind its closing brace, if it has one. Not named = "unknown" in the name."""
    names = []
    for path in source_files():
        nested, depth = [], 0                      # the depths of nested structs that have an offset
        for line in path.read_text(errors="replace").splitlines():
            line = re.sub(r"//.*", "", line)
            m = re.match(r"\s*/\*\s*0x[0-9A-Fa-f]+\s*\*/\s*(.*)", line)
            if m and re.match(r"(?:struct|union)\b[^;]*\{\s*$", m.group(1)):
                nested.append(depth)
            elif m and MEMBER.match(m.group(1)):
                names.append(MEMBER.match(m.group(1)).group(1))
            depth += line.count("{") - line.count("}")
            if nested and depth == nested[-1]:
                nested.pop()
                m = re.search(r"\}\s*(\w+)[^}]*;", line)
                if m:
                    names.append(m.group(1))
    return sum(1 for n in names if "unknown" not in n.lower()), len(names)


def variables():
    """{address: (name or None, whether it is created, whether the compiler makes it)} of all variables that count."""
    descriptive = descriptive_names()
    names, by_name, extents = defaultdict(list), {}, []
    for line in symbol_lines():
        m = ENTRY.match(line)
        if not m or "type:func" in m.group(3).replace(" ", ""):
            continue
        a = int(m.group(2), 16)
        by_name[m.group(1)] = a
        names[a].append(m.group(1))
        sz = re.search(r"size:0x([0-9A-Fa-f]+)", m.group(3))
        if sz:
            extents.append((a, a + int(sz.group(1), 16)))
    listed = set(names)
    defined, temporary = defaultdict(list), []
    objects, covered = cxx_objects()
    local = set()                                  # statics in functions: name.123 in the object
    for a, name, size, _ in objects:
        if TEMPORARY.match(name):
            temporary.append((a, a + size))
            continue
        plain = re.sub(r"\.\d+$", "", name)
        if plain != name:
            local.add(a)
        defined[a].append(plain)
        extents.append((a, a + size))
    descriptive |= marked_descriptive({n for found in (*defined.values(), *names.values()) for n in found}, by_name)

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

    out = {}
    for a in refs | set(defined) | (listed - (elsewhere - refs)):
        if not_counted.data(a) or any(lo <= a < hi for lo, hi in temporary):
            continue
        inside = [lo for lo, hi in extents if lo <= a < hi]
        if not inside and a not in listed and any(lo <= a < hi for lo, hi in covered):
            continue                               # a literal
        a = min(inside, default=a)
        found = [n for n in defined[a] + names[a] if not unnamed(n)]
        if in_data(a) or RODATA[0] <= a < RODATA[1] and (found or a in defined and defined[a]):
            name = found[0] if found else None
            compiler = any(COMPILERS.match(n) for n in defined[a] + names[a])
            out[a] = (name, bool(found) and (a in local or name in descriptive), compiler)
    return out


def variable_names():
    """(named, created, total, made by the compiler) over the variables, like function_names()"""
    found = variables().values()
    named = [(ours, compiler) for name, ours, compiler in found if name]
    return (len(named), sum(1 for ours, compiler in named if ours and not compiler), len(found),
            sum(1 for _, compiler in named if compiler))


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
    for what, (named, ours, total, compiler) in (("functions (symbol files)", function_names(report_functions())),
                                                 ("variables", variable_names())):
        print(f"{what}: {named:,} of {total:,} named, {named - ours - compiler:,} original, {ours:,} created, {compiler:,} the "
              f"compiler's; without the compiler's {named - compiler:,} of {total - compiler:,}")
    mn, mt = member_names()
    print(f"members with an offset: {mn:,} of {mt:,} named, {mt - mn:,} Unknown")
