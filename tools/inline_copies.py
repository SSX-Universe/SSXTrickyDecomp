#!/usr/bin/env python3
"""Copies the compiler wrote: further copies of inline functions, and whether a compiled one is the same as retail's.

GCC 2.95 writes a function that a header defines inline into every object file that needs it out of line (a virtual
function, above all), after the file's own code. Retail keeps every copy, but a name can have only one address in
config/us/symbol_addrs.txt, so the other copies are func_XXXXXXXX. The C++ holds them once, in the header. (The linker
sends every call to the first copy, the one that has the name.) A copy counts only if
  1. the object of the unit that holds retail's copy has it too, as a weak symbol whose name has an address elsewhere in
     retail. A function is never compared with another unit's code. The declaration must be inline because retail has
     copies in several files, never to get a copy: that's for the reviewer to check;
  2. every instruction is equal, every relocated operand gives retail's address, and strings and constants have retail's
     bytes;
  3. it has one partner only, in retail's order, with the unit's named functions and type info as fixed points, and the
     order leaves only one choice: a pair that another longest pairing would lack or change isn't counted. Bodies of up to
     TINY instructions, which many functions share, never count on their own: they must stand in an unbroken run of
     neighbours, on both sides, with a longer copy or a named function. match_rules.claim_copy stops the report if an
     address is ever counted twice;
  4. the unit's borders are proved: doc/evidence/inline_copy_units.tsv lists such units with their range and the evidence.
     An unproved start is enough if the end is proved and the unit before has no copies, no type info and no static
     initialiser in retail, and its object writes no copies either: then the copies are this file's wherever it starts;
  5. the unit's object writes neither more nor fewer copies than retail has in the unit. With one too many or too few, none
     of the unit's copies count, because then a declaration or a border is wrong. Whatever retail has behind the unit's
     static initialiser, or without one behind its last ordinary function, is such a copy, however small.
     A body written by hand for such a copy counts as missing.
Type-info functions have their own rule (tools/type_info.py), which claims them first.

    python3 tools/inline_copies.py             the copies of each unit of the list, and what keeps a unit from counting
    python3 tools/inline_copies.py --all       the same for every unit: what would pair (nothing of this counts)
    python3 tools/inline_copies.py --selftest  plant wrong pairings and check that every one is rejected
"""
import json, os, re, struct, sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import type_info
from type_info import FILE_DELTA, Object, R_MIPS_26, R_MIPS_HI16, R_MIPS_LO16, Retail, placeholder, s16

ROOT = type_info.ROOT
UNITS = os.path.join(ROOT, "doc", "evidence", "inline_copy_units.tsv")
TINY = 4                                   # instructions, the return and its delay slot included
WIDTH = {0x20: 1, 0x24: 1, 0x21: 2, 0x25: 2, 0x23: 4, 0x27: 4, 0x31: 4, 0x37: 8, 0x1E: 16, 0x36: 16}      # loads


class Copy:
    """A compiled function: its symbol, place and size."""

    def __init__(self, name, value, size, sec, weak):
        self.name, self.value, self.size, self.sec, self.weak = name, value, size, sec, weak


def compiled(obj):
    """The functions of an object in the order of its code."""
    out = []
    for s in obj.sh:
        if s[1] != 2:
            continue
        for off in range(s[4], s[4] + s[5], 16):
            n, value, size, info, _, sec = struct.unpack_from("<IIIBBH", obj.data, off)
            if info & 15 == 2 and size and 0 < sec < len(obj.sh):
                out.append(Copy(obj._str(obj.sh[s[6]], n), value, size, sec, info >> 4 == 2))
    return sorted(out, key=lambda c: (c.sec, c.value))


def symbol_address(retail, name):
    a = retail.syms.get(name)
    if a is None:
        m = re.fullmatch(r"(?:func|D|lit|jtbl)_([0-9A-Fa-f]{8})(?:__\w*)?", name)
        a = int(m.group(1), 16) if m else None
    return a


