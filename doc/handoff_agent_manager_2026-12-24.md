# Handoff to the Agent Manager (2026-12-24)

The owner is handing SSX Tricky's data and decomp work to the Agent Manager, to run as many agents as it can.
This is the state at the handoff and what a worker needs to know beyond doc/handoff.md, doc/decomp_workflow.md
and doc/data_sections.md, which stay the reference.

## State

- **main:** the commit that adds this file (code as of 7579568), pushed to origin. `tools/verify_change.sh 02cbeab` on it: clean PASS on 7579568 (matching 7,802 → 7,802, no lost matches, 0 asm statements without a row, `out/SLUS_203.26: OK`). cBXAudio::func_00231398 is included, as a Partial.
- **Matching:** 7,802 of 8,717 functions, 262 Partial, 653 not started. Data bar 63.2%; function names 45.2%, variable names 14.4%
  (doc/progress.svg, MATCHING.md).
- `cBXAudio::func_00231398` is a Partial at 92.5% on purpose: its match needed a steering local, which the audit
  removed. It is in doc/problematic_functions.md and the gate counts it as Partial; it is not a lost match.
- "Matching" means `python3 tools/check_func.py <unit> <symbol> --quiet` prints MATCH: match_rules (one trailing
  alignment nop allowed, no more) and tools/check_bytes.py (the function's relocations resolved to retail's
  addresses, and the data it points at compared). See doc/match_audit_2026-12-24.md for why.

## Work in flight or left half done (don't hand these out twice)

| Area | Who | State |
|---|---|---|
| ui/overlayman cRaceResultsOverlay Partials (func_001C0058, func_001AF950, func_001B0BB8, func_001B0188); fe/fe3dstates_* `func_00276460` of CharacterSelect and CustomBoard | decomp worker 12 | Wound down, merged. CharacterSelect 88.4% → 92.5% (block-scoped size vector; `UnknownE8 = rank` before the string id). The rest unchanged. Leads: retail forms the roster address (`D_0032B390+0x27DC`) again at each use where ours keeps it in a saved register; `getRoster()`/`getResults()` everywhere was mixed (+0.2/−0.2/−2.4%), reverted; block-scoped `t4Vector`s may help other widget builders. |
| `func_00180B58__FP5cGame` (_Unknown/tu_0017E0F8, 98.1%) | decomp worker 13, done | Renaming `D_00343050` to `gBXAudio` matches it but drops `func_00180A10__5cGame` to 98.4%. Needs both fixed together. |
| `func_0014C2D0` (main/lessonman, 99.9%) | decomp worker 13, done | Needs GCC's GCSE hash table at 355+ buckets (351 now); `cc1plus -dG` shows it. |
| `cFE3DStateTrickBook::func_00276460` | worker 11, done | 99.3%: a float kept in a saved register differs in the five-trick loop. |
| Stage B | stage B worker, done | See below. Next steps are open for anyone. |

The rows in doc/problematic_functions.md record every form tried per function; workers must read a function's row
first.

## How a worker does data now

All of it is in doc/data_sections.md. In short:

- **.rodata (stage A).** A unit's dotted `.rodata` piece is its own. splat puts single-function constants in that
  function's asm file; every other label needs an `INCLUDE_RODATA("<unit>", D_XXXXXXXX);` line in address order.
  Never move or delete one; keep each function's C++ right under its `INCLUDE_ASM`. A named `const` table the C++
  reads can be defined in C++ in place of its `INCLUDE_RODATA` (`extern const`, below its readers). Compiler-made
  constants (string literals, floats, jump tables, local array initialisers, vtables) can't move until the unit is
  linked by stage B. Tools: tools/place_rodata.py, tools/rodata_gaps.py.
