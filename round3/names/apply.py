#!/usr/bin/env python3
"""Apply naming lists (round 3, n1-n4) to a worktree.

usage: python3 apply.py [--dry-run] [-v] [--desc] [--record] <worktree> <list.tsv>...
       python3 apply.py --follow [--dry-run] [-v] <worktree> <list.tsv>...

A list row is tab-separated: address, old_name, new_name, source, evidence, confidence. Only rows with confidence "high" and a
source other than DESC are applied; every other row is reported as skipped. With --desc, DESC rows with high confidence are
applied too and marked as ours: `descriptive` in symbol_addrs.txt, and a line `// Descriptive name: <what it does>` above the
declaration (each class's own one for a shared virtual name; the one header or file that declares a free function or a global).
<what it does> is the evidence column up to " | ", or without one up to its first semicolon. A DESC name whose declaration can't
be found for certain is refused by itself: its rows are listed and left out, the rest goes on. The old name is replaced as a whole token in src/,
include/, config/ and doc/, also at the front of a mangled symbol (func_00123456__7cPlayerf) and in INCLUDE_ASM lines. A function
or global that config/us/symbol_addrs.txt doesn't list yet gets an entry there.

A copy of an inline function (a function without C in a unit of doc/evidence/inline_copy_units.tsv) must stay func_XXXXXXXX, or
the unit's copies stop counting as matching: such a row is refused by itself too. So is a virtual function whose retail body
is written as a free function (func_XXXXXXXX__Fv), which tools/check_vtables.py matches by its placeholder. A library function's name is refused for a free
function unless the source is LIB or the evidence says "overload" and the function is mangled.

--record adds the rows that were applied to names/applied.tsv (never with --dry-run or --follow).

--follow is for a worker's own tree, after a list was applied on main. It takes only the rows that names/applied.tsv (beside this
script, same columns) has too, DESC rows with their marks included, and skips the checks main already passed. A missing old name is no error, a new name that is
already there is expected, and a shared placeholder may have other addresses. Only tokens are replaced, never a line re-wrapped.

All or nothing: if anything clashes, every clash is printed, nothing is written, and the exit code is 1. Warnings don't stop it.
Afterwards run `python3 configure.py -c --objects` and build (MATCHING.md is generated, so not touched). Exit codes: 0 applied (or a clean dry run), 1 clash, 2 wrong usage.
"""
import collections, os, re, sys

DIRS = ("src", "include", "config", "doc")
EXT = (".c", ".cpp", ".h", ".inc", ".s", ".txt", ".tsv", ".md", ".yaml", ".sha1", ".json")
SOURCES = {"RTTI", "STRING", "SSX3", "PSPMAP", "PSPDWARF", "LIB", "DESC"}
REGISTRY = os.path.expanduser("~/tricky-workers/renames.tsv")
APPLIED = os.path.join(os.path.dirname(os.path.abspath(__file__)), "applied.tsv")
SYMS = "config/us/symbol_addrs.txt"
COPY_UNITS = "doc/evidence/inline_copy_units.tsv"
KEYWORDS = set("""and and_eq asm auto bitand bitor bool break case catch char class compl const const_cast continue default delete
do double dynamic_cast else enum explicit export extern false float for friend goto if inline int long mutable namespace new not
not_eq operator or or_eq private protected public register reinterpret_cast return short signed sizeof static static_cast struct
switch template this throw true try typedef typeid typename typeof union unsigned using virtual void volatile wchar_t while xor
xor_eq NULL""".split())
LIBRARY = set("""abort abs acos acosf alloca asctime asin asinf atan atan2 atan2f atanf atexit atof atoi atol bcmp bcopy bsearch
bzero calloc ceil ceilf clearerr clock close cos cosf cosh coshf ctime difftime div exit exp expf fabs fabsf fabsl fclose feof
ferror fflush ffs fgetc fgets floor floorf fmod fmodf fopen fprintf fputc fputs fread free freopen frexp fscanf fseek ftell fwrite
getc getchar getenv gets gmtime index isalnum isalpha iscntrl isdigit isgraph islower isprint ispunct isspace isupper isxdigit labs
ldexp ldiv localtime log log10 log10f logf longjmp lseek malloc memchr memcmp memcpy memmove memset mktime modf modff open perror
pow powf printf putc putchar puts qsort raise rand read realloc remove rename rewind rindex scanf setbuf setjmp setvbuf signal sin
sinf sinh sinhf sprintf sqrt sqrtf srand sscanf strcat strchr strcmp strcoll strcpy strcspn strerror strftime strlen strncat strncmp
strncpy strpbrk strrchr strspn strstr strtod strtok strtol strtoul strxfrm system tan tanf tanh tanhf time tmpfile tmpnam tolower
toupper ungetc unlink vfprintf vprintf vsprintf write""".split())
MANGLED = r"(?=__[CFHQSt\d]|(?![A-Za-z0-9_]))"  # what may follow a bare name: its mangled part, or no identifier character


