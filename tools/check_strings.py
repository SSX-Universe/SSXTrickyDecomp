#!/usr/bin/env python3
"""Check the string literals of decompiled functions against the retail strings they replace.

check_func.py counts a function as a MATCH when the only differences are data symbol names (retail
D_XXXXXXXX, the C++ its own [.rodata]+0x10), and verify_build.sh links the retail asm, so neither ever
compares the bytes of a string literal. This script does: for every instruction pair where the retail side
refers to D_XXXXXXXX and the C++ side to a section of its own object, it reads the retail data at that
address and, when it is a C string, compares it with the compiled bytes at the C++ relocation target.

    python3 tools/check_strings.py                 every unit with decompiled functions
    python3 tools/check_strings.py <unit> [...]    only these units (e.g. fe/festaterewards)

Run after `python3 configure.py -c --objects && ninja` (it reads obj/current). Prints one line per wrong literal
and exits non-zero if there is any.
"""
import glob, json, os, re, struct, subprocess, sys, tempfile

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import match_rules

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
OBJDIFF = os.path.join(ROOT, "tools", "objdiff", "objdiff-cli-linux-x86_64")
ELF = os.path.join(ROOT, "disc", "SLUS_203.26")
FILE_DELTA = 0x00100000 - 0x1000          # VRAM = file offset + this, in the main segment
# Only %lo and %gp_rel operands: with REL relocations the addend of a %hi half isn't always shown.
RETAIL_SYM = re.compile(r"%(?:lo|gp_rel)\((D_[0-9A-Fa-f]{8})\)")
OWN_SECTION = re.compile(r"%(?:lo|gp_rel)\(\[(\.[a-z0-9.]+)\]([+-]0x[0-9a-fA-F]+)?\)")


def c_string(data, off, limit=256):
    """The NUL-terminated printable string at data[off], or None if the bytes there aren't one."""
    if off < 0 or off >= len(data):
        return None
    end = data.find(b"\0", off, off + limit)
    if end <= off:
        return None
    s = data[off:end]
    if all(32 <= c < 127 or c in (9, 10, 13) for c in s):
        return s
    return None


def sections(path):
    """name -> bytes for the sections of a little-endian ELF32 object."""
    d = open(path, "rb").read()
    shoff, = struct.unpack_from("<I", d, 0x20)
    shentsize, shnum, shstrndx = struct.unpack_from("<HHH", d, 0x2E)
    hdrs = [struct.unpack_from("<IIIIII", d, shoff + i * shentsize) for i in range(shnum)]
    strtab = hdrs[shstrndx]
    names = d[strtab[4]:strtab[4] + strtab[5]]
    out = {}
    for name, typ, _flags, _addr, off, size in hdrs:
        n = names[name:names.index(b"\0", name)].decode()
        out[n] = b"" if typ == 8 else d[off:off + size]     # SHT_NOBITS has no bytes
    return out


def paired_rows(left, right):
    """(row, retail's instruction, the C++'s) for the rows of one function that refer to data on the C++ side by a low
    half or $gp (the %hi rows don't show the whole address). check_data.py uses it too."""
    for i, ((a, _), (b, _)) in enumerate(zip(match_rules.rows(left), match_rules.rows(right))):
        if "%lo(" in b or "%gp_rel(" in b or "(gp)" in b:
            yield i, a, b


def retail_address(text):
    """The address a retail instruction refers to with a low half or $gp, or None"""
    m = match_rules.LO_SYM.search(text) or re.search(r"%gp_rel\(([A-Za-z_$][\w$]*)([+-]0x[0-9a-fA-F]+)?\)", text)
    if m:
        address = match_rules._resolve(m.group(1), m.group(2))
        if address is None and match_rules._call_address(m.group(1)) is not None:       # func_XXXXXXXX
            address = match_rules._call_address(m.group(1)) + int(m.group(2) or "0", 16)
        return address
    m = re.search(r"(-?0x[0-9a-fA-F]+)\(gp\)", text) or re.search(r"\bgp, (-?0x[0-9a-fA-F]+)$", text)
    return GP + int(m.group(1), 16) if m else None


def retail_bytes(retail, address, length):
    """Retail's initial bytes at an address (zeros in .bss), or None outside its data"""
    if not DATA[0] <= address <= address + length <= DATA[2]:
        return None
    stored = max(0, min(length, DATA[1] - address))
    return retail[address - FILE_DELTA:address - FILE_DELTA + stored] + bytes(length - stored)


def diff_unit(unit):
    """objdiff's JSON for one unit: retail on the left, the C++ on the right"""
    with tempfile.NamedTemporaryFile(suffix=".json", delete=False) as fh:
        out = fh.name
    res = subprocess.run([OBJDIFF, "diff", "-p", ROOT, "-u", unit, "-o", out, "--format", "json"],
                         capture_output=True, text=True)
    try:
        if res.returncode != 0:
            sys.exit(f"objdiff failed on {unit}: {res.stderr or res.stdout}")
        return json.load(open(out))
    finally:
        os.unlink(out)