def own_symbol(retail, obj, sec, off, kind):
    """Retail's address of a place in one of our object's sections, from the global that the unit defines there: the assembler
    writes a reference to a function or variable of the same file as section plus offset, without its name. kind: 1 = data,
    2 = function (only its first instruction). None if no such global has an address."""
    for s in obj.sh:
        if s[1] != 2:
            continue
        for at in range(s[4], s[4] + s[5], 16):
            n, value, size, info, _, shndx = struct.unpack_from("<IIIBBH", obj.data, at)
            if shndx == sec and info >> 4 == 1 and info & 15 == kind and (off == value if kind == 2 else value <= off < value + size):
                known = symbol_address(retail, obj._str(obj.sh[s[6]], n))
                if known is not None:
                    return known + off - value
    return None


def problems(retail, addr, size, obj, copy):
    """Why the compiled function isn't retail's one at addr (size bytes): [] when it's proved to be the same."""
    own, start = copy.size, copy.value
    if own > size or size - own > 4 or any(retail.word(addr + o) for o in range(own, size, 4)):
        return [f"{own} bytes against retail's {size}"]
    out, his = [], {}
    raw = lambda a, n: retail.data[a - FILE_DELTA:a - FILE_DELTA + n] if 0 <= a - FILE_DELTA < len(retail.data) else None
    for o in range(0, own, 4):
        a, b = retail.word(addr + o), obj.word(copy.sec, start + o)
        kind, target = obj.relocs.get((copy.sec, start + o), (None, None))
        if kind is None:
            if a != b:
                out.append(f"+0x{o:X}: instruction 0x{a:08X}, ours 0x{b:08X}")
        elif a >> 26 != b >> 26 or (kind != R_MIPS_26 and a >> 16 != b >> 16):
            out.append(f"+0x{o:X}: instruction 0x{a:08X}, ours 0x{b:08X}")
        elif kind == R_MIPS_26:
            dest, addend = (a & 0x3FFFFFF) << 2, (b & 0x3FFFFFF) << 2
            if target[3] == 3:                                                               # a jump inside a section
                if target[4] == copy.sec and own_symbol(retail, obj, target[4], target[1] + addend, 2) == dest:
                    continue
                if target[4] != copy.sec or not start <= target[1] + addend < start + own or \
                        addr + target[1] + addend - start != dest:
                    out.append(f"+0x{o:X}: jumps to 0x{dest:08X}")
            elif addend:
                out.append(f"+0x{o:X}: a call with an offset")
            elif symbol_address(retail, target[0]) != dest:
                out.append(f"+0x{o:X}: calls 0x{dest:08X}, ours {target[0]}")
        elif kind == R_MIPS_HI16:
            his[b >> 16 & 31] = (a & 0xFFFF, b & 0xFFFF, target)
        elif kind == R_MIPS_LO16 and b >> 21 & 31 in his and his[b >> 21 & 31][2] == target:
            ra, rb, _ = his[b >> 21 & 31]
            value, addend = (ra << 16) + s16(a & 0xFFFF), (rb << 16) + s16(b & 0xFFFF)
            known = symbol_address(retail, target[0]) if target[3] != 3 else None
            own_address = own_symbol(retail, obj, target[4], target[1] + addend, 1) if target[3] == 3 else None
            if own_address is not None:
                if own_address != value:
                    out.append(f"+0x{o:X}: operand 0x{value:08X}, ours 0x{own_address:08X}")
            elif known is not None:
                if known + addend != value:
                    out.append(f"+0x{o:X}: operand 0x{value:08X}, ours {target[0]}+0x{addend:X}")
            elif 0 < target[4] < len(obj.sh) and obj.sh[target[4]][1] == 1:                  # our own data, by value
                off, width = target[1] + addend, WIDTH.get(b >> 26)
                if any((target[4], off + i) in obj.relocs for i in range(width or 4)):
                    out.append(f"+0x{o:X}: a pointer in our data can't be checked")
                    continue
                if width:
                    ours = obj.data[obj.sh[target[4]][4] + off:][:width]
                else:
                    ours = obj.string(target[4], off).encode("latin1") + b"\0" if b >> 26 == 9 else b""
                if len(ours) < 2 or raw(value, len(ours)) != ours:
                    out.append(f"+0x{o:X}: the data at 0x{value:08X} differs, or isn't a string or a constant")
            else:
                out.append(f"+0x{o:X}: operand {target[0]} has no address")
        else:
            out.append(f"+0x{o:X}: relocation {kind} can't be checked")
    return out


