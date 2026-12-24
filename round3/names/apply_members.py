#!/usr/bin/env python3
"""Rename class members and virtual slots from the naming lists (round 3) in a worktree. The compiler finds the uses.

usage: python3 apply_members.py [--dry-run] [-v] [--desc] [--record | --follow] [-jN] [--work DIR] <worktree> <list.tsv>...

Two kinds of lists, told apart by their columns:
  members (8): class, offset, old member, new member, type, source, evidence, confidence
  slots (6):   address, old name, new name, source, evidence, confidence; old names are unknownSlotN, and only cFE3DThing and the
               classes derived from it are renamed (--slot-root CLASS for another root). A slot number that two branches of the
               tree introduce separately is two slots, and each has a name of its own.
Only rows with confidence "high" are applied, and DESC rows only with --desc. A DESC name gets apply.py's comment
`// Descriptive name: ...` above its declaration, and a slot also `descriptive` in symbol_addrs.txt.

How a use is found: in a copy of src/ and include/, every use of a listed old name gets a name of its own (Unknown04zq17q), and
the units are compiled, without output. The compiler then says for each one `class cFoo' has no member named `Unknown04zq17q',
which gives the class. Those get their old name back, and the next round finds the uses behind them (a->b->c), until nothing new
comes. The code under #ifdef SKIP_ASM is compiled too; what is left is tried once more without SKIP_ASM. Then the renamed copy is
compiled, and if that gives an error the untouched copy doesn't give, nothing is written.

Refused by itself, the other rows go on: a member of a union or of an unnamed struct; an old name that a base or derived class
also declares; several definitions of the class that differ; an offset that isn't the declaration's; a new name that the class, a
base or a derived class has, that is a macro, a type or a keyword, or that a method of the class already uses for something else.
A slot is all or nothing: the list needs every address of it. A use that no compile gives a class for is listed, not renamed. So
is every comment that still says the old name.

--record adds the rows that were applied to names/applied-members.tsv (--applied FILE for another; never with --dry-run).
--follow is for a worker's tree after the rename is on main and in that tree: it takes only the rows that --record wrote, DESC rows
too, and only where the tree's declaration has the new name already. The uses of the old name get the new one.
The copy is made in --work (default: scratch-members beside this script) and removed afterwards. No Wine: 991111's native compiler
of the worktree, or of ~/SSXTrickyDecomp. Exit codes: 0 done (or a clean dry run), 1 nothing written, 2 wrong usage.
"""
import argparse, collections, concurrent.futures, os, re, shutil, subprocess, sys

sys.dont_write_bytecode = True
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import apply as A

MAIN = os.path.expanduser("~/SSXTrickyDecomp")
SRC_EXT = (".h", ".c", ".cpp", ".inc")
FLAGS = "-Iinclude -Isrc -isystem include/sdk/ee -isystem include/gcc -O0 -G0 -w -S -o /dev/null".split()
MARK = re.compile(r"(\w+?)zq(\d+)q")
TOKEN = re.compile(r"""(?P<com>//(?:[^\n\\]|\\.|\\\r?\n)*|/\*.*?\*/)|(?P<str>"(?:\\.|[^"\\\n])*"|'(?:\\.|[^'\\\n])*')
    |(?P<pre>^[ \t]*\#(?:[^\n\\/]|\\\r?\n|\\.|/(?![/*]))*)|(?P<id>[A-Za-z_]\w*)|(?P<num>\d[\w.]*)|(?P<op>->|::|[{}();.])""",
                   re.X | re.S | re.M)
HEAD = re.compile(r"\b(class|struct|union)\b\s*(\w+)?\s*(?::(?!:)([^;{}()]*))?$")
METHOD = re.compile(r"(\w+)\s*(?:<[^<>;{}()]*>)?\s*::\s*(?:~?\s*\w+|operator[^(]*)\s*\(")

Class = collections.namedtuple("Class", "name file kind bases decls")   # decls: {name: [Decl]}
Decl = collections.namedtuple("Decl", "file at line union anon offset")
Use = collections.namedtuple("Use", "file at name how cls func")        # func: a number for the function it is in; how: bare, use, qual (X::name, cls is X) or param


