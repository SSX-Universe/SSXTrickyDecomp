"""Shared rules for deciding whether a decompiled function matches, from objdiff's JSON diff output.

Used by check_func.py (one function) and matching_report.py (every function).

A function matches when objdiff reports 100%, or when the only differences are:
  - the trailing nop that pads the retail function to an 8-byte boundary (part of the retail symbol's
    size but not of the compiled function's): one nop only, since more is another alignment. More count only
    where the compiled object has exactly as many nops before its next function (an `.align` in the source), or
  - the name of a data symbol: retail code still refers to unsplit data as D_XXXXXXXX (or jtbl_/lit_),
    while the C++ defines that data itself (a static table, a string literal, a vtable). When both sides
    name a symbol with a known address, the two addresses, addends included, must be equal, or
  - a $gp-relative operand: retail shows a raw offset such as -0x2e2c(gp) (a .lit4 float constant or a
    small global), the C++ a section reference such as [.lit4](gp). The values are not compared, so
    check them by hand (the retail address is 0x003C38F0 plus the offset). The same goes for a $gp-relative
    immediate (`addiu v1, gp, 0x1ce0` vs. `addiu v1, gp, %gp_rel(symbol)`), the address of a small-data object.
  - a vtable reference written the same on both sides (`%hi(_vt$7cCamera)`): retail's is a symbol of the
    asm data, the C++'s its own vtable, which objdiff counts as different symbols.
  - a call written the same on both sides (`jal reset__10cPIDFilterf`): when the C++ unit emits its own copy
    of the called inline (#pragma implementation), objdiff counts the call's target as a different symbol
    from retail's, although symbol names are unique and the call is the same. Only a jal/j whose operand is
    one named symbol counts (no section references or offsets); the copy itself is checked as its own
    function.
  - a %lo immediate that splat left raw in the retail asm (it reuses an earlier %hi register, e.g.
    `addiu v0, a2, 0x2168`), where the C++ has `%lo(symbol)`: accepted only when the low 16 bits of the
    symbol's address in config/us/symbol_addrs.txt equal the immediate, so the linked code is identical.
  - two spellings of one address (`%lo(cBELibrary::missionInfo+0xC28)` against `%lo(D_0043FA88-0x50)`):
    compared by resolved address.
  - the same for a raw `lui rd, 0xNN` against `lui rd, %hi(symbol)`: accepted when 0xNN is the symbol's
    carry-adjusted high half (splat leaves a %hi raw when two branch paths share one lui).
  - a raw `op rt, 0xNNNN(reg)` against `op rt, %lo(symbol)(reg)` (a load/store whose %lo splat left raw):
    accepted when the low 16 bits are the symbol's address and the function also uses the symbol's %hi.
  - static-initialiser file statics (a mangled `_N<file>$name`, e.g. include/cfm_sav.h's colours): every
    including unit has its own copy at its own address, so each static is paired with the one retail address
    it meets as %hi/%lo(D_XXXXXXXX) in the same function, and that function's raw rows for the static
    (lui, 0xNNNN(reg), op rd, rs, 0xNNNN) must equal that address. Only these file statics; user approved.
    The same pairing covers a plain-named file-scope static (`static tRGB kPEEventColors[3]`, unmangled) that
    has no address in symbol_addrs.txt: its raw rows must equal the one D_ address it is paired with in the
    same function (same instruction, same registers). User approved, 2026-12-04.
  - a call to an identical linkonce copy: retail calls X (`jal func_001DC990`), the C++ calls Y
    (`jal textf__5cFontffPCce`), and docs/proto_linkonce_matches.txt lists X's and Y's addresses among the
    places of one group of byte-identical inline copies. A name can only have one address, so the other copies
    can't share it. Only the listed groups count (no name matching); user approved.
  - a copy of a type-info function: retail keeps one in every object file that needs the class, but a name can have
    only one address, so the others are func_XXXXXXXX. One counts when the C++ unit that holds that address emits the
    class's __tf function and tools/type_info.py proves from retail's bytes that both are the same. claim_copy() stops
    the report if one address is ever claimed twice.
  - a copy the compiler wrote: the same for the other functions that a header defines inline. tools/inline_copies.py
    proves each one from the unit's own object and from its place among its neighbours; its docstring has the rule.

Neither this nor objdiff sees a type-info function's table of bases, so those are also proved by tools/type_info.py.
"""
import re

