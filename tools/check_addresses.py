#!/usr/bin/env python3
"""Check that every matching function uses retail's addresses: globals, their fields, and the functions it calls.

objdiff names what an instruction refers to, and match_rules.py accepts some different names, because most of retail's
data has no name of its own yet. So a store to the wrong global, or to the wrong field of one, can still be a MATCH. This
does what the linker would do: for every function that counts as Matching it puts the final address into each relocated
instruction of obj/current and compares the result with the word in the retail executable.

    python3 tools/check_addresses.py                 every unit
    python3 tools/check_addresses.py <unit> [...]    only these units (e.g. snd/cmn/ssysreal)

Run after `python3 configure.py -c --objects && ninja`. Exits non-zero if
  - an instruction gives another address than retail's, or
  - one of the unit's own variables is at two addresses in retail.
Listed and counted:
  - an instruction without a relocation that isn't retail's word;
  - not resolved: a symbol without an address in config/us/*symbol_addrs.txt or in its name (D_, func_, jtbl_XXXXXXXX), or a
    relocation this doesn't know. A type_info object (__ti<class>) has the address that retail's type-info functions give it;
  - the unit's own data (strings, constants, tables, statics) has no address of its own, so what is there is compared with what
    is at the address retail uses: the bytes a load reads, a whole string, at least one word. A difference is only listed,
    because the base of an array can point before it. check_data.py, check_strings.py and check_jumptables.py compare whole
    objects, and decide;
  - .bss that is laid out differently: it has no content to compare, only the distances between its variables.
  - partials: the addresses that differ in the instructions that are the same otherwise, by the offset in our code.
"""
import json, os, re, struct, sys
from collections import defaultdict

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import check_strings
import match_rules
import type_info
from check_jumptables import Object, signed
from check_strings import ELF, FILE_DELTA, GP, ROOT

R_26, R_HI16, R_LO16, R_GPREL16, R_LITERAL = 4, 5, 6, 7, 8
NAMES = {R_26: "call", R_HI16: "%hi", R_LO16: "%lo", R_GPREL16: "%gp_rel", R_LITERAL: "%gp_rel"}
PLACEHOLDER = re.compile(r"(?:(?:D|jtbl|lit)_|func_(?=[0-9A-F]{8}(?:__|$)))([0-9A-F]{8})(?:__\w*)?$")
ADDRESS_FILES = ("config/us/symbol_addrs.txt", "config/us/eac_symbol_addrs.txt", "config/us/sdk_symbol_addrs.txt",
                 "config/undefined_syms_auto.txt", "config/undefined_funcs_auto.txt")
_addresses = {}
_type_objects = {}
_retail_types = []


def retail_types():
    if not _retail_types:
        _retail_types.append(type_info.Retail())
    return _retail_types[0]


def type_object(name):
    """The address of a class's type_info object (__ti<class>), or None. No config file has them: it is the object that retail
    passes with the class's name string to the __rtti_ functions (tools/type_info.py)."""
    if not _type_objects:
        for address, class_name in retail_types().objects.items():
            _type_objects.setdefault("__ti" + class_name, set()).add(address)
    found = _type_objects.get(name, ())
    return next(iter(found)) if len(found) == 1 else None


def named_address(name):
    """The address of a symbol, from the config files, else from its placeholder name, or None. The files come first: an
    override called func_0017DF00__10cMovieNode has the address of the function it overrides in its name."""
    if not _addresses:
        for path in ADDRESS_FILES:
            for line in open(path):
                m = re.match(r"\s*(\S+)\s*=\s*0x([0-9A-Fa-f]+);", line)
                if m:
                    _addresses.setdefault(m[1], int(m[2], 16))
    if name.startswith("__ti") and name not in _addresses:
        return type_object(name)
    m = PLACEHOLDER.match(name)
    return _addresses.get(name, int(m[1], 16) if m else None)


