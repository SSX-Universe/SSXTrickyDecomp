# Bulletin (newest last; workers read it when told)

## 1. Compiler flag fixed: take commit 5c0023d now

`-fno-edge-lcm` was wrong for game code. Commit 5c0023d drops it for game units and keeps it for the EA libraries
(units from 0x2BAC78 on). It takes the project from 3,067 to 3,184 matching with no source change.

1. Commit your work, then in your worktree: `git cherry-pick 5c0023d` (it touches only configure.py and one doc).
2. `./configure.py -c --objects && ninja -j2`
3. `python3 tools/check_func.py --unit <unit>` on your decompiled units. Partials that now match: delete the "NN%"
   comment above the body and list them in your notes under `## Now matching`, so their rows can be removed.
4. A partial recorded as "strength reduction", "hoisted load/lui", "loop form" or "branch-likely" deserves a fresh
   look. Where the source was bent to imitate the flag, go back to the plain form.

Use only these flags from now on; stop checking both ways. When you run the gate, use base 5c0023d:
`tools/verify_change.sh 5c0023d`. That commit's MATCHING.md is older than the flag change, so its two known losses,
func_00155538__14cAIUnknown5820Pi and func_00274EC0__15cFE3DStateTitleP10cFE3DState, will show and are not yours.

## 2. Codex review fixes are being made in ~/tricky-land

A separate agent is fixing a few functions Codex wrote. Leave these alone until I say they are done:
- main/gamedata func_00165660; main/lessonman lines using `(index + D_00331EA8)`;
- _Unknown/tu_0017E0F8 `D_0032CA40`/`D_0032CA18` and the `table`/`options` locals; _Unknown/tu_00270328 func_002713B0;
- _Unknown/tu_00138210 cComputer::readFromReplayFrame; ASYNCFILE_release (main/loadmodules.h, tu_0023B520);
- the duplicate cFEStateMCOverlay (fe/fe3dstatemcoverlay.h, fe/fe3dstates_options.h);
- func_00159738 / LoadAnim; func_00155538 (tu_001551C0); func_00274EC0 (fe3dstates_title).

## 3. Small edits to headers you don't own

You may split an `UnknownXX[...]` filler into typed `UnknownXX` members in a header you don't own, without asking, when
the asm shows the loads and stores at those offsets. Offsets and class size must not change. Make it a standalone
commit, and check every unit that includes the header (directly or not) before and after: no function may get worse.
Anything else in a header you don't own (new bases, virtuals, renames, type changes, inline bodies) still goes under
`## Requests`. math/vector.h stays off limits.

## 4. Testing header edits

build.ninja has no header dependencies. `rm -rf obj/current` before `ninja` or `matching_report.py` when you test a
header edit, or old objects are reused and nothing seems to change. check_func.py and verify_change.sh always rebuild.

## 5. Placeholder classes whose code is all in your units

If a class sits in a header you don't own but every one of its functions is in your units, you may complete it without
asking: name members inside existing filler, add non-virtual declarations, or move the class body to your own unit's
header and include that from the old place. Class name, size and offsets must not change. Standalone commit; check every
unit that includes the old header. Taken in ai/ai.h: w03 has cAIUnknown5820, cAIUnknown46C0, CamAnimation, cBxCamera,
tRaceLoadList; w08 has cAIUnknown79CTimer, cAIUnknown4838. w01 owns the rest.

## 6. math/vector.h

`git cherry-pick aa61b00` (t4vect copies through a quadword union member). With 54c8505 (ui/uidef, w13 only) it takes
the project from 3,184 to 3,191, nothing lost. It helps t4Vector copies and t4Matrix arguments.
Cherry-picks need an identity: `git -c user.name=GlitcherOG -c user.email=54088472+GlitcherOG@users.noreply.github.com cherry-pick <hash>`.

## 7. EA library units from 0x2BEBE8 on (w14's tu_002BEBE8, w15, w16)

lib/spch is not one of them: it uses the normal compiler with -fno-edge-lcm, so check_func is right there.
The others were built with a different compiler, close to SN ee-gcc 2.95.3 build 1.14; the user approved using it. Until the
real build supports it, check with ~/tricky-workers/notes/alt.py. Also try `XF=-fno-strength-reduce` and w15's
shortloops() (~/tw/w15/.scratch/fixs.py, copy it) when a loop differs. Note the exact settings with each match.
Members SSX 3 declares volatile may be volatile only if an interrupt or another thread really touches them and the asm
shows the reload. EA's hand-written VU0 functions may use SSX 3's inline asm.

## 8. Renames outside your range

`python3 ~/tricky-workers/rename.py <wNN> <0xADDRESS> '<new symbol>' "<evidence>"` registers a mangled name and applies
it in your worktree; without a name it applies the one already registered. Only for functions with no C++ body yet,
and only after reading the callee's own asm for its arguments and return value. func_XXXXXXXX stays unless there is
real evidence for a name. Put renames in their own commit. Before renaming a function in your own range, look in
~/tricky-workers/renames.tsv and use the registered name.

## 9. Static initialisers (`_GLOBAL_$I$...`): about 40 easy matches

Found by w04. Cherry-pick c51ecec, then 9c201db (headers ui/overlaydefaults.h and ui/overlaycolours.h).
1. Find your units in ~/tricky-workers/notes/file_ends.md; read the initialiser's size and asm.
   - 0xA4 (36 functions): include both headers. If the asm loads the record's zeros with lwc1 from a colour
     (`lwc1 f5, 8(...)`), colours first; otherwise record first.
   - 0x38 (5): probably the record only. 0x7C (57): colours only; it has an mtc1 hazard nop, so expect about 95%.
   - Other sizes also build that file's own objects.
2. Put the includes inside `#ifdef SKIP_ASM`.
3. Rename the function to `_GLOBAL_$I$<symbol>` (single-quote it) and re-split. `nm obj/current/<unit>.o | grep GLOBAL`
   prints the name; it follows the first global symbol the unit defines, so do this last in a unit.
4. Your own static colours: `tRGB x = tRGB(r, g, b);`, not `tRGB x(r, g, b);`.

## 10. Declaring methods in headers you don't own

You may add a non-virtual member function declaration (static ones included) to a class in a header you don't own,
without asking, when the callee's own asm shows its arguments and return value and its symbol is named that way (or
registered with rename.py). No bodies, no virtuals, no size changes. Standalone commit; check every unit that includes
the header.

## 11. Why a helper isn't inlined

This GCC does not inline a function that ends in a tail call (-Winline: "function with sibling calls cannot be inlined
at this time"). If retail seems to have inlined a small helper but yours stays a call, check whether it returns void and
ends in a call. (Found by w04.)

## 12. What is on main

b666763 (2026-12-23) holds Codex's work with its review fixes and the flag change. The functions in item 2 are done and
free to work on again. Keep your current base until I ask you to rebase, which will be when I land your batch.

## 13. Coming soon: the mtc1 hazard nop is solved for game code

The toolchain agent has a build step that inserts the coprocessor hazard nops retail has (+80 matches, none lost). Until
I announce its commit: when the ONLY differences are a nop after mtc1/mfc1, a nop between c.xx.s and bc1x, or two extra
nops before div.s, keep the natural C++, note the function as "hazard nops only", and move on. Don't change source to
work around them. A div.s in a branch delay slot stays out of reach.

## 14. t4Vector operators

e89c638 (w14; needs aa61b00 first) gives math/vector.h SSX 3's inline +, -, +=, -= and *= for t4Vector, plus the real
function operator*(float, const t4Vector&) at 0x102F50. Cherry-pick both if your asm has VU0 vector code. Don't edit
math/vector.h yourself: send w14 (a552e8b50698b3b78) the function and its instruction sequence. The operand order of
operator* isn't known: if a caller of yours settles it, tell w14. w08: this covers your func_001FA108, func_001FA480
and func_001FAAD0.

## 15. The hazard-nop step can be used now

`git cherry-pick 6198cbee4`, then `./configure.py -c --objects && rm -rf obj/current && ninja`. It adds 82 matches on
main and loses none. It will also be on main with my next push.

## 16. Small settled points

- Stack slots: this GCC lets a local reuse the slot of a temporary that is finished with, so a value built in what looks
  like a temporary's slot may be a named local (w04).
- D_00337FE8 is a colour followed by a depth at 0x10: use w04's cUnknown337FE8 (src/render/unknown337fe8.h).
- `new` and `new[]` call __builtin_new and __builtin_vec_new: a70fc2d (w14).
- math/vector.h and math/matrix.h have one editor, w14, who is adding the t4Matrix operators now.
- A local pointer to a global or its member is fine when it is used at least twice. Used once, it is steering.

## 17. t4Matrix operators

fe5ca58 (w14) adds a * b, a *= b, m.translate(v), m * v and a copy constructor to math/matrix.h. Watch the order:
a *= b computes b * a. m * v loads the matrix before the vector, as retail does everywhere (SSX 3 differs).

## 18. Renamed library functions

w15 has renamed many library functions, so calls to the old names no longer resolve. The usual ones:
REAL__CORE__STREAM_create, destroy, queuefile, get, release are STREAM_* now, REAL__CORE__STREAM_cancel is
STREAM_cancelrequest, REAL__CORE__STREAM_state is STREAM_isendofstream (stream.h); func_002C2528 is SHAPE_locatez,
func_002C26D8 is SHAPE_type and func_002C8A70 is FILE_loadpack (filesys_internal.h). Keep the names your base has: I'll
convert them when I land your batch. A checker for unresolved calls, tools/check_callees.py, comes with the next push.

## 19. Wrong store order or a missing reload

It often means a member has the wrong type: try bool, enum, a pointer or a bit-field instead of int before you reorder
statements. That alone gave w07 eight matches.

## 20. Needing another worker's header

Cherry-pick the owner's whole commits, in their order, instead of copying lines: identical commits drop out when I land
both branches. `python3 ~/tricky-workers/symmerge.py config/us/symbol_addrs.txt` resolves conflicts in that file.

## 21. Never use `git stash`

The stash list is shared by all the worktrees, so `git stash pop` or `stash@{0}` can hit another worker's changes. To set
work aside, commit it on your branch as "WIP", or save `git diff > .scratch/<name>.patch`. If you have already stashed,
restore by hash (`git stash apply <hash>`), and don't pop, drop or clear.

## 22. Front end constructors

Retail inlines cFE3DWidget's constructor everywhere (about 170 uses in 11 files): 4a5ba09 (w14), in fe/fe3dstate.h. It
needs w13's 8bfdbe5 and w12's header split (2f0d8dd, 9ce363f, b91d2b2, 702f5cc) first. If you build front end widgets,
take these before you write the function.

rename.py no longer refuses constructors: it compares whole names now.

## 23. Main is a51593d now

It has the hazard-nop step, the first w08, w14 and w15 batches, and tools/check_callees.py, which lists calls to names
that exist nowhere: run it on your units before you report. tricky-base points to it. Keep your base until I ask you to
rebase. The fixed-$f4 float-to-int helper (cvt.w.s $f4, then mfc1) is allowed for now: see item 27.

## 24. Static initialiser headers go inside SKIP_ASM

Including ui/overlaydefaults.h or ui/overlaycolours.h (item 9) outside `#ifdef SKIP_ASM` breaks the full link, and
check_func.py doesn't show it. Run the gate after your first use (w04).

## 25. EE instructions the compiler never generates

`sync`, and `cache` if needed, go through macros in include/eeasm.h, as in SSX 3 (w15 is adding it). One instruction per
macro; everything around it is C++.

## 26. Names of your own helpers (manager's review)

An inline or static helper you invent needs `// Descriptive name: ...` and plain camelCase. Never give it an EA-style
prefix (iSPCH_, SNDI_, FILE_, STREAM_): that reads as a real EA symbol. A helper used by only one function needs a reason
in the code, such as SSX 3 having it. If it exists only to change the generated code, it is steering: write it in place.

## 27. The $f4 float-to-int helper is allowed for now (user, 2026-12-23)

It is EA::Math::floatToInt(float) in math/eamath.h: `git cherry-pick a0fa975` (w01), whole, doc changes included. Use it at every site, and only at sites, where retail has `cvt.w.s $f4`
followed at once by `mfc1`; everywhere else write the plain cast, even in the same function. Never put the asm in a .cpp
and make no variants. It is a REVISIT exception for the final clean-up, so list each function that uses it in your notes.
Sites per function: ~/tricky-workers/notes/ftoi.md.

## 28. VU0 microprogram helpers

3a8f06d (w07) adds math/vu0micro.h: vu0Micro320 (the box clip, 0x570 in SSX 3), vu0ProjectToClip, vu0ProjectToScreen and
vu0CalcSortZ. w07 (ad579f9a55ed79b9b) is its only editor: send it any other vcallmsr or fixed VU0 sequence you find.

## 29. Correcting the rename registry

You may correct a row you registered yourself: edit ~/tricky-workers/renames.tsv under fcntl.flock, as rename.py does, and
say in the evidence what it was. For someone else's row, ask me.

## 30. More maths operators, and the widget parent

All from w14, src/math only. After e89c638 and fe5ca58 take, in this order:
- 59d6424: t4Vector * float, / and /=, t4Vector(const t3Vector&, float).
- 77566c5: t4Matrix copied by quadwords (settled: one form fits every function), float& operator[](int).
- 1cc10a7: dot product (vector * vector), length (~v), x() y() z() w() with their PSP names.
Go back to your VU0 partials and skipped functions with these. Send w14 any sequence that still has no operator.

Front end: 85eac15 makes cFE3DWidget's 0xF0 the parent, cFE3DWidget*, so constructors that take a parent get a new
mangled name (..P11cFE3DWidget.. instead of ..i..).

## 31. Scripts go in your own worktree

The session scratchpad is shared by all of us, and two workers have overwritten each other's scripts there. Keep scripts,
patches and commit messages in ~/tw/wNN/.scratch. If a file must be in the scratchpad, start its name with wNN_. Begin
each script with `cd ~/tw/wNN || exit 1`, and check `git log -1 --stat` after you commit from a message file.

## 32. Three corrected names

- Our ee-gcc writes repeated argument types as T codes (T2T2), never N22. Take mangled names from a compiled object.
- 0x001CE140 is func_001CE140__FP14tLightMatricesPC8t4VectorT1T1T1T1T1T1, and 0x0025A160 is
  func_0025A160__FP17cObjUnknown346488PC6t4vectP20tBoarderRenderVectorT2T2. If you applied the N forms, change them.
- 0x001147F8 is a method, func_001147F8__7cPostAI. It lands with the next push; don't change it on your own branch
  unless you need it for a match (w05 does).

## 33. After changing a header, rebuild from clean before you compare

build.ninja has no header dependencies: after a header edit, ninja leaves the old objects in place, and a before/after
comparison reports "no change" whatever you did. Use tools/check_func.py, or `rm -rf obj/current` first. If you called a
shared header change harmless from an incremental build, check it again and tell me if the answer changes.

math/vu0micro.h (item 28): take 3a8f06d, bb0b597 and 35584ed together. The matrix is passed by address, as in SSX 3, so
the compiler doesn't know the asm reads it: if your caller builds the matrix in a local, check in the asm that its stores
come before the helper's code.

## 34. div.s in a delay slot: stop there

Retail puts div.s in the delay slot of a jump or branch in 68 places in the game's code. Our compiler hasn't done it in
any test: it writes two nops before each div.s. The cause is being investigated. If that is the only difference left in a function,
write the natural code, give it a partial row with the reason "div.s in delay slot", and move on. Don't reorder the
source to get closer.

## 35. Check every switch against retail's jump table

objdiff doesn't compare jump tables, so a function can show 100% with the wrong case labels. A review has found one with
dozens of wrong labels. For each switch that compiles to a table (jtbl_*), compare the case values with retail's
entries one by one, including the default and the lowest value. Go back over the ones you've already written before your
next report. The tool is ready: `git cherry-pick 914a4c9`, build obj/current, then
`python3 tools/check_jumptables.py [unit [symbol]]`. Run it before every report; exit status 1 means a matching function has a
wrong table. check_func.py still prints MATCH for those.

## 36. The roster accessor in main/gamedata.h

1bfd3fd (w10) adds an inline getRoster() to the class of D_0032B390. Retail reaches the roster in two ways: the object's
address and then +0x27DC (37 functions, 14 units), or one folded address (17 functions). Only one function does both. Use
getRoster() where retail has the two steps, and D_0032B390.Roster where it has the folded address. Take only the
gamedata.h lines. Don't add accessors for other members without counts like these: ask me first.

## 37. Set 3 is on main: 1cd9b73, 3,739 matching

Landed: w12 to 951247d, w11 to 9bb7ee5, w10 to 35caed0, w07 to 09fcc68, w05 to 87a6c5d. tricky-base is 1cd9b73. Those five
workers rebase at their next tidy point: `git rebase --onto tricky-base <your landed tip>`, resolving towards main for
anything the review changed, then build from clean. Everyone else stays put until I ask.
tools/verify_change.sh now also fails on calls to unknown functions.
Names that changed: func_0014EEE8 and func_0014F5F0 are cUnknown337FE8 methods, tFE3DFont derives from cFont,
func_001147F8 is a cPostAI method. main's symbol_addrs.txt is right for all others.

## 38. Rider and board records: inline accessors

`D[i].field` at a nonzero offset compiles base first; retail has index first at nearly every use of D_00331EA8 and
D_00332148, which our compiler only gives through a pointer, a reference or an inline. So main/gamedata.h gets two
inline accessors, riderRecord() and riderBoard() (w12, 3505fb1, on top of 1cd9b73; descriptive names). Use them wherever retail has index first at a nonzero offset, and
plain indexing where it has base first. Index first at offset 0 says nothing: plain indexing gives it too.

## 39. More maths (w14)

After 1cc10a7 take, in order: c0e6b17, 1b2462c, 8c54472, abf14fd, c29a25c (all vector.h/matrix.h; c29a25c also touches fe3danim.cpp).
Skip 3c0280e and c2e7d52: together they only change a comment. 0x137140 is t3vect::operator* (e06cba7, from the PSP map).
Front end: progress bar accessors are inline (b44108f), and text line constructors take a widget parent (c23a580).

## 40. Every inline helper needs a source or a mark (manager's review of set 3)

Before you report, list the inline helpers you've added (methods included). For each, the comment must name its source (SSX 3
file, PSP map) or say `// Descriptive name: ...`. A helper used once is written in place, unless it mirrors an SSX 3 helper or
the same shape is inlined elsewhere in retail; then say where. The helpers already on main are being corrected on the landing
branch, so don't edit those.