VT_REF = re.compile(r"%(?:hi|lo)\(_vt\$[\w$]+\)")
# a call to one named function symbol (not a section, label or offset)
SAME_CALL = re.compile(r"^\s*(?:jal|j)\s+[A-Za-z_$][\w$]*\s*$")
DATA_SYM = re.compile(r"\b(?:D|jtbl|lit|literal)_[0-9A-Fa-f]{8}\b")


def rows(sym):
    out = []
    for r in sym.get("instructions", []):
        ins = r.get("instruction")
        out.append((ins["formatted"] if ins else "", r.get("diff_kind", "")))
    return out


GP_RAW = re.compile(r"-?0x[0-9a-fA-F]+\(gp\)")
# The C++ side of a $gp-relative operand: a section reference ([.lit4]+0x8(gp)) or, for a named small-data
# global such as cBXString::EmptyString, %gp_rel(symbol)(gp).
GP_SECTION = re.compile(r"(\[\.[a-z0-9]+\](\+0x[0-9a-fA-F]+)?|%gp_rel\([^)]*\))\(gp\)")
# The same as an immediate (the address of a small-data object: `addiu v1, gp, 0x1ce0` in retail,
# `addiu v1, gp, %gp_rel(symbol)` in the C++).
GP_RAW_IMM = re.compile(r"\bgp, -?0x[0-9a-fA-F]+\b")
GP_SECTION_IMM = re.compile(r"\bgp, (\[\.[a-z0-9]+\](\+0x[0-9a-fA-F]+)?|%gp_rel\([^)]*\))")


OWN_SECTION_REF = re.compile(r"%(?:hi|lo)\(\[\.[a-z0-9.]+\]")
RETAIL_NAMED_DATA = re.compile(r"%(?:hi|lo)\(([A-Za-z_$][\w$]*)(?:[+-]0x[0-9a-fA-F]+)?\)")


LO_SYM = re.compile(r"%lo\(([A-Za-z_$][\w$]*)([+-]0x[0-9a-fA-F]+)?\)")
HI_SYM = re.compile(r"%hi\(([A-Za-z_$][\w$]*)([+-]0x[0-9a-fA-F]+)?\)")
RAW_IMM_END = re.compile(r"(-?0x[0-9a-fA-F]+)$")
_sym_addrs = None


def _symbol_address(name):
    global _sym_addrs
    if _sym_addrs is None:
        import os
        _sym_addrs = {}
        cfg = os.path.join(os.path.dirname(os.path.dirname(os.path.abspath(__file__))), "config")
        for fname in ("us/symbol_addrs.txt", "undefined_syms_auto.txt"):
            try:
                for line in open(os.path.join(cfg, fname)):
                    m = re.match(r"\s*(\S+)\s*=\s*(0x[0-9A-Fa-f]+);", line)
                    if m:
                        _sym_addrs.setdefault(m.group(1), int(m.group(2), 16))
            except OSError:
                pass
    return _sym_addrs.get(name)


def _same_raw_lo(a, b):
    """`op rd, rs, 0xNNNN` on one side against `op rd, rs, %lo(symbol[+off])` on the other with the same low 16
    bits (splat leaves some retail %lo raw, and names some retail constants as symbols, e.g. D_108EC)."""
    if LO_SYM.search(a) and not LO_SYM.search(b):
        a, b = b, a
    m = LO_SYM.search(b)
    r = RAW_IMM_END.search(a.strip())
    if not m or not r or a[:r.start()].strip() != b[:m.start()].strip():
        return False
    addr = _symbol_address(m.group(1))
    if addr is None:
        return False
    if m.group(2):
        addr += int(m.group(2), 16)
    return (int(r.group(1), 16) & 0xFFFF) == (addr & 0xFFFF)


LO_MEM_SYM = re.compile(r"%lo\(([A-Za-z_$][\w$]*)([+-]0x[0-9a-fA-F]+)?\)\((\w+)\)$")
RAW_MEM_END = re.compile(r"(-?0x[0-9a-fA-F]+)\((\w+)\)$")


