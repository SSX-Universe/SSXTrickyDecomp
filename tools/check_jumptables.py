#!/usr/bin/env python3
"""Check the switch jump tables of decompiled functions against retail's.

A `case` label only shows in the jump table in .rodata. objdiff compares the code that loads the table, not its
entries, so a function with every label wrong can still be a MATCH in check_func.py. For every function whose C++ body
is compiled into obj/current, this follows each `jr` back to the table it loads, in the compiled code and in
retail's, and turns the entries into offsets from the start of the function.
  - Full match (match_rules.compare): the tables must be equal entry by entry, with the same length and lowest case.
    A difference is a wrong label.
  - Partial: offsets can't be compared, so only which case values share a target, and the order of the targets in
    the code, are. A difference is listed under "check by hand": the wrong label or just the unfinished code.

    python3 tools/check_jumptables.py                    every unit
    python3 tools/check_jumptables.py <unit> [...]       only these units (e.g. ui/replayoverlay)
    python3 tools/check_jumptables.py <unit> <symbol>    one function
    add --list to print every table that was compared, with its case range

Run after `python3 configure.py -c --objects && ninja` (it reads obj/current). Exits
non-zero if a fully matching function has a wrong table.

What it can't detect:
  - wrong labels in a switch compiled to compares and branches (few or sparse cases). Those values are in the
    instructions, so objdiff does compare them;
  - labels wrong in a way that gives the same table: a case missing that only does what `default` does, or a value
    listed twice in the source and in retail;
  - what a case value means (a wrong enumerator name with the right value), or a switch on the wrong expression whose
    code is the same;
  - in a partial, two whole case groups swapped with their bodies, or anything while its tables can't be paired up;
  - functions that are still INCLUDE_ASM, inline copies with no retail function in the same unit, and any `jr` it
    couldn't follow to a table. The last two are counted, and the `jr`s listed.
The lowest case is the constant subtracted from the index before the bounds check. If the source itself subtracts it
(`switch (x - 1)`), the printed case values are those of x.
"""
import json, os, re, struct, sys
from collections import namedtuple

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import match_rules
from check_strings import ELF, FILE_DELTA, ROOT, diff_unit

R_MIPS_32, R_MIPS_HI16, R_MIPS_LO16, R_MIPS_GPREL16, R_MIPS_LITERAL = 2, 5, 6, 7, 8
RA = 31
TEXT = 0x00100000, 0x0031E300       # retail's code
ASM_WORD = re.compile(r"^\s*/\* [0-9A-F]+ ([0-9A-F]{8}) ([0-9A-F]{8}) \*/", re.M)

# at: offset of the jr; low: lowest case value; targets: offsets from the start of the function, one per case
Table = namedtuple("Table", "at low targets")


class Function:
    """The instruction words of one function, and how to read its data."""

    def __init__(self, words, pointer, entry):
        self.words = words
        self.pointer = pointer      # (index of an addiu/lw) -> address its low half completes, or None
        self.entry = entry          # (address) -> the code pointer stored there, from this function's start, or None


def signed(imm):
    return imm - 0x10000 if imm & 0x8000 else imm


def fields(word):
    """(op, rs, rt, rd, shift, funct, immediate)"""
    return word >> 26, word >> 21 & 31, word >> 16 & 31, word >> 11 & 31, word >> 6 & 31, word & 63, word & 0xFFFF


def written(word):
    """The general register an instruction writes, or None."""
    op, rs, rt, rd, _, funct, _ = fields(word)
    if op in (0x00, 0x1C):                                          # SPECIAL, MMI
        return None if op == 0 and funct == 0x08 else rd
    if 0x08 <= op <= 0x0F or 0x18 <= op <= 0x1B or op == 0x1E or 0x20 <= op <= 0x27 or op == 0x37:
        return rt                                                   # immediate arithmetic and loads
    if op in (0x10, 0x11, 0x12) and rs in (0, 1, 2):                # mfc/dmfc/cfc
        return rt
    return None


def definitions(words, reg, before):
    """The indexes of the instructions before `before` that write reg, nearest first."""
    return (i for i in range(before - 1, -1, -1) if reg and written(words[i]) == reg)


def is_index(words, reg, before):
    """Whether the nearest definition of reg is `sll rd, rs, 2`, a case index scaled to the table's words."""
    i = next(definitions(words, reg, before), None)
    if i is None:
        return False
    op, _, _, _, shift, funct, _ = fields(words[i])
    return op == 0 and funct == 0 and shift == 2


