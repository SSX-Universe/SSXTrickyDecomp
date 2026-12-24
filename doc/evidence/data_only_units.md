# Files that hold only data

Some of EA's libraries keep their globals in a file without functions. Its `.data` can't be placed by the functions' order, so
each needs other evidence. In the yaml such a unit has a code row of size 0 at the start of the next unit.

## lib/spch/spchdata: 0x348DC8-0x349528

- FIFA 2005's GameCube linker map (`fifa_z.map`, `libspchz.a`) lists `spchdata.o`, an object without code, with gCallbacks
  (0x14 bytes), gEventDats (0x40), gVoxEvents, gVoxInGame (0x40), gFilterSetting (0x20) and gExtVecs (0xC). Taken from SSX 3's
  `docs/data_sections.md`, which read the map; the map itself isn't here. Tricky's have the same sizes.
- SSX 3's matched `src/lib/spch/spchdata.c` has the same 16 variables.
- In retail they lie together between spchpick's data and spchrand's, without a gap that alignment doesn't explain. Functions of
  seven of the library's files use them.
- lib/spch/spchinit had four of them (0x348DD0-0x348DF0) before. They lie in the middle, and other files use them as well.

## snd/cmn/sdata: 0x350FB8-0x351270

- The PSP debug build of SSX On Tour has `library/cmn/sdata.c` in its debug info, and the only variable the debug info gives for
  it is `sndgs`. The linker map has the object too (`sdata.c.obj`, `.text` of size 0).
- In retail `sndgs` lies between smidi's data (sndms) and salloc's, and 82 functions of 38 files use it.

## realcore/file/cmn/filevars: 0x3BBA50-0x3BBA68, and realcore/system/cmn/systemvars: 0x3BBA8C-0x3BBAB4

- The linker map of the PSP debug build of SSX On Tour has `filevars.cpp.obj` and `systemvars.cpp.obj`, each with a `.text` of size 0.
  In `filevars.cpp.obj` it lists REAL_filedevice, in `systemvars.cpp.obj` tmrsub, TIMERhz, ticks, libticks, REALabortflag and
  REALabortmessage. The folders are those of the PSP build's file names (`file/cmn/filevars.cpp`, `system/cmn/systemvars.cpp`).
- In retail they lie between the `.sdata` of realcore/system/ps2/threads and that of realcore/system/ps2/inittmr, away from that of
  every file that uses them.
- currentfilesystem and availablefilesystems follow REAL_filedevice here. In the PSP map they are in filedev.cpp, but
  Tricky's filedev has its own `.sdata` at 0x3BB968-0x3BB978, linked from C++, and they aren't in it.
- 0x3BBA68-0x3BBA8C stays asm: it holds the display's size (0x3BBA6C and 0x3BBA70, written by render/ps2graphicsman) and five words that
  nothing reads. No evidence says which file it is.
- tmrsub (0x350688, in `.data`) is defined in realcore/system/ps2/inittmr, which was linked before.

## mem/memvars: 0x3BB978-0x3BB990

- Six words between the `.sdata` of realcore/file/ps2/filedev and mem/memalloc: mb_default, gDefaultHeap, three that nothing
  reads, and the default block name of realcore/system/cmn/memfill.
- gDefaultHeap is used by _Unknown/tu_002CD798 only, whose own `.sdata` is at 0x3BB9A8, so it is in a file that shares it.
- The name is from other EA games' symbol tables, which list a `memvars.cpp` (SSX 3's `config/file_evidence.txt`). That this is
  the file is likely, not proved: by its place it could also be realcore/system/cmn/memfill's.

## main/gamelists: `.data` 0x3352C0-0x3352F0, `.rodata` 0x37ED20-0x37EE18

- kFrontEndRiderOrder and the three numbers of venues (8, 8 and 10) lie between main/riderstats and _Unknown/tu_0016B9A0 in both
  sections. The code of those two touches, so the file between them has none.
- Behind the numbers comes a second list of type names, from cReplayEndRaceHandler to cCourseResolve. The compiler writes one list
  per object. main/riderstats' own ends right before (cExecutionMan, 0x37ED10), and _Unknown/tu_0016B9A0's `.rodata` is kVenues only.
- With the headers of cBoarderCache, cAppMan, cBdrLoad and cAIStateHandler our object gives exactly these 0xF8 bytes, and it is linked.
- The name is descriptive.