def _same_raw_lo_mem(a, b, hi_syms):
    """`op rt, 0xNNNN(reg)` in retail against `op rt, %lo(symbol[+off])(reg)` in the C++: the raw %lo of a load
    or store (splat leaves it raw when the lui feeds several such accesses). Accepted only when the low 16 bits
    equal the symbol's address in config/us/symbol_addrs.txt AND the same function's code also pairs the symbol
    through its %hi (hi_syms): the static-initialiser file statics that every including unit copies."""
    m = LO_MEM_SYM.search(b.strip())
    r = RAW_MEM_END.search(a.strip())
    if not m or not r or m.group(3) != r.group(2) or a[:r.start()].strip() != b[:m.start()].strip():
        return False
    if m.group(1) not in hi_syms:
        return False
    addr = _symbol_address(m.group(1))
    if addr is None:
        return False
    if m.group(2):
        addr += int(m.group(2), 16)
    return (int(r.group(1), 16) & 0xFFFF) == (addr & 0xFFFF)


def _same_raw_hi(a, b):
    """`lui rd, 0xNN` on one side against `lui rd, %hi(symbol[+off])` on the other, where 0xNN is the symbol's
    carry-adjusted high half ((address + 0x8000) >> 16). splat leaves a %hi raw when one lui is shared by
    two branch paths and it can't pair it with a %lo."""
    if HI_SYM.search(a) and not HI_SYM.search(b):
        a, b = b, a
    m = HI_SYM.search(b)
    r = RAW_IMM_END.search(a.strip())
    if not m or not r or not a.strip().startswith("lui") or a[:r.start()].strip() != b[:m.start()].strip():
        return False
    addr = _symbol_address(m.group(1))
    if addr is None:
        return False
    if m.group(2):
        addr += int(m.group(2), 16)
    return (int(r.group(1), 16) & 0xFFFF) == (((addr + 0x8000) >> 16) & 0xFFFF)


SYM_OPERAND = re.compile(r"%(hi|lo)\(([A-Za-z_$][\w$:]*)([+-]0x[0-9a-fA-F]+)?\)")


def _resolve(name, off):
    """A symbol operand's address: objdiff prints static members demangled (cBELibrary::missionInfo), which GCC
    2.95 mangles as _10cBELibrary$missionInfo."""
    if "::" in name:
        cls, member = name.rsplit("::", 1)
        if "::" in cls:
            return None
        name = f"_{len(cls)}{cls}${member}"
    addr = _symbol_address(name)
    if addr is None:
        m = re.fullmatch(r"(?:D|lit|jtbl)_([0-9A-Fa-f]{8})", name)   # a splat placeholder is its own address
        if not m:
            return None
        addr = int(m.group(1), 16)
    return addr + (int(off, 16) if off else 0)


def _same_address(a, b):
    """The same instruction with two spellings of one address on the two sides, e.g. retail
    %lo(cBELibrary::missionInfo+0xC28) against %lo(D_0043FA88-0x50): compared by resolved address (the %hi
    by its carry-adjusted high half, the %lo by its low 16 bits)."""
    ma, mb = SYM_OPERAND.search(a), SYM_OPERAND.search(b)
    if not ma or not mb or ma.group(1) != mb.group(1):
        return False
    if a[:ma.start()].strip() != b[:mb.start()].strip() or a[ma.end():].strip() != b[mb.end():].strip():
        return False
    x, y = _resolve(ma.group(2), ma.group(3)), _resolve(mb.group(2), mb.group(3))
    if x is None or y is None:
        return False
    if ma.group(1) == "hi":
        return ((x + 0x8000) >> 16) & 0xFFFF == ((y + 0x8000) >> 16) & 0xFFFF
    return x & 0xFFFF == y & 0xFFFF


DATA_OPERAND = re.compile(r"%(hi|lo|gp_rel)\(([A-Za-z_$][\w$:]*)([+-]0x[0-9a-fA-F]+)?\)")


