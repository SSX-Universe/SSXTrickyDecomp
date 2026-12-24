## How sure this is

- "Done" means: a body, no row and no "see doc" percentage in that branch. No branch was built for it. Bodies from older branches had the old compiler, so some may fall below 100% on the split.
- Check against a build: with w09-onsplit alone the script gives 443 partials, the same as w09's report (~/tw/w09/.scratch/MATCHING_onsplit.md), and 26 functions more as not started (2,405 against 2,379). I expect these to be functions the compiler writes, which the sources can't show, but I haven't looked them up one by one.
- For the same reason type info, static initialisers, destructor copies and inline copies are too high here: many come by themselves with the class in the right unit.
- "tiny" is four instructions or less with the same bytes as a function that has a body. "SDK" is everything from 0x2E5000 up.
- Work that isn't committed, and drafts in notes, are not seen.

To run it again: change left_branches.txt if there are new branches (names are read at their tip), then `python3 ~/tricky-workers/notes/left.py` in any worktree, about half a minute. left_base.tsv only changes with the split's base (left_base.py says how).

left.py (w07): inline members of headers that a unit includes count as real code (left_inline.tsv). This is read from the sources, not from a build. Each branch's hash is resolved once per run.
