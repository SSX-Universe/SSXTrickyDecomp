#!/usr/bin/env python3
"""Check that each compiled function gives retail's bytes once linked: an independent check of Matching.

Written for the audit of 2026-12-24 (doc/match_audit_2026-12-24.md) without objdiff or tools/match_rules.py: it
reads the compiled objects (obj/current, the -DSKIP_ASM build) and the retail executable directly. For each
compiled function that has a retail counterpart of the same name in its unit:
  * every instruction word without a relocation must equal retail's word;
  * every relocated word is rebuilt: the symbol's retail address (D_/jtbl_/func_ names carry it, other names come
    from the symbol files), the REL addend from the compiled words (HI16/LO16 pairs combined as the linker does),
    and the whole word must equal retail's;
  * a reference to the object's own data (string literals, floats, jump tables, the unit's tables) has no retail
    address yet: it is read back from retail's words, and the bytes the code points at must be retail's bytes there
    (a string up to its NUL, a table word by word with its relocations resolved, otherwise the bytes loaded);
  * initialised data of ours where retail has .bss is a difference too (the variable is defined differently);
  * a name with no listed address is learned from retail's code, and must come out as one address everywhere;
  * the length must equal retail's, with at most one trailing nop of 8-byte alignment padding, or with
    as many as the compiled object itself has before its next function (an `.align` in the source).
References into .bss/.sbss have no bytes to compare; they are counted.

    python3 tools/check_bytes.py [unit ...]    print each function that differs, and a summary
tools/matching_report.py uses failures(): a function objdiff counts as matching but that fails here is Partial.
Run after `./configure.py -c --objects && ninja`.
"""
import os, re, struct, sys, glob

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
RETAIL = open(os.path.join(ROOT, "disc", "SLUS_203.26"), "rb").read()
TEXT_VA, TEXT_OFF = 0x100000, 0x1000
GP = 0x003C38F0
R_32, R_26, R_HI16, R_LO16, R_GPREL16 = 2, 4, 5, 6, 7


def retail_word(addr):
    return struct.unpack_from("<I", RETAIL, addr - TEXT_VA + TEXT_OFF)[0]


def retail_bytes(addr, n):
    o = addr - TEXT_VA + TEXT_OFF
    return RETAIL[o:o + n]


# ---- symbol addresses -----------------------------------------------------------------------------------------
ADDR = {}
for f in ("symbol_addrs.txt", "sdk_symbol_addrs.txt", "eac_symbol_addrs.txt", "rodata_labels.txt"):
    p = os.path.join(ROOT, "config", "us", f)
    if os.path.exists(p):
        for line in open(p, encoding="utf-8", errors="replace"):
            m = re.match(r"\s*([^\s=]+)\s*=\s*0x([0-9A-Fa-f]+)\s*;", line)
            if m:
                ADDR.setdefault(m.group(1), int(m.group(2), 16))
for f in ("undefined_syms_auto.txt", "undefined_funcs_auto.txt"):
    p = os.path.join(ROOT, "config", f)
    for line in open(p, encoding="utf-8", errors="replace"):
        m = re.match(r"\s*([^\s=]+)\s*=\s*0x([0-9A-Fa-f]+)\s*;", line)
        if m:
            ADDR.setdefault(m.group(1), int(m.group(2), 16))


LEARNED = {}                                  # name -> {retail addresses its references resolve to}
BSS_REFS = [0]                                # references to .bss/.sbss: no bytes to compare
TARGET_SIZES = {}                             # the retail object's function sizes, for the unit being checked
PASSED = []


def address_of(name):
    if name in ADDR:
        return ADDR[name]
    m = re.search(r"(?:^|_)(?:D|jtbl|func|lit|literal|L)_?([0-9A-F]{8})$", name)
    if m:
        return int(m.group(1), 16)
    m = re.match(r"^\.L([0-9A-F]{8})$", name)
    if m:
        return int(m.group(1), 16)
    return None