class Scan:
    """What one file says about the wanted names."""
    def __init__(self, path, text, names):
        self.path, self.text, self.names = path, text, names
        self.uses, self.bare, self.comments, self.classes, self.strings = [], [], [], [], []
        self.stack, self.pending = [], []    # stack entries: (kind, class name, Class or None, class of the method, function)
        self.start = self.parens = 0
        wanted = re.compile(r"(?<!\w)(?:%s)(?!\w)" % "|".join(sorted(names, key=len, reverse=True)))
        saved, prev, prev2, end = [], "", "", 0
        for m in TOKEN.finditer(text):
            kind, tok = m.lastgroup, m[0]
            if kind == "com":
                self.comments += [(path, m.start() + h.start(), h[0], self.owner(), m.end(), tok) for h in wanted.finditer(tok)]
                continue
            if kind == "pre":
                word = re.match(r"\s*#\s*(\w*)", tok)[1]
                if word in ("if", "ifdef", "ifndef"):
                    saved.append((list(self.stack), self.parens))
                elif word in ("else", "elif") and saved:
                    self.stack, self.parens = list(saved[-1][0]), saved[-1][1]
                elif word == "endif" and saved:
                    saved.pop()
                elif word == "define":
                    self.uses += [Use(path, m.start() + h.start(), h[0], "use", None, None) for h in wanted.finditer(tok)]
                if not self.parens:
                    self.start = m.end()
                continue
            if kind == "str":
                self.strings += [(path, m.start() + h.start(), h[0]) for h in wanted.finditer(tok)]
            elif kind == "op":
                self.punctuation(m, tok)
            elif kind == "id" and tok in names:
                self.name(m.start(), tok, "" if text[end:m.start()].strip() else prev, prev2)   # not for X::*name
            prev2, prev, end = prev, tok, m.end()

    def owner(self):
        """The class whose method (or body) this is."""
        for kind, name, cls, method, _f in reversed(self.stack):
            if method or (cls and name):
                return method or name
        return None

    def func(self):
        return self.stack[-1][4] if self.stack else None

    def punctuation(self, m, tok):
        if tok == "(":
            self.parens += 1
        elif tok == ")":
            self.parens = max(0, self.parens - 1)
        elif tok == "{":
            head = re.sub(r"^[ \t]*#[^\n]*", "", A.strip_comments(self.text[self.start:m.start()]), flags=re.M).rstrip()
            h = HEAD.search(head)
            if h and not self.parens:
                bases = re.findall(r"(\w+)\s*(?:,|$)", re.sub(r"<[^<>]*>", "", h[3] or ""))
                c = Class(h[2] or "", self.path, h[1], bases, collections.defaultdict(list))
                self.classes.append(c)
                self.stack.append((h[1], h[2] or "", c, None, None))
            elif re.search(r"\bnamespace\b|\bextern$", head):
                self.stack.append(("name", "", None, None, None))
            else:
                q = METHOD.search(head)
                self.stack.append(("code", "", None, q[1] if q else self.owner(), self.func() or m.start()))
                self.bare += [(self.path, at, name, self.owner(), self.func()) for at, name in self.pending if at >= self.start]
            self.pending, self.start, self.parens = [], m.end(), 0
        elif tok == "}":
            if self.stack:
                self.stack.pop()
            self.pending, self.start, self.parens = [], m.end(), 0
        elif tok == ";" and not self.parens:
            self.pending, self.start = [], m.end()

    def name(self, at, tok, prev, prev2):
        if prev == "::":
            self.uses.append(Use(self.path, at, tok, "qual", prev2, None))
            return
        member = prev in (".", "->")
        top = self.stack[-1] if self.stack else None
        if top and top[2] and not member:
            if not self.parens and re.search(r"\)\s*:(?!:)", A.strip_comments(self.text[self.start:at])):
                self.uses.append(Use(self.path, at, tok, "use", self.owner(), None))     # a constructor's initialiser
                return
            if not self.parens or re.search(r"\(\s*(?:\w+\s*::\s*)?\*+\s*$", self.text[self.start:at]):
                kinds = []                   # up to the innermost class with a name
                for s in reversed(self.stack):
                    if not s[2]:
                        break
                    kinds.append(s)
                    if s[1]:
                        break
                line = self.text.rfind("\n", 0, at) + 1
                off = re.match(r"\s*/\*\s*0x([0-9A-Fa-f]+)", self.text[line:at])
                holder = kinds[-1]
                holder[2].decls[tok].append(Decl(self.path, at, line, any(s[0] == "union" for s in kinds),
                                                 len(kinds) > 1 or not holder[1], int(off[1], 16) if off else None))
                return
            self.pending.append((at, tok))
            self.uses.append(Use(self.path, at, tok, "param", self.owner(), None))
            return
        if not member:
            if top and top[0] == "code":
                self.bare.append((self.path, at, tok, self.owner(), self.func()))
            else:
                self.pending.append((at, tok))
        self.uses.append(Use(self.path, at, tok, "bare" if not member and self.func() else "use", self.owner(), self.func()))