- **.data (stage A).** Define every variable of the piece in the `.cpp`, with initialisers, in address order, outside
  `SKIP_ASM`, at the END of the file (GCC names the static initialiser `_GLOBAL_$I$<first global>`, so the first
  global must stay the one retail names), and change its yaml row from `data` to `.data`. `pad_owned_data` in
  configure.py pads the section to 8, so no filler variable. A piece moves only as a whole.
  Constructed globals: file `static` puts them in .bss, public ones in .data; follow retail (check_bytes reports
  DATA-SECTION when ours is in .data and retail's in .bss).
- **.sdata.** Not movable: the game is built with -G0. The owner decided to leave it; it should resolve as units
  link.
- **Static initialisers of units with no public symbol:** config/static_inits.txt and tools/rename_static_init.py
  rename the one `_GLOBAL_$I$`/`$D$` to retail's name after compiling (14 units). Re-run configure.py after editing
  the list.
- **Stage B (SSX 3's linked C++).** config/linked_cxx.txt lists units whose compiled object is linked in place of
  their asm and data. 39 game units are linked (116 KB of code). tools/unit_link_check.py `--matching` finds which
  fully matching units fit; tools/unit_link_place.py places COMMON symbols, .bss and unnamed symbols from retail;
  tools/unit_link_carve.py finds where retail holds a unit's compiled data. config/linked_cxx_sections.txt places
  sections and symbols. Tricky has no `.gnu.linkonce`, no `.lit4` and no unity file, so SSX 3's linkonce tools aren't
  needed. Blockers and next steps are under "Stage B" in doc/data_sections.md:
  1. header classes' type-name blocks: retail had some destructors inline (cAppMan, cLoadModule, cGameModule,
     cExecutionMan) and the ai control classes' 0x554-byte block, whose yaml bounds are also off;
  2. header inline string literals land in a different place than retail's;
  3. function order (small members after the static initialiser or `__tf` functions in retail);
  4. units with Partials need SSX 3's asm_keep.py ported; data_reloc_check.py isn't ported either.
- **Held back, owner's decision pending:** stage B also linked 113 EA library units byte-identically (commit
  117bc57), but that makes the matching build need SN's compiler under Wine, which needs the owner's approval. It was
  reverted on main (80edd6f). Don't re-apply it without the owner's OK.

## What verify_change.sh needs on this PC compared with 52e02209

Nothing new to install. The new tools (check_bytes, name_progress, rename_static_init, unit_link_*,
undefined_data, split_data, place_rodata, rodata_gaps) use only the Python standard library. The linked game units
build with the same 991111b compiler under Wine as the per-function build. Pitfalls:
- `export PATH="$PATH:/usr/lib/i386-linux-gnu/wine"` on every command that compiles;
- running configure.py without `-c` must start with `rm .splache`, or undefined_syms_auto.txt comes out short;
- after any yaml change, delete asm/ or use `-c`: stale extracted files break the link;
- the gate deletes obj/current; don't run two gates or a gate and a build in one checkout.

## What a worker must not edit on its own

These go through the manager (one change at a time, gated, with evidence):
- config/us/ssxdvd.yaml (splits and data pieces; a split pass, with doc/name_sources.md updated);
- config/linked_cxx.txt and config/linked_cxx_sections.txt (stage B);
- config/static_inits.txt;
- doc/evidence/inline_copy_units.tsv (a row needs the unit's borders proved) and doc/evidence/handwritten_asm.tsv;
- configure.py and the tools/ checks (match_rules, check_bytes, check_func, matching_report, verify_change.sh);
- config/us/symbol_addrs.txt: a worker may add or rename its own function's or data's entry with evidence (a real
  name only from RTTI, SSX 3, strings or library symbols; anything else is marked `descriptive`). Renames that
  reach other units, and removing names, go through the manager.
Never commit MATCHING.md or doc/progress.svg from a worker branch, never commit the compilers, and keep scratch
under 50 MB in a private folder (/tmp is a nearly full tmpfs shared with the SSX 3 session).

## Rules in force (the audit enforces them)

C++ only for game code. No `extern "C"` in .cpp, no goto, FAKEMATCH, `while (0)`, steering locals (a local only
under the named-value rule, with a comment), casts or volatile added for the match, inline asm outside the allowed
headers, or hand-written copies of compiler-generated code. Never invent real-looking names. The 431 Sony SDK
functions stay asm. On `do { } while (0)`: the SSX 3 manager confirmed no Sony header writes packet macros that way;
SSX 3 allows an empty one only where a prototype or PSP build shows an assert or debug macro at that spot, with a
comment naming it. Tricky follows the same rule.

## Pushing and review

From the handoff the Agent Manager pushes Tricky to main. This session pushes nothing more unless the owner asks,
and reviews pushes only when the owner asks for a review.

## Open decisions for the owner

- the 113 EA library units in stage B (above);
- the medium split proposals in doc/evidence/split_proposals_2026-12-24.tsv;
- ai/player's start; merging tu_00178FA0 into camcontrol and tu_0016E7F0/tu_0016E830 into the CamDirector file;
- the five DTSENC functions that differ only by 16-byte padding (Partial).
