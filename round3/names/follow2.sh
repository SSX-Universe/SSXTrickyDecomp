#!/bin/sh
# Brings round 2 of the names into a worker's branch, without the conflicts of a plain merge. (Round 1: follow.sh.)
#
#     cd <worktree> && ~/tricky-workers/round3/names/follow2.sh [<main ref>]      (default: tricky-base)
#
# The names went in as plain commits after refs/names/r2-before. Part of them is what the tools write (functions, globals, members,
# classes), part is by hand (aliases inside gGameData became members, declarations moved to headers, comments, long lines). Two
# helper commits tell the parts apart: refs/names/r2-tools is r2-before with the tools' part, refs/names/r2-tip has main's tree with all.
#   1. stop if anything is uncommitted; keep the old tip as the branch <branch>-before-names2
#   2. merge r2-before
#   3. run the same tools here (names/round2/run_tools.sh); every file the worker never touched must then equal r2-tools'
#   4. commit, merge r2-tools with `-s ours`, merge r2-tip: only the part by hand can conflict, and only in lines the worker changed
#   5. merge the last of the names commits with `-s ours` (it has r2-tip's tree), then main
#   6. show that the source differs from main only in the worker's own files, and list old names that are left
# After a conflict: solve it, commit, and run the same line again: it goes on from there.
# It commits with git's identity: set the GIT_AUTHOR_* and GIT_COMMITTER_* variables first.
set -u
export LC_ALL=C
HERE=$(cd "$(dirname "$0")" && pwd)
stop() { echo "STOP: $*" >&2; exit 1; }
[ $# -le 1 ] || { sed -n '2,19p' "$0"; exit 2; }
top=$(git rev-parse --show-toplevel) && cd "$top" || exit 1
main=${1:-tricky-base}
for r in before tools tip last; do git rev-parse -q --verify "refs/names/r2-$r^{commit}" >/dev/null || stop "no refs/names/r2-$r"; done
has() { git merge-base --is-ancestor "$1" HEAD; }
[ -e "$HERE/applied.tsv.before-round2" ] || stop "names/round2/after_push.sh has not run yet (the coordinator runs it once, after the push)"
git merge-base --is-ancestor refs/names/r2-last "$main" || stop "$main doesn't have the names yet"
branch=$(git symbolic-ref -q --short HEAD) || stop "no branch is checked out"
for b in main master tricky-base "$main"; do [ "$branch" != "$b" ] || stop "this is for a worker's branch, not for $branch"; done
for f in MERGE_HEAD CHERRY_PICK_HEAD REVERT_HEAD rebase-merge rebase-apply; do
    [ ! -e "$(git rev-parse --git-path $f)" ] || stop "a merge, rebase or cherry-pick is still open here"
done
dirty=$(git status --porcelain --untracked-files=no; git status --porcelain -- src include config doc | grep '^??')
[ -z "$dirty" ] || { echo "$dirty" | head -20; stop "uncommitted changes: commit them first"; }
old=$branch-before-names2
own=refs/follow/names2/$branch
T=$(mktemp -d "$(git rev-parse --absolute-git-dir)/follow.XXXXXX") || exit 1
trap 'rm -rf "$T"' EXIT

if ! has refs/names/r2-last; then
    if ! has refs/names/r2-tools; then
        git rev-parse -q --verify "refs/heads/$old" >/dev/null || git branch --no-track "$old" HEAD || exit 1
        echo "old tip: branch $old ($(git rev-parse --short=8 "$old"))"
        git merge -q --no-edit refs/names/r2-before || stop "conflict with main as it was before the names: solve it, commit, run this again"
        git update-ref "$own" HEAD || exit 1
        undo() { git reset -q --hard "$own"; stop "$* (the renames are undone; the old tip is $old)"; }
        "$HERE/round2/run_tools.sh" . > "$T/log" 2>&1 || { tail -30 "$T/log"; undo "a naming tool failed"; }
        git diff --no-renames --name-only refs/names/r2-before "$own" | sort > "$T/touched"
        git diff --no-renames --name-only refs/names/r2-tools | sort > "$T/differs"
        comm -13 "$T/touched" "$T/differs" > "$T/wrong"
        [ ! -s "$T/wrong" ] || { head -20 "$T/wrong"; undo "$(wc -l < "$T/wrong") file(s) that this branch never touched differ from r2-tools"; }
        git diff --quiet HEAD || git commit -q -a -m "Take over round 2 of the names" || undo "the commit failed"
        git merge -q -s ours --no-edit refs/names/r2-tools || stop "the merge with r2-tools failed"
    fi
    git merge -q --no-edit refs/names/r2-tip || stop "conflict with the part by hand: solve it (new names, your code), commit, run this again"
    git merge -q -s ours --no-edit refs/names/r2-last || stop "the merge with the names commits failed"
fi
git rev-parse -q --verify "$own" >/dev/null || stop "the names are in this branch already, and not by this script: nothing to do"
git merge -q --no-edit "$main" || stop "conflict with $main as it is now: solve it, commit, run this again"

git diff --no-renames --name-only refs/names/r2-before "$own" | sort > "$T/touched"
git diff --no-renames --name-only "$main" HEAD | sort > "$T/differs"
comm -13 "$T/touched" "$T/differs" > "$T/wrong"
echo "against $main ($(git rev-parse --short=8 "$main")):"
git diff --no-renames --stat=120 "$main" HEAD | tail -40
python3 -B "$HERE/round2/old_names.py" .
[ ! -s "$T/wrong" ] || { cat "$T/wrong"; stop "these files differ from $main, but this branch had no change of its own in them (old tip: $old)"; }
echo "OK: differs from $main only in $(wc -l < "$T/differs") file(s) this branch changed itself. Old tip: $old. Build and check as usual."
