# Audit of the Matching count (2026-12-24, main 3f22144)

Question from the owner: are the 7,714 Matching functions real matches?

## 1. Are the bytes the same as retail?

This was checked with a byte-level audit written for this review, without objdiff or the project's match rules.
The script is in the session scratchpad as `audit/byte_audit.py`. For every compiled function it:
- applies each relocation with the symbol's retail address;
- compares every word with the retail executable;
- for references to the compiler's own data, compares the bytes the code points at with the bytes at retail's
  address: strings, floats, jump tables entry by entry, and vtables and pointer tables word by word;
- checks the function's length.

| | Count |
|---|---|
| Matching functions with a compiled body under their own name | 7,471 |
| byte-identical | 7,446 |
| differ, all explained below | 25 |
| type-info and inline copies, found byte-identical to a compiled function of their unit | 243 of 243 |
| one compiled body counted for two retail functions | 0 (each identical body exists as often in our object as in retail) |
| names with no listed address, resolved from retail's code to one address each | 787 (0 inconsistent) |
| references to .bss/.sbss, which have no bytes to compare | 381 |
| control: Partials the audit flags as different | 250 of 251 (the other is a type-info function whose bases only tools/type_info.py checks) |

The 25 that differ have the same instructions. What differs is a name or a placement:
- **9 type-info functions** call `__tf19cReplayRecordHeader`, and 1 calls `__tf10SphereTree`. In retail every unit
  calls the first copy (0x00123A48, 0x0023B548), while config/us/symbol_addrs.txt gives the name to a later copy
  (0x0015AD68, 0x00261060). It's a naming slip; a real link sends the calls to the first copy, as retail does.
- **11 functions** use constants such as `tRGB` colours: util/menu, render/ps2bezierman, tu_001D9BA8 and
  tu_001F8C98. Retail builds these in `.bss` with the static initialiser; ours defines them as initialised `.data`.
  The code is the same, but the data placement isn't. It has to be fixed before these units can link from C++.
- **5 DTSENC functions** in snd/ps2/dtsencoder are retail hand-written asm padded to 16 bytes. Ours pad to 8.

An independent reviewer did the same check its own way, plus every $gp-relative operand (269 of 269 equal). Its
re-run of the report gives the same 7,714.

## 2. Is it decompilation?

| Matching | Count |
|---|---|
| type info, written by the compiler from class declarations | 430 |
| inline copies, written by the compiler from headers | 170 |
| retail's hand-written asm kept as asm (rows in doc/evidence/handwritten_asm.tsv) | about 40 |
| decompiled C++ bodies | about 7,070 |
| of which two instructions or fewer | about 1,086 |
| of which over 50 instructions | 1,747 |

The reviewer read a random sample of 40 functions (seed 20261224, recent and older, with type info and copies).
- REAL: 36.
- Pasted hand-written asm with evidence: 1 (SHAPE_name).
- Suspect: 2.
Problems it found across src/:
- **12 static initialisers written by hand as plain functions** (`func_0021EBD8`, `func_001C8CD0`, ...). They store
  constants into `extern D_` globals, and `func_00185F90` hand-writes an array-construction loop. They should be
  real file-scope definitions that the compiler turns into the initialiser.
- **Steering locals**, each confirmed by recompiling without it:
  - `tu_002307F0.cpp:431` `int which = 1;`;
  - `replay.cpp:1206` `unsigned int tick = p->Unknown20;`;
  - `tu_00157DA0.cpp:1094` `int next = frames + 1;`.
- **The named-value marker is undercounted.** Of 288 locals assigned once and used on the next line, 10 carry the
  "match needs it" comment. Most read as natural code.
- **Helpers kept because folding them costs the match**, for example intersect/riderspheretree's `bonePosition`.
- **The g++ named-return-value extension** in basepath.cpp:184 and tu_00250428.cpp:22.
- **The match rules.** Trailing padding accepts any number of nops, not one. The data checks (check_data,
  check_addresses) are a merge gate but not part of the Matching status.

No inline asm without an evidence row, no `goto`, no `extern "C"` in .cpp files, no `register`, and no pointer casts
to RAM data addresses.

## Fixes proposed

1. Rename the two type-info first copies in symbol_addrs.txt.
2. Rewrite the 12 static initialisers as file statics.
3. Fix or mark the three steering locals.
4. Fix the `.bss` constants of the 4 units.
5. Make the Matching status need check_data/check_addresses, and allow one alignment nop only.
6. Report hand-written asm and compiler-written functions apart from decompiled ones in MATCHING.md.
7. Add the byte-level audit to tools/ and to the gate.
