#!/usr/bin/env python3
"""Compare two MATCHING.md reports:

    python3 tools/funcs_lost.py <base MATCHING.md> <new MATCHING.md> [<base symbol_addrs.txt> <new symbol_addrs.txt>]
    python3 tools/funcs_lost.py --self-test

Prints DROP <file> <before> <after> for a file whose Matching count went down, LOST-MATCH <function> for a
function that was Matching and is now Partial, LOST-COPY for a copy the compiler wrote (tools/inline_copies.py) that isn't
matched any more, and the Matching functions whose name no longer appears
(usually a rename or a file move: check them by hand). Units the new report lists as "not built" (EA libraries on a
machine without Wine, see matching_report.py) are left out of the comparison. Used by tools/verify_change.sh.

With the two symbol files, each from the same commit as its report, matches that moved to another file don't count as a
drop: "moved: N matches from <file> to <file>". A match moved only if the new report has a Matching function at the same
retail address; its name isn't used, because a split may rename it, and an override has another function's address in
its name. A name with no address, or with more than one, is never taken as moved. A match that moved into a file doesn't
hide one that the file lost, and a file whose matches are all gone is a DROP too.
"""
import collections, json, os, re, subprocess, sys, tempfile

OBJDIFF = os.path.join(os.path.dirname(os.path.abspath(__file__)), "objdiff", "objdiff-cli-linux-x86_64")


def parse(path, skip=()):
    """({function: status}, {file: [its Matching functions]})"""
    funcs, files, unit = {}, {}, None
    for l in open(path, encoding="utf-8"):
        m = re.match(r"^### `([^`]+)`", l)
        if m:
            unit = m.group(1) if m.group(1) not in skip else None
            continue
        m = re.match(r"^\| `([^`]+)` \| (Matching|Partial)\b", l)
        if m and unit:
            funcs[m.group(1)] = m.group(2)
            if m.group(2) == "Matching":
                files.setdefault(unit, []).append(m.group(1))
    return funcs, files


def demangle(names):
    """{symbol: its name in MATCHING.md}: objdiff's own demangling, of an object that has these symbols"""
    with tempfile.TemporaryDirectory() as tmp:
        source, obj, out = (os.path.join(tmp, f) for f in ("names.s", "names.o", "names.json"))
        with open(source, "w") as fh:
            fh.write(".text\n" + "".join(f'.globl "{n}"\n.type "{n}",@function\n"{n}": nop\n.size "{n}",4\n' for n in names))
        for command in (["mips-linux-gnu-as", "-EL", "-mips3", "-o", obj, source],
                        [OBJDIFF, "diff", "-1", obj, "-2", obj, "-o", out, "--format", "json"]):
            run = subprocess.run(command, capture_output=True, text=True)
            if run.returncode:
                sys.exit(f"{command[0]} failed: {run.stderr or run.stdout}")
        symbols = json.load(open(out))["left"]["symbols"]
    return {s["name"]: (s.get("demangled_name") or s["name"]).replace("|", "\\|") for s in symbols}


def addresses(path):
    """A function that gives the one address of a name in MATCHING.md, or None"""
    symbols = {}
    for l in open(path, encoding="utf-8"):
        m = re.match(r"\s*([^\s/]\S*)\s*=\s*0x([0-9A-Fa-f]+);", l)
        if m:
            symbols.setdefault(m.group(1), int(m.group(2), 16))
    shown, known = demangle(symbols), collections.defaultdict(set)
    for name, address in symbols.items():
        known[shown[name]].add(address)

    def address(name):
        if name in known:
            return next(iter(known[name])) if len(known[name]) == 1 else None
        m = re.fullmatch(r"func_([0-9A-F]{8})", name)       # splat's name for a function that isn't in the file
        return int(m.group(1), 16) if m else None
    return address


def moves(base, new, base_address, new_address):
    """{(from, to): number of matches}"""
    there = collections.defaultdict(list)
    for unit, names in new.items():
        for name in names:
            there[new_address(name)].append(unit)
    there.pop(None, None)
    found = collections.Counter()
    for unit in sorted(base):
        for name in base[unit]:
            units = there.get(base_address(name), [])
            if units and unit not in units:
                found[unit, units.pop()] += 1               # each new match excuses one
    return found


def compare(base_report, new_report, base_symbols=None, new_symbols=None):
    unbuilt = set(re.findall(r"^- not built: `([^`]+)`", open(new_report, encoding="utf-8").read(), re.M))
    (fa, ua), (fb, ub) = parse(base_report, unbuilt), parse(new_report)
    total_a, total_b = (sum(map(len, u.values())) for u in (ua, ub))
    if unbuilt:
        every = sum(map(len, parse(base_report)[1].values()))
        print("not built, so not compared: %d units with %d matching functions in the base" % (len(unbuilt), every - total_a))
    moved = moves(ua, ub, addresses(base_symbols), addresses(new_symbols)) if base_symbols else {}
    for (old, new), n in sorted(moved.items()):
        print("moved: %d matches from %s to %s" % (n, old, new))
    for u in sorted(ua):
        out, into = (sum(n for units, n in moved.items() if units[side] == u) for side in (0, 1))
        if len(ub.get(u, ())) - into < len(ua[u]) - out and (u in ub or base_symbols):
            note = " (%d moved out, %d moved in)" % (out, into) if out or into else ""
            print("DROP %s %d %d%s" % (u, len(ua[u]), len(ub.get(u, ())), note))
    for k, v in sorted(fa.items()):
        if v == "Matching" and fb.get(k) == "Partial":
            print("LOST-MATCH", k)
    copies = set(re.findall(r"^\| `([^`]+)` \| Matching \(inline copy\) ", open(base_report, encoding="utf-8").read(), re.M))
    for k in sorted(copies):                       # such a function has a placeholder name, so it can only be lost or have got a name
        if k in fa and fb.get(k) != "Matching":
            print("LOST-COPY", k)
    gone = [k for k, v in fa.items() if v == "Matching" and k not in fb and k not in copies]
    print("matching: %d -> %d" % (total_a, total_b))
    if gone:
        print("renamed, moved or gone (were Matching, check by hand): %d" % len(gone))
        for k in sorted(gone):
            print("  ", k)