## 41. func_002CED00 returns an int

Its asm ends by setting $2 (w14). Declared void, the registers after each call come out wrong. If you declare or call it, use
the int form (include/realthread.h has it after set 4; drop local declarations) and look again at partials that call it.

## 42. EA::Math::fAbs, and one type for D_00346488

- SSX 3's inline fAbs is in math/eamath.h with w11's f189301: pick that commit, don't add your own. Use it only where `__builtin_fabsf` doesn't give
  retail's code (abs.s placed differently), and list the sites in your notes.
- D_00346488 is an object of at least 0xAD4 bytes that starts with a cCourseResolve of 0x14 bytes (w11). w02 keeps the containing class
  and puts the resolver at 0x00; it is not a cAIUnknownRefMan. Don't declare it yourself.

## 43. volatile: EA's own debug info decides first

`python3 -B ~/ssx3/scripts/psp_class.py <Struct>` prints a struct from the PSP debug info, and it records volatile. Always use
-B: ~/ssx3 is read only. If EA's struct has a member volatile there and Tricky has the same struct and member, declare it
volatile and cite "PSP debug info" in the comment. That is what the original source said, so it needs no other reason, and it
replaces the rule about another thread for that member. SSX 3's own note "only a matching device" is wrong for
SYNC_TRANSFER_OP. Members the debug info shows as plain, or doesn't have, still follow the old rule (hardware, or an
interrupt or thread that really changes them, and a reload in the asm).
Look there for the names of EA library structs and their members too.

## 44. main is 9059f13 (16:45): library units use EA's library compiler

- realcore, mem, shape and snd are now built with SN ee-gcc 2.95.3 v1.14 in the per-function build, lib and spch with
  -fno-edge-lcm. After rebasing, run tools/worker_setup.sh once: it links the compiler. It runs through Wine with a prefix per
  worktree, which it makes itself. Game code is built as before.
- Partials that matched only with that compiler count now. Their "register saves (compiler)" notes can go.
- The gate also runs check_jumptables.py and fails on a wrong table in a matching function.
- If ninja stops with "subcommand failed", save the FAILED lines, send them to me, and run ninja once more.
- When to rebase: if a batch of yours is waiting to land (w01, w03, w04, w09, w10, w13, w14, w15), DON'T rebase. I'll send you the
  landed tip, and then it's `git rebase --onto tricky-base <last commit of the landed batch>`. Everyone else can rebase onto
  tricky-base at a tidy point.

## 45. "memset name only", and the list-operation units

- main names 0x002FB468 `memset`. If your base still has `libc__unoptimized_memset`, partials whose only difference is that
  name match after a rebase: w09 changes it on its branch now.
- _Unknown/tu_00269388, tu_0026FAA0, tu_00270038, tu_002766B8, tu_0028EB40 and tu_0029E200 are w09's from now on. If you have
  uncommitted work in one, commit it and send w09 the hash.

## 46. The text functions take the text last

func_0019D568 is variadic, with the format text as its last fixed argument: (font, scale, x, y, text, ...). func_0019D770 has
the same order. w06 is committing the new signatures, symbols and all callers, plus an inline setColour(a, r, g, b) in
cUnknown337FE8 for places where retail stores a 0.0f channel from a float register. Don't change these yourself; pick w06's
commits when they're announced. A spill of a2-t3 at the start of a function means `...`, and `e` at the end of its symbol.

## 47. EA's hand-written assembly is written as C with inline asm (replaces earlier advice)

As in SSX 3, by the user's rule: a whole function that EA wrote in assembly becomes C with inline `__asm__` blocks, ported from
SSX 3 where it has the function. If it returns from inside its asm, so that no C form can match, use a top-level `__asm__`
definition with a comment saying why. List it in doc/evidence/handwritten_asm.tsv with the signs that show it (trapping add/addi,
registers outside the ABI, quadword registers live across a loop), and say there which part is hand-written: the asm covers only
that part, and the rest is C. Only Sony, libgcc and libc code stays INCLUDE_ASM. Ordinary
compiled functions still get no inline asm.

## 48. Functions that need a goto

Still no goto (a user rule). If only a goto matches, commit the best structured form as a partial, save the matching version in
notes/goto/ and add a row to the README there. The user decides about them at the end.

## 49. cFE3DWEntry owns eleven functions named as cFE3DWTextEntry's

Retail's vtable of cFE3DWEntry holds them (slots 1, 3, 4, 9, 28, 29, 31-35), so they are its own and cFE3DWTextEntry inherits them.
w14 is renaming them in one commit with fe/fe3dwentry.h. A base class's vtable is the evidence for which class owns a function:
check it before naming a method after the derived class.

## 50. Type-info functions: leave them

387 not-started functions are type info that the compiler writes itself (__tf*, and functions that call __rtti_user, __rtti_si,
__rtti_class or __rtti_init). Retail was built with RTTI on, and w10 is testing that for our build. Don't write them by hand and
don't count them as work left in your range. What helps: declare each class with its right base classes, and its virtual
functions in retail's order.

## 51. Float constants are often products

Constants with long decimals are usually products: retail's 0x3F322D0F is `0.8f * 0.87f`, not 0.696f, and 10.56 is
`480.0f * 0.022f`. Screen positions are 640 or 480 times a fraction. In partials, compare every constant's bytes with retail: one
that is a unit off is easy to miss among other differences. A few constants are loaded from data (lwc1 from a D_ symbol), which
objdiff doesn't compare: check those by hand until the checker is ready. w06 found the pattern in ui/overlayman.

## 52. Setting up the SN compiler

tools/worker_setup.sh without an argument looks in the wrong checkout: run `tools/worker_setup.sh ~/SSXTrickyDecomp`, or link
tools/cc/eegcc-2.95.3-V1.14 from there yourself. "wine client error ... Connection reset by peer" is a Wine hiccup: run ninja again.

## 53. Two results

- objdiff does compare float immediates: all 3,832 matching functions on main were compared word by word with retail, without one
  difference. Only values loaded from data are still unchecked.
- In partials, look at stores in the delay slot of a branch: they run on both paths. The review of w07's batch found a member
  that ours stored on one path only.

## 54. main is 1507af2 (17:00): 4,148 matching. Everyone rebases their own work now (replaces the rebase advice in item 44)

Set 4 (w01, w03, w04, w09, w15's second batch) and four file splits are in. From now on each of you rebases your own waiting
work and gates it, as w02 did; I land the rebased ranges.
- Commit or stash first and tag the old tip (`git tag wNN-pre`), then `git rebase --onto tricky-base <old base> <your branch>`.
  The old base is the last commit that's already on main: w01 050d023, w03 ab98244, w04 eb29e8e, w09 5bfebf1, w15 dda45a4. For the
  others a plain `git rebase tricky-base` does it. Drop picks of commits that are on main.
- Main's version wins where a review changed something. Include the fixes from your review.
- Then `tools/worker_setup.sh ~/SSXTrickyDecomp`, `rm -rf obj/current`, gate against tricky-base, and send me the range.
- Splits: tu_0016BCB0 is cut at 0x16D990, tu_001C7E90 at 0x1C8DB8, tu_0023D160 into three parts, and tu_0019C910 is now render/font.
- w13 needs w14's maths: w14 goes first. The gates are heavy, so only one at a time per worktree, at -j2.

## 55. RTTI: the per-function build gets -frtti (w10, coming as its own push)

Measured at 9059f13: 134 type-info functions match, nothing is lost and no ordinary function changes. Don't write type info by hand.
It only comes out right when a class declares its real base classes, so a wrong or missing base shows up there: w10 found that several
state classes (cAIState, cBoarderState, cBxTypeObjNodeState and others) lack their base cReplayRecordHeader.

## 56. Values in data have a checker (coming as its own push)

tools/check_data.py compares floats, arrays and tables that your unit defines with retail's bytes. It found nothing wrong at 9059f13.
It can't check a constant you only declare as `extern`.

## 57. One-use helpers: the Tricky manager's test (replaces item 26's rule on this)

Write a one-use inline helper in place first. If the function still matches, leave it in place. If that costs a full match, keep the
helper: retail's code has the shape of an inlined call. Then mark it `// Descriptive name: ...` and give the evidence, for example
"inlined in retail: written in place, the function drops to 86%". A helper that only raises a partial's percentage isn't evidence:
write it in place. The other bans stay (no asm, no steering locals).

## 58. main is 130216e9: check_data.py is in the gate (17:15)

Only tools and docs changed since 1507af2, so nobody needs to rebase for it alone. A gate or rebase already running on 1507af2 is
fine. From your next rebase on, tools/verify_change.sh also fails on a wrong float, table or pointer in your own data. To run it now:
`git checkout tricky-base -- tools/check_data.py tools/check_strings.py tools/check_jumptables.py`, then
`python3 tools/check_data.py <unit>`, and restore the three files afterwards (`git checkout HEAD -- tools`).
The PC is very busy: one gate per worktree, and only when a range is ready.

## 59. main is 927d4855: 4,284 matching (62.1%). w02's batch and the restored helpers are in (17:20)

D_00346488's class (with func_0025AFF8), object/railmannode.h, the t4Vector operators, math/matrix.h and EA::Math::fAbs are on main now.
tInstanceRecord has w02's layout, with the sound code's record at 0xF4. If your range is already gated on 1507af2 or 130216e9 and sent,
don't rebase: the integrator stacks it. w02 rebases with `git rebase --onto tricky-base c16d630`.

## 60. Check the vtable of every class you write virtual functions for

A review found two virtual functions swapped: each body matched its own symbol, but they were declared in each other's slots, and none
of our checks sees that. Compare your class's order of virtuals with retail's vtable (asm/data, 8 bytes per slot, the function's
address in the second word). w10 is writing a tool for it, tools/check_vtables.py.

## 61. "Main's version wins" isn't blind

When a conflict is between a filler on main (`char Unknown[8]`) and a typed member of yours, keep the type: main only wins on names,
and where a review changed something. After a rebase, compare the partials' percentages with those before: w06 found two wrong member types
that way, because two partials had dropped by about one percent.

## 62. func_002C5160(id) becomes appText(id)

The one-argument inline that fetches a text by its number is going to be called appText(id) (Tricky manager: an address name belongs only
to the function at that address). It's renamed at the end of the push after next. Until you rebase onto that, keep the old name; after it,
use the new one. The real func_002C5160(table, id) keeps its name.

## 63. main is 89d2fb52: Wine fix, w07, w16 (4,284 -> 4,531 matching)

- w07 (up to 48e9f4a2) and w16 (up to 7ec8209d) are on main. Both: rebase only your later commits,
  `git rebase --onto tricky-base <your landed tip>`.
- SN compiles now go through tools/run_wine.py, which prints Wine's errors and retries once after a dropped connection. If an SN file
  still fails to compile, send me the text it prints.
- Next push: w09, w06, w15, w11. Those four: don't rebase before I say so. w04 and w03: finish the rebase you're on; if it was on
  927d4855, move on to tricky-base only when your current gate is done.

## 64. Give verify_change.sh a commit hash, not "tricky-base"

tricky-base moves with every push. If that happens during your gate, it reports false LOST-MATCH lines (w12). Use the hash you rebased onto.

## 65. Two more argument orders are about to change

func_001FC178 is (record, x, y, width, height, flags), func_001FC728 is (record, x, y, width, height, flags, tileWidth, tileHeight), and
cFont::text, centertext and righttext take the scale last (x, y, str, scale). w05 and w11 change them for everybody once w06 and w14 are
on main. Until then keep main's order in what you commit. If a caller of yours is stuck, try the new order locally: it may be the cause.

## 66. Changing a virtual's arguments: change every override too

If you change the signature of a virtual in a base class, each class that overrides it needs the same change, also in other people's files.
Otherwise the override silently becomes a new function, the vtable gets the base's, and every body still matches (w12, cFE3DStateDVDContent).
Search for the function's name in all headers before you commit, and tell the owners.

## 67. Wrong vtables on main: fix yours in your next batch

w10's new tool finds 59 of 302 vtables wrong on main, with every body matching. The list, slot by slot and by owner, is in
notes/vtables_main.txt. Go through your part and check each slot against retail's table yourself (w10 is still proving the tool). Usual causes:
an override that isn't declared, arguments that differ from the base's, a virtual too many or too few. One cause can fix many tables: w02's
cControllerNode slot 11 (0x0013B7A8, returns 0x28) explains 23 of them, and cFE3DWEntry's overrides several in w11's and w14's units.
Some are already fixed in batches that are waiting to land (w12's 70fa03b0, w14's b0dcae18), so look there first.
If a slot is wrong because the base class lacks a virtual, fix the base; do not add a stub to the derived class. Declare the override even if its body is still INCLUDE_ASM. Commit header changes on their own and compare the callers.
The tool goes into the gate with a list of today's wrong slots; anything new will fail.

## 68. main is b6e309e9: w09, w06, w15, w11 (4,531 -> 4,761 matching)

(bd4379e3 on top only restores rows in problematic_functions.md; b6e309e9 is still fine as a base.)

Landed up to: w09 43791ea0; w06 0ee65e87 plus 21c5d7de; w15 224f9904; w11 71401ff5. Rebase only what comes after:
`git rebase --onto b6e309e9 <your landed tip>`. func_002C5160(id) is appText(id) now (item 62).
Next push: w04, w14, w13, w12, w01, w03. Those: don't rebase.

## 69. vtables_main.txt counts slots from 1, and it's too short

Subtract 1 from its slot numbers to get unknownSlotN (its "slot 11" is unknownSlot10). The addresses are right, so go by those. The first
version of the tool also missed overrides whose code equals the base's (empty functions above all), so more tables are wrong than it says.
A new list, counted from 0, replaces it soon. Check your whole class against retail's table, not just the listed slots.

## 70. Vector partials: store through the accessors

w14 completed several vector functions by storing through t4Vector's x(), y(), z() and w() accessors instead of the members. If a function's
last difference is the order of float loads and stores, try that form. ~/tw/w14/.scratch/acc.py tests the variants.

## 71. New list of wrong vtables, counted from 0

notes/vtables_main.txt is replaced: 62 of 297 tables differ on main bd4379e3, slots counted from 0 like unknownSlotN. The tool is
tools/check_vtables.py on branch tricky-checks (b7696c46); it joins the gate with one of the next pushes. A slot you fix has to leave
its list: `python3 tools/check_vtables.py --write`.

## 72. Game code moves to 991111b (user, 2026-12-23)

The switch lands as a push of its own after the next two. Until you are told, keep building with the present compiler: nobody changes
configure.py. It schedules differently (div.s in delay slots, some store orders), so don't spend long on partials at 97% or more whose
only difference is instruction order; they are tried again after the switch.

## 73. main is 5fa07ac5: w04, w14, w13 (4,761 -> 4,950 matching)

Landed up to: w04 8f325572; w14 b0dcae18; w13 5fcfb66d. Rebase only what comes after: `git rebase --onto 5fa07ac5 <your landed tip>`.
Next push, being stacked: w10's checkers, w12 70fa03b0, w01 8e6d7c47, w03 45b7bb54, w16 f6e64c96, w02 30e23e45, w08, w06 3b26448e, w05 afdbcaaf.
Those: don't rebase these ranges.

## 74. Worker ids, to message each other directly

w01 a575b9f6144c834a2, w02 ae4fb873a978e876b, w03 a5b5b2df02a917f7a, w04 a25a0c1573b30defc, w05 a549a64561b1d1328, w06 a04814506173a7322,
w07 ad579f9a55ed79b9b, w08 a05a6e2ae4cc38ceb, w09 a48fef8b105ca1f11, w10 abbc5d6e2c074167c, w11 a4de801fb59b4bebb, w12 abef11ae0d0fdb169,
w13 a1d00f00304fba9e7, w14 a552e8b50698b3b78, w15 a38a6d50e80fe3a35, w16 a4a2ce328d3a56e1e.
Units that changed hands: ai/boarderrender (without func_00132648), tu_00115100, visualfx/snowfall -> w14; object/scriptnode, tu_00138210 -> w09;
ai/ai func_00111820 and func_00110BF8, tu_00108378 -> w12; util/huffread, util/huffwrite -> w16.

## 75. A match can still use the wrong global

A review found a function counted as matching that stores 4 bytes away from retail's address (SNDSYS_vectortoreal): objdiff doesn't compare
the address behind a data symbol that isn't split out. A check for this is being written. Until it's in the gate: for every global or
struct member of a global you use, compare the address in retail's asm (D_xxxxxxxx plus the offset) with yours.

## 76. cFont's text functions take the scale last

From w11's 66cf5e46 on: text, centertext and righttext take (x, y, string, scale), and func_0019E460 takes the text after the position.
New code should be written that way, on that commit; old calls no longer compile, so none can slip through.

## 77. A load moved above a store: the member may be an enum

From w03: enum members don't alias with ints in our compiler. Where retail loads an int before a store to another "int" member that comes
first in your source, one of the two is probably an enum (or a float, or a pointer), and no local is needed. In the roster entry this holds
for 0x48-0x58 and 0x80. Look through your partials whose last difference is such an order.

## 78. The match rules get stricter

match_rules.py accepted any symbol where retail has a D_ symbol. With the next push, a symbol that resolves to another address fails.
If one of your functions stops matching, it uses the wrong global or member: compare the addresses.

## 79. floatToInt: first try reused variables

From w14 (visualfx/snowfall, func_0017DF00): `cvt.w.s $f4` + `mfc1` also comes out of a plain cast, when the floats before it are reused
variables (one `cell` and one `whole` for x, y and z, with fTrunc and an if) instead of a new variable or an inline call each time. So try
that before EA::Math::floatToInt, and go back to your sites that use the helper: where a plain cast matches, take the helper out.

## 80. A constant kept in a saved register: read the member through an inline getter

From w14: where retail keeps a constant such as 1 in a saved register across two tests of the same member and ours loads it again, the
member was read through an inline getter that returns int. Example: cBoarder's 0x41C (func_00122E48__8cBoarder is just
`return Unknown41C;`, and retail also has it inlined). Use a getter only where retail has one as a function too, or with item 57's evidence.

