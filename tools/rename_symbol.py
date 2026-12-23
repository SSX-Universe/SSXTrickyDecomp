#!/usr/bin/env python3
"""Give functions their real (mangled) names in config/us/symbol_addrs.txt and reloc_addrs.txt, and in INCLUDE_ASM lines.

Usage:
    python3 tools/rename_symbol.py <address> <new_name> [<address> <new_name> ...]
    python3 tools/rename_symbol.py --file names.txt      (one "<address> <new_name>" pair per line)
    python3 tools/rename_symbol.py --data <address> <name> [--size 0xNN]
            name a global (data): writes `<name> = 0xADDR;` (with `// size:0xNN` for arrays and structs, so
            references into it count as that object) and renames D_XXXXXXXX in INCLUDE_ASM/INCLUDE_RODATA
Options:
    --section "<comment>"   heading comment for entries that have to be added (default: none)

For each address:
  - an existing symbol_addrs.txt entry at that address is renamed in place;
  - otherwise a new entry is added right after the entry with the next lower address;
  - every `INCLUDE_ASM("...", <old name>)` in src/ is changed to the new name. The old name is the
    entry's previous name, or func_XXXXXXXX (with or without a __Fv suffix) for unnamed functions.
Afterwards run `python3 configure.py -c --objects` so splat regenerates asm/nonmatchings under the new names.
"""
import subprocess, os, re, sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
SYMS = os.path.join(ROOT, "config", "us", "symbol_addrs.txt")
RELOCS = os.path.join(ROOT, "config", "us", "reloc_addrs.txt")