def main():
    args = sys.argv[1:]
    dry = "--dry-run" in args
    verbose = "-v" in args
    unknown = [a for a in args if a.startswith("-") and a not in ("--dry-run", "-v", "--follow", "--desc", "--record")]
    follow = "--follow" in args
    desc, record = "--desc" in args or follow, "--record" in args and not dry and not follow
    args = [a for a in args if not a.startswith("-")]
    if len(args) < 2 or unknown:
        usage_exit(__doc__)
    root, lists = args[0], args[1:]
    if not os.path.isfile(os.path.join(root, SYMS)):
        usage_exit("%s is not a worktree: it has no %s" % (root, SYMS))

    applied = None
    if follow:
        if not os.path.isfile(APPLIED):
            usage_exit("--follow needs %s: the rows that are on main" % APPLIED)
        applied = set()
        for line in open(APPLIED, encoding="utf-8-sig"):
            f = [x.strip() for x in line.split("\t")]
            if len(f) >= 3 and re.fullmatch(r"(0[xX])?[0-9A-Fa-f]{1,8}", f[0]):
                applied.add((int(f[0], 16), f[1], f[2]))

    # ---- the lists
    clashes, skipped, rows = [], [], []
    seen = {}
    for path in lists:
        for n, line in enumerate(open(path, encoding="utf-8-sig"), 1):
            line = line.rstrip("\r\n")
            where = "%s:%d" % (os.path.basename(path), n)
            if not line.strip() or line.startswith("#") or line.lower().startswith("address\t"):
                continue
            f = [x.strip() for x in line.split("\t")]
            if len(f) != 6:
                clashes.append("%s: %d columns, not 6: %s" % (where, len(f), line[:90]))
                continue
            addr, old, new, source, evidence, conf = f
            if not re.fullmatch(r"(0[xX])?[0-9A-Fa-f]{1,8}", addr):
                clashes.append("%s: %r is not an address" % (where, addr))
                continue
            addr = int(addr, 16)
            source_key = source.upper().split()[0].split("+")[0].split(",")[0] if source else ""
            if "DESC" in source.upper():
                source_key = "DESC"
            r = dict(where=where, addr=addr, old=old, new=new, source=source_key, conf=conf.lower(), line="\t".join(f),
                     what=what_it_does(evidence), overload="overload" in evidence.lower())
            why = ("descriptive (DESC), needs --desc" if source_key == "DESC" and not desc else
                   "confidence is %r, not high" % conf if conf.lower() != "high" else
                   "not applied on main (applied.tsv)" if follow and (addr, old, new) not in applied else None)
            if why:
                skipped.append((r, why))
                continue
            if source_key not in SOURCES:
                clashes.append("%s: unknown source %r" % (where, source))
                continue
            if not evidence:
                clashes.append("%s: no evidence given" % where)
                continue
            if follow and addr in seen and (seen[addr]["old"], seen[addr]["new"]) == (old, new):
                continue  # the same row in two of the lists
            if addr in seen:
                clashes.append("%s: 0x%08X has a second row: %s -> %s there, %s -> %s in %s" % (
                    where, addr, old, new, seen[addr]["old"], seen[addr]["new"], seen[addr]["where"]))
                continue
            seen[addr] = r
            rows.append(r)

    # ---- the tree (bytes in, bytes out: latin-1 keeps every byte and the line ends)
    texts = {}
    for d in DIRS:
        for dirpath, dirs, files in os.walk(os.path.join(root, d)):
            dirs.sort()
            for fn in sorted(files):
                if fn.endswith(EXT):
                    p = os.path.join(dirpath, fn)
                    with open(p, encoding="latin-1", newline="") as fh:
                        texts[os.path.relpath(p, root)] = fh.read()
    syms = texts[SYMS]
    symbol = re.compile(r"^[ \t]*([^\s/=]+)[ \t]*=[ \t]*0x([0-9A-Fa-f]+)[ \t]*;", re.M)
    entries = [(m[1], int(m[2], 16)) for m in symbol.finditer(syms)]
    by_addr = collections.defaultdict(list)
    for name, a in entries:
        by_addr[a].append(name)

    def bare(sym):
        m = re.match(r"(?:_GLOBAL_[.$][ID][.$])?(.+?)__(?=[CFHQSt\d])", sym)
        return m[1] if m else sym

    # ---- old and new names, each by itself
    target, good = {}, []
    for r in rows:
        old, new, where, addr = r["old"], r["new"], r["where"], r["addr"]
        m = re.fullmatch(r"(func|D)_[0-9A-F]{8}", old)
        bad = None
        if not m:
            bad = "old name %r is not a bare func_XXXXXXXX or D_XXXXXXXX" % old
        elif not re.fullmatch(r"[A-Za-z_][A-Za-z0-9_]*", new):
            bad = "new name %r is not a plain identifier (operators, destructors and Class::name go in by hand)" % new
        elif "__" in new.strip("_") or new.startswith("__"):
            bad = "new name %s has a double underscore, which reads as mangling: by hand" % new
        elif re.fullmatch(r"(func|D)_[0-9A-F]{8}", new):
            bad = "new name %s is a placeholder" % new
        elif new in KEYWORDS:
            bad = "new name %s is a C++ keyword" % new
        elif target.setdefault(old, r)["new"] != new:
            bad = "%s becomes %s here but %s in %s; one token can't get two names" % (old, new, target[old]["new"], target[old]["where"])
        if bad:
            clashes.append("%s: 0x%08X: %s" % (where, addr, bad))
        else:
            good.append(r)
    rows = good
    if not rows:
        return finish(clashes, skipped, [], dry)
    olds = {r["old"]: r["new"] for r in rows}
    token = re.compile(r"(?<![A-Za-z0-9_])((?:func|D)_[0-9A-F]{8})" + MANGLED)
    rename = lambda s: token.sub(lambda m: olds.get(m[1], m[1]), s)

    count, files_of, full = collections.Counter(), collections.defaultdict(set), collections.defaultdict(set)
    for p, t in texts.items():
        for m in token.finditer(t):
            if m[1] in olds:
                count[m[1]] += 1
                files_of[m[1]].add(p)
        for m in re.finditer(r'INCLUDE_ASM\("[^"]*",\s*([^)\s]+)\s*\)', t):
            if bare(m[1]) in olds:
                full[bare(m[1])].add(m[1])

    # ---- a copy of an inline function keeps its placeholder: tools/inline_copies.py takes every other name for a fixed point,
    #      and then none of its unit's copies counts as matching
    units = []
    for line in texts.get(COPY_UNITS, "").splitlines():
        f = line.split("\t")
        if len(f) > 2 and not line.startswith("#"):
            units.append((int(f[1], 16), int(f[2], 16), f[0]))
    copies = {}
    for r in [] if follow else rows:
        unit = [u for a, b, u in units if a <= r["addr"] < b]
        if unit and r["old"].startswith("func_"):
            use = re.compile(re.escape(r["old"]) + r"\s*\(")
            if not any(use.search(strip_comments(t)) for p, t in texts.items() if p.startswith(("src", "include")) and r["old"] in t):
                copies[r["old"]] = unit[0]
    if copies:
        skipped += [(r, "REFUSED, looks like a copy of an inline function (no C, in %s, a unit of %s)" % (copies[r["old"]], COPY_UNITS))
                    for r in rows if r["old"] in copies]
        rows = [r for r in rows if r["old"] not in copies]
        for old in copies:
            del olds[old]
        if not rows:
            return finish(clashes, skipped, [], dry)

    # ---- a virtual function whose retail body is written as a free function (func_XXXXXXXX__Fv): tools/check_vtables.py
    #      only knows by the address in the placeholder that the two are the same
    loose = {}
    for r in [] if follow else rows:
        old = r["old"]
        free = [s for s in full[old] | set(by_addr.get(r["addr"], [])) if bare(s) == old and s != old and not class_of(s, old)]
        if free and old not in loose:
            slot = re.compile(r"\bvirtual\b[^;{}()]*\b" + old + r"\s*\(")
            if any(slot.search(strip_comments(t)) for p, t in texts.items() if p.startswith(("src", "include")) and old in t):
                loose[old] = free[0]
    if loose:
        skipped += [(r, "REFUSED, a virtual function, but %s is a free one: tools/check_vtables.py matches the two by the address in "
                        "the placeholder" % loose[r["old"]]) for r in rows if r["old"] in loose]
        rows = [r for r in rows if r["old"] not in loose]
        for old in loose:
            del olds[old]
        if not rows:
            return finish(clashes, skipped, [], dry)

    # ---- is the old name still there?
    owners = collections.defaultdict(set)
    for name, a in entries:
        if bare(name) in olds and not name.startswith("_GLOBAL_"):
            owners[bare(name)].add(a)
    asm_names = None
    listed = {r["addr"] for r in rows}
    added, notes = [], []
    for r in rows:
        old, new, where, addr = r["old"], r["new"], r["where"], r["addr"]
        here = by_addr.get(addr, [])
        own = old.endswith("%08X" % addr)
        if here:
            if follow:
                if not any(bare(n) in (old, new) for n in here):
                    notes.append("%s: 0x%08X is called %s in this tree, on main %s: the merge will conflict there, main's name wins"
                                 % (where, addr, " / ".join(here), new))
            elif not any(bare(n) == old for n in here):
                clashes.append("%s: 0x%08X is called %s now, not %s" % (where, addr, " / ".join(here), old))
            continue
        if not own:
            clashes.append("%s: 0x%08X has no symbol, and %s is not its placeholder" % (where, addr, old))
            continue
        if not count[old] and not follow:  # with --follow main has the entry, so it's needed here too
            if asm_names is None:
                asm_names = set()
                for dirpath, _, files in os.walk(os.path.join(root, "asm")):
                    for fn in files:
                        if fn.endswith(".s"):
                            with open(os.path.join(dirpath, fn), encoding="latin-1") as fh:
                                asm_names.update(re.findall(r"^\s*(?:glabel|dlabel|\.globl)\s+(\w+)", fh.read(), re.M))
            if old not in asm_names:
                clashes.append("%s: %s is no longer there (not in %s, not in asm/)" % (where, old, ", ".join(DIRS)))
                continue
        names = sorted(full.get(old) or {old})
        if len(names) > 1:
            clashes.append("%s: %s has several symbols in INCLUDE_ASM lines: %s" % (where, old, ", ".join(names)))
            continue
        added.append((addr, names[0]))
    for old, addrs in sorted(owners.items()):
        missing = sorted(addrs - listed)
        if missing and follow:
            notes.append("%s is also the name at %s in this tree: renamed to %s there too" % (
                old, ", ".join("0x%08X" % a for a in missing), olds[old]))
        elif missing:
            clashes.append("%s: %s is also the name at %s; list every address of a shared (virtual) name" % (
                target[old]["where"], old, ", ".join("0x%08X" % a for a in missing)))

    # ---- names of our own: their declarations
    source_text = [(p, t) for p, t in texts.items() if p.startswith(("src", "include")) and p.endswith((".h", ".c", ".cpp", ".inc"))]
    comments = []  # (file, offset of the line, text)
    ours = {r["old"] for r in rows if r["source"] == "DESC"}
    if ours:
        found = declarations([(p, t) for p, t in source_text if any(o in t for o in ours)], ours)
        refused = set()
        for old in sorted(ours):
            if follow and not count[old]:
                continue
            group = [r for r in rows if r["old"] == old]
            spots, why = {}, None
            for r in group:
                symbols = [n for n in by_addr.get(r["addr"], []) if bare(n) == old] or [n for a, n in added if a == r["addr"]]
                spot, reason = one_declaration(found[old], class_of(symbols[0], old) if symbols else None)
                if spot:
                    spots.setdefault(spot, r["what"])
                why = why or reason
            if not all(r["what"] for r in group):
                why = "the evidence doesn't say what it does"
            if why and follow:
                notes.append("%s: %s, so %s gets no comment there" % (old, why, olds[old]))
            elif why:
                refused.add(old)
                skipped += [(r, "REFUSED, " + why) for r in group]
                continue
            comments += [(p, at, what) for (p, at), what in spots.items()]
        rows = [r for r in rows if r["old"] not in refused]
        added = [(a, n) for a, n in added if bare(n) not in refused]
        for old in refused:
            del olds[old]
            ours.discard(old)
        if not rows:
            return finish(clashes, skipped, notes, dry)

    # ---- does a new symbol exist already?
    after = collections.defaultdict(set)
    before = collections.defaultdict(set)
    for name, a in entries + [(n, a) for a, n in added]:
        after[rename(name)].add(a)
        before[name].add(a)
    dup_ok = set(re.findall(r"^\s*(\S+)\s*=.*allow_duplicated:True", syms, re.M))
    reported = set()
    where_of = {r["addr"]: r["where"] for r in rows}
    for name, a in entries + [(n, a) for a, n in added]:
        new = rename(name)
        others = after[new] - {a}
        if new != name and others and not (name in dup_ok and before[name] == after[new]) and new not in reported:
            reported.add(new)
            clashes.append("%s: %s would be at %s: the name exists already for the same class and arguments" % (
                where_of.get(a, "0x%08X" % a), new, " and ".join("0x%08X" % x for x in sorted(after[new]))))
    c_names = {n for n, a in entries if bare(n) == n and re.fullmatch(r"[A-Za-z_]\w*", n) and a < 0x310000 and n not in olds}
    macros = {m for p, t in source_text for m in re.findall(r"^[ \t]*#[ \t]*define[ \t]+(\w+)", t, re.M)}
    classes = {c for p, t in source_text for c in re.findall(r"^[ \t]*(?:class|struct|union|enum)[ \t]+(\w+)", t, re.M)}
    symbols_of = collections.defaultdict(set)
    for name, a in entries + [(n, a) for a, n in added]:
        symbols_of[bare(name)].add(name)
    done = set()
    for r in [] if follow else rows:
        old, new, where = r["old"], r["new"], r["where"]
        if old in done:
            continue
        done.add(old)
        free = any(n == old or re.match(re.escape(old) + r"__F", n) for n in symbols_of[old]) or not symbols_of[old]
        if new in macros:
            clashes.append("%s: %s is a macro" % (where, new))
        if new in classes:
            clashes.append("%s: %s is a type name (constructors go in by hand: the symbol has no name part)" % (where, new))
        if free and old.startswith("func_") and (new in LIBRARY or new in c_names):
            what = "a library function" if new in LIBRARY else "a C function of this program"
            if new in LIBRARY and all("__F" in n for n in symbols_of[old]) and symbols_of[old] and r["overload"]:
                notes.append("%s: %s is an overload of the library function, says its evidence: applied" % (where, new))
            elif r["source"] == "LIB" and new in LIBRARY:
                notes.append("%s: %s is a library function's name (source LIB, so applied): compare its declaration with the compiler's" % (where, new))
            elif new in LIBRARY or not re.search(re.escape(old) + r"$", " ".join(symbols_of[old])):
                clashes.append("%s: free function %s -> %s: that is %s" % (where, old, new, what))

    # ---- warnings: what a header could trip over
    bodies = class_bodies(source_text)
    parents = {c: b for c, (b, _p, _t) in bodies.items()}
    children = collections.defaultdict(set)
    for c, bs in parents.items():
        for b in bs:
            children[b].add(c)
    for c, (bs, p, body) in [] if follow else sorted(bodies.items()):
        inside = {m[1] for m in token.finditer(body) if m[1] in olds}
        if not inside:
            continue
        up, down = closure(c, parents), closure(c, children)
        for old in sorted(inside):
            word = re.compile(r"(?<![A-Za-z0-9_])%s(?![A-Za-z0-9_])" % olds[old])
            if word.search(body):
                notes.append("%s: class %s already uses %s (overload, member or call?)" % (p, c, olds[old]))
            for k in sorted(up | down):
                if k not in bodies or k == c:
                    continue
                if word.search(bodies[k][2]):
                    notes.append("%s: %s::%s, but its %s %s already has that name: would it hide or override it?" % (
                        p, c, olds[old], "base" if k in up else "derived class", k))
                elif k in down and any(olds.get(m[1]) == olds[old] and m[1] != old for m in token.finditer(bodies[k][2])):
                    notes.append("%s: %s and its derived class %s both get %s from different placeholders: same vtable slot?" % (
                        p, c, k, olds[old]))
    # ---- a new name that means something else at the place where it's used: a member or a local hides a free function or a global
    final = lambda s: olds.get(s, s)
    news = set(olds.values())
    declared = re.compile(r"(\w+[*&\s>]*[*&\s>])(\w+)\s*[;\[(,=]")
    not_types = ("return", "new", "delete", "else", "throw", "goto", "case")
    members = {c: {m[2] for m in declared.finditer(b[2]) if m[1].split()[0].strip("*&>") not in not_types} for c, b in bodies.items()}
    ident = re.compile(r"(?<![\w.:~])(?<!->)([A-Za-z_]\w*)(\s*\()?")
    hidden = set()
    for p, t in [] if follow else source_text:
        if not any(n in t for n in news) and not any(m[1] in olds for m in token.finditer(t)):
            continue
        t = strip_comments(t)
        for c, start, end in regions(t):
            inside = set().union(*(members.get(k, ()) for k in {c} | closure(c, parents))) if c else set()
            by_new = collections.defaultdict(set)
            for x in inside:
                by_new[final(x)].add(x)
            used = {(m[1], bool(m[2])) for m in ident.finditer(t, start, end)}
            words = {u for u, _ in used}
            for x, call in used:
                n = final(x)
                if n not in news or x in inside or not (call or x in olds):
                    continue
                other = by_new.get(n, set()) - {x}
                if not other and x.startswith("D_") and n in words:
                    other = {n}
                if other and (p, c, x, n) not in hidden:
                    hidden.add((p, c, x, n))
                    clashes.append("%s:%d: %s would be %s here, which is %s: the call or use would mean that one" % (
                        p, t.count("\n", 0, start) + 1, x, n,
                        "%s's own %s" % (c, "/".join(sorted(other))) if by_new.get(n) else "a local name too"))
    free_defs = collections.defaultdict(list)
    for p, t in [] if follow else source_text:
        for m in re.finditer(r"^(?:static |inline |extern )*[\w*&]+(?: [\w*&]+)* [*&]*(\w+)\([^;{}]*\)\s*\{", strip_comments(t), re.M):
            free_defs[m[1]].append("%s:%d" % (p, t.count("\n", 0, m.start()) + 1))
    for old in sorted(olds):
        if old.startswith("func_") and olds[old] in free_defs and any(re.match(re.escape(old) + r"__F", n) for n in symbols_of[old]):
            notes.append("%s -> %s: a free function of that name is defined at %s: other arguments?" % (old, olds[old], ", ".join(free_defs[olds[old]][:3])))
    if os.path.isfile(REGISTRY) and not follow:
        for line in open(REGISTRY, encoding="utf-8"):
            f = line.rstrip("\n").split("\t")
            if len(f) > 2 and f[1] not in before and bare(f[1]) in olds:
                notes.append("renames.tsv has %s = %s (%s), not applied in this tree yet: it holds the old name" % (f[0], f[1], f[2]))

    # ---- the new texts
    changed, longer = {}, []
    here = collections.defaultdict(list)
    for p, at, what in comments:
        here[p].append((at, what))
    our_addrs = {r["addr"]: r["new"] for r in rows if r["source"] == "DESC"}
    for p, t in texts.items():
        new_t = rename(add_comments(t, here[p]) if p in here else t)
        if p == SYMS:
            new_t = add_entries(new_t, symbol, [(a, rename(n)) for a, n in added])
            new_t = mark_entries(new_t, symbol, lambda n, a: our_addrs.get(a) == bare(n))
        if new_t != t:
            changed[p] = new_t
            if p.startswith(("src", "include")):
                for i, (a, b) in enumerate(zip((add_comments(t, here[p]) if p in here else t).split("\n"), new_t.split("\n")), 1):
                    if len(b.rstrip("\r")) > 120 >= len(a.rstrip("\r")) and "INCLUDE_ASM" not in b:
                        longer.append("%s:%d (%d)" % (p, i, len(b.rstrip("\r"))))
    left = re.compile(r"((?:func|D)_[0-9A-F]{8})")
    rest = collections.Counter((p, m[1]) for p in texts for m in left.finditer(changed.get(p, texts[p])) if m[1] in olds)
    for (p, old), n in sorted(rest.items()):
        notes.append("%s still has %s inside a longer name (%d times)" % (p, old, n))
    for d in () if follow else ("tools", "configure.py", "README.md", "decomp.yaml"):
        for p in walk(os.path.join(root, d)):
            t = open(p, encoding="latin-1").read()
            hit = sorted({m[1] for m in token.finditer(t) if m[1] in olds})
            if hit:
                notes.append("%s mentions %s and is not changed" % (os.path.relpath(p, root), ", ".join(hit)))
    if longer:
        notes.append("%d lines get longer than 120: %s" % (len(longer), ", ".join(longer)))

    if verbose:
        for r in rows:
            print("  0x%08X  %s -> %s  (%d uses in %d files)" % (r["addr"], r["old"], r["new"], count[r["old"]], len(files_of[r["old"]])))
    if not clashes and not dry:
        for p, t in changed.items():
            tmp = os.path.join(root, p) + ".apply-tmp"
            mode = os.stat(os.path.join(root, p)).st_mode
            with open(tmp, "w", encoding="latin-1", newline="") as fh:
                fh.write(t)
            os.chmod(tmp, mode)
            os.replace(tmp, os.path.join(root, p))
        if record and changed:
            head = not os.path.isfile(APPLIED)
            with open(APPLIED, "a", encoding="utf-8", newline="\n") as fh:
                fh.write("address\told_name\tnew_name\tsource\tevidence\tconfidence\n" if head else "")
                fh.write("".join(r["line"] + "\n" for r in rows))
    totals = "%d rows, %d names, %d uses in %d files, %d new symbol entries, %d comments" % (
        len(rows), len(olds), sum(count.values()), len(changed), len(added), len(comments))
    return finish(clashes, skipped, notes, dry, totals)


