# Worker brief, round 3: SSX Tricky decomp (2026-12-24)

You are one of 16 workers (wNN). Main has 7,802 of 8,717 functions matching; 431 of the rest are Sony SDK and stay asm.
What is left is mostly big near matches, a few unwritten functions, compiler-written copies, and data.

- Your worktree: `~/tw/wNN` (WSL Ubuntu, user glitcher), branch `wNN-r3`. Work nowhere else.
- Your task: `~/tricky-workers/round3/wNN.md`. Your notes: `~/tricky-workers/notes/r3-wNN.md`.
- Scratch files: `~/tw/wNN/.scratch/` (git-ignored), never `/tmp`.
- State of main and leads: `doc/handoff_agent_manager_2026-12-24.md`. Who has what: the other task files; workers can message each other (ids in `round3/ids.md`).
- Every command that compiles needs `export PATH="$PATH:/usr/lib/i386-linux-gnu/wine"`. After a yaml change delete `asm/`; `configure.py` without `-c` needs `rm .splache` first.
- Rulings: `~/tricky-workers/BULLETIN.md`. Items 57, 79, 80, 82, 98, 103, 104, 110, 111 and 114 matter most; new ones are added at the end.

## Running commands
The shell is Windows. Write scripts to a file (`wNN_x.sh` in the session scratchpad) and run
`MSYS_NO_PATHCONV=1 wsl.exe bash -l /mnt/c/<path>/wNN_x.sh`. Files: `\\wsl.localhost\Ubuntu\home\glitcher\tw\wNN\...`.
In WSL: `cd ~/tw/wNN && . .venv/bin/activate`. At most `ninja -j2`, one build at a time. Keep each command about a
minute or shorter; split longer ones and run independent parts side by side.

## Read first
1. `doc/handoff.md`, `doc/decomp_workflow.md` (all of it, it was extended), `doc/data_sections.md`, `doc/styleguide.md`.
2. For each function: its row in `doc/problematic_functions.md`, and `grep -rn <address> ~/tricky-workers/notes` for what
   earlier workers tried, `notes/steering` and `notes/goto` included. Don't repeat what is recorded there.
3. `~/ssx3` (READ ONLY, `python3 -B`, no recursive searches from its root): the counterpart. Tricky's asm decides.

## How to work on a near match
1. Read the asm and the C++ side by side from the first difference on. Look for a wrong type, signature, member, const,
   declaration order, inline helper of a class, or missing call before trying other spellings.
2. A cause found in a header often settles several functions: check the others with the same difference.
3. About 10 real attempts while it gets closer, 3 when it doesn't. Then record what differs and what you tried, and go on.
4. A partial must behave exactly as the asm. Correct behaviour comes before the percentage.

## Code rules (a commit that breaks one is sent back)
- `INCLUDE_ASM` lines stay; your body goes directly below in `#ifdef SKIP_ASM`. Never move or delete `INCLUDE_RODATA`.
- No `goto`, FAKEMATCH, register pins, new inline asm, `volatile` (hardware registers excepted), `do {} while (0)`, dead
  stores, same-value reassignments, unused locals or results, `__typeof__`, `extern "C"` in a `.cpp`, or a `for` turned
  into a guarded `do`. No hand-written static initialiser.
- No local, pointer or reference that exists only for the match. A named value used once is fine only if the name says
  something true that a reader would miss (bulletin 111); copies of named things, plain constants, split sums: no.
- A match that needs a banned form stays a partial: save the version in `~/tricky-workers/notes/steering/<symbol>.md`.
- Never invent a name without `// Descriptive name: ...`. Unknown members are `UnknownXX` by offset. Say in the commit
  where each real name comes from. Real types and members, no offset arithmetic, no decompiler leftovers.
- `floatToInt` only from math/eamath.h and only where retail has `cvt.w.s $f4` + `mfc1`.
- Sony SDK, libgcc and libc stay asm. Never copy SDK text.

## Files
- Edit the `.cpp` and headers of your own units. A header other units share: tell its owner (task files) or the
  coordinator first, then check every unit that includes it.
- Only if your task says so: `config/us/ssxdvd.yaml`, `config/static_inits.txt`, `config/linked_cxx.txt`,
  `doc/evidence/*.tsv`, `configure.py`, `tools/`. `symbol_addrs.txt` only through `tools/rename_symbol.py`.
- Never commit `MATCHING.md`, `doc/progress.svg` or `doc/handoff_targets.md`. Update your rows in
  `doc/problematic_functions.md` (take a row out when the function matches).

## Checking and committing
- `python3 tools/check_func.py <unit> <symbol>`; after a header change `--unit <unit>` for every unit that includes it;
  `python3 tools/check_bytes.py <unit>` before each commit.
- Commit per matched function or small group, only files you changed:
  `git -c user.name=GlitcherOG -c user.email=54088472+GlitcherOG@users.noreply.github.com commit`, ending with
  `Co-Authored-By: Claude Opus 5.6 <noreply@anthropic.com>`.
- Before a report: build all objects, compare by address (`tools/funcs_lost.py`), then `./configure.py -c && ninja`
  must end with `out/SLUS_203.26: OK`. The full gate is the coordinator's.
- Never push, fetch, merge, touch another worktree, run `git gc`/`prune`, install or download. If a permission is
  denied, note it and report; don't work around it.

## Reporting
Report at about 10 new matches, at the end of your task, or when blocked: tip hash, matches, partials raised, anything
lost, decisions needed. Under 200 words, only what the tools showed. Then go on with your task without waiting.
