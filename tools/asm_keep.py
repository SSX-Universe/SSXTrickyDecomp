#!/usr/bin/env python3
"""Links a unit from its compiled C++ while some of its functions keep retail's asm (doc/data_sections.md, "Stage B").
SSX 3's scripts/asm_keep.py, without the parts for .lit4 and $gp, which the game doesn't use (it is built with -G0).

A unit in config/linked_cxx.txt links its compiled object. A function of it that doesn't match yet (a partial, or one
with no C++, listed in config/linked_asm_funcs.txt) would put wrong code in the executable, so the linked object is made
from the compiler's assembly output with each of those functions replaced by the retail asm of its INCLUDE_ASM line, at
the same position. obj/current (what objdiff compares) is not touched.

`cut` rewrites the compiler output:
  - the function's code, from `.ent` to `.end`, is cut. The .text after it goes to a section of its own,
    `.text.lcxx<N>`, so the compiled .text becomes parts with a gap where each cut function was;
  - its data stays where GCC emitted it (string literals, which the asm still uses through its D_ names), except that its
    jump tables get the words of the retail jump table in the same order (the case labels the retail asm defines with
    `jlabel`), under the retail name `jtbl_XXXXXXXX`;
  - each cut function's asm goes to a piece file, `<file.s>.keep<N>.s`: the INCLUDE_ASM expansion, without the
    `.section .rodata` block that splat puts the function's constants in.
`merge` assembles the pieces with binutils (like every INCLUDE_ASM object) and joins them with the compiled object through
`ld -r`, whose script interleaves .text: part 0, piece 1, part 1, ...
The full link's SHA-1 proves the result, the data of the kept functions included.

    python3 tools/asm_keep.py cut <file.s> <unit> <func>[,<func>...]
    python3 tools/asm_keep.py merge <file.s> <object>       (in place)
"""
import re
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
CROSS = str(ROOT / "tools" / "binutils" / "mips-ps2-decompals-")

SECTION_RE = re.compile(r"\s*(?:\.section\s+([^\s,]+)|\.(text|data|rdata|sdata|sbss|bss)\s*$)")
TEXT_FLAGS = ',"ax",@progbits'


def section_of(line):
    m = SECTION_RE.match(line)
    if not m:
        return None
    return m.group(1) or "." + m.group(2)


def asm_file(unit, func):
    path = ROOT / "asm" / "nonmatchings" / unit / f"{func}.s"
    if not path.exists():
        sys.exit(f"asm_keep: no retail asm {path}")
    return path


def find_jtbl(unit, name):
    """The `.word` operands of retail jump table `name`: from an asm file of the unit or splat's data files."""
    files = list((ROOT / "asm" / "nonmatchings" / unit).glob("*.s")) + list((ROOT / "asm" / "data").rglob("*.s"))
    pattern = re.compile(rf"^\s*dlabel\s+{re.escape(name)}\s*$")
    for path in files:
        lines = path.read_text(encoding="latin-1").split("\n")
        for i, line in enumerate(lines):
            if not pattern.match(line):
                continue
            words = []
            for l in lines[i + 1:]:
                s = re.sub(r"/\*.*?\*/", "", l).strip()
                if not s:
                    continue
                m = re.match(r"\.word\s+(\S+)$", s)
                if not m:
                    break
                words.append(m.group(1))
            return words
    sys.exit(f"asm_keep: retail jump table {name} not found")


def retail_info(unit, func):
    """(piece text, [jump table names in address order]) of a retail function's asm."""
    body, skip = [], False
    for line in asm_file(unit, func).read_text(encoding="latin-1").split("\n"):
        sec = section_of(line)
        if sec is not None:
            skip = sec != ".text"
            continue
        if not skip:
            body.append(line)
    code = "\n".join(body)
    jtbls = sorted(set(re.findall(r"%(?:hi|lo)\((jtbl_[0-9A-Fa-f]{8})\)", code)))
    piece = (
        '.include "include/macro.inc"\n'
        # not .text: binutils gives .text 16-byte alignment, which would pad the part before the piece
        f'.section .text.keep{TEXT_FLAGS}\n'
        "   .set noat\n"
        "   .set noreorder\n"
        f"{code}\n"
        "   .set reorder\n"
        "   .set at\n"
    )
    return piece, jtbls


def static_init_names(unit):
    """{compiled name pattern: retail name} of the unit's static initialisers (config/static_inits.txt): their names are
    changed in the object, after this step."""
    for line in (ROOT / "config" / "static_inits.txt").read_text().splitlines():
        f = line.split("#", 1)[0].split()
        if f and f[0] == unit:
            return dict(zip("ID", f[1:]))
    return {}


def keep_name(cname, renamed):
    m = re.match(r"_GLOBAL_[.$]([ID])[.$]", cname)
    return renamed.get(m.group(1), cname) if m else cname