def add_entries(text, symbol, new):
    """Each new entry goes after the function (or data) entry with the next lower address, as tools/rename_symbol.py does."""
    if not new:
        return text
    nl = "\r\n" if "\r\n" in text else "\n"
    lines = text.split(nl)
    at = sorted((int(m[2], 16), i) for i, l in enumerate(lines) for m in [symbol.match(l)] if m)
    inserts = []
    for addr, name in new:
        below = [x for x in at if x[0] < addr]
        kind = " //type:func" if addr < 0x310000 else ""
        inserts.append((max(below)[1] + 1 if below else 0, addr, "%s = 0x%08X;%s" % (name, addr, kind)))
    for i, _addr, line in sorted(inserts, reverse=True):
        lines.insert(i, line)
    return nl.join(lines)


def what_it_does(evidence):
    text = evidence.split(" | ")[0] if " | " in evidence else evidence.split(";")[0]
    text = " ".join(text.split()).rstrip(". ")
    return text and text + "."


def mark_entries(text, symbol, ours):
    """The word `descriptive` in the comment of our own names, as tools/name_progress.py looks for it."""
    lines = text.split("\n")
    for i, line in enumerate(lines):
        m = symbol.match(line)
        if m and ours(m[1], int(m[2], 16)) and not re.search(r"\bdescriptive\b", line[m.end():]):
            body, cr = (line[:-1], "\r") if line.endswith("\r") else (line, "")
            lines[i] = body.rstrip() + (" descriptive" if "//" in body[m.end():] else " // descriptive") + cr
    return "\n".join(lines)


