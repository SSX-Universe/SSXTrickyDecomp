#!/usr/bin/env python3
"""Check the constants of decompiled functions that live in data: floats, initialised arrays and structs, tables.

objdiff compares immediates, but not the bytes behind `lwc1 $f0, %lo(D_XXXXXXXX)` or `addiu $a0, %lo(D_XXXXXXXX)`: when
the C++ has its own copy of the data, a wrong value in it is still a MATCH in check_func.py. For every reference to data
that the C++ object itself defines, this compares the compiled bytes with retail's at the address retail refers to:
  - a load or store: as many bytes as it moves;
  - an address, or a load with an index: the whole object. Its end is that of its symbol or, for unnamed data, the next
    thing in the section that anything refers to. If that differs, and the compiler's assembly (<object>.s) has a literal of its
    own before that, which nothing refers to (a header's "CircFIFOBuff" behind our "%f%s"), the object ends there. But only if
    retail has each such literal and its padding too, in the same order behind the object in the unit's .rodata, and if every
    byte before them is retail's. They are printed;
  - the address of a function of its own, and a pointer inside an object: what it leads to, not the number.

    python3 tools/check_data.py                 every unit
    python3 tools/check_data.py <unit> [...]    only these units (e.g. sound/bxaudio)

Run after `python3 configure.py -c --objects && ninja` (it reads obj/current).
Exits non-zero if a matching function has a wrong value. Partials are only listed, because their rows may be paired wrongly.
What can't be decided is listed under "check by hand"; a partial's references with no counterpart are only counted.

doc/evidence/unreferenced_data.tsv lists strings that retail has between two objects and that nothing refers to: address,
length with the final zero, text, the function whose data comes before it, reason. Zeros of ours at exactly such an address
are accepted when retail's bytes there are the listed text. The rows used are printed. A row that doesn't fit retail fails,
and so does one that no longer changes a result (looked at only without arguments).

It doesn't look at strings (check_strings.py), jump tables (check_jumptables.py), vtables or the type-info functions, whose
strings and tables of bases tools/type_info.py compares with their real length, and it can't see:
  - data the C++ only declares (`extern float D_XXXXXXXX;`): there is no value to compare;
  - data no compiled function refers to, and functions that are still INCLUDE_ASM;
  - the end of an unnamed object when retail's has more elements than ours;
  - the type names (e.g. 13cSoundManager) that the compiler puts behind a unit's own data for the classes of its headers.
    Nothing refers to most of them, and which ones are there depends on the headers. An object ends where such a name begins:
    a string of ours that is the name of a class whose type info retail builds, and whose type_info our object names too.
"""
import functools, json, os, re, struct, subprocess, sys, tempfile

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import check_strings
import match_rules
import type_info
from check_jumptables import Object, R_MIPS_32
from check_strings import ELF, FILE_DELTA, ROOT, c_string, retail_bytes

WIDTH = {"lb": 1, "lbu": 1, "sb": 1, "lh": 2, "lhu": 2, "sh": 2, "lw": 4, "lwu": 4, "sw": 4, "lwc1": 4, "swc1": 4,
         "lwr": 4, "swr": 4, "ld": 8, "sd": 8, "ldr": 8, "sdr": 8, "lq": 16, "sq": 16, "lqc2": 16, "sqc2": 16}
OTHER_HALF = ("lwl", "swl", "ldl", "sdl")       # its lwr/ldr partner has the address of the whole value
BASE = re.compile(r"\((\w+)\)$")
ASSEMBLER = ("tools/binutils/mips-ps2-decompals-as", "-no-pad-sections", "-EL", "-march=5900", "-mabi=eabi", "-Iinclude", "-L")
LITERAL = re.compile(r"\$LC\d+$")
UNREFERENCED = os.path.join("doc", "evidence", "unreferenced_data.tsv")


class Unreferenced:
    """The listed strings of retail that nothing refers to."""

    def __init__(self, text, retail):
        self.rows, self.wrong, self.used = {}, [], set()    # rows: address -> (length, text, function)
        for line in text.splitlines()[1:]:
            fields = line.split("\t")
            try:
                address, length, string, function, reason = fields
                address, length = int(address, 16), int(length)
                expected = string.encode("ascii") + b"\0"
            except ValueError:
                self.wrong.append(f"not a row of five fields: {line}")
                continue
            if not string or not function or not reason:
                self.wrong.append(f"0x{address:08X}: the text, the function or the reason is missing")
            elif address in self.rows:
                self.wrong.append(f"0x{address:08X}: listed twice")
            elif length != len(expected) or retail_bytes(retail, address, length) != expected:
                self.wrong.append(f"0x{address:08X}: retail doesn't have this text, or the length isn't {len(expected)}")
            else:
                self.rows[address] = (length, string, function)

    def accepts(self, address, ours):
        """Whether these bytes of ours are zeros where retail has a listed string"""
        if any(ours):
            return False
        for start, (length, _, _) in self.rows.items():
            if start <= address and address + len(ours) <= start + (length + 3 & ~3):
                self.used.add(start)
                return True
        return False


