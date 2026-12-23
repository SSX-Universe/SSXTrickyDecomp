# Brief for the SSX Tricky decomp manager

Written 2026-12-07 by the Ghidra server session, for whoever runs this project day to day (a person or a
manager Claude session). It says what exists, what has to be decided, and how the work should run. The process
and style rules are adapted from the SSX 3 decomp ([GlitcherOG/SSX3Decomp](https://github.com/GlitcherOG/SSX3Decomp)),
which has taken the same engine to 66% of functions matching; read its `AGENTS.md`, `docs/decomp_workflow.md`,
`docs/style_guide.md`, `docs/task_server.md` and `docs/agent_task_prompt.md` for the full versions.

## 1. The project

A matching decompilation of **SSX Tricky (2001) for the PlayStation 2**: C++ that compiles, with the original
compiler, into a byte-identical copy of the NTSC-U executable `SLUS_203.26`
(SHA-1 `45e9fd5fa4c0b30ffbd4155a9e256d5eabc65d23`, built Oct 8 2001).

SSX 3 was built on this codebase two years later without throwing it out, so the two projects share an engine,
a file layout and a large part of their class names. The roadmap is SSX 3 first, then Tricky, then SSX (2000),
carrying names backwards.

## 2. Where everything is

| What | Where |
|---|---|
| Working clone | WSL (Ubuntu) `~/ssxtricky`, branch `main` |
| GitHub | `origin` = [GlitcherOG/SSXTrickyDecomp](https://github.com/GlitcherOG/SSXTrickyDecomp) (private). `upstream` = [ssxdecomp/ssxtricky](https://github.com/ssxdecomp/ssxtricky), the public project this was started from |
| Target executable | `disc/SLUS_203.26` (git-ignored) |
| Other builds | `disc_pal/`, `disc_korea/`, `disc_demo_jampack2001/`, `disc_gc_us/`, `disc_gc_eu/`, `disc_xbox/` (all git-ignored); table in `doc/name_sources.md` |
| Compilers and binutils | Matching build: `tools/cc/ee-991111-01` (ee-gcc 2.9-991111-01) and `tools/binutils`, fetched by `./download.sh`. Decompiled game code: `tools/cc/ee-991111b` (Wine) and `tools/cc/ee-991111`; EA libraries: SN's. Both set up as in `tools/cc/README.md` |
| Python | `.venv` (Python 3.14; pipenv and 3.13 aren't installed). Packages pinned from `Pipfile.lock`, except `mapfile-parser` |
| Name evidence | `doc/name_sources.md`, `doc/evidence/*.tsv`, generators `tools/rtti_*.py`. File ends: `doc/evidence/static_initialisers_ntsc.md` |
| Ghidra server | Repository `SSX`, folder `/SSXTricky/`: seven programs, one per build. `PS2_US_SLUS-20326/SLUS_203.26` carries the decomp's names. Connection details are in `C:\Ghidra\CLIENT-SETUP.md` on the server PC |
| SSX 3 reference | Read-only snapshot `C:\Ghidra\decomp\SSX3Decomp-origin-main` (WSL: `/mnt/c/Ghidra/decomp/SSX3Decomp-origin-main`), or GitHub. `~/ssx3` belongs to the SSX 3 manager: read it, never change it |
| Tricky vs SSX 3 code matches | `C:\Ghidra\analysis\crossgame\` (`README.md`, `tricky_vs_ssx3_matches.tsv`): about 22% of Tricky's functions have an SSX 3 counterpart, a lower bound |
| SSX file formats | [SSX-Library](https://github.com/GlitcherOG/SSX-Library), for naming loaders and record structs |

Build, from the repo root in WSL:

```sh
. .venv/bin/activate
./configure.py -c && ninja      # ends with "out/SLUS_203.26: OK" when the rebuilt ELF is byte-identical
./configure.py --objects        # objects twice (obj/target, obj/current) and objdiff.json, no link
```

## 3. State today

- **Toolchain stage.** The build matches. The game has about 8,700-8,900 functions (2.16 MB of code): an independent
  count on the executable finds 4,396 direct call targets, 2,041 reached only through a pointer in data and 2,239
  function-shaped boundaries nothing refers to (the same method is within 1% on SSX 3). splat's split has 9,203
  function starts, so a few hundred of them are probably false splits; splat 0.34 counted 11,705 because it labelled
  jump-table targets as functions. `.text` is split into 174 files bounded by the RTTI markers (`doc/name_sources.md`).
- **Names.** `config/us/symbol_addrs.txt` has 300 upstream names (hand-given, C style such as
  `cPadCache__ReadPads`) plus 313 type-info functions and 232 vtables recovered from the game's own RTTI.
- **Class evidence.** 343 class names, base classes for 213, 350 vtables, and the owning class of 1,637 of the
  1,744 virtual functions. About 140 translation-unit markers in `.rodata` show where source files begin and
  end, in link order.
- **Missing.** No per-function check script, no progress report, no task server, no file splits, and no record
  of problem functions. Section 8 lists what to bring over from SSX 3.

## 4. Decisions the owner has to make first

These block the work or change how it runs. Each has a recommendation.

Settled by the owner on 2026-12-07:

- **LLM policy.** Upstream's `doc/llm_policy.md` (no purely LLM-generated code) is removed. The README now says
  the project is developed with AI agents under review. Nothing from here is offered back to upstream, which
  keeps that policy.
- **Licence.** GPL-3.0 (`LICENSE`), as on the owner's other SSX projects. Upstream published its 21 commits
  without a licence file, so the terms of those inherited files are still unstated; keep the repo private
  until upstream has been asked.
- **Style guide.** `doc/styleguide.md` is now the SSX 3 guide, adapted for Tricky (section 7).

Still open:

1. **Symbol names: mangled or C style.** Upstream writes `cPadCache__ReadPads`. SSX 3 uses the compiler's own
   GCC mangled names (`ReadPads__9cPadCache`), which is what makes member functions compile and compare as real
   C++. The RTTI names already added are mangled. *Recommended:* mangled names throughout, converting the 300
   upstream ones as their classes are confirmed.
2. **Pushing.** For Star Trek the rule is commit locally and push only when asked. *Recommended:* the same
   here, pushing after each reviewed batch.
3. **Keeping up with upstream.** *Recommended:* fetch `upstream` now and then and cherry-pick toolchain fixes
   only; the two projects will diverge quickly on names and layout.

## 5. Rules that don't bend

- **Never commit the game.** No executables, disc files or assets; `disc/` and `disc_*/` stay ignored.
- **The PS2 assembly decides.** SSX 3, the PSP build, the other Tricky builds and anyone's notes are leads.
  When they disagree with `SLUS_203.26`, the assembly wins.
- **Nothing is invented.** A function, global or member with no evidence keeps its placeholder
  (`func_XXXXXXXX`, `D_XXXXXXXX`, `UnknownXX`). Don't name things to make code look finished.
- **Every commit keeps the ELF byte-identical.** The `INCLUDE_ASM` line stays; the C++ goes under
  `#ifdef SKIP_ASM` directly below it. The linked build uses the assembly, objdiff compares the C++.
- **A function is done only when the check script says `MATCH`.**
- **It is C++ as the original programmers wrote it:** classes, member functions, constructors, enums, `bool`,
  real names. No `param_1` or `uVar2`, no pointer arithmetic on raw offsets, no `goto`, no `nullptr`, no
  `extern "C"` outside C library headers.
- **Don't change `~/ssx3` or anything on the NAS (`Z:`).** Reading is fine.

## 6. How the work runs

### One function

1. **Pick a group of related functions**, not one in isolation: one class, or one source file.
2. **Gather facts first.** The retail assembly (`asm/nonmatchings/<unit>/<symbol>.s`), the Ghidra decompilation,
   the class's vtable and bases (`doc/evidence/`), and the SSX 3 version if there is one.
3. **Name the functions** from evidence, in the order in `doc/name_sources.md`, and write the mangled name into
   `config/us/symbol_addrs.txt`. Record where each name came from in the commit message.
4. **Write the header**: only the class and members the function touches, in offset order with offset
   comments, virtuals in retail vtable order.
5. **Write the function** under `#ifdef SKIP_ASM`, below its `INCLUDE_ASM` line.
6. **Check and iterate** until `MATCH`. Fix differences by changing the C++, never by hand-tuning for a
   compiler artefact.
7. **Verify the whole build** before finishing a batch: the full link must still be byte-identical.

### When a function won't match

After 10 attempts with no progress, stop. Record it in `doc/problematic_functions.md` (unit, symbol, best
percentage, what differs, what was tried), then decide whether the best version behaves like the original:

- **Same behaviour, different instructions:** keep the readable version, with a comment above it giving the
  percentage and pointing at the record.
- **Different behaviour:** comment it out with notes, and replace it with a literal, correct transcription.

Either way the `INCLUDE_ASM` line stays, so the build keeps matching.

### Records the project keeps

| File | Purpose |
|---|---|
| `MATCHING.md` + a progress graphic | Per-function status (Matching, Partial, Not started), regenerated by a pre-commit hook |
| `doc/problematic_functions.md` | Functions that won't match, and what was tried |
| `doc/unnamed_symbols.md` | Placeholder names met in code already examined, with what is known |
| `doc/notes/` | What functions, globals and objects do. Leads, not truth |
| `doc/name_sources.md` | Where names may come from, and how far to trust each source |

### Agents, the task server and review

SSX 3 runs a small local server (`tools/decomp_server`) that hands one function at a time to agents, each in
its own git worktree. Nothing reaches `main` until a reviewer accepts it, and accepting re-checks the match and
the byte-identical build, rolling back on failure.

- **Agent loop:** `next` (claim a task and get its brief), write, `check`, then exactly one of `submit`,
  `submit --partial` (behaves the same, 10 attempts without progress) or `giveup` with notes.
- **Agents may edit** `src/`, `include/`, the symbol list and the notes. They never edit `configure.py`, the
  splat yaml, the scripts or the server, and never commit, push or switch branches themselves.
- **File splits are proposed, not made,** by agents, with concrete evidence; the reviewer applies them.
- **Review** flags edits outside the allowed paths, removed `INCLUDE_ASM` lines, decompiler-style names and
  missing `#ifdef SKIP_ASM` automatically; the reviewer still reads the code against the style guide.
- **The manager** may decompile directly, but claims the functions first so agents don't take them, and
  briefs the agents when shared helpers, layouts or matching tricks change (SSX 3's manager brief is a list of
  exactly those three things).

## 7. Style

`doc/styleguide.md` is the rule book: the SSX 3 guide, adapted for Tricky. When a real name is known, use it,
even if it breaks the pattern; the rules are for names that aren't known yet, so guesses look like the rest of
the code. The table shows the main rules and where they differ from the upstream guide they replaced, since
the 300 upstream names and the two existing C++ files were written to that older guide.

| Topic | Rule | The replaced upstream guide said |
|---|---|---|
| Files | One `.cpp` per original translation unit, original lower-case name and directory; header of the same name; include guard `DIR_FILE_H` | Not covered |
| Types | `c` class, `t` struct, `e` or `t` enum, `cBX`/`cBx`/`cPS2` for engine and platform classes | Same prefixes |
| Data members | PascalCase with no prefix (`NumItems`, `FocusItem`); keep `m`/`m_`/`b` prefixes only where evidence gives them | Hungarian with `m` prefix (`mpData`) |
| Methods | camelCase in most systems; PascalCase in some (audio, graphics managers, script engines). Follow the class you're in | PascalCase everywhere |
| Braces | Function braces on their own line; control-statement braces on the same line, always present | Allman everywhere |
| Indent | 4 spaces, no tabs | Not covered |
| Null and literals | `0` for null, `true`/`false`, `f` suffix on floats | Not covered |
| Casts | `static_cast` / `reinterpret_cast` in new code | Not covered |
| Unknown members | `int Unknown94;` or `char Unknown04[0xA8];` with a comment | Not covered |
| Comments | Explain intent or the non-obvious; no line-by-line narration, no decompiler leftovers | Not covered |

Tricky's own strings show both method styles (`Cstring::Set`, `cApplication::Purge`,
`tBigSwizzler::PixMap`), so neither guide's blanket rule holds: check the class.

Two SSX 3 rules need care here. Its guide says "no RTTI" and its build needs `-fno-exceptions`; Tricky was
compiled **with** RTTI (section 9), and its ELF has a small `.gcc_except_table`, so both have to be re-derived
for this game and not copied.

More rules worth taking over as they are: float constants written as the natural folded expression and
checked against the retail bits; string literals byte-for-byte the retail string; inline asm only in shared
math headers; a derived class with a virtual-destructor base declares its own destructor.

## 8. Tooling to bring over from SSX 3

All in `SSX3Decomp/scripts` unless noted. They assume SSX 3's paths, unit names and compiler, so each needs
porting, not copying.

| Tool | What it does | Priority |
|---|---|---|
| `check_func.py`, `match_rules.py` | Rebuild one unit and diff one function with objdiff; prints `MATCH` or the differing rows | First |
| `verify_build.sh` | Incremental full build and byte comparison with retail | First |
| `rename_symbol.py` | Rename in the symbol list and update the `INCLUDE_ASM` lines | First |
| `carve_asm_unknown.py` | Give every function still in an `asm` segment its own `_Unknown/` unit, so it can be worked on | First |
| `matching_report.py`, `progress.py`, `hooks/` | `MATCHING.md`, the progress graphic and the pre-commit hook | Early |
| `vtable_slots.py` | Print a vtable's slots in order; `doc/evidence/vtables_ntsc.tsv` already holds the data | Early |
| `propose_splits.py`, `merge_unknown.py` | Place `_Unknown` units into real files on evidence | Early |
| `find_candidates.py` | List named functions with no C++, smallest first | Early |
| `check_strings.py` | Compare string literals with retail (objdiff doesn't) | Early |
| `check_jumptables.py` | Compare switch jump tables with retail: wrong `case` labels, which objdiff does not show | Early |
| `check_data.py` | Compare floats, tables and pointers in data with retail, which objdiff does not | Early |
| `check_addresses.py` | Compare the address of every global, field and call in a matching function with retail's | Early |
| `tools/decomp_server`, `agent_client.py`, `review_queue.py`, `claim_tasks.py` | Task server, agent client and review queue | When agents start |
| `psp_class.py`, `psp_disasm.py` and the other `psp_*` | Names and layouts from the SSX On Tour PSP debug build | Later: a name from there is two games removed from Tricky |

New tools this project needs and SSX 3 doesn't have:

- **`ssx3_name.py`:** given a Tricky function or class, show its SSX 3 counterpart (name, source file, C++
  body) from the cross-game match list and the vtable slot tables.
- **A split proposer driven by the `.rodata` markers** in `doc/evidence/tu_markers_ntsc.tsv`.

## 9. Compiler notes

- **The compiler differs from SSX 3's.** Tricky uses ee-gcc 2.9-991111b; SSX 3 uses EE GCC 2.95.3 (SN BUILD
  v1.36). Mangling and vtable layout are the same family, but SSX 3's code-generation tips (cross-jumping,
  store scheduling, delay slots) are leads to test, not rules.
- **Current flags:** `-O2 -fomit-frame-pointer` for C and C++ (EA library units add
  `-fno-edge-lcm`), plus `-fno-exceptions -fno-rtti` for C++ (`configure.py`).
- **`-fno-rtti` is wrong for game code.** The retail executable has a type-info function for every polymorphic
  class and every vtable's first entry points at one. With `-fno-rtti` the compiler emits neither, so no file
  that defines a vtable can match. Turn RTTI on for game code and test it on the first class with virtuals.
- **Vtable entries are `{short delta, short index, function}`,** eight bytes each, entry 0 holding the
  type-info function. There are no vtable thunks.
- **Libraries.** In SSX 3 most EA libraries are built with `-G0` and the Sony SDK has its own flags. Expect the
  same here; identify each library's range before decompiling code that reads its globals.
- **decomp.me** has an SSX Tricky preset (`Main Workflow.txt`); trust the local check over a scratch.

## 10. First milestones, in order

1. Settle the decisions in section 4.
2. Port the "First" tools from section 8, and fix the RTTI flag.
3. Carve the three big `asm` segments into one unit per function, keeping the build identical.
4. Find the library boundaries (Sony SDK, libgcc, EA's REAL/SND/SPCH and file libraries) and mark them, so
   game code and library code get the right flags and agents aren't sent into the SDK.
5. Make the first file splits from the `.rodata` markers and SSX 3's layout, starting where both agree
   (`ai/control/…`, `bx/…`).
6. Carry names from SSX 3 for the 78 shared classes: check each class's slot count against SSX 3's vtable,
   then name virtuals slot by slot where the hierarchy is the same. Then the non-virtual functions from the
   cross-game match list, strongest matches first.
7. Name constructors and destructors: any function that stores `_vt$<Class>` is one of that class's.
8. Start the task server once there are a few hundred named, carved functions; smallest named functions first.

## 11. Working with the Ghidra server

- The Ghidra server session owns `C:\Ghidra` and the server. Ask it to sync the decomp's names into the NTSC
  program, to export a build for agents, or to import another build; don't run headless jobs against the
  server yourself.
- A sync applies `config/us/symbol_addrs.txt` (`ApplySplatSymbols.java`) and the virtual-function owners
  (`ApplyVirtualOwners.java`). There is no scheduled sync for Tricky; ask when a batch of names lands.
- Each sync checks in a full copy of the program. For SSX 3 only the newest version is kept, because syncing
  every ten minutes filled the disk. Sync Tricky a few times a day at most.
- The GameCube programs use stock PowerPC, so some floating-point instructions don't disassemble; the Xbox
  program has its kernel imports labelled by ordinal.