def cut_data(region, unit, func, jtbls, section):
    """(data lines of a cut function with retail's jump tables, case labels that the tables use)."""
    out, case_labels, code_labels = [], set(), set()
    sec = section
    for l in region:
        s = section_of(l)
        if s is not None:
            sec = s
            continue
        m = re.match(r"(\$L\d+):", l.strip())
        if m and sec.startswith(".text"):
            code_labels.add(m.group(1))
    sec, tables, j = section, 0, 0
    while j < len(region):
        l = region[j]
        s = section_of(l)
        if s is not None:
            sec = s
            if not s.startswith(".text"):
                out.append(l)
            j += 1
            continue
        if sec.startswith(".text"):
            j += 1
            continue
        m = re.match(r"(\$L\d+):$", l.strip())
        k, count = j + 1, 0
        while m and k < len(region):
            w = re.match(r"\s*\.word\s+(\$L\d+)\s*$", region[k])
            if not w or w.group(1) not in code_labels:
                break
            count += 1
            k += 1
        if count:
            if tables >= len(jtbls):
                sys.exit(f"asm_keep: {func}: more jump tables in the C++ than in retail ({len(jtbls)})")
            name = jtbls[tables]
            words = find_jtbl(unit, name)
            if len(words) < count or any(w not in ("0x00000000", "0") for w in words[count:]):
                sys.exit(f"asm_keep: {func}: jump table {name} has {len(words)} words, the C++ one {count}")
            words = words[:count]
            case_labels |= {w for w in words if w.startswith(".L")}
            # the case labels get global names: a `.L` name stays local to the piece
            out += [l, f"\t.globl\t{name}", f"{name}:"]
            out += [f"\t.word\t{'lcxx' + w if w.startswith('.L') else w}" for w in words]
            tables += 1
            j = k
            continue
        out.append(l)
        j += 1
    if tables != len(jtbls):
        sys.exit(f"asm_keep: {func}: {tables} jump tables in the C++, retail has {len(jtbls)}")
    return out, case_labels


def cut(path, unit, funcs):
    lines = Path(path).read_text(encoding="latin-1").split("\n")
    renamed = static_init_names(unit)
    out, pieces, found = [], [], set()
    section, i = ".text", 0

    def text_line():
        return f"\t.section\t.text.lcxx{len(pieces)}{TEXT_FLAGS}"

    while i < len(lines):
        line = lines[i]
        m = re.match(r"\s*\.ent\s+(\S+)\s*$", line)
        func = keep_name(m.group(1), renamed) if m else None
        if func in funcs:
            found.add(func)
            end = i
            while not re.match(rf"\s*\.end\s+{re.escape(m.group(1))}\s*$", lines[end]):
                end += 1
            piece, jtbls = retail_info(unit, func)
            data, case_labels = cut_data(lines[i:end + 1], unit, func, jtbls, section)
            for label in sorted(case_labels):
                piece, n = re.subn(rf"^(\s*(?:jlabel\s+{re.escape(label)}|{re.escape(label)}:)\s*)$",
                                   rf"\1\n.globl lcxx{label}\nlcxx{label}:", piece, flags=re.M)
                if n != 1:
                    sys.exit(f"asm_keep: {func}: case label {label} not in the retail asm")
            pieces.append(piece)
            # the alignment GCC wrote for the function belongs to it, not to the part before: the asm has its own
            head = len(out)
            while head and re.match(r"\s*\.(globl|weak|align)\s", out[head - 1]):
                head -= 1
            out[head:] = [l for l in out[head:] if section != ".text" or not re.match(r"\s*\.align\s", l)]
            out += data + [text_line()]
            section = ".text"
            i = end + 1
            continue
        s = section_of(line)
        if s is not None:
            section = s
            if s == ".text" and pieces:
                line = text_line()
        out.append(line)
        i += 1
    missing = [f for f in funcs if f not in found]
    if missing:
        sys.exit(f"asm_keep: not in the compiler output: {', '.join(missing)}")
    Path(path).write_text("\n".join(out), encoding="latin-1")
    for n, piece in enumerate(pieces, 1):
        Path(f"{path}.keep{n}.s").write_text(piece, encoding="latin-1")
    Path(f"{path}.keep").write_text(f"{len(pieces)}\n")


def merge(path, out):
    main = f"{out}.cut.o"
    Path(out).replace(main)
    count = int(Path(f"{path}.keep").read_text())
    parts, inputs = [f"{main}(.text)"], [main]
    for k in range(1, count + 1):
        piece, obj = f"{path}.keep{k}.s", f"{path}.keep{k}.o"
        subprocess.run([f"{CROSS}as", "-no-pad-sections", "-EL", "-march=5900", "-mabi=eabi", "-Iinclude", piece, "-o", obj],
                       check=True)
        # the pieces' own empty, 16-aligned sections would pad the ends of the main object's
        subprocess.run([f"{CROSS}objcopy", "-R", ".text", "-R", ".data", "-R", ".bss", "-R", ".reginfo", "-R", ".pdr",
                        "-R", ".MIPS.abiflags", "-R", ".gnu.attributes", obj], check=True)
        parts += [f"{obj}(.text.keep)", f"{main}(.text.lcxx{k})"]
        inputs.append(obj)
    script = f"{path}.keep.ld"
    Path(script).write_text("SECTIONS\n{\n  .text : { " + " ".join(parts) + " }\n}\n")
    subprocess.run([f"{CROSS}ld", "-EL", "-r", "-T", script, *inputs, "-o", out], check=True)


def main():
    if len(sys.argv) == 5 and sys.argv[1] == "cut":
        cut(sys.argv[2], sys.argv[3], sys.argv[4].split(","))
    elif len(sys.argv) == 4 and sys.argv[1] == "merge":
        merge(*sys.argv[2:])
    else:
        sys.exit(__doc__)


if __name__ == "__main__":
    main()
