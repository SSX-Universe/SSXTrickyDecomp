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

1. **`tPose` named return value** (src/_Unknown/tu_00250428.cpp:22). This is g++'s `T f() return x;` extension. It was
   kept because retail fills the returned matrix in place. Every standard form tried gives about 33%. Keep it (a
   real compiler feature), or drop it and leave the function Partial?
2. **`getPad` in fe3dstate.cpp** is the weakest of the helpers the worker kept: a free function taking an array and an
   index, inferred from the code alone. Without it, cFE3DState::func_00274DF0 is at 71.3%. Keep it, or drop it?
3. **cBXAudio::func_00231398** is now Partial (92.5%). It matched only with `int which = 1;` for a speech-event
   argument nobody can name yet. It will come back once that argument's meaning is found.
4. **_GLOBAL_$I$D_003D0EF0** (tu_001D9BA8) is still Partial. The variable needs to be file `static`, and then GCC names
   the initialiser after the source file plus a random suffix, so it can't be paired with retail's. This needs a tool
   rule for `_GLOBAL_$I$` names that pairs by position (as SSX 3's rename_static_init.py does?).
5. **func_0022BD68** (sound/icepick/worldtrigger) is still a hand-written initialiser counted as Matching. The unit
   has two initialisers, so it is two files. It is fixed by a split (see the split review below).
6. **cBxCamera::func_00173F60** (tu_001731F8) now matches with `const tCamTarget& entry = Unknown4E8[target];` taken
   before the search loop. It is commented "the match needs it". It reads as ordinary code (one lookup before a loop),
   so I let it in. Your call if you count it as steering (it would go back to 70.8%).
7. **Colour initialisers in units with no public symbol** (tu_001790B8, tu_0010AFE8, tu_00196BE8, tu_001D9BA8, ...)
   can't pair: GCC names them after the file plus a random suffix. A tool rule that pairs `_GLOBAL_$I$` by unit would
   bring in about 5-10 compiler-written initialisers. Want that rule?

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
