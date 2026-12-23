# Overnight log, 2026-12-24/25

## Landed (pushed to origin main)

- **3f22144..d76605e:** the match-audit fixes.
  - The byte check (tools/check_bytes.py) is now part of the Matching status, and trailing padding allows one nop only.
  - The 12 hand-written static initialisers are now compiler-written: `ui/overlaycolours.h` includes, and the
    cCourseResolveUnknown global. 14 symbols were renamed.
  - 10 of 11 .bss constants are fixed: file `static` puts them in .bss.
  - Steering locals and odd forms are fixed.
  - Matching is 7,708: 7,714 before the stricter check, then 7,698, then 7,708 after the fixes.

## For you to decide

**Decided 2026-12-25:** the owner accepted items 1-5:
- keep `tPose`'s named return value and `getPad`;
- leave cBXAudio::SayLessonLine Partial;
- add the tool rule for initialisers with no public symbol (also item 7);
- item 5 is done by split pass 8.
Stage B is started (item 13). Also accepted:
- item 6: keep getTargetRider's reference before the loop;
- item 7: the initialiser rule, being added;
- item 8: data at the end of each file;
- item 10: keep cCourseResolve's unknownInit/unknownPurge.

1. **`tPose` named return value** (src/_Unknown/tu_00250428.cpp:22). This is g++'s `T f() return x;` extension. It was
   kept because retail fills the returned matrix in place. Every standard form tried gives about 33%. Keep it (a
   real compiler feature), or drop it and leave the function Partial?
2. **`getPad` in fe3dstate.cpp** is the weakest of the helpers the worker kept: a free function taking an array and an
   index, inferred from the code alone. Without it, cFE3DState::onGainFocus is at 71.3%. Keep it, or drop it?
3. **cBXAudio::SayLessonLine** is now Partial (92.5%). It matched only with `int which = 1;` for a speech-event
   argument nobody can name yet. It will come back once that argument's meaning is found.