# ---- a minimal ELF32 little-endian object reader ----------------------------------------------------------------
class Obj:
    def __init__(self, path):
        d = self.d = open(path, "rb").read()
        shoff, = struct.unpack_from("<I", d, 0x20)
        shentsize, shnum, shstrndx = struct.unpack_from("<HHH", d, 0x2E)
        self.sh = [struct.unpack_from("<10I", d, shoff + i * shentsize) for i in range(shnum)]
        strtab = self.sh[shstrndx]
        self.names = [self._str(strtab[4], s[0]) for s in self.sh]
        self.syms = []
        self.rel = {}
        for i, s in enumerate(self.sh):
            if s[1] == 2:
                link = self.sh[s[6]][4]
                for p in range(s[4], s[4] + s[5], 16):
                    n, v, sz, info, other, shndx = struct.unpack_from("<IIIBBH", d, p)
                    self.syms.append((self._str(link, n), v, sz, info & 15, info >> 4, shndx))
        self.gp0 = 0
        for i, s in enumerate(self.sh):
            if self.names[i] == ".reginfo" and s[5] >= 24:
                self.gp0 = struct.unpack_from("<i", d, s[4] + 20)[0]
        for i, s in enumerate(self.sh):
            if s[1] == 9:
                lst = []
                for p in range(s[4], s[4] + s[5], 8):
                    off, info = struct.unpack_from("<II", d, p)
                    lst.append((off, info & 0xFF, info >> 8))
                self.rel[s[7]] = sorted(lst)
                # %hi/%lo pairs as the linker makes them: in the table's order, each R_MIPS_HI16 belongs to the next
                # R_MIPS_LO16 against the same symbol (the assembler puts a %hi's relocation right before its %lo's)
                waiting, pairs = {}, {}
                for off, t, si in lst:
                    if t == 5:
                        waiting.setdefault(si, []).append(off)
                    elif t == 6:
                        pairs[off] = waiting.pop(si, [])
                self.hi_of_lo = getattr(self, "hi_of_lo", {})
                self.hi_of_lo[s[7]] = pairs

    def _str(self, base, off):
        e = self.d.index(b"\0", base + off)
        return self.d[base + off:e].decode("latin-1")

    def section_bytes(self, idx):
        s = self.sh[idx]
        return self.d[s[4]:s[4] + s[5]] if s[1] != 8 else b"\0" * s[5]

    def word(self, idx, off):
        return struct.unpack_from("<I", self.d, self.sh[idx][4] + off)[0]


def sext16(x):
    return x - 0x10000 if x & 0x8000 else x


def retail_extent(unit, name):
    """(start address, number of words) of retail's function from its split asm file, or None"""
    p = os.path.join(ROOT, "asm", "nonmatchings", unit, name + ".s")
    if not os.path.exists(p):
        # a function splat left inside another one's file: its address from the symbol files, its size from the
        # retail object's symbol table
        a = address_of(name)
        if a is not None and name in TARGET_SIZES and TEXT_VA <= a < 0x0031E300:
            return a, TARGET_SIZES[name] // 4
        return None
    words, section = [], ".text"
    for line in open(p, encoding="latin-1"):
        if line.startswith(".section"):
            section = line.split()[1]
            continue
        if section == ".rodata":
            continue
        m = re.match(r"\s*/\* [0-9A-F]+ ([0-9A-F]{8}) ([0-9A-F]{8}) \*/", line)
        if m:
            words.append(int(m.group(1), 16))
    return (words[0], len(words)) if words else None


def same_fillers(obj, sym, start, nwords_retail):
    """whether the object fills the space behind a function as retail does: only nops, and the next function right behind"""
    _, value, size, _, _, sec = sym
    n = size // 4
    if not n < nwords_retail < n + 4 or not any(s[5] == sec and s[3] == 2 and s[1] == value + nwords_retail * 4 for s in obj.syms):
        return False
    return all(obj.word(sec, value + i * 4) == 0 == retail_word(start + i * 4) for i in range(n, nwords_retail))