SYMBOLS = {"one__Fv": 0x100100, "two__Fv": 0x100200, "three__Fv": 0x100300}
UNITS = {"a": {"one()": "Matching", "two()": "Matching", "three()": "Matching"}, "b": {"helper": "Matching"}}
SPLIT = {"a": {"one()": "Matching"}, "b": {"helper": "Matching", "two()": "Matching", "three()": "Matching"}}
#  what: (base symbols, new symbols, base report, new report, lines that must be printed, whether it must fail)
CASES = {
    "matches that move pass": (SYMBOLS, SYMBOLS, UNITS, SPLIT, ["moved: 2 matches from a to b"], False),
    "a function that is renamed while it moves passes": (
        SYMBOLS, {"one__Fv": 0x100100, "two__Fv": 0x100200, "other__3Foo": 0x100300}, UNITS,
        {"a": SPLIT["a"], "b": {"helper": "Matching", "two()": "Matching", "Foo::other": "Matching"}},
        ["moved: 2 matches from a to b"], False),
    "a moved function that is now a partial fails": (
        SYMBOLS, SYMBOLS, UNITS, {"a": SPLIT["a"], "b": {"helper": "Matching", "two()": "Matching", "three()": "Partial"}},
        ["moved: 1 matches from a to b", "DROP a 3 1 (1 moved out, 0 moved in)", "LOST-MATCH three()"], True),
    "a moved function that isn't started any more fails": (
        SYMBOLS, SYMBOLS, UNITS, {"a": SPLIT["a"], "b": {"helper": "Matching", "two()": "Matching"}},
        ["moved: 1 matches from a to b", "DROP a 3 1 (1 moved out, 0 moved in)"], True),
    "the same name at another address isn't a move": (
        SYMBOLS, dict(SYMBOLS, three__Fv=0x100400), UNITS, SPLIT, ["DROP a 3 1 (1 moved out, 0 moved in)"], True),
    "a name with two addresses isn't a move": (
        dict(SYMBOLS, **{"three()": 0x100400}), SYMBOLS, UNITS, SPLIT, ["DROP a 3 1 (1 moved out, 0 moved in)"], True),
    "a name without an address isn't a move": (
        {"one__Fv": 0x100100, "two__Fv": 0x100200}, SYMBOLS, UNITS, SPLIT, ["DROP a 3 1 (1 moved out, 0 moved in)"], True),
    "a file whose matches are all gone fails": (SYMBOLS, SYMBOLS, UNITS, {"b": UNITS["b"]}, ["DROP a 3 0"], True),
    "a match that moves in doesn't hide a lost one": (
        dict(SYMBOLS, helper=0x100500), dict(SYMBOLS, helper=0x100500), UNITS,
        {"a": {"one()": "Matching", "two()": "Matching", "helper": "Matching"}, "b": {"other_helper": "Matching"}},
        ["moved: 1 matches from b to a", "DROP a 3 3 (0 moved out, 1 moved in)"], True),
}


def self_test():
    failed = 0
    for what, (*symbols, before, after, lines, fails) in CASES.items():
        with tempfile.TemporaryDirectory() as tmp:
            paths = [os.path.join(tmp, f) for f in ("base.md", "new.md", "base.txt", "new.txt")]
            for path, units in zip(paths, (before, after)):
                rows = [f"### `{u}`\n" + "".join(f"| `{n}` | {status} | 1% | 8 |\n" for n, status in names.items())
                        for u, names in units.items()]
                open(path, "w").write("".join(rows))
            for path, table in zip(paths[2:], symbols):
                open(path, "w").write("".join(f"{n} = 0x{a:08X}; // type:func\n" for n, a in table.items()))
            out = subprocess.run([sys.executable, __file__, *paths], capture_output=True, text=True)
        printed = out.stdout.splitlines()
        # verify_change.sh fails on these lines
        stops = any(line.startswith(("DROP", "LOST-MATCH", "LOST-COPY")) for line in printed)
        good = out.returncode == 0 and set(lines) <= set(printed) and stops == fails
        failed += not good
        print("ok  " if good else "FAIL", what, *([] if good else [out.stdout, out.stderr]))
    return failed


if __name__ == "__main__":
    if sys.argv[1:] == ["--self-test"]:
        sys.exit(1 if self_test() else 0)
    if len(sys.argv) not in (3, 5):
        sys.exit(__doc__)
    compare(*sys.argv[1:])
