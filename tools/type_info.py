#!/usr/bin/env python3
"""Type-info functions (__tf<class>): which class each retail one builds, and whether a compiled one is the same.

The compiler writes a type-info function for every class with virtual functions and, for a class without a key
function, one copy in every object file that needs it. Retail keeps those copies, but a name can have only one address
in config/us/symbol_addrs.txt, so the other copies are func_XXXXXXXX. pair_copies() finds the compiled function that
belongs to such a copy.

Nothing here is a list written by hand: the class comes from retail's bytes, from the class string that the function
passes to __rtti_user, __rtti_si or __rtti_class. problems() then proves that a compiled function is the same as a
retail one: every instruction is equal, and every relocated operand means the same thing on both sides (the same class
string, the type_info object of the same class, the type-info function of the same class, and the same table of bases
with their offsets, access and virtual flags). objdiff counts such operands as mere data names.

    python3 tools/type_info.py                 list retail's type-info functions: address, class, calls
    python3 tools/type_info.py --copies        the retail copies that a unit of ours emits, and those that it proves
    python3 tools/type_info.py --selftest      plant wrong pairings and check that every one is rejected
"""
import json, os, re, struct, sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
ELF = os.path.join(ROOT, "disc", "SLUS_203.26")
SYMS = os.path.join(ROOT, "config", "us", "symbol_addrs.txt")
FILE_DELTA = 0x00100000 - 0x1000          # VRAM = file offset + this, in the main segment
TEXT_START, TEXT_END = 0x00100000, 0x00310000
HELPERS = ("__rtti_user", "__rtti_si", "__rtti_class")
R_MIPS_32, R_MIPS_26, R_MIPS_HI16, R_MIPS_LO16 = 2, 4, 5, 6


def symbol_addresses():
    out = {}
    for line in open(SYMS, encoding="utf-8"):
        m = re.match(r"\s*(\S+)\s*=\s*0x([0-9A-Fa-f]+)\s*;", line)
        if m:
            out.setdefault(m.group(1), int(m.group(2), 16))
    return out


def s16(x):
    return x - 0x10000 if x & 0x8000 else x


class Retail:
    """The type-info functions of the retail executable."""

    def __init__(self, data=None):
        self.data = data if data is not None else open(ELF, "rb").read()
        self.syms = symbol_addresses()
        self.helpers = {self.syms[h]: h for h in HELPERS if h in self.syms}
        self.functions = {}      # start address -> class string of the type info it builds
        self.calls = {}          # start address -> [(helper, class string, type_info object)]
        self.objects = {}        # address of a type_info object -> class string
        self._scan()

    def address(self, name):
        """The address of a function, by its placeholder name or from symbol_addrs.txt."""
        a = placeholder(name)
        return a if a is not None else self.syms.get(name)

    def word(self, addr):
        return struct.unpack_from("<I", self.data, addr - FILE_DELTA)[0]

    def string(self, addr):
        off = addr - FILE_DELTA
        if not 0 <= off < len(self.data):
            return None
        s = self.data[off:self.data.find(b"\0", off, off + 256)]
        return s.decode("ascii") if s and all(32 < c < 127 for c in s) else None

    def _scan(self):
        for pc in range(TEXT_START, TEXT_END, 4):
            w = self.word(pc)
            if w >> 26 != 3 or (w & 0x3FFFFFF) << 2 not in self.helpers:
                continue
            start = pc
            while not (self.word(start) >> 16 == 0x27BD and self.word(start) & 0x8000):      # addiu sp, sp, -N
                start -= 4
            regs = {0: 0}
            for a in list(range(start, pc, 4)) + [pc + 4]:
                x = self.word(a)
                op, rs, rt, imm = x >> 26, x >> 21 & 31, x >> 16 & 31, x & 0xFFFF
                if op == 0x0F:
                    regs[rt] = imm << 16
                elif op == 0x09 and rs in regs:
                    regs[rt] = (regs[rs] + s16(imm)) & 0xFFFFFFFF
                elif op == 0 and x & 0x7FF == 0x2D and rt == 0 and rs in regs:               # daddu rd, rs, zero
                    regs[x >> 11 & 31] = regs[rs]
            name, obj = self.string(regs.get(5, 0)), regs.get(4)
            if name is None or obj is None:
                continue
            self.calls.setdefault(start, []).append((self.helpers[(w & 0x3FFFFFF) << 2], name, obj))
            self.objects[obj] = name
        # A base's function can be inlined into the derived class's, so the last call names the function's own class.
        self.functions = {a: c[-1][1] for a, c in self.calls.items()}


