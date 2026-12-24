#!/bin/bash
# Brings the names that were applied on main into a worker's branch, without the conflicts of a plain merge.
#
#     cd <worktree> && ~/tricky-workers/round3/names/follow.sh [<before>..]<names commit> [<main ref>]
#
# <names commit>: the last of the commits on main that hold the output of apply.py, apply_appman.sh and apply_members.py, and nothing
# else. <before>: the commit before the first of them (without it: the parent). <main ref>: origin/main or main, whichever has the
# names commit. Steps:
#   1. stop if anything is uncommitted; keep the old tip as the branch <branch>-before-<names commit>
#   2. merge <before>
#   3. make the same renames here: apply.py --follow with the rows of names/applied.tsv that these commits put in, apply_appman.sh, and
#      apply_members.py with the rows of names/applied-members.tsv if these commits put the members in
#   4. compare with the names commit: a file the worker never touched must be identical, a touched one must have the worker's own
#      lines and no more, and no old name may be left. If not, the renames are undone and the script stops
#   5. commit, merge the names commit with `-s ours` (step 4 has shown that nothing of it is missing), merge main
#   6. show that the source differs from main only in the worker's own files
# After a conflict (steps 2 and 5): solve it, commit, and run the same line again: it goes on from there.
# FOLLOW_SEEN="<file> ..." goes on in step 4 for touched files that you have looked at yourself.
# It commits with git's identity: set the GIT_AUTHOR_* and GIT_COMMITTER_* variables first.
set -u
export LC_ALL=C
HERE=$(cd "$(dirname "$0")" && pwd)
stop() { echo "STOP: $*" >&2; exit 1; }
[ $# -ge 1 ] && [ $# -le 2 ] || { sed -n '2,19p' "$0"; exit 2; }
top=$(git rev-parse --show-toplevel) && cd "$top" || exit 1
last=${1##*..}
names=$(git rev-parse -q --verify "$last^{commit}") || stop "$last is no commit here"
case "$1" in *..*) before=${1%%..*} ;; *) before=$names^ ;; esac
before=$(git rev-parse -q --verify "$before^{commit}") || stop "${1%%..*} is no commit here"
[ -n "$(git rev-list "$before..$names")" ] && [ -z "$(git rev-list --merges "$before..$names")" ] &&
    [ "$(git merge-base "$before" "$names")" = "$before" ] || stop "$1 must be plain commits, one after the other"
short=$(git rev-parse --short=8 "$names")
main=
for ref in ${2:-origin/main main}; do
    git rev-parse -q --verify "$ref^{commit}" >/dev/null && git merge-base --is-ancestor "$names" "$ref" && { main=$ref; break; }
done
[ -n "$main" ] || stop "${2:-neither origin/main nor main} doesn't have $short: update it, or give the ref as the second argument"
branch=$(git symbolic-ref -q --short HEAD) || stop "no branch is checked out"
for b in main master "$main"; do [ "$branch" != "$b" ] || stop "this is for a worker's branch, not for $branch"; done
for f in MERGE_HEAD CHERRY_PICK_HEAD REVERT_HEAD rebase-merge rebase-apply; do
    [ ! -e "$(git rev-parse --git-path $f)" ] || stop "a merge, rebase or cherry-pick is still open here"
done
dirty=$(git status --porcelain --untracked-files=no; git status --porcelain -- src include config doc | grep '^??')
[ -z "$dirty" ] || { echo "$dirty" | head -20; stop "uncommitted changes: commit them first"; }
old=$branch-before-$short          # the tip before anything was done
own=refs/follow/$short/$branch     # the tip after step 2: names commit's parent plus the worker's own work
T=$(mktemp -d "$(git rev-parse --absolute-git-dir)/follow.XXXXXX") || exit 1
trap 'rm -rf "$T"' EXIT