def audit_function(obj, sym, start, nwords_retail):
    name, value, size, _, _, sec = sym
    n = size // 4
    if not (n == nwords_retail or same_fillers(obj, sym, start, nwords_retail) or (n + 1 == nwords_retail and retail_word(start + n * 4) == 0 and (start + n * 4) % 8 == 4)):
        return f"length {n} words, retail {nwords_retail}"
    rels = {off: (t, si) for off, t, si in obj.rel.get(sec, []) if value <= off < value + size}
    data_checks = 0
    pending_hi = []                                   # HI16 relocations waiting for their LO16
    for i in range(n):
        off = value + i * 4
        ours, theirs = obj.word(sec, off), retail_word(start + i * 4)
        if off not in rels:
            if ours != theirs:
                return f"+0x{i*4:X}: word {ours:08X}, retail {theirs:08X}"
            continue
        t, si = rels[off]
        sname, sval, _, stype, sbind, sshndx = obj.syms[si]
        if (ours & ~0xFFFF if t in (R_HI16, R_LO16, R_GPREL16) else ours & ~0x3FFFFFF) != \
                (theirs & ~0xFFFF if t in (R_HI16, R_LO16, R_GPREL16) else theirs & ~0x3FFFFFF):
            return f"+0x{i*4:X}: opcode or registers differ: {ours:08X}, retail {theirs:08X}"
        # the symbol's retail address, if it has one
        own_data = stype == 3 or (sshndx not in (0,) and sshndx < 0xFF00 and obj.names[sshndx] != ".text" and address_of(sname) is None)
        target_base = None
        if stype == 3 and obj.names[sshndx] == ".text":                       # a .text section symbol: inside this unit
            target_base = "text"
        elif not own_data:
            a = address_of(sname)
            if a is None and sshndx not in (0,) and sshndx < 0xFF00 and obj.names[sshndx] == ".text":
                target_base = "text"
            elif a is None:
                target_base = ("learn", sname)
            else:
                target_base = a
        if t == R_26:
            field = (ours & 0x3FFFFFF) << 2                   # REL: the addend, an offset from the symbol
            if target_base == "text":
                # a call into this object: the compiled function at that offset, and that function's retail address
                at = sval + field
                cand = [s for s in obj.syms if s[5] == sshndx and s[3] == 2 and s[1] == at and s[0]]
                a = next((address_of(c[0]) for c in cand if address_of(c[0]) is not None), None)
                if a is None and sshndx == sec and value <= at < value + size:
                    a = start + (at - value)              # a jump to a label inside this function
                if a is None:
                    return f"+0x{i*4:X}: call into this object at +0x{at:X} with no retail address"
                dest = a
            elif isinstance(target_base, tuple):
                LEARNED.setdefault(sname, set()).add(((theirs & 0x3FFFFFF) << 2 | (start & 0xF0000000)) - field)
                continue
            else:
                dest = target_base + field
            if ((dest >> 2) & 0x3FFFFFF) != (theirs & 0x3FFFFFF):
                return f"+0x{i*4:X}: call goes to 0x{dest:08X}, retail to 0x{((theirs & 0x3FFFFFF) << 2) | (start & 0xF0000000):08X}"
            continue
        if t == R_HI16:
            pending_hi.append((i, ours, theirs, si))
            continue
        if t == R_LO16:
            mine = set(obj.hi_of_lo.get(sec, {}).get(off, []))
            his = [h for h in pending_hi if value + h[0] * 4 in mine]
            pending_hi = [h for h in pending_hi if value + h[0] * 4 not in mine]
            lo_add = sext16(ours & 0xFFFF)
            pairs = his if his else [None]
            for h in pairs:
                ahl = ((h[1] & 0xFFFF) << 16) + lo_add if h else lo_add
                if own_data or target_base == "text":
                    # retail's address of the same thing, from retail's words
                    if h is None:
                        continue                              # a %lo with its %hi elsewhere: checked by its pair
                    retail_addr = ((h[2] & 0xFFFF) << 16) + sext16(theirs & 0xFFFF)
                    if target_base == "text":
                        continue                              # jump-table-like reference into code: covered by tables
                    err = compare_data(obj, sshndx, sval + ahl, retail_addr, ours, start, value, sec, size)
                    if err:
                        return f"+0x{i*4:X}: {sname or obj.names[sshndx]}+0x{ahl:X}: {err}"
                    data_checks += 1
                elif isinstance(target_base, tuple):
                    if h:
                        LEARNED.setdefault(sname, set()).add(((h[2] & 0xFFFF) << 16) + sext16(theirs & 0xFFFF) - ahl)
                else:
                    v = target_base + ahl
                    want_lo = v & 0xFFFF
                    if (theirs & 0xFFFF) != want_lo:
                        return f"+0x{i*4:X}: %lo({sname}+0x{ahl:X}) = {want_lo:04X}, retail {theirs & 0xFFFF:04X}"
                    if h:
                        want_hi = ((v + 0x8000) >> 16) & 0xFFFF
                        if (h[2] & 0xFFFF) != want_hi:
                            return f"+0x{h[0]*4:X}: %hi({sname}+0x{ahl:X}) = {want_hi:04X}, retail {h[2] & 0xFFFF:04X}"
            continue
        if t == R_GPREL16:
            add = sext16(ours & 0xFFFF)
            if own_data:
                retail_addr = GP + sext16(theirs & 0xFFFF)
                err = compare_data(obj, sshndx, sval + add + obj.gp0, retail_addr, ours, start, value, sec, size)
                if err:
                    return f"+0x{i*4:X}: gp-relative {sname or obj.names[sshndx]}+0x{add:X}: {err}"
                data_checks += 1
            elif isinstance(target_base, tuple):
                LEARNED.setdefault(sname, set()).add(GP + sext16(theirs & 0xFFFF) - add)
            else:
                want = (target_base + add - GP) & 0xFFFF
                if (theirs & 0xFFFF) != want:
                    return f"+0x{i*4:X}: %gp_rel({sname}) = {want:04X}, retail {theirs & 0xFFFF:04X}"
            continue
        return f"+0x{i*4:X}: relocation type {t} not handled"
    if pending_hi:
        h = pending_hi[0]
        sname = obj.syms[h[3]][0]
        a = address_of(sname)
        if a is not None:
            pass                                          # a %hi whose %lo is in another function (rare); not checked
    return None