def is_declared(text, at, name):
    """Whether this is a local's or a parameter's declaration, as far as the text shows it."""
    before = re.search(r"(\w+|[*&>])\s*$", text[max(0, at - 80):at])
    return bool(before and before[1] not in ("return", "else", "case", "goto", "new", "delete", "sizeof", "throw", "do")
                and (before[1] not in "*&>" or re.search(r"\w\s*[*&>]+\s*$", text[max(0, at - 80):at]) and re.match(r"\s*(?:[,);\[]|=[^=])", text[at + len(name):]))
                and re.match(r"\s*(?:[,);\[(]|=[^=])", text[at + len(name):]))


def line_of(text, at):
    return text.count("\n", 0, at) + 1


def main():
    p = argparse.ArgumentParser(add_help=False)
    p.error = lambda msg: A.usage_exit("%s\n%s" % (msg, __doc__.split("\n\n")[1]))
    for f in ("--dry-run", "-v", "--desc", "--follow", "--record"):
        p.add_argument(f, action="store_true")
    p.add_argument("-j", type=int, default=4)
    p.add_argument("--slot-root", default="cFE3DThing")
    p.add_argument("--work", default=os.path.join(os.path.dirname(os.path.abspath(__file__)), "scratch-members"))
    p.add_argument("--applied", default=os.path.join(os.path.dirname(os.path.abspath(__file__)), "applied-members.tsv"))
    p.add_argument("root")
    p.add_argument("lists", nargs="+")
    o = p.parse_args()
    root = os.path.abspath(o.root)
    if not os.path.isfile(os.path.join(root, A.SYMS)):
        A.usage_exit("%s is not a worktree: it has no %s" % (root, A.SYMS))
    if o.follow and (o.record or not os.path.isfile(o.applied)):
        A.usage_exit("--follow needs %s, the rows that are on main, and goes without --record" % o.applied)
    skipped, notes = [], []
    members, slots, fatal = read_lists(o, skipped)
    if fatal or not members + slots:
        return report(o, skipped, notes, fatal, "no rows to apply")
    names = {r["old"] for r in members + slots} | {r["new"] for r in members + slots}

    # ---- the tree
    texts = {}
    for d in A.DIRS:
        for dirpath, dirs, files in os.walk(os.path.join(root, d)):
            dirs.sort()
            for fn in sorted(files):
                if fn.endswith(A.EXT):
                    q = os.path.join(dirpath, fn)
                    with open(q, encoding="latin-1", newline="") as fh:
                        texts[os.path.relpath(q, root)] = fh.read()
    code = {q: t for q, t in texts.items() if q.startswith(("src/", "include/")) and q.endswith(SRC_EXT)}
    scans = [Scan(q, t, names) for q, t in code.items()]
    defs = collections.defaultdict(list)
    for s in scans:
        for c in s.classes:
            if c.name:
                defs[c.name].append(c)
    defs = dict(defs)
    parents = {n: {b for c in cs for b in c.bases} for n, cs in defs.items()}
    children = collections.defaultdict(set)
    for n, bs in parents.items():
        for b in bs:
            children[b].add(n)

    def declares(cls, name):
        return any(name in c.decls for c in defs.get(cls, ()))

    # ---- which declarations change: (class, old name) -> row. A row's group is what is refused as a whole.
    action = {}
    if slots:
        if o.slot_root not in defs:
            return report(o, skipped, notes, ["%s is not declared" % o.slot_root], "")
        slot_actions(o, slots, texts[A.SYMS], declares, parents, children, action, skipped, notes)
    for r in members:
        cls, old = r["cls"], r["old"]
        ds = [c.decls[old] for c in defs.get(cls, ()) if old in c.decls]
        kin = (A.closure(cls, parents) | A.closure(cls, children)) - {cls}
        twice = sorted(k for k in kin if declares(k, old))
        why = None
        if o.follow and ds:
            skipped.append((r, "%s still declares the old name: not applied on main" % cls))
            continue
        if cls not in defs:
            why = "there is no class %s" % cls
        elif not ds:
            if o.follow and declares(cls, r["new"]):
                action[cls, old] = r
                continue
            why = "%s declares no %s" % (cls, old)
        elif any(d.union for x in ds for d in x):
            why = "it is a member of a union"
        elif any(d.anon for x in ds for d in x):
            why = "it is a member of an unnamed struct"
        elif any(len(x) > 1 for x in ds):
            why = "%s declares it more than once" % cls
        elif len(defs[cls]) > 1 and (len(ds) < len(defs[cls]) or len({x[0].offset for x in ds}) > 1 or ds[0][0].offset is None):
            why = "%s has definitions that differ: %s" % (cls, ", ".join(sorted(c.file for c in defs[cls])))
        elif ds[0][0].offset not in (None, r["off"]):
            why = "it is at 0x%X, not 0x%X" % (ds[0][0].offset, r["off"])
        elif twice:
            why = "%s declares %s too (base or derived class)" % (", ".join(twice), old)
        if why:
            skipped.append((r, "REFUSED, " + why))
        else:
            action[cls, old] = r

    # ---- is the new name free?
    macros = {m for t in code.values() for m in re.findall(r"^[ \t]*#[ \t]*define[ \t]+(\w+)", t, re.M)}
    bare = collections.defaultdict(list)
    for s in scans:
        local = {(name, f) for q, at, name, _c, f in s.bare if is_declared(code[q], at, name)}
        busy = collections.defaultdict(set)
        for u in s.uses:
            if u.how == "bare":
                busy[u.func].add(u.name)
        for q, at, name, cls, f in s.bare:
            if cls:
                bare[name].append((q, at, cls, busy[f] if (name, f) in local else None))
    refused = {}
    for (cls, old), r in action.items():
        new, down = r["new"], A.closure(cls, children) | {cls}
        line = A.closure(cls, parents) | down
        why = None
        clash = sorted(c for c in line if declares(c, new)) if not o.follow else []
        clash += sorted(c for (c, n), v in action.items() if c in line and v["new"] == new and v["group"] != r["group"])
        hit = [] if o.follow else sorted({"%s:%d" % (q, line_of(code[q], at)) for q, at, c, busy in bare[new]
                                             if c in down and (busy is None or old in busy)})   # a local of that name does no harm else
        if new in macros:
            why = "%s is a macro" % new
        elif new in defs:
            why = "%s is a type name" % new
        elif clash:
            why = "%s has %s already, or gets it from another row" % (", ".join(clash), new)
        elif hit:
            why = "a method already uses the name %s for something else: %s" % (new, ", ".join(hit[:3]))
        if why:
            refused[r["group"]] = why
    drop(action, refused, members + slots, skipped)

    # ---- which class does each use belong to?
    used = {old for _c, old in action}
    marks = sorted((u for s in scans for u in s.uses if u.name in used), key=lambda u: (u.file, u.at))

    def owners(cls, name):
        """The nearest classes that declare the name, from cls upwards."""
        level, done = {cls}, set()
        while level:
            hit = {c for c in level if declares(c, name) or (o.follow and (c, name) in action)}
            if hit:
                return hit
            done |= level
            level = {b for c in level for b in parents.get(c, ())} - done
        return set()

    found = collections.defaultdict(set)      # number in marks -> owners
    other = {}                                # number in marks -> a type that declares no such name here (an unnamed struct)
    for i, u in enumerate(marks):
        if u.how == "qual":
            found[i] |= owners(u.cls, u.name)

    def settled(i):
        """The name to compile a known use with: with --follow the declaration may have the new one already."""
        for c in found.get(i, ()):
            r = action.get((c, marks[i].name))
            if r and not declares(c, marks[i].name):
                return r["new"]
        return marks[i].name

    work = os.path.join(o.work, "%s-%d" % (os.path.basename(root), os.getpid()))
    try:
        for d in ("src", "include"):
            shutil.copytree(os.path.join(root, d), os.path.join(work, d))
        compiler = Compiler(o.j, root, work, code)
        rounds = search(compiler, code, marks, found, other, owners, settled, o.v)

        # ---- a use that can belong to two classes
        refused = {}
        for i, own in found.items():
            hit = [action[c, marks[i].name] for c in own if (c, marks[i].name) in action]
            if hit and (len(hit) < len(own) or len({r["new"] for r in hit}) > 1):
                for r in hit:
                    refused[r["group"]] = "a use can belong to %s: %s:%d" % (
                        " or ".join(sorted(own)), marks[i].file, line_of(code[marks[i].file], marks[i].at))
        drop(action, refused, members + slots, skipped)

        # ---- the new texts
        edits, comments, uses = collections.defaultdict(dict), collections.defaultdict(dict), 0
        for (cls, old), r in action.items():
            for c in defs[cls]:
                for d in c.decls.get(old, ()):
                    edits[d.file][d.at] = (old, r["new"])
                    if r["desc"]:
                        comments[d.file][d.line] = r["what"]
        declared = sum(map(len, edits.values()))
        renamed_in = collections.defaultdict(set)
        for i, own in found.items():
            u = marks[i]
            r = next((action[c, u.name] for c in own if (c, u.name) in action), None)
            if r:
                edits[u.file][u.at] = (u.name, r["new"])
                uses += 1
                renamed_in[u.file].add(u.name)
        ours = {r["addr"] for r in slots if r["desc"] and r["group"] in {v["group"] for v in action.values()}}
        changed = {}
        for q, t in texts.items():
            new_t = splice(t, edits.get(q, {}), comments.get(q, {}))
            if slots:
                def mangled(m):
                    r = action.get((A.class_of(m[0], m[1]), m[1]))
                    return r["new"] + m[2] if r else m[0]
                new_t = re.sub(r"(?<!\w)(unknownSlot\d+)(__\w+)", mangled, new_t)
                if q == A.SYMS:
                    symbol = re.compile(r"^[ \t]*([^\s/=]+)[ \t]*=[ \t]*0x([0-9A-Fa-f]+)[ \t]*;", re.M)
                    new_t = A.mark_entries(new_t, symbol, lambda _n, a: a in ours)
            if new_t != t:
                changed[q] = new_t

        # ---- does the renamed copy compile?
        for q in code:
            compiler.write(q, code[q])
        units = compiler.units({q for q in changed if q in code})
        before = compiler.run(units)
        for q, t in changed.items():
            if q in code:
                compiler.write(q, t)
        after = compiler.run(units)
        broken = [u for u in units if errors(before[u])]
        for u in units:
            fatal += ["%s: %s" % (u, e) for e in sorted(errors(after[u]) - (set() if o.follow else errors(before[u])))[:5]]
        if broken and not o.follow:
            notes.append("%d of the %d units give an error here before the rename already: %s" % (len(broken), len(units), ", ".join(broken[:8])))
    finally:
        shutil.rmtree(work, ignore_errors=True)

    # ---- what is left
    live = {k[1] for k in action}
    open_uses = [u for i, u in enumerate(marks) if not found.get(i) and i not in other and u.name in live]
    if open_uses:
        notes.append("%d uses that no compile gives a class for, not renamed:" % len(open_uses))
        notes += ["  %s:%d %s" % (u.file, line_of(code[u.file], u.at), u.name) for u in open_uses]
    unnamed = collections.Counter((marks[i].file, cls) for i, cls in other.items() if not found.get(i) and marks[i].name in live)
    if unnamed:
        notes.append("left alone, uses in types without such a member (unnamed structs): " + ", ".join(
            "%d in %s of %s" % (n, cls, q) for (q, cls), n in sorted(unnamed.items())))
    notes += ["%s:%d: a string says %s" % (q, line_of(code[q], at), n) for s in scans for q, at, n in s.strings if n in live]
    stale = stale_comments(scans, code, texts, action, owners, renamed_in)
    if stale:
        notes.append("%d comments still say an old name (line numbers before the rename):" % len(stale))
        notes += ["  " + s for s in stale]
    if o.v:
        for (cls, old), r in sorted(action.items()):
            print("  %s::%s -> %s" % (cls, old, r["new"]))
    if not fatal and not o.dry_run:
        for q, t in changed.items():
            full = os.path.join(root, q)
            mode = os.stat(full).st_mode
            with open(full + ".apply-tmp", "w", encoding="latin-1", newline="") as fh:
                fh.write(t)
            os.chmod(full + ".apply-tmp", mode)
            os.replace(full + ".apply-tmp", full)
        if o.record:
            groups = {r["group"] for r in action.values()}
            had = open(o.applied, encoding="utf-8").read() if os.path.isfile(o.applied) else ""
            with open(o.applied, "a", encoding="utf-8", newline="") as fh:
                fh.writelines(r["line"] + "\n" for r in members + slots if r["group"] in groups and r["line"] + "\n" not in had)
    kept = {r["group"] for r in action.values()}
    return report(o, skipped, notes, fatal, "%d of %d member rows, %d of %d slot rows; %d declarations and %d uses in %d files; "
                  "%d rounds, %d units compile as before" % (
                      sum(r["group"] in kept for r in members), len(members), sum(r["group"] in kept for r in slots), len(slots),
                      declared, uses, len(changed), rounds, len(units)))


