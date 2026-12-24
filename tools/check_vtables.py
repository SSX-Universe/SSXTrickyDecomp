#!/usr/bin/env python3
"""Check the vtables of the compiled code against retail's, slot by slot.

A virtual function declared in the wrong place, or a missing one, moves the slots after it. Its body still matches under its
own name, so check_func.py doesn't see it; only the calls through the table go wrong. For every vtable that an object in
obj/current emits, this finds retail's table of that class and compares:
  - the type info in the first entry, and that entry's offset to the start of the object (a second base's table has one);
  - each slot's function, by address, and its `this` adjustment;
  - the number of slots.
Retail's table is the one that a matching constructor or destructor of the same unit stores, or else the one whose first entry
is the class's type info (tools/type_info.py reads the class from retail's bytes). Retail has a table in every object file
that needs one when the class has no key function: then the closest of them counts. If neither gives a table, a matching
constructor or destructor of any other unit does: the class can have a name of our own.

    python3 tools/check_vtables.py                 every unit
    python3 tools/check_vtables.py <unit> [...]    only these units (e.g. sound/bxaudio)
    add --write to write the list as it should be, --list to print every table that was compared, --missing to print the classes whose table retail has and we don't emit

Run after `python3 configure.py -c --objects && ninja` (it reads obj/current).
Where a slot is wrong because the base class lacks a virtual, the base's declaration gets fixed, not a stub added in the derived
class.

doc/evidence/vtables_known.tsv lists the wrong slots there still are, one line per table, each as the slot and our function in it: its
address, or its name if it has none. Slot 0 is the first function after the type info. Tables that can't be found in retail have a
line with the reason. The list can only shrink. Exits non-zero if
  - a slot is wrong that isn't in the list, or is still wrong with another function than the list says. A function of ours that
    exists nowhere is wrong too when retail's has a name: an override with other arguments than its base's looks like that;
  - a table can't be found in retail and has no line, for example because its class was renamed;
  - a line is out of date: its slot is right now, or its table is found, or no longer emitted (only in a run over every unit);
  - with --base <commit>, the list has a slot or a "not found" line that the list of that commit doesn't have. If that commit has
    no list, the change has to be the one that adds it; the growth isn't checked then, and a line says so.
Only printed:
  - unnamed: retail's function has no name in symbol_addrs.txt, and ours has a name without an address;
  - copy: retail's function has no name, and the same instructions as ours at another address.

It can't see:
  - a class whose vtable no unit of ours emits, because its key function is still INCLUDE_ASM or nothing constructs it
    (--missing lists them): its virtuals can be in any order, and calls through it are only checked by objdiff's offsets;
  - a second declaration of a class, cut down for one unit, unless that unit emits the table;
  - what a slot's function takes or returns, when it's an override that is right by address.
"""
import collections, json, os, re, subprocess, sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import check_strings
import match_rules
import type_info
from check_data import Data
from check_jumptables import Object
from check_strings import DATA, ELF, ROOT

KNOWN = os.path.join("doc", "evidence", "vtables_known.tsv")
ALIAS = {"__pure_virtual": "cxxabi____pure_virtual"}
Table = collections.namedtuple("Table", "unit name start slots")     # start: (delta, class); slots: [(delta, index, name)]


def half(x):
    return x - 0x10000 if x & 0x8000 else x


class Retail(type_info.Retail):
    """Retail's vtables: {class string: [address]}, and how to read one."""

    def __init__(self, units):
        super().__init__()
        self.names = {a: n for n, a in reversed(self.syms.items())}
        self.tables = collections.defaultdict(list)
        for a in range(DATA[0] + 4 & ~7, DATA[1] - 8, 4):
            if self.word(a + 4) in self.functions and not self.word(a) >> 16:
                self.tables[self.functions[self.word(a + 4)]].append(a)
        self.sizes = {}
        for unit in units:
            for name, _, size, kind, _ in Object(os.path.join(ROOT, unit["target_path"])).symbols:
                address = self.syms.get(name) or match_rules._call_address(name) if kind == 2 else None
                if address and size:
                    self.sizes[address] = size

    def slots(self, table):
        """[(delta, index, function)] after the first entry, up to the next table or anything that isn't a slot"""
        out, a = [], table + 8
        while a + 8 <= DATA[1]:
            low, function = self.word(a), self.word(a + 4)
            if function not in self.sizes or function in self.functions:      # a jump table points into functions
                break
            out.append((half(low & 0xFFFF), low >> 16, function))
            a += 8
        return out

    def same_code(self, a, b):
        size = self.sizes.get(a)
        return bool(size) and size == self.sizes.get(b) and all(self.word(a + i) == self.word(b + i) for i in range(0, size, 4))