if ! git merge-base --is-ancestor "$names" HEAD; then
    git rev-parse -q --verify "refs/heads/$old" >/dev/null || git branch --no-track "$old" HEAD || exit 1
    echo "old tip: branch $old ($(git rev-parse --short=8 "$old"))"
    git merge -q --no-edit "$before" || stop "conflict with main as it was before the names: solve it, commit, run this again"
    git update-ref "$own" HEAD || exit 1

    git show "$before:config/us/symbol_addrs.txt" > "$T/before" && git show "$names:config/us/symbol_addrs.txt" > "$T/after" || exit 1
    python3 -B - "$HERE/applied.tsv" "$T/before" "$T/after" "$HERE/applied-members.tsv" "$T/with-members" > "$T/rows.tsv" <<'PY' || exit 1
import os, re, sys
def table(p):
    out = {}
    for m in re.finditer(r"^[ \t]*([^\s/=]+)[ \t]*=[ \t]*0x([0-9A-Fa-f]+)[ \t]*;", open(p, encoding="latin-1").read(), re.M):
        out.setdefault(int(m[2], 16), set()).add(m[1])
    return out
before, after = table(sys.argv[2]), table(sys.argv[3])
has = lambda t, a, n: any(s == n or s.startswith(n + "__") for s in t.get(a, ()))
for line in open(sys.argv[1], encoding="utf-8-sig"):
    f = line.rstrip("\r\n").split("\t")
    if len(f) == 6 and re.fullmatch(r"(0[xX])?[0-9A-Fa-f]{1,8}", f[0]):
        a = int(f[0], 16)
        if has(after, a, f[2]) and not has(before, a, f[2]):
            print(line.rstrip("\r\n"))
# The members went in with the slots, and those have addresses: did these commits name one?
if os.path.isfile(sys.argv[4]):
    slots = [f for f in (l.rstrip("\r\n").split("\t") for l in open(sys.argv[4], encoding="utf-8-sig")) if len(f) == 6 and
             re.fullmatch(r"(0[xX])?[0-9A-Fa-f]{1,8}", f[0])]
    if any(has(after, int(f[0], 16), f[2]) and not has(before, int(f[0], 16), f[2]) for f in slots):
        open(sys.argv[5], "w").close()
PY
    [ -s "$T/rows.tsv" ] || stop "applied.tsv has no row that $short put in: is it the names commit?"
    undo() { git reset -q --hard "$own"; stop "$* (the renames are undone; the old tip is $old)"; }
    python3 -B "$HERE/apply.py" --follow --desc . "$T/rows.tsv" > "$T/log" 2>&1 || { tail -20 "$T/log"; undo "apply.py failed"; }
    tail -1 "$T/log"
    if git grep -q D_00337C58 "$before" -- src && ! git grep -q D_00337C58 "$names" -- src; then
        "$HERE/apply_appman.sh" . || undo "apply_appman.sh failed"
    fi
    if [ -e "$T/with-members" ]; then
        python3 -B "$HERE/apply_members.py" --desc -j4 --work "$T/members" . "$HERE/applied-members.tsv" > "$T/log" 2>&1 ||
            { tail -30 "$T/log"; undo "apply_members.py failed"; }
        grep 'REFUSED\|refused' "$T/log" | tail -n +2 | head; tail -1 "$T/log"
    fi

    # ---- step 4
    git diff --no-renames --name-only "$before" "$own" | sort > "$T/touched"
    git diff --no-renames --name-only "$names" | sort > "$T/differs"
    comm -13 "$T/touched" "$T/differs" > "$T/wrong"
    if [ -s "$T/wrong" ]; then
        head -20 "$T/wrong"
        undo "$(wc -l < "$T/wrong") file(s) that this branch never touched differ from the names commit"
    fi
    # Of a touched file, the diff against main must be the same before and after the renames: as many lines, and the same ones but
    # for the names.
    python3 -B - "$names" "$own" "$T/rows.tsv" "$T/touched" "$before" "$HERE/applied-members.tsv" > "$T/look" <<'PY' || { cat "$T/look"; undo "a touched file doesn't fit"; }
import collections, os, re, subprocess, sys
names, own, rows, touched, first, members = sys.argv[1:]
new = {}
for line in open(rows, encoding="utf-8"):
    f = line.rstrip("\n").split("\t")
    new[f[1]] = f[2]
