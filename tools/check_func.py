#!/usr/bin/env python3
"""Rebuild one unit and diff one function against the retail code with objdiff.

Usage (from the repo root, venv active, after `python3 configure.py -c --objects`):
    python3 tools/check_func.py <unit> <mangled symbol> [--quiet]
    python3 tools/check_func.py --unit <unit>     every decompiled function of the unit, one line each, then
                                                    bodies whose name isn't in the retail object
                                                    (use it after a shared-header edit to catch regressions)

<unit> is the objdiff unit name, i.e. the src path without `.cpp` (e.g. `main/gamemode`).
<mangled symbol> is the name used in INCLUDE_ASM (e.g. `getMode__C12cGameModeMan`).

Prints MATCH, or the objdiff match percentage plus a side-by-side listing (target = retail on the left,
current = your C++ on the right) with the rows objdiff marks as different flagged `!!`.
A function whose only differences are the retail alignment nop after it, or the name of a data
symbol (retail D_XXXXXXXX vs. data your C++ defines, e.g. a static table), counts as a MATCH.
Branch targets print as section offsets, so they can differ between the columns without being a diff.
Exit status 0 only on a MATCH.
"""
import json, os, re, subprocess, sys, tempfile

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import match_rules
import check_strings
import type_info
import inline_copies

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
OBJDIFF = os.path.join(ROOT, "tools", "objdiff", "objdiff-cli-linux-x86_64")


def main():
    args = [a for a in sys.argv[1:] if not a.startswith("--")]
    quiet = "--quiet" in sys.argv
    whole_unit = "--unit" in sys.argv
    if whole_unit and len(args) == 1:
        unit_name, symbol = args[0], None
    elif len(args) == 2 and not whole_unit:
        unit_name, symbol = args
    else:
        sys.exit(__doc__)
    os.chdir(ROOT)

    units = {u["name"]: u for u in json.load(open("objdiff.json"))["units"]}
    unit = units.get(unit_name)
    if unit is None:
        sys.exit(f"no unit '{unit_name}' in objdiff.json (run `python3 configure.py -c --objects` after adding a cpp segment)")

    # ninja knows a unit's headers once it was built with a build.ninja that records them. Until configure.py has run
    # again in a checkout from before that, it doesn't, so always recompile the C++ object.
    if os.path.exists(unit["base_path"]):
        os.remove(unit["base_path"])
    build = subprocess.run(["ninja", unit["target_path"], unit["base_path"]], capture_output=True, text=True)
    if build.returncode != 0:
        print(build.stdout[-6000:], build.stderr[-3000:])
        sys.exit("build failed")

    with tempfile.NamedTemporaryFile(suffix=".json", delete=False) as fh:
        out = fh.name
    cmd = [OBJDIFF, "diff", "-p", ".", "-u", unit_name, "-o", out, "--format", "json"]
    res = subprocess.run(cmd + ([symbol] if symbol else []), capture_output=True, text=True)
    if res.returncode != 0:
        print(res.stdout, res.stderr)
        sys.exit("objdiff failed")
    data = json.load(open(out))
    os.unlink(out)

    if symbol is None:
        sys.exit(check_unit(data, unit))

    def find(side):
        for s in data[side]["symbols"]:
            if s["name"] == symbol:
                return s
        return None

    left, right = find("left"), find("right")
    proved = type_info.check_unit(type_info.Retail(), data, unit["base_path"])
    if left is not None and right is None and proved.get(symbol) == []:
        print(f"{symbol}: MATCH (a copy of a type-info function, see tools/type_info.py)")
        sys.exit(0)
    if left is not None and right is None:
        # With a symbol given, objdiff lists the whole unit's functions but compares only that one.
        own = inline_copies.check_unit(type_info.Retail(), data, unit).get(symbol)
        if own:
            print(f"{symbol}: MATCH (a copy of {own}, see tools/inline_copies.py)")
            sys.exit(0)
    if left is None:
        sys.exit(f"{symbol} not found in the target object (check the INCLUDE_ASM name)")
    if right is None:
        print(f"{symbol}: MISSING from your build (is the SKIP_ASM definition there, with the same mangled name?)")
        names = sorted(s["name"] for s in data["right"]["symbols"] if s.get("kind") == "SYMBOL_FUNCTION")
        print("functions your build defines:", ", ".join(names))
        sys.exit(1)

    matched, pct, notes = match_rules.compare(left, right, data["right"]["symbols"])
    # A MATCH can still hide a wrong string literal: data names aren't compared, so check the bytes.
    secs = check_strings.sections(unit["base_path"])
    retail = open(check_strings.ELF, "rb").read()
    wrong = check_strings.wrong_literals(left, right, secs, retail)
    if wrong:
        matched = False
        notes = ["WRONG STRING LITERAL: " + "; ".join(wrong)] + notes
    # ...and a wrong float constant: $gp-relative .lit4 loads are only compared by name.
    wrongf = check_strings.wrong_floats(left, right, secs, retail)
    if wrongf:
        matched = False
        notes = ["WRONG FLOAT CONSTANT: " + "; ".join(wrongf)] + notes
    # ...and, once linked, the bytes must be retail's: relocations resolved, own data compared (tools/check_bytes.py).
    if matched and symbol not in proved:
        import check_bytes
        bad = check_bytes.failures({unit["name"]}).get((unit["name"], symbol))
        if bad:
            matched = False
            notes = ["DIFFERS ONCE LINKED: " + bad] + notes
    if symbol in proved:
        matched = not proved[symbol]
    if proved.get(symbol):
        notes = ["WRONG TYPE INFO: " + "; ".join(proved[symbol])] + notes
    lr, rr = match_rules.rows(left), match_rules.rows(right)
    note = f" ({'; '.join(notes)})" if notes else ""
    print(f"{symbol}: {'MATCH' if matched else f'{pct:.2f}%'}{note}  (target {left.get('size')} bytes, current {right.get('size')} bytes)")
    if matched or quiet:
        sys.exit(0 if matched else 1)

    for i in range(max(len(lr), len(rr))):
        a, ka = lr[i] if i < len(lr) else ("", "")
        b, kb = rr[i] if i < len(rr) else ("", "")
        mark = "!!" if ka or kb else "  "
        print(f"{mark} {i * 4:4X}  {a:<42} | {b}")
    sys.exit(1)


