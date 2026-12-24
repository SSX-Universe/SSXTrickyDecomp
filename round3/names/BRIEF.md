# Naming pass, round 3 (n1-n4), 2026-12-24

The user asked for it. Of 8,006 functions 4,127 have a name, of 2,116 variables 305. 16 decomp workers edit the source at
the same time, so you don't: you write LISTS, and the coordinator applies them by script between two landings.

Read only: `~/tw/names` (main 14b0829f, asm/ and obj/ built). Nobody edits or builds there. `~/ssx3` READ ONLY (`python3 -B`, no
recursive searches from its root). Scratch: `~/tricky-workers/round3/names/scratch-nX/`, never `/tmp`.
Scripts go to a file (`nX_x.sh` in the session scratchpad) and run with `MSYS_NO_PATHCONV=1 wsl.exe bash -l /mnt/c/<path>/nX_x.sh`; each
about a minute or shorter, independent parts side by side.

## Your list: `~/tricky-workers/round3/names/nX.tsv`, tab-separated
`address  old_name  new_name  source  evidence  confidence`
- old_name: the bare identifier (`func_00123456`, `D_00345678`). new_name: the bare identifier, no mangling, no arguments.
- source: RTTI, STRING, SSX3, PSPMAP, PSPDWARF, LIB, or DESC. confidence: high or medium. Only high ones are applied.
- evidence: what you compared, checkable by someone else (addresses, file:line in SSX 3, callers, vtable slot, string).

## What counts as evidence
- SSX 3 (`~/ssx3`, mostly named) and the PSP map: the same class or file AND the same behaviour, read in both bodies. Position in a
  class or file, or the same size, supports a match and never proves one. Same callers, same string, same vtable slot of
  the same class count.
- A vtable slot name goes to all overrides: list every address in one go, with the slot.
- SSX 3 names marked descriptive there stay descriptive here: source DESC, with `SSX 3 (descriptive)` as evidence.
- Tricky's behaviour differs: no name, or note it for later. Two candidates: medium, both written down.
- A name that already exists for the same class with the same argument types can't be used: say so.
- DESC (a name of our own): the user allowed it on 2026-12-24, marked as ours. Separate file `nX-desc.tsv`, same columns. Only where
  the whole effect is plain from the body and its callers (getters, setters, resets, tests); the evidence says what it does.
  In the source it's marked `descriptive` in symbol_addrs.txt and `// Descriptive name: ...` at the declaration. Look for a real
  name first. If you can't say in one short sentence what it does, it keeps its number.
- Never invent a name that looks real. Never copy Sony SDK or Confman text. No name beats a wrong name.

Read first: `doc/name_sources.md`, `doc/styleguide.md` (naming), `~/ssx3/docs/unnamed_symbols.md`,
`~/tricky-workers/notes/global_names.md`, and `~/tricky-workers/renames.tsv` for what is registered already.

Don't push, commit, or touch a worktree. Report at about 150 high-confidence names or when a source is used up: counts per source,
your method, ten rows you'd check first, and doubts. Under 200 words. Then go on.