class Object:
    """A compiled object: its sections, symbols and relocations."""

    def __init__(self, path):
        d = self.data = open(path, "rb").read()
        shoff, = struct.unpack_from("<I", d, 0x20)
        entsize, num, strndx = struct.unpack_from("<HHH", d, 0x2E)
        self.sh = [struct.unpack_from("<IIIIIIIIII", d, shoff + i * entsize) for i in range(num)]
        self.names = [self._str(self.sh[strndx], s[0]) for s in self.sh]
        self.symbols, self.relocs = [], {}
        for s in self.sh:
            if s[1] == 2:
                for off in range(s[4], s[4] + s[5], 16):
                    n, value, size, info, _, shndx = struct.unpack_from("<IIIBBH", d, off)
                    name = self.names[shndx] if info & 15 == 3 and shndx < num else self._str(self.sh[s[6]], n)
                    self.symbols.append((name, value, size, info & 15, shndx))
        for s in self.sh:
            if s[1] == 9:                                                                    # SHT_REL
                for off in range(s[4], s[4] + s[5], 8):
                    where, info = struct.unpack_from("<II", d, off)
                    self.relocs[(s[7], where)] = (info & 0xFF, self.symbols[info >> 8])

    def _str(self, sec, off):
        start = sec[4] + off
        return self.data[start:self.data.index(b"\0", start)].decode("latin1")

    def word(self, shndx, off):
        return struct.unpack_from("<I", self.data, self.sh[shndx][4] + off)[0]

    def string(self, shndx, off):
        start = self.sh[shndx][4] + off
        return self.data[start:self.data.index(b"\0", start)].decode("latin1")

    def function(self, name):
        return next((s for s in self.symbols if s[0] == name and s[3] != 3 and 0 < s[4] < len(self.sh)), None)


def problems(retail, addr, size, obj, name):
    """Why the compiled function isn't retail's one at addr (size bytes): [] when it's proved to be the same."""
    sym = obj.function(name)
    if sym is None:
        return [f"{name} isn't in the object"]
    _, start, own, _, sec = sym
    want = "__tf" + retail.functions.get(addr, "?")
    if name != want:
        return [f"retail's builds {want[4:]}, ours is {name}"]
    if own == 0 or own > size or any(retail.word(addr + o) for o in range(own, size, 4)) or size - own > 4:
        return [f"{own} bytes against retail's {size}"]
    out, his, count = [], {}, None

    def operand(target, addend, value):
        tname, tvalue, _, kind, tsec = target
        if tname.startswith("__ti") and kind != 3:
            if addend or retail.objects.get(value) != tname[4:]:
                out.append(f"type_info object 0x{value:08X} is {retail.objects.get(value)}'s, ours is {tname[4:]}'s")
        elif 0 < tsec < len(obj.sh):
            off = tvalue + addend
            if (tsec, off) in obj.relocs:
                tables.append((tsec, off, value))
            elif obj.string(tsec, off) != retail.string(value):
                out.append(f"class string {retail.string(value)!r}, ours {obj.string(tsec, off)!r}")
        else:
            out.append(f"operand {tname} can't be checked")

    tables = []
    for o in range(0, own, 4):
        a, b = retail.word(addr + o), obj.word(sec, start + o)
        kind, target = obj.relocs.get((sec, start + o), (None, None))
        if kind is None:
            if a != b:
                out.append(f"+0x{o:X}: instruction 0x{a:08X}, ours 0x{b:08X}")
            elif a >> 16 == 0x2407:                                                          # addiu a3, zero, n
                count = a & 0xFFFF
        elif a >> 26 != b >> 26 or (kind != R_MIPS_26 and a >> 16 != b >> 16):
            out.append(f"+0x{o:X}: instruction 0x{a:08X}, ours 0x{b:08X}")
        elif kind == R_MIPS_26:
            callee, dest = target[0], (a & 0x3FFFFFF) << 2
            same = retail.functions.get(dest) == callee[4:] if callee.startswith("__tf") else retail.syms.get(callee) == dest
            if not same:
                out.append(f"+0x{o:X}: calls {retail.functions.get(dest) or hex(dest)}, ours {callee}")
        elif kind == R_MIPS_HI16:
            his[b >> 16 & 31] = (a & 0xFFFF, b & 0xFFFF, target)
        elif kind == R_MIPS_LO16 and b >> 21 & 31 in his and his[b >> 21 & 31][2] == target:
            ra, rb, _ = his[b >> 21 & 31]
            operand(target, (rb << 16) + s16(b & 0xFFFF), (ra << 16) + s16(a & 0xFFFF))
        else:
            out.append(f"+0x{o:X}: relocation {kind} can't be checked")
    for tsec, off, value in tables:
        if count is None:
            out.append("a table of bases without a count")
            continue
        for i in range(count):                                       # {type_info* base; offset, virtual, access}
            base = obj.relocs.get((tsec, off + i * 8), (None, ("?",)))[1][0]
            theirs = retail.objects.get(retail.word(value + i * 8))
            if base != f"__ti{theirs}" or obj.word(tsec, off + i * 8):
                out.append(f"base {i} is {theirs}, ours {base[4:]}")
            x, y = retail.word(value + i * 8 + 4), obj.word(tsec, off + i * 8 + 4)
            if x != y:
                out.append(f"base {i} ({theirs}) has offset and access 0x{x:X}, ours 0x{y:X}")
    return out