def read_lists(o, skipped):
    members, slots, fatal, seen = [], [], [], {}
    applied = {l.rstrip("\r\n") for l in open(o.applied, encoding="utf-8")} if o.follow else None
    for path in o.lists:
        for n, line in enumerate(open(path, encoding="utf-8-sig"), 1):
            f = [x.strip() for x in line.rstrip("\r\n").split("\t")]
            if not line.strip() or line.startswith("#") or f[0].lower() in ("class", "address"):
                continue
            where = "%s:%d" % (os.path.basename(path), n)
            if len(f) == 8 and re.fullmatch(r"0[xX][0-9A-Fa-f]+", f[1]):
                cls, off, old, new, _type, source, evidence, conf = f
                r = dict(cls=cls, off=int(off, 16), old=old, new=new, show="%s::%s -> %s" % (cls, old, new))
            elif len(f) == 6 and re.fullmatch(r"unknownSlot\d+", f[1]) and re.fullmatch(r"(0[xX])?[0-9A-Fa-f]{1,8}", f[0]):
                addr, old, new, source, evidence, conf = f
                r = dict(addr=int(addr, 16), old=old, new=new, show="%s %s -> %s" % (addr, old, new))
            else:
                fatal.append("%s: neither a member row (8 columns) nor a slot row (6 columns, unknownSlotN)" % where)
                continue
            key = (r.get("cls"), r.get("addr"), old)
            r.update(where=where, desc="DESC" in source.upper(), what=A.what_it_does(evidence), group=key, line="\t".join(f))
            why = ("not applied on main (%s)" % os.path.basename(o.applied) if applied is not None and r["line"] not in applied else
                   "descriptive (DESC), needs --desc" if r["desc"] and not (o.desc or o.follow) else
                   "confidence is %r, not high" % conf if conf.lower() != "high" else
                   "REFUSED, the new name isn't a plain identifier" if (not re.fullmatch(r"[A-Za-z_]\w*", new) or "__" in new
                                                                       or new in A.KEYWORDS) else
                   "REFUSED, the evidence doesn't say what it does" if r["desc"] and not r["what"] else None)
            if why:
                skipped.append((r, why))
            elif key in seen:
                if seen[key]["new"] != new:
                    fatal.append("%s: %s, but %s in %s" % (where, r["show"], seen[key]["show"], seen[key]["where"]))
            else:
                seen[key] = r
                (members if "cls" in r else slots).append(r)
    return members, slots, fatal


