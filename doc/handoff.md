# Handoff: decompiling the easier functions

This is for an AI assistant (or a person) picking up the simpler decomp work on this project. It is written to stand on its own: read it once, then work from the lists in `doc/handoff_targets.md`.

## What the project is

This is a matching decompilation of SSX Tricky (2001), PS2, NTSC-U executable `SLUS_203.26`. The goal is C++ that the original compiler (ee-gcc 2.9-ee-991111b, `doc/evidence/game_compiler.md`) turns into exactly the retail machine code, function by function.

The game was written in C++, so all game code goes in `.cpp` files. As of 2026-12-21:
- 2,440 of 6,895 functions match;
- 413 are partial;
- the rest are not started.

`MATCHING.md` is the live report.

SSX 3 (2003) was built on the same engine. Its decomp is far ahead, at `../ssx3` (read only, never edit it) or on GitHub as GlitcherOG/SSX3Decomp. Much of Tricky's code has an SSX 3 counterpart you can start from. SSX 3's code is only a starting point: Tricky's asm decides what is correct.

## Setup

Run everything from the repo root, in WSL:

```bash
. .venv/bin/activate
./configure.py -c --objects && ninja -j3   # per-function objects (needed by check_func.py)
./configure.py -c && ninja -j3             # full build; must end with "out/SLUS_203.26: OK"
```

**Branches and worktrees:**
- Work on your own branch, made from `main`.
- If you work in a git worktree, run `tools/worker_setup.sh` in it first. It links the git-ignored disc, venv, compiler and objdiff from the main checkout.
- Never run two builds in one checkout at once.

## The loop for one function

1. **Pick a function** from `doc/handoff_targets.md`.
2. **Read its asm** in `asm/nonmatchings/<unit>/<symbol>.s`.
3. **Write the C++ directly under its `INCLUDE_ASM` line**, inside `#ifdef SKIP_ASM`. The matching build keeps using the asm, and the tools compare your compiled C++ against it.

   ```cpp
   INCLUDE_ASM("util/huffread", ggetm__FPCvi);
   #ifdef SKIP_ASM
   // Reads a big-endian number of the given byte count.
   unsigned int ggetm(const void* src, int bytes)
   {
       const unsigned char* s = static_cast<const unsigned char*>(src);
       unsigned int value = 0;
       while (bytes--) {
           value = (value << 8) + *s++;
       }
       return value;
   }
   #endif
   ```

4. **Check it** with `python3 tools/check_func.py <unit> <symbol>`, where `<unit>` is the src path without `.cpp` and `<symbol>` is the name in the INCLUDE_ASM line. It prints MATCH, or a percentage plus a side-by-side diff with differing rows marked `!!`. Iterate.
5. **If it doesn't match:**
   - Keep the C++ only if it is a faithful, natural version of the function.
   - Add a comment above it with its percentage and what differs.
   - Add a row to `doc/problematic_functions.md` with the best percentage, what differs and every form you tried.
   - Otherwise delete it: a bare INCLUDE_ASM is fine.