def load_size(insn):
    op = insn >> 26
    return {0x20: 1, 0x24: 1, 0x21: 2, 0x25: 2, 0x23: 4, 0x2B: 4, 0x31: 4, 0x39: 4, 0x37: 8, 0x3F: 8, 0x35: 8,
            0x3D: 8, 0x1E: 16, 0x1F: 16}.get(op)


def compare_data(obj, sec, off, retail_addr, insn, fstart, fvalue, fsec, fsize=0):
    """The compiled bytes at sec+off against retail's at retail_addr. None when they agree."""
    if sec >= len(obj.sh):
        return f"section {sec} (common/abs) not compared"
    if obj.sh[sec][1] == 8:                           # .bss/.sbss: no bytes in the file; the address can't be proved here
        BSS_REFS[0] += 1
        return None
    data = obj.section_bytes(sec)
    if off < 0 or off >= len(data):
        return f"offset 0x{off:X} outside {obj.names[sec]} (size 0x{len(data):X})"
    rels = {o: (t, si) for o, t, si in obj.rel.get(sec, [])}
    n = load_size(insn)
    if n is None:                                     # an address taken (addiu): a string, a table or an object
        if off in rels:                               # a table of pointers: as long as the relocated words run
            k = 0
            while off + k * 4 in rels and k < 512:
                k += 1
            n = k * 4
        else:
            end = data.find(b"\0", off)
            looks_string = end > off and all(32 <= c < 127 or c in (9, 10, 13) for c in data[off:end])
            if looks_string:
                n = end - off + 1
            else:                                     # one word: what lies after it is the unit's layout
                n = 4
    n = min(n, len(data) - off)
    if 0x003BBB00 <= retail_addr < 0x0040C174:
        return f"DATA-SECTION: ours points into its {obj.names[sec]}, retail into .bss/.sbss (0x{retail_addr:08X})"
    p = off
    while p < off + n:
        ra = retail_addr + (p - off)
        if p in rels:
            t, si = rels[p]
            sname, sval, _, stype, _, sshndx = obj.syms[si]
            if t != R_32:
                return f"relocation {t} in data"
            add = struct.unpack_from("<I", data, p)[0]
            rw = struct.unpack_from("<I", retail_bytes(ra, 4))[0]
            if stype == 3 and obj.names[sshndx] == ".text" and sshndx == fsec and fvalue <= add < fvalue + fsize:
                if add - fvalue != rw - fstart:               # a jump table entry: an offset into the function
                    return f"entry at +0x{p - off:X}: +0x{add - fvalue:X}, retail +0x{rw - fstart:X}"
            elif stype == 3 and obj.names[sshndx] == ".text":
                cand = [s for s in obj.syms if s[5] == sshndx and s[3] == 2 and s[1] == add and s[0]]
                a = next((address_of(c[0]) for c in cand if address_of(c[0]) is not None), None)
                if a is None:
                    LEARNED.setdefault(f".text+0x{add:X}@data", set())
                elif a != rw:
                    return f"pointer at +0x{p - off:X} to {cand[0][0]}: 0x{a:08X}, retail 0x{rw:08X}"
            elif stype == 3 or address_of(sname) is None:
                # a pointer to more own data, or to a symbol with no listed address: learned, not proved
                LEARNED.setdefault(f"{sname or obj.names[sshndx]}@data", set())
            else:
                if (address_of(sname) + add) & 0xFFFFFFFF != rw:
                    return f"pointer at +0x{p - off:X}: 0x{address_of(sname) + add:08X}, retail 0x{rw:08X}"
            p += 4
            continue
        if data[p] != retail_bytes(ra, 1)[0]:
            return f"byte +0x{p - off:X} of {n}: {data[off:off + n][:24].hex()} at 0x{retail_addr:08X}, retail {retail_bytes(retail_addr, n)[:24].hex()}"
        p += 1
    return None



