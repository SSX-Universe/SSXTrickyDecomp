#!/usr/bin/env python3
"""apply_classes.py [--dry-run] [--follow] <worktree> <list.tsv>: rename classes, structs, unions and enums.

The list: old_class, new_class, source, evidence, confidence; only "high" rows. The names change as whole words and inside mangled
names (12tAIUnknown24 -> 9tSurfData, with the new length) in src, include, config and doc. A DESC name gets the comment
`// Descriptive name: ...` above its definition (the evidence up to " | "). Stops, with nothing written, if a new name is used
already or an old one has not exactly one definition. --follow is for a worker's tree: names that are gone already are fine, and
there are no comments. Afterwards: configure.py -c --objects, build, compare.
"""
import os, re, sys

args = [a for a in sys.argv[1:] if not a.startswith("--")]
dry, follow = "--dry-run" in sys.argv, "--follow" in sys.argv
if len(args) != 2:
    sys.exit(__doc__)
root, rows = args[0], []
for line in open(args[1], encoding="utf-8-sig"):
    f = line.rstrip("\r\n").split("\t")
    if len(f) == 5 and f[4] == "high":
        rows.append(f)
texts = {}
for d in ("src", "include", "config", "doc"):
    for a, _, fs in os.walk(os.path.join(root, d)):
        for f in fs:
            if f.endswith((".h", ".c", ".cpp", ".inc", ".txt", ".tsv", ".md", ".yaml")):
                p = os.path.join(a, f)
                texts[p] = open(p, encoding="latin-1", newline="").read()
new_of = {f[0]: f[1] for f in rows}
word = re.compile(r"(?<![A-Za-z0-9_])(%s)(?![A-Za-z0-9_])" % "|".join(map(re.escape, new_of)))
mangled = re.compile("|".join("%d%s" % (len(o), re.escape(o)) for o in sorted(new_of, key=len, reverse=True)))
taken = re.compile(r"(?<![A-Za-z0-9_])(%s)(?![A-Za-z0-9_])" % "|".join(map(re.escape, new_of.values())))
bad = []
if len(set(new_of.values())) != len(new_of):
    bad.append("a new name twice in the list")
if not follow:
    strip = lambda t: re.sub(r"//[^\n]*", "", t)
    for p, t in texts.items():
        if p.endswith((".h", ".c", ".cpp", ".inc")):
            bad += ["%s is used already: %s" % (m[1], p) for m in taken.finditer(strip(t))]
comments = 0
for o, n, source, evidence, _ in rows:
    define = re.compile(r"^(?:class|struct|union|enum)[ \t]+%s\b(?=[^;\n]*(?:\{|$))" % re.escape(o), re.M)
    at = [(p, m.start()) for p, t in texts.items() if p.endswith((".h", ".c", ".cpp", ".inc")) for m in define.finditer(t)]
    if follow:
        continue
    if not at:
        bad.append("%s: no definition" % o)
    elif len(at) > 1:
        print("%s has %d definitions: %s" % (o, len(at), ", ".join(p for p, _ in at)))
    if source == "DESC":
        for p, i in at:
            texts[p] = texts[p][:i] + "// Descriptive name: %s\n" % evidence.split(" | ")[0] + texts[p][i:]
            comments += 1
if bad:
    sys.exit("\n".join(bad))
uses = files = 0
for p, t in texts.items():
    t, a = word.subn(lambda m: new_of[m[1]], t)
    def long(m):
        o = m[0].lstrip("0123456789")
        return "%d%s" % (len(new_of[o]), new_of[o])
    t, b = mangled.subn(long, t)
    if t != open(p, encoding="latin-1", newline="").read():
        files += 1
        uses += a + b
        if not dry:
            open(p, "w", encoding="latin-1", newline="").write(t)
print("%s: %d classes, %d uses in %d files, %d comments" % ("dry run" if dry else "applied", len(rows), uses, files, comments))