# A member's new name depends on its class, which a line doesn't say: old and new names of members count as the same word here.
either = set()
if os.path.isfile(members):
    for line in open(members, encoding="utf-8-sig"):
        f = line.rstrip("\r\n").split("\t")
        either.update(f[2:4] if len(f) == 8 else f[1:3] if len(f) == 6 else ())
word = re.compile(r"[A-Za-z_]\w*")
token = re.compile(r"(?<![A-Za-z0-9_])((?:func|D)_[0-9A-F]{8})(?=__|(?![A-Za-z0-9_]))")
def git(*a):
    return subprocess.run(["git", *a], stdout=subprocess.PIPE, check=True).stdout.decode("latin-1")
def lines(*a):
    """the lines a diff takes out and puts in, with the new names, without regard to spaces and to our comments"""
    out = collections.Counter()
    for l in git("diff", "--no-renames", "--no-color", "-U0", *a).splitlines():
        if l[:1] in "+-" and not l.startswith(("+++ ", "--- ")):
            text = re.sub(r"\s+", "", token.sub(lambda m: new.get(m[1], m[1]), l[1:].replace("cAppMan::TheAppMan", "D_00337C58")))
            text = word.sub(lambda m: "@" if m[0] in either else m[0], text)
            text = re.sub(r"(//type:func.*?)descriptive$", r"\1", text)
            if text and not text.startswith("//Descriptivename:"):
                out[l[0], text] += 1
    return out
seen, bad = set(os.environ.get("FOLLOW_SEEN", "").split()), 0
for p in open(touched).read().splitlines():
    if not p.startswith(("src/", "include/", "config/", "doc/")):
        continue
    why = []
    was, now = lines(first, own, "--", p), lines(names, "--", p)
    why += ["only before: %s %s" % k for k in list(was - now)[:4]] + ["only after: %s %s" % k for k in list(now - was)[:4]]
    if os.path.exists(p):
        show = lambda rev: subprocess.run(["git", "show", rev + ":" + p], stdout=subprocess.PIPE,
                                          stderr=subprocess.DEVNULL).stdout.decode("latin-1")
        main_text, before = show(names), show(first)
        text = open(p, encoding="latin-1", newline="").read()
        left = {m[1] for m in token.finditer(text) if m[1] in new} - {m[1] for m in token.finditer(main_text)}
        why += ["old name still there: " + n for n in sorted(left)]
        note = "// Descriptive name:"
        gone = [l.strip() for l in main_text.splitlines() if l.strip().startswith(note) and l.strip() not in before and
                l.strip() not in text]
        why += ["comment of the names commit not here: " + l[:100] for l in gone]
    if why:
        print(p + (" (looked at)" if p in seen else ""), *why[:10], sep="\n    ")
        bad += p not in seen
sys.exit(1 if bad else 0)
PY
    cat "$T/look"
    echo "compared with $short: the $(wc -l < "$T/touched") touched files are checked line by line, all others are identical"

    # ---- step 5
    git commit -q -a -m "Take over the names of $short" || undo "the commit failed"
    git merge -q -s ours --no-edit "$names" || stop "the merge with $short failed"
fi
git rev-parse -q --verify "$own" >/dev/null || stop "$short is in this branch already, and not by this script: nothing to do"
git merge -q --no-edit "$main" || stop "conflict with $main as it is now: solve it, commit, run this again"

# ---- step 6: against main. A difference outside the worker's own files means that a merge lost something of main
git diff --no-renames --name-only "$before" "$own" | sort > "$T/touched"
git diff --no-renames --name-only "$main" HEAD | sort > "$T/differs"
comm -13 "$T/touched" "$T/differs" > "$T/wrong"
echo; echo "against $main ($(git rev-parse --short=8 "$main")):"
git diff --no-renames --stat=120 "$main" HEAD | tail -40
if [ -s "$T/wrong" ]; then
    cat "$T/wrong"
    stop "these files differ from $main, but this branch had no change of its own in them: look at them before you go on (old tip: $old)"
fi
echo "OK: differs from $main only in $(wc -l < "$T/differs") file(s) this branch changed itself. Old tip: $old. Build and check as usual."