def add_comments(t, spots):
    """A comment line above each declaration, in its indentation; wrapped at 120 columns."""
    nl = "\r\n" if "\r\n" in t else "\n"
    for at, what in sorted(spots, reverse=True):
        indent = re.match(r"[ \t]*", t[at:])[0]
        lines, line = [], indent + "//"
        for word in ("Descriptive name: " + what).split(" "):
            if len(line) + 1 + len(word) > 120:
                lines.append(line)
                line = indent + "//"
            line += " " + word
        t = t[:at] + nl.join(lines + [line]) + nl + t[at:]
    return t


def class_of(sym, old):
    m = re.search(re.escape(old) + r"__C?(\d+)", sym)
    if m:
        return sym[m.end():m.end() + int(m[1])]
    m = re.match(r"_(\d+)(\w+)\$", sym)
    if m and len(m[2]) == int(m[1]):
        return m[2]
    return "?" if re.search(re.escape(old) + r"__C?[Qt]", sym) else None


def declarations(files, names):
    """{name: [(class or None, file, offset of the declaration's line, has a body)]}"""
    out = collections.defaultdict(list)
    word = re.compile(r"(?<![A-Za-z0-9_])((?:func|D)_[0-9A-F]{8})(?![A-Za-z0-9_])")
    for p, t in files:
        s = strip_comments(t)
        s = re.sub(r"^[ \t]*#(?:[^\n]*\\\r?\n)*[^\n]*", lambda m: re.sub(r"[^\n]", " ", m[0]), s, flags=re.M)
        s = re.sub(r"\bextern(\s*)\{", lambda m: "      " + m[1] + " ", s)  # extern "C" { : its string is blank already
        scope, start = [], 0  # scope: a class name, or "" for any other brace
        hits = {m.start(1): m for m in word.finditer(s)}
        i, n = 0, len(s)
        parens = 0
        while i < n:
            c = s[i]
            if c == "(":
                parens += 1
            elif c == ")":
                parens = max(0, parens - 1)
            elif c == "{":
                m = re.search(r"\b(?:class|struct|union)\s+(\w+)[^;{}()]*$", s[start:i])
                scope.append(m[1] if m else "")
                start, parens = i + 1, 0
            elif c == "}":
                if scope:
                    scope.pop()
                start, parens = i + 1, 0
            elif c == ";" and not parens:
                start = i + 1
            elif c == ":" and re.search(r"\b(?:public|private|protected)\s*$", s[start:i]):
                start = i + 1
            elif i in hits and "" not in scope and parens <= 1:
                m = hits[i]
                before, after = s[start:i], s[m.end(1):]
                own = re.search(r"(\w+)\s*::\s*$", before)
                pointer = parens == 1 and m[1].startswith("D_") and re.fullmatch(r"([\w\s*&:<>]+)\(\s*\*\s*", before)
                if pointer and re.match(r"\s*(?:\[\w*\]\s*)?\)\s*\(", after):  # a function pointer: type (*name)(arguments)
                    before, after = pointer[1], ";" + after
                elif parens:
                    i += 1
                    continue
                kind = r"\s*\(" if m[1].startswith("func") else r"\s*(?:\[|;|=|\(|,)"
                if (m[1] in names and re.fullmatch(r"[\w\s*&:<>]+", before) and re.search(r"\w", before) and re.match(kind, after)
                        and "return" not in before):
                    first = start + len(before) - len(before.lstrip())
                    line = t.rfind("\n", 0, first) + 1
                    if not s[line:first].strip():
                        ends = re.search(r"[;{]", after)
                        body = bool(ends) and ends[0] == "{" or bool(own)
                        cls = scope[-1] if scope else None
                        out[m[1]].append((cls, p, line, body, own[1] if own else None))
                i = m.end(1) - 1
            i += 1
    return out