def only_pairing(left, right, allowed):
    """{i: j} of the pairs that every longest order-preserving pairing of left with right has (allowed[i]: the j that fit)."""
    m, n = len(left), len(right)
    pre, suf = ([[0] * (n + 1) for _ in range(m + 1)] for _ in range(2))
    for i in range(m):
        for j in range(n):
            pre[i + 1][j + 1] = max(pre[i][j + 1], pre[i + 1][j], pre[i][j] + 1 if j in allowed[i] else 0)
    for i in reversed(range(m)):
        for j in reversed(range(n)):
            suf[i][j] = max(suf[i + 1][j], suf[i][j + 1], suf[i + 1][j + 1] + 1 if j in allowed[i] else 0)
    best, out = suf[0][0], {}
    for i in range(m):
        fit = [j for j in allowed[i] if pre[i][j] + 1 + suf[i + 1][j + 1] == best]
        if len(fit) == 1 and max(pre[i][j] + suf[i + 1][j] for j in range(n + 1)) < best:
            out[i] = fit[0]
    return out


def pairs(retail, left, obj):
    """{retail's func_ name: our copy's name} for one unit. left: {retail name: size} of the unit's functions."""
    ours = compiled(obj)
    names = {c.name for c in ours}
    theirs = sorted((symbol_address(retail, n), n, size) for n, size in left.items() if symbol_address(retail, n) is not None)
    allowed, copied = [], set()
    for addr, name, size in theirs:
        fit = set()
        for j, c in enumerate(ours):
            if name in names:
                if c.name == name:
                    fit.add(j)
            elif addr in retail.functions:                                                   # type info: a fixed point too
                if c.name == "__tf" + retail.functions[addr] and c.name not in left:
                    fit.add(j)
            elif placeholder(name) is not None and c.weak and c.name not in left and \
                    symbol_address(retail, c.name) not in (None, addr) and placeholder(c.name) != addr:
                if not problems(retail, addr, size, obj, c):
                    fit.add(j)
                    copied.add(len(allowed))
        allowed.append(fit)
    found = only_pairing(theirs, ours, allowed)
    # A tiny body needs an unbroken run of neighbours that reaches something longer or named.
    solid = {i for i, j in found.items() if i not in copied or ours[j].size > 4 * TINY}
    for step in (1, -1):
        for i in sorted(found, reverse=step < 0):
            if i - step in solid and found[i - step] == found[i] - step:
                solid.add(i)
    return {theirs[i][1]: ours[j].name for i, j in found.items() if i in copied and i in solid}


_inlines = None


def inlines(retail):
    """[(object, function)]: one compiled copy of every inline function that some unit of ours writes."""
    global _inlines
    if _inlines is None:
        seen = {}
        for _, _, obj in units():
            for c in compiled(obj):
                if c.weak and not c.name.startswith("__tf") and symbol_address(retail, c.name) is not None:
                    seen.setdefault(c.name, (obj, c))
        _inlines = list(seen.values())
    return _inlines


def tail(retail, left, obj):
    """Where the part of the unit begins that GCC writes behind the ordinary functions: the address of the static initialiser,
    or without one that of the last ordinary function we know: ours isn't weak, and nothing weak or type info is before it."""
    places = sorted((symbol_address(retail, n), n) for n in left if symbol_address(retail, n) is not None)
    start = max((a for a, n in places if n.startswith("_GLOBAL_$")), default=None)
    if start is not None:
        return start
    weak = {c.name: c.weak for c in compiled(obj)}
    for addr, name in places:
        if weak.get(name) or addr in retail.functions:
            break
        if name in weak:
            start = addr
    return 1 << 32 if start is None else start