4. **_GLOBAL_$I$D_003D0EF0** (tu_001D9BA8) is still Partial. The variable needs to be file `static`, and then GCC names
   the initialiser after the source file plus a random suffix, so it can't be paired with retail's. This needs a tool
   rule for `_GLOBAL_$I$` names that pairs by position (as SSX 3's rename_static_init.py does?).
5. **func_0022BD68** (sound/icepick/worldtrigger) is still a hand-written initialiser counted as Matching. The unit
   has two initialisers, so it is two files. It is fixed by a split (see the split review below).
6. **cBxCamera::getTargetRider** (tu_001731F8) now matches with `const tCamTarget& entry = Unknown4E8[target];` taken
   before the search loop. It is commented "the match needs it". It reads as ordinary code (one lookup before a loop),
   so I let it in. Your call if you count it as steering (it would go back to 70.8%).
7. **Colour initialisers in units with no public symbol** (tu_001790B8, tu_0010AFE8, tu_00196BE8, tu_001D9BA8, ...)
   can't pair: GCC names them after the file plus a random suffix. A tool rule that pairs `_GLOBAL_$I$` by unit would
   bring in about 5-10 compiler-written initialisers. Want that rule?
8. **Static data goes at the end of each file**, not above the first INCLUDE_ASM as SSX 3 does. GCC names a file's
   static initialiser after the first global it defines, so data at the top renamed 14 initialisers. This is a
   difference from SSX 3's convention; tell me if you'd rather match SSX 3 and rename instead.
9. **.sdata can't move into C++ yet.** The matching build uses `-G0`, so small variables land in .data. Moving them
   needs `-G8` per unit (or a `section(".sdata")` attribute). Which do you want?
10. **cCourseResolve::unknownInit()/unknownPurge()** (util/courseresolve.h) are two inline wrappers, inferred: retail
    calls the resolver member's virtuals through the vtable, which happens when they're called from inside an inline
    method of the class (`this` there isn't known to be exact). Nothing names them. The cObjUnknown346488 constructor and
    destructor match with them. Keep them, or drop them and leave those two Partial?
11. **Decomp yield is falling.** Decomp worker 4 matched only 2 functions. Most of the small game functions left are
    compiler-written copies (handled by border proofs), and what's left is big: cBoarderRender::update (1,984 bytes),
    cAI rankRiders (3,376), the tu_0012C0E8 particle functions, and cFE3DStateTrickBook's onCreateScreen (13,984).
    I'm pointing the next workers at those big ones, one per worker.
12. **The checking tools mispair %hi/%lo when a function takes two addresses in its own file's .data.** Matches show as
    lost even though the link is OK. The data worker worked around it by narrowing two pieces (snddrv stops before
    0x358B80; font keeps gTextCursorVisible in asm). Fixing the pairing in check_func/check_bytes/check_addresses would free
    about 180 more bytes and matter more as data moves. Want me to fix the tools?
13. **Stage B is now the main data blocker.** Everything the compiler makes (strings, floats, jump tables, local array
    initialisers such as D_003625C8's 7,872 bytes, and vtables), plus data with constructors (fogman's sprites,
    camcontrol's 4,344 bytes, bxutil, worldline), only moves once units link their compiled objects, as SSX 3's
    config/linked_cxx.txt does. Start stage B? (Old note:) **Data with constructors (fogman's sprites, camcontrol's 4,344 bytes, bxutil, worldline)** can't move in the
    matching build without adding a second static initialiser. It needs SSX 3's stage B (units link their compiled
    object). Start stage B?
14. **`do { } while (0)` in PS2 packet macros.** An empty `do/while(0)` raises both lens-FX functions (the halo to 40.9%,
    with 99% of retail's instructions). The original PS2 packet-building macros may well have been written that way
    (a common C macro idiom), but the rules forbid it. Allow it inside real packet macros in a shared header?

## Split review

The read-only review proposed 33 changes, with the evidence for each, in
[doc/evidence/split_proposals_2026-12-24.tsv](evidence/split_proposals_2026-12-24.tsv): 19 high, 13 medium, 1 low.
A worker is applying the high ones:
- **boundary changes:**
  - sound/fileparser;
  - sound/icepick/worldsound (this also fixes item 5 above);
  - intersect/tree;
  - lib/path/pathxsnd;
  - render/dmautil;
  - pieces moved to ps2bezierman, bxps2memcard and tu_001D50B0;
  - tu_00168720 split in two;
- **merges** into musicsys, monitor and riderspheretree;
- **path/pathsys** becomes basepath, and the real pathsys comes from tu_00197DA0 + tu_001983D0;
- **renames:** gamesock/string_, ai/cmpturn, ai/computer, ai/player, intersect/bxtree, snd/mix/smixer.

The medium ones wait for you, since each rests on one kind of evidence: render/particle, ai/airpredictor,
render/bxps2intc, render/bxshadow, the snd/mix supxa* split, snd/mix/sfrsf, the main/game merge, sound/bxspeech (desc),
and the libgcc/tinfo names for the toolchain units.
The review found no boundary evidence inside the four biggest units (overlayman, railmannode, fe3dwidgets, boarder).

**Applied (split pass 8):** all the high rows except `lib/path/pathxsnd`. Its `.data` sits inside musicsys's, so the
`libs/pathxSND.c` string most likely comes from a file included into musicsys, not from a separate object; the reason
is in doc/name_sources.md. `__tf9cMusicSys` matches after the musicsys merge. Not applied yet: `tu_00222F88`
(0x222F88-0x222FE8) is probably the start of sound/musicsys.

## Data

The data worker ported SSX 3's pad_owned_data and tools/undefined_data.py, and defined the .data of 44 units in C++:
the Data bar goes from 38.9% to 52.6% (+89,088 bytes). It is being merged with split pass 8. Skipped:
- pieces that cut through an object (render/font, tu_0016B9A0, tu_00168720, tu_0016E8F0);
- types with constructors (fogman, bxutil, camcontrol);
- bytes of unknown type (smemman, srandom, inittmr, smixer);
- all .sdata.

## Inline copies: stricter

The operator delete worker made 38 delete/delete[] copies come from include/gamedelete.h and gamevecdelete.h.
It found that the 16 border rows the decomp worker added for split pass 8's units had no real evidence. I took them
out: 22 copies stopped counting (7,775 → 7,753) until their borders are proved, and a worker is now proving them (or
finding the border wrong). SSX 3 defines operator delete out of line in bx/bx.cpp, so Tricky's inline version is
inferred from the 129 per-file copies.

**Borders proved:** 11 of the 16 rows are back with real evidence (Matching 7,753 → 7,768 before decomp worker 4's
+2). All 13 operator delete rows hold up. The proof found five split pass 8 borders wrong, which the next split pass
fixes:
- sound/musicsys should start at 0x222F88;
- intersect/tree should end at 0x23B5F8, with 0x23B5F8-0x23BB70 another file;
- intersect/bxtree probably starts at 0x2391C8;
- ai/player may start before 0x150E38 (cUnknown150A70 is called only by cPlayer);
- gamesock/string_ should take CString() and CString(char) at 0x2B7EF0.

**Split pass 9:** four of the five borders are fixed.
- sound/musicsys starts at 0x222F88 (tu_00222F88 merged in).
- intersect/tree ends at 0x23B5F8, and 0x23B5F8-0x23BB70 is the new intersect/treedef (SSX 3's treedef has gIsBoxSphereInt).
- intersect/bxtree starts at 0x2391C8. This is probable, not proved, so it has no inline-copy row.
- gamesock/string_ takes CString() and CString(char), on class membership only.
ai/player is unchanged: nothing marks a file end before cPlayer.

**Data round 2:** 52.6% → 61.5% (+57,792 bytes), across 49 units. The biggest are snddrv 23,040, tu_00154688 10,464 and
smixer 6,208. The split points of tu_0016B9A0, tu_0016E8F0/tu_001722E8 and tu_001731F8 moved to object boundaries.

**Data round 3:** the named const tables are now in C++ (about 14 KB, including tu_00168720's 10,624 bytes of race
opening tables). Data bar 61.5% → 63.2%. include_asm.h's INCLUDE_ASM/INCLUDE_RODATA now use .pushsection/.popsection.

## Where the work is now

Decomp worker 8 found no big Not-started game function left outside what's assigned. The remaining Not-started game
entries are mostly compiler output (type info, copies, thunks, initialisers). The real decompiling work left is:
- the big Partials: CharacterSelect onCreateScreen at 88%; cRaceResultsOverlay's five at 85-87%; cBxCamera startScene
  at 80%; cPS2GridMesh::BuildPacket at 54%; and the lens-flare pair in tu_001EA408 at 33% and 61%;
- cFE3DStateTrickBook's onCreateScreen (13,984 bytes);
- the ~431 Sony SDK functions, kept as asm by your decision.
Split pass 10 found that the 13 one-function initialiser units are each a source file of their own: the unit before
each one already ends its own file. With no public symbol, GCC names their initialisers after the object file, so
they can't pair. This is the same tooling rule as item 7 (pair a unit's only `_GLOBAL_$I$`). With it, at least
tu_0010AFE8 would count at once, and probably most of the 13 plus tu_001D9BA8. Possible later merges, not proved:
tu_00178FA0 into camcontrol, tu_0016E7F0/tu_0016E830 into CamDirector's file.