def one_declaration(found, cls):
    """((file, offset), None), or (None, why not)"""
    if cls == "?":
        return None, "its class is nested or a template"
    if cls:
        hits = [(p, at) for c, p, at, _b, _o in found if c == cls]
        if len(hits) == 1:
            return hits[0], None
        return None, "%s declares it %s" % (cls, "%d times" % len(hits) if hits else "nowhere")
    free = [(p, at, b) for c, p, at, b, own in found if c is None and own is None]
    heads = [(p, at) for p, at, b in free if p.endswith((".h", ".inc"))]
    heads = [h for h in heads if h[0].endswith(".h")] or heads  # an .inc defines what the .h declares
    if len(heads) == 1:
        return heads[0], None
    if heads:
        return None, "%d headers' lines declare it" % len(heads)
    files = {p for p, _at, _b in free}
    if len(files) > 1:
        files = {p for p, _at, b in free if b}
    if len(files) == 1:
        return min((p, at) for p, at, _b in free if p in files), None
    return None, "several files declare it" if free else "nothing declares it"


def strip_comments(t):
    return re.sub(r'//[^\n]*|/\*.*?\*/|"(?:\\.|[^"\\\n])*"', lambda m: re.sub(r"[^\n]", " ", m[0]), t, flags=re.S)


