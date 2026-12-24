# Files that hold only data

Two of EA's libraries keep their globals in a file without functions. Its `.data` can't be placed by the functions' order, so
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