unreferenced = Unreferenced("", b"")


def data_only(lines):
    """The compiler's assembly without the instructions, and without what is about their functions"""
    out, code = [], True
    for line in lines:
        word = line.split(None, 1)[0] if line.strip() else ""
        if word in (".text", ".data", ".rdata", ".section", ".sdata", ".bss", ".sbss"):
            code = word == ".text" or word == ".section" and "x" in "".join(re.findall(r'"(\w*)"', line))
        elif code or word in (".ent", ".end", ".frame", ".mask", ".fmask", ".loc", ".file"):
            continue
        out.append(line)
    return "".join(out)


@functools.cache
def rodata_pieces(unit):
    """[(start, end)] of the unit's own .rodata in retail (config/us/ssxdvd.yaml)"""
    rows = re.findall(r"^ *- \[0x([0-9A-Fa-f]+), *([.\w]+)(?:, *([^\]\s]+))?\]", open("config/us/ssxdvd.yaml").read(), re.M)
    return [(int(start, 16) + FILE_DELTA, int(after, 16) + FILE_DELTA)
            for (start, kind, name), (after, _, _) in zip(rows, rows[1:]) if kind == ".rodata" and name == unit]


def decimal(word):
    """The shortest decimal that gives the float with these bits, or None when they don't look like a float."""
    value, = struct.unpack("<f", struct.pack("<I", word))
    if not 1e-6 < abs(value) < 1e9:
        return None
    texts = (f"{value:.{digits}g}" for digits in range(1, 10))
    return next(text for text in texts if struct.unpack("<I", struct.pack("<f", float(text)))[0] == word)


def number(word):
    """A word as hex, and as a float when it looks like one."""
    text = decimal(word)
    return f"{text} (0x{word:08X})" if text else f"0x{word:X}"


@functools.cache
def expressions():
    """float bits -> the shortest product or quotient of two simple constants that gives them"""
    constants = {f"{n / 100:g}": n / 100 for n in range(1, 101)}
    constants.update({f"{n / 10:g}": n / 10 for n in range(1, 101)})
    constants.update({str(n): float(n) for n in (*range(1, 101), 120, 180, 255, 256, 360, 1000)})
    constants["3.14159265"] = 3.14159265
    single = {name: struct.unpack("<f", struct.pack("<f", v))[0] for name, v in constants.items()}
    out = {}
    for a, x in single.items():
        for b, y in single.items():
            for text, value in ((f"{a} * {b}", x * y), (f"{a} / {b}", x / y)):
                bits, = struct.unpack("<I", struct.pack("<f", value))
                if bits not in out or len(text) < len(out[bits]):
                    out[bits] = text
    return out


def hint(ours, theirs):
    """An expression for retail's float when ours is only a few units in the last place away, else nothing"""
    plain = decimal(theirs)
    if not 0 < abs(ours - theirs) <= 8 or plain is None:
        return ""
    # A short decimal is a literal of its own; only an odd one needs an expression.
    text = expressions().get(theirs & 0x7FFFFFFF) if len(plain.strip("-")) > 7 else None
    sign = "-" if theirs >> 31 else ""
    return f", {abs(ours - theirs)} unit(s) in the last place apart" + (f": {sign}{text}?" if text else "")