def class_bodies(files):
    out = {}
    for p, t in files:
        if "class" not in t and "struct" not in t:
            continue
        t = strip_comments(t)
        for m in re.finditer(r"^[ \t]*(?:class|struct)[ \t]+(\w+)[^;{()]*?(:[^;{()]*)?\{", t, re.M):
            depth, i = 1, m.end()
            while depth and i < len(t):
                depth += {"{": 1, "}": -1}.get(t[i], 0)
                i += 1
            bases = [b for b in re.findall(r"\w+", m[2] or "") if b not in ("public", "private", "protected", "virtual")]
            if m[1] not in out or len(out[m[1]][2]) < i - m.end():
                out[m[1]] = (bases, p, t[m.end():i])
    return out


def regions(t):
    """(class or None, start, end) of every class body and of every function body with its head"""
    for m in re.finditer(r"^[ \t]*(?:class|struct)[ \t]+(\w+)[^;{()]*\{|^[A-Za-z_][^;{}#]*?\([^;{}]*\)[^;{}()]*(?::[^;{}]*)?\{", t, re.M):
        depth, i = 1, m.end()
        for b in re.compile(r"[{}]").finditer(t, i):
            depth += 1 if b[0] == "{" else -1
            if not depth:
                i = b.end()
                break
        c = m[1]
        if not c:
            head = re.search(r"(\w+)::~?\w+\s*\(", m[0])
            c = head[1] if head else None
        yield c, m.start(), i


