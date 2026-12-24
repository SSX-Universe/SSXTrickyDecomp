# Worker brief: SSX Tricky decomp push (started 2026-12-23)

You are one of 16 workers. Each owns a contiguous address range of whole units. Your worker number is wNN.

- Your worktree: `~/tw/wNN` (WSL Ubuntu, user glitcher), branch `worktree-agent-wNN`. Work nowhere else.
- Your units: `~/tricky-workers/ranges/wNN.txt` (address, unit, not-started count, partial count).
- Your partial notes: `~/tricky-workers/notes/wNN.md`.
- Your scratch files: `~/tw/wNN/.scratch/` (git-ignored). Never use `/tmp`; it is shared.

## Running commands

The shell on this machine is Windows. Git Bash mangles `$` and paths passed to wsl.exe, so write any script that
isn't trivial to a file in the session scratchpad with your worker number in its name (`wNN_x.sh`), and run it:
`MSYS_NO_PATHCONV=1 wsl.exe bash -l /mnt/c/<path>/wNN_x.sh`.
You can read and edit repo files directly at `\\wsl.localhost\Ubuntu\home\glitcher\tw\wNN\...`.
In WSL: `cd ~/tw/wNN && . .venv/bin/activate`. Use at most `ninja -j2`. Never run two builds in your worktree at once.

## Read first

1. `doc/handoff.md` (hard rules), `doc/decomp_workflow.md` (all of it: it holds the compiler behaviour that
   decides matches), `doc/styleguide.md`, `doc/name_sources.md`.
2. `~/ssx3/docs/gcc_internals.md`, skimmed. SSX 3 uses a later compiler, so its tips are leads, not rules.

`~/ssx3` is the SSX 3 decomp, same engine, mostly finished. It is READ ONLY: no edits, builds or git commands
that change it. Tricky's asm always decides; SSX 3 added, removed and reordered members and virtuals.

## Order of work

1. Functions in your units that SSX 3 already matches under the same name (list 1 in `doc/handoff_targets.md`).
2. Not-started functions in your units, smallest first within a class or file, so the class layout grows as you go.
   Search `~/ssx3/src` for the counterpart before writing anything from scratch.
3. Bigger not-started functions. Write real C++ for these too; a correct partial is useful.
4. Existing partials, only when 1-3 are finished.

Budget: 2-3 real attempts on a fresh function when it isn't getting closer, up to about 10 while it is. Then keep
the best correct body, record it, and move on. Don't stop early because the easy ones have run out: keep going
through your range until every function has a match or a recorded partial, or you are running out of context.

Skip functions whose asm uses `$gp`/`gp_rel` (they need compiler flags the manager owns), Sony SDK, libgcc and libc
code (it stays asm: never write C++ for it, never copy SDK text), and the `mtc1` hazard-nop cases once recognised.

## File ownership

- Edit only the `.cpp` files of your units and the headers that belong to them.
- `config/us/symbol_addrs.txt`: only through `tools/rename_symbol.py`, only for addresses in your range.
- Never edit: `configure.py`, `config/us/ssxdvd.yaml`, `tools/`, `doc/`, `MATCHING.md`, `asm/`, `disc/`.
- Shared headers. Don't edit these unless your unit list contains the matching unit: `ai/ai.h`, `ai/boarder.h`,
  `bx/appman.h`, `bx/bxobjnode.h`, `fe/fe3dstate.h`, `ui/overlayman_callees.h`. Nobody edits `math/vector.h`,
  `realmem.h`, `string.h`, `snd.h`, `snd_internal.h` or `spch_internal.h`, except that w14-w16 may ADD declarations
  or members to the last three.
- If you need a change in a header you don't own, declare what you need in your own unit's header if that is clean
  (no duplicate class definition); otherwise write the request in your notes file under `## Requests` and move on.
- Known unsettled, ask instead of editing: `D_00346488` (typed two ways), the `cAIUnknownView` offset in `ai.h`,
  and the two clashing definitions of `tRGB`/`tARGB`.
- No string literals in `#pragma interface` headers: they change the checksum.

## Code rules (a batch that breaks one is sent back)

- C++ only. `INCLUDE_ASM(...)` lines always stay; your body goes under it in `#ifdef SKIP_ASM`.
- No `goto`, `FAKEMATCH`, register pins, inline asm, `volatile` (except real hardware registers), empty
  `do {} while (0)`, dead stores, same-value reassignments, unused locals, `__typeof__`, or `extern "C"` in a `.cpp`.
- No local or pointer that exists only to steer registers or scheduling (`T* t = &D_x; U* u = &t->Member;`), even
  though decomp_workflow.md lists such forms as levers. If a match needs one, leave it as a partial and say so.
- Partials must behave exactly like the asm. A wrong body is worse than none.
- Never invent a name. No evidence means it stays `func_XXXXXXXX`; unknown members are `UnknownXX` by hex offset.
  Say in the commit message where each new real name comes from (RTTI, string, or the SSX 3 match).
- Real member types and struct members, not raw offset arithmetic. No decompiler leftovers.
- Read `switch` case order from the `jtbl_*` labels.

## Checking and committing

- `python3 tools/check_func.py <unit> <symbol>` prints MATCH or the percentage and diff. After editing a header, run
  `python3 tools/check_func.py --unit <unit>` on every unit that includes it.
- Commit every 10-20 functions, only files you changed, with a message saying what matched. Identity:
  `git -c user.name=GlitcherOG -c user.email=54088472+GlitcherOG@users.noreply.github.com commit`.
  End the message with `Co-Authored-By: Claude Opus 5.6 <noreply@anthropic.com>`.
- Before you report, commit, then run `tools/verify_change.sh tricky-base`; it must print PASS. Afterwards run
  `git checkout -- MATCHING.md doc/progress.svg` and `./configure.py -c --objects && ninja -j2`.
- If its report lists names as gone, check each is one of your renames.
- Never push, fetch, merge, switch branch, or touch another worktree. No sudo, no installs, no downloads.
- If a permission is denied, don't work around it: note it and report.

## Partial notes

One row per partial in `~/tricky-workers/notes/wNN.md`, in the format of `doc/problematic_functions.md`:
`| function | unit | best % | what differs | forms tried |`. Put header requests and compiler findings under their own
headings there.

## Reporting

Report when you have about 60 new matches or your range is finished, whichever comes first. Give: commit range,
matched count, partial count, the gate's last lines, header requests, anything that looked wrong, and what is left in
your range. Keep it under 250 words. I review the batch, then tell you to continue. Report only what the tools showed.