6. **Before committing a batch**, run the gate:

   ```bash
   tools/verify_change.sh <commit you started from>
   ```

   - It rebuilds and regenerates `MATCHING.md`.
   - It fails on any DROP (a file lost matches; those that moved to another file are listed as `moved` and don't count) or LOST-MATCH (a function that matched stopped matching).
   - It runs `tools/check_callees.py`, which fails when compiled code calls a symbol that nothing defines (a wrong class,
     argument type or name in a declaration). Give the callee its name with `tools/rename_symbol.py`, or fix the declaration.
   - It runs `tools/check_jumptables.py` and `tools/check_data.py`, which fail when a matching function has a wrong `case`
     label or a wrong value in its own data. objdiff shows neither.
   - It runs `tools/check_addresses.py`, which fails when a matching function uses another address than retail: the wrong
     global, field or callee, or its own data isn't what or where retail has it. The only exceptions are the rows of
     `doc/evidence/addresses_known.tsv`, each with its reason; a row that no longer occurs fails too.
   - It links the executable, which must be byte-identical.
   - It prints PASS or FAIL. A FAIL must be fixed before committing.
   - If it lists "renamed, moved or gone" names, check that each one still matches under its new name.
7. **Commit** one batch per unit or theme, with a message naming the unit and the functions matched. Include the regenerated `MATCHING.md`.

**Function names in C++ must mangle to the symbol in the INCLUDE_ASM line** (GCC 2.9 mangling). Examples:
- `ggetm__FPCvi` is `ggetm(const void*, int)`;
- `activate__8cMenuSysi` is `cMenuSys::activate(int)`;
- `__8cMenuSys` is the constructor and `_$_8cMenuSys` the destructor.

When the C++ signature must differ from the current symbol, rename the symbol first:

```bash
python3 tools/rename_symbol.py 0x00241CF0 <new mangled name>   # updates config/us/symbol_addrs.txt and the INCLUDE_ASM line
./configure.py -c --objects && ninja -j3
```

`doc/decomp_workflow.md` "Decompiling one function" has the mangling details: `T<n>` for repeated types, static members, and float arguments.

## Hard rules

These come from the project owner, and breaking them gets the work reverted.

- **C++ only.** Game code goes in `.cpp` and is never wrapped in `extern "C"`.
  - `extern "C"` is allowed only in the `include/` headers for C libraries: EA's REAL/SND/SPCH, the Sony SDK and libc.
  - Library units whose symbols are plain C names (`SPCH_FreeBank`, `SNDpitchmult`, `MEM_fill`) are still `.cpp` files. Declare those functions inside the matching `include/` header's `extern "C"` block so the symbol stays unmangled.
- **No tricks that exist only to force a match**, even in partial functions:
  - `goto`;
  - FAKEMATCH markers;
  - unused padding locals;
  - register pins or asm register variables;
  - `volatile` that isn't in the original declaration;
  - empty or fake `__asm__`;
  - same-value reassignments or dead stores;
  - read-backs;
  - casts that only steer code generation;
  - **locals or temporaries that exist only to change register allocation.** For example, `Table* t = &D_0032B390; Options* o = &t->Options;` written to force a pointer into a register is banned; write `&D_0032B390.Options`. A value that is named and used only once may stay if its name says something true that a reader would miss (`doc/styleguide.md`, "Code layout", has the rule);
  - If only a trick like that would make it match, keep the natural version as a partial and note the trick as a lead in `doc/problematic_functions.md`.
- **Statement order** may differ from the most natural order only when that order is what makes the function match.
- **Names come from evidence**:
  - Tricky's own RTTI strings, SSX 3 (when the Tricky function does the same job), or the EA symbol sources in `doc/name_sources.md`.
  - Never invent a name. A function with no evidence keeps `func_XXXXXXXX`; a member keeps `func_XXXXXXXX__<class>...`.
  - Unknown struct members are `UnknownXX`, where XX is the offset.
- **EA library names** (REAL, SND, SPCH, MEM, FILE, ...): adopt one only if it appears in an EA game's own symbols (SSX 3's names qualify) and the Tricky function does the same job.
- **Don't touch:**
  - the file split: the `config/us/ssxdvd.yaml` segment list;
  - the `.rodata`/`.data` handling;
  - `configure.py`;
  - other projects such as `../ssx3`.
- **Inline asm** is allowed only in the shared math headers, and only as SSX 3 does it (`src/math/eamath.h`).
- **Strings and constants:** string literals must be the exact retail bytes. Float constants are written as the natural expression with an `f` suffix.
- **Style** follows `doc/styleguide.md`:
  - 4-space indents, function braces on their own line;
  - members PascalCase, methods camelCase;
  - classes `cName`, structs `tName`;
  - header members in offset order with `/* 0xNN */` comments.