def _other_address(a, b):
    """Whether both sides name a data symbol, addends included, with a known address and the two addresses differ: a
    wrong global or a wrong field, not a different name for the same data. _same_address has accepted the halves that
    are equal before this is asked."""
    ma, mb = DATA_OPERAND.search(a), DATA_OPERAND.search(b)
    if not ma or not mb:
        return False
    x, y = _resolve(ma.group(2), ma.group(3)), _resolve(mb.group(2), mb.group(3))
    return x is not None and y is not None and x != y


FILE_STATIC = re.compile(r"^_\d+[A-Za-z_]\w*\$")   # a file static's mangled name, e.g. _7cfm_sav$Render_...


def _pairable_static(name):
    """A C++ data name whose retail address comes from the function's own %hi/%lo(D_XXXXXXXX) pairing: a mangled
    file static (_N<file>$name), or a plain-named one (a file-scope `static` such as pathsys's kPEEventColors,
    which GCC leaves unmangled) that has no address in config/us/symbol_addrs.txt."""
    if FILE_STATIC.match(name):
        return True
    return re.fullmatch(r"[A-Za-z_]\w*", name) is not None and not DATA_SYM.fullmatch(name) \
        and _symbol_address(name) is None


def _static_pairs(lr, rr):
    """{file static: retail address} from the rows where retail names the address as a splat placeholder
    (%hi/%lo(D_XXXXXXXX)) and the C++ names a file static in the same instruction. Only statics paired with
    exactly one address are kept. Every unit that includes a header with file statics (cfm_sav.h) gets its
    own copies, but symbol_addrs.txt can give a name only one address, so the static-initialiser copies are
    resolved from the function's own pairing instead."""
    seen = {}
    for (a, _), (b, _) in zip(lr, rr):
        ma, mb = SYM_OPERAND.search(a), SYM_OPERAND.search(b)
        if not ma or not mb or ma.group(1) != mb.group(1) or not _pairable_static(mb.group(2)):
            continue
        if a[:ma.start()].strip() != b[:mb.start()].strip() or a[ma.end():].strip() != b[mb.end():].strip():
            continue
        d = re.fullmatch(r"D_([0-9A-Fa-f]{8})", ma.group(2))
        if not d:
            continue
        addr = int(d.group(1), 16) + (int(ma.group(3), 16) if ma.group(3) else 0) \
            - (int(mb.group(3), 16) if mb.group(3) else 0)
        seen.setdefault(mb.group(2), set()).add(addr)
    return {k: next(iter(v)) for k, v in seen.items() if len(v) == 1}


def _same_static_copy(a, b, smap):
    """A file static's row: retail has the address as a placeholder (%hi/%lo(D_XXXXXXXX)), a raw `lui rd, 0xNN`,
    a raw `op rd, rs, 0xNNNN` or a raw `op rt, 0xNNNN(reg)`; the C++ has %hi/%lo(static). Accepted when the
    value equals the static's address as paired elsewhere in this function (_static_pairs)."""
    mb = SYM_OPERAND.search(b)
    if not mb or mb.group(2) not in smap:
        return False
    addr = smap[mb.group(2)] + (int(mb.group(3), 16) if mb.group(3) else 0)
    want = ((addr + 0x8000) >> 16) & 0xFFFF if mb.group(1) == "hi" else addr & 0xFFFF
    ma = SYM_OPERAND.search(a)
    if ma:
        if ma.group(1) != mb.group(1) or a[:ma.start()].strip() != b[:mb.start()].strip() \
                or a[ma.end():].strip() != b[mb.end():].strip():
            return False
        got = _resolve(ma.group(2), ma.group(3))
        if got is None:
            return False
        return (((got + 0x8000) >> 16) if mb.group(1) == "hi" else got) & 0xFFFF == want
    tail = b[mb.end():].strip()            # "(reg)" for a load/store, "" for lui/addiu
    raw = re.search(r"(-?0x[0-9a-fA-F]+)" + re.escape(tail) + r"$", a.strip())
    if not raw or a.strip()[:raw.start()].strip() != b[:mb.start()].strip():
        return False
    return int(raw.group(1), 16) & 0xFFFF == want