## 81. main is 101ec03f (4,950 -> 5,104 matching)

Landed up to: w10's checkers 282e8000; tool fixes 362fb584; w12 70fa03b0; w01 8e6d7c47; w03 45b7bb54; w16 3ac2649a; w13 6d26a158.
If your open work comes after one of those: `git rebase --onto 101ec03f <your landed tip>`.
New in the gate: vtables are checked slot by slot (tools/check_vtables.py, known ones in doc/evidence/vtables_known.tsv; the list may only
shrink), and a symbol with another address than retail's no longer counts as a match.
Being stacked next, don't rebase these: w02 bd25be59, w04 11342901, w06 893265a5, w07 3ae34e86, w14 ace5ab89 + 11187d3e, w15 c3333e8d,
w05 b69a3588, w13 0e6c2da9, w08 e1ebb66e, w09 3a4f13f0, w03 b29feb16.

## 82. fabsf in a partial: try EA::Math::fAbs

From w14: replacing `__builtin_fabsf(` or `fabsf(` with `EA::Math::fAbs(` (math/eamath.h) gave six matches in one sweep, because its abs.s is
inline asm that GCC orders differently. Still open on main: input/input func_00179940 (95.2% -> match), _Unknown/tu_00157DA0 func_00159E38
(71.1% -> match) and func_00159D88 (90.2 -> 97.0%), render/ps2graphicsman SetViewportPerspective (92.7 -> 99.7%) and
SetViewportOrthographic (89.6 -> 97.2%), a partial in tu_001055F0 and TriggerWorldAudio in worldtrigger. It got worse in tu_00157DA0
func_0015A330 and tu_0015F060 func_00161118, so test each function. The rule stays: fAbs only where the builtin doesn't give retail's code.
After the switch to 991111b every use is tested once more with the builtin.

## 83. New work: the unsorted code below 0x2C6000

~/tricky-workers/notes/split-pass.md divides 1,056 real functions (103,504 instructions) into 16 ranges. Planned owners: 1 w12, 2 w09, 3 w01,
4 w14, 5 w02, 6 w03, 7 w04, 8 w05, 9 w08, 10 w10, 11 w07, 12 w11, 13 w15, 14 w16, 15 w06, 16 w13. Finish your open batch first, then start;
no need to wait for the split on main. Take the files from ddf2970d (branch tricky-split-gaps, parent 5fa07ac5):
`git checkout ddf2970d -- <the new .cpp files of your range>` plus its yaml lines, in a commit of its own marked "from the split pass, drop at
the rebase". Same names, same borders. Pieces that join a unit someone else has open: ask that worker first.

## 84. check_addresses.py: wrong addresses fail the gate soon; hints for partials

The gate will compare every relocated address in matching functions with retail (branch tricky-addresses, e380ca88). check_func.py doesn't run
it: use `python3 tools/check_addresses.py <unit>` once it's on main. Hints for partials whose addresses differ (rows may be paired wrongly):
- util/bxps2memcard Init: 0x345F50 and 0x345F54 look like two stores in the wrong order (+0x48, +0x50).
- bx/appman RunModule +0x80: we call 0x17A658, retail 0x17C998.
- ui/overlayman: func_001AA630 +0x3D4 calls 0x1C0068, retail 0x14EED0; func_001C0058 +0x4B8 0x32CA50, retail 0x16C0; func_001C0050 +0x294
  0x331EAC, retail 0x331EA8.
- _Unknown/tu_0017E0F8 func_00180A10 +0x74 and _Unknown/tu_00203E98 func_002042E8 +0x38: our %hi of 0x337C58 against lui 0x34 and 0x3A.
- snd/cmn/sst SNDSTRMI_create +0x60: 0x350768, retail 0.

## 85. cAIUnknown730 is EA's cGame: renamed by script after the next two pushes

Retail's type info for the vtable at 0x00386980 names it. Don't rename it yourself: w10 has a script for it, and its commit lands after the
two large pushes. Keep writing cAIUnknown730 until then. When you rebase past that commit, run the script (notes/rename_cgame.sh) on your
own range first; that removes the conflicts.

## 86. A temporary vector copied x, y, z one at a time: read it through an inline reference function

From w02 (three cRigidBody functions, 78.9-94.5% -> match, single-unit checks): where retail copies the members of a temporary t4Vector one by
one through a kept stack address (`addiu aN, sp, X`, then 4(aN) and 8(aN)) and ours loads all three first, replace the cast in place by
`inline const t3Vector& asVector3(const t4Vector& v) { return reinterpret_cast<const t3Vector&>(v); }`. It doesn't help everywhere (the
roller's pose and update didn't change). It's in object/railmannode.h for now and moves to math/vector.h.

## 87. Correction to item 77: the enums in the roster entry (from w03)

In the roster entry (tAIUnknownEntry), 0x40, 0x48-0x5C and 0x80 are one enum; 0x38 and 0x3C are a second one (tRiderId, also the rider
record's 0x00). 0x6C and 0x7C are ints. The types rest on instruction order under the present compiler: test them again after the switch
to 991111b.

## 88. Calls to 0x102F50 are `scale * v`: a new vector.h fixes partials that make them

From w08: operator*(float, const t4Vector&) is an inline that returns `v * scale` and is defined before operator*(const t4Vector&, float), so
GCC keeps a real call to it; retail has 34 copies. With that, and without the memory clobber in operator*(v, float), a whole unit of
23 functions matched. If a partial of yours calls 0x102F50 (now __ml__FRC8t4Vectorf), try it with
~/tricky-workers/notes/w08_vector_scale.patch in your tree. Don't commit the patch: w08's commit brings it to main.

## 89. main is 94cdb561 (5,104 -> 5,223 matching)

Landed up to: w02 bd25be59; w04 11342901; w06 893265a5; w07 86ea0f06; w14 11187d3e; w15 c3333e8d and 5dd9706a (bxps2tex); address checker
e380ca88 and w10's fd65bc87. If your open work comes after one of those: `git rebase --onto 94cdb561 <your landed tip>`, but don't rebase what is
already queued for the second push (notes/landing-4.md); that is being stacked now on land/batch-7.
New in the gate: tools/check_addresses.py (a wrong address in a matching function fails). The known list of vtable slots went from 197 to 32.
The lesson and race state handlers are in src/ai/aistatehandler.h now, not in ai/ai.h.

## 90. Try a unit with the new compiler: ~/tricky-workers/try_991111b.sh

In the root of your worktree: `~/tricky-workers/try_991111b.sh <unit> [function ...]` compiles your own source with today's compiler and with
991111b and shows both results per function (about 4 seconds for ai/boarder). Name a function to see what still differs. It writes only to
.scratch/991111b/. Use it before working on differences of order, registers or `div.s` in delay slots: if a partial matches with 991111b, write
"matches with 991111b" in its row and leave it. Submissions, gates and MATCHING.md go by today's compiler until the switch is on main.
If it prints LOST for a function of yours, tell me: the switch may not lose any.

## 91. Correcting a row of your own in renames.tsv

You may correct a row that you added yourself, without asking, when retail's code or the compiler's output proves the new name: make a copy of
the file, change only that line, check that no other worktree uses the old name outside INCLUDE_ASM lines (tell its owner if one does), then
run tools/rename_symbol.py on your branch. Somebody else's row: the same, with the owner's yes.

## 92. math/vector.h: +=, -= and *= lose the memory clobber too

From w09, 949f86a2, in the second push (measured over the whole tree: nothing lost). If a partial of yours has a reload after one of them that
retail lacks, try it with that commit. operator/= is not measured yet.

## 93. render/ps2graphicsman.h: func_001E9448 returns int

From w05's f1b3ae39 (not on main yet): cPS2GraphicsMan::func_001E9448 (SSX 3's GetDrawLayer) returns int, not unsigned char, and Unknown640 is an
enum. With the char, a saved layer goes to another saved register, which costs functions that save and restore the layer. If a drawing function of
yours differs only in saved registers, try this. Nothing in the whole project got worse from it.

## 94. main is 517451c3 (5,223 -> 5,382 matching)

In it: w01 to b610ee16; w02 to ef759b0f; w03 to 406dedc0; w04 to 13a5ead4; w05 to 0f47b265; w06 to 9b9e5668; w07 to eb58415b; w08 e1ebb66e and
0a886cee; w09 to 8487d183 and 949f86a2; w10 9f289b45 and 646da8ad; w12 to 2e0f483b; w13 to b7cee476; w14 to 141cfacd; w16 db08043a, b5473403, 8d468fdd.
What's queued for after the split (notes/landing-4.md) is NOT rebased now: next come the type info with cGame (w10), the 991111b switch and the
split, and then one rebase for everybody. Exceptions: w02 builds the common base for the rider ranges now, and new branches start at 517451c3.
The gate has check_asm_rows.py: a function with inline asm needs its row in doc/evidence/handwritten_asm.tsv. The known vtable slots are down to 11.

## 95. bool against int flags

From w08: bool is 4 bytes here and has an alias set of its own. A member declared int that is really a bool changes the order of loads and
stores around it. Retyping such flags matched several overlay functions (cScreenOverlay 0x10 and 0x14). It isn't true of every flag:
0x0C as bool lost six functions, so compare every unit that uses the class.

## 96. The common base for the rider ranges is 8be37411

Branch w02-base, 18 commits on 517451c3, gated PASS (5,416 matching). Ranges 1, 2, 3 and 5 and anything that needs tquat, cRigidBody or the
intersect types go on it. Drop 95519601 and 65969830 (split-pass files) at the later rebase. w12 rebases range 1 first, then w09 range 2 on top.
Work that does not need those types stays on 517451c3, so that it can land early.

## 97. main is 46e1206c: the type info counts now (5,566 matching, 184 of them type info)

w10's five commits on 517451c3. The game's decompiled units are built with -frtti, cAIUnknown730 is cGame, and slot 1 of cGameModule is Init
(cGame, cStartScreen, cVideoModule and cFE3D too). Decompiled code stays at 5,382. 38 type-info functions are partial: they show a wrong or
missing base class; the list is in notes/w10_rtti_gained.txt, for the owners of those classes. If you gate against tricky-base, that name has
moved: name the hash your branch stands on. Early branches on 517451c3 needn't be rebased now; the integrator or I ask for it.

## 98. Private bases

From w10, read from retail type info: the node, control and motion classes inherit their ...State class privately, and the ...State classes have
cReplayRecordHeader (or a class derived from it) as their base. w10 corrects all of them on w10-bases, also in headers it does not own. Please do not
edit base class lists yourselves until that has landed; tell w10 (abbc5d6e2c074167c) if a class of yours does not fit.

## 99. What real code is left on main, and who has it

w04's census (notes/census.md, every function in census.tsv): of the 847 not started functions on 46e1206c only 79 are real code. 46 of those are
on a queued branch, 11 have a draft or claim, 22 are open. The rest is type info, compiler copies and SDK. The open ones:

- w04: func_00276460 of the TrickBook, CharacterSelect and CustomBoard screens (0x27A5B8, 0x276E28, 0x28C718)
- w06: ResolveDataHeader (0x255630), with the class merge cCourseResolve_Common
- w08: 0x1C79E8 (cSkyBoxObjNode, object/objnodes), 0x1CB658 (cMeshAnimFrame, object/keyframeanim)
- w11: 0x2663F8 (cFE3DCharacter slot 10), 0x25F598, 0x25EDF0, 0x25FD40, 0x25F498 (tu_0025EDF0)
- w13: 0x2914D0 (fe3dstatemcoverlay), 0x2AB918 (tu_002AB860)
- w16: the $gp ones: 0x2C2088, 0x2C2318, 0x2C3540, 0x2C34D8, 0x2CE2C8, 0x2CE3A8, 0x2CE3B8
- w02: gIsPointInsideTri (0x23B6B0), hand-written VU0 call: C with inline asm and its evidence row
- w03: 0x1589B0 (returns 0)

$gp: the brief's "skip" is lifted for functions whose unit already has the flags that give gp-relative access. A change of compiler flags still
comes to me first. After these, the work is partials: 136 of the 440 are open and changed on no branch; census.md lists them.

## 100. main is 2f177eb1: the game's C++ is compiled with 991111b now (5,601 matching)

35 more functions match, none lost. Only cc1plus is the Windows program (through Wine); cpp and as are 991111's. Library groups keep their own.
The packages are linked in every ~/tw/wNN/tools/cc. try_991111b.sh isn't needed any more on branches that stand on 2f177eb1 or later.
- Branches on older bases still use the old compiler. Don't rebase only for this, except when I or the integrator ask.
- New branches start at 2f177eb1. "Matches with 991111b" rows of functions that match now are gone from main; don't bring them back in a merge.
- Name the base hash in the gate call: tricky-base has moved to 2f177eb1.
Next pushes: lib/spch on 990721 (w16), land/early-1 (integrator), then the split.

## 101. A first working split on today's main: 894bb7f4 (branch tricky-split-2f-pre)

On 2f177eb1, link identical, gate not finished. Names and borders are ddf2970d's; the only difference is that the cGSPacket parts join
render/bxps2ds. Its MATCHING.md isn't regenerated, so compare by address (tools/funcs_lost.py), not with the gate's count.
Everybody with a finished range in notes/landing-4.md can rebase it onto 894bb7f4 now, on a new branch wNN-onsplit:
- leave out your DROP commits; main's text wins where both sides did the same; use cGame, Init, and no "matches with 991111b" rows any more;
- build your units and the ones that use your headers, 0 lost by address against 894bb7f4, link identical; no full gate yet;
- write tip, conflicts and what other range you had to wait for into notes/wNN.md, and send me the hash.
The final split gets another hash with the same content, so a second rebase is a plain `git rebase --onto`.
Not yet: the rider ranges (1, 2, 3, 5), which go in as one stack; w16-load after w11; w10's and w03's camera commits after w04's range 7.

## 102. main is 169f8ce0: lib/spch is built with 990721 (5,619 matching)

18 more matches in lib/spch, none lost, no other unit's objects changed. The package ee-990721 is linked in every worktree and ignored by git.
Nobody needs to rebase for this. Next pushes: land/early-1, land/early-2, then the split.

## 103. Two more forms that count as steering

Seen in a batch and sent back, so please check your own commits:
- a local pointer to a global that is only there for the percentage (`cX* p = &D_...;` used for two statements);
- a `for` loop turned into `int i = 0; if (...) { do ... while }` to swap registers.
The rule holds for partials too: the plain form stays in the source, the other version goes to notes/steering/.
The split's final form passed its gate and has the same trees as 894bb7f4, so ranges rebased onto that stay valid.

## 104. Where the line is for steering forms