def compiled_tables(unit, obj):
    data, out = Data(obj), []
    starts = {(section, value) for name, value, _, _, section in obj.symbols if name.startswith("_vt$")}
    for name, value, _, _, section in obj.symbols:
        if not name.startswith("_vt$") or not 0 < section < 0xFF00:
            continue
        entries, at = [], value
        while (section, at) not in starts or at == value:
            pointer = obj.pointers.get(section, {}).get(at + 4)
            if at != value and (pointer is None or at in obj.relocations.get(section, {})):
                break       # the first word of a slot is two offsets; a jump table behind the vtable has pointers there too
            place = obj.relocations.get(section, {}).get(at + 4)
            target = (data.function(*place[1:]) if place else None) or (pointer[0] if pointer else "")
            low = obj.word(section, at)
            entries.append((half(low & 0xFFFF), low >> 16, target))
            at += 8
        if len(entries) > 1:
            out.append(Table(unit, name, (entries[0][0], entries[0][2]), entries[1:]))
    return out


def stores(unit):
    """{vtable symbol: addresses that retail has in its place} from the unit's matching functions"""
    out = collections.defaultdict(collections.Counter)
    diff = check_strings.diff_unit(unit)
    right = {s["name"]: s for s in diff["right"]["symbols"] if s.get("kind") == "SYMBOL_FUNCTION"}
    for left in diff["left"]["symbols"]:
        r = right.get(left["name"])
        if left.get("kind") != "SYMBOL_FUNCTION" or r is None or not r.get("instructions"):
            continue
        if not any("%lo(_vt$" in b for b, _ in match_rules.rows(r)) or not match_rules.compare(left, r)[0]:
            continue
        for _, theirs, ours in check_strings.paired_rows(left, r):
            m = re.search(r"%lo\((_vt\$[^)+]*)\)", ours)
            address = check_strings.retail_address(theirs) if m else None
            if address is not None:
                out[m.group(1)][address] += 1
    return out


def stores_elsewhere(name, unit, units, cache):
    """The addresses that retail has in the place of a vtable in the matching functions of the other units"""
    found = set()
    for other, u in units.items():
        if other == unit or not os.path.exists(u["base_path"]) or all(s[0] != name for s in Object(u["base_path"]).symbols):
            continue
        if other not in cache:
            cache[other] = stores(other)
        found.update(cache[other].get(name, ()))
    return sorted(found)


def compare(table, address, retail):
    """({"slot:address of ours": what is wrong}, listed) for one compiled table against retail's at an address"""
    wrong, listed = {}, []
    theirs = retail.slots(address)
    delta = half(retail.word(address) & 0xFFFF)
    if table.start[0] != delta:
        wrong[f"offset:{table.start[0]}"] = f"offset to the start of the object {table.start[0]}, retail {delta}"
    cls = retail.functions.get(retail.word(address + 4))
    if table.start[1].startswith("__tf") and cls != table.start[1][4:]:
        wrong[f"type:{table.start[1][4:]}"] = f"type info of {table.start[1][4:]}, retail's of {cls}"
    for i, (ours, retails) in enumerate(zip(table.slots, theirs)):
        name, function = ALIAS.get(ours[2], ours[2]), retails[2]
        shown = retail.names.get(function)
        a = retail.syms.get(name) or match_rules._call_address(name)      # an override can have its base's func_ name
        key = f"{i}:{a:08X}" if a else f"{i}:{name}"
        if ours[:2] != retails[:2]:
            wrong[key] = f"slot {i}: {name} has `this` adjustment {ours[:2]}, retail {retails[:2]}"
        if a == function:
            continue
        if a is None:
            if shown:                                               # an override whose arguments differ, or a wrong name
                text = f"slot {i}: no function has the name {name}, retail has {shown} (0x{function:08X})"
                wrong[key] = "\n    ".join(filter(None, (wrong.get(key), text)))
            else:
                listed.append(f"slot {i}: unnamed: {name}, retail 0x{function:08X}")
        elif not shown and retail.same_code(a, function):
            listed.append(f"slot {i}: copy: {name}, retail 0x{function:08X}")
        else:
            text = f"slot {i}: {name}, retail has {shown or 'an unnamed function'} (0x{function:08X})"
            wrong[key] = "\n    ".join(filter(None, (wrong.get(key), text)))
    if len(table.slots) != len(theirs):
        more = [retail.names.get(f, f"0x{f:08X}") for _, _, f in theirs[len(table.slots):]]
        less = [n for _, _, n in table.slots[len(theirs):]]
        wrong[f"length:{len(table.slots)}"] = f"{len(table.slots)} slots, retail {len(theirs)}: also {', '.join((more or less)[:6])}"
    return wrong, listed