def main():
    args = sys.argv[1:]
    data = "--data" in args
    size = None
    if data:
        args.remove("--data")
        if "--size" in args:
            i = args.index("--size")
            size = int(args[i + 1], 16)
            del args[i:i + 2]
    section = None
    if "--section" in args:
        i = args.index("--section")
        section = args[i + 1]
        del args[i:i + 2]
    if args[:1] == ["--file"]:
        args = open(args[1], encoding="utf-8").read().split()
    if not args or len(args) % 2:
        sys.exit(__doc__)
    # Python's int(x, 16) accepts underscores, so a name like cFE_cFE would pass as the address 0xCFECFE:
    # only a plain hex number (with or without 0x) counts as an address.
    for i in range(0, len(args), 2):
        if not re.fullmatch(r"(0[xX])?[0-9A-Fa-f]+", args[i]):
            sys.exit(f"not an address: {args[i]!r} (expected <address> <new_name> pairs)")
    pairs = [(int(args[i], 16), args[i + 1]) for i in range(0, len(args), 2)]
    for _addr, name in pairs:
        # _<len><Class> with nothing after it is a static member whose $member part a shell ate
        # ("_10cFEMemCard$mInstance" unquoted -> "_10cFEMemCard"): single-quote such names.
        m = re.match(r"_(\d+)([A-Za-z_]\w*)$", name)
        if data and m and int(m.group(1)) == len(m.group(2)):
            sys.exit(f"{name} looks like a static member name without its $member part (the shell expanded "
                     f"$...?). Quote it: '{name}$member'")
        # A vtable is _vt$<Class>; "_vt$14cOVState" unquoted reaches us as "_vt" or "_vtcOVState".
        if name.startswith("_vt") and not name.startswith("_vt$"):
            sys.exit(f"{name} looks like a vtable name without its $ (the shell expanded it?). "
                     f"Quote it: '_vt$<len><Class>'")

    text = open(SYMS, encoding="utf-8").read()
    nl = "\r\n" if "\r\n" in text else "\n"
    lines = text.split(nl)
    by_addr = {}
    for idx, line in enumerate(lines):
        m = re.match(r"\s*(\S+)\s*=\s*0x([0-9A-Fa-f]+)\s*;", line)
        if m:
            by_addr.setdefault(int(m.group(2), 16), []).append((idx, m.group(1)))
    names = {n for v in by_addr.values() for _, n in v}

    renames, added = {}, []
    for addr, new in pairs:
        if new in names and not any(n == new for _, n in by_addr.get(addr, [])):
            sys.exit(f"{new} is already used at another address")
        olds = [f"D_{addr:08X}"] if data else [f"func_{addr:08X}", f"func_{addr:08X}__Fv"]
        tail = (f" // size:0x{size:X}" if size else "") if data else " //type:func"
        if addr in by_addr:
            for idx, old in by_addr[addr]:
                olds.append(old)
                lines[idx] = lines[idx].replace(old, new, 1)
                if data and size and "size:" not in lines[idx]:
                    lines[idx] = lines[idx].rstrip() + f" // size:0x{size:X}"
        else:
            added.append((addr, f"{new} = 0x{addr:08X};{tail}"))
        for old in olds:
            if old != new:
                renames[old] = new
    if added and section:
        while lines and lines[-1] == "":
            lines.pop()
        lines += ["", section] + [line for _, line in added] + [""]
    elif added:
        # Each new entry goes right after the function entry with the next lower address, so two unrelated
        # additions (two workers each naming a callee) touch different lines and merge cleanly. Before, every
        # addition went above one shared marker line, and any two in one review batch conflicted.
        funcs = sorted((a, idx) for a, v in by_addr.items() for idx, _ in v)
        inserts = []
        for addr, line in added:
            below = [(a, idx) for a, idx in funcs if a < addr]
            first = min((idx for _a, idx in funcs), default=len(lines))
            inserts.append(((max(below)[1] + 1) if below else first, addr, line))
        for k, _addr, line in sorted(inserts, key=lambda t: (t[0], t[1]), reverse=True):
            lines.insert(k, line)
    open(SYMS, "w", encoding="utf-8", newline="").write(nl.join(lines))

    relocs = open(RELOCS, encoding="utf-8").read()
    new_relocs = re.sub(r"(symbol:)(\S+)", lambda m: m.group(1) + renames.get(m.group(2), m.group(2)), relocs)
    if new_relocs != relocs:
        open(RELOCS, "w", encoding="utf-8", newline="").write(new_relocs)

    changed = 0
    for dirpath, _, files in os.walk(os.path.join(ROOT, "src")):
        for fn in files:
            if not fn.endswith((".cpp", ".c")):
                continue
            path = os.path.join(dirpath, fn)
            src = open(path, encoding="utf-8", errors="surrogateescape").read()
            new_src = re.sub(r'(INCLUDE_(?:ASM|RODATA)\("[^"]+",\s*)([^)\s]+)(\s*\))',
                             lambda m: m.group(1) + renames.get(m.group(2), m.group(2)) + m.group(3), src)
            if new_src != src:
                open(path, "w", encoding="utf-8", errors="surrogateescape", newline="").write(new_src)
                changed += 1
    print(f"{len(pairs)} names: {len(pairs) - len(added)} renamed, {len(added)} added; {changed} source files updated")
    # INCLUDE_ASM lines follow the rename, but C++ that calls or defines the function under its old placeholder
    # (func_XXXXXXXX, cClass_method) doesn't: that silently stops it matching. List those uses.
    olds = {re.split(r"__", old)[0] for old in renames} | {f"func_{a:08X}" for a, _n in pairs}
    # A placeholder that only gains its mangling (func_X -> func_X__FPvUi) keeps its C++ name: not stale.
    olds -= {re.split(r"__", new)[0] for _a, new in pairs}
    stale = []
    for dirpath, _, files in os.walk(os.path.join(ROOT, "src")):
        for fn in files:
            if fn.endswith((".cpp", ".h", ".c")):
                path = os.path.join(dirpath, fn)
                text = re.sub(r'INCLUDE_(?:ASM|RODATA)\([^)]*\)', "", open(path, encoding="utf-8", errors="replace").read())
                for old in olds:
                    if (old.startswith("func_") or "_" in old) and re.search(r"\b" + re.escape(old) + r"\b", text):
                        stale.append((os.path.relpath(path, ROOT), old))
    for path, old in sorted(set(stale)):
        print(f"  C++ still uses {old} in {path}: rename it there too")
    if pairs:
        print("Now run `python3 configure.py -c --objects` (then ninja): until splat regenerates asm/nonmatchings under the")
        print("new names, the build and check_func.py can't find the renamed functions.")


if __name__ == "__main__":
    main()