def imbalance(retail, left, obj, found):
    """(our copies that retail doesn't have in the unit, retail's copies that ours doesn't write)."""
    own = [c for c in compiled(obj) if c.weak and c.name not in left]
    names = {c.name for c in compiled(obj)}
    classes = {"__tf" + retail.functions[symbol_address(retail, n)] for n in left if symbol_address(retail, n) in retail.functions}
    surplus = [c.name for c in own if (c.name not in classes if c.name.startswith("__tf") else c.name not in found.values())]
    # The copies stand between two functions that ours has by name, or up to the unit's end.
    fixed = sorted(symbol_address(retail, n) for n in left if n in names)
    places = sorted(symbol_address(retail, n) for n in found)
    first = max((a for a in fixed if a < places[0]), default=places[0])
    last = min((a for a in fixed if a > places[-1]), default=1 << 32)
    behind = tail(retail, left, obj)
    # In our object the bodies of the source stand in front of the static initialiser, as the ordinary functions do.
    value = {c.name: c.value for c in compiled(obj)}
    weak = {c.name for c in compiled(obj) if c.weak}
    written = max((v for n, v in value.items() if n.startswith("_GLOBAL_$")), default=0)
    missing = []
    for name, size in left.items():
        addr = symbol_address(retail, name)
        if addr is None or name in found:
            continue
        if name in names:
            # A body written by hand under the address, where retail has a copy, isn't the compiler's copy.
            if name not in weak and (addr > behind and value[name] < written or (places[0] < addr < places[-1] or addr > behind)
                                     and re.fullmatch(r"func_[0-9A-F]{8}(__F\w*)?", name)):
                missing.append(name)
            continue
        if addr in retail.functions:
            if "__tf" + retail.functions[addr] not in names:
                missing.append(name)
        elif placeholder(name) is None:
            continue
        elif first < addr < last or addr > behind:                   # nothing else lies among the copies, or in the tail
            missing.append(name)
        elif size > 4 * TINY + 4 and any(not problems(retail, addr, size, o, c) for o, c in inlines(retail)):
            missing.append(name)
    return surplus, missing


def proved_units():
    """{unit: (start, end)} of the units whose borders doc/evidence/inline_copy_units.tsv proves."""
    out = {}
    if os.path.exists(UNITS):
        for line in open(UNITS, encoding="utf-8"):
            if line.strip() and not line.startswith("#"):
                unit, start, end, evidence = line.rstrip("\n").split("\t")
                if not evidence.strip():
                    raise SystemExit(f"{UNITS}: {unit} has no evidence")
                out[unit] = (int(start, 16), int(end, 16))
    return out


def counted(retail, unit, left, obj, borders):
    """({retail's name: our copy's name} that count, why the unit's copies don't count: [] if they do)."""
    found = pairs(retail, left, obj)
    if not found:
        return {}, []
    if unit not in borders:
        return {}, ["the unit's borders aren't proved"]
    places = [(symbol_address(retail, n), size) for n, size in left.items() if symbol_address(retail, n) is not None]
    start, end = min(a for a, _ in places), max(a + size for a, size in places)
    if (start, end) != borders[unit]:
        return {}, [f"the unit is 0x{start:08X}-0x{end:08X} now, and the evidence is for another range"]
    surplus, missing = imbalance(retail, left, obj, found)
    why = [f"ours writes {n}, retail doesn't" for n in surplus] + [f"retail has {n}, ours doesn't write it" for n in missing]
    return ({}, why) if why else (found, [])


def check_unit(retail, data, unit):
    """The copies that count in one unit, from objdiff's JSON of it and its entry in objdiff.json."""
    borders = proved_units()
    if unit["name"] not in borders:
        return {}
    left = {s["name"]: int(s.get("size") or 0) for s in data.get("left", {}).get("symbols", [])
            if s.get("kind") == "SYMBOL_FUNCTION" and s.get("name") and not s["name"].endswith(".NON_MATCHING")}
    return counted(retail, unit["name"], left, Object(os.path.join(ROOT, unit["base_path"])), borders)[0]


def units():
    for u in json.load(open(os.path.join(ROOT, "objdiff.json")))["units"]:
        base = os.path.join(ROOT, u.get("base_path", ""))
        if "base_path" in u and os.path.exists(base) and not u["name"].startswith("data/"):
            target = Object(os.path.join(ROOT, u["target_path"]))
            yield u["name"], {c.name: c.size for c in compiled(target)}, Object(base)


