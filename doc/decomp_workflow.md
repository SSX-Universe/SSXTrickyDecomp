# Decomp workflow

How a function goes from asm to matching C++, for people and for worker agents. Read `doc/styleguide.md` and
`doc/name_sources.md` first.

## Setup (worktree)

Work in your own git worktree, never in the main checkout, and never run two builds in one checkout.

```bash
tools/worker_setup.sh
```

Keep scratch files (baselines, dumps) inside your worktree or a directory of your own: workers share `/tmp`.
This links the git-ignored pieces (disc, venv, compilers, objdiff) from the main checkout, re-splits and builds the
objects (`./configure.py -c --objects && ninja`).

## Decompiling one function

1. **Read the asm**: `asm/nonmatchings/<unit>/<symbol>.s`. Check `doc/evidence/` for its class (vtables,
   `virtual_owners_ntsc.tsv`) and the SSX 3 decomp (`/home/glitcher/ssx3/src`) for the same class or file. SSX 3 is
   a later game: its code is a candidate, and Tricky's asm decides. Layouts often differ.
2. **Name it** if it is a member function: the C++ must define the mangled symbol, so rename it first (GCC 2.9
   mangling, e.g. `activate__8cMenuSysi`, constructor `__8cMenuSys`, destructor `_$_8cMenuSys`):
   ```bash
   python3 tools/rename_symbol.py 0x001895E0 activate__8cMenuSysi   # updates symbol_addrs.txt and INCLUDE_ASM
   ./configure.py -c --objects && ninja -j3                          # re-split under the new names
   ```
   A repeated parameter type is written `T<n>`, where n is the index of the earlier parameter. Members count
   `this` as 0, so `f(const char*, const char*)` is `f__FPCcT0` as a free function and `f__3FooPCcT1` as a member.
   Static data members mangle as `_<class>$<member>` (`_8t4Matrix$Identity`); static member functions as
   `name__<len><class><args>` with no `F` or `v` (`_timerFunction__16cPS2ExecutionMan`). Float arguments don't use up integer
   argument registers (`f(float, cX*)` passes the pointer in a1 after `this` in a0).
   Define functions in address order: two empty virtuals defined in swapped order changed the vtable and the link.
   Vectors: a 16-byte copy compiles to `lq`/`sq` only through the 128-bit `tQuadWord` type (`src/math/vector.h`,
   as in SSX 3's EA vector header); a plain struct copy gives `ld`/`sd`. A `t4Vector` returned by value needs its own copy constructor (`t4Vector(const t4Vector&)`, the same `tQuadWord` copy) to give the hidden-pointer return one `lq`/`sq`; the base `t4vect` must stay free of constructors, or arrays of vectors in other classes grow construction loops.
   A callee declared `void` that really returns a value can swap v0 and v1 after the call (`copyTextPart` returns its
   destination, as `strncpy` does; `cFE3DWColouredText::unknownSlot11` matched once it was declared so).
   GS register values are best written as the Sony SDK's libgraph macros, with every field, zeros included
   (`SCE_GS_SET_CLAMP` in `render/bxps2ds`: the zero fields change the code).
   Loops over a constant bound often match only as `do { ... i++; } while (i < N);`.
   Names follow `doc/name_sources.md`. A function with no evidence for a name keeps `func_XXXXXXXX` (as a member,
   `func_XXXXXXXX__8cMenuSys...`). Never invent a name.
3. **Write the C++** under the `INCLUDE_ASM`, guarded by `SKIP_ASM`. The matching build keeps the asm, and
   objdiff compares your compiled C++ against it:
   ```cpp
   INCLUDE_ASM("util/menu", activate__8cMenuSysi);
   #ifdef SKIP_ASM
   void cMenuSys::activate(int active)
   {
       Active = active;
   }
   #endif
   ```
   Slot numbers in `doc/evidence/vtables_ntsc.tsv` skip the type-info entry: a virtual call loading the function
   from byte offset `8*(slot+1)+4` of the vtable is tsv slot `slot`.
   A class's block in `vtables_ntsc.tsv` can also hold the vtables of embedded or secondary-base classes, so a
   listed slot doesn't prove ownership (in `object/railmannode`, `cRailManNode` "slot 65" is another class's
   destructor). Trust the low slots (0 destructor, the base's known virtuals) and the `this` offsets the code
   uses; when a function's members don't fit the class, leave it a free `func_` and skip it.
   Classes go in the unit's header (`src/util/menu.h`), members in offset order with offset comments, virtuals in
   retail vtable order. Declare only what decompiled code uses; `UnknownXX` for members whose purpose is unknown.
4. **Check it**: `python3 tools/check_func.py <unit> <symbol>` prints MATCH or the % with a side-by-side diff.
   `--unit <unit>` checks every decompiled function of the unit; run it after editing a shared header.

## The assembler step, and the toolchain gap it emulates

Game code (`.cpp` units outside `LIBRARY_GROUPS`) needs no emulation. `configure.py` preprocesses it with 991111's native
`cpp`, compiles it with 991111b's `cc1plus` under Wine and assembles it with 991111's native `as`, which writes the same nops
between coprocessor instructions as retail's (`doc/evidence/game_compiler.md`).

`lib/spch` needs none either: its compiler, 990721, comes with an `as` that fits. The rest of EA's libraries is assembled
with the `as` of `ee-991111-01`. That one leaves out those nops, and its compiler writes
two nops before `div.s` that retail doesn't have. `configure.py` compiles these units to assembly, runs
`tools/ee_as_hazards.py` on it and then assembles it. The script applies three rules, with no exceptions per function:

- a `nop` after `mtc1`/`mfc1`/`li.s` when the next instruction reads the register just moved;
- a `nop` between `c.<cond>.s` and `bc1t`/`bc1f`;
- no compiler nops before `div.s`.

Retail follows them everywhere except in three EA library functions, which leave out 35 of the nops after `mtc1`/`mfc1`:
`savefloatregs` (32), `MIXI_convertfloatto16` (2) and `DTSENC_decimatelfe` (1). No game function breaks a rule. A fourth step, for
the sound library only, keeps `as` from padding short loops; see "Compiler flags". It is chosen per library,
from the counts in retail, never per function. These rules reproduce retail's instructions, not how its assembler worked.

The script's header gives the retail counts for each rule. In any unit: never write source that tries to produce these nops,
and don't record them as the reason for a partial: a nop that still differs comes from the code around it.

A `div.s` in a branch delay slot is within reach since the game is compiled with 991111b (2026-12-23). A partial recorded
before that with "div.s in the delay slot", or with a register or stack slot swap as its only difference, is worth
compiling again.

## Library calls

Calls into the C library, EA's memory and sound libraries or Sony's SDK go through stand-in headers in `include/`
(`string.h`, `realmem.h`, `snd.h`, `spch.h`), one `extern "C"` block each, declared under the executable's own
symbol names (`libc__strcmp`, `REAL__MEM_alloc`). The SDK code itself stays asm. `delete[]` calls `__builtin_vec_delete`
(0x14A040), so write `delete[] p;`; `new[]` keeps a 0x10-byte cookie.

EA's PATH music library (`libs/pathxSND.c`, C, allocation tags "PATHXbnk"/"PATHXbkh") is linked inside
`sound/musicsys` at 0x222FE8-0x223D60. Its functions are decompiled there for now; they belong in their own C unit
once the unit bounds are settled.

A game helper with no name and no `extern "C"` caller (e.g. the ushort string helpers at 0x17CC80) can be given
a mangled `func_XXXXXXXX__<args>` name with `tools/rename_symbol.py` and declared as plain C++; renames that
swap two names must go in two steps (the tool refuses a name already in use).
Don't rename a function that other units call through an `extern "C"` declaration to a mangled name: their
calls break (one rename cost `sound/musicsys` a match). Keep the symbol and declare it in a stand-in header.

## Inline functions and their copies

- An inline function GCC couldn't inline is emitted as a weak copy in every unit that uses it, and only one
  address can carry the name: name and check the first copy, leave the other copies as asm.
- A constructor that retail inlines into another constructor (`cListNode` into `cList()`) must be defined
  inline in the header; an out-of-line one adds a `jal`.
- A derived class with no declared destructor compiles to `j <base dtor>` with no vtable store, as retail's stub
  destructors do; writing `~Derived() {}` adds the store.

- Inline functions that retail also has as out-of-line copies in a unit: give the header `#pragma interface`
  and the unit `#pragma implementation "<header basename>"` under `SKIP_ASM`, above the includes (bare file
  name, not a path), as SSX 3 does (`bx/bxobjnode` with `bxobjnode.h`).
- A global with a constructor gets GCC's static initialiser `_GLOBAL_$I$<first global>`: name the stub that way
  and define the global (`cBucketMan gBucketMan;`) under `SKIP_ASM` only.

- `operator delete` was inline in a header of the original: retail has a copy of it among the inline copies of many
  files. A unit that lacks only that copy (`inline_copies.py`: "retail has func_X, ours doesn't write it", with X the
  pool-or-REAL free) includes `include/gamedelete.h` under `SKIP_ASM`, directly after `common.h`, so the copy is written
  where retail has it. One missing copy keeps every copy of the unit from counting. `include/gamevecdelete.h` does the
  same for the array form, `operator delete[]`, which has the same code (a unit with `delete[]` calls and one copy, or with
  two copies in a row).

## Budgets and partials

- Fresh function: 2-3 real attempts (compiles), then record it as a partial and move on.
- An existing partial: up to 8-10 attempts.
- A partial keeps its best C++ with a one-line comment above it (`// 78%, see doc/problematic_functions.md`) and a
  row in `doc/problematic_functions.md`: best %, what differs, every form tried.
- Common fixes (from SSX 3): v0/v1 swapped around a call means the callee's declared return type is wrong; a run
  of zero stores is rotated (put the store retail emits first last in the source); loops over member arrays match
  in index form; an odd float literal is often a folded expression.

More levers that matched partials here:
- To keep an index loop from folding a member offset into a symbol or loop pointer, read the element through a
  pointer local (`T* e = &table->Arr[i]; e->Field`); a pointer local to a global table keeps `sym+0x27E0` apart.
- A first-branch `return;` makes the other path's call a real `jal` (retail tail-calls on one path only).
- The declaration order of locals changes register allocation; a reference local defined after the first tests
  moves its `addiu` into a later delay slot.
- Holding a test in a named local before a store (`int atTop = a == b; block->state = 1;`) puts the store in
  the branch delay slot, as retail does.
- When hand reordering fails, search statement orders: each `check_func.py` run takes about 0.3 s, so a script
  can hill-climb over a few hundred orders (`pathxSND_close` matched that way).
- This compiler's constructors always return `this`: a retail function that doesn't is an init function, not a
  constructor (`__9cPadCache` is misnamed and needs a real name).
- Some retail "index" loops are count-down pointer walks in source: `do { ...; n--; e++; } while (n >= 0);`.
- A `switch` that returns string literals must list its cases in the order of the strings in `.rodata`, or
  `check_strings` rejects them.
- An out-of-line constructor that passes `a1` straight on to its base constructor is a `(int bucket)`
  pass-through (`cAI(int bucket) : cBxObjNode(bucket)`), not a default constructor.
- splat ends a function at its last `jr ra` or tail `j` that no branch passes, so case bodies or an epilogue that only
  the jump table reaches become a `func_XXXXXXXX` of their own (a `jlabel` in its .s file, and in the `jtbl_*`).
  Give the real function its size in symbol_addrs.txt (`//type:func size:0x818`) and drop the false one's INCLUDE_ASM.
- GCC 2.9 puts a class's vtable pointer after all of the class's own data members, not where the first
  `virtual` is declared (`cCourseResolve_Common`: vptr at 0x10; the node classes: 8).
- A `void` function whose last statement is `new (...) T(args);` tail-jumps to the constructor; `return new ...`
  does not.
- `(double)f` (printf arguments) calls libgcc's `fptodp`: the EE has no hardware double.
- When a derived class overrides a base virtual, give it the base slot's name (`update`, `render`), not
  `unknownSlotN`, or it becomes a new slot and every virtual call through the class shifts.
- A null test of a pointer-to-member compiles to the index-halfword test: write `if (mCallback != 0)`.
- A loop whose retail compare is `sltu` wants an `unsigned int` counter.
- An inline helper retail needs but no symbol names (it has no address of its own) gets a placeholder after
  what it works on, in the `Unknown` style (`cReplay::isPlayback()`), never a made-up descriptive name.
- `BXrand()` (0x23D4A8) and `BXrandom` (0x345E58, a `cRandom`) are SSX 3's `bx/bxutil` RNG.
- A branch that compiles to `xori; bnez` against a constant is an inline bool accessor (`isState(k)`); writing
  `State == k` in place gives `bne` against a preloaded constant.
- Write float constants that are fractions as fractions (`365.0f / 512.0f`); decimal guesses miss by one lsb.
- A switch with two identical case bodies needs both bodies written out.
- A base virtual that ignores its argument still takes it: if an override keeps `a1` in a saved register and
  passes it on to the base slot, declare the parameter on the base slot too (cFE3DState slots 14, 15, 21, 26).
- Value read once before a call and used after it (`lb s0, 0x2e(a0)` kept in a saved register): hold it in a
  local, as the source did.
- Retail puts the out-of-line copies of a class's inline accessors after the unit's real code, the class's
  destructor last in each group: the destructor tells which class the accessors before it belong to.
- A base with a `t4Vector` member is 16-byte aligned, so a derived class's members start at the padded size; no
  filler member for the padding.
- A while loop that skips sentinel/unselectable list entries with wrap-around: `while (isSentinel() || !x || y)`
  with the body re-testing `isSentinel` (cFE3DMenu next/previous).
- To find a helper's `this`, read the call's delay slot: `addiu a0, a0, 0x70` there means the helper belongs to
  the object embedded at 0x70, not to the outer class.
- `bnezl` with the store in its delay slot comes from `if (!f()) return 0; x = 0; return 1;`; the nested
  `if (f()) { x = 0; return 1; } return 0;` gives `beqz`.
- The app global `D_00337C58` is declared once, in `bx/appman.h`, as `cApplication*` (`cAppMan`'s constructor stores
  `this`). `cApplication` derives from `cAppMan`, so its members start after the vtable pointer at 0x2C and hold
  everything the units read (graphics at 0x724, the game at 0x730, the 3D module at 0x734). Include `bx/appman.h`
  and use its members; never re-declare the global with a local stand-in type.
- `#pragma interface` in a header stops every unit that includes it from emitting that header's vtables and
  implicit destructors; they compile only in the unit with `#pragma implementation "<header>"`.
- A parameter passed straight on to a callee (no `sll`/`sra` sign or zero extension) is an `int`, not a `char`.
- Jump-table functions that splat leaves whole (all `jlabel`s inside one symbol) match with a plain `switch`,
  cases in table order.
- A wrapper that calls and then returns (`jal`, not a tail `j`) is `int f() { return callee(); }` with a `bool`
  callee: GCC 2.9 tail-calls only when the return modes match (an `int` or `void` callee tail-calls).
- A local `int t[10] = {...}` reproduces a stack copy of a rodata table.
- A `switch` whose jump table splat keeps whole needs every value listed as a case, even those that only
  `break` (replay `updateControlCmd`: cases 3 and 5-13).
- Count-down loops that test after the decrement are `do { ...; n--; p++; } while (n >= 0)`.
- Retail source has dead stores (`cHighlightRecorder::dropCurrent` matches only with its second `HeldFrame = 0`); keep them.
- `c.lt.s; bc1f; mov.s` with the `mov.s` in the delay slot is a max, not a min.
- A guarded call with a `return 0` tail is `if (x != -1) return f(x); return 0;`, not a `result` local.
- Type-info functions that `tools/rtti_extract.py` misses (never named) still name classes: follow a
  constructor's vtable store to slot 0 and read the `__rtti_class` name string (how `cBoarder` was found).
- `{ call(); return; }` inside an `if` that has code after it tail-calls (`j`); retail's `jal` + `b` comes
  from `if (...) call(); else ...`.
- `~Derived() {}` inline in the class gives retail's "store vptr, `j` base destructor" stubs.
- `0xFFFFFFFF` built with `lui`/`ori` (not `addiu -1`) is an `unsigned int` variable.
- Moving a C++-only function (no INCLUDE_ASM) into a header as an inline: put an INCLUDE_ASM line back, or
  the matching build loses it.
- A local initialised before a call it is used after is live across the call: `item = 0;` before the
  `read` call reproduced retail's saved register (replay frame-reference helpers).
- GCC's `<?` / `>?` min/max operators exist in this compiler; `writeBuffered` matches only with `<?`.
- Through a base at a non-zero offset (`cBoarderState` at +0x10), `Slots[other->Index]` folds the base
  into the displacement and reloads the index after each store unless index and entry are locals.
- Indexing a table with a call (`row[(f() & 3) * 4]`) keeps retail's order when the row pointer is a local
  computed first.
- A `float` member zeroed with `sw $0` looks like an int store: check its other users before typing it.
- `#pragma interface` stops every class in that header from emitting its vtable in other units, so give a
  class whose inline copies you need its own header (`ai/airefman.h`) instead of adding the pragma to a
  shared one.
- `new ("tag", 0x10) T(a, b)` reproduces `REAL__MEM_alloc` with the flag, the memset and a null-checked
  conversion to a second base.
- GCC 2.9 mangling repeats builtin types (`iiffff`); only class and pointer types become `T<n>`/`N<n><n>`.
- Inline `Foo() {}` declared before `virtual ~Foo() {}` gives the retail emission order dtor, ctor, `__tf`.
- String literals show as `.rodata` relocations against retail's `D_xxxx` in objdiff and count as diffs
  until the rodata is split.
- Debug-print format strings in `.rodata` ("Num Contexts", "Parent ID") give field names directly.
- `x ? "Big" : "Little"` gave `beqz` where retail has `bnez`; `x == 0 ? "Little" : "Big"` matched.
- `if (count > 0) { do { f(p); count--; p++; } while (count != 0); }` matches retail's counted loops where a
  `for` gives 97-99%.
- FE state slots 21 and 26 take the calling `cFE3DWidget*` (the group/menu handler passes `this`); slot 23
  is unconfirmed (its callers pass a widget too).
- Before changing a callee's signature, grep every declaration of it: two workers gave `getPicture` two
  different ones (`(void*)` in fe3dstate.h, `extern "C" (void*, int)` in fe3d_callees.h) and the merge lost
  matches. The asm (`$a1` used) settled it; one C++ declaration now lives in bx/appman.h.
- A pointer-to-member constant in `.rodata` reads `{0, -1, function address}`; the address names the
  callback (how cBXAudio's monitor callbacks were found).
- Two bases with a member of the same name (`cMonitor::mPaused` at 0x8C, `cBankMonitor::mPaused` at 0x8DC):
  qualify it to get the offset retail uses.
- Bit-test accessors on a flag word match with `(f >> n) & 1`, `f & 1`, `(f & mask) == 0`, `f == 0`.
- A `tVec4F` member assignment with a plain `operator=` gives retail's `ldl`/`ldr`/`sdl`/`sdr` pairs.
- `object/railmannode` holds the code of about 20 node classes, most known only by a `c...NodeState` RTTI
  entry; several constructors store vtables other than the ones RTTI attributes. Identify a function's class
  (e.g. by its replay marker constant against the `c...NodeState` list in `__tf` order) before naming it.
- `flags = cond ? flags | 1 : flags & ~1` gives `addiu -2` only with a signed `int` field; `unsigned` gives
  `lui`/`ori`.
- A virtual call `lh`/`lw` pair at vtable offset `off` is slot `(off - 4) / 8 - 1` (0x4C is slot 8).
- A `tVec4F` member set from constructor arguments matches as a mem-initialiser; assigning `tVec4F(...)` in
  the body builds a stack temporary.
- An unnamed `__tf` function names itself: its `lui $5, %hi(D_...)` points at the class-name string
  (18 control/motion classes and `cBoarderHandler` in `ai/boarder` were found this way).
- A `jal` to a vtable-slot function the compiler couldn't devirtualise is a qualified call
  (`Ptr->cClass::func()`).
- A non-virtual empty destructor declared inline (`~X() {}`) gets an out-of-line `_$_X(this, int)` copy in
  each unit that destroys a member of that type; the member must have its real type, not a char array.
- `a == f()` and `f() == a` give different compare registers (`bne s1, v0` / `bne v0, s1`); try both.
- A member hidden by a same-named member of another base (`cBankSys::mBank` hides `cBankManager::mBank` in
  `cBXAudio`): qualify it to get retail's offset.
- Retail's bool tests are often `if (a && b && c) return true; return false;` (as in SSX 3);
  `return a && b && c` or a result local gave 84% or less (`SameTriggerInstance`).
- A bool function ending in `return f()` where `f` returns `int` gives retail's final `sltu v0, zero, v0`.
- `bool` is 4 bytes in this compiler.
- A jump-table `switch` matches only with its cases written in label-address order (retail lays case bodies
  out in source order); identical bodies at different labels are separate cases.
- `__builtin_strcpy(dest, "literal")` gives retail's inline `lwl`/`lwr` string copy.
- `strncpy` (0x2FD630) was named `libc__newlib_memset_`; the game's memset and memcpy calls go to EA's
  `MEM_fill` (0x2CC808) and `MEM_copy` (0x2CE114), as in SSX 3.
- In a shell rename loop write `${a}__17cClass`, not `$a__17cClass` (the latter expands a different variable).
- A class with a virtual base takes an in-charge flag in a1 in its ctor/dtor (`a1 & 1` delete, `a1 & 2` destroy
  the virtual base); its secondary vtable needs a `_vt$<Class>$<Base>` data symbol for the relocations to match.
- A derived destructor inlines its base's destructor only when that destructor is inline in the header.
- A manager function called right after `new` (or right before `delete`) that doesn't return `this` is an
  `Init`/`Purge` pair, not a constructor/destructor; name it from SSX 3's manager call sites.
- A fixed scratchpad store is `*reinterpret_cast<unsigned long*>(0x70000000 + off)` (`lui at; sd`); a pointer local
  gives base-plus-offset instead.
- Reading a field before a call whose result is used next (`int state = r->X; int s = f(r);`) puts the `lw` in
  the call's delay slot as retail does.
- A symbol must start a function: naming a jump target inside another function (`setupPractice` in
  `setupSingle`) makes splat drop the label and the link fails.
- `LOCALE_getstr` (text lookup) is declared once, in `reallocale.h` (a C function, as in SSX 3), returning `const unsigned short*`
  (locale text is 16-bit); `main/lessonman.h` includes it and the lesson's `Choices` are `const unsigned short*`.
- A retail `lui/addiu %lo(G)` followed by a separate `addiu 8` (`gGameData + 8`) is an inline accessor returning the
  member's address: `gGameData.getOptions()` (`main/gamedata.h`, `return &Options;`). `&gGameData.Options` folds the 8
  into the `%lo`. Code outside `cGameData` always reads the block through the accessor; the class's own methods
  use `Options` directly (the accessor there breaks three matches: `applyOptions`, `getRecords`, `resetRider`).
- `Items + i + 1` and `&Items[i + 1]` are both natural forms and can compile differently: use the one that matches.
- Reading a widget into a local (`cFE3DProgressBar* bar = getByID(2)->Unknown114;`) before `obj->slotN(bar->X)` moves the
  vtable load after the `getByID` call as retail has it; the inline `a->slot(getByID(..)...)` form loads it first.
- A public global with a constructor or an initialiser goes to `.data` with this compiler, a file `static` one to `.bss`.
  So a constant that retail builds in `.bss` in the static initialiser is a file static (`static const tRGB ...`), and
  the initialiser is then named after the unit's first public symbol. A static initialiser is never written by hand:
  define the objects (or include `ui/overlaycolours.h` under `SKIP_ASM`) and let the compiler write it.
- A unit with no public global gets an initialiser named after the object file plus a random suffix, which can't pair
  with retail's. List it in `config/static_inits.txt` with retail's name and run `configure.py` again:
  `tools/rename_static_init.py` then renames the unit's one `_GLOBAL_$I$` (and `_GLOBAL_$D$`) symbol after the
  `-DSKIP_ASM` compile, and nothing else. It must still pass `check_func.py`, bytes included. Don't list a unit that has a
  public global, and don't add one just to get the name.
- Static init/destructor stubs are `_GLOBAL_$I$_$_<first function's mangled class>` / `_GLOBAL_$D$...`, named
  from the unit's first function, not its first global.
- Two different types must not share a name across headers (ODR): Tricky's menu colour is three floats, so it is
  `tRGB` (SSX 3's name), not the four-float `tARGB` in render/bxps2tex.h.
- Many leftover `func_` members are vtable overrides: check the class's rows in doc/evidence/vtables_ntsc.tsv first.
- A method defined inline in a `#pragma interface` header class wasn't inlined into another class's code in the same
  unit (`cTextBlock::setScale`); open lead for `func_002B4CC8` and `setAlign`.
- Read a jump table's case order from its `jtbl_*` in rodata (label addresses), not from the case values.
- `lb` against retail's `lbu` in the FE factory functions: retail inlines the base accessors
  `getUserNum`/`00276440`/`00276450`, which are out of line in fe3dstate.cpp here; making them header inlines is
  the lead.
- GCC's implicit `operator=` keeps the destination's vptr, so a polymorphic struct copy is just `a = b`.
- Fields that retail reloads every use (DMA buffer indices) are `volatile` in the original, as in SSX 3; take the
  qualifier from SSX 3's declaration, never add it only to match.
- Not reproduced from source yet: several uncombined induction pointers in one loop.
- GCC 2.9 spells repeated parameters `T<n>` (`textPreRender__9cMenuItemPCcT1T1`), not the `N<count><n>` form SSX 3's
  2.95 names use (`PCcN21`): translate SSX 3's mangled names before renaming. A struct passed by value is `G<len><name>`
  (`render__13cBoolMenuItemG5tRect`), and the caller passes the address of a stack copy.
- A struct that retail copies with four `lw`/`sw` (not `ldl`/`ldr`) has a user-written member-wise copy constructor
  (`tRect(const tRect& r) { X = r.X; ... }`); with it the by-value `tRect` returns and the `a.W > b.W ? a : b` copy
  match, and constant fields are folded into the copy (`util/menu` Space `preRender`).
- Inline setters of a class are emitted out-of-line in the order *opposite* to their declaration; declare them in the
  reverse of the retail address order. Under `#pragma interface`/`#pragma implementation` the implementation pragma
  must be inside `#ifdef SKIP_ASM`, or the matching build defines each symbol twice (asm and C++).
- A tail group of retail's unit is, per class, its inline members, then `__tf<Class>`, then the implicit destructor:
  the first two address-ordered functions before a `__tf` belong to that class, which settles owner and member offset.
  Implicit destructors of classes whose constructors are decompiled come for free: just rename the symbol.

- Naming a base class on a member (`cResultsOverlay::Entries[i]`) can compile to other code than the plain name
  (`Entries[i]`): the address is added the other way round. Qualify only where the name is ambiguous
  (`cRaceResultsOverlay::updateOverlay` matched this way).
- In an inline helper, where a local object is declared among the stores moves registers in the caller
  (`cBoarder::predictFlight` matched with `fall` declared before the first store).

## Banned in game source

None of these may land, even when they produce a match; record such a find as a lead in the partial's row:
`goto`, empty `do {} while (0)`, FAKEMATCH markers, unused padding locals, register pins or asm register variables,
`volatile` only to match, redundant `__typeof__` temporaries, same-value reassignments, dead stores, casts that only
steer code generation, empty or fake `__asm__`, invented symbol names, `extern "C"` for C++ code.

## Compiler flags

Game code is built with `-O2 -G0 -fomit-frame-pointer -fno-exceptions`, and its C++ with `-frtti` or `-fno-rtti`: see the
table and "RTTI" below. EA's libraries were built apart from the
game, with other compilers and flags; `LIBRARY_GROUPS` in `configure.py` picks them by path for the decompiled code (the
`-DSKIP_ASM` objects). The matching build, which is all retail asm, doesn't use the
table: every C and C++ unit goes through ee-gcc 2.9-991111-01 and binutils, and it needs no Wine.

| Units | Compiler | Flags besides the common ones | Short loops |
|---|---|---|---|
| the game's decompiled C++ (the `-DSKIP_ASM` objects) | ee-gcc 2.9-ee-991111b, assembled with 991111's `as` | `-frtti` | padded |
| the game in the matching build and in `obj/target` | ee-gcc 2.9-ee-991111-01 | `-fno-rtti` | as in the asm |
| `lib/spch` | ee-gcc 2.9-ee-990721, with its own `as` | none | not padded |
| `realcore`, `mem`, `shape` | SN ee-gcc 2.95.3 v1.14 | `-G8 -fno-strength-reduce -funsigned-char` | padded |
| `snd` | SN ee-gcc 2.95.3 v1.14 | none | not padded |

A `.c` unit of the game (there is none) would still be built with 991111-01. The permuter's settings
(`permuter_settings.toml`, written by `configure.py`) use the native 991111, which needs no Wine: its code differs from
991111b's in 14 of 4,672 functions, in registers and stack slots. `tools/check_func.py` decides whether a find matches.

`_Unknown` units inside the library range are in the group of the code around them. How each was measured (2026-12-23):

- **`lib/spch`**: ee-gcc 2.9-ee-990721 matches 92 of its 103 decompiled functions; 991111-01 matches 81, all among the
  92. Of the builds tried only 990721 agrees with retail in the other traits too: `doc/evidence/spch_990721.md`.
- **Compiler**: a function that saves `$31` with `sq` comes from SN's compiler, one that uses `sd` from ee-gcc 2.9. No
  other compiler tried gives `sq` and does better: SN 2.95.3 v1.36 saves with `sd`, SN 2.95.2 v2.73a ties v1.14 or is one
  function behind.
- **`-fno-strength-reduce`**: `realcore/std/cmn/ustrcore` goes from 5 to 10 of 10 matches, and no realcore, mem or
  shape unit loses any. In `snd` it only loses.
- **`-funsigned-char`**: retail's realcore, mem and shape asm has 141 `lbu` and no `lb`
  (their unnamed units have 3 `lb`); `snd` has 138 `lb`.
- **`-G8`**: realcore, mem and shape address globals of 8 bytes or less through `$gp` (0x3BB928-0x3BBB30). Five small `$gp`
  functions written as a test match with `-G4`, `-G8` and `-G16` and none with `-G0` or `-G2`; retail keeps those libraries'
  strings of 7 and 8 bytes in `.sdata` and those of 9 and more in `.rodata`, which leaves 8.
- **Short loops** (fewer than six instructions), padded with nops / not padded in retail: `snd` 1 / 52, `lib/spch` 0 / 12, the
  other EA libraries 72 / 5. The `as` of 991111-01 always pads, so for `snd` `tools/ee_as_hazards.py --no-loop-padding`
  hides from it that the branches go backward. That reproduces retail's instructions, but it isn't how retail's assembler
  worked. The setting belongs to the group in the table, never to a function. The assembler of the library units is
  the one in `ee-991111-01`, except for `lib/spch`.
- **`-fno-edge-lcm`**: no group uses it. In the game it loses 119 matches, and 990721 doesn't have it.
  `util/huffread` and `util/huffwrite` are EA code but match with the game's compiler and flags (9 of 12; 1 with SN's).

SN's compiler orders the arms of some `if`s differently, so a library function written for ee-gcc 2.9 may need its
conditions turned around. If a library function doesn't match as C++, try it as C.

Library files are C++ unless a function in them matches only as C, measured with the unit's own compiler and flags. Then
the file is `.c` and its yaml segment `c`, with the comment `# C: matches only as C (measured)`. So far that is two files:
`snd/cmn/satospkr.c` (`SNDI_precalcaztospkrvol`, 98.1% as C++ from the same body), `snd/cmn/smath64.c`, where `func_002DEFE8` (SSX 3's `iSNDmulu64`) matches as C and gets 58.4% as C++ from the same body
(`iSNDdivu64` matches as both), and `lib/path/pathfinder.c` (EA PathFinder), where `PATH_event` and `PATHI_servicetask`
match only as C (36 of 39 functions, against 34 as C++). Their loops assign one element of an array of structs to
another: C adds the offset to the base, C++ the base to the offset. A C file is compiled with the same flags minus the
C++ ones, and its header must be valid C (`include/smath64.h`, `include/pathi.h`, and `include/snd_internal.h` with what it includes). The other library partials were tried
as C too, and none matches.

`volatile` fields need nothing special: their loads stay out of delay slots, as in retail.

The game, `lib/spch` and `snd` are `-G0`: they address globals with `lui`/`%lo`. In a `-G8` unit a small global declared
with its size (`extern int x;`) goes through `$gp`. When retail uses `lui`/`%lo` for one, its variable is part of something
larger or isn't small data: declare the struct it belongs to, or an array of unknown size (`extern T* x[];`, used as `x[0]`).

**RTTI.** Retail's game code was built with RTTI on: it has a type-info function (`__tf<class>`) for every class with virtual
functions, and a type-info entry in every vtable. The compiler writes those functions itself, from the class
declarations, so never write one by hand. The decompiled code of the game's C++ units (`obj/current`, `-DSKIP_ASM`) is
therefore built with `-frtti` (`RTTI_CXXFLAGS` in `configure.py`), and a type-info function that doesn't match points at
a wrong class declaration: usually a missing or wrong base. The matching build and `obj/target` keep `-fno-rtti`, because
their type-info functions still come from asm, and the compiler would add a second copy of each. A unit that gets linked
from C++ instead of asm will need `-frtti` there too. EA's libraries have no type info and keep `-fno-rtti`.

## Before committing

- `./configure.py -c && ninja` must end in `out/SLUS_203.26: OK` (the matching build is byte-identical).
- `python3 tools/check_func.py --unit <unit>` for every unit you touched: no MATCH lost, no partial got worse.
- A MATCH only covers the instructions. With the per-function objects built, these compare what they refer to with
  retail, and `tools/verify_change.sh` runs them all: a wrong matching function fails, a partial is only listed.
  - `python3 tools/check_jumptables.py [unit]`: the `case` labels of switches that use a jump table.
  - `python3 tools/check_data.py [unit]`: floats, tables, structs and pointers in the data the C++ defines. It can't
    see data that is only declared `extern`, vtables, data no compiled function refers to, or extra elements at the
    end of an unnamed retail array.
  - `python3 tools/check_addresses.py [unit]`: the final address of every global, field and call, against the one in
    retail's instruction. Everything it lists for a matching function fails, also what it can't resolve (give such a
    symbol its address in `symbol_addrs.txt`), own data with other content and own variables laid out differently, unless
    `doc/evidence/addresses_known.tsv` has a row with the reason why it's right. Only add one for a reason you have
    checked. A row that no longer occurs fails too: take it out. Differences in partials are only listed.
- One commit per batch of functions, message naming the unit and the functions matched.

## Regenerating MATCHING.md and the progress graphic

`MATCHING.md` (per-function status) and `doc/progress.svg` (the README graphic) come from
`tools/matching_report.py`, which classifies every function with the same rules as `check_func.py --unit`
(`match_rules.compare` plus the string-literal check), so the two always agree:

```bash
. .venv/bin/activate
./configure.py -c --objects && ninja -j3     # per-function objects: obj/target, obj/current, objdiff.json
python3 tools/matching_report.py             # about 10 seconds; tools/progress.py prints the numbers only
./configure.py -c && ninja -j3               # restore the matching build
```

The last step matters: `--objects` overwrites `build.ninja` with a build that makes only the objects, so a plain
`ninja` afterwards would not link `out/SLUS_203.26`. Run the matching build again and check it ends with
`out/SLUS_203.26: OK`. `git config core.hooksPath tools/hooks` makes `tools/hooks/pre-commit` do all of this on
commits that touch `src/`, `include/` or `config/` (it skips `worktree-agent-*` branches, and lets the commit
through with a note when the build environment is missing).
- In a unit with several node classes, a function's owner is the `__tf` entry nearest before its slot in the RTTI chain
  of `vtables_ntsc.tsv` (the chains run into the following classes' vtables), or the vtable a constructor stores
  (`_vt$<Class>` is the address of the type-info entry). `object/railmannode` was misattributed this way.
- A node class with two state bases that share member names (`StateSize`, `StateMarker`) needs a `cXState* state = this;`
  local in `writeToReplayFrame`; qualified or direct member writes give a different register layout. A state that holds a
  `t4Vector` is 16-aligned, so it starts at 0x30 after `cControllerNode`.

## Notes on src/ui

What the comments in `src/ui` leave to this file. "First" and "last" are in the order of addresses in retail.

- **Order of the includes** (`ui/overlayman.cpp`, `ui/hudoverlay.cpp`): the type names at the end of retail's `.rodata` are in the
  reverse order of the classes' declarations, and the includes follow that.
- **Order of classes and inline functions** (the overlays' headers, `ui/hudoverlay.h`, `ui/replayoverlay.h`): GCC writes the
  out-of-line copies after the unit's static initialiser, the last one declared first. In `ui/overlayman` retail has them at
  0x1C0018 to 0x1C01E8. The classes have no interface pragma: with it the destructors and the members that end in a call come at
  the start of the unit.
- **Variables**: those with values follow the functions, because GCC names the static initialiser after the first global that a
  file defines, and retail's is named after a function. Those without values come out in the order of their first declarations.
  For `ui/overlayman` that is `ui/saveoverlay.h`, `ui/resultsoverlay.h`, `ui/hudoverlay.h`, `ui/popoverlays.h` (0x00338228 to
  0x0033CA40), which is why it defines `gHUDLayouts`.
- **`ui/overlaycolours.h` and `ui/overlaydefaults.h`**: 114 of the 137 entries of retail's table of static initialisers
  (0x0034869C) build the three colours from the same constants, and those of 0xA4 bytes build the record as well. Some files build
  the record first (0x0017C1D8), some the colours (0x00181908), some only the colours (0x00221428), some only the record
  (0x001843A8), so the two are separate headers. Include them only in files whose initialiser stores these constants. With
  `OverlayRed(...)` in place of `= tRGB(...)` the zeros go through a register, unlike retail.
- **Enums in place of int** (`tResultsAlign`, `tResultsColour`, `eMockupItemType`): retail moves the stores past those of int
  members around them (`onShow__21cHiScoreRecordOverlayi`, `onShow__20cViewHiScoresOverlayi`).
- **`formatText` and `usprintf`** return nothing: only then does `cHUDOverlay::drawText` match.
- **`drawOptionsPage`**: the column is a variable, as retail loads it again for two calls in one block where it shares 135.0f and
  0.55f. 95.7% with 305.0f in every call.
- **`drawSaveScreen`**: y, step and x are set again for the second part. Retail keeps both values of each in one register (f24, f26,
  f25). With a variable for each value: 99.5% (step), 99.6% (y), 96.8% (x).
- **`ui/replayoverlay`**: `numPlayers` and `findPadPlayer` written in place give 94.5% and 93.1% in the two `onShow`; the rider's
  variable in `setState` is needed too (98.1% without it).
- **`cTextBlock`**: `setLineFlags`, `setAlign`, `setCentred` and `setShadow` are in line in retail, which stores through the address
  of the object. `setCentred` stores `RightAligned` first (`renderMessage__18cStartScreenSingle` is 94.4% through `setLineFlags`).
- **`setColumnText`** with a number: retail has the strings once for every file that includes `ui/resultsoverlay.h`. In the build
  made of retail's asm they are in the data already, so the bodies are only there with `SKIP_ASM`.