class Code:
    """The relocations of an object's code sections, with addends, and what they refer to."""

    def __init__(self, obj):
        self.obj = obj
        self.functions = [(s, v, size, n) for n, v, size, kind, s in obj.symbols
                          if kind == 2 and size and 0 < s < 0xFF00]
        self.places = {}                    # (section, offset) -> (type, symbol index, addend)
        self.high_of = {}                   # (section, offset) of a %lo -> offset of its %hi
        for _, kind, _, _, off, size, _, target, _, _ in obj.headers:
            if kind == 9 and obj.headers[target][2] & 4:            # SHT_REL of an executable section
                self._read(target, off, size)
        for section, start, size, _ in self.functions:
            self._pair_halves(section, start, size)

    def _read(self, target, off, size):
        waiting, high = defaultdict(list), {}
        for p in range(off, off + size, 8):
            offset, info = struct.unpack_from("<II", self.obj.data, p)
            kind, symbol = info & 0xFF, info >> 8
            word = self.obj.word(target, offset)
            if kind == R_HI16:                                      # its low half is in the next R_MIPS_LO16
                high[symbol] = (word & 0xFFFF) << 16
                waiting[symbol].append(offset)
                self.places[target, offset] = kind, symbol, high[symbol]
            elif kind == R_LO16:
                low = signed(word & 0xFFFF)
                for place in waiting.pop(symbol, ()):
                    self.places[target, place] = R_HI16, symbol, self.places[target, place][2] + low
                self.places[target, offset] = kind, symbol, high.get(symbol, 0) + low
            elif kind == R_26:
                self.places[target, offset] = kind, symbol, (word & 0x3FFFFFF) << 2
            else:
                self.places[target, offset] = kind, symbol, signed(word & 0xFFFF)

    def _pair_halves(self, section, start, size):
        """Give each %lo of a function its %hi. All of a unit's own data has one symbol, so a function that takes the addresses of
        two of its variables has several %hi for it, in any order. The %hi is one of the same address (the assembler puts every
        %hi's relocation before a %lo of its address, so _read knows a %hi's whole address). If there is none, because the code
        adds a field's offset to the %hi of another, it's the one the base register got last, or else the last one before."""
        highs = [i for i in range(start, start + size, 4) if self.places.get((section, i), (None,))[0] == R_HI16]
        holds = {}                                  # register -> offset of the last `lui` with a %hi into it
        for offset in range(start, start + size, 4):
            kind, symbol, _ = self.places.get((section, offset), (None, None, None))
            word = self.obj.word(section, offset)
            if kind == R_HI16:
                holds[word >> 16 & 31] = offset
            if kind != R_LO16:
                continue
            low = signed(word & 0xFFFF)
            mine = [i for i in highs if self.places[section, i][1] == symbol]
            same = [i for i in mine if (self.places[section, i][2] - low) & 0xFFFF == 0] or mine
            if same:
                held = holds.get(word >> 21 & 31)
                place = held if held in same else ([i for i in same if i < offset] or same)[-1]
                self.high_of[section, offset] = place
                self.places[section, offset] = kind, symbol, ((self.obj.word(section, place) & 0xFFFF) << 16) + low

    def resolve(self, symbol, addend):
        """(address or None, text, (section, offset) when it is the unit's own unnamed data)"""
        name, value, _, _, section = self.obj.symbols[symbol]
        more = f"+0x{addend:X}" if addend > 0 else f"-0x{-addend:X}" if addend else ""
        if name:
            address = named_address(name)
            if address is not None:
                return address + addend, name + more, None
        if not 0 < section < 0xFF00:
            return None, name + more, None
        value += addend
        if self.obj.headers[section][2] & 4:                        # code: from the start of the function it is in
            for where, start, size, function in self.functions:
                if where == section and start <= value < start + size and named_address(function) is not None:
                    return named_address(function) + value - start, function, None
            return None, f"code +0x{value:X}", None
        return None, f"{name or 'own data'}+0x{value:X}", (section, value)

    def pointer(self, name, addend):
        """The address of a pointer in the data, or None if it is to the unit's own data"""
        address = named_address(name)
        if address is not None:
            return address + addend
        symbol = next((i for i, s in enumerate(self.obj.symbols) if s[0] == name and 0 < s[4] < 0xFF00), None)
        return self.resolve(symbol, addend)[0] if symbol is not None else None


def retail_address(kind, word, high):
    """The address retail's instruction gives; high is the immediate of the `lui` before it"""
    if kind == R_26:
        return (word & 0x3FFFFFF) << 2
    if kind in (R_GPREL16, R_LITERAL):
        return GP + signed(word & 0xFFFF)
    return ((word & 0xFFFF) << 16) if kind == R_HI16 else (high << 16) + signed(word & 0xFFFF)


def linked(kind, word, address):
    """The instruction with the final address in it"""
    if kind == R_26:
        return word & 0xFC000000 | address >> 2 & 0x3FFFFFF
    value = {R_HI16: address + 0x8000 >> 16, R_LO16: address}.get(kind, address - GP)
    return word & 0xFFFF0000 | value & 0xFFFF


def paired_rows(left, right):
    """[(our offset, retail's offset)] of the instructions objdiff puts on one row. Its addresses count from the section."""
    def offsets(symbol):
        found = [r.get("instruction") for r in symbol.get("instructions", [])]
        found = [int(i.get("address", 0)) if i else None for i in found]
        first = next((a for a in found if a is not None), 0)
        return [a if a is None else a - first for a in found]
    return [(b, a) for a, b in zip(offsets(left), offsets(right)) if a is not None and b is not None]