def slot_actions(o, slots, syms, declares, parents, children, action, skipped, notes):
    """A slot belongs to the class that introduces it: that class and the ones below it are one group with one new name."""
    family = {o.slot_root} | A.closure(o.slot_root, children)
    at_addr = collections.defaultdict(set)
    for m in re.finditer(r"^[ \t]*([A-Za-z]\w*?)(__\w+)[ \t]*=[ \t]*0x([0-9A-Fa-f]+)", syms, re.M):
        at_addr[int(m[3], 16)].add((m[1], A.class_of(m[1] + m[2], m[1])))
    by_old = collections.defaultdict(list)
    for r in slots:
        by_old[r["old"]].append(r)
    for old, rows in sorted(by_old.items()):
        known = {old} | ({r["new"] for r in rows} if o.follow else set())
        having = {c for c in family if any(declares(c, n) for n in known)}
        symbol = {a: c for a, ns in at_addr.items() for n, c in ns if n in known and c in family}
        tops = {c for c in having if not (A.closure(c, parents) - {c}) & having}
        placed = set()
        for top in sorted(tops):
            branch = {c for c in having if c == top or top in A.closure(c, parents)}
            group = [r for r in rows if symbol.get(r["addr"]) in branch]
            if not group:
                notes.append("%s of %s and below has no row: it keeps the name" % (old, top))
                continue
            placed |= {id(r) for r in group}
            missing = {a for a, c in symbol.items() if c in branch} - {r["addr"] for r in group}
            above = {k for c in branch for k in A.closure(c, parents)} - branch
            why = None
            if o.follow and not declares(top, group[0]["new"]):
                skipped += [(r, "not in this tree's %s: not applied on main" % top) for r in group]
                continue
            if len({r["new"] for r in group}) > 1:
                why = "the slot has several new names below %s: %s" % (top, ", ".join(sorted({r["new"] for r in group})))
            elif missing and not o.follow:
                why = "the list lacks %s" % ", ".join("0x%08X" % a for a in sorted(missing))
            elif any(declares(c, old) for c in above):
                why = "a class outside the branch declares it too: %s" % ", ".join(sorted(c for c in above if declares(c, old)))
            if why:
                skipped += [(r, "REFUSED, " + why) for r in group]
                continue
            for r in group:
                r["group"] = (top, old)
            for c in branch:
                action[c, old] = next((r for r in group if symbol[r["addr"]] == c), group[0])
        skipped += [(r, "REFUSED, no %s of %s or a class below it is at this address" % (old, o.slot_root)) for r in rows
                    if id(r) not in placed]