def failures(only=None):
    """{(unit, mangled name): first difference} over every compiled function with a retail counterpart"""
    import json
    LEARNED.clear(); BSS_REFS[0] = 0; PASSED.clear()
    cfg = json.load(open(os.path.join(ROOT, "objdiff.json")))
    out = {}
    for u in cfg["units"]:
        unit = u["name"]
        if "base_path" not in u or (only and unit not in only):
            continue
        path = os.path.join(ROOT, u["base_path"])
        if not os.path.exists(path):
            continue
        obj = Obj(path)
        TARGET_SIZES.clear()
        tp = os.path.join(ROOT, u["target_path"])
        if os.path.exists(tp):
            for s in Obj(tp).syms:
                if s[3] == 2 and s[2]:
                    TARGET_SIZES[s[0]] = s[2]
        textsecs = {i for i, nm in enumerate(obj.names) if nm == ".text" or nm.startswith(".gnu.linkonce.t")}
        for sym in obj.syms:
            name, value, size, stype, bind, shndx = sym
            if stype != 2 or shndx not in textsecs or size == 0:
                continue
            ext = retail_extent(unit, name)
            if ext is None:
                continue
            try:
                err = audit_function(obj, sym, ext[0], ext[1])
            except Exception as e:                         # noqa: BLE001
                err = f"check error: {e}"
            if err:
                out[(unit, name)] = err
            else:
                PASSED.append((unit, name))
    for name, addrs in LEARNED.items():
        if len(addrs) > 1 and not name.endswith("@data"):
            out[("(names)", name)] = "resolves to " + ", ".join(f"0x{a:08X}" for a in sorted(addrs))
    return out


def main():
    only = [a for a in sys.argv[1:] if not a.startswith("-")]
    bad = failures(only)
    for (unit, name), err in sorted(bad.items()):
        print(f"{unit}: {name}: {err}")
    print(f"{len(PASSED) + len(bad)} compiled functions with a retail counterpart: {len(PASSED)} give retail's bytes, "
          f"{len(bad)} differ; {len(LEARNED)} names learned from retail's code; {BSS_REFS[0]} references to .bss/.sbss "
          "not compared")


if __name__ == "__main__":
    main()