GP = 0x004A30F0
DATA = 0x0031D300, 0x003BBAC9, 0x0040C174       # retail's data: start, end of the stored bytes, end of .bss
RETAIL_GP = re.compile(r"(-?0x[0-9a-fA-F]+)\(gp\)")
OWN_LIT4 = re.compile(r"\[\.lit4\](?:\+(0x[0-9a-fA-F]+))?\(gp\)")


def wrong_floats(left, right, secs, retail):
    """The $gp-relative .lit4 constants of one function that differ from retail, as messages. check_func counts
    `lwc1 f0, -0x54fc(gp)` against `lwc1 f0, [.lit4]+0xc(gp)` as a data rename without comparing the values."""
    problems = []
    lit4 = secs.get(".lit4", b"")
    for _, a, b in paired_rows(left, right):
        ma, mb = RETAIL_GP.search(a), OWN_LIT4.search(b)
        if not ma or not mb or match_rules._strip_syms(a) != match_rules._strip_syms(b):
            continue
        addr = GP + int(ma.group(1), 16)
        off = int(mb.group(1) or "0", 16)
        if off + 4 > len(lit4) or addr - FILE_DELTA + 4 > len(retail):
            continue
        want, have = retail[addr - FILE_DELTA:addr - FILE_DELTA + 4], lit4[off:off + 4]
        if want != have:
            fw, fh = struct.unpack("<f", want)[0], struct.unpack("<f", have)[0]
            problems.append(f"retail 0x{addr:08X} is {fw:g} (0x{want[::-1].hex().upper()}), the C++ has {fh:g}")
    return problems


def wrong_literals(left, right, secs, retail):
    """The string literals of one function (objdiff JSON symbols) that differ from retail, as messages."""
    problems, seen = [], set()
    for _, a, b in paired_rows(left, right):
        ma, mb = RETAIL_SYM.search(a), OWN_SECTION.search(b)
        if not ma or not mb or match_rules._strip_syms(a) != match_rules._strip_syms(b):
            continue                         # not the same instruction (a partial whose rows don't line up)
        addr = int(ma.group(1)[2:], 16)
        want = c_string(retail, addr - FILE_DELTA)
        if want is None:
            continue                         # not a string (a table, a float, a vtable...)
        sec, add = mb.group(1), int(mb.group(2) or "0", 16)
        if add < 0:
            continue                         # a biased table base (array[i - n]), not the start of a string
        have = secs.get(sec, b"")[add:add + len(want) + 1]
        if have != want + b"\0" and addr not in seen:
            seen.add(addr)
            got = c_string(secs.get(sec, b""), add)
            shown = repr(got.decode()) if got is not None else repr(have)
            problems.append(f"retail {ma.group(1)} is {want.decode()!r}, the C++ has {shown}")
    return problems


def decompiled_units():
    units = []
    for path in glob.glob(os.path.join(ROOT, "src", "**", "*.c*"), recursive=True):
        if "#ifdef SKIP_ASM" in open(path, encoding="utf-8", errors="replace").read():
            units.append(os.path.splitext(os.path.relpath(path, os.path.join(ROOT, "src")))[0])
    return sorted(units)


def check_unit(unit, objdiff_units, retail):
    u = objdiff_units.get(unit)
    if u is None or not os.path.exists(u["base_path"]):
        return []
    data = diff_unit(unit)
    secs = sections(u["base_path"])
    right = {s["name"]: s for s in data["right"]["symbols"] if s.get("kind") == "SYMBOL_FUNCTION"}
    problems = []
    for left in data["left"]["symbols"]:
        r = right.get(left["name"])
        if left.get("kind") != "SYMBOL_FUNCTION" or r is None or not r.get("instructions"):
            continue
        problems += [f"{unit}: {left['name']}: {p}" for p in wrong_literals(left, r, secs, retail)]
    return problems


def main():
    os.chdir(ROOT)
    objdiff_units = {u["name"]: u for u in json.load(open("objdiff.json"))["units"]}
    retail = open(ELF, "rb").read()
    units = sys.argv[1:] or decompiled_units()
    problems = []
    for i, unit in enumerate(units):
        problems += check_unit(unit, objdiff_units, retail)
        if len(units) > 20 and (i + 1) % 100 == 0:
            print(f"...{i + 1}/{len(units)} units", file=sys.stderr)
    for p in problems:
        print(p)
    print(f"{len(problems)} wrong string literal(s) in {len(units)} unit(s)")
    sys.exit(1 if problems else 0)


if __name__ == "__main__":
    main()