def drop(action, refused, rows, skipped):
    gone = {r["group"] for r in action.values()} & set(refused)
    for key in [k for k, r in action.items() if r["group"] in gone]:
        del action[key]
    skipped += [(r, "REFUSED, " + refused[r["group"]]) for r in rows if r["group"] in gone]


def splice(t, edits, comments=()):
    """The text with {offset: (old, new)} put in, and apply.py's comment above the lines at the offsets of comments."""
    out, last = [], 0
    for at, (old, new) in sorted(edits.items()):
        assert t.startswith(old, at)
        out += [t[last:at], new]
        last = at + len(old)
    new_t = "".join(out + [t[last:]])
    if comments:
        moved = [(at, len(new) - len(old)) for at, (old, new) in edits.items()]
        new_t = A.add_comments(new_t, [(at + sum(d for pos, d in moved if pos < at), what) for at, what in dict(comments).items()])
    return new_t


class Compiler:
    def __init__(self, jobs, root, work, code):
        self.jobs, self.work, self.now = jobs, work, dict(code)
        cc = next((d for d in (os.path.join(r, "tools/cc/ee-991111") for r in (root, MAIN)) if os.path.isfile(d + "/bin/ee-gcc")), None)
        if not cc:
            A.usage_exit("no ee-gcc 2.9-ee-991111 in the worktree or in %s" % MAIN)
        self.cc = [cc + "/bin/ee-gcc", "-B%s/lib/gcc-lib/ee/2.9-ee-991111/" % cc]
        includes = {}
        for q, t in code.items():
            includes[q] = set()
            for name in re.findall(r'^[ \t]*#[ \t]*include[ \t]*["<]([^">]+)[">]', t, re.M):
                for d in (os.path.dirname(q), "include", "src", "include/sdk/ee", "include/gcc"):
                    n = os.path.normpath(os.path.join(d, name))
                    if n in code:
                        includes[q].add(n)
        self.reach = {q: {q} | A.closure(q, includes) for q in code if q.startswith("src/") and q.endswith((".c", ".cpp"))}

    def units(self, files):
        return sorted(u for u, reach in self.reach.items() if reach & files)

    def write(self, q, t):
        if self.now[q] != t:
            self.now[q] = t
            with open(os.path.join(self.work, q), "w", encoding="latin-1", newline="") as fh:
                fh.write(t)

    def one(self, unit, skip_asm):
        cxx = ["-xc++", "-fno-exceptions", "-fno-rtti"] if unit.endswith(".cpp") else []
        r = subprocess.run(self.cc[:1] + cxx + self.cc[1:] + FLAGS + ["-DSKIP_ASM"] * skip_asm + [unit], cwd=self.work,
                           stdout=subprocess.PIPE, stderr=subprocess.STDOUT, env={**os.environ, "LC_ALL": "C"})
        return r.stdout.decode("latin-1")

    def run(self, units, skip_asm=True):
        with concurrent.futures.ThreadPoolExecutor(self.jobs) as pool:
            return dict(zip(units, pool.map(lambda u: self.one(u, skip_asm), units)))


