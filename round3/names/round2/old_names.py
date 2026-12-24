"""old_names.py <worktree>: old names of round 2 that are still in the C++, with what to write instead."""
import os, re, sys
here = os.path.dirname(os.path.abspath(__file__))
new = {}
for f in ("globals.tsv", "functions.tsv", "classes.tsv", "by_hand.tsv"):
    for l in open(os.path.join(here, f), encoding="utf-8"):
        c = l.rstrip("\n").split("\t")
        a, b = (c[0], c[1]) if len(c) < 6 else (c[1], c[2])
        if len(c) < 5 or c[-1] == "high":
            new[a] = b
word = re.compile(r"(?<!\w)(%s)(?![A-Za-z0-9]|_(?!_))" % "|".join(sorted(map(re.escape, new))))
n = 0
for d, _, fs in os.walk(os.path.join(sys.argv[1], "src")):
    for f in sorted(fs):
        if f.endswith((".h", ".c", ".cpp", ".inc")):
            p = os.path.join(d, f)
            for i, l in enumerate(open(p, encoding="latin-1"), 1):
                for m in word.finditer(l):
                    n += 1
                    print("old name: %s:%d %s -> %s" % (os.path.relpath(p, sys.argv[1]), i, m[1], new[m[1]]))
print("%d uses of old names left" % n)