def check_function(code, place, base, retail, rows=None):
    """[(kind of finding, offset, text, detail)] for one function: place is (section, start, size), base its address, rows a
    partial's paired_rows: only the relocated instructions that are the same as retail's but for the address are compared"""
    section, start, size = place
    found, theirs_at = [], dict(rows or ((i, i) for i in range(0, size, 4)))
    for offset, there in theirs_at.items():
        theirs, = struct.unpack_from("<I", retail, base + there - FILE_DELTA)
        if rows and ((section, start + offset) not in code.places
                     or code.obj.word(section, start + offset) >> 26 != theirs >> 26
                     or theirs >> 26 not in (2, 3) and code.obj.word(section, start + offset) >> 16 != theirs >> 16):
            continue
        ours = code.obj.word(section, start + offset)
        if (section, start + offset) not in code.places:
            if ours != theirs:
                found.append(("word", offset, f"0x{ours:08X}, retail 0x{theirs:08X}", None))
            continue
        kind, symbol, addend = code.places[section, start + offset]
        if kind not in NAMES:
            found.append(("unresolved", offset, f"relocation type {kind}", None))
            continue
        high = 0
        if kind == R_LO16:                                          # retail's half is where our %hi of this %lo is
            place = code.high_of.get((section, start + offset), -1)
            if theirs_at.get(place - start) is not None:
                half, = struct.unpack_from("<I", retail, base + theirs_at[place - start] - FILE_DELTA)
                high = half & 0xFFFF if half >> 16 == code.obj.word(section, place) >> 16 else 0
        address, text, own = code.resolve(symbol, addend)
        goal = retail_address(kind, theirs, high)
        if own:
            found.append(("own", offset, text, (own, goal, kind)))
        elif address is None:
            found.append(("unresolved", offset, f"{NAMES[kind]} {text}, retail 0x{goal:08X}", None))
        elif kind == R_26 and text.startswith("__tf") and retail_types().functions.get(goal) == text[4:]:
            continue                                # another copy of the same class's type-info function
        elif linked(kind, ours, address) != theirs:
            shown = f"lui 0x{goal >> 16:X}" if kind == R_HI16 else f"0x{goal:08X}"
            found.append(("wrong", offset, f"{NAMES[kind]} {text} = 0x{address:08X}, retail {shown}", None))
    return found


LOADS = {0x20: 1, 0x24: 1, 0x1A: 1, 0x22: 1, 0x21: 2, 0x25: 2, 0x23: 4, 0x27: 4, 0x31: 4, 0x37: 8, 0x1E: 16}       # opcode -> bytes read


def same_content(code, place, there, word, retail):
    """Whether the unit's own data at (section, offset) starts like retail's at the address its code uses: what a load reads,
    a whole string, at least one word. Pointers are compared by address. None if one of the two can't be read."""
    section, offset = place
    obj = code.obj
    kind, start, size = obj.headers[section][1], obj.headers[section][4], obj.headers[section][5]
    ours = bytes(size) if kind == 8 else obj.data[start:start + size]                   # SHT_NOBITS
    if not 0 <= offset < size:
        return None
    length = LOADS.get(word >> 26)
    if length is None:
        text = check_strings.c_string(ours, offset)
        length = max(4, len(text or b"") + 1)
    length = min(length, size - offset)
    theirs = check_strings.retail_bytes(retail, there, length)
    if theirs is None:
        return None
    pointers = obj.pointers.get(section, {})
    for i in range(0, length, 4):
        if offset + i in pointers and length - i >= 4:
            address = code.pointer(*pointers[offset + i])
            if address is not None and address != struct.unpack_from("<I", theirs, i)[0]:
                return False
        elif ours[offset + i:offset + min(i + 4, length)] != theirs[i:i + 4]:
            return False
    return True


