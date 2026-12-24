# Functions after the static initialiser: how to move them into the headers (w15, pilot 2026-12-24)

**What it is.** GCC writes a header's inline functions, when a unit has to write them at all, after the unit's own functions and its static
initialiser. In the units of r3-w15-inline-order.txt retail has functions there that we write before it. objdiff doesn't see the order,
so the match count doesn't change, but such a unit can't link from its compiled C++.

## Pilot
| unit | kind | result | matches |
|---|---|---|---|
| tu_001864F8 | virtual member of cVideoModule | inline in the class: right place | nothing lost |
| path/aipath, path/basepath, tu_00196990 | small non-virtual members, empty virtuals | a header per class with the pragma pair: right place and order; aipath links | nothing lost |
| tu_00168720 | copy of operator delete | gamedelete.h instead of the hand-written body: right place, right code | 1 stops counting, not committed |
| tu_00105A60 | copy of vector * float | no copy: nothing in our unit calls the operator | 1 lost, taken back |

Committed: 936c79f3, 207101be. Whole object build, copies in other units and the count by address included: 7,913 -> 7,913.

## Steps
1. Look at the names after `|` in the list, and sort them:
   - `name__5cFoo...`, a member of a class: steps 2 to 5. About 250, and about 70 destructors `_$_...`.
   - `func_XXXXXXXX__F...` or `...14cUnknown337FE8...`, a copy of a free function or of another class's function: about 90. See "Copies" first.
2. Move the body into the class in the header and delete it from the .cpp. The INCLUDE_ASM line stays. An empty function often has no INCLUDE_ASM line
   (one body for both builds): add the line, then `rm -rf asm .splache` and configure again, or the assembler doesn't find its .s file.
3. Does the unit define the class's first out-of-line virtual function? Then ALL inline members of the class are written there, non-virtual ones too, without
   a pragma and without a header of its own (corrected 2026-12-24: cApplication, 1b959bfb). Try this first. Only for a class without such a function (path/aipath)
   use `#pragma interface` in the header and `#pragma implementation "<header>"` in the unit (both under SKIP_ASM, the second above all includes). The pair writes ALL
   inline functions of the header, so the header must hold only what retail has in that one unit. With the pair, a member that the compiler
   won't put in line (a void function that ends in a call, a destructor of the kind `~X() {}`) lands at the START of the unit and gives the static initialiser its name.
4. Order: GCC writes non-virtual and virtual ones in the reverse order of their declarations. Put the declarations in the order that gives retail's.
   The classes follow the same rule: the order of their destructors and type info shows the order of the classes (cUnknown1CAEF8 between cAppMan and cApplication,
   cUnknown1F8C98 after it, so its header is included after bx/appman.h).
   Never change the order of the virtual functions among themselves: that's the vtable.
5. `python3 tools/check_func.py --unit <unit>` for the unit, then the whole object build and tools/funcs_lost.py. Callers in other units now
   get the function inline: a caller that retail has with a `jal` could lose its match. List retail's jal callers first. Tested once: cGame::Init calls
   cApplication::func_0017C2E0 in retail, and the compiler doesn't put that function in line, so the call stays.
6. Compare the offsets of all functions in obj/current and obj/target: with everything in its place they are equal, one by one.

## Copies
- tools/inline_copies.py counts a compiled copy only in a unit with a row in doc/evidence/inline_copy_units.tsv, and only if the unit lacks none and has
  none too many. Without the row the change is right, but the count falls. So: rows first, then the hand-written bodies.
- tu_00168720 is ready: `--all` says "1 would pair; too many: []; too few: []". The change is in r3-w15-tu_00168720.patch. It needs its row, and w16 thinks that it
  is one file with tu_00168360.
- An operator's copy only appears when the unit calls it. If our C++ has no such call, leave the hand-written body.

## Pragmas
Don't add a pragma pair to a header whose classes' type names retail has in many units (r3-w15.md, "What decides a class's type name"): the pragma stops
them. Those headers have it off on purpose: util/menu.h, intersect/tree.h, ai/boarder.h, tu_00201B50.h.

## Time
From the merge to the last commit about nine minutes, two whole object builds and the links included, at a time when the machine was quiet. In the morning
one such build and link took about ten.