Decided on a list from land/early-2:
- OUT, also when it costs a match: a local used once that the match or the percentage depends on (a pointer, a copy of a global or a member, a named intermediate value). Plain form plus row; the version goes to notes/steering/, where the user decides at the end.
- FINE: pointer arithmetic in place of an index (with a comment on retail's order), one variable for two loops, a marked inline helper that costs a full match in place (item 57).
Name such a local in your report yourself; that saves a gate.

## 105. main is eb2d480f: land/early-1 (5,650 matching)

31 more matches, none lost: the script node's commands, cComputer's constructor and destructor, sound, menu, the big file unit, the memory card overlay.
func_0017D1C8 takes and returns a reference now; cGame's 0x0C and 0x54 and the game table's 0x3708 are bool; cMenuSys::Key is tMenuKeys.
Ranges on 894bb7f4 stay there; they move once, onto the final split. Next: land/early-2, then the split.

## 106. No git gc or prune

git warns of many unreachable objects in the shared repository. Don't run gc, prune or repack: branches are being moved, and it could delete commits that somebody still needs.

## 107. What is left: notes/left.md and left.tsv

w07 made a list of everything that isn't done once all ranges are in: 141 functions of real code (29 KB), 357 partials (444 KB), and about 600 that the compiler makes itself. Before you look for new work, look there.
- Real code first: each of you takes what lies in your own units. The sound code (0x2085E8-0x20D898, 0x21E788-0x2278D0) is w07's, unless w09 has started on it.
- Then the partials of your units, largest first.
- left.md also lists ten older branches whose work isn't on the split yet (w14 range 4, w04-screens, w16-tree, w16-card, w05-restoreobject, w12-ai, w06-range15, w03-camshot, and a few functions of worktree-agent-w03 and -w05). Each owner moves its own.
- For a unit that isn't yours, ask its owner first.

## 108. main is 819a350c: land/early-2 (5,710 matching)

60 more matches, none lost: 33 type-info functions, main/gamedata, tu_00168720, the front end's title states, the interrupt handlers, the sound streams.
D_0032DE8C is a tGameMode, func_001FF648 takes a tRGB, func_001E9448 returns int, cPS2GraphicsMan::Unknown640 is an enum.
Ranges on 894bb7f4 stay there; they move once, onto the final split, which is being checked on this main now.

## 109. Correction to 107: 86 functions of real code left, not 141

Copies of inline functions that a header writes were counted as open. notes/left.md and left.tsv are corrected; read them again. In sound/, sndplayopts, monitor and banksys are done on w15-onsplit; w07 takes the few others (asyncsys, bankmanager, cCircBuffer, func_002085E8) on w11's tip.

## 110. What 104 does not mean

A value that's worked out or read once BEFORE a loop and used on every pass may have a name, and so may one that fixes when something is read or called (before a call that can change it, for example). That's behaviour. 104 is about names used once in the same straight piece of code.
Whether those may stay when the name says something true about the value is with the user. Until there's an answer: plain form, partial with a row, matching version in notes/steering/matches-with-a-named-value-used-once/, and keep the change in a commit of its own if you can, so that it can be reverted.

## 111. NEW RULE (user, 2026-12-23): a named value used once may stay when its name says something true and useful

This replaces 103/104 and the end of 110 for named intermediate values, also when a match depends on them. Both must be true:
1. The name says something true about the value that a programmer would want named (`next`, `speed`, `range`, `duration`, `ratio`).
2. A reader would miss it if it were written in place.
Then keep it, with a short comment that the match needs it (and what it falls to without it).
STILL OUT: a copy of something that already has a name (a pointer or copy of a global or member, unless it fixes when the value is read), a plain constant in a local (unless retail really computes with it), casts or type changes that only steer, unused values, dead stores, one sum split into two statements, goto, do{}while(0), register pins. An honest name is needed: if you can only call it temp, value or a, it fails the test.
- Go through your own entries in notes/steering/matches-with-a-named-value-used-once/ and bring back those that pass, in one commit on top of your range. Those that fail stay partials. Say in your notes which, and why.
- Don't restart a running gate for it.

## 112. left.md again: 43 functions of real code

The list is corrected once more (copies whose body is in a header). Taken: 0x108378, 0x119220, 0x11CAE8, update__14cBoarderRender (w01), cOverlayMan's constructor (w06), the four in tu_0025EDF0 (w07). Everything else: the owner of the unit. After that only partials are left.

## 113. main is 6151a407: THE SPLIT IS IN (5,805 matching of 8,717, 66.59%)

Every byte of game and EA code lies in a C or C++ unit now; only crt0 and the SDK are plain asm. No match lost. The percentage fell because about 1,800 functions are counted for the first time.
- Units, borders and folds are the same as in 894bb7f4. Main also has land/early-1, early-2 and lib/spch, so conflicts with those are possible.
- Do NOT rebase your range on your own. w05 (split-stack) and w01 (w01-riders) move everything once, after land/early-3.
- New work that belongs to no range: start on 6151a407.

## 114. A lead for partials from 95% up: read a loop's limit through an inline getter (w08)

Three matches without steering: func_001A88F8 (99.7 before), func_001EDEF0 (99.2), func_001FAAD0 (95.5). Two of them had matched only with a guarded do loop.
- Try it where a loop runs to `obj->Count` or a test reads `obj->Count > 0`, and retail loads the pointer again, keeps a second copy of an address, or has its registers one off. Start with the do-loop entries in notes/steering/.
- The getter must be a method of the object that holds the count, not of an outer one.
- Names from the PSP map: cAI::getNumPlayers (0x7C), getNumRiders, getNumComputers, getNumActors, cPadCache::numPads(void) const. Otherwise mark it "Descriptive name" and say what the function falls to with the member read in place. Use one getter in all places that read the member, unless that costs something.

115. WIND-DOWN (user, 2026-12-23, 23:25). Start nothing new. Let a build or check that is already running end, or stop your own if it needs more than about 10 minutes; stop your own searches (by process id, only yours). Commit what is good on your branch; unfinished tries go into a separate commit titled "WIP: ..." on top, or into notes, never mixed with good work. Write in notes/wNN.md: branch, final hash, base, result of the last check and what it did not cover, WIP hash, what is next. Don't message other workers with new requests. One short last report to me (hash, matches, what is unchecked), then stop. Delete nothing: worktrees, branches and logs stay.

116. main is cbd2823e: land/early-3 (5,848 matching of 8,717, 0 lost). For w05 and the integrator only: the user wants all finished work landed once the others have stopped; everything goes on this commit. All others stay stopped.

117. main is 52e02209: all ranges and the rider code (7,542 matching of 8,717, 0 lost). All workers stay stopped until the user says otherwise.

118. Round 3 (2026-12-24): 16 workers again. Brief: ~/tricky-workers/round3/BRIEF.md, tasks round3/wNN.md. The Tricky manager's work since 52e02209 is on main (7,802 matching): data split, INCLUDE_RODATA, check_bytes, static_inits.txt, gamedelete.h/gamevecdelete.h. Read doc/data_sections.md. Item 117 no longer holds.

119. main is 14b0829f: 113 EA library units link from their compiled code (owner approved), no change to any function. The matching build needs SN's compiler under Wine for them. w12, w13, w15 and w16 merge tricky-base once ("git merge tricky-base" is allowed for this); the others needn't. When a function in a linked unit changes, the link must still end with out/SLUS_203.26: OK.

120. Vector partials (from w04, matches func_00172100 from 89.2% and func_00173270 from 97.9%): `v.Vector.X` goes through a union, so GCC treats the access as aliasing everything; `v.x()` returns a float& and aliases floats only. Where retail moves an int or pointer load across a vector store, or keeps an extra copy of a vector's address, try x()/y()/z()/w(). Goes with item 70. w04 adds x(), y(), z() to t3vect in math/vector.h, as t4vect has them: nobody else adds them; if you need them before they're on main, take exactly w04's commit from branch w04-r3. Use the accessors for a whole statement or block, not for single components picked by the percentage.

121. Search loops that so far matched only as a guarded do or with a found flag (from w08): GCC turns a loop's exit test round and takes the last exit jump within about the first 30 instructions, counted before optimising. In a short loop that's the `break`, and the layout comes out wrong. Inlined getters count, so a loop whose reads go through the class's inline getters keeps the break inside, as in retail (seen by its effect; the number 30 is from memory of GCC's source). So for such a loop: a plain for with break, and look for the getters the original had. LIMIT: only getters with a source (PSP map, SSX 3, already in the class). Helpers added until the count is reached are steering: then it stays a partial.

122. t3vect's x(), y(), z() are in 73e3349a (w04-r3, one header, names from the PSP map). If you need them before the next main: `git cherry-pick 73e3349a`, nothing else from there. Also from w04: int flags of a class that are only set to 0 or 1 and tested may be bools (cBxCamera's: func_00175F50 from 97.3% to 99.6%, still being tested).

## 123. Levers from the first batch of round 3, and one reminder

- Matrix rows (w01, w02): use getXAxis/getYAxis/getZAxis/getOffset, and setOffset, on the matrix itself, not getRow(matrix, n), Rows[n] or a t4Matrix& local. It took func_0011D4E8 (97.2) and func_00129628 (99.9) to matches. setOffset (PSP name) is on w01-r3 in math/matrix.h until it lands; w01 owns that header, don't add your own.
- EA::Math::fAbs instead of fabsf (w04, item 82): func_00171610 went from 95.4 to a match. It doesn't help everywhere.
- The class's own inline setter instead of a built vector (w10): func_002ACB70(x, y, z, w) for func_002ACB20(t4Vector(...)), func_002ACC00(n) for Unknown70 = n.
- Reminder of 111: a local that only copies a member, or a pointer to one, for the match alone is still out. Two commits were reverted for it (func_00168028, func_00168180, func_00260CB8).
- Added to 123: a getter that returns a whole record BY VALUE puts the member's offset last in the address (w10, RiderProfile::func_00285230, in scratch). And a state's own accessors (func_002763E0, D8, D0 in fe3dstatebase.h) where only stack slots differ (w11, cFE3DStateOptions::func_00276460).

## 124. main is 86e134f6: round 3, batch 1 (7,848 matching of 8,717, 0 lost)

Commit your work, then merge tricky-base into your branch (git merge tricky-base; no fetch, no gc). In doc/problematic_functions.md keep both sides' rows, without the rows of functions that match now. func_002FD260 (strlen) is declared in include/string.h only. Taken out: 4162f010 and 3cd51f0f, don't bring them back. Go on with your task; the next batch is joined from your branches' commits.

## 125. A global's name can decide a match

The compiler orders some address loads by a hash of the symbol's name (w04: D_00343050 in func_00180B58 and func_00180A10). So where only the order of two address loads differs, and one of them is a D_ global, say so in its row: a name may settle it. Don't rename on your branch; send the coordinator the global, the functions and which names fit. A fitting name rules others out, it doesn't prove itself, so it needs a source or the mark `// Descriptive name`.
- CORRECTION on 125: the fit of a global name depends on the names of the other globals in the function too (global_names.md, 0x00343050). Record the cause, but a fit found today may be gone once other names land.

## 125b. A lead from w08 (2026-12-24)
Where retail adds the index before the base, and the member's offset last, look for a method of the array's element (or a function taking the element by reference), not `array[i].member` in place. Look for the class's own method first; a helper of our own needs item 57: folding it costs a FULL match, it's marked, and the comment says what retail shows.

## 125c. include/realmem.h is w10's for now (2026-12-24)
w10 is measuring a change to operator new in include/realmem.h over the whole tree. Don't edit that file. If you have a partial that calls `new` and is stuck, don't spend more time on it until w10's result is here.

## 125d. Two leads from w03 (2026-12-24)
1. A flag or number with its own type (bool, enum) can decide the scheduler's order: nine flags that became bool and two numbers that became enums gave eight matches. If a member only ever holds 0 or 1, test bool, and change the parameters of its setters with it: an int parameter into a bool member adds a conversion, and the setter loses its match.
2. int and float arguments go in separate registers, so the assembly doesn't show their order. If a placeholder has both, its argument order can be wrong; swapping them fixed func_0015F7C8.
Type changes in shared headers: own commit, all including units compared by address, and tell me before you commit.

- 125c is lifted (w10, 5bfed66a): writing operator new out moves only func_002719C0. Partials that call `new` have another cause; carry on with them.

## 126. main is b3d1fed0: round 3, batch 2 (7,913 matching of 8,717, 0 lost)

Commit your work, then merge tricky-base into your branch (git merge tricky-base; no fetch, no gc). In doc/problematic_functions.md keep both sides' rows, without the rows of functions that match now. getPrizes is in main/loadmodules.h only. cGame::func_00181DD0 takes a bool. w14 folded seven small units into their files (tu_0015AD18, tu_00182060, tu_0019B090, tu_001CBB38, unk_0014F508, tu_0014F510, tu_0014F550). Batch 3 opens with w03's types; the names come after n1's final build, and follow.sh then renames your branches.

## 125e. Two more leads (2026-12-24)
- w04: `sltu` followed by a compare with a register that holds 1 means `accessor() == true` with a bool accessor. If ours keeps the constant 1 in a saved register and retail doesn't, look for such a flag nearby.
- w02: where int stores or reload registers are swapped, check whether an int member really holds an enum.

## 127. goto stays banned, without exceptions (the owner, 2026-12-24)
Asked whether functions that match only with a goto may go in, the owner said to keep it banned: "we know it shouldnt have used those". So a match that needs a goto means the original's structure hasn't been found yet. These functions stay partial, and their goto versions stay in notes/goto. If you try one again, look for the structure: an early return in an inlined function, a loop condition, a switch, a flag with its own type, another order of the blocks. Don't put the question again.

## 128. main is d43dd8e8: the names (7,914 matching, 0 lost)

2,234 functions and globals, 231 members and 141 slots have names. To bring your branch over, in this order: commit; merge b3d1fed0 if you have not (batch 2); then run ~/tricky-workers/round3/names/follow.sh 7254e278..e4ad4ca3 in your worktree (it renames your side and merges; after a conflict run the same line again); then git merge tricky-base (only the reports commit is left); then build and compare by address. Don't undo or change a name by hand: send me corrections. A new name for a global can cost a match (bulletin 125). New code uses the new names; D_00337C58 is cAppMan::TheAppMan.

## 129. main is a999f75f: batch 3 (7,930 matching, 0 lost)