def placeholder(name):
    m = re.fullmatch(r"func_([0-9A-Fa-f]{8})(?:__\w*)?", name or "")
    return int(m.group(1), 16) if m else None


def pair_copies(retail, left_names, right_names):
    """{retail func_ name: compiled __tf name} for one unit. A compiled function counts for one retail address only: the
    one that has its name, if the unit holds it, or else the first copy."""
    used, out = set(left_names), {}
    for name in sorted(n for n in left_names if placeholder(n) is not None):
        cls = retail.functions.get(placeholder(name))
        ours = f"__tf{cls}"
        if cls is not None and ours in right_names and ours not in used:
            out[name] = ours
            used.add(ours)
    return out


def check_unit(retail, data, base_path):
    """{retail name: problems} of one unit's type-info functions that our object emits, under their own name or as the
    copy that a func_ name stands for (data: objdiff's JSON of the unit)."""
    left = {s["name"]: int(s.get("size") or 0) for s in data.get("left", {}).get("symbols", [])
            if s.get("kind") == "SYMBOL_FUNCTION" and s.get("name")}
    right = {s["name"] for s in data.get("right", {}).get("symbols", [])
             if s.get("kind") == "SYMBOL_FUNCTION" and s.get("instructions")}
    pairs = {n: n for n in left if n in right and retail.address(n) in retail.functions}
    pairs.update(pair_copies(retail, list(left), right))
    if not pairs:
        return {}
    obj = Object(base_path)
    return {n: problems(retail, retail.address(n), left[n], obj, ours) for n, ours in pairs.items()}


def units():
    for u in json.load(open(os.path.join(ROOT, "objdiff.json")))["units"]:
        if "base_path" in u:
            left = {s[0]: s for s in Object(os.path.join(ROOT, u["target_path"])).symbols if s[3] == 2}
            yield u["name"], left, Object(os.path.join(ROOT, u["base_path"]))


def copies(retail):
    """[(unit, retail name, compiled name, size, problems)] of every copy that the right unit emits."""
    out = []
    for unit, left, obj in units():
        right = {s[0] for s in obj.symbols if s[3] == 2 and s[4]}
        for name, ours in pair_copies(retail, list(left), right).items():
            out.append((unit, name, ours, left[name][2], problems(retail, placeholder(name), left[name][2], obj, ours)))
    return out


