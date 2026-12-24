# How to test file borders (for sp2 and sp3)

The scripts are in ~/tw/sp2/.scratch and ~/tw/sp3/.scratch and only read. Run them from that folder with `python3 -B`. (~/tw/sp is gone.)
core.py has the worktree's path in `R`; if you copy the scripts, change that line. tail.py, m3.py, k3.py, ex2.py, s3.pkl and s3order.txt are only in sp2.

## Scripts and tables

| file | gives | how to run |
|---|---|---|
| fn.py A B [C D ...] | functions in a text range: address, kind, instructions, name, units that call it (<-), data it reads (d .data, r .rodata, b/B bss) | `python3 -B fn.py 2B6AE0 2B7F80` (hex, no 0x) |
| rd.py A B [C D ...] | .rodata range: strings, tables, type-name lists (T:), yaml rows, who reads it | `python3 -B rd.py 3871A0 387210` |
| ro3.txt | all 191 type-name lists: H = start of the literals before it, L = the list itself, n = names, yaml rows, readers | text file |
| ro4.py N ... | the names in list number N | `python3 -B ro4.py 34 35` |
| tail.py | ordinary functions after end-of-file copies, and borders that have no such mark before them | `python3 -B tail.py` |
| ex.py | data read only by a group of units, and by more than one of them (edit the list J in blk.py) | `python3 -B ex.py` |
| m3.py | per _Unknown unit: SSX 3 files that hold functions of the same class and name | `python3 -B m3.py` |
| k3.py 'regex,regex' | SSX 3 files whose functions match a pattern | `python3 -B k3.py 'Rumble'` |
| s3order.txt | SSX 3's file order | text file |
| F.pkl, layout.txt, s3.pkl | data behind the scripts | - |

Kinds in fn.py: I static initialiser, G its destructor partner, T type info, D copy of operator delete, f everything else (also inline copies).

## What proves what

- **Join, by a missing copy.** An inline function gets a copy at the end of every file that calls it; the linker keeps the first for all calls.
  A unit that calls one (operator delete, isSecond, bxLogPrint, cBoolStack::pop) but has no copy is not a whole file: it goes on to the next copy.
- **Split, by an ordinary function after a copy.** Copies, type info and D are the end of a file.
- **Join, by one type-name list.** A file with bx/appman.h has exactly one list, ending in cAppMan, cLoadModule, cGameModule, cExecutionMan.
  Two units that read TheAppMan (0x337C58) and share one list are one file. This is ONE proof; find a second.
- **Join, by data order.** A unit's own tables between two variables of the neighbour's .data (ex2.py shows such a run).

- **Join, by .bss or .data order.** Files follow each other in the same order in .text, .data and .bss. If the second unit's variables stand before the first unit's, both are one file.
  The script for this is lost with ~/tw/sp: run ex.py's code first, then go through `sorted(who.items())` for the address range (.bss or .data) and print the units in `unit(f)` for each address. A static initialiser shows where its file's block starts. This proved 0x15ADA8 + 0x15F060.
- **One initialiser per file.** Its header colours fill one block in .bss. This comes from the headers, like the type-name list, so the two together count as one kind of proof.

## Traps

- Four lists of only four names have no code that fits, for example 0x36F910. Don't give a unit "its own list" by counting alone; check that its functions read TheAppMan.

- More lists than units does not prove a split: files without any code have lists too.
- Library files, courseresolve_common/ps2 and gamesock have no list or no delete copy although they call delete.
- A list can stand before its file's constant tables, not only at the end (0x168360, 0x16B9A0, 0x1D50B0, 0x2307F0).
- ro3.txt cuts lists by repeats. Where four names end one list and start the next, the cut can be off by one list: read rd.py's output.
- Two functions with the same bytes aren't always copies. A copy has no caller or reference of its own, and the first one has them all.
- Names like _GLOBAL_$I$xyz are ours, not retail's. They prove nothing about the first function of a file.
- The first copy in the game has all the callers, so it looks like an ordinary function (0x188990 bxLogPrint, 0x2B70C0 resize).
- landing-4.md lists borders ruled "not provable" (search USER LIST). Some have a proof now; say which one is new.
- The findings and split-proposals-2a.tsv are made with ssxdvd.yaml at 8ba0ae50 (batch 21, tricky-land on 2026-12-24). w08-r3 and w15-r3 move .rodata borders since then.

My findings for your ranges: split-findings-170000-up.md in this folder. Check them before you use them.