def _strip_syms(text):
    # $gp-relative operands: retail shows a raw offset, the C++ a section reference or %gp_rel(symbol).
    text = GP_SECTION.sub("gpsym(gp)", text)
    text = GP_SECTION_IMM.sub("gp, gpsym", text)
    text = GP_RAW_IMM.sub("gp, gpsym", text)
    text = re.sub(r"%(hi|lo|gp_rel)\([^)]*\)", r"%\1(sym)", text)
    return GP_RAW.sub("gpsym(gp)", text)


_linkonce_groups = None
CALL_OPERAND = re.compile(r"^\s*(jal|j)\s+([A-Za-z_$][\w$]*)\s*$")


def _linkonce_group(addr):
    """The set of addresses of identical linkonce copies (docs/proto_linkonce_matches.txt) holding addr."""
    global _linkonce_groups
    if _linkonce_groups is None:
        import os
        _linkonce_groups = {}
        path = os.path.join(os.path.dirname(os.path.dirname(os.path.abspath(__file__))), "docs",
                            "proto_linkonce_matches.txt")
        try:
            for line in open(path):
                m = re.search(r"\d+ places: ([0-9A-Fa-f ]+)", line)
                if not m:
                    continue
                group = frozenset(int(a, 16) for a in m.group(1).split())
                if len(group) > 1:
                    for a in group:
                        _linkonce_groups[a] = group
        except OSError:
            pass
    return _linkonce_groups.get(addr)


def _call_address(name):
    m = re.fullmatch(r"func_([0-9A-Fa-f]{8})(?:__\w*)?", name)
    return int(m.group(1), 16) if m else _symbol_address(name)


def _same_linkonce_call(a, b):
    """`jal X` against `jal Y` where X and Y are listed as identical linkonce copies of each other."""
    ma, mb = CALL_OPERAND.match(a), CALL_OPERAND.match(b)
    if not ma or not mb or ma.group(1) != mb.group(1) or ma.group(2) == mb.group(2):
        return False
    xa, ya = _call_address(ma.group(2)), _call_address(mb.group(2))
    if xa is None or ya is None:
        return False
    group = _linkonce_group(xa)
    return group is not None and ya in group


_claimed_copies = {}


def claim_copy(address, unit):
    """Notes that a unit's compiled code counts for a further copy in retail. Each address may count only once."""
    if address in _claimed_copies:
        raise SystemExit(f"copy 0x{address:08X} is claimed twice: by {_claimed_copies[address]} and {unit}")
    _claimed_copies[address] = unit


def fillers(right, symbols):
    """How many nops the compiled object has between a function's end and the next function: what an alignment line in the
    source gives. 0 unless it is less than 16 bytes. symbols: the compiled side's list in objdiff's JSON."""
    end = int(right.get("address") or 0) + int(right.get("size") or 0)
    starts = [int(s.get("address") or 0) for s in symbols if s.get("kind") == "SYMBOL_FUNCTION"]
    gap = min((a - end for a in starts if a >= end), default=0)
    return gap // 4 if gap < 16 and gap % 4 == 0 else 0