def selftest_unit(retail, unit, left, obj, all_units, borders):
    """Plants wrong pairings in one unit of the list; none of the changed copies may be counted.
    -> (the lines to print, {what was planted: how often}, how many were counted, how many copies count, [copies])"""
    import copy
    planted, wrong, real, everything, lines = {}, 0, 0, [], []

    def expect(what, unit, names, left, obj, limits=borders, alone=False):
        """None of names may be counted. alone: ask only for the pairing, without the rules about the whole unit."""
        nonlocal wrong
        planted[what] = planted.get(what, 0) + 1
        got = pairs(retail, left, obj) if alone else counted(retail, unit, left, obj, limits)[0]
        if set(got) & set(names):
            wrong += 1
            lines.append(f"NOT REJECTED: {unit} {', '.join(sorted(set(got) & set(names))[:3])} ({what})")

    def altered(obj, copy_, **change):
        """obj with one symbol's size, binding, name or place changed, or with one word changed."""
        new = copy.copy(obj)
        d = bytearray(obj.data)
        for s in obj.sh:
            if s[1] != 2:
                continue
            for off in range(s[4], s[4] + s[5], 16):
                n, value, size, info, _, sec = struct.unpack_from("<IIIBBH", d, off)
                if (value, sec) == (copy_.value, copy_.sec) and info & 15 == 2 and size:
                    if "size" in change:
                        struct.pack_into("<I", d, off + 8, change["size"])
                    if "strong" in change:
                        d[off + 12] = 0x12
                    if "name" in change:                             # behind the file: names are found by their offset
                        struct.pack_into("<I", d, off, len(d) - obj.sh[s[6]][4])
                        struct.pack_into("<I", d, off + 4, change["value"])
                        d += change["name"].encode() + b"\0"
        if "word" in change:
            d[obj.sh[copy_.sec][4] + copy_.value + change["word"]] ^= 4
        if "jump" in change:                                         # (offset in the copy, place in the section)
            at, to = change["jump"]
            struct.pack_into("<I", d, obj.sh[copy_.sec][4] + copy_.value + at, 0x08000000 | to >> 2)
        new.data = bytes(d)
        return new

    def our_globals(obj, sec, kind):
        """The variables (kind 1) or functions (2) that the object defines for everyone in one of its sections."""
        out = []
        for s in obj.sh:
            if s[1] == 2:
                for off in range(s[4], s[4] + s[5], 16):
                    n, value, size, info, _, shndx = struct.unpack_from("<IIIBBH", obj.data, off)
                    if shndx == sec and info == 0x10 | kind and size:
                        out.append(Copy(obj._str(obj.sh[s[6]], n), value, size, off, False))
        return out

    def renamed(obj, symbol, name):
        """obj with another name for one of its globals (symbol.sec is the place of its entry)."""
        new = copy.copy(obj)
        d = bytearray(obj.data)
        table = next(s for s in obj.sh if s[1] == 2)
        struct.pack_into("<I", d, symbol.sec, len(d) - obj.sh[table[6]][4])
        new.data = bytes(d + name.encode() + b"\0")
        return new

    found = pairs(retail, left, obj)
    if not found:
        return lines, planted, wrong, real, everything
    # A unit that lacks a copy is tested as if retail didn't have that copy either; the rule itself counts nothing there.
    _, missing = imbalance(retail, left, obj, found)
    real += len(counted(retail, unit, left, obj, borders)[0])
    left = {n: size for n, size in left.items() if n not in missing}
    if counted(retail, unit, left, obj, borders)[0] != found:
        lines.append(f"{unit}: not tested, because its copies don't fit retail's")
        return lines, planted, wrong, real, everything
    by_name = {c.name: c for c in compiled(obj)}
    everything += [(unit, name) for name in found]
    order = sorted((n for n in left if symbol_address(retail, n) is not None), key=lambda n: symbol_address(retail, n))
    for name, own in found.items():
        c = by_name[own]
        plain = next((o for o in range(0, c.size, 4) if (c.sec, c.value + o) not in obj.relocs), None)
        if plain is not None:
            expect("one instruction", unit, [name], left, altered(obj, c, word=plain), alone=True)
        expect("not an inline copy", unit, [name], left, altered(obj, c, strong=True), alone=True)
        expect("a missing copy", unit, found, left, altered(obj, c, size=0))
        if any(n.startswith("_GLOBAL_$") for n in by_name):
            expect("a body written by hand", unit, found, left, altered(obj, c, strong=True, name=name, value=0))
        expect("a surplus copy", unit, found, {n: z for n, z in left.items() if n != name}, obj)
        for (sec, at), (kind, target) in obj.relocs.items():
            if sec == c.sec and c.value <= at < c.value + c.size and kind in (R_MIPS_26, R_MIPS_LO16) and target[3] != 3:
                other = copy.copy(obj)
                other.relocs = {k: (v[0], ("nothing",) + v[1][1:]) if v[1] == target and k[0] == sec and
                                c.value <= k[1] < c.value + c.size else v for k, v in obj.relocs.items()}
                expect("another operand", unit, [name], left, other, alone=True)
                break
        # References to what the copy's own file defines: section plus offset, without a name.
        for (sec, at), (kind, target) in obj.relocs.items():
            if sec != c.sec or not c.value <= at < c.value + c.size or target[3] != 3:
                continue
            place = obj.word(sec, at)
            if kind == R_MIPS_LO16 and own_symbol(retail, obj, target[4], target[1] + s16(place & 0xFFFF), 1) is not None:
                expect("another place in our own data", unit, [name], left, altered(obj, c, word=at - c.value), alone=True)
                for variable in our_globals(obj, target[4], 1):
                    there = variable.value <= target[1] + s16(place & 0xFFFF) < variable.value + variable.size
                    if there:
                        stranger = next(n for n, a in sorted(retail.syms.items()) if n.startswith("g") and
                                        a > 0x330000 and a != symbol_address(retail, variable.name))
                        expect("another variable of our own", unit, [name], left, renamed(obj, variable, stranger), alone=True)
            elif kind == R_MIPS_26 and own_symbol(retail, obj, target[4], target[1] + ((place & 0x3FFFFFF) << 2), 2) is not None:
                for function in our_globals(obj, target[4], 2):
                    if function.value != target[1] + ((place & 0x3FFFFFF) << 2):
                        expect("a jump to another function of our own", unit, [name], left,
                               altered(obj, c, jump=(at - c.value, function.value - target[1])), alone=True)
        if c.size <= 4 * TINY:
            expect("a tiny body alone", unit, [name], {name: left[name]}, obj, alone=True)
            i = order.index(name)
            near = {n: left[n] for n in order[max(0, i - 1):i + 2]}
            if all(left[n] <= 4 * TINY and n in found for n in near):
                expect("tiny bodies among themselves", unit, [name], near, obj, alone=True)
    start, end = borders[unit]
    expect("another range than the evidence's", unit, found, left, obj, {unit: (start, end + 8)})
    expect("a unit without evidence", unit, found, left, obj, {})
    for other, other_left, _ in all_units[::40]:
        if other != unit:
            expect("copies in another unit", other, found, other_left, obj, alone=True)
    return lines, planted, wrong, real, everything