def table_bases(func, reg, before, depth=0):
    """The addresses reg can hold at `before`, nearest definition first. Definitions are taken in code order, not by
    control flow, so the caller keeps the first that holds a code pointer."""
    if depth > 6:
        return
    for i in definitions(func.words, reg, before):
        op, rs, rt, rd, _, funct, _ = fields(func.words[i])
        if op == 0x09:                                              # addiu: the %lo half
            address = func.pointer(i)
            if address is not None:
                yield address
        elif op == 0 and funct in (0x21, 0x25, 0x2D):               # addu, or, daddu (also a move)
            for source in (rs, rt):
                if not is_index(func.words, source, i):
                    yield from table_bases(func, source, i, depth + 1)


def index_register(words, reg, before, depth=0):
    """(register, position) of the case index: the source of the nearest `sll rd, rs, 2` that feeds reg."""
    for i in definitions(words, reg, before):
        op, rs, rt, _, shift, funct, _ = fields(words[i])
        if op == 0 and funct == 0 and shift == 2:
            return rt, i
        if op == 0 and funct in (0x21, 0x25, 0x2D) and depth < 6:
            for source in (rs, rt):
                found = index_register(words, source, i, depth + 1)
                if found:
                    return found
        return None
    return None


def case_range(words, load):
    """(lowest case value, number of cases) of the dispatch whose table is read by the lw at `load`."""
    found = index_register(words, fields(words[load])[1], load)
    if found is None:
        return 0, None
    reg, shift = found
    low, bound = 0, None
    for i in range(shift + 4 if shift + 4 < load else load, -1, -1):        # the shift can be in the branch's delay slot
        op, rs, _, _, _, _, imm = fields(words[i])
        if op == 0x0B and rs == reg:                                # sltiu
            bound = signed(imm) & 0xFFFFFFFF
            break
    for i in definitions(words, reg, shift):
        op, rs, _, _, _, _, imm = fields(words[i])
        if op == 0x09 and rs:
            low = -signed(imm)
        break
    return low, bound


def jump_tables(func):
    """([Table] in code order, [offset of a jr that couldn't be followed])"""
    words, found, lost = func.words, [], []
    for at, word in enumerate(words):
        op, reg, _, _, _, funct, _ = fields(word)
        if op != 0 or funct != 0x08 or reg == RA:
            continue
        load = next(definitions(words, reg, at), None)
        base = None
        if load is not None and fields(words[load])[0] == 0x23:     # lw
            _, rs, _, _, _, _, imm = fields(words[load])
            folded = func.pointer(load)                             # lw rt, %lo(table)(rs)
            bases = [folded] if folded is not None else \
                (address + signed(imm) for address in table_bases(func, rs, load))
            base = next((b for b in bases if func.entry(b) is not None), None)
        if base is None:
            lost.append(at * 4)
        else:
            found.append((at * 4, base, *case_range(words, load)))
    starts = {base for _, base, _, _ in found}
    tables = []
    for at, base, low, bound in found:
        if bound is None:                       # no bounds check found: read up to the next table or foreign word
            bound = 1
            while 0 < (func.entry(base + bound * 4) or 0) < len(words) * 4 and base + bound * 4 not in starts:
                bound += 1
        tables.append(Table(at, low, [func.entry(base + i * 4) for i in range(bound)]))
    return tables, lost


class Object:
    """The parts of a little-endian ELF32 object this needs: sections, symbols and relocations."""

    def __init__(self, path):
        self.data = d = open(path, "rb").read()
        shoff, = struct.unpack_from("<I", d, 0x20)
        shentsize, shnum, _ = struct.unpack_from("<HHH", d, 0x2E)
        self.headers = [struct.unpack_from("<10I", d, shoff + i * shentsize) for i in range(shnum)]
        self.symbols, self.relocations = [], {}
        self.pointers = {}                                          # section -> {offset: (symbol, addend)}
        for _, kind, _, _, off, size, link, _, _, _ in self.headers:
            if kind == 2:                                           # SHT_SYMTAB
                names = self.headers[link][4]
                for p in range(off, off + size, 16):
                    name, value, length, info, _, section = struct.unpack_from("<IIIBBH", d, p)
                    end = d.index(b"\0", names + name)
                    self.symbols.append((d[names + name:end].decode(), value, length, info & 15, section))
        for _, kind, _, _, off, size, _, target, _, _ in self.headers:
            if kind == 9:                                           # SHT_REL
                self.relocations[target] = self._relocations(target, off, size)

    def word(self, section, offset):
        return struct.unpack_from("<I", self.data, self.headers[section][4] + offset)[0]

    def _relocations(self, target, off, size):
        """offset -> (type, section, offset in it) of the relocations to something defined in this object"""
        out, high = {}, {}
        gp = next((struct.unpack_from("<i", self.data, h[4] + 20)[0] for h in self.headers if h[1] == 0x70000006), 0)   # SHT_MIPS_REGINFO
        for p in range(off, off + size, 8):
            offset, info = struct.unpack_from("<II", self.data, p)
            kind, symbol = info & 0xFF, info >> 8
            name, value, _, local, section = self.symbols[symbol]
            if kind == R_MIPS_32:
                self.pointers.setdefault(target, {})[offset] = name, self.word(target, offset)
            if section == 0 or section >= 0xFF00:
                continue
            addend = self.word(target, offset)
            if kind == R_MIPS_HI16:
                high[symbol] = (addend & 0xFFFF) << 16
            elif kind == R_MIPS_LO16:
                out[offset] = kind, section, value + high.get(symbol, 0) + signed(addend & 0xFFFF)
            elif kind in (R_MIPS_GPREL16, R_MIPS_LITERAL):          # to a section (type 3): the assembler took off its own $gp
                out[offset] = kind, section, value + signed(addend & 0xFFFF) + (gp if local == 3 else 0)
            elif kind == R_MIPS_32:
                out[offset] = kind, section, value + addend
        return out

    def functions(self):
        """name -> Function of every function the object defines"""
        return {name: self._function(value, size, section)
                for name, value, size, kind, section in self.symbols if kind == 2 and size and 0 < section < 0xFF00}

    def _function(self, start, size, section):
        code = self.relocations.get(section, {})

        def pointer(i):
            kind, where, offset = code.get(start + i * 4, (0, 0, 0))
            return where << 32 | offset if kind == R_MIPS_LO16 else None

        def entry(address):
            kind, where, offset = self.relocations.get(address >> 32, {}).get(address & 0xFFFFFFFF, (0, 0, 0))
            return offset - start if kind == R_MIPS_32 and where == section else None

        return Function([self.word(section, start + p) for p in range(0, size, 4)], pointer, entry)