def errors(output):
    """The error messages, without line numbers (a comment line moves them)."""
    out = set()
    for line in output.splitlines():
        m = re.match(r"([^\s:]+):(\d+): (.*)", line)
        if m and "warning:" not in m[3]:
            out.add("%s: %s" % (m[1], m[3]))
        elif re.search(r"[Ii]nternal compiler error|No such file|got fatal signal", line):
            out.add(line)
    return out


def plain(name):
    while re.search(r"<[^<>]*>", name):
        name = re.sub(r"<[^<>]*>", "", name)
    return name


def classes_in(output):
    """(mark number, class) for each marked name that an error message speaks of."""
    context = None
    for line in output.splitlines():
        m = re.search(r": In (?:static )?(?:method|function|constructor|destructor) `(.*)':?$", line)
        if m:
            q = re.search(r"(\w+|\{anonymous[^}]*\})::(?:~?\w+|operator[^(]*)\s*\(", plain(m[1]))
            context = q[1] if q else None
            continue
        if line.endswith(": At top level:"):
            context = None
            continue
        for m in MARK.finditer(line):
            before, after = line[:m.start()], line[m.end():]
            t = (re.search(r"`(?:class|struct|union) ([^']*)' has no member named `$", before)
                 or re.search(r"(?:class|struct|union) `([^']*)' does not have any field named `$", before)
                 or re.search(r"(?:no matching function for call to|no method) `([^'(]*)::$", before)
                 or re.match(r"' is not a member of type `([^']*)'", after))
            if t:
                yield int(m[2]), plain(t[1]).split("::")[-1].replace("const", "").strip()
            elif context and re.match(r"' undeclared|\s*\(\.\.\.\)'", after):
                yield int(m[2]), context