def known_tables(text):
    """({table: its known wrong slots}, {table: why retail's isn't found}, {table: owner}) from the text of the list"""
    wrong, lost, owners = {}, {}, {}
    for line in text.splitlines()[1:]:
        name, slots, owner, reason = line.split("\t")
        owners[name] = owner
        if slots == "not found":
            lost[name] = reason
        else:
            wrong[name] = set(slots.split(" "))
    return wrong, lost, owners


def read_known():
    return known_tables(open(KNOWN, encoding="utf-8").read() if os.path.exists(KNOWN) else "")


def git(*args):
    """What a git command prints, or None if it fails"""
    res = subprocess.run(["git", *args], capture_output=True, text=True)
    return res.stdout if res.returncode == 0 else None


def order(keys):
    return sorted(keys, key=lambda k: (not k[0].isdigit(), int(k.split(":")[0]) if k[0].isdigit() else 0, k))


def write_known(problems, absent, lost, owners):
    rows = [(n, " ".join(order(w)), owners.get(n, "?"), "") for n, w in sorted(problems.items()) if w]
    rows += [(n, "not found", owners.get(n, "?"), lost.get(n, "?")) for n in sorted(absent)]
    with open(KNOWN, "w", encoding="utf-8", newline="\n") as fh:
        fh.writelines("\t".join(row) + "\n" for row in [("vtable", "wrong slots, with our function", "owner", "reason"), *rows])


def summary(units):
    """(tables that differ from retail, all the tables that can be compared): the list, and what the objects emit"""
    wrong, lost, _ = read_known()
    names = {s[0] for u in units if os.path.exists(u.get("base_path", ""))
             for s in Object(u["base_path"]).symbols if s[0].startswith("_vt$") and 0 < s[4] < 0xFF00}
    return len(wrong), len(names - set(lost))