def code_part(text):
    """The lines of a split asm file outside its `.section .rodata` blocks"""
    out, section = [], ".text"
    for line in text.split("\n"):
        if line.startswith(".section"):
            section = line.split()[1]
        elif section != ".rodata":
            out.append(line)
    return "\n".join(out)


def retail_function(unit, name, retail):
    """Retail's Function from the split asm of an INCLUDE_ASM, or None. Its tables are read from the executable."""
    path = os.path.join(ROOT, "asm", "nonmatchings", unit, name + ".s")
    if not os.path.exists(path):
        return None
    # Only the code: a function whose rodata splat migrated into its file (an owned .rodata piece, doc/data_sections.md)
    # starts with a `.section .rodata` block holding its jump tables, whose words would read as instructions.
    found = ASM_WORD.findall(code_part(open(path).read()))
    start = int(found[0][0], 16)
    words = [struct.unpack("<I", bytes.fromhex(word))[0] for _, word in found]

    def pointer(i):
        _, rs, _, _, _, _, imm = fields(words[i])
        high = next(definitions(words, rs, i), None)
        if high is None or fields(words[high])[0] != 0x0F:          # lui
            return None
        return (fields(words[high])[6] << 16) + signed(imm)

    def entry(address):
        offset = address - FILE_DELTA
        if address & 3 or not 0 <= offset <= len(retail) - 4:
            return None
        target = struct.unpack_from("<I", retail, offset)[0]
        # The cases can lie outside the asm file: splat splits a function whose tail looks like another one.
        return target - start if TEXT[0] <= target < TEXT[1] and not target & 3 else None

    return Function(words, pointer, entry)


def show(target):
    return "nothing" if target is None else f"+0x{target:X}"


def cases(table):
    """case value -> target"""
    return {table.low + i: target for i, target in enumerate(table.targets)}


def listed(values):
    """1, 2, 3, 7 -> '1-3, 7'"""
    runs = []
    for v in sorted(values):
        if runs and v == runs[-1][1] + 1:
            runs[-1][1] = v
        else:
            runs.append([v, v])
    return ", ".join(str(a) if a == b else f"{a}-{b}" for a, b in runs)


def compare_exact(ours, theirs):
    """(messages, number of wrong cases) for one table of a fully matching function"""
    problems = []
    if ours.low != theirs.low:
        problems.append(f"lowest case is {ours.low}, retail's is {theirs.low}")
    if len(ours.targets) != len(theirs.targets):
        problems.append(f"{len(ours.targets)} entries, retail has {len(theirs.targets)}")
    a, b = cases(ours), cases(theirs)
    wrong = [v for v in sorted(a.keys() | b.keys()) if a.get(v) != b.get(v)]
    problems += [f"case {v}: ours {show(a.get(v))}, retail {show(b.get(v))}" for v in wrong]
    return problems, len(wrong)