def selftest(retail):
    """selftest_unit for every unit of the list, and what concerns all of them together"""
    import match_rules
    import processes
    planted, wrong, real, everything = {}, 0, 0, []
    all_units, borders = list(units()), proved_units()
    for lines, tried, missed, count, names in processes.results(
            lambda u: selftest_unit(retail, *u, all_units, borders), [u for u in all_units if u[0] in borders]):
        print("".join(line + "\n" for line in lines), end="")
        for what, n in tried.items():
            planted[what] = planted.get(what, 0) + n
        wrong, real, everything = wrong + missed, real + count, everything + names
    if len({name for _, name in everything}) != len(everything):
        wrong += 1
        print("NOT REJECTED: two units count one address")
    if everything:
        match_rules.claim_copy(placeholder(everything[0][1]), everything[0][0])
        try:
            match_rules.claim_copy(placeholder(everything[0][1]), "another unit")
            wrong += 1
            print("NOT REJECTED: a second claim of one address")
        except SystemExit:
            planted["second claim"] = 1
    print(f"{len(everything)} copies tested, {real} of them count; {sum(planted.values())} wrong pairings planted "
          f"({', '.join(f'{k}: {v}' for k, v in planted.items())}), {wrong} not rejected")
    return 1 if wrong or not everything else 0


def main():
    retail = Retail()
    if "--selftest" in sys.argv:
        sys.exit(selftest(retail))
    total, borders = 0, proved_units()
    for unit, left, obj in units():
        if "--all" in sys.argv:
            found = pairs(retail, left, obj)
            if found:
                surplus, missing = imbalance(retail, left, obj, found)
                print(f"{unit}: {len(found)} would pair; ours has too many: {surplus}; too few: {missing}")
        elif unit in borders:
            found, why = counted(retail, unit, left, obj, borders)
            print(f"{unit}: {len(found)} copies count", *why, sep="\n    ")
            for name, own in found.items():
                print(f"    {name} = {own}")
            total += len(found)
    if "--all" not in sys.argv:
        print(f"{total} copies count")


if __name__ == "__main__":
    main()
