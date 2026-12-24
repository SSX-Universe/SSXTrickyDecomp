#!/bin/sh
# after_push.sh: run once, when round 2 of the names is on main. Puts the applied rows into applied.tsv and applied-members.tsv, and
# gives renames.tsv the new names (functions and globals as whole names, classes inside mangled names too). Copies: *.before-round2.
set -eu
R=$(cd "$(dirname "$0")" && pwd); N=$(dirname "$R"); REG=$(dirname "$(dirname "$N")")/renames.tsv
[ ! -e "$REG.before-round2" ] || { echo "done already"; exit 1; }
cp -p "$REG" "$REG.before-round2"; cp -p "$N/applied.tsv" "$N/applied.tsv.before-round2"; cp -p "$N/applied-members.tsv" "$N/applied-members.tsv.before-round2"
python3 -B - "$R" "$N" "$REG" <<'PY'
import fcntl, os, re, sys
R, N, REG = sys.argv[1:]
def rows(f): return [l.rstrip("\n") for l in open(os.path.join(R, f), encoding="utf-8") if l.strip()]
def add(target, new):
    have = set(l.rstrip("\n") for l in open(target, encoding="utf-8"))
    with open(target, "a", encoding="utf-8") as f:
        f.writelines(l + "\n" for l in new if l not in have)
    return sum(l not in have for l in new)
names = [l for l in rows("globals.tsv") + rows("functions.tsv") if l.startswith("0x")]
print(add(os.path.join(N, "applied.tsv"), names), "rows to applied.tsv")
print(add(os.path.join(N, "applied-members.tsv"), [l for l in rows("members.tsv") if l.endswith("\thigh")]), "rows to applied-members.tsv")
new = {c[1]: c[2] for c in (l.split("\t") for l in names)}
cls = {c[0]: c[1] for c in (l.split("\t") for l in rows("classes.tsv")) if c[-1] == "high"}
token = re.compile(r"(?<![A-Za-z0-9_])((?:func|D)_[0-9A-F]{8})(?=__[CFHQSt\d]|(?![A-Za-z0-9_]))")
mang = re.compile("|".join("%d%s" % (len(o), o) for o in sorted(cls, key=len, reverse=True)))
def fix(s):
    s = token.sub(lambda m: new.get(m[1], m[1]), s)
    return mang.sub(lambda m: (lambda o: "%d%s" % (len(cls[o]), cls[o]))(m[0].lstrip("0123456789")), s)
with open(REG, "r+", encoding="utf-8") as f:
    fcntl.flock(f, fcntl.LOCK_EX)
    out, n = [], 0
    for l in f:
        c = l.rstrip("\n").split("\t")
        if len(c) > 1 and fix(c[1]) != c[1]:
            c[1] = fix(c[1]); n += 1
        out.append("\t".join(c) + "\n")
    f.seek(0); f.writelines(out); f.truncate()
print(n, "names changed in renames.tsv")
PY