def search(compiler, code, marks, found, other, owners, settled, verbose):
    """Compile with marked names until no compile gives another class."""
    files = {u.file for u in marks}
    rounds = 0

    def left():
        return [i for i in range(len(marks)) if not found.get(i) and i not in other]

    def compile_marked(those, skip_asm=True):
        edits = collections.defaultdict(dict)
        asked = set(those)
        for i, u in enumerate(marks):
            name = "%szq%dq" % (u.name, i) if i in asked else settled(i)
            if name != u.name:
                edits[u.file][u.at] = (u.name, name)
        for q in files:
            compiler.write(q, splice(code[q], edits.get(q, {})))
        hits = 0
        for out in compiler.run(compiler.units({marks[i].file for i in those}), skip_asm).values():
            for i, cls in classes_in(out):
                own = owners(cls, marks[i].name)
                hits += bool(own - found[i]) or not own and i not in other
                found[i] |= own
                if not own:
                    other[i] = cls
        if verbose:
            print("  round %d: %d uses without a class, %d after it" % (rounds, len(those), len(set(those) & set(left()))), flush=True)
        return hits

    for skip_asm in (True, False):
        while left():
            rounds += 1
            if not compile_marked(left(), skip_asm):
                break
    # "confused by earlier errors, bailing out" can hide the rest of a unit: one use per file at a time
    again = True
    while again and left():
        again = False
        queue = collections.defaultdict(list)
        for i in left():
            queue[marks[i].file].append(i)
        for turn in range(min(12, max(map(len, queue.values())))):
            rounds += 1
            again |= bool(compile_marked([v[turn] for v in queue.values() if len(v) > turn]))
    return rounds


def stale_comments(scans, code, texts, action, owners, renamed_in):
    out = set()
    classes = collections.defaultdict(set)
    for c, n in action:
        classes[n].add(c)
    for s in scans:
        for q, at, name, cls, end, text in s.comments:
            if name not in classes:
                continue
            if not cls:                      # a comment above a method
                m = METHOD.search(code[q], end, end + 800)
                cls = m[1] if m else None
            if (cls and owners(cls, name) & classes[name]) or any(re.search(r"\b%s\b" % c, text) for c in classes[name]):
                out.add((q, line_of(code[q], at), name, ""))
            elif name in renamed_in.get(q, ()):
                out.add((q, line_of(code[q], at), name, " (maybe another class's)"))
    for q, t in texts.items():
        if q.startswith("doc/"):
            for n, line in enumerate(t.split("\n"), 1):
                out |= {(q, n, m[2], "") for m in re.finditer(r"(?<!\w)(\w+)::(\w+)", line) if owners(m[1], m[2]) & classes.get(m[2], set())}
    return ["%s:%d %s%s" % x for x in sorted(out)]


def report(o, skipped, notes, fatal, totals):
    print("skipped %d rows, %d of them refused by themselves" % (len(skipped), sum(why.startswith("REFUSED") for _r, why in skipped)))
    for r, why in skipped:
        print("  %s: %s: %s" % (r["where"], r["show"], why))
    for n in notes:
        print(n)
    if fatal:
        print("REFUSED, nothing written: %d errors" % len(fatal))
        for f in fatal:
            print("  " + f)
        return 1
    print(("dry run, nothing written: " if o.dry_run else "applied: ") + totals)
    return 0


if __name__ == "__main__":
    sys.exit(main())