def closure(c, graph):
    out, todo = set(), [c]
    while todo:
        for b in graph.get(todo.pop(), ()):
            if b not in out:
                out.add(b)
                todo.append(b)
    return out


def walk(p):
    if os.path.isfile(p):
        yield p
    for dirpath, dirs, files in os.walk(p):
        dirs[:] = [d for d in dirs if d not in ("cc", "__pycache__", "compdb", "ghidra")]
        for fn in files:
            if fn.endswith((".py", ".sh", ".txt", ".json", ".md")):
                yield os.path.join(dirpath, fn)


def finish(clashes, skipped, notes, dry, totals="no rows to apply"):
    left_out = sum(1 for _r, why in skipped if why.startswith("REFUSED"))
    print("skipped %d rows%s" % (len(skipped), ", %d of them refused by themselves" % left_out if left_out else ""))
    for r, why in skipped:
        print("  %s: 0x%08X %s -> %s: %s" % (r["where"], r["addr"], r["old"], r["new"], why))
    if notes:
        print("%d warnings" % len(notes))
        for n in notes:
            print("  " + n)
    if clashes:
        print("REFUSED, nothing written: %d clashes" % len(clashes))
        for c in clashes:
            print("  " + c)
        return 1
    print(("dry run, nothing written: " if dry else "applied: ") + totals)
    return 0


def usage_exit(msg):
    print(msg, file=sys.stderr)
    raise SystemExit(2)


if __name__ == "__main__":
    sys.exit(main())