def compare_groups(ours, theirs):
    """Messages for one table of a partial: the case values that share a target, and the order of the targets."""
    def groups(table):
        out = {}
        for value, target in cases(table).items():
            out.setdefault(target, set()).add(value)
        return [frozenset(out[t]) for t in sorted(out, key=lambda t: -1 if t is None else t)]

    a, b = groups(ours), groups(theirs)
    problems = [f"retail has one target for just cases {listed(g)}, ours doesn't" for g in b if g not in a]
    problems += [f"ours has one target for just cases {listed(g)}, retail doesn't" for g in a if g not in b]
    common = [g for g in a if g in b], [g for g in b if g in a]
    if common[0] != common[1]:
        first = next(i for i, (x, y) in enumerate(zip(*common)) if x != y)
        problems.append(f"targets in another order: ours has cases {listed(common[0][first])} where retail has "
                        f"{listed(common[1][first])}")
    return problems


def matching(unit, names):
    """The names in this unit that are full matches, by check_func.py's rules."""
    data = diff_unit(unit)
    left, right = ({s["name"]: s for s in data[side]["symbols"] if s.get("kind") == "SYMBOL_FUNCTION"}
                   for side in ("left", "right"))
    return {n for n in names if n in left and n in right and match_rules.compare(left[n], right[n])[0]}


class Results:
    def __init__(self):
        self.functions = self.with_tables = self.tables = self.partials = self.copies = 0
        self.wrong, self.by_hand, self.lost, self.compared = [], [], [], []


def check_unit(unit, only, retail, results):
    todo = {}
    for name, func in Object(unit["base_path"]).functions().items():
        if only and name != only:
            continue
        ours, lost = jump_tables(func)
        original = retail_function(unit["name"], name, retail)
        if original is None:
            results.copies += bool(ours or lost)
            continue
        results.functions += 1
        theirs, retail_lost = jump_tables(original)
        where = f"{unit['name']}: {name}"
        results.lost += [f"{where}: the jr at +0x{at:X} of {side}" for side, found in
                         (("ours", lost), ("retail's", retail_lost)) for at in found]
        if ours or theirs:
            todo[name] = ours, theirs
    matched = matching(unit["name"], todo) if todo else set()
    for name, (ours, theirs) in todo.items():
        where = f"{unit['name']}: {name}"
        results.with_tables += 1
        results.partials += name not in matched
        if len(ours) != len(theirs):
            problems, count = [f"{len(ours)} jump table(s), retail has {len(theirs)}"], 0
        else:
            problems, count = [], 0
            results.tables += len(ours)
            for i, (a, b) in enumerate(zip(ours, theirs)):
                prefix = f"table {i + 1}: " if len(ours) > 1 else ""
                results.compared.append(f"{where}: {prefix}cases {b.low} to {b.low + len(b.targets) - 1}, "
                                        f"{len(set(b.targets))} targets ({'match' if name in matched else 'partial'})")
                if name in matched:
                    found, wrong = compare_exact(a, b)
                    count += wrong
                else:
                    found = compare_groups(a, b)
                problems += [prefix + p for p in found]
        if problems:
            (results.wrong if name in matched else results.by_hand).append((where, count, problems))


def main():
    os.chdir(ROOT)
    args = [a for a in sys.argv[1:] if a != "--list"]
    if any(a.startswith("-") for a in args):
        sys.exit(__doc__)
    units = {u["name"]: u for u in match_rules.buildable(json.load(open("objdiff.json"))["units"]) if "base_path" in u}
    only = args.pop() if len(args) == 2 and args[1] not in units else None
    if set(args) - set(units):
        sys.exit("no such unit: " + ", ".join(sorted(set(args) - set(units))))
    chosen = [units[name] for name in args or units]
    missing = [u["name"] for u in chosen if not os.path.exists(u["base_path"])]
    if missing:
        sys.exit(f"{len(missing)} objects are missing (e.g. {missing[0]}): run ./configure.py -c --objects && ninja")

    retail = open(ELF, "rb").read()
    results = Results()
    for unit in chosen:
        check_unit(unit, only, retail, results)
    if only and not results.functions:
        sys.exit(f"{only} has no compiled body in {args[0]}, or no retail asm")

    if "--list" in sys.argv:
        print("\n".join(results.compared))
    for where, count, problems in results.wrong:
        print(f"WRONG JUMP TABLE  {where}: {count} wrong case(s)")
        print("\n".join(f"    {p}" for p in problems))
    if results.by_hand:
        print("Check by hand (not full matches):")
    for where, _, problems in results.by_hand:
        print(f"  {where}")
        print("\n".join(f"    {p}" for p in problems))
    if results.lost:
        print("Not followed to a table:")
        print("\n".join(f"  {line}" for line in results.lost))
    print(f"{results.functions} compiled functions, {results.with_tables} with jump tables ({results.partials} of them "
          f"partials), {results.tables} tables compared, {results.copies} inline copies skipped")
    print(f"{len(results.wrong)} matching function(s) with a wrong table, {len(results.by_hand)} partial(s) to check by hand, "
          f"{len(results.lost)} jr(s) not followed")
    return 1 if results.wrong else 0


if __name__ == "__main__":
    sys.exit(main())