def compare(left, right, symbols=()):
    """left = retail symbol, right = compiled symbol (objdiff JSON). Returns (matched, percent, notes). symbols: the
    compiled side's symbols, so that more than one alignment nop counts where the compiled object has the same ones."""
    pct = left.get("match_percent") or 0.0
    if right is None:
        return False, pct, []
    lr, rr = rows(left), rows(right)
    data_renames = set()
    # symbols the C++ side addresses through a %hi somewhere in this function (for _same_raw_lo_mem)
    hi_syms = {m.group(1) for t, _ in rr for m in HI_SYM.finditer(t)}
    smap = _static_pairs(lr, rr)

    def same_but_data_name(i):
        if i >= len(lr) or i >= len(rr):
            return False
        a, b = lr[i][0], rr[i][0]
        if a != b and _same_address(a, b):
            data_renames.add((SYM_OPERAND.search(a).group(0), SYM_OPERAND.search(b).group(0)))
            return True
        if _same_raw_hi(a, b):
            raw, sym = (a, b) if HI_SYM.search(b) else (b, a)
            data_renames.add((RAW_IMM_END.search(raw.strip()).group(1), HI_SYM.search(sym).group(0)))
            return True
        if smap and _same_static_copy(a, b, smap):
            return True
        if _same_raw_lo_mem(a, b, hi_syms):
            data_renames.add((RAW_MEM_END.search(a.strip()).group(1), LO_MEM_SYM.search(b.strip()).group(0)))
            return True
        if _same_raw_lo(a, b):
            raw, sym = (a, b) if LO_SYM.search(b) else (b, a)
            data_renames.add((RAW_IMM_END.search(raw.strip()).group(1), LO_SYM.search(sym).group(0)))
            return True
        # the same vtable name on both sides: retail's _vt$ is a symbol of the asm data, the C++'s its own
        # (weak) vtable, so objdiff flags the row although the linked code is identical
        if a == b and VT_REF.search(a):
            return True
        # the same call on both sides, flagged only because the C++ object has its own copy of the callee
        if a == b and SAME_CALL.match(a):
            return True
        if _same_linkonce_call(a, b):
            data_renames.add((CALL_OPERAND.match(a).group(2), CALL_OPERAND.match(b).group(2)))
            return True
        if _other_address(a, b):
            return False
        # retail names an object the C++ defines itself (or points inside a sized named object, splat's
        # name+0xNN) while the C++ refers to a section of its own object: a data rename like D_
        own_data = bool(OWN_SECTION_REF.search(b)) and bool(RETAIL_NAMED_DATA.search(a))
        if a == b or not (DATA_SYM.search(a) or GP_RAW.search(a) or GP_RAW_IMM.search(a) or own_data) \
                or _strip_syms(a) != _strip_syms(b):
            return False
        if own_data and not DATA_SYM.search(a):
            data_renames.add((RETAIL_NAMED_DATA.search(a).group(0), OWN_SECTION_REF.search(b).group(0) + "]"))
        elif DATA_SYM.search(a):
            m = re.search(r"%(?:hi|lo|gp_rel)\(([^)]*)\)", b)
            data_renames.add((DATA_SYM.search(a).group(0), m.group(1) if m else "?"))
        elif GP_RAW.search(a):
            m = GP_SECTION.search(b)
            data_renames.add((GP_RAW.search(a).group(0), m.group(0) if m else "?"))
        else:
            m = GP_SECTION_IMM.search(b)
            data_renames.add((GP_RAW_IMM.search(a).group(0), m.group(0) if m else "?"))
        return True

    def is_padding(i):
        # One nop at most: what 8-byte alignment can need after a compiled function. More would be another
        # alignment (hand-written asm padded to 16), which a real link wouldn't reproduce (audit of 2026-12-24), unless the
        # compiled object has exactly as many there.
        nops = len([j for j in range(i, len(lr)) if lr[j][0].strip()])
        return (nops <= 1 or nops == fillers(right, symbols)) and \
            all(lr[j][0].strip() in ("nop", "") and (j >= len(rr) or not rr[j][0].strip()) for j in range(i, len(lr)))

    first_diff = next((i for i in range(max(len(lr), len(rr)))
                       if ((i < len(lr) and lr[i][1]) or (i < len(rr) and rr[i][1])) and not same_but_data_name(i)),
                      None)
    padded = pct < 100.0 and first_diff is not None and len(rr) <= len(lr) and is_padding(first_diff)
    # objdiff sometimes reports 0% without marking any row (seen for inline copies emitted with #pragma
    # implementation): then compare the rows themselves, allowing the trailing alignment nop.
    if first_diff is None and len(rr) < len(lr) and is_padding(len(rr)):
        padded = True
    matched = pct >= 100.0 or padded or (first_diff is None and len(lr) == len(rr))
    notes = []
    if padded:
        notes.append("only the trailing alignment nop differs")
    if matched and data_renames:
        notes.append("static data not linked yet: " + ", ".join(f"{t} = {c}" for t, c in sorted(data_renames)))
    return matched, pct, notes


def buildable(units):
    """The units of objdiff.json without the units whose compiler configure.py didn't find."""
    built = [u for u in units if not u["metadata"].get("not_built")]
    if len(built) < len(units):
        print(f"not checked: {len(units) - len(built)} units, which can't be built here (see tools/cc/README.md)")
    return built