def check_unit(unit, retail, lists):
    """Adds one unit's findings to lists; returns its numbers of (matching functions, relocations, references to own data)"""
    obj = Object(unit["base_path"])
    places = {n: (s, v, size) for n, v, size, kind, s in obj.symbols if kind == 2 and size and 0 < s < 0xFF00}
    if not places:
        return 0, 0, 0
    code, diff = Code(obj), check_strings.diff_unit(unit["name"])
    right = {s["name"]: s for s in diff["right"]["symbols"] if s.get("kind") == "SYMBOL_FUNCTION"}
    proved = type_info.check_unit(retail_types(), diff, unit["base_path"])
    functions = references = own = 0
    met = defaultdict(set)                          # the unit's own (section, offset) -> {(retail's address, function)}
    for left in diff["left"]["symbols"]:
        name = left["name"]
        r = right.get(name)
        if left.get("kind") != "SYMBOL_FUNCTION" or r is None or not r.get("instructions") or name not in places:
            continue
        if not (match_rules.compare(left, r)[0] or proved.get(name) == []):
            base = named_address(name)
            found = check_function(code, places[name], base, retail, paired_rows(left, r)) if base else []
            lines = [f"+0x{offset:X}: {text}" for kind, offset, text, _ in found if kind == "wrong"]
            if lines:
                lists["partial"].append((f"{unit['name']}: {name}", lines))
            continue
        functions += 1
        where, base = f"{unit['name']}: {name}", named_address(name)
        if base is None:
            lists["unresolved"].append((where, ["the function's own address isn't known"]))
            continue
        section, start, size = places[name]
        references += sum((section, start + i) in code.places for i in range(0, size, 4))
        lines = defaultdict(list)
        for kind, offset, text, detail in check_function(code, places[name], base, retail):
            if kind == "own":
                place, there, half = detail
                own += 1
                if half == R_HI16:                  # half an address: its %lo has the whole one
                    continue
                met[place].add((there, name))
                same = same_content(code, place, there, obj.word(section, start + offset), retail)
                if same:
                    continue
                kind = "unresolved" if same is None else "content"
                text += f", retail 0x{there:08X}" + (" (can't be read)" if same is None else "")
            lines[kind].append(f"0x{base + offset:08X} (+0x{offset:X}): {text}")
        for kind, found in lines.items():
            lists[kind].append((where, found))

    distances = defaultdict(lambda: defaultdict(set))
    for (section, offset), seen in sorted(met.items()):
        kind, flags = obj.headers[section][1:3]
        shown = [f"0x{address:08X} in {name}" for address, name in sorted(seen)]
        if len({address for address, _ in seen}) > 1:           # retail can have the same constant twice, not a variable
            where = f"{unit['name']}: own data, section {section}+0x{offset:X}"
            lists["twice" if flags & 1 else "content"].append((where, shown))
        elif kind == 8:
            distances[section][min(seen)[0] - offset].add(f"+0x{offset:X} is {shown[0]}")
    for section, found in distances.items():
        if len(found) > 1:
            lists["layout"].append((f"{unit['name']}: section {section}", sorted(set().union(*found.values()))))
    return functions, references, own


def main():
    os.chdir(ROOT)
    args = sys.argv[1:]
    if any(a.startswith("-") for a in args):
        sys.exit(__doc__)
    units = {u["name"]: u for u in match_rules.buildable(json.load(open("objdiff.json"))["units"]) if "base_path" in u}
    if set(args) - set(units):
        sys.exit("no such unit: " + ", ".join(sorted(set(args) - set(units))))
    chosen = [units[name] for name in args or units]
    missing = [u["name"] for u in chosen if not os.path.exists(u["base_path"])]
    if missing:
        sys.exit(f"{len(missing)} objects are missing (e.g. {missing[0]}): run ./configure.py -c --objects && ninja")

    retail = open(ELF, "rb").read()
    titles = {"wrong": "WRONG ADDRESS in matching functions:", "twice": "WRONG: one variable of ours, two addresses in retail:",
              "partial": "Different addresses in partials (their rows may be paired wrongly):",
              "word": "Other differences from retail's words:", "unresolved": "Not resolved:",
              "content": "Own data that isn't what retail has there (check by hand):",
              "layout": "Own .bss that is laid out differently (check by hand):"}
    lists = {kind: [] for kind in titles}
    functions, references, own = (sum(n) for n in zip((0, 0, 0), *(check_unit(u, retail, lists) for u in chosen)))
    for kind, title in titles.items():
        if lists[kind]:
            print(title)
        for where, lines in lists[kind]:
            print("\n".join([f"  {where}"] + [f"    {line}" for line in lines]))
    count = {kind: sum(len(lines) for _, lines in found) for kind, found in lists.items()}
    print(f"{functions} matching functions, {references} relocated instructions, {own} of them to the units' own data")
    print(f"{count['wrong']} wrong address(es) in {len(lists['wrong'])} function(s), {len(lists['twice'])} variable(s) at two "
          f"addresses; {count['unresolved']} not resolved, {count['word']} other different word(s)")
    print(f"check by hand: {count['content']} own data, {len(lists['layout'])} .bss section(s), {count['partial']} address(es) in "
          f"{len(lists['partial'])} partial(s)")
    return 1 if lists["wrong"] or lists["twice"] else 0


if __name__ == "__main__":
    sys.exit(main())