def selftest(retail):
    """Every type-info function of ours must be rejected for every retail one of another class, and must be rejected
    when one byte of its class string, one instruction, one base or one base's flags is changed."""
    import copy
    tested = bad = 0
    kinds = {}
    for unit, left, obj in units():
        for name, sym in left.items():
            addr = placeholder(name) or retail.syms.get(name)
            ours = f"__tf{retail.functions.get(addr)}"
            if addr not in retail.functions or not obj.function(ours) or problems(retail, addr, sym[2], obj, ours):
                continue
            plants = [("another class", other, obj) for other in list(retail.functions)[::25] if retail.functions[other] != ours[4:]]
            _, start, size, _, sec = obj.function(ours)
            for o in range(start, start + size, 4):
                kind, target = obj.relocs.get((sec, o), (None, None))
                changed = copy.copy(obj)
                changed.relocs = dict(obj.relocs)
                if kind is None and o == start + 8:
                    d = bytearray(obj.data); d[obj.sh[sec][4] + o] ^= 4; changed.data = bytes(d)
                    plants.append(("one instruction", addr, changed))
                elif kind == R_MIPS_26 and target[0].startswith("__tf"):
                    changed.relocs[(sec, o)] = (kind, ("__tf8cNothing",) + target[1:])
                    plants.append(("base's function", addr, changed))
                elif kind == R_MIPS_LO16 and target[0].startswith("__ti"):
                    wrong = ("__ti8cNothing",) + target[1:]
                    for k, v in obj.relocs.items():
                        if k[0] == sec and start <= k[1] < start + size and v[1] == target:
                            changed.relocs[k] = (v[0], wrong)
                    plants.append(("type_info object", addr, changed))
                elif kind == R_MIPS_LO16:
                    off = target[1] + s16(obj.word(sec, o) & 0xFFFF)
                    if (target[4], off) in obj.relocs:
                        d = bytearray(obj.data); d[obj.sh[target[4]][4] + off + 4] ^= 1; changed.data = bytes(d)
                        plants.append(("base's access", addr, changed))
                        changed = copy.copy(obj); changed.relocs = dict(obj.relocs)
                        r = obj.relocs[(target[4], off)]
                        changed.relocs[(target[4], off)] = (r[0], ("__ti8cNothing",) + r[1][1:])
                        plants.append(("base in the table", addr, changed))
                    else:
                        d = bytearray(obj.data); d[obj.sh[target[4]][4] + off + 1] ^= 1; changed.data = bytes(d)
                        plants.append(("class string", addr, changed))
            for what, where, planted in plants:
                tested += 1
                kinds[what] = kinds.get(what, 0) + 1
                if not problems(retail, where, sym[2] if where == addr else 0x1000, planted, ours) or \
                        (where != addr and not problems(retail, where, obj.function(ours)[2], planted, ours)):
                    bad += 1
                    print(f"NOT REJECTED: {unit} {ours} as 0x{where:08X} ({what})")
    # A copy counts only in the unit that holds its address, only once, and not when that unit has the function's own name.
    found = copies(retail)
    everything = {ours for _, _, ours, _, _ in found}
    for unit, left, _ in units():
        here = {name for u, name, _, _, _ in found if u == unit}
        tested += len(everything)
        kinds["copy in another unit"] = kinds.get("copy in another unit", 0) + len(everything)
        if set(pair_copies(retail, list(left), everything)) & {name for _, name, _, _, _ in found} - here:
            bad += 1
            print(f"NOT REJECTED: a copy counted for {unit}")
    import match_rules
    if found:
        address = placeholder(found[0][1])
        match_rules.claim_copy(address, found[0][0])
        try:
            match_rules.claim_copy(address, "another unit")
            bad += 1
            print("NOT REJECTED: two units claimed one address")
        except SystemExit:
            tested += 1
            kinds["second claim"] = 1
    print(f"{tested} wrong pairings planted ({', '.join(f'{k}: {v}' for k, v in kinds.items())}), {bad} not rejected")
    return 1 if bad or not tested else 0


def main():
    retail = Retail()
    if "--selftest" in sys.argv:
        sys.exit(selftest(retail))
    if "--copies" in sys.argv:
        rows = copies(retail)
        for unit, name, ours, _, why in rows:
            print(f"{'same     ' if not why else 'DIFFERENT'} {name} = {ours}  ({unit}) {'; '.join(why)}")
        print(f"{sum(not r[4] for r in rows)} of {len(rows)} copies that a unit of ours emits are proved the same")
        return
    for a, c in sorted(retail.functions.items()):
        print(f"{a:08X}  {c}  {', '.join(f'{h}({n})' for h, n, _ in retail.calls[a])}")
    print(f"{len(retail.functions)} type-info functions of {len(set(retail.functions.values()))} classes")


if __name__ == "__main__":
    main()