## The task lists (`doc/handoff_targets.md`)

Regenerate the lists with `python3 tools/easy_targets.py` after merging work. They leave out functions that address globals through `$gp` in units built with `-G0`, which can't match; `realcore`, `mem` and `shape` units are built with `-G8` and are listed.

### List 1: matching in SSX 3 under the same name (0)

This is the easiest work, mostly EA library code: SPCH speech, SND sound, shape, realcore, mem, plus a few engine functions. SSX 3 already has matching C++ for each one.

1. Find it in SSX 3's file: the "SSX 3 unit" column gives `../ssx3/src/<unit>.c` or `.cpp`.
2. Copy the body into Tricky's unit under the INCLUDE_ASM.
3. Copy the types and declarations it needs into a header. Library types go in the library's own header under `src/` or `include/`; look for an existing one first.
4. Check it. Tricky's libraries are an older version (fewer files, smaller functions, some different struct sizes), so expect small fixes.

Some SSX 3 files are `.c` (the SPCH and some SND files). Tricky keeps them as `.cpp`, so declare their C functions `extern "C"` in the `include/` header, as the rules above allow.

### List 2: small not-started functions in named files (706)

These are 0x30 bytes (12 instructions) or less: getters, setters, wrappers, empty virtual functions and destructors, small inline copies.
- Look up the class in the unit's header.
- For virtuals, look up the class's slot in `doc/evidence/vtables_ntsc.tsv`.
- Search `../ssx3/src` for the same class or method, often under the same name.
- Small constructors and destructors need the class layout. If the header doesn't have it yet, skip them.

### List 3: partial functions at 95% or more (161)

These are near-misses. Read the function's row in `doc/problematic_functions.md` first, so you don't repeat forms that were already tried. Rows that name the `mtc1` hazard nop are out of date: the build adds it now (`doc/decomp_workflow.md`, "The assembler step"), so check those functions again first. Spend a bounded amount of time on each one and record what you tried.

## Mechanical jobs that also suit a handoff

**1. Rename the old `REAL__*` names to SSX 3's EA names.** All five mappings were matched against SSX 3's code in the identification pass:

| Current name | SSX 3 / EA name |
|---|---|
| `REAL__CORE__MUTEX_init` | `MUTEX_create` |
| `REAL__MEM_alloc` / `REAL__MEM_free` | `MEM_alloc` / `_MEM_free` |

Rename each one with `tools/rename_symbol.py`, then update the declarations in `include/` and every caller in `src/`, and run the gate.

**2. More names from the evidence tables.** The tables are `doc/evidence/libsplit_2BAB58_2CFEB0.md` and `doc/evidence/libsplit_2CFEB0_end.md`, and their checked names are already applied. Their "Candidates only (BSim / mnem / fuzzy)" sections are not. Adopt a candidate only after reading the Tricky asm and confirming it does the same job as the SSX 3 function.

## Where to read more

| File | What it has |
|---|---|
| `doc/decomp_workflow.md` | the full process and a long list of compiler behaviours that matter for matching (comparison order, jump tables, inlining, `lq`/`sq` copies, bool returns, ...) |
| `doc/styleguide.md` | naming and layout |
| `doc/name_sources.md` | where names come from and what each identified file is |
| `doc/problematic_functions.md` | every partial function and what was tried |
| `doc/evidence/` | RTTI classes, vtables, and the library identification tables |
| `MATCHING.md` | per-file and per-function status |

## Reporting back

When you hand work back, give:
- the branch name;
- the commits;
- the `tools/verify_change.sh` result, which must be PASS;
- matching before and after;
- a list of anything you left half done or found surprising, such as a name that looked wrong, a struct layout that differs from SSX 3, or a function that looks misidentified.

Put new partial-function notes in `doc/problematic_functions.md`, and compiler behaviours you discovered in `doc/decomp_workflow.md`.