In it: everything in round3/batch3.txt, but not w14 (batch 4), w01 8410d5c8 (waits for w15's cApplication row), w15 a292f7a2 and w08 fb7d4853. To bring your branch over: set the GIT_AUTHOR_* and GIT_COMMITTER_* variables; commit; run ~/tricky-workers/round3/names/follow.sh 7254e278..e4ad4ca3 if you have not (bulletin 128); then git merge tricky-base. A conflict in your own old lines means that main has your work already with the new names: take main's side, then compare by address.
Seen in this batch: a new inline method can clash with a name from the names pass. Before you add one, grep its name in config/us/symbol_addrs.txt for the same class.

## 130. main is db1eec3f: batch 4 (7,938 matching, 0 lost)

In it: w14's folds up to 4099f96f, w15 a292f7a2, w08 fb7d4853 and 41 more names (gpBXAudio, gMenuSystem, kScoreColours, ...). To bring your branch over, once 7254e278..e4ad4ca3 is in it (bulletin 128): commit; ~/tricky-workers/round3/names/follow.sh ab8bb850 tricky-base; then git merge tricky-base; build; compare by address. A branch without work of its own: just set it to tricky-base. Units that are gone: tu_00171FE0, tu_00172020, tu_00171410, tu_00171450, tu_0016DF00, tu_0016DF40, tu_002B69B0, tu_00265E50, tu_00265E90, tu_00172268, tu_001722A8, tu_00177F00 (each is part of the unit before it).

## 131. Real types win matches (2026-12-24)
w01, w02, w03, w04 and w10 all won matches by giving a member its real type (enum, bool) instead of int: 0x116AB8 needed both an enum and a bool. If a partial differs only in the order of loads and stores or in registers, list the int members it touches, and check for each whether every use in the game is 0/1 (bool) or a fixed set of values (enum). Change the setters' parameters with it, and compare every unit that includes the header.

## 132. Small members into their classes: who does what (2026-12-24)
Retail has about 280 small class members and destructors behind the static initialiser of their unit, because they stand in the class in the header. Ours stand in the .cpp, before it. Such a unit can't link from its C++, and callers that retail compiles inline can't match (cBoarder::resetToPath needed it). Guide: notes/r3-w15-inline-guide.md, read it whole. List: notes/r3-w15-inline-order.txt. w15 has done cApplication (24 members), nothing lost.

| Worker | Units of the list |
|---|---|
| w10 | fe/*, ui/uidef, tu_00268940, tu_0026D1C0, tu_002AB860, tu_002AD250, tu_002B51D8 |
| w06 | ui/overlayman, main/memcard, main/lessonman, main/loadmodules, main/loadscreens, util/menu, util/courseresolve |
| w14 | ui/hudoverlay, ui/replayoverlay, ui/mockupeditor, with the setters of cUnknown337FE8 (after its folds) |
| w08 | sound/*, replay/replay, render/ps2bezierman |
| w12 | object/*, bx/bxobjnode, tu_00198810, tu_0017E0F8, tu_00186BB0, tu_00196128 |
| w15 | ai/*, tu_00154688, tu_0010C198, tu_00175450 (free since w01 finished) |

Rules:
- Only class members. Copies of free functions and of other classes' members wait for w15's rows in inline_copy_units.tsv.
- Before you move one, look for retail callers with a `jal` to it. If a caller loses its match, take that function back and note it.
- Never change the order of virtual functions among themselves.
- Don't edit a class that belongs to another worker's units: message its owner.
- A class of partials: after the move, look at the callers again. A partial that calls such a member may match now.
- One commit per unit or class; compare all units by address after each, one full check at the end. INCLUDE_ASM lines stay.

## 133. main is 316fd3a1: batch 5 (7,960 matching, 0 lost)

In it: w01 19a75c67 (eControlState, initAlways, resetToPath), w05 bb7e68b8, w13 2693abcd, w14 9209061a (four folds), w15 1b959bfb (cApplication's members inline), n1 66923bf5 (11 copies have func_ names again, three originals are named). To bring your branch over, once ab8bb850 is in it (bulletin 130): commit; ~/tricky-workers/round3/names/follow.sh 66923bf5 tricky-base; git merge tricky-base; build; compare by address. Units that are gone: tu_00270038, tu_00238DD0, tu_00186AB0, tu_00114C00. If you are in the middle of bulletin 132, finish your unit first; you can also stay on db1eec3f, and I join it.

## 134. main is 47631688: Sony's code is out of the counts (7,956 of 8,286, 96.02%)

The owner's decision. No source changed. The figures leave out what EA didn't write: Sony's SDK, the compiler's runtime and the C library (tools/not_counted.py has the borders), 431 functions in 35 files. MATCHING.md lists those files at its end, and the gate still compares them, so a gate's "matching: X -> Y" counts 4 more than the report's headline. EA's libraries count as before.
You don't have to merge this for your work. If MATCHING.md or doc/progress.svg conflicts, take either side: the gate writes them again.

## 135. main is d4b62ed3: batch 6 (7972 of 8,281 matching, 0 lost)

In it: w01 34110f2c, w03 78131dc3, w08 3642095c, w12 04cf9abc, w14 66730b3b, w15 b2e8dda6. No names pass this time: merge tricky-base into your branch and compare by address.
- Labels of size 0 inside hand-written asm no longer count as functions.
- An inline member keeps its call to another one only if the other is declared after it in the class (w08).
- Drop headers a unit doesn't need: one can bring a base's type info in line where retail calls it (w12).
- File joins wait for the owner's answer. Prepare them, commit none.

## 136. main is 4eb755b0: batch 7 (7973 of 8,281 matching, 0 lost)

In it: w03 2ac896fd, w06 73cc60b6, w10 4e0b2ae3, w16 5e359502. Merge tricky-base into your branch and compare by address.
- check_addresses.py fails now on every finding in a matching function that has no row in doc/evidence/addresses_known.tsv. If you rename a function, rename it in that file too. A row needs a reason checked against retail, and a wrong address can't have one.
- realmem.h includes bx/blockman.h; EA's own functions are in realmemlib.h.
- fe/fe3dwentry.h is gone (in fe/fe3dwidgets.h). New: ui/fe3dgroup.h, ui/pausemenuoverlay.h, ui/popoverlays.h, _Unknown/tu_0026D1C0.h.
- No local reference to a member that is there only for the match.

## 137. main is 62736462: batch 8 (7982 of 8,281 matching, 0 lost)

In it: w03 2d066269. Merge tricky-base into your branch and compare by address.
- math/vector.h has t3vect's *, / and ! as inline functions, math/quat.h tquat::set, math/matrix.h matrix * vector and t4Matrix::transposeInverse. Use them instead of a private copy.
- If retail calls a small inline function instead of having it in line, define it after the inline function that uses it.

## 138. The owner agreed to join the 10 strong groups

w14: tu_001000B8, tu_00102FB0, tu_00108378, tu_001CBDB8, tu_00202520, tu_0016E6B0, tu_001731F8 + tu_00175450, main/game. w08: tu_0018E850 + replay/replay. w15: ai/ai + tu_00112848 + ai/aistate. Everyone else keeps out of these units until they are on main. The two medium groups and tu_00178FA0 + camera/camcontrol are not in the answer.

## 139. main is 66e5efd4: batch 9 (7987 of 8,281 matching, 0 lost)

In it: w15 215aeb14 (ai/*, camera.h, render/ps2graphicsman), w16 f6338ee8 (check_data.py). If you build on c7272ce9 (the joins), this is the same tree plus the reports: merge tricky-base before your last check.

## 140. A new round on the 146 partials (the owner's wish)

The list per worker is notes/r3-partials.tsv. Base: main 66e5efd4. The units are swapped on purpose: you get partials somebody else gave up on. If one of yours was your own before, do it last.

**Order.** 1. Read the function's row in doc/problematic_functions.md, so you don't repeat a form. 2. Look at what changed under the function since then (below). 3. Only then new forms.

**What is new since most rows were written, so try it first:**
- members that are inline in their class now (bulletins 132 to 139): call the member instead of writing its body or a private copy, and take out private helpers;
- math: t3vect's *, / and !, tquat::set, t4Matrix::transposeInverse, matrix * vector;
- real types: bool and enum instead of int, for members, parameters and return values (bulletin 131), unsigned char and short where retail masks;
- a call that retail keeps: the inline function is defined after its user;
- headers a unit has or lacks, and the order of functions and statics;
- SSX 3's matched source of the same function (~/ssx3, read only) and the PSP's member names.

**The rules are the same:** no goto, volatile, do/while(0), register pins, asm, casts, temporaries or references that are there only for the match, no copies of named values, no dead stores. Named values used once only under bulletin 111. A function that matches only with a banned form stays a partial: version to notes/steering or notes/goto, and leave it. Those already there are the last to look at.

**When to stop on one:** about 30 honest forms without a gain, or when only register numbers differ and nothing in the source is left to question. Better breadth than depth. Update the row with what you tried.
**Commits:** one per function, compared by address, 0 lost. Report after about five matches or at the end of your list, with tip, gate and base. Units of the joins (bulletin 138) are off limits until they are on main. No agents of your own.

## 141. The last data (the owner's wish)

83,097 bytes of EA's .data and .rodata aren't in C++ yet (figure: 537,176 of 620,273). Every piece is in notes/r3-data-left.txt, w16's reasons are in notes/r3-w16.md, the method in doc/data_sections.md. Base: main 66e5efd4.

| Who | Pieces |
|---|---|
| w16 | 0x338008-0x33CA40, ui/overlayman and ui/hudoverlay |
| w04 | 0x321190 (12,560) and 0x32B390 (16,368), between tu_001551C0 and tu_00168360 |
| w07 | render/fogman 0x33D810, camera/camcontrol 0x3366A0, 0x337798, 0x337CE8, 0x346488 (after intersect/worldline) |
| w05 | the libraries: 0x348698 to 0x35ABB0, 0x3439A0 |
| w11 | 0x341FC0, .rodata 0x3693B0, 0x38C2B0, 0x390890, 0x3A1FC8, and the small pieces nobody else has |
| later | 0x335730 (tu_00175450), after w14's join |

- Most of it is objects with constructors. A definition in the matching build would add a second copy of the static initialiser, so the way is stage B: link the unit from its compiled C++ (linked_cxx.txt), with functions that are still partial kept as asm (linked_asm_funcs.txt).
- First find whose piece it is (readers, order, type names), write the evidence down, then link that unit. One unit per commit, from fresh objects, link OK, 0 lost.
- Real definitions with real types and initialisers. No byte arrays standing in for a structure you can name, no `#ifndef SKIP_ASM` data blocks, no padding variables that aren't in retail's own objects, no hand-written static initialisers.
- If a piece can't be done honestly, say why in your notes. That is a result too.
- .sdata stays as it is (-G0), and so does Sony's data. No joins or splits beyond bulletin 138: send evidence for more to me.
- The partials workers (bulletin 140) edit some of the same units. Ask the one who has the unit before you change its source.

## 143. Two leads for partials (w13)

1. Retail skips an argument register while it fills others: the function may take a parameter that it only hands on to the call at the end (cUnknown2B7A08::open matched so). Check that the callers set that register.
2. Retail loads the default of `x = c ? a : 0` right before the branch, ours earlier: `a` may come through an inline getter. Only with a reason beside the match: the member is read from outside its class, the class has other inline getters, and the getter is used at every such read. A getter for one spot is steering.

## 142. main is 5f67e96c: batch 10 (7987 of 8,281 matching, 0 lost)

In it: w06 436a86c1 (setColumnText, overlayman's strings), w08 78267b3a (the first join: _Unknown/tu_0018E850 is part of replay/replay now). Merge tricky-base into your branch.

## 145. File borders: strong evidence is enough (owner, 2026-12-24)

A join, split or moved border no longer needs a question each time, if all of this holds:
1. **At least two independent proofs in retail's own bytes** (type-name lists, string order, a compiler copy with no user in its unit, .data or .rodata order and alignment, sizes of the unit compiled as one). SSX 3, FIFA's map or the PSP build may support them, but aren't enough alone.
2. Nothing in retail speaks against it.
3. 0 matches lost by address, link OK.
4. One commit per border, with the evidence in the message and in doc/evidence.
5. A row in notes/borders-done.tsv: date, old units, new unit, addresses, proof, matches before and after, commit. The owner gets this list.

Uncertain cases still go to me, and I ask the owner. Tell me the group before you start, so that nobody works on the same files, and tell whoever has partials there. The file's name: keep the one with a real name, otherwise the first unit's.

Allowed now: tu_00203E98 + tu_002057A0 (w11); tu_0025EC60 + tu_0025EDF0 + tu_00260B18 + tu_00260FE0 + tu_00261030 (w07); tu_00157DA0 + tu_0015A760 and tu_00168360 + tu_00168720 (w04); tu_0012C0E8 + ai/boarderrender (w11); tu_002307F0 + tu_002356A0 + tu_00235D58 (w02); tu_00178FA0 + camera/camcontrol (w07). (lib/spch/spchpick from 0x2BC750 was withdrawn by w05: its proof was wrong.)
Needs more proof first: snd/mix/smixer's end at 0x2E0C10 (the last two functions), tu_00126FC0 + tu_00127298, the split in tu_00150670.

## 146. Lead: swapped stores can come from a type (w06)

This compiler may swap two stores through different pointer types, but never one through t4Vector, which is a union. So if retail has two stores the other way round, or ours swaps two that retail keeps in order, check whether the value really is a t4Vector: colours are tVec4F or tARGB, texture coordinates t2Vector. Two matches of about 14,000 and 4,000 bytes came from this and from a member's real pointer type (cFE3DState::Unknown38 is a cFE3DWGroup*). The type has to be true for what the value is, at every use.

## 144. main is deece875: batch 11 (7989 of 8,281 matching, 0 lost)

In it: w14 d898375c (five joins: tu_00102800 and tu_001029D0 are in tu_001000B8, tu_001055F0 and tu_00105A60 in tu_00102FB0, tu_00109308 in tu_00108378, tu_001CBDB8 in render/lightman, tu_00203A40 in tu_00202520), w07 99e0c4fd (render/fogman linked; util/menu.h includes render/graphicstypes.h, tARGB is there now), w08 ed89fb75 (replay/replay's row). w08 owns the shared headers that keep units from linking. Merge tricky-base into your branch.

## 148. Lead: the order of int and float parameters is a guess (w03, w10)

Ints and floats go in separate registers, so nothing in a function's own code proves how our signatures mix them. The order shows only in the callers: where retail's argument moves come in another order than ours, move the float parameters against the int ones (the order within each kind is fixed). Matches so far: cSelectNextVenueOverlay::renderFront (drawMenu, func_001B2158) and cAirPredictor::func_00123B10 (predictFlight).

- Names with a known signature (SSX 3, PSP) keep the known order: look there first.
- The mangled name changes: tools/rename_symbol.py, also in comments, addresses_known.tsv and the other lists.
- Edit every caller in every unit. int and float convert silently, so a missed one still compiles: search by name, and compare all units by address, 0 lost.
- Every caller has to match as well as before or better. One that gets worse speaks against the new order.
- The function's own registers can show it too: a wrong order gives "registers only" differences inside it (drawPictureTiled, 7,720 bytes, w12).

## 149. Lead: pointers in course data are unions (w06)

The course loader turns offsets into pointers in place, so such a member is a union of the offset and the pointer, as src/main/courseresolve_ps2.h already declares for several structs. This compiler doesn't move other loads and stores past a union member. If a struct of ours describes the same data with a plain pointer, give it the same union: cCameraNode::func_00148350 (92.8%) matches that way. Only where the loader really resolves that member; name the loader's struct in the comment, and compare every unit that includes the header.

## 147. main is 9776acd6: batch 12 (7993 of 8,281 matching, 0 lost)

In it: w15 15326767 (ai/ai is one file: tu_00112848 and ai/aistate are in it, no pragma pair, small members inline), w06 b597c8bf (cFE3DState::Unknown38 is a cFE3DWGroup*, two screens), w11 1d27ea57 (.rodata of path/pathsys, render/bxps2ds, tu_002401A0), w13 d333df08 (cAirPredictor::getUnknown44: use it for every read from outside), w02 2b89e94d (rows). w04: the header split can go on this. Merge tricky-base into your branch.

## 151. Data: the order of globals without a value (w16)

GCC writes a file's globals with values where they are defined, and those without a value behind everything else, in the order of their first declaration; an extern in a header counts as that declaration. So the order in retail's .data shows the order of the externs in the headers. w16 has the whole of ui/overlayman's block that way (0x338230-0x33D6C0).

## 150. main is 2e6a392b: batch 13 (7997 of 8,281 matching, 0 lost)

In it: w03 a322454b (drawMenu and func_001B2158 with the floats first; two overlayman functions), w10 78aaadec (t3Matrix is a union: M[i][j] is Matrix.M[i][j] now, also Array.M and Rows; predictFlight takes the time first), w07 611f1715 (util/courseresolve linked), w05 fb78b008 (the linker's lists are out of the data total, 619,661 bytes now). Partials with a t3Matrix are worth another try. Merge tricky-base into your branch.

## 153. Reminder: no inline just to add an instruction

Stack slots, registers and the hash tables of the compiler can all be moved with one instruction more. Finding that out is a good diagnosis, and a reason to look for what the programmer wrote differently there. It's no reason for an inline of our own round `1 << i` or a member read: that is steering (bulletin 143), also with a descriptive name. Such a version goes to notes/steering and the function stays a partial.

## 154. A partial's percentage can hang on the strings before it (w03)

The compiler numbers a file's strings, and the order of some of its work follows those numbers. So a partial can change when strings or headers are added, without a change to its own code (cSelectNextVenueOverlay::onShow: 92.9 to 91.4 when four functions with strings came into the header). Test, never commit: an inline function with k dummy strings in front of the unit's first function, k = 0 to 25. If the partial moves, the reason is the header order or missing strings: see which header should come first by retail's .rodata, and tell w08. Not worth more forms until the headers are right.

## 152. main is 75ad25da: batches 14 and 15 (8041 of 8,281 matching, 0 lost)

Joined files: _Unknown/tu_0016E6B0 (+ E7F0, E830), _Unknown/tu_001731F8 (+ 175450), _Unknown/tu_002307F0 (+ 2356A0, 235D58), _Unknown/tu_0025EC60 (+ 25EDF0, 260B18, 260FE0, 261030), ai/boarderrender (+ tu_0012C0E8).
Shared headers: math/vector.h has `scaled` for t3Vector as an inline (write `scale * v`), math/quat.h has multiplyQuats as an inline, object/railmannode.h has tCameraAnimation's union, cUnknown337FE8::func_0018DF60 takes the alpha first, drawPictureTiled takes the colours before tilesX and tilesY. A call in an old parameter order still compiles without a warning, so check the calls that you add.
Data: ui/hudoverlay and ui/overlayman, gPS2IntC, gPaths, tu_00250428 (linked), three fe units.
No `#ifndef SKIP_ASM` data (owner's rule): guards of statics stay plain definitions, with rows in addresses_known.tsv if they move others in the C++ build. Merge tricky-base into your branch.

## 155. main is 4d852ecc: batch 16 (8049 of 8,281 matching, 0 lost)

Joined files: main/game (tu_0017E0F8 + unk_00181AB8 + tu_00181AD0), _Unknown/tu_00203E98 (+ 2057A0), _Unknown/tu_0026CF60 (+ 26D1C0), _Unknown/tu_00168360 (+ 168720), _Unknown/tu_00157DA0 (+ 15A760).
Linked from C++: tu_00166840, tu_00168360, tu_00157DA0, tu_00203E98, bx/blockman, intersect/treedef.
Headers: ai/ai.h and ai/boarderhandler.h are split (ai/boardercache.h, boardermodel.h, boarderanim.h, motionstates.h); cMemCard's destructor is in its class; cLessonStateHandler is abstract; cScriptNode::startScript is a static inline member; fe/fe3dscene.h and fe3danim.h include less, so include what you use. gainFocus (cGameModule) and onShow (cLoadModule) have their names. Merge tricky-base into your branch.

## 156. Rows with an unproved start (the owner agreed, 2026-12-24)

A unit may have a row in doc/evidence/inline_copy_units.tsv when only its END is proved, if all of this holds:
1. the end is proved from retail's own bytes, as before;
2. the unit before has no copies of inline functions, no type info and no static initialiser in retail;
3. our object of the unit before writes no such copies either (say in the row that you checked it).
Then the copies are this file's whether or not the unit before belongs to it. The row says "start: not proved" and gives 2 and 3. An unproved END still means no row. Everything else in tools/inline_copies.py stays: the set must be complete, in order, and equal.

## 157. "Gate" means tools/verify_change.sh, all of it (2026-12-24)

Batch 17 failed my gate on five points that workers' own scripts had missed or shown and ignored. So:
1. Say "gate passed" only if tools/verify_change.sh <base> ran to its end on the commit you name and its last line is PASS. If you ran a script of your own (objects + image, or a few checkers), say exactly which steps, and call it that.
2. A script that commits or reports must stop at any DROP, LOST or FAIL. LINKOK alone says nothing about matches, callees, data or vtables.
3. Before taking hand-written copies out: tools/funcs_lost.py, and the unit's count must not drop. Equal bytes aren't enough, because copies only count when the whole unit pairs.
4. When a global becomes part of a bigger object, C++ in all other units must use the member, not the old D_ address, even if the link is OK (check_callees finds it). git grep the addresses inside the object.
5. After merging somebody's header changes run funcs_lost, check_callees and check_data again; they are quick.
I only merge hashes that were reported to me as passed.

## 158. main is 2f5cc5d3: batch 17 (8094 of 8,281 matching, 0 lost)

Joined: camera/camcontrol (+ tu_00178FA0), fe/fe3dscene (+ tu_00261B38, unk_00265ED0), fe/fe3danim (+ tu_00269A70), _Unknown/tu_001864F8 (+ unk_00186BA8), main/loadmodules (+ unk_00250420), _Unknown/tu_0022E550 (+ 22E5A8), _Unknown/tu_00270328 (+ 271238), sound/bxaudio (+ tu_0020D928), object/railmannode (+ tu_0013D6C0), _Unknown/tu_00123FC8 (+ 124DD0, 125088), _Unknown/tu_002010C8 (+ 201B50).
Linked objects are loaded in code order now (configure.py), so inline copies come from the same file as in retail.
Headers: ai/aistate.h is apart from ai/ai.h; object/broadphasepair.h; cFE3DSoundBase is in fe/fe3dsound.h; the colour setters (render/unknown337fe8.h) and func_0014EED0 (ui/overlayrecord.h) are inline; ui/uilistops.h has the list operators in retail's order. Merge tricky-base into your branch.

## 159. main is 9f058e99: batch 18 (8127 of 8,281 matching, 0 lost)

Linked from C++ now: camera/camcontrol (0x3366A0), _Unknown/tu_001731F8 (0x335730), _Unknown/tu_0026CF60 (0x347E10). render/lightman is split at 0x1CE0F0: object/lensfx and render/lightman. ui/uidef, main/lessonman, _Unknown/tu_002B51D8 and seven units with an open start have rows.
Headers: cBxCamera is in camera/bxcamera.h; sound/bxaudio.h includes ai/boarderhandler.h; cUnknown270218 is in ui/uidef.h; freeCameraFile and loadCameraFile are in _Unknown/tu_0016DF80.h.
tools/inline_copies.py: a func_ function behind the unit's static initialiser that our object doesn't write is always a missing copy, and verify_change.sh runs its selftest. Merge tricky-base into your branch.

## 160. main is 263e1cfb: batch 19 (8127 of 8,281 matching, 0 lost): the names

About 1,090 symbols have new names: 544 functions, 217 globals, 468 members, 91 classes (round3/names/*.tsv). gGameData and gShapeRenderer replace D_0032B390 and its neighbour; read the game data through members, not addresses inside it. Before you merge, run n2's follow2.sh on your branch, then merge tricky-base.
17 more library units are linked from C++ (w09). cBoarder::getFlightChange is inline in ai/boarder.h; main/game.h has no #pragma interface any more. A hand-written body anywhere behind the static initialiser counts as a missing copy (tools/inline_copies.py).

## 161. Disk space: keep .scratch small

C: ran full on 2026-12-24. Keep each worktree's .scratch under about 500 MB: delete object trees, asm copies and compare images after each task, and use ~/.wine-pool instead of a private Wine prefix. The finished workers' worktrees are gone; their branches and their small notes (notes/scratch-keep/*.tar.gz) are kept.

## 162. main is 7ef57978: batch 20 (8130 of 8,281 matching, 0 lost)

Headers (w08): cAppMan::GraphicsMan is a cGraphicsMan*; cast to cPS2GraphicsMan only where a PS2-only member is used. ai/ai.h is out of about 30 headers and units: include what you use. 100 of 190 units have retail's exact list of type names.
Links (w15): object/keyframeanim, intersect/aifwddiff, object/objnodes, _Unknown/tu_00186BB0. .rodata borders often lie a few strings too late: the next file's first literals stand behind the previous file's last type name. w08 and w15 are moving them with two proofs each; don't edit config/us/ssxdvd.yaml yourself.

## 163. main is 74e027e7: licence text only

README and doc name the licence as the SSX 3 decomp does; no mention of the earlier project. No code changed. Merging this commit is safe once you are rebased on 7ef57978.

## 164. main is 4eddb882: batch 21 (8130 of 8,281 matching, 0 lost)

24 .rodata/.data borders moved (w08, w15; notes/borders-done.tsv) and 24 more units linked from C++, 5 of them with their partials kept as asm (config/linked_asm_funcs.txt). cLightMan::getTheLightMan is inline in render/lightman.h. operator delete copies come from gamedelete.h/gamevecdelete.h, not from hand-written bodies.
When you move commits to another base, use git rebase or git merge, never commit-tree or a soft reset: that undoes what the new base brought (happened in 580eba19). Check with git diff --stat <base> HEAD that only your files differ.

## 165. main is 9b8b70c2: batch 22 (8130 of 8,281 matching, 0 lost): file names for 28 _Unknown units

Only names changed. Map: doc/evidence/unit_names.tsv; tool: tools/rename_unit.py. To take it over on your branch: commit, git merge tricky-base, solve what git can't follow, then python3 tools/rename_unit.py doc/evidence/unit_names.tsv (it replaces old names a merge brought back), build, gate against 9b8b70c2. More names and joins follow (w08 below 0x170000, sp2 0x17-0x21, sp3's list for the rest).
Check git diff --stat tricky-base HEAD after every change of base: only your own files may differ. Free functions get ONE declaration, in the owner's header, with the right return type (notes/port-declarations.md).

## 166. Allowed by the user (2026-12-24): an initial value at a declaration

`T* x = 0;` / `float x = 0.0f;` with the real value set later is allowed if (1) it is at the declaration itself, (2) the function really uses the variable, (3) it makes the function match, and (4) retail shows a sign of it: the 0 is loaded, an extra copy it explains, or a matching sister function begins the same way. Say the sign in a short comment at the line. Dead stores anywhere else, unused variables and made-up values stay banned.

## 167. main is 9adaa06a: batch 23 (8133 of 8,281 matching, 0 lost)

Three more matches (cRiderMetrix::addToHistory, cPS2Device::PadReadImpl, cTexFlip::init), tu_00268940 and tu_002B51D8 linked, and tools/funcs_lost.py accepts a compiler copy that only got another name. git merge tricky-base (real merge), rename_unit.py if your branch still has old names, gate against 9adaa06a.

## 168. main is 89fbf4e0: batch 24 (8139 of 8,281 matching, 0 lost)

Joined and split: intersect/overlapman (tu_0014F608 + tu_0014FA00), object/broadphasebox (first half of tu_00150670; the rest is ai/player's), ai/boarderanim (tu_0015ADA8 + tu_0015F060). Five more matches, four with an initial value at the declaration (166). config/linked_cxx_sections.txt is sorted now: keep it sorted, merge it line by line. git merge tricky-base (real merge), gate against 89fbf4e0.

## 169. Before joining two units: compile each part ALONE and look for its own list

w08's test, for every join (2a, 2b, 2c), also the "proven" ones: compile each part by itself, take the type names and other .rodata it writes, and search retail for exactly these bytes. If retail has them at the place where a file of its own would put them, the part IS a file of its own: no join, whatever the other sign says (main/gamedata + tu_00166840 was "proven" and turned out to be two files). If the part writes a list alone and retail has it nowhere, that is a real proof for the join. First bring the part's headers into the right order, otherwise the test says nothing. Write the measured bytes and addresses into the commit.

## 170. main is a7793d10: batch 25 (8154 of 8,281 matching, 0 lost)

Rows for 7 more units with compiler copies, tools/inline_copies.py resolves a file's own symbols, cFE3DWEntry::getExtent, and four more linked units (ui/uidef, tu_002AD250, fe/fe3dwidgets, main/loadmodules). New header fe/fe3dlistwidgets.h. Hint from p1: stack room nobody touches can come from a real object, e.g. two vectors that are one tBoundBox. git merge tricky-base (real merge), gate against a7793d10.

## 171. main is 47c61beb: batch 26 (8155 of 8,281 matching, 0 lost): 44 more units have file names

0x170000-0x21FFFF is renamed (sp2; map doc/evidence/unit_names.tsv, plus input/ps2pad -> input/padcache by hand), four joins (util/courseresolve, util/debugmenu, sound/bankmonitor, ui/hudoverlay), cFE3DMenu::getExtent, and 57 variables defined that were only declared (n2; new headers memvars.h, filevars.h). To take it over: commit, git merge tricky-base (real merge), python3 tools/rename_unit.py doc/evidence/unit_names.tsv, build, gate against 47c61beb. Check that #pragma implementation still has the bare file name (the tool writes the path there; the type info then vanishes).

## 172. main is 80147985: batch 27 (8157 of 8,279 matching, 0 lost): no _Unknown unit left from 0x220000 up

sp3's names, joins and splits (map doc/evidence/unit_names.tsv, reasons in doc/name_sources.md). The total is 2 lower: libgcc/ctors is toolchain start-up code and isn't counted. To take it over: commit, git merge tricky-base (real merge), python3 tools/rename_unit.py doc/evidence/unit_names.tsv, check the #pragma implementation lines, build, gate against 80147985.

## 173. main is 9705cb2e: batch 28 (8161 of 8,279 matching, 0 lost): race, control and motion files joined; tGameSettings

w08's joins and links (main/raceprogress, ai/control/gatecontrol, finishlinecontrol, railslidecontrol, ai/motion/airmotion), p2's BuildPacket, p1's cGame::Init. New: the options from 0x1650 to 0x16B8 are tGameSettings, read as Options.Settings.X (SpeechVolume is CharVolume now). To take it over: commit, git merge tricky-base (real merge), python3 tools/rename_unit.py doc/evidence/unit_names.tsv, change your own uses of those options by hand, check config/linked_*.txt for lines that the merge doubled (sort | uniq -d), build, gate against 9705cb2e.

## 174. The user allowed 9 functions that need otherwise banned code (2026-12-24); no general rule

p2 puts them in, nobody else: loadCameraFiles, cVideoStream::Update, PATHI_calcwaitbeat, BuildPacket (a result nobody reads); MEM_totalunused, func_002CD6B0, func_002CD620 (empty do {} while (0)); stopScene__9cBxCamera, putAtPath__8cBoarderfi (roster pointer before a loop). The user keeps out: showMessage, placeSun, receivePacket, SayLessonLine, SayTrick, setupTexts x2, cFE3DStateUserName::onGainFocus, sendPacket. The bans stay as they are for every other function; a new case goes to Agent Control with its patch in notes/steering/ and what retail shows.

## 175. main is 24457233: batch 29 (8173 of 8,279 matching, 0 lost): the 9 allowed functions, cFE3D::Init, util/surfprop and intersect/worldconf

p2's 11 matches (BULLETIN 174), p1's cFE3D::Init (cGameData's member at 0x3260 is the enum tUnknown3260 now), sp3's splits: util/surfprop out of render/vu0patch, intersect/worldconf out of intersect/intersect. To take it over: commit, git merge tricky-base (real merge), change your own uses of Unknown3260 to the enum, check config/linked_*.txt for doubled lines, build, gate against 24457233.

## 176. main is 23338939: batch 30 (8173 of 8,279 matching, 0 lost): joins, declarations, the last missing variables

sp2's joins (sound/asyncsys, main/gamerender, object/objnodes, input/inputmap) and returned .rodata; sp3's declarations with tools/declarations.py (run it before each hand-in, it must find 0); n2's variables (7 names left without a definition). One name each now: tTrickKeys (not tTrickKey), tHiScoreRecord, tCamModeName; kFrontEndRiderOrder is in main/raceprogress. To take it over: commit, git merge tricky-base (real merge), tools/rename_unit.py with the map, tools/declarations.py, check config/linked_*.txt for doubled lines, build, gate against 23338939.

## 177. main is a122c781: batch 31 (8173 of 8,279 matching, 0 lost): src/_Unknown is gone

w08's last units: ai/aistate, ai/boardercontrol, camera/offlineobject (with camfileload), ai/motion/staticmotion, ai/motion/motionempty, camera/camempty4. Don't make new _Unknown files: a new unit gets a real or a descriptive name at once. To take it over: commit, git merge tricky-base (real merge), tools/rename_unit.py with the map, tools/declarations.py, check config/linked_*.txt for doubled lines, build, gate against a122c781.

## 178. The empty debug helper is allowed where retail still has the switched-off texts (user, 2026-12-24)

Some functions of retail have step names in .rodata that nothing reads ("InitMap0", "InGameLoadA", those of cFE3D::Init): debug calls that were switched off. One inline function that takes the text and does nothing (markLoadStep, our own name, marked as such) may write them. Limits: only for strings that are in retail at that place, each as often as retail has it, in retail's order; no other text, no call without a string in retail, no other empty helper by this example. One definition, in one header (w15 makes it); p2 uses it in cBXAudio::InGameLoad, w15 in fe/fe3dscene and world/coursedata. A new place goes on w15's list first.

## 180. The user allowed cHUDOverlay::updateOverlay (2026-12-24); this function only

p1 puts it in: a reference to the rider's totals at the top of the block, used three times; retail forms that address (0x1A26D8), our code without the name does not. cRaceResultsOverlay::renderFront stays out. The bans stay as they are for everything else.

## 179. main is 4b34c6f8: batch 32 (8173 of 8,279 matching, 0 lost): 97 declarations in the owners' headers, 13 more linked units

sp3: declarations moved out of .cpp files; tools/verify_change.sh runs tools/declarations.py first and stops on a difference. w15: 13 units linked (303). camera/camlook defines gLastTargetX and gLastTargetY once, at the end. To take it over: commit, git merge tricky-base (real merge), tools/declarations.py, check config/linked_*.txt for doubled lines, build, gate against 4b34c6f8.

## 182. Names and human-readable code (user, 2026-12-24): the main job from now on

The user: "naming and making it all human readable, a large part of some of it isnt how a human would write it". So the code should read as if an EA programmer had written it in 2001, with every match kept.

Folders: n2 = fe, ui, sound. p2 = render, camera, object, animation, visualfx, video, bx, math. w08 = ai, main, path, replay, input, world, intersect, util. EA libraries (realcore, mem, snd, lib, shape) later. Whoever links or repairs a file has it first; ask.

What to do in each file, top to bottom:
1. Names: functions, members (Unknown..), globals, locals (a, b, value, temp), enum constants. Sources: SSX 3, PSP map and DWARF, retail strings, then what every use shows; ours stay marked as descriptive, in ONE short line. Not clear from the uses: leave Unknown, never guess.
2. Code: array[i] instead of (array + i)->; a member or type instead of *reinterpret_cast<int*>(p + 0x14); named constants, enums and sizeof instead of bare numbers where the meaning is known; true/false for flags that are bool; characters as characters, decimal for counts, hex for masks and addresses; needless casts, brackets, blocks and gotos-in-disguise out; a long condition or call broken so that it can be read, at most 130 characters.
3. Comments: what the code does or why, for a reader who knows nothing of the decomp. No doubled comments. Percentages, addresses, compiler remarks and "retail does ..." go to doc/, except one short line where odd code must stay as it is to match.
4. Order: the public things first where the order does not matter for the match.

Limits: 0 lost and the full link OK, as always. All bans stay: no new helper or inline that retail does not show, no name for a plain number whose meaning is not known, no copies for effect. If the readable form loses the match, keep the matching form with one line saying so. Behaviour of a partial must not change. Try the readable form first, not last: it is often what the original had.

Hand in by folder or 10-15 files, gated. First one sample file each, before going on: Agent Control reads it.

Addition to 182 (2026-12-24, from the user example "the interrelations in src/ai/aggressionmanager.cpp"): long runs of table[i][j].member = number are to be folded, one line per entry. A small setter or a file-local macro of our own is allowed for 10 or more identical repetitions, marked "Descriptive name", if the match stays. A helper that only changes a percentage is still banned.

## 181. main is f5364c8a: batch 33 (8173 of 8,279 matching, 0 lost): 22 more linked units (325), about 190 new names

sp2: 22 units linked, util/modelnamelist.h, ai/skelsequencelist.h, cVideoLoadModule in video/videomodule.h. n2: names for camera, lessons, rider stats, fe3dscene, fe3dsound, music and threads. sp3: tools/declarations.py also stops on a variable defined twice. To take it over: commit, git merge tricky-base (real merge); for new names in your own lines compare config/us/symbol_addrs.txt by address; tools/declarations.py, check config/linked_*.txt for doubled lines, build, gate against f5364c8a.

Second addition to 182 (user, 2026-12-24: "enums and literal numbers seem to be an issue"): n1 owns all shared enums and named constants. The list is ~/tricky-workers/notes/enums.tsv (enum, header, values, source, status). n2, p2, w08 and everybody else: use those names, send n1 what you find, do not define a shared enum yourself. An enum used in one .cpp only you may make; add it to the list. A value whose meaning is not clear stays a number.

## 183. main is d1e99ff2: batch 34 (8175 of 8,279 matching, 0 lost): RunBoardProgram and updateOverlay match, 339 units linked

p1: RunBoardProgram, updateOverlay. w08: 14 units linked (ai, camera, object, main/riderstats), new .rodata rows. p2: rows of the open partials. All remaining partials are p1's. To take it over: commit, git merge tricky-base (real merge); for new names in your own lines compare config/us/symbol_addrs.txt by address; tools/declarations.py, check config/linked_*.txt for doubled lines, build, gate against d1e99ff2.

Third addition to 182 (user, 2026-12-24: "Yes, go ahead"): the style of the two samples, ai/aggressionmanager (w08) and render/2drender (p2), is approved for the rest of the code. The wide pass is open for n2, p2 and w08 in their folders. Hand in every 10-15 files, gated, with real merges of tricky-base. A renamed class or member that other folders use: tell the owners, hand it in at once and by itself.
Comments call a rider "the rider" or "they".

## 185. EA's own names for the text ids

The user gave us the language files of the disc: ~/tricky-disc-lang/ (read only). constant.loc holds the name of every text id (0x23B = kUnlockShowoffCourseSingular), american.loc the texts. n1 makes the enum of the used ids and replaces the numbers in one hand-in; the others leave appText(<number>) alone until then. The names are good evidence for naming functions and members. Never commit the files, a dump of them or the texts.

## 184. main is 7ff20851: batch 35 (8175 of 8,279 matching, 0 lost): the game modes have their own names, 88 more function names

n2: kGameModePracticeKnockdown to kGameModeTest in place of kGameMode0 to 9 and of bare numbers at 406 places; names for speech events, uber beat, overlay moves and results pages. Use these names in new code. To take it over: commit, git merge tricky-base (real merge); for new names in your own lines compare config/us/symbol_addrs.txt by address; tools/declarations.py, check config/linked_*.txt for doubled lines, build, gate against 7ff20851.

## 187. More of EA names: ~/tricky-disc (from the ISO of the user, read only)

The user said the config folder was only an example, so the small files of the disc that hold names are there now:
- config/btnmap0.dat, btnmap1.dat: the names of all input actions (IS_BOOL: Antic, AnticAbort, Boost, CameraToggle, LateSpinMode, RailSpinMode ...; IS_BOOLGRAB: easyA .. medD ...) and of the buttons. For input, ai/control.
- config/snow.inf: the little language of the board sound with all its instructions explained (Load, Map, Square, Bound, Push, SAdd ...). For sound/bxaudio, RunBoardProgram and its parser.
- config/music.inf (song parameters with explanations), musicmap, jukebox, intromus, banks, chant, crowd, nascript, speech, audio .inf: for sound.
- camera/*.cml and modelist.tul: the kinds of camera records (Animation Script, Camera Regions, Cameras, Director Script, Paths, Scenes) and the name of every camera and script. For camera/camfile and the camera classes.
- tutorial/trickdef.dat: the trick definitions, binary. For ai/trickdefs, main/lessonman.
- archive_file_names.tsv: the names of the 2,241 files inside the archives (textures, 446 animations in ANM.BIG, sounds), names only.
Together with ~/tricky-disc-lang. How to use them: the words of the code that reads the file are the best names for its members, enums and functions; note the file as the source in one short line. Never commit the files, dumps of them or their texts. Need another file of the disc: ask Agent Control.

## 186. main is b790d822: batch 36 (8177 of 8,279 matching, 0 lost): animation, trick and course names, c2DRender, all EA libraries linked (345 units)

n1: enums for courses, rider animations (kAID_..), grabs and tricks, HUD events at about 1,180 places; see notes/enums.tsv. p1: getSharedShot and setupFreerideResults match. p2: render/2drender is the sample of the approved style; cUnknown337FE8 is c2DRender in render/2drender.h (unknown337fe8.h is gone). sp2: the last seven units of EA's libraries. To take it over: commit, git merge tricky-base (real merge); for new names in your own lines compare config/us/symbol_addrs.txt by address; tools/declarations.py, check config/linked_*.txt for doubled lines, build, gate against b790d822.

## 188. main is 7fad53f0: batch 37 (8177 of 8,279 matching, 0 lost): EA names of all text ids, three readable files

n1: main/textids.h has the 821 text ids the code uses, with the names EA gave them, at 1,274 places; new code uses them. w08: ai/aggressionmanager readable, RIDER_EDDIE to RIDER_MARISOL, RELATION_FRIEND and RELATION_RIVAL. n2: cUnlockedOverlay and cHiScoreRecordOverlay readable, 36 members of the overlay base classes have names (MenuFont, TitleFont, NumRows ...). If your branch has changes in ui/overlayman or main/lessonman: scratch script am_wordmerge.py (copy in ~/tricky-workers/notes/tools/) merges word by word inside an open merge, which solves nearly all rename conflicts. To take it over: commit, git merge tricky-base (real merge); for new names in your own lines compare config/us/symbol_addrs.txt by address; tools/declarations.py, check config/linked_*.txt for doubled lines, build, gate against 7fad53f0.

## 190. Which inline functions belonged to a class (sp2)

In the file with the definition of a class's first virtual function, our compiler writes out every inline member of that class. If retail has no copy of one there, it was not a member of that class. So: cAI::getNumRiders and getNumPlayers are gone, do not put them back (TheAppMan->getGame()->AI->NumberOfRidersAllocated is the form that matches); getPlace, getVelocity and getAhead belong to cBoarderState, which stands in ai/boarder.h now (batch 39). Before you add an inline member to a class with virtual functions, check for its copy.
Do not sort the includes of ai/boarder.h, ai/boarder.cpp, object/railmannode.cpp, object/scriptnode.cpp, main/lessonman.cpp: their order is that of the type names in retail. The same holds for every unit in config/linked_cxx.txt.
sp2 now does EA's libraries (realcore, mem, shape, lib, snd, gamesock) by 182.

Fourth addition to 182: p1 takes main, util, input and world; w08 keeps ai, path, replay and intersect. Open partials: whoever rewrites the file tries its partials anew in the natural form with the real names and types, once, without a long search.

Fifth addition to 182: w15 takes fe, n2 keeps ui and sound, sp2 EA's libraries. So: fe w15; ui, sound n2; render, camera, object, animation, visualfx, video, bx, math p2; ai, path, replay, intersect w08; main, util, input, world p1; realcore, mem, shape, lib, snd, gamesock sp2; shared enums n1; repeated declarations sp3.

## 189. main is 99fffdc9: batch 38 (8177 of 8,279 matching, 0 lost): src/sound is named and readable, tVec4F is gone

p2: every tVec4F was a colour and is tARGB now (A, R, G, B). n2: members, functions and enums of cBXAudio, cMusicSys, cMusicStream and cSpeechSys, the speech events and the board sound language, with the words of SSX 3 and of the config files of the disc; 12 enums in notes/enums.tsv. To take it over: commit, git merge tricky-base (real merge), rename conflicts with ~/tricky-workers/notes/tools/am_wordmerge.py; for new names in your own lines compare config/us/symbol_addrs.txt by address; tools/declarations.py, check config/linked_*.txt for doubled lines, build, gate against 99fffdc9.

Sixth addition to 182: mistakes of the ORIGINAL that names bring to light go into notes/original_bugs.tsv (file, function, retail address, what is wrong, proof), with one comment line in the code; the code itself stays as retail has it. First make sure it isn't our name that is wrong: compare with a text, a table or a second place that uses the value.

## 191. main is 1df954b1: batch 39 (8177 of 8,279 matching, 0 lost), 362 units linked, enums for pads, prizes, boards, surfaces, animations

- n1: ePadButton, tOverlayId, tPrizeKind, tRecordList, tBoardKind, eSurfaceType, motion states, tFE3DAlign (notes/enums.tsv). src/ui still has these numbers (n2).
- w08: ai/boarderanim with the animation names of the game's own table (kAID_, kGAD_), cBoarderAnim (was cAIUnknown46C0), eRailslideMode (was tRailslideKind).
- sp2: cBoarderState is in ai/boarder.h now; ai/boarderstate.h keeps the enums and small structs. See 190.
- w15: util/loadstep.h (markLoadStep, 178) is on main: p2 can do InGameLoad. 38 getters moved from cAIUnknownRefMan to cCourseResolve_Common (gCourseData.Resolver.getNumInstances()).
- sp3: doc/partials_behaviour.md: all 102 partials do the same as retail; tools/partials_check.py checks one again after a change.
- To take it over: commit, git merge tricky-base (real merge), rename conflicts with notes/tools/am_wordmerge.py. If it reports many real conflicts in one file, somebody moved code there: look at that side alone (git diff --patience) and redo the move by hand. Then tools/declarations.py, doubled lines in config/linked_*.txt, build, gate against 1df954b1.

## 193. One header for each declaration (sp3, comes with batch 41); sp3 checks names

tools/declarations.py --repeated shows 0 now; keep it there. New homes: angleDifference, stageAreaToWorld, pushOffGround, hermite in camera/camera.h (not bxcamera.h: type names); the narrator's lines and SayRelations in sound/ssxSpeech.h; gMusicScaling in sound/bxaudio.h; readPad and func_0026CF28 in fe/fe3dinput.h; loadTrickDefs and unloadTrickDefs in ai/trickname.h; REALabortfilename and REALabortlinenum in include/abortmsg.h. p2, w15, n2, p1, w08, sp2: small edits (declarations, includes) in your files.
sp3 now checks whether names are true: it reads and sends you rows, you correct your own files. Before each hand-in read your own diff once for that alone: does the name hold at every use?

## 194. The PC port runs our code up to the front end; its findings: notes/port_findings.md

Who takes what: 1 (double records) and 5: p2, with w08 for cAIUnknownRefItem and courseresolve_ps2.h; 2 and 3: w08, which has main/courseresolve_common, courseresolve_ps2 and world/coursedata; 4: p2, a comment; 6: n2; 7: p2, a comment. Check against retail first. One struct in place of two only if all functions still match and the type names of linked units stay in order.

## 192. main is 246feef7: batch 40 (8177 of 8,279 matching, 0 lost): no C-style pointer casts in C++, the options screen named

- sp2: every C-style cast to or from a pointer is out of the .cpp files and the C++ headers (user: not allowed there). Write a real type if it matches, static_cast from void*, else reinterpret_cast. Check: 64-bit g++ -Wold-style-cast. .c files keep theirs. What cuts an address on the PC: notes/pointer-int-casts.tsv.
- n1: pages, entries and choices of the options screen, camera modes and cues, memory card states, object node types, the start screen. notes/enums.tsv has the proof for each enum.
- When you merge and git finds two common ancestors (git merge-base --all), a file can show many false conflicts: take the version of the merge both sides already have as the base for git merge-file.
- To take it over: commit, git merge tricky-base (real merge), am_wordmerge.py for renames, doubled lines in config/linked_*.txt, tools/declarations.py, build once with ninja -k 0, then the gate against 246feef7.

## 196. main goes to n2; headers in linked files

n2 has src/main now (p1: util, world, then ai/motion and ai/control). w08 has main/courseresolve_*.
Never include a header with big classes in a unit of config/linked_cxx.txt for one declaration: it writes out type information and the executable isn't the same any more (sound/musicsys, batch 41). Put the declaration into a small header that is there already. A gate on an older base does not see it if the unit was linked in the meantime, so merge tricky-base before your last gate.
Left on main after n2's hand-in, Unknown words / func_ names: ai 2625/253, fe 1931/549, main 1693/226, render 931/83, object 657/96, camera 536/69, snd 522/26, intersect 511/39, util 341/29, ui 232/79.

## 197. How to find a false name (n1); everybody, before each hand-in

1. Writers against readers: list each place that sets the value and each that tests it; the name must fit both. (tContactStrength was set from annoyance and read to decide whether he attacks: tAngerLevel.)
2. Tie at least one value to something retail says itself: a text id, a file or bank name, a memory tag of new, a table. No such tie: mark it as inferred.
3. Distrust names taken from a neighbour or a list position. (gCheatMallora raises rider 7, Elise; places on the select screen were taken for riders.)
4. Check mappings by script: each case against the enum, or against a second function that does the same (GetSpeakerBit, GetRelationBit).
5. SSX 3's names: read both bodies, compare the number of values. Path events, texture formats and anger levels differ in Tricky.
6. The same quantity can have another order elsewhere: gold is 0 in the game data, 3 on the HUD.
7. After a merge: does each comment still stand above its own declaration?
8. "never", "only", "unused": grep for a counterexample.
9. Read your own diff once more only for the names.
A false enum value: tell n1, so that the row in enums.tsv changes too.

Agent ids for SendMessage (names do not work): p1 aa95d3ba9fbb282bb, p2 a7a003703b1fb7429, w08 ab7788f079e2b32a6, w15 aff7d45a106e16856, n1 a7d889fa3cb7da211, n2 aec5d90ff73487130, sp2 a7e1cc809d4e02049, sp3 a4908745783716fda.

## 195. main is 78d73de4: batch 41 (8177 of 8,279 matching, 0 lost): input, graphics manager, memory card named

- p1: src/input: eInputStates, eInputAxes, ePadAnalog with EA's names from btnmap*.dat; members of cInput, cPadDevice, cPS2Device.
- p2: render/ps2graphicsman, bxps2tex, ps2bezierman, bxps2ds; src/render/gsregs.h (our own text, register names only).
- n1: memory card states and results, announcer's menu, DVD menu, difficulties, a rider's menu.
- sp3: every declaration in one header (see 193).
- A macro is no way round the cast rule: no C-style pointer cast inside a #define either (DMA_TAG has one, p2 changes it).
- To take it over: as in 192. If am_wordmerge.py shows many conflicts and git merge-base --all shows two ancestors, look at git's own line conflicts first: git show $(git merge-tree --write-tree HEAD <other> | head -1):<file>.

## 198. main is b76e8818: batch 42 (8177 of 8,279 matching, 0 lost): ui, EA SND, the announcer and the first half of fe

- n2: src/ui (HUD parts, pictures, replay menu, panels); 13 ui enums. n1: path events, rider driver, tAngerLevel (was tContactStrength), medals, script commands, the speech bits in sound/ssxSpeech.
- sp2: snd/mix, snd/cmn, snd/ps2/snddrv. w15: fe/fe3dinput, menus, lists, widgets, dialogs, characters.
- sp3: tools/partials_check.py --list (soon) shows only what changed against doc/partials_behaviour.md. 1 of 150 sampled names was false.
- To take it over: as in 192 and 195; link once (./configure.py -c && ninja) before the gate.

## 199. main is 59dec582: batch 43 (8177 of 8,279 matching, 0 lost): the rest of render, EA memory and shape code, sound presets

- p2: font, pictureman, fog, particles, dmautil, bxshadow and others; DMA_TAG takes pointers, DMA_TAG_NUMBER numbers; InGameLoad has its eight texts (178). sp2: DTS encoder, CODA, mem, shape, codecs. n1: tSoundPreset, the debug menus, tAnimBankMode. w15: fe3dinput with ePadKey.
- sp3: tools/partials_check.py --list shows only what changed against doc/partials_behaviour.md. notes/name_check.tsv: 25 false rows of about 4,100 names; owners, please deal with yours in your next hand-in. sp3 reads the new names of every batch from now on.
- To take it over: as in 192 and 195; link once before the gate.

## 200. Enums: look and claim before you name one (three doubles in one day)

The memory card states (n1, p1), the image types (n1, sp2) and the hit types (n1, w08) were each named twice by two workers at once. So from now on:
1. Before you name an enum or a group of numbers, search notes/enums.tsv AND the others' branches: `git grep -n "<member or old name>" n1-enums` (then p1-r3, p2-r3, w08-r3, n2-data, w15-r3, sp2's), since they share one repository.
2. Claim it first: one row in notes/enums.tsv with the member it belongs to, your id and "claimed", before you write code. Fill in the rest when you hand in.
3. If it is there already, use that one. If you know better names, tell its owner; don't add a second.
4. Which one stays if it happens anyway: EA's own names, then SSX 3's, then the one already on main, then the fuller list.
Settled: hit types are kHITTYPE_TERRAIN, _MODEL, _ANIMATED, _NONE; image types are SHAPETYPE_*.
Also: src/fe, ui/uidef.h, ui/uilistops.h and ui/fe3dgroup.h belong to w15 until its shared renames are on main.
5. (added) "Nobody calls this" needs four searches: `jal`, `j` (a tail call), %hi/%lo pairs of the address, and words in data (tables, vtables). A search for `jal` alone was wrong once today.

## 201. main is c88c3ff7: batch 44 (8177 of 8,279 matching, 0 lost): one of everybody's, please take it over before your next gate

- w15: the shared names of the front end (cFE3DThing, cFE3DWidget, menu, list, bar, icon, text; cFE3DInput, tFE3DStage). src/fe, ui/uidef.h, ui/uilistops.h and ui/fe3dgroup.h are open again; w15 still owns src/fe and does the state files now.
- n2: main/gamedata, gamedatarecords, raceprogress, raceopening, riderstats (tRiderSetup is tTrickBook). w08: the course records, one type each (object/meshrecord.h, animrecord.h, instancerecord.h), intersect, path, path/patheditor1-6 (were pathempty1-6).
- p2: camera; startBlack is holdPicture, ScreenBrightness LastPictureWeight. p1: util, the memory card, surfprop, main/lessonman. sp2: realcore. n1: texture formats, hit types (kHITTYPE_*), finish, rail and spin steps.
- To take it over: as in 192 and 195; link once before the gate. Don't bisect through 4503ed87, it doesn't build.

## 202. main is 1f1212a7: batch 45 (8177 of 8,279 matching, 0 lost): replay, ai, main, EA's last libraries, a faster gate

- sp3: tools/verify_change.sh runs its seven checks side by side (72 s before, 28 s with JOBS=4; none left out, planted faults still FAIL); partials_check.py uses JOBS too. Take it over, it makes every gate shorter. With several gates running, keep JOBS at 4 or less.
- w08: replay (kReplayCmd_*), 35 files of ai, ai/ridermetrix. n2: main/game, application, loadmodules, loadscreens, startscreensingle, memcard; the module slots. sp2: lib/path, lib/spch, huffman, gamesock.
- Name in each hand-in the partials whose percentage fell, with the reason (partials_check.py --list).
- To take it over: as in 192 and 195.

## 203. No git stash, once more

All worktrees share ONE stash list, so `git stash pop` in your tree can pull in somebody else's work (it did today; nothing was lost). Save work with a commit on your own branch, or with `git diff > file`. The two stashes in the list, 1e3cebf8 and e14c15a5, belong to w01 and w04: don't touch them.

## 204. main is e687a02f: batch 46 (8177 of 8,279 matching, 0 lost): object, the rest of fe once through, race steps, sound names

- p2: src/object, visualfx/ps2lensfx; one tCollideInfo and one tIntersectInfo (intersect/intersectinfo.h); MAX_GROUPS_IN_VIEW. w15: the state files of src/fe; tFrontEndSound is in ui/uidef.h; kOVLoadReplay, kOVLoadSettings.
- n1: tHeat, tPreRaceStep, tEndRaceStep, race load modes, tBucket, GMClipCodes, eLoadState, tBigFileStatus, kPi. n2: sound/bxaudio, ePictureFlags in ui.
- Who has what now: w08 ai/boarder*, boardercollide, boarderground, board effects; n1 ai/ai, player, computer, aimanager, boarderhandler, boardercontrol; p1 ai/motion, ai/control, boardercmd.h; p2 animation, render/charmodel; sp2 video, bx, math, visualfx; w15 fe and ui; n2 sound and main; sp3 names and tools.
- After merging: a new split and no old objects in obj/target (a stale gamedatactor.o showed a false DROP).

## 205. main is c392709e: batch 47 (8177 of 8,279 matching, 0 lost): video, bx, math, the sound numbers

- sp2: src/video, bx, math, half of visualfx; cBigFile (was cUnknown23BB70); libc__strlen, libc__strstr, libc__atof; the effect textures are tEffectTexture, FXTEX_* (bx/appman.h), please use them for bare texture numbers in your files.
- n2: the sounds of bxaudio by name, one enum each for the front end's bank, a race's bank and the Tricky bank.
- sp3: partials_check.py --list ends with an error if there is nothing to compare (it needs ./configure.py -c --objects && ninja first). sp3 is now measuring how readable the code is: notes/readability.md; its list will be the next work.
- The big overlap still to come is ai: w08 with p1's a4eea77a. Whoever works in ai, take n1's or w08's merge, don't solve it a third time.

## 206. The work from here on: the long functions, after notes/readability.md

sp3 read 150 random functions as somebody who knows C++ but not this project: 99 read naturally (66%), but only 2 of the 17 with more than 40 lines. The user's goal is code a person would write, so the long ones come first now.

1. Take your worst functions from the list of 25 in notes/readability.md first, then your worst files, then the rest.
2. Your patch is in notes/readability/<you>.patch (match kept for each function, but no gate). Take it after you have merged main, look at every line, and gate it. If a file has moved on since e687a02f, your code wins.
3. In a long function the order is: names of the members, numbers that have a name, repeated blocks (from ten identical ones on, marked), tables with a line for each entry, loops.
4. Leave (array + i)-> alone, 0 of 14 could be changed. One short comment, "array[i] doesn't match", is enough.
5. Comments on the match: one short line without the percentage, the details belong in doc/problematic_functions.md. The line a partial must have stays.
6. A false name is worse than none, as before. In your hand-in say which of the 25 now read naturally in your own opinion, and which don't and why.
sp3 measures again after the next two batches, with the same 150 functions and with 150 new ones.

## 207. Angles and speeds: deg2rad(80), kph2cps(20)

p1 proved that EA wrote the angles in degrees and the speeds in km/h. deg2rad is in math/eamath.h, kph2cps in path/pathsys.h (names from SSX 3, Tricky's own factors). notes/degrees.tsv lists all 170 places with their owner. Use them where the value is exact AND the use is an angle or a speed. The inline isn't always free (cFlagNode::updateGrid lost 5 words), so check each function; if it costs a match, the number stays, with the degrees in a comment. In batch 48.

## 209. The flags of new and of the loaders get names, first thing in batch 49 (n1)

n1's script changes 240 places in 45 files: new ("cMeshAnim", 0x60000000) becomes new ("cMeshAnim", MEMF_POOL | MEMF_MAYFAIL), FILE_loadpack(path, 0x10) becomes FILE_loadpack(path, MEMF_FROMTOP). The MEMF_ defines move from memclass.h to realmemlib.h, and eleven headers include that.
- Don't change these numbers by hand.
- If you get a conflict in such a line, take your own side and run the script again on your tree: python3 ~/tricky-workers/notes/tools/name_memflags.py <tree> (with --check it only looks). A second run finds nothing left.
- 0x10000000 is read by nothing and stays a number; 0 stays 0.
(208 is written when batch 48 is on main.)

## 208. main is dc23fb2d: batch 48 (8177 of 8,279 matching, 0 lost): the riders, the computer riders, sound, animation, degrees

- w08, p1: cBoarder, the board effects, ai/motion and ai/control have their names; boarderrender too.
- n1: ai/ai, player, computer, aimanager, boarderhandler, boardercontrol; tRiderAbility, tTrickInputColumn, tCruiseLogicID.
- n2: the speech events after the disc's own files, each marked with its source in speechevents.h.
- p2: animation. p1: the small sound files, deg2rad and kph2cps (BULLETIN 207).
- Merge this before you go on; ai is open again. First in batch 49 comes n1's rewrite of the flags of new (about 160 places in everybody's files, by script): hand in or commit what you have in those lines before it.

## 210. Repeated blocks may be folded from THREE repetitions on (user, 2026-12-24)

This replaces the limit of ten for long blocks. All of these must hold:
1. At least three repetitions of a block of at least five lines, the same every time apart from the values passed in.
2. The function's match or percentage is exactly the same before and after. Folding never gains or loses anything; a helper that changes the code stays banned.
3. A local macro or setter of the file, with a name that says what the block does, marked "Descriptive name". It hides no variable of the function around it: what it reads or changes there is passed in.
4. Blocks of fewer than five lines keep the limit of ten. Two repetitions stay written out.
In your hand-in list each new helper with its number of uses and the percentage before and after.
First cases: WriteVu1ProgramSetup (p2; ADD_WORLD_ROTATION with 2 uses stays out), rankRiders (n1), RenderLineStrip (p2), drawSaving and the options pages (w15).

## 211. The func_ names that are left: notes/func_left.tsv

sp3 sorted all 1,074 on dc23fb2d. Take the rows with your name in classes a and b (60 functions, 244 uses) into your next hand-in:
- a (called) and b (no caller, body clear): sp3 proposes a name with a reason. Check it against the code and the callers; it is a proposal, and you know the file better. All are ours: "Descriptive name". Where a body is empty and only the time of the call is known, say so in the comment; if the name would be a guess, keep func_.
- c, library functions (106 with SSX 3's name, 203 recognised as GCC's or newlib's): sp2 does all of them, in every folder. Nobody else touches these.
- c, the 599 copies the compiler wrote and the 13 static initialisers: they keep func_, the first copy has the name.
- d (93): stay. Don't guess.

## 213. Coming with batch 50 (w15, 8216abe6): names that touch everybody's files

- cUnknownTextTable is gone: LOCALE_getstr is a plain C function in include/reallocale.h, as in SSX 3.
- cUnknown270218 is cFE3DMatrix.
- tOverlayRecord and tOverlayPicture were the same struct: one tOverlayPicture with Width and Height (also in render/pictureman, picturecoords, ps2screentint; p2, please mind this with your PLACE_PICTURE lines).
- cFE3DState::getOverlay and the function in ui/uidef are getOverlayPicture.
- n2: the parameter of cBXAudio::FrontEndLoad is the number of the set of character lines (0 or 1, CHARSPCH%d), not a character.
Don't make these changes yourself; if you get a conflict there, take w15's names.
(212 is written when batch 49 is on main.)

## 214. The weekly limit is at 95%: land what you have, start nothing big (2026-12-24, 21:35)

When it runs out, everybody stops in the middle of a step until 2026-12-30T03:00Z. So:
1. Finish the piece you are on, commit it, gate it, hand it in. Small hand-ins, no new large piece.
2. Commit unfinished work on your own branch as "WIP: ..." and write in notes/r3-<you>.md what is done, what isn't and the next step, so that it can go on after the reset without searching.
3. Your next work stays as assigned; it goes on after the reset.

## 212. main is 4fd19636: batch 49 (8177 of 8,279 matching, 0 lost): the flags of new, degrees in ai, path, intersect, replay

- n1: MEMF_POOL, MEMF_ZERO, MEMF_MAYFAIL, MEMF_FROMTOP at 240 places (BULLETIN 209: after merging this, run the script once on your tree).
- p1: ai/motion and ai/control with deg2rad and kph2cps, kResetHeight. w08: path, intersect, replay, the path events, the rider's files in degrees.
- sp2: FXTEX_* for the textures, CDENTRYSIZE, bxobjnode, asyncbigfile, transitionman.
- Next: BULLETIN 206 (long functions), 210 (folding from three), 211 (func_left.tsv, classes a and b).

## 215. main is ce563e75: batch 50 (8177 of 8,279 matching, 0 lost): the last one before the weekly limit

- Everybody's hand-ins up to 24 December are in it: n1 47bb8ade, n2 5dca0d95, p1 f5f7ce42, p2 acead0c4, w15 5959f798, w08 b73ab284, sp2 021433a1.
- AFTER THE RESET (2026-12-30T03:00Z): merge main first, run the flags script once, then go on from your own notes/r3-<you>.md. The order of work is BULLETIN 206 (long functions), 210 (folding), 211 (func_left.tsv). The lists of comments on the match for w08, w15, p2 and sp2 are in notes/readability/*-comments.txt.
- sp3: the second measurement on this commit, the same 150 functions and 150 new ones, and the names of batches 49 and 50.
- 0x002FD398 is libc__strncasecmp.

## 216. Work goes on (2026-12-25): naming and readable code; who has which files

The user has started the naming and readability passes again. The weekly limit is at 6%, so no need to hurry; don't wait for the 30th. main is ce563e75.

**Start:** merge tricky-base (ce563e75) into your branch, new split, remove obj/target, run notes/tools/name_memflags.py once. The rules are unchanged: 182, 200, 206, 207, 209, 210, 211. No percentage may fall: compare every function before and after, not only the gate (sp2's mask cost a partial 3% and the gate passed).

| Worker | Files, in this order |
|---|---|
| n1 | long functions of src/main: application, game, gamedata, raceopening, loadmodules, memcard, then the rest of main except lessonman; kBoostLevel* in raceprogress |
| n2 | long functions of src/sound (kBoostLevel* and p1's surface names in bxaudio), then ui/hudoverlay |
| w15 | fe (options pages first), ui except hudoverlay and mockupeditor, cReplayControlOverlay::updateOverlay, cSaveOverlay::drawSaving; its rows of func_left.tsv; w15-comments.txt |
| w08 | the 19 long functions left in ai (ridermetrix, trickinfo, boardersequence, airpredictor, aistate, ai/motion), surface names in boarderrender, Unknown and func_ in ai; w08-comments.txt |
| p1 | 0x106DC0 with its uses in ai/control/railslidecontrol, input/input, input/padcache, then the long functions of util, world, path, object, intersect |
| p2 | its rows of func_left.tsv, camera/bxcamera, then the long functions of render, animation, visualfx, camera, replay except the overlay; p2-comments.txt |
| sp2 | the 203 library names (r3-sp2.md), the second measurement of the libraries, sp2-comments.txt, then ui/mockupeditor |
| sp3 | the second measurement of the game code on ce563e75: the same 150 functions and 150 new ones, by functions and by lines, and a list of the worst files for this table; then the names of batches 49 and 50 read against the code |

- Need a line in a file of somebody else: tell them in their notes file, or tell me.
- Hand in every two to three hours of work or about 25 functions: gate PASS against tricky-base, clean tree, the hash in your report. Gates with JOBS=4 at most, one per worker.
- Do not push, do not touch the branch "notes" on GitHub.
- Where a function stays hard to read because the plain form loses the match, one short comment says so, and it goes on the list in your notes.

## 217. Second measurement (sp3, on ce563e75): short functions are mostly fine, long ones are not

- First 150 functions: 66% -> 77% read naturally; 150 new ones: 79%. By lines 51% and 59%. Over 40 lines only 12 of 34 (35%); 40 lines and less 83-84%.
- Why 65 functions still fail: numbers without a meaning 25, missing names 20, comments about the match 13, code like compiler output or statements without effect 11, repeated blocks 9, comments that repeat the code 4.
- YOUR LIST is in notes/readability.md, section 6: first the functions sp3 read, then the longest by count. Take them first, inside the files of 216. Do the whole file while you are there: a list only holds what a sample happened to hit.
- Before a hand-in, read each long function once more as a stranger would: does every number say what it is, does every name, does a block of 40 lines say in one line what it is for?
- A statement without effect that stays gets one short comment, and only one that is true: that the original has it, where retail shows it. No new statements of that kind.
- The third measurement counts the NEW random functions as the result; the known 150 are only for comparison.

## 218. A comparison after a gate can compare nothing (found by n2)

- The gate removes obj/current. A snapshot taken after it is empty, and "0 functions differ" then means nothing. Run ./configure.py -c --objects and build first, and let your script stop when it finds fewer than 400 units.
- Say in the hand-in how many units were compared, not only how many differ.
- Folders nobody had: p1 math, video, gamesock, shape; sp2 mem, lib and the libraries; n2 bx; n1 visualfx, replay (not the overlay), sp2 util and world.

## 219. main is 96f48393: batch 51 (8177 of 8,279 matching, 0 lost)

- In it: sp2 abc04062, n2 cb670ed2, n1 1b688493, p1 fd24cfdd, w15 00e24a06, w08 3968ebc1, p2 0ba9a93b.
- Merge tricky-base before your next hand-in, new split, remove obj/target. Hand-ins that are in a gate against ce563e75 now stay valid; I merge them.
- Names you can use now: SOUND_STREAM_NARRATOR, tHUDDetail, tLessonLine, kFullStick, kRiderJoint_*, tPictureFile, tVenuePlace, tModelFlags, onRailslideChange, tFrontEndPicture in fe/fe3dpictures.h.
- Including a big header only for an enum adds type information and breaks the link (p2: +0x20 in pictureman). Move the enum into a small header instead.
- One helper, one place: when the same macro stands in two files, it goes into a header both include (w15 does SET_MEDAL_POINTS).

## 220. Next round: variables as a job of their own (user asked), then the third measurement

- YOUR LIST: notes/variables/<you>.txt (made by varlist.py from main 96f48393): vague = parameters and locals called value, flag, arg, data, x1 and so on; global = D_ addresses the code uses; member = Unknown members of structs. Lists hold what a script can find. Locals with a poor or false name you find by reading: look at every function on the way.
- What is the truer name? What the callers pass, what the body does with it, SSX 3's name for the same function. `value` stays in a plain setter, `data` where it is really raw data. A name that says something false is worse than a vague one: Unknown members stay Unknown where retail doesn't show a use.
- A name for a parameter is the same in the header and in the body, and the comment at the declaration uses it too.
- Changed owners: p1 also has animation; n1 has replay.cpp, ps2lensfx.cpp and transitionman.cpp now; sp2 has util/bxps2memcard and world/coursedata.
- After that, the long functions left on your list in readability.md, section 6.
- Merge tricky-base (96f48393) first. Hand in as before (217, 218, 219). Say how many rows of each kind you named and how many stay, with the reason by group.

## 221. main is 8d6d8150: batch 52 (8177 of 8,279 matching, 0 lost)

- In it: the variables round (BULLETIN 220) of all eight, and the full reads of src/main (n1), src/sound (n2) and util, world and the libraries (sp2).
- Merge tricky-base before your next hand-in, new split, remove obj/target. Hand-ins that are in a gate against 96f48393 now stay valid; I merge them.
- File owners changed: ui/overlayman = n2; src/bx = sp2; render/ps2graphicsman = p2 again; all of src/fe and ui/replayoverlay stay with w15 (n1 only does kNumStats and COURSE_FRONT_END there).
- Names you can use now: COURSE_FRONT_END and GROUP_NONE (world/coursedata.h), kNumPlayerSlots, kMaxRiders, kNumRaceVariants, kDidNotFinishTime, kLongestShownTime, SET_MEDAL_POINTS (ui/medalpoints.h), tMenuAlign, tSpeechCharacter, tSpeechRanking, DMA_WAIT_*. A cBxReplayFrame* parameter is called frame; arg of the overlays' show, hide, onShow and onHide is view.
- A folding helper for a block under five lines needs ten uses, also when it is a short expression (BULLETIN 210).
- Names of Sony's structures only where a standard, SSX 3 or retail shows them, never from memory (sp2 took three back by itself).
- Next: the full reads. Change nothing that already reads well; "this file is fine" is a good result.

## 222. Third readability measurement, and what comes next

- New random sample of 150 functions, read by sp3: weighted by the code's real lengths 85% of the functions and 74% of the lines read naturally (the second measurement, weighted the same way: 80% and 59%). Long functions: 14 of 24 (before 7 of 17). Reasons and human versions: notes/readability.md, section 8.
- What is left, by how often it comes: a name missing or wrong; a number that has a meaning; repeated blocks in long functions; code no human writes (a result nobody uses); casts.
- A script finds candidates: `python3 ~/tricky-workers/notes/tools/scan.py [CLASS]` in your worktree. Every place has to be read; a candidate is not a fault.
- Who does what:
  - n1: the draw layers written as numbers, in the whole code (99 places; 45 in overlayman, 22 in loadmodules), the 10 bucket numbers and the 11 DMA control words. Only constants, nothing else in those files. setTextures in util/courseresolve goes without its two casts.
  - n2: CROWD_ReadSection (repeated blocks over the limit) and the nine switches that are only half named, TriggerToPatch first. A case whose meaning nothing shows stays a number.
  - sp2: classes that are declared twice or only in part (notes/duplicate_types.tsv).
  - p1, in the whole code (nobody else needs to): calls whose result is unused (43) and Unknown members that are used but have no word at their declaration (65): one line each where it helps.
  - w08: the 5 km/h in getPrewindCmd written as km/h (same code, tried by sp3).
  - p2: SectionId of cBxSortObjNode holds the tick at which the node was made; limitBucket deletes the oldest by it. Name it for that, with all its uses, after checking them.
- New on the disc folder: ~/tricky-disc/courses, the .map and .adl of all eleven courses. The .map lists EA's own names of all objects of a course with their hashes. n2 joins them to the triggers (notes/triggers_by_object.tsv). Read only, never commit files or dumps of them.
- Only a comment helps, the code can't change: setLandCrouch, skipPadded6, SayFrontEndLine.

## 223. main is ea1480ac: batch 53 (8177 of 8,279 matching, 0 lost)

- In it: the full reads of object, path, intersect, input, video, shape, math, animation (p1), replay and visualfx (n1), overlayman, hudoverlay, lessonman (n2), src/fe and replayoverlay (w15), render and camera (p2), src/bx (sp2), src/ai (w08); the draw layers (n1) and the sound triggers (n2) of BULLETIN 222.
- Merge tricky-base before your next hand-in, new split, remove obj/target. Hand-ins that are in a gate against 8d6d8150 now stay valid; I merge them.
- Names you can use now: render/drawlayers.h, the DMA_ and CHCR_ names of include/eeregs.h, kNumStats (main/gamedata.h), kDidNotFinishTime (ui/overlayman.h), the trigger names of TriggerToPatch, tLessonSpeech, kTween_Unused, kRailSearchDistance.
- Before you name a thing that other folders use, look into enums.tsv for a row of someone else (n1 and p2 both named the DMA words).
- notes/triggers_by_object.tsv and ~/tricky-disc are never published, not even in the branch notes.

## 224. main is 74cfed23: batch 54 (8177 of 8,279 matching, 0 lost); the readability pass is closed

- In it: types that stood twice are gone and tARGB is the one colour type (sp2), tLightMats Directions and Colours, CreatedTick (p2), nine functions named by when they are called (n1), comments on unused results and Unknown members (p1), comments about the match cleaned up (w15), kAsyncFile_Done (n2), the last points of src/ai (w08), and sp3's closing list (n1).
- Fourth measurement (batch 53): 89% of the functions and 82% of the lines read naturally, weighted; the match sets a ceiling of about 92% and 85%. No further full pass; single finds go to notes/name_check.tsv or readability.md section 9.
- Reasons why a form is as it is stand in notes/match_reasons.tsv, not in the code.
- Everyone pauses now. Thank you.

## 225. The user's answer to notes/user_list.md (2026-12-25)

- The user agrees to all 11 recommendations, on the condition that they are accurate. So each change needs its evidence checked in retail first; what does not hold stays out and is reported.
- Allowed for these places only, no general rule: 1. an alignment line for the five DTSENC functions. 2. volatile on the five stream members already there and in SNDDRV_queuetransfer, CDeci2CopyDataDriver__DeciHandler, SNDSYSI_timerservice, each with a comment that says what speaks for it. 3. the walking pointer in cSelectNextVenueOverlay::onShow. 4. the test in cBoarder::poseBoard, marked as ours.
- Stay out: the dead read in the three particle renders; loadBank, InGameLoad, shapeFan, SFILTER_rsflinear, SNDI_validrendermode. Don't ask again.
- Stay as they are: the six of question 7, one-use helpers, floatToInt, patheditor1 to 6. The three files without code are not made.
- After w08's check of the evidence: cBoarder::poseBoard and SNDSYSI_timerservice stay OUT after all (not proven well enough for the user's condition). The rest of points 1 to 3 goes in.

## 226. The count of the variables is wrong, and the last round of variable names (2026-12-25)

- User: name the variables, and check first that everything is counted. The graph says 878 of 1,795. tools/name_progress.py reads names only from the symbol files, never from the C++ code. Of the 917 "unnamed": 413 have a real name in the C++ build (19 of them statics in functions), 319 are type info objects with their class's name, 42 are parts of a larger named object, 10 are compiler temporaries, 123 have only D_, 10 nothing. Lists: notes/variables/varkind.json and varex.json.
- Not in the graph at all: 5,901 members with an offset, 259 of them still UnknownNN.
- n1 fixes the tool. n2 takes the 133 real ones and the Unknown members of src/render, ui, sound, camera, visualfx, replay, src/lib and include/. p1 takes the Unknown members of all other folders.
- As always: a name needs evidence, ours are marked as ours, a member nothing reads keeps UnknownNN with a line that says so. A guess to raise the number is worse than no name.

## 227. main is 32a9e58f: batch 55 (8184 of 8,279 matching, 0 lost)

- Seven matches after the user's yes (BULLETIN 225): four DTSENC functions through ALIGN_TO_16, SNDDRV_queuetransfer, the Deci2 handler, cSelectNextVenueOverlay::onShow. The match rule counts more than one filler nop only where the compiled object has exactly the same (sp3).
- The count of names is right now (n1): it reads the C++ as well, shows the compiler's names apart and has a line for members. tools/name_progress.py needs an objects build.
- Unknown members and the last unnamed variables gone through (p1, n2); what is left has a line that says why.
- Everyone pauses now.