def main():
    os.chdir(ROOT)
    args = sys.argv[1:]
    base = args.pop(args.index("--base") + 1) if "--base" in args[:-1] else None
    options = {a for a in args if a.startswith("-")}
    chosen = [a for a in args if a not in options]
    if options - {"--list", "--missing", "--write", "--base"} or ("--base" in options) != bool(base) or "--write" in options and chosen:
        sys.exit(__doc__)
    every = json.load(open("objdiff.json"))["units"]
    units = {u["name"]: u for u in every if "base_path" in u and not u.get("metadata", {}).get("not_built")}
    if set(chosen) - set(units):
        sys.exit("no such unit: " + ", ".join(sorted(set(chosen) - set(units))))
    missing = [n for n in chosen or units if not os.path.exists(units[n]["base_path"])]
    if missing:
        sys.exit(f"{len(missing)} objects are missing (e.g. {missing[0]}): run ./configure.py -c --objects && ninja")
    retail = Retail(every)
    known, lost, owners = read_known()
    problems, names, absent = {}, {}, {}        # {table: {slot: text}}, {(table, lines): units}, {table: units}
    where, emitted, cache = {}, set(), {}
    count = slots = 0
    for unit in chosen or units:
        tables = compiled_tables(unit, Object(units[unit]["base_path"]))
        if not tables:
            continue
        stored = stores(unit)
        for table in tables:
            cls = table.name.split("$")[1]                          # _vt$<class>, or _vt$<class>$<second base>
            emitted.add(cls)
            exact = list(stored.get(table.name, ()))
            named = [a for a in [retail.syms.get(table.name)] if a]
            places = exact or named or [a for a in retail.tables.get(cls, []) if half(retail.word(a) & 0xFFFF) == table.start[0]]
            if not places:
                places = exact = stores_elsewhere(table.name, unit, units, cache)
            if not places:
                absent.setdefault(table.name, []).append(unit)
                continue
            found = [(compare(table, a, retail), a) for a in places]
            if exact:                                               # every address a constructor stores must be right
                (wrong, listed), address = max(found, key=lambda f: len(f[0][0]))
            else:
                (wrong, listed), address = min(found, key=lambda f: (len(f[0][0]), len(f[0][1])))
            count += 1
            slots += len(table.slots)
            where.setdefault(table.name, (address, []))[1].append(unit)
            problems.setdefault(table.name, {}).update(wrong)
            if listed:
                names.setdefault((table.name, tuple(listed)), []).append(unit)
            if "--list" in options:
                print(f"{unit}: {table.name} = 0x{address:08X}, {len(table.slots)} slots" + ("" if exact else " (type info)"))

    def show(title, found):
        if found:
            print(title)
        for name, lines, place in found:
            print("\n".join([f"  {name}  [{', '.join(place[:6])}{', ...' if len(place) > 6 else ''}]"] + [f"    {x}" for x in lines]))

    def at(name):
        return f"{name} (0x{where[name][0]:08X})"

    new = {n: {k: v for k, v in w.items() if k not in known.get(n, ())} for n, w in problems.items()}
    old = {n: {k: v for k, v in w.items() if k in known.get(n, ())} for n, w in problems.items()}
    show("Only names differ:", [(at(n), lines, u) for (n, lines), u in sorted(names.items())])
    show("Known, not found in retail:", [(n, [lost[n]], u) for n, u in sorted(absent.items()) if n in lost])
    unlisted = {n: u for n, u in absent.items() if n not in lost}
    show("NOT FOUND in retail, and not in the list:", [(n, [], u) for n, u in sorted(unlisted.items())])
    show("Known wrong slots:", [(at(n), w.values(), where[n][1]) for n, w in sorted(old.items()) if w])
    show("WRONG:", [(at(n), w.values(), where[n][1]) for n, w in sorted(new.items()) if w])
    fixed = {} if chosen else {n: k - set(problems.get(n, ())) for n, k in known.items()}
    fixed = {n: k for n, k in fixed.items() if k}
    if not chosen:
        fixed.update({n: {"not found"} for n in lost if n not in absent})
    if fixed:
        print(f"Right now, or no longer emitted: take them out of {KNOWN}")
    for name, k in sorted(fixed.items()):
        print(f"  {name}: {' '.join(order(k))}")
    grown, unchecked = {}, False
    if base:
        text = git("show", f"{base}:{KNOWN.replace(os.sep, '/')}")
        if text is not None:
            before, before_lost, _ = known_tables(text)
            grown = {n: k - before.get(n, set()) for n, k in known.items() if k - before.get(n, set())}
            grown.update({n: {"not found"} for n in lost if n not in before_lost})
        elif git("rev-parse", "--verify", f"{base}^{{commit}}") is None or not os.path.exists(KNOWN):
            unchecked = True
            print(f"NOT CHECKED: whether the list grew: {base} has no list, and this change doesn't add one")
        else:
            print(f"{base} has no list: this change adds it, so its {sum(map(len, known.values()))} slots aren't compared with anything")
    for name, k in sorted(grown.items()):
        print(f"GROWN: {name}: {' '.join(order(k))} isn't in the list of {base}, which can only shrink")
    if "--write" in options:
        write_known(problems, absent, lost, owners)
    unseen = sorted(set(retail.tables) - emitted) if not chosen else []
    if "--missing" in options:
        print("Classes whose vtable is in retail and in none of our objects:")
        for cls in unseen:
            print(f"  {cls}: {', '.join(f'0x{a:08X} ({len(retail.slots(a))} slots)' for a in retail.tables[cls])}")
    bad = sum(1 for w in new.values() if w)
    print(f"{len(problems)} vtables compared, {count} times with {slots} slots; {bad} with a wrong slot that isn't known, "
          f"{sum(1 for w in old.values() if w)} with {sum(map(len, old.values()))} known ones, {len(fixed)} to take out of the list, "
          f"{len(absent)} not found in retail"
          + (f"; {len(unseen)} classes with a vtable that we don't emit" if unseen else ""))
    return 1 if bad or fixed or grown or unlisted or unchecked else 0


if __name__ == "__main__":
    sys.exit(main())