class Data:
    """The data sections of a compiled object, and where the objects in them end."""

    def __init__(self, obj, classes=frozenset(), unit=None):
        """unit: the entry of objdiff.json, for the borders of the literals that nothing refers to"""
        self.obj, self.unit = obj, unit
        self.elsewhere = {}                     # text of such a literal -> (retail's address of the object before it, its own)
        self.starts = {}                        # section -> offsets something refers to or a symbol starts at
        for section, found in obj.relocations.items():
            for at, (kind, where, offset) in found.items():
                # lwl, ldl, swl and sdl refer to the last byte of a value
                if kind == R_MIPS_32 or obj.word(section, at) >> 26 not in (0x22, 0x1A, 0x2A, 0x2C):
                    self.starts.setdefault(where, set()).add(offset)
        for name in classes.intersection(s[0][4:] for s in obj.symbols if s[0].startswith(("__ti", "__tf"))):
            for section, offset in self.strings(name):
                self.starts.setdefault(section, set()).add(offset)
        self.symbols = [s for s in obj.symbols if 0 < s[4] < 0xFF00 and s[3] < 3]
        for _, value, _, _, section in self.symbols:
            self.starts.setdefault(section, set()).add(value)

    def strings(self, text):
        """(section, offset) of every aligned string of the data sections that is exactly this text"""
        for section, (_, kind, flags, _, start, size, *_) in enumerate(self.obj.headers):
            if kind != 1 or not flags & 2 or flags & 4:             # SHT_PROGBITS, SHF_ALLOC and not SHF_EXECINSTR
                continue
            content = self.obj.data[start:start + size]
            found = content.find(text.encode() + b"\0")
            while found >= 0:
                if found % 4 == 0:
                    yield section, found
                found = content.find(text.encode() + b"\0", found + 1)

    @functools.cached_property
    def literals(self):
        """section -> sorted offsets of the compiler's literals ($LC labels), from its assembly without the instructions, which
        not every assembler knows. Only for a section that comes out like the object's, but for the pointers."""
        source = self.unit["base_path"] + ".s" if self.unit else ""
        if not os.path.exists(source):
            return {}
        with tempfile.TemporaryDirectory() as folder:
            path = os.path.join(folder, "literals.o")
            text, lines = data_only(open(source, encoding="latin-1")), path + ".s"
            open(lines, "w", encoding="latin-1").write(text)
            if subprocess.run([*ASSEMBLER, lines, "-o", path], capture_output=True).returncode:
                return {}
            labelled = Object(path)

        def content(obj, section, pointers):
            _, kind, flags, _, start, size, *_ = obj.headers[section]
            if kind != 1 or not flags & 2 or flags & 4:             # SHT_PROGBITS, SHF_ALLOC and not SHF_EXECINSTR
                return None
            found = bytearray(obj.data[start:start + size])
            for at in pointers:
                found[at:at + 4] = bytes(len(found[at:at + 4]))
            return flags & 1, found

        found = {}
        for name, value, _, _, section in labelled.symbols:
            if LITERAL.match(name) and 0 < section < 0xFF00:
                found.setdefault(section, set()).add(value)
        out = {}
        for theirs, offsets in found.items():
            same = []
            for i in range(len(self.obj.headers)):
                pointers = {*self.obj.relocations.get(i, ()), *self.obj.pointers.get(i, ())}
                made = content(labelled, theirs, pointers)
                if made and made[1] and content(self.obj, i, pointers) == made:
                    same.append(i)
            if len(same) == 1:
                out[same[0]] = sorted(offsets)
        return out

    def end_before_literals(self, section, offset, end, address, retail):
        """Where the object at an offset ends if only string literals that nothing refers to follow it up to `end`, and retail
        has each of them behind the object at address, in this order; else None"""
        labels = self.literals.get(section, [])
        inside = [label for label in labels if offset < label < end]
        if offset not in labels or not inside:
            return None
        pieces = [piece for piece in rodata_pieces(self.unit["name"]) if piece[0] <= address < piece[1]]
        if len(pieces) != 1:
            return None
        place, found = address + inside[0] - offset, {}
        for label, after in zip(inside, inside[1:] + [end]):
            ours = self.read(section, label, after - label)
            text = c_string(ours, 0, len(ours))
            if not text or any(ours[len(text):]):
                return None
            content = retail_bytes(retail, place, pieces[0][1] - place) or b""
            at = next((i for i in range(-place % 4, len(content), 4) if content.startswith(ours, i)), None)
            if at is None:
                return None
            found[text.decode("latin-1")] = address, place + at
            place += at + len(ours)
        self.elsewhere.update(found)
        return inside[0]

    def is_code(self, section):
        return bool(self.obj.headers[section][2] & 4)               # SHF_EXECINSTR

    def function(self, section, offset):
        """The name of the function that starts at an offset, or None"""
        found = (n for n, value, _, kind, where in self.obj.symbols if kind == 2 and (where, value) == (section, offset))
        return next(found, None)

    def symbol(self, section, offset):
        """(name, end) of the sized symbol that covers an offset, or (None, None)"""
        for name, value, size, _, where in self.symbols:
            if where == section and value <= offset < value + size:
                return name, value + size
        return None, None

    def end(self, section, offset):
        size = self.obj.headers[section][5]
        return min((s for s in self.starts[section] if s > offset), default=size)

    def read(self, section, offset, length):
        _, kind, _, _, start, size, *_ = self.obj.headers[section]
        length = max(0, min(length, size - offset))
        return bytes(length) if kind == 8 else self.obj.data[start + offset:start + offset + length]    # 8: .bss


