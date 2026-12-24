# Stack slots and saved registers that only differ in their order (GCSE)

From w16. A diagnosis for near matches: it says what kind of difference is left, not what the source was. It hasn't produced a match yet.

## What to look for

The code is the same, but addresses that are kept over calls (`addiu rX, sp, N`, `addiu rX, this, N`) are spilled to other `sp`
slots than retail's, often as a rotation of the same list. Reordering locals or statements doesn't change it.

## Why

GCC's GCSE pass puts such addresses into new registers. It makes them in the order of the buckets of its hash table, and the spill slots
follow the register numbers. For `register + constant`:

    bucket = (14029 + register number + constant) % table size

The table size grows with the number of instructions the function has when the pass runs (about half of it, always odd). So another
order means that retail's source had more or fewer instructions at that point, though the final code is the same: a value written out
instead of a local, an inline function, a value read twice. 14029 was fitted on 18 tables of one file and predicts all their entries; it is
for ee-991111-01, and has to be fitted again for 991111b.

## How to run it

From your worktree root (writes only to .scratch/g):

    python3 ~/tricky-workers/gn.py <src.cpp> <function name without class or arguments> [constants in the order of retail's slots]

- It lists the entries by bucket; `PRE` marks those that got a register. "FORMULA DOESN'T FIT" means: don't trust the rest.
- The constants are those of the list, lowest slot in retail first. Then it prints the table sizes that give that order.
- Read a form's effect from the size, one compile each, instead of comparing slots. A size in the list only makes the slots possible; check
  the match with check_func.py.

## Example

func_0014C2D0 in main/lessonman (99.9%): retail's slots 0x284-0x294 hold sp+0x120, sp+0x140, sp+0x160, sp+0x180 and this+0x470; ours start
with sp+0x180.

    python3 ~/tricky-workers/gn.py src/main/lessonman.cpp func_0014C2D0 0x120 0x140 0x160 0x180 0x470
    func_0014C2D0: 351 buckets, 156 entries
      ...
      sizes that give this order: [325, 339, 347, 349, 355, 357, ...]

What moved the size there: an inline function for the twelve colour calls 351 -> 335, one for the four frame lines 351 -> 345. Inline getters
that return a member, and orders of locals: no change. In cLessonMan's constructor (329, retail's order needs 335 or a larger size) writing
`D_00331EA8[Unknown510].Prefix` out instead of keeping a pointer gave 333, but changed the rest of the code.