def check_unit(data, unit):
    """Prints every function the C++ defines that also exists in the retail object. Returns the exit status."""
    right = {s["name"]: s for s in data["right"]["symbols"] if s.get("kind") == "SYMBOL_FUNCTION"}
    secs = check_strings.sections(unit["base_path"])
    retail = open(check_strings.ELF, "rb").read()
    proved = type_info.check_unit(type_info.Retail(retail), data, unit["base_path"])
    copied = inline_copies.check_unit(type_info.Retail(retail), data, unit)
    total = matched_count = 0
    for left in data["left"]["symbols"]:
        if left.get("kind") == "SYMBOL_FUNCTION" and left["name"] not in right and proved.get(left["name"]) == []:
            total += 1
            matched_count += 1
            print(f"MATCH   {left['name']}  (a copy of a type-info function)")
            continue
        if left.get("kind") == "SYMBOL_FUNCTION" and left["name"] in copied:
            total += 1
            matched_count += 1
            print(f"MATCH   {left['name']}  (a copy of {copied[left['name']]})")
            continue
        if left.get("kind") != "SYMBOL_FUNCTION" or left["name"] not in right:
            continue
        r = right[left["name"]]
        if not r.get("instructions"):
            continue
        total += 1
        matched, pct, _ = match_rules.compare(left, r, data["right"]["symbols"])
        if matched and check_strings.wrong_literals(left, r, secs, retail):
            matched = False
            print(f"WRONG STRING LITERAL in {left['name']} (see check_strings.py)")
        if left["name"] in proved:          # type_info.py compares more, and knows the copies of a base's function
            matched = not proved[left["name"]]
        if proved.get(left["name"]):
            print(f"WRONG TYPE INFO in {left['name']}: {'; '.join(proved[left['name']])}")
        matched_count += matched
        print(f"{'MATCH ' if matched else f'{pct:5.1f}%'}  {left['name']}")
    # A body whose mangled name isn't in the retail object is compared with nothing: usually a wrong argument
    # type, or a wrong name in symbol_addrs.txt. Inline functions retail never emitted show up too.
    known = {s["name"] for s in data["left"]["symbols"]}
    unknown = [name for name, r in right.items()
               if r.get("instructions") and name not in known and not r.get("flags", {}).get("weak")]
    for name in unknown:
        print(f"body without a matching symbol: {name}")
    print(f"{matched_count} of {total} decompiled functions match")
    return 0 if matched_count == total else 1


if __name__ == "__main__":
    main()