def is_string(ours, theirs):
    """Whether both are one string and the zeros that pad it: check_strings.py's job."""
    a, b = c_string(ours, 0, len(ours)), c_string(theirs, 0, 4096)
    return a is not None and b is not None and len(ours) - len(a) <= 16 and not any(ours[len(a):])


def compare_address(name, addend, address):
    """(problems, doubts) for the address of a named symbol against retail's"""
    ours = match_rules._call_address(name) if name else None
    if ours is None:
        return [], [f"points to {name or 'the middle of a function'}, retail to 0x{address:08X}"]
    return ([] if ours + addend == address else [f"retail points to 0x{address:08X}, the C++ to {name}"]), []


def compare_pointer(data, section, offset, word, retail, seen):
    """(problems, doubts) for a pointer in our data against retail's word"""
    place = data.obj.relocations[section].get(offset)
    if place is None:                                               # defined in another object
        return compare_address(*data.obj.pointers[section][offset], word)
    if data.is_code(place[1]):
        return compare_address(data.function(*place[1:]), 0, word)
    return compare_object(data, place[1], place[2], word, retail, seen)


def compare_object(data, section, offset, address, retail, seen, width=None):
    """(problems, doubts) for the object at an offset of our section, or its first `width` bytes, against retail's at
    address"""
    if (section, offset, address, width) in seen:
        return [], []
    seen.add((section, offset, address, width))
    name, end = data.symbol(section, offset)
    if name and name.startswith("_vt$"):
        return [], []
    end = offset + width if width else end or data.end(section, offset)
    used = set(unreferenced.used)
    problems, doubts = compare_bytes(data, section, offset, end, address, retail, seen, name or width, width)
    if problems and not name and not width:
        border = data.end_before_literals(section, offset, end, address, retail)
        if border is not None:
            unreferenced.used = used
            return compare_bytes(data, section, offset, border, address, retail, seen, True, None, exact=True)
    return problems, doubts


def compare_bytes(data, section, offset, end, address, retail, seen, sized, width, exact=False):
    """compare_object, for our bytes up to `end`; sized: whether that is known to be the object's end; exact: compare strings too"""
    ours = data.read(section, offset, end - offset)
    theirs = retail_bytes(retail, address, len(ours))
    if not ours or theirs is None:
        return [], [f"0x{address:08X}: no bytes to compare"]
    if not width and not exact and is_string(ours, theirs):
        return [], []
    problems, doubts = [], []
    # Zeros at the end of unnamed data can be padding, which retail may have used for the next object.
    used = len(ours) if sized else max(len(ours.rstrip(b"\0")), 1)
    if len(ours) - used >= 8:
        used = len(ours) - 7
    pointers = data.obj.pointers.get(section, {})
    for i in range(0, len(ours), 4):
        a, b = ours[i:i + 4], theirs[i:i + 4]
        if offset + i in pointers and len(a) == 4:
            p, d = compare_pointer(data, section, offset + i, int.from_bytes(b, "little"), retail, seen)
            problems += [f"+0x{i:X}: {t}" for t in p]
            doubts += [f"+0x{i:X}: {t}" for t in d]
        elif a != b and not unreferenced.accepts(address + i, a):
            x, y = int.from_bytes(a, "little"), int.from_bytes(b, "little")
            padding = a[:max(0, used - i)] == b[:max(0, used - i)]
            text = f"0x{address + i:08X} (+0x{i:X}) is {number(y)}, the C++ has {number(x)}"
            if padding:
                doubts.append(text + " or it ends here")
            else:
                problems.append(text + hint(x, y))
    return problems, doubts


def is_indexed(rows, i, reg):
    """Whether the address register of a load was made by an addition, not by the `lui` of the address alone."""
    writes = (text.split(None, 1)[0] for text, _ in reversed(rows[:i]) if re.match(rf"\s*\w+\s+{reg}, ", text))
    return next(writes, "lui") != "lui"


def compare_function(left, right, data, code, retail):
    """(problems, doubts, references compared, rows without a counterpart) for one function (objdiff JSON symbols)"""
    problems, doubts, unpaired, count, seen = [], [], [], 0, set()
    rows = match_rules.rows(right)
    for i, theirs, ours in check_strings.paired_rows(left, right):
        instruction = right["instructions"][i].get("instruction")
        place = code.get(int(instruction.get("address", 0))) if instruction else None
        if place is None or "jtbl_" in theirs:
            continue
        op = ours.split()[0]
        if op in OTHER_HALF:
            continue
        address = check_strings.retail_address(theirs)
        if address is None or theirs.split()[0] != op:
            unpaired.append(f"`{ours}` has no counterpart: retail `{theirs}`")
            continue
        count += 1
        base = BASE.search(ours)
        if data.is_code(place[1]):
            problems += [f"`{ours}`: {p}" for p in compare_address(data.function(*place[1:]), 0, address)[0]]
            continue
        width = None if op not in WIDTH or is_indexed(rows, i, base[1]) else WIDTH[op]
        found = compare_object(data, place[1], place[2], address, retail, seen, width)
        problems += found[0]
        doubts += found[1]
    return problems, doubts, count, unpaired


def main():
    os.chdir(ROOT)
    if any(a.startswith("-") for a in sys.argv[1:]):
        sys.exit(__doc__)
    units = {u["name"]: u for u in match_rules.buildable(json.load(open("objdiff.json"))["units"]) if "base_path" in u}
    if set(sys.argv[1:]) - set(units):
        sys.exit("no such unit: " + ", ".join(sorted(set(sys.argv[1:]) - set(units))))
    chosen = [units[name] for name in sys.argv[1:] or units]
    missing = [u["name"] for u in chosen if not os.path.exists(u["base_path"])]
    if missing:
        sys.exit(f"{len(missing)} objects are missing (e.g. {missing[0]}): run ./configure.py -c --objects && ninja")

    global unreferenced
    retail = open(ELF, "rb").read()
    unreferenced = Unreferenced(open(UNREFERENCED, encoding="utf-8").read() if os.path.exists(UNREFERENCED) else "", retail)
    types = type_info.Retail(retail)
    classes = set(types.objects.values())       # the classes whose type info retail builds
    wrong, partial, by_hand, elsewhere = [], [], [], []
    functions = references = skipped = 0
    for unit in chosen:
        obj = Object(unit["base_path"])
        compiled = {name: section for name, _, size, kind, section in obj.symbols if kind == 2 and size and section}
        if not compiled:
            continue
        data = Data(obj, classes, unit)
        diff = check_strings.diff_unit(unit["name"])
        right = {s["name"]: s for s in diff["right"]["symbols"] if s.get("kind") == "SYMBOL_FUNCTION"}
        for left in diff["left"]["symbols"]:
            r = right.get(left["name"])
            if left.get("kind") != "SYMBOL_FUNCTION" or r is None or not r.get("instructions"):
                continue
            if types.address(left["name"]) in types.functions:
                continue
            functions += 1
            code = obj.relocations.get(compiled[left["name"]], {})
            problems, doubts, count, unpaired = compare_function(left, r, data, code, retail)
            references += count
            matched = (problems or doubts or unpaired) and match_rules.compare(left, r)[0]
            where = f"{unit['name']}: {left['name']}"
            if matched:
                doubts += unpaired
            else:
                skipped += len(unpaired)            # a partial's rows needn't line up
            if problems:
                (wrong if matched else partial).append((where, problems))
            if doubts:
                by_hand.append((where + ("" if matched else " (partial)"), doubts))
        elsewhere += [(unit["name"], *places, text) for text, places in data.elsewhere.items()]
    if elsewhere:
        print("Literals that nothing refers to, which retail has further on in the unit:")
    for unit, before, place, text in elsewhere:
        print(f'  {unit}: "{text}", ours behind the data at 0x{before:08X}, retail\'s at 0x{place:08X}')
    for title, found in (("WRONG DATA in matching functions:", wrong), ("Different data in partials:", partial),
                         ("Check by hand:", by_hand)):
        if found:
            print(title)
        for where, lines in found:
            print("\n".join([f"  {where}"] + [f"    {line}" for line in lines]))
    if unreferenced.used:
        print(f"Strings of retail that nothing refers to, accepted from {UNREFERENCED}:")
    for start in sorted(unreferenced.used):
        length, string, function = unreferenced.rows[start]
        print(f'  0x{start:08X}, {length} bytes, after the data of {function}: "{string}"')
    stale = [] if sys.argv[1:] else sorted(set(unreferenced.rows) - unreferenced.used)
    for start in stale:
        print(f"NO LONGER NEEDED: take 0x{start:08X} out of {UNREFERENCED}")
    for line in unreferenced.wrong:
        print(f"WRONG ROW in {UNREFERENCED}: {line}")
    print(f"{functions} compiled functions, {references} references to their own data compared, {skipped} in partials "
          "without a counterpart")
    print(f"{len(wrong)} matching function(s) with a wrong value, {len(partial)} partial(s) with a difference, "
          f"{len(by_hand)} to check by hand")
    return 1 if wrong or stale or unreferenced.wrong else 0


if __name__ == "__main__":
    sys.exit(main())
