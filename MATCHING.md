# Function matching report

Auto-generated from [objdiff](tools/objdiff) by diffing every unit's `obj/target` against `obj/current`. Regenerate with the per-function build (`./configure.py -c --objects && ninja -j3`) followed by `python3 tools/matching_report.py`, then restore the matching build with `./configure.py -c && ninja -j3`; see [doc/decomp_workflow.md](doc/decomp_workflow.md).

Snapshot as of 2026-12-24.

**Status definitions:**
- **Matching**: the C++ compiles to the same instructions as retail, by the rules of `tools/check_func.py` (`tools/match_rules.py`; it also counts a function whose only differences are the retail alignment nop after it, or the name of a data symbol that hasn't been split out yet, and fails one with a wrong string literal), and once linked it gives retail's bytes: `tools/check_bytes.py` resolves every relocation to its retail address and compares the data the code points at.
- **Partial**: has C++ under `#ifdef SKIP_ASM`, but it doesn't match yet. The percentage is objdiff's match score.
- **Not started**: still only an `INCLUDE_ASM` stub.

| | Count | % of total |
|---|---|---|
| Matching | 7,848 | 90.03% |
| Partial | 221 | 2.54% |
| Not started | 648 | 7.43% |
| **Total** | **8,717** | |

Of the matching functions, 437 are type info: the compiler writes them from the class declarations, so they aren't decompiled code. 75 of those are further copies of a class's type-info function, counted by the rule in `tools/type_info.py`.

**Copies the compiler wrote:** another 220 of the matching functions (12,328 bytes) are further copies of inline functions, which GCC writes into every object file that needs one. They come from the one body in the header (`tools/inline_copies.py` has the rule) and are marked `Matching (inline copy)` below.

**Hand-written asm:** 30 of the matching functions are the game's own hand-written assembly, kept as assembly because no compiler output gives it (each has a row in [doc/evidence/handwritten_asm.tsv](doc/evidence/handwritten_asm.tsv) with the signs). They are marked `Matching (hand-written asm)` below.

**Decompiled:** that leaves 7,161 matching functions written as C++ by hand.

Code matched: 1,636,964 of 2,065,800 bytes (79.24%).

1 of 329 vtables differ from retail (`tools/check_vtables.py`; the slots are in [doc/evidence/vtables_known.tsv](doc/evidence/vtables_known.tsv)).

Not counted above: 485 functions (94,496 bytes) in asm segments with no source file: the Sony SDK's `crt0` and the 5 `bx/text_XXXXXXXX` gaps between the bounded source files. The gaps are parts of libgcc, libstdc++ and libc (see `doc/evidence/libsplit_2CFEB0_end.md`). They count once they are split into files.

**File names:** 218 of 488 source files have a real name, 37 a descriptive one (marked `# descriptive` in the yaml, a name made up from the contents), and 233 are placeholders under `src/_Unknown/` (2,599 of the 8,717 functions, awaiting proper splits).

## Per-file summary

Only files with at least one Matching or Partial function are listed; the full breakdown below has every file. *Name*: `placeholder` is a unit under `src/_Unknown/`, `descriptive` a made-up file name.

| File | Name | Matching | Partial | Not started | Total |
|---|---|---|---|---|---|
| `ui/overlayman` | descriptive | 286 | 19 | 0 | 305 |
| `object/railmannode` |  | 274 | 5 | 0 | 279 |
| `fe/fe3dwidgets` | descriptive | 254 | 2 | 5 | 261 |
| `ai/boarder` | descriptive | 216 | 6 | 0 | 222 |
| `sound/bxaudio` | descriptive | 204 | 3 | 1 | 208 |
| `util/menu` |  | 202 | 2 | 1 | 205 |
| `render/ps2graphicsman` |  | 197 | 4 | 4 | 205 |
| `replay/replay` |  | 168 | 0 | 0 | 168 |
| `fe/fe3dstates_title` | descriptive | 154 | 3 | 0 | 157 |
| `fe/fe3dstates_character` | descriptive | 146 | 5 | 0 | 151 |
| `fe/fe3dstate` | descriptive | 135 | 3 | 0 | 138 |
| `main/memcard` |  | 133 | 1 | 0 | 134 |
| `main/courseresolve_common` | descriptive | 114 | 0 | 0 | 114 |
| `ui/uidef` |  | 111 | 0 | 9 | 120 |
| `sound/musicsys` |  | 108 | 0 | 0 | 108 |
| `main/loadmodules` | descriptive | 103 | 2 | 1 | 106 |
| `main/lessonman` | descriptive | 97 | 2 | 0 | 99 |
| `main/gamedata` | descriptive | 94 | 0 | 0 | 94 |
| `_Unknown/tu_0022E6A8` | placeholder | 93 | 0 | 0 | 93 |
| `fe/fe3dstates_options` | descriptive | 86 | 5 | 0 | 91 |
| `fe/fe3dmenu` | descriptive | 88 | 1 | 0 | 89 |
| `util/bxps2memcard` |  | 85 | 2 | 1 | 88 |
| `fe/fe3danim` | descriptive | 74 | 0 | 1 | 75 |
| `bx/bxobjnode` | descriptive | 70 | 0 | 0 | 70 |
| `gamesock/string_` |  | 64 | 1 | 1 | 66 |
| `_Unknown/tu_002307F0` | placeholder | 61 | 3 | 0 | 64 |
| `_Unknown/tu_00268940` | placeholder | 64 | 0 | 6 | 70 |
| `fe/fe3dscene` | descriptive | 58 | 1 | 1 | 60 |
| `fe/fe3dstatemcoverlay` | descriptive | 57 | 2 | 0 | 59 |
| `snd/ps2/snddrv` |  | 54 | 5 | 0 | 59 |
| `_Unknown/tu_00270328` | placeholder | 58 | 0 | 0 | 58 |
| `_Unknown/tu_00157DA0` | placeholder | 53 | 3 | 1 | 57 |
| `_Unknown/tu_00271238` | placeholder | 56 | 0 | 1 | 57 |
| `sound/streamsys` |  | 56 | 0 | 0 | 56 |
| `object/counternode` |  | 54 | 0 | 0 | 54 |
| `_Unknown/tu_00198810` | placeholder | 53 | 0 | 2 | 55 |
| `bx/asyncbigfile` | descriptive | 48 | 1 | 0 | 49 |
| `render/bxps2tex` |  | 46 | 2 | 0 | 48 |
| `_Unknown/tu_0017B748` | placeholder | 46 | 1 | 0 | 47 |
| `sound/bankmonitor` |  | 47 | 0 | 0 | 47 |
| `_Unknown/tu_001551C0` | placeholder | 45 | 1 | 0 | 46 |
| `sound/sndplayopts` |  | 46 | 0 | 0 | 46 |
| `sound/crowdsys` |  | 45 | 0 | 0 | 45 |
| `ui/replayoverlay` | descriptive | 44 | 1 | 3 | 48 |
| `_Unknown/tu_0017E0F8` | placeholder | 41 | 3 | 1 | 45 |
| `ai/aistate` |  | 42 | 0 | 0 | 42 |
| `_Unknown/tu_0015F060` | placeholder | 36 | 5 | 0 | 41 |
| `_Unknown/tu_00261B38` | placeholder | 41 | 0 | 0 | 41 |
| `ai/boarderrender` | descriptive | 40 | 1 | 6 | 47 |
| `ai/computer` |  | 40 | 0 | 2 | 42 |
| `_Unknown/tu_0012C0E8` | placeholder | 31 | 8 | 0 | 39 |
| `_Unknown/tu_00181AD0` | placeholder | 39 | 0 | 9 | 48 |
| `_Unknown/tu_002BECA0` | placeholder | 34 | 5 | 0 | 39 |
| `input/ps2pad` |  | 38 | 0 | 0 | 38 |
| `realcore/file/ps2/filesys` |  | 37 | 0 | 0 | 37 |
| `realcore/file/cmn/stream` |  | 36 | 0 | 0 | 36 |
| `_Unknown/tu_002057A0` | placeholder | 32 | 3 | 4 | 39 |
| `render/ps2bezierman` |  | 34 | 1 | 0 | 35 |
| `snd/ps2/dtsencoder` |  | 28 | 7 | 0 | 35 |
| `sound/icepick/worldtriggermanager` |  | 35 | 0 | 0 | 35 |
| `sound/speechsys` |  | 35 | 0 | 0 | 35 |
| `_Unknown/tu_0015A760` | placeholder | 33 | 0 | 2 | 35 |
| `_Unknown/tu_00186BB0` | placeholder | 33 | 0 | 0 | 33 |
| `render/font` |  | 33 | 0 | 0 | 33 |
| `sound/bankmanager` |  | 33 | 0 | 0 | 33 |
| `_Unknown/tu_00102FB0` | placeholder | 30 | 2 | 0 | 32 |
| `fe/fe3dcharacter` | descriptive | 32 | 0 | 3 | 35 |
| `lib/spch/spchpick` |  | 29 | 3 | 0 | 32 |
| `ui/mockupeditor` | descriptive | 30 | 2 | 0 | 32 |
| `lib/spch/spchevnt` |  | 28 | 3 | 0 | 31 |
| `intersect/tree` |  | 30 | 0 | 0 | 30 |
| `_Unknown/tu_00175450` | placeholder | 26 | 3 | 2 | 31 |
| `_Unknown/tu_00203E98` | placeholder | 27 | 2 | 0 | 29 |
| `input/input` |  | 29 | 0 | 1 | 30 |
| `_Unknown/tu_001D50B0` | placeholder | 28 | 0 | 0 | 28 |
| `_Unknown/tu_002AD250` | placeholder | 28 | 0 | 1 | 29 |
| `ai/player` |  | 27 | 1 | 2 | 30 |
| `object/keyframeanim` |  | 27 | 1 | 0 | 28 |
| `_Unknown/tu_001731F8` | placeholder | 25 | 2 | 0 | 27 |
| `_Unknown/tu_002B51D8` | placeholder | 27 | 0 | 1 | 28 |
| `_Unknown/tu_0010C198` | placeholder | 25 | 1 | 5 | 31 |
| `_Unknown/tu_001FF6F0` | placeholder | 23 | 1 | 1 | 25 |
| `main/loadscreens` |  | 21 | 3 | 1 | 25 |
| `render/fogman` | descriptive | 22 | 2 | 0 | 24 |
| `sound/monitor` |  | 24 | 0 | 0 | 24 |
| `camera/camcontrol` | descriptive | 22 | 1 | 0 | 23 |
| `object/scriptnode` | descriptive | 22 | 1 | 0 | 23 |
| `realcore/file/cmn/hlsfile` |  | 23 | 0 | 0 | 23 |
| `_Unknown/tu_00168720` | placeholder | 22 | 0 | 0 | 22 |
| `_Unknown/tu_00196128` | placeholder | 22 | 0 | 0 | 22 |
| `_Unknown/tu_00203A40` | placeholder | 22 | 0 | 1 | 23 |
| `path/basepath` |  | 22 | 0 | 0 | 22 |
| `realcore/system/ps2/threads` |  | 22 | 0 | 0 | 22 |
| `_Unknown/tu_00169E38` | placeholder | 21 | 0 | 0 | 21 |
| `_Unknown/tu_001F8C98` | placeholder | 19 | 2 | 1 | 22 |
| `ai/ai` |  | 21 | 0 | 0 | 21 |
| `intersect/riderspheretree` |  | 21 | 0 | 0 | 21 |
| `snd/cmn/sst` |  | 17 | 4 | 0 | 21 |
| `intersect/aifwddiff` |  | 20 | 0 | 0 | 20 |
| `realcore/file/cmn/hlafile` |  | 20 | 0 | 0 | 20 |
| `sound/fileparser` |  | 20 | 0 | 0 | 20 |
| `ui/hudoverlay` | descriptive | 18 | 2 | 1 | 21 |
| `_Unknown/tu_00154688` | placeholder | 18 | 1 | 1 | 20 |
| `_Unknown/tu_002B6AE0` | placeholder | 18 | 0 | 0 | 18 |
| `ai/aiworld` | descriptive | 16 | 2 | 0 | 18 |
| `render/lightman` |  | 17 | 1 | 3 | 21 |
| `_Unknown/tu_00128470` | placeholder | 15 | 2 | 0 | 17 |
| `_Unknown/tu_0025EDF0` | placeholder | 14 | 3 | 0 | 17 |
| `_Unknown/tu_0026CDC8` | placeholder | 17 | 0 | 0 | 17 |
| `_Unknown/tu_002B79F8` | placeholder | 15 | 2 | 1 | 18 |
| `object/splinepathnode` | descriptive | 17 | 0 | 0 | 17 |
| `path/pathsys` |  | 17 | 0 | 0 | 17 |
| `realcore/file/ps2/cdvd` |  | 16 | 1 | 0 | 17 |
| `snd/mix/smixer` |  | 16 | 1 | 0 | 17 |
| `sound/ps2soundman` |  | 17 | 0 | 0 | 17 |
| `_Unknown/tu_0016B9A0` | placeholder | 16 | 0 | 0 | 16 |
| `_Unknown/tu_002B71D0` | placeholder | 14 | 2 | 1 | 17 |
| `bx/ps2main` |  | 16 | 0 | 0 | 16 |
| `_Unknown/tu_00166840` | placeholder | 15 | 0 | 0 | 15 |
| `intersect/worldboarder` | descriptive | 15 | 0 | 0 | 15 |
| `render/particleman` | descriptive | 15 | 0 | 0 | 15 |
| `snd/cmn/spktplay` |  | 11 | 4 | 0 | 15 |
| `util/courseresolve` | descriptive | 15 | 0 | 0 | 15 |
| `visualfx/snowfall` |  | 15 | 0 | 1 | 16 |
| `_Unknown/tu_00114C00` | placeholder | 14 | 0 | 6 | 20 |
| `_Unknown/tu_0014F608` | placeholder | 14 | 0 | 0 | 14 |
| `_Unknown/tu_0017AD10` | placeholder | 12 | 2 | 0 | 14 |
| `_Unknown/tu_0019B0D0` | placeholder | 12 | 2 | 0 | 14 |
| `_Unknown/tu_001F08D0` | placeholder | 14 | 0 | 0 | 14 |
| `_Unknown/tu_00257DC0` | placeholder | 13 | 1 | 0 | 14 |
| `_Unknown/tu_002AB860` | placeholder | 14 | 0 | 0 | 14 |
| `_Unknown/tu_002B9FD8` | placeholder | 13 | 1 | 0 | 14 |
| `lib/spch/spchbank` |  | 12 | 2 | 0 | 14 |
| `main/courseresolve_ps2` | descriptive | 14 | 0 | 0 | 14 |
| `sound/asyncsys` |  | 14 | 0 | 2 | 16 |
| `sound/banksys` |  | 14 | 0 | 0 | 14 |
| `_Unknown/tu_0014FA00` | placeholder | 13 | 0 | 2 | 15 |
| `_Unknown/tu_00167208` | placeholder | 11 | 2 | 0 | 13 |
| `_Unknown/tu_0016BCB0` | placeholder | 13 | 0 | 0 | 13 |
| `object/objnodes` | descriptive | 13 | 0 | 0 | 13 |
| `snd/cmn/smidi` |  | 13 | 0 | 0 | 13 |
| `sound/icepick/worldsound` |  | 13 | 0 | 0 | 13 |
| `util/huffwrite` |  | 13 | 0 | 0 | 13 |
| `_Unknown/tu_0016D990` | placeholder | 12 | 0 | 0 | 12 |
| `_Unknown/tu_001FECC8` | placeholder | 12 | 0 | 0 | 12 |
| `_Unknown/tu_002010C8` | placeholder | 11 | 1 | 0 | 12 |
| `_Unknown/tu_00250428` | placeholder | 12 | 0 | 0 | 12 |
| `_Unknown/tu_00251390` | placeholder | 12 | 0 | 0 | 12 |
| `_Unknown/tu_00260B18` | placeholder | 11 | 1 | 2 | 14 |
| `realcore/file/cmn/syncfile` |  | 12 | 0 | 0 | 12 |
| `realcore/system/cmn/printstr` |  | 12 | 0 | 0 | 12 |
| `render/dmautil` |  | 11 | 1 | 0 | 12 |
| `_Unknown/tu_0017CC48` | placeholder | 11 | 0 | 0 | 11 |
| `_Unknown/tu_001FB4E0` | placeholder | 10 | 1 | 1 | 12 |
| `_Unknown/tu_002E1D80` | placeholder | 11 | 0 | 1 | 12 |
| `intersect/worldsphtree` |  | 11 | 0 | 0 | 11 |
| `realcore/file/cmn/locatbig` |  | 10 | 1 | 0 | 11 |
| `_Unknown/tu_00109858` | placeholder | 10 | 0 | 1 | 11 |
| `_Unknown/tu_00125088` | placeholder | 10 | 0 | 2 | 12 |
| `_Unknown/tu_0015ADA8` | placeholder | 9 | 1 | 0 | 10 |
| `_Unknown/tu_0016DF80` | placeholder | 10 | 0 | 0 | 10 |
| `_Unknown/tu_00170470` | placeholder | 9 | 1 | 2 | 12 |
| `_Unknown/tu_00186268` | placeholder | 10 | 0 | 0 | 10 |
| `_Unknown/tu_001EA408` | placeholder | 8 | 2 | 1 | 11 |
| `bx/bxutil` |  | 10 | 0 | 0 | 10 |
| `realcore/file/ps2/filedev` |  | 10 | 0 | 0 | 10 |
| `realcore/std/cmn/ustrcore` |  | 10 | 0 | 0 | 10 |
| `_Unknown/tu_00105DC0` | placeholder | 8 | 1 | 0 | 9 |
| `_Unknown/tu_00106A00` | placeholder | 9 | 0 | 0 | 9 |
| `_Unknown/tu_00150670` | placeholder | 9 | 0 | 2 | 11 |
| `_Unknown/tu_001537D0` | placeholder | 8 | 1 | 2 | 11 |
| `_Unknown/tu_00179238` | placeholder | 9 | 0 | 0 | 9 |
| `_Unknown/tu_001864F8` | placeholder | 9 | 0 | 0 | 9 |
| `_Unknown/tu_0018E850` | placeholder | 8 | 1 | 0 | 9 |
| `_Unknown/tu_001C08A8` | placeholder | 9 | 0 | 0 | 9 |
| `_Unknown/tu_00201B50` | placeholder | 9 | 0 | 3 | 12 |
| `_Unknown/tu_00256188` | placeholder | 9 | 0 | 2 | 11 |
| `bx/appman` |  | 8 | 1 | 2 | 11 |
| `intersect/bxtree` |  | 9 | 0 | 1 | 10 |
| `intersect/worldinttypes` |  | 8 | 1 | 0 | 9 |
| `intersect/worldline` |  | 9 | 0 | 1 | 10 |
| `lib/spch/spchinit` |  | 9 | 0 | 0 | 9 |
| `mem/memclass` |  | 6 | 3 | 0 | 9 |
| `sound/controller` |  | 9 | 0 | 0 | 9 |
| `_Unknown/tu_00123A88` | placeholder | 7 | 1 | 0 | 8 |
| `_Unknown/tu_001714C0` | placeholder | 8 | 0 | 1 | 9 |
| `_Unknown/tu_00202520` | placeholder | 8 | 0 | 0 | 8 |
| `_Unknown/tu_002E3A5C` | placeholder | 8 | 0 | 1 | 9 |
| `ai/cmpturn` |  | 8 | 0 | 0 | 8 |
| `intersect/worldsphere` |  | 8 | 0 | 1 | 9 |
| `path/aipath` |  | 8 | 0 | 0 | 8 |
| `realcore/system/ps2/inittmr` |  | 7 | 1 | 0 | 8 |
| `snd/extern/coda/cmn/mtdecf` |  | 8 | 0 | 0 | 8 |
| `sound/midisys` |  | 8 | 0 | 0 | 8 |
| `_Unknown/tu_001000B8` | placeholder | 6 | 1 | 0 | 7 |
| `_Unknown/tu_00127298` | placeholder | 7 | 0 | 0 | 7 |
| `_Unknown/tu_0016DD68` | placeholder | 7 | 0 | 1 | 8 |
| `_Unknown/tu_0016E8F0` | placeholder | 7 | 0 | 1 | 8 |
| `_Unknown/tu_001722E8` | placeholder | 7 | 0 | 0 | 7 |
| `_Unknown/tu_001845A0` | placeholder | 7 | 0 | 1 | 8 |
| `_Unknown/tu_00196990` | placeholder | 7 | 0 | 0 | 7 |
| `_Unknown/tu_002356A0` | placeholder | 7 | 0 | 0 | 7 |
| `mem/memvalid` |  | 7 | 0 | 0 | 7 |
| `realcore/system/cmn/timer` |  | 7 | 0 | 0 | 7 |
| `render/bxps2ds` |  | 7 | 0 | 0 | 7 |
| `_Unknown/tu_001029D0` | placeholder | 6 | 0 | 1 | 7 |
| `_Unknown/tu_00108110` | placeholder | 6 | 0 | 0 | 6 |
| `_Unknown/tu_0010B068` | placeholder | 5 | 1 | 3 | 9 |
| `_Unknown/tu_00126948` | placeholder | 6 | 0 | 0 | 6 |
| `_Unknown/tu_002401A0` | placeholder | 6 | 0 | 0 | 6 |
| `_Unknown/tu_0025EC60` | placeholder | 6 | 0 | 0 | 6 |
| `_Unknown/tu_0026FE50` | placeholder | 6 | 0 | 1 | 7 |
| `_Unknown/tu_002E4510` | placeholder | 5 | 1 | 1 | 7 |
| `lib/spch/spchrand` |  | 6 | 0 | 0 | 6 |
| `realcore/std/cmn/ustrspf` |  | 5 | 1 | 0 | 6 |
| `snd/ps2/snddrv_tail` |  | 6 | 0 | 0 | 6 |
| `sound/soundsys` |  | 6 | 0 | 0 | 6 |
| `util/bxmemcard` |  | 5 | 1 | 0 | 6 |
| `util/huffread` |  | 5 | 1 | 0 | 6 |
| `_Unknown/tu_00105A60` | placeholder | 5 | 0 | 0 | 5 |
| `_Unknown/tu_00107730` | placeholder | 5 | 0 | 0 | 5 |
| `_Unknown/tu_00154578` | placeholder | 5 | 0 | 1 | 6 |
| `_Unknown/tu_001720C0` | placeholder | 5 | 0 | 1 | 6 |
| `_Unknown/tu_0019C788` | placeholder | 5 | 0 | 0 | 5 |
| `_Unknown/tu_001C7E90` | placeholder | 5 | 0 | 2 | 7 |
| `_Unknown/tu_001CBDB8` | placeholder | 4 | 1 | 0 | 5 |
| `_Unknown/tu_00235D58` | placeholder | 5 | 0 | 0 | 5 |
| `_Unknown/tu_0026D1C0` | placeholder | 5 | 0 | 2 | 7 |
| `_Unknown/tu_00270038` | placeholder | 5 | 0 | 10 | 15 |
| `bx/blockman` |  | 5 | 0 | 2 | 7 |
| `lib/spch/spchrule` |  | 5 | 0 | 0 | 5 |
| `mem/memalloc` |  | 5 | 0 | 0 | 5 |
| `mem/resize` |  | 5 | 0 | 0 | 5 |
| `realcore/std/cmn/locale` |  | 5 | 0 | 0 | 5 |
| `realcore/system/cmn/mutex2` |  | 5 | 0 | 0 | 5 |
| `realcore/system/cmn/systask` |  | 5 | 0 | 0 | 5 |
| `shape/cmn/unpackf` |  | 5 | 0 | 0 | 5 |
| `snd/cmn/smemman` |  | 4 | 1 | 0 | 5 |
| `sound/icepick/worldtrigger` |  | 5 | 0 | 0 | 5 |
| `_Unknown/tu_00109308` | placeholder | 4 | 0 | 3 | 7 |
| `_Unknown/tu_00112848` | placeholder | 4 | 0 | 0 | 4 |
| `_Unknown/tu_0013D6C0` | placeholder | 3 | 1 | 0 | 4 |
| `_Unknown/tu_0016E6B0` | placeholder | 4 | 0 | 1 | 5 |
| `_Unknown/tu_001F1520` | placeholder | 4 | 0 | 0 | 4 |
| `_Unknown/tu_00250368` | placeholder | 4 | 0 | 0 | 4 |
| `_Unknown/tu_002B7118` | placeholder | 4 | 0 | 0 | 4 |
| `_Unknown/tu_002CD798` | placeholder | 4 | 0 | 0 | 4 |
| `_Unknown/tu_002E3FE0` | placeholder | 4 | 0 | 0 | 4 |
| `_Unknown/tu_002E4CA0` | placeholder | 4 | 0 | 0 | 4 |
| `intersect/treedef` |  | 4 | 0 | 0 | 4 |
| `realcore/codec/cmn/unpack` |  | 4 | 0 | 0 | 4 |
| `realcore/file/cmn/loadpack` |  | 4 | 0 | 0 | 4 |
| `realcore/system/cmn/memfill` |  | 4 | 0 | 0 | 4 |
| `realcore/system/cmn/realexit` |  | 4 | 0 | 0 | 4 |
| `snd/cmn/salloc` |  | 4 | 0 | 0 | 4 |
| `snd/cmn/sserver` |  | 3 | 1 | 0 | 4 |
| `snd/cmn/ssysinit` |  | 4 | 0 | 0 | 4 |
| `snd/cmn/ssysreal` |  | 4 | 0 | 0 | 4 |
| `_Unknown/tu_00105BC0` | placeholder | 3 | 0 | 0 | 3 |
| `_Unknown/tu_00106500` | placeholder | 3 | 0 | 0 | 3 |
| `_Unknown/tu_001065C8` | placeholder | 3 | 0 | 0 | 3 |
| `_Unknown/tu_00106DC8` | placeholder | 3 | 0 | 0 | 3 |
| `_Unknown/tu_00115A30` | placeholder | 3 | 0 | 0 | 3 |
| `_Unknown/tu_00161720` | placeholder | 3 | 0 | 0 | 3 |
| `_Unknown/tu_00168360` | placeholder | 3 | 0 | 0 | 3 |
| `_Unknown/tu_0016E518` | placeholder | 3 | 0 | 0 | 3 |
| `_Unknown/tu_001859C0` | placeholder | 3 | 0 | 0 | 3 |
| `_Unknown/tu_00200390` | placeholder | 3 | 0 | 0 | 3 |
| `_Unknown/tu_00238DD0` | placeholder | 3 | 0 | 0 | 3 |
| `_Unknown/tu_002BAB58` | placeholder | 3 | 0 | 2 | 5 |
| `_Unknown/tu_002D65F0` | placeholder | 2 | 1 | 0 | 3 |
| `_Unknown/tu_002E13F8` | placeholder | 3 | 0 | 0 | 3 |
| `_Unknown/unk_00181AB8` | placeholder | 3 | 0 | 0 | 3 |
| `lib/path/pathdebug` |  | 3 | 0 | 0 | 3 |
| `lib/spch/spchrslv` |  | 3 | 0 | 0 | 3 |
| `lib/spch/spchsamp` |  | 3 | 0 | 0 | 3 |
| `realcore/system/cmn/abortmsg` |  | 3 | 0 | 0 | 3 |
| `realcore/system/cmn/memmove` |  | 3 | 0 | 0 | 3 |
| `realcore/system/cmn/ssort` |  | 3 | 0 | 0 | 3 |
| `snd/cmn/ssysserv` |  | 3 | 0 | 0 | 3 |
| `snd/cmn/stagpat` |  | 2 | 1 | 0 | 3 |
| `snd/mix/sfclip` |  | 3 | 0 | 0 | 3 |
| `snd/mix/supf` |  | 3 | 0 | 0 | 3 |
| `snd/mix/supmutlf` |  | 3 | 0 | 0 | 3 |
| `_Unknown/tu_00108310` | placeholder | 2 | 0 | 0 | 2 |
| `_Unknown/tu_001166F0` | placeholder | 2 | 0 | 0 | 2 |
| `_Unknown/tu_00123FC8` | placeholder | 2 | 0 | 0 | 2 |
| `_Unknown/tu_00182060` | placeholder | 2 | 0 | 1 | 3 |
| `_Unknown/tu_0019E7A0` | placeholder | 2 | 0 | 0 | 2 |
| `_Unknown/tu_001C7290` | placeholder | 2 | 0 | 0 | 2 |
| `_Unknown/tu_001CAEF8` | placeholder | 2 | 0 | 0 | 2 |
| `_Unknown/tu_002008F8` | placeholder | 2 | 0 | 1 | 3 |
| `_Unknown/tu_0020D928` | placeholder | 2 | 0 | 0 | 2 |
| `_Unknown/tu_0022E5A8` | placeholder | 2 | 0 | 0 | 2 |
| `_Unknown/tu_00261030` | placeholder | 2 | 0 | 3 | 5 |
| `_Unknown/tu_00269A70` | placeholder | 2 | 0 | 0 | 2 |
| `_Unknown/tu_002C2088` | placeholder | 1 | 1 | 0 | 2 |
| `_Unknown/tu_002C34D8` | placeholder | 2 | 0 | 0 | 2 |
| `_Unknown/tu_002D0A80` | placeholder | 2 | 0 | 0 | 2 |
| `_Unknown/tu_002D2DB0` | placeholder | 2 | 0 | 0 | 2 |
| `_Unknown/tu_002E39D0` | placeholder | 2 | 0 | 0 | 2 |
| `_Unknown/tu_002F44E0` | placeholder | 2 | 0 | 26 | 28 |
| `_Unknown/unk_002FB528` | placeholder | 2 | 0 | 0 | 2 |
| `bx/core/hashname` |  | 2 | 0 | 0 | 2 |
| `shape/cmn/locatshp` |  | 2 | 0 | 0 | 2 |
| `shape/cmn/shplongname` |  | 2 | 0 | 0 | 2 |
| `shape/cmn/shpsubs` |  | 2 | 0 | 0 | 2 |
| `snd/cmn/SNDI_findprime` |  | 2 | 0 | 0 | 2 |
| `snd/cmn/sattrdef` |  | 2 | 0 | 0 | 2 |
| `snd/cmn/sbadd` |  | 2 | 0 | 0 | 2 |
| `snd/cmn/sballoc` |  | 2 | 0 | 0 | 2 |
| `snd/cmn/sclcptch` |  | 2 | 0 | 0 | 2 |
| `snd/cmn/sclnt100` |  | 2 | 0 | 0 | 2 |
| `snd/cmn/sctlfilt` |  | 2 | 0 | 0 | 2 |
| `snd/cmn/seffect` |  | 1 | 1 | 0 | 2 |
| `snd/cmn/sgettag` |  | 2 | 0 | 0 | 2 |
| `snd/cmn/smath64` |  | 2 | 0 | 0 | 2 |
| `snd/cmn/sstovrhd` |  | 2 | 0 | 0 | 2 |
| `snd/mix/sinitut` |  | 2 | 0 | 0 | 2 |
| `snd/mix/smixptch` |  | 1 | 1 | 0 | 2 |
| `snd/mix/suplf` |  | 2 | 0 | 0 | 2 |
| `snd/mix/supmutf` |  | 2 | 0 | 0 | 2 |
| `snd/mix/suppf` |  | 2 | 0 | 0 | 2 |
| `_Unknown/tu_00102800` | placeholder | 1 | 0 | 0 | 1 |
| `_Unknown/tu_001055F0` | placeholder | 1 | 0 | 0 | 1 |
| `_Unknown/tu_00106668` | placeholder | 1 | 0 | 0 | 1 |
| `_Unknown/tu_00107628` | placeholder | 1 | 0 | 0 | 1 |
| `_Unknown/tu_00108378` | placeholder | 1 | 0 | 0 | 1 |
| `_Unknown/tu_0010AFE8` | placeholder | 1 | 0 | 0 | 1 |
| `_Unknown/tu_00115100` | placeholder | 0 | 1 | 0 | 1 |
| `_Unknown/tu_00124DD0` | placeholder | 1 | 0 | 0 | 1 |
| `_Unknown/tu_00126FC0` | placeholder | 1 | 0 | 0 | 1 |
| `_Unknown/tu_0016DF40` | placeholder | 1 | 0 | 0 | 1 |
| `_Unknown/tu_0016E4C0` | placeholder | 1 | 0 | 0 | 1 |
| `_Unknown/tu_0016E830` | placeholder | 1 | 0 | 0 | 1 |
| `_Unknown/tu_0016E870` | placeholder | 1 | 0 | 0 | 1 |
| `_Unknown/tu_001790B8` | placeholder | 1 | 0 | 0 | 1 |
| `_Unknown/tu_00179138` | placeholder | 1 | 0 | 0 | 1 |
| `_Unknown/tu_001791B8` | placeholder | 1 | 0 | 0 | 1 |
| `_Unknown/tu_001820B0` | placeholder | 1 | 0 | 0 | 1 |
| `_Unknown/tu_00186AB0` | placeholder | 1 | 0 | 3 | 4 |
| `_Unknown/tu_00196B18` | placeholder | 1 | 0 | 0 | 1 |
| `_Unknown/tu_00196BE8` | placeholder | 1 | 0 | 0 | 1 |
| `_Unknown/tu_00196C50` | placeholder | 1 | 0 | 0 | 1 |
| `_Unknown/tu_00196CB8` | placeholder | 1 | 0 | 0 | 1 |
| `_Unknown/tu_00196D88` | placeholder | 1 | 0 | 0 | 1 |
| `_Unknown/tu_00196E58` | placeholder | 1 | 0 | 0 | 1 |
| `_Unknown/tu_001D9BA8` | placeholder | 1 | 0 | 0 | 1 |
| `_Unknown/tu_00203E88` | placeholder | 1 | 0 | 0 | 1 |
| `_Unknown/tu_002086D8` | placeholder | 1 | 0 | 0 | 1 |
| `_Unknown/tu_0020C538` | placeholder | 1 | 0 | 0 | 1 |
| `_Unknown/tu_00227B00` | placeholder | 1 | 0 | 0 | 1 |
| `_Unknown/tu_00228F88` | placeholder | 1 | 0 | 0 | 1 |
| `_Unknown/tu_0022A3C8` | placeholder | 1 | 0 | 0 | 1 |
| `_Unknown/tu_0022E4E0` | placeholder | 1 | 0 | 0 | 1 |
| `_Unknown/tu_0022E550` | placeholder | 1 | 0 | 0 | 1 |
| `_Unknown/tu_00235F48` | placeholder | 1 | 0 | 0 | 1 |
| `_Unknown/tu_00238AF0` | placeholder | 1 | 0 | 0 | 1 |
| `_Unknown/tu_0025D7F0` | placeholder | 1 | 0 | 0 | 1 |
| `_Unknown/tu_00261120` | placeholder | 1 | 0 | 0 | 1 |
| `_Unknown/tu_0026CF60` | placeholder | 1 | 0 | 0 | 1 |
| `_Unknown/tu_002714C0` | placeholder | 1 | 0 | 0 | 1 |
| `_Unknown/tu_002C3730` | placeholder | 0 | 1 | 0 | 1 |
| `_Unknown/tu_002DECAC` | placeholder | 1 | 0 | 1 | 2 |
| `_Unknown/tu_002E12A0` | placeholder | 1 | 0 | 0 | 1 |
| `_Unknown/unk_00106DC0` | placeholder | 1 | 0 | 0 | 1 |
| `_Unknown/unk_0010AFE0` | placeholder | 1 | 0 | 0 | 1 |
| `_Unknown/unk_0014F508` | placeholder | 1 | 0 | 0 | 1 |
| `_Unknown/unk_001790B0` | placeholder | 1 | 0 | 0 | 1 |
| `_Unknown/unk_00186BA8` | placeholder | 1 | 0 | 0 | 1 |
| `_Unknown/unk_00250420` | placeholder | 1 | 0 | 0 | 1 |
| `_Unknown/unk_00265ED0` | placeholder | 1 | 0 | 0 | 1 |
| `bx/core/logprint` |  | 1 | 0 | 0 | 1 |
| `mem/memblock` |  | 1 | 0 | 0 | 1 |
| `mem/memfree` |  | 1 | 0 | 0 | 1 |
| `realcore/codec/cmn/refdecode` |  | 1 | 0 | 0 | 1 |
| `realcore/system/cmn/memcopy` | descriptive | 1 | 0 | 1 | 2 |
| `shape/cmn/cluttype` |  | 1 | 0 | 0 | 1 |
| `shape/cmn/shptype` |  | 1 | 0 | 0 | 1 |
| `snd/cmn/SNDI_cos` |  | 1 | 0 | 0 | 1 |
| `snd/cmn/SNDI_sin` |  | 1 | 0 | 0 | 1 |
| `snd/cmn/s3dlow` |  | 1 | 0 | 0 | 1 |
| `snd/cmn/sautovol` |  | 1 | 0 | 0 | 1 |
| `snd/cmn/sbend` |  | 1 | 0 | 0 | 1 |
| `snd/cmn/sbhdrcpy` |  | 1 | 0 | 0 | 1 |
| `snd/cmn/sbhdrsze` |  | 1 | 0 | 0 | 1 |
| `snd/cmn/sbnkuse` |  | 1 | 0 | 0 | 1 |
| `snd/cmn/sbpatinf` |  | 1 | 0 | 0 | 1 |
| `snd/cmn/sbplay` |  | 1 | 0 | 0 | 1 |
| `snd/cmn/sbremove` |  | 1 | 0 | 0 | 1 |
| `snd/cmn/sbvalid` |  | 1 | 0 | 0 | 1 |
| `snd/cmn/sfxlevel` |  | 1 | 0 | 0 | 1 |
| `snd/cmn/sgetdata` |  | 1 | 0 | 0 | 1 |
| `snd/cmn/slib` |  | 1 | 0 | 0 | 1 |
| `snd/cmn/smasterv` |  | 1 | 0 | 0 | 1 |
| `snd/cmn/smidaz` |  | 1 | 0 | 0 | 1 |
| `snd/cmn/smidplay` |  | 1 | 0 | 0 | 1 |
| `snd/cmn/smidptch` |  | 1 | 0 | 0 | 1 |
| `snd/cmn/sover` |  | 1 | 0 | 0 | 1 |
| `snd/cmn/spantoaz` |  | 1 | 0 | 0 | 1 |
| `snd/cmn/spat2hdr` |  | 1 | 0 | 0 | 1 |
| `snd/cmn/spatkey` |  | 1 | 0 | 0 | 1 |
| `snd/cmn/spitch` |  | 1 | 0 | 0 | 1 |
| `snd/cmn/spktctoh` |  | 1 | 0 | 0 | 1 |
| `snd/cmn/splysdef` |  | 1 | 0 | 0 | 1 |
| `snd/cmn/srandom` |  | 1 | 0 | 0 | 1 |
| `snd/cmn/srelease` |  | 1 | 0 | 0 | 1 |
| `snd/cmn/srender` |  | 0 | 1 | 0 | 1 |
| `snd/cmn/sresopat` |  | 1 | 0 | 0 | 1 |
| `snd/cmn/srrange` |  | 1 | 0 | 0 | 1 |
| `snd/cmn/sseqavol` |  | 1 | 0 | 0 | 1 |
| `snd/cmn/sseqpaus` |  | 1 | 0 | 0 | 1 |
| `snd/cmn/sseqres` |  | 1 | 0 | 0 | 1 |
| `snd/cmn/sseqstat` |  | 1 | 0 | 0 | 1 |
| `snd/cmn/sseqvol` |  | 1 | 0 | 0 | 1 |
| `snd/cmn/sst3dpos` |  | 1 | 0 | 0 | 1 |
| `snd/cmn/sstautov` |  | 1 | 0 | 0 | 1 |
| `snd/cmn/ssthold` |  | 1 | 0 | 0 | 1 |
| `snd/cmn/sstop` |  | 1 | 0 | 0 | 1 |
| `snd/cmn/sstopall` |  | 1 | 0 | 0 | 1 |
| `snd/cmn/sstpmult` |  | 1 | 0 | 0 | 1 |
| `snd/cmn/sstrstat` |  | 1 | 0 | 0 | 1 |
| `snd/cmn/sstsetgl` |  | 1 | 0 | 0 | 1 |
| `snd/cmn/sststat` |  | 1 | 0 | 0 | 1 |
| `snd/cmn/sstvol` |  | 1 | 0 | 0 | 1 |
| `snd/cmn/stimerem` |  | 1 | 0 | 0 | 1 |
| `snd/cmn/stpparse` |  | 1 | 0 | 0 | 1 |
| `snd/cmn/svol` |  | 1 | 0 | 0 | 1 |
| `snd/extern/coda/ps2/lpcsynthesis` |  | 1 | 0 | 0 | 1 |
| `snd/mix/sinit16` |  | 1 | 0 | 0 | 1 |
| `snd/mix/sinitxa` |  | 1 | 0 | 0 | 1 |
| `snd/mix/smixclip` |  | 1 | 0 | 0 | 1 |
| `snd/mix/smixfilt` |  | 1 | 0 | 0 | 1 |
| `snd/mix/smixfram` |  | 1 | 0 | 0 | 1 |
| `snd/mix/smixhip` |  | 1 | 0 | 0 | 1 |

## Full per-file breakdown

Every file. Matching and Partial functions are listed individually with their match percentage; Not started functions are only counted.

### `_Unknown/tu_001000B8` (placeholder)

6 matching, 1 partial, 0 not started (7 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cSpinControl::func_00102158(tControlCmd const &)` | Matching | 100.00% | 1704 |
| `cSpinControl::gainFocus(int)` | Matching | 100.00% | 880 |
| `cNaturalAirControl::gainFocus(int)` | Matching | 100.00% | 40 |
| `cNaturalAirControl::readFromReplayFrame(cBxReplayFrame *)` | Matching | 100.00% | 24 |
| `cNaturalAirControl::update(tControlCmd const &)` | Matching | 100.00% | 1144 |
| `cNaturalAirControl::writeToReplayFrame(cBxReplayFrame *)` | Matching | 100.00% | 40 |
| `cSpinControl::update(tControlCmd const &)` | Partial | 99.87% | 6224 |

### `_Unknown/tu_00102800` (placeholder)

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cSpinControl::func_00102800` | Matching | 100.00% | 464 |

### `_Unknown/tu_001029D0` (placeholder)

6 matching, 0 partial, 1 not started (7 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `global constructors keyed to cSpinControl::loseFocus(int)` | Matching | 100.00% | 128 |
| `func_00102E80(tquat const &, tquat const &)` | Matching | 100.00% | 208 |
| `func_00102F80(const t3Vector&, float)` | Matching | 100.00% | 48 |
| `cSpinControl::loseFocus(int)` | Matching | 100.00% | 1008 |
| `cSpinControl::readFromReplayFrame(cBxReplayFrame *)` | Matching | 100.00% | 24 |
| `cSpinControl::writeToReplayFrame(cBxReplayFrame *)` | Matching | 100.00% | 40 |

### `_Unknown/tu_00102FB0` (placeholder)

30 matching, 2 partial, 0 not started (32 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cCruiseControl::func_001033D0` | Matching | 100.00% | 656 |
| `cCruiseControl::func_00103660` | Matching | 100.00% | 1320 |
| `cCruiseControl::func_00103B88` | Matching | 100.00% | 752 |
| `cLandNormalControl::func_001049A0(float)` | Matching | 100.00% | 88 |
| `cBumpControl::gainFocus(int)` | Matching | 100.00% | 32 |
| `cCruiseControl::gainFocus(int)` | Matching | 100.00% | 24 |
| `cPrewindControl::gainFocus(int)` | Matching | 100.00% | 120 |
| `cLandHardControl::gainFocus(int)` | Matching | 100.00% | 8 |
| `cLandNormalControl::gainFocus(int)` | Matching | 100.00% | 1088 |
| `cChangeFakieControl::gainFocus(int)` | Matching | 100.00% | 376 |
| `cBumpControl::loseFocus(int)` | Matching | 100.00% | 48 |
| `cJumpControl::loseFocus(int)` | Matching | 100.00% | 8 |
| `cCruiseControl::loseFocus(int)` | Matching | 100.00% | 16 |
| `cPrewindControl::loseFocus(int)` | Matching | 100.00% | 72 |
| `cLandHardControl::loseFocus(int)` | Matching | 100.00% | 112 |
| `cLandNormalControl::loseFocus(int)` | Matching | 100.00% | 48 |
| `cChangeFakieControl::loseFocus(int)` | Matching | 100.00% | 24 |
| `cFakieCruiseControl::loseFocus(int)` | Matching | 100.00% | 40 |
| `cBumpControl::readFromReplayFrame(cBxReplayFrame *)` | Matching | 100.00% | 24 |
| `cCruiseControl::readFromReplayFrame(cBxReplayFrame *)` | Matching | 100.00% | 24 |
| `cLandNormalControl::readFromReplayFrame(cBxReplayFrame *)` | Matching | 100.00% | 24 |
| `cBumpControl::update(tControlCmd const &)` | Matching | 100.00% | 472 |
| `cJumpControl::update(tControlCmd const &)` | Matching | 100.00% | 208 |
| `cCruiseControl::update(tControlCmd const &)` | Matching | 100.00% | 1016 |
| `cLandHardControl::update(tControlCmd const &)` | Matching | 100.00% | 416 |
| `cLandNormalControl::update(tControlCmd const &)` | Matching | 100.00% | 456 |
| `cChangeFakieControl::update(tControlCmd const &)` | Matching | 100.00% | 328 |
| `cBumpControl::writeToReplayFrame(cBxReplayFrame *)` | Matching | 100.00% | 40 |
| `cCruiseControl::writeToReplayFrame(cBxReplayFrame *)` | Matching | 100.00% | 40 |
| `cLandNormalControl::writeToReplayFrame(cBxReplayFrame *)` | Matching | 100.00% | 40 |
| `cPrewindControl::update(tControlCmd const &)` | Partial | 99.64% | 1216 |
| `cFakieCruiseControl::update(tControlCmd const &)` | Partial | 96.83% | 656 |

### `_Unknown/tu_001055F0` (placeholder)

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cPrewindControl::func_001055F0` | Matching | 100.00% | 1136 |

### `_Unknown/tu_00105A60` (placeholder)

5 matching, 0 partial, 0 not started (5 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `global constructors keyed to cPrewindControl::func_00105A60(float, int, tBoarderValue *, float)` | Matching | 100.00% | 128 |
| `cPrewindControl::func_00105A60(float, int, tBoarderValue *, float)` | Matching | 100.00% | 112 |
| `func_00105B90(float, const t4Vector&)` | Matching | 100.00% | 48 |
| `cPrewindControl::readFromReplayFrame(cBxReplayFrame *)` | Matching | 100.00% | 24 |
| `cPrewindControl::writeToReplayFrame(cBxReplayFrame *)` | Matching | 100.00% | 40 |

### `_Unknown/tu_00105BC0` (placeholder)

3 matching, 0 partial, 0 not started (3 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cGate2BaseControl::gainFocus(int)` | Matching | 100.00% | 64 |
| `cSitAndWaitControl::update(tControlCmd const &)` | Matching | 100.00% | 160 |
| `cGetupFromSitControl::update(tControlCmd const &)` | Matching | 100.00% | 288 |

### `_Unknown/tu_00105DC0` (placeholder)

8 matching, 1 partial, 0 not started (9 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `global constructors keyed to cGate2BaseControl::update(tControlCmd const &)` | Matching | 100.00% | 128 |
| `cGateLaunchControl::gainFocus(int)` | Matching | 100.00% | 136 |
| `cGateAnticipateControl::gainFocus(int)` | Matching | 100.00% | 16 |
| `cGateAnticipateControl::loseFocus(int)` | Matching | 100.00% | 168 |
| `cGateAnticipateControl::readFromReplayFrame(cBxReplayFrame *)` | Matching | 100.00% | 24 |
| `cGate2BaseControl::update(tControlCmd const &)` | Matching | 100.00% | 392 |
| `cGateAnticipateControl::update(tControlCmd const &)` | Matching | 100.00% | 488 |
| `cGateAnticipateControl::writeToReplayFrame(cBxReplayFrame *)` | Matching | 100.00% | 40 |
| `cGateLaunchControl::update(tControlCmd const &)` | Partial | 98.79% | 464 |

### `_Unknown/tu_00106500` (placeholder)

3 matching, 0 partial, 0 not started (3 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `global constructors keyed to cLessonWaitControl::gainFocus(int)` | Matching | 100.00% | 128 |
| `cLessonWaitControl::gainFocus(int)` | Matching | 100.00% | 64 |
| `cLessonWaitControl::update(tControlCmd const &)` | Matching | 100.00% | 8 |

### `_Unknown/tu_001065C8` (placeholder)

3 matching, 0 partial, 0 not started (3 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cFinishLineControl::func_001065C8` | Matching | 100.00% | 40 |
| `cFinishLineControl::func_001065F0` | Matching | 100.00% | 16 |
| `cFinishLineControl::gainFocus(int)` | Matching | 100.00% | 104 |

### `_Unknown/tu_00106668` (placeholder)

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cFinishLineControl::update(tControlCmd const &)` | Matching | 100.00% | 920 |

### `_Unknown/tu_00106A00` (placeholder)

9 matching, 0 partial, 0 not started (9 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `global constructors keyed to cFinishLineControl::writeToReplayFrame(cBxReplayFrame *)` | Matching | 100.00% | 168 |
| `cResetWaitControl::gainFocus(int)` | Matching | 100.00% | 8 |
| `cResetWaitControl::loseFocus(int)` | Matching | 100.00% | 64 |
| `cResetWaitControl::readFromReplayFrame(cBxReplayFrame *)` | Matching | 100.00% | 24 |
| `cFinishLineControl::readFromReplayFrame(cBxReplayFrame *)` | Matching | 100.00% | 24 |
| `cVoidControl::update(tControlCmd const &)` | Matching | 100.00% | 8 |
| `cResetWaitControl::update(tControlCmd const &)` | Matching | 100.00% | 584 |
| `cResetWaitControl::writeToReplayFrame(cBxReplayFrame *)` | Matching | 100.00% | 40 |
| `cFinishLineControl::writeToReplayFrame(cBxReplayFrame *)` | Matching | 100.00% | 40 |

### `_Unknown/tu_00106DC8` (placeholder)

3 matching, 0 partial, 0 not started (3 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cRailSlideControl::gainFocus(int)` | Matching | 100.00% | 1560 |
| `cRailSlideControl::loseFocus(int)` | Matching | 100.00% | 56 |
| `cRailSlideControl::update(tControlCmd const &)` | Matching | 100.00% | 528 |

### `_Unknown/tu_00107628` (placeholder)

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cRailSlideControl::func_00107628` | Matching | 100.00% | 264 |

### `_Unknown/tu_00107730` (placeholder)

5 matching, 0 partial, 0 not started (5 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `global constructors keyed to cRailSlideControl::func_00107730(int)` | Matching | 100.00% | 128 |
| `cRailSlideControl::func_00107730(int)` | Matching | 100.00% | 2200 |
| `cRailSlideControl::func_00107FC8` | Matching | 100.00% | 136 |
| `cRailSlideControl::readFromReplayFrame(cBxReplayFrame *)` | Matching | 100.00% | 24 |
| `cRailSlideControl::writeToReplayFrame(cBxReplayFrame *)` | Matching | 100.00% | 40 |

### `_Unknown/tu_00108110` (placeholder)

6 matching, 0 partial, 0 not started (6 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `global constructors keyed to cWipeOutControl::gainFocus(int)` | Matching | 100.00% | 128 |
| `cWipeOutControl::gainFocus(int)` | Matching | 100.00% | 48 |
| `cWipeOutControl::loseFocus(int)` | Matching | 100.00% | 8 |
| `cWipeOutRecoverControl::loseFocus(int)` | Matching | 100.00% | 16 |
| `cWipeOutControl::update(tControlCmd const &)` | Matching | 100.00% | 80 |
| `cWipeOutRecoverControl::update(tControlCmd const &)` | Matching | 100.00% | 232 |

### `_Unknown/tu_00108310` (placeholder)

2 matching, 0 partial, 0 not started (2 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cAirMotion::gainFocus(int)` | Matching | 100.00% | 88 |
| `cAirMotion::loseFocus(int)` | Matching | 100.00% | 16 |

### `_Unknown/tu_00108378` (placeholder)

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cAirMotion::resolve` | Matching | 100.00% | 3984 |

### `_Unknown/tu_00109308` (placeholder)

4 matching, 0 partial, 3 not started (7 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `global constructors keyed to cAirMotion::func_00109308(float, float, float)` | Matching | 100.00% | 128 |
| `cAirMotion::func_00109308(float, float, float)` | Matching | 100.00% | 864 |
| `cAirMotion::readFromReplayFrame(cBxReplayFrame *)` | Matching | 100.00% | 24 |
| `cAirMotion::writeToReplayFrame(cBxReplayFrame *)` | Matching | 100.00% | 40 |

### `_Unknown/tu_00109858` (placeholder)

10 matching, 0 partial, 1 not started (11 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `global constructors keyed to D_0031D308` | Matching | 100.00% | 152 |
| `cGroundMotion::gainFocus(int)` | Matching | 100.00% | 32 |
| `cGroundMotion::getBoostForce(tAIUnknown24 const *)` | Matching | 100.00% | 872 |
| `cGroundMotion::getDigForce(tAIUnknown24 const *, float, float, float)` | Matching | 100.00% | 480 |
| `cGroundMotion::getSlipForce(tAIUnknown24 const *, float, float)` | Matching | 100.00% | 576 |
| `cGroundMotion::getSnowForce(tAIUnknown24 const *, float, float, float)` | Matching | 100.00% | 216 |
| `cGroundMotion::loseFocus(int)` | Matching | 100.00% | 16 |
| `cGroundMotion::readFromReplayFrame(cBxReplayFrame *)` | Matching | 100.00% | 24 |
| `cGroundMotion::resolve` | Matching | 100.00% | 3568 |
| `cGroundMotion::writeToReplayFrame(cBxReplayFrame *)` | Matching | 100.00% | 40 |

### `_Unknown/tu_0010AFE8` (placeholder)

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `func_0010AFE8` | Matching | 100.00% | 128 |

### `_Unknown/tu_0010B068` (placeholder)

5 matching, 1 partial, 3 not started (9 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `global constructors keyed to cRailSlideMotion::gainFocus(int)` | Matching | 100.00% | 128 |
| `cRailSlideMotion::gainFocus(int)` | Matching | 100.00% | 40 |
| `cRailSlideMotion::loseFocus(int)` | Matching | 100.00% | 64 |
| `cRailSlideMotion::readFromReplayFrame(cBxReplayFrame *)` | Matching | 100.00% | 24 |
| `cRailSlideMotion::writeToReplayFrame(cBxReplayFrame *)` | Matching | 100.00% | 40 |
| `cRailSlideMotion::resolve` | Partial | 99.40% | 3984 |

### `_Unknown/tu_0010C198` (placeholder)

25 matching, 1 partial, 5 not started (31 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `global constructors keyed to cWipeOutMotion::gainFocus(int)` | Matching | 100.00% | 128 |
| `tquat::tquat(void)` | Matching | 100.00% | 8 |
| `t4Vector::t4Vector(void)` | Matching | 100.00% | 8 |
| `cWipeOutMotion::func_0010D6F8` | Matching | 100.00% | 992 |
| `cWipeOutMotion::func_0010DAD8` | Matching | 100.00% | 464 |
| `cWipeOutMotion::func_0010DCA8(float, tIntersectInfo *)` | Matching | 100.00% | 1256 |
| `cWipeOutMotion::func_0010EBC8(cBoarder *)` | Matching | 100.00% | 8 |
| `cWipeOutMotion::func_0010EBD0(cControllerNode *)` | Matching | 100.00% | 408 |
| `cWipeOutMotion::func_0010ED68(cRollerNode *)` | Matching | 100.00% | 1040 |
| `cWipeOutMotion::func_0010F178` | Matching | 100.00% | 2088 |
| `cWipeOutMotion::func_0010F9A0` | Matching | 100.00% | 744 |
| `cWipeOutMotion::func_0010FC88(tAIUnknown24 const *, float, float)` | Matching | 100.00% | 208 |
| `cWipeOutMotion::func_0010FD58` | Matching | 100.00% | 1128 |
| `cRigidBody::func_00110830(t4Vector const &)` | Matching | 100.00% | 8 |
| `cBroadPhasePair::func_00110838(cBroadPhaseBox *)` | Matching | 100.00% | 16 |
| `cWipeOutMotion::gainFocus(int)` | Matching | 100.00% | 344 |
| `cWipeOutRecoverMotion::gainFocus(int)` | Matching | 100.00% | 48 |
| `cWipeOutMotion::loseFocus(int)` | Matching | 100.00% | 120 |
| `cWipeOutRecoverMotion::loseFocus(int)` | Matching | 100.00% | 56 |
| `cWipeOutMotion::readFromReplayFrame(cBxReplayFrame *)` | Matching | 100.00% | 72 |
| `cWipeOutRecoverMotion::readFromReplayFrame(cBxReplayFrame *)` | Matching | 100.00% | 24 |
| `cWipeOutMotion::resolve` | Matching | 100.00% | 5008 |
| `cWipeOutRecoverMotion::resolve` | Matching | 100.00% | 1192 |
| `cWipeOutMotion::writeToReplayFrame(cBxReplayFrame *)` | Matching | 100.00% | 88 |
| `cWipeOutRecoverMotion::writeToReplayFrame(cBxReplayFrame *)` | Matching | 100.00% | 40 |
| `cWipeOutMotion::func_0010E190(float, tIntersectInfo *)` | Partial | 99.84% | 2616 |

### `_Unknown/tu_00112848` (placeholder)

4 matching, 0 partial, 0 not started (4 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cAI::func_00112848` | Matching | 100.00% | 112 |
| `cAI::func_001128B8` | Matching | 100.00% | 104 |
| `cAI::func_00112920` | Matching | 100.00% | 464 |
| `cPreRaceHandler::func_00112AF0(cAI &)` | Matching | 100.00% | 152 |

### `_Unknown/tu_00114C00` (placeholder)

14 matching, 0 partial, 6 not started (20 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cSelectLessonHandler::OnGainState(cAI &)` | Matching | 100.00% | 8 |
| `cReplayEndRaceHandler::OnGainState(cAI &)` | Matching | 100.00% | 8 |
| `cAIStateHandler::OnLoseState(cAI &)` | Matching | 100.00% | 8 |
| `cSelectLessonHandler::OnLoseState(cAI &)` | Matching | 100.00% | 8 |
| `cSelectLessonHandler::OnUpdate(cAI &)` | Matching | 100.00% | 8 |
| `cReplayEndRaceHandler::OnUpdate(cAI &)` | Matching | 100.00% | 8 |
| `cAI::~cAI(void)` | Matching | 100.00% | 104 |
| `cAI::cAI(int)` | Matching | 100.00% | 208 |
| `__builtin_delete` | Matching | 100.00% | 64 |
| `cSelectLessonHandler type_info function` | Matching | 100.00% | 80 |
| `cAI type_info function` | Matching | 100.00% | 96 |
| `cAIState type_info function` | Matching | 100.00% | 120 |
| `tAIUnknownTable::func_00114F70` | Matching | 100.00% | 16 |
| `func_00115048` | Matching | 100.00% | 80 |

### `_Unknown/tu_00115100` (placeholder)

0 matching, 1 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cRaceHandler::func_00115100(cAI &)` | Partial | 99.52% | 2352 |

### `_Unknown/tu_00115A30` (placeholder)

3 matching, 0 partial, 0 not started (3 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `global constructors keyed to cEndRaceHandler::func_00115A30(cAI &)` | Matching | 100.00% | 208 |
| `cEndRaceHandler::func_00115A30(cAI &)` | Matching | 100.00% | 80 |
| `cRaceHandler::func_00115A80(cAI &)` | Matching | 100.00% | 616 |

### `_Unknown/tu_001166F0` (placeholder)

2 matching, 0 partial, 0 not started (2 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `global constructors keyed to cBoarder::func_001166F0(void)` | Matching | 100.00% | 128 |
| `cBoarder::func_001166F0` | Matching | 100.00% | 184 |

### `_Unknown/tu_00123A88` (placeholder)

7 matching, 1 partial, 0 not started (8 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `global constructors keyed to cAirPredictor::cAirPredictor(void)` | Matching | 100.00% | 128 |
| `cAirPredictor::cAirPredictor(void)` | Matching | 100.00% | 48 |
| `cAirPredictor::func_00123AB8` | Matching | 100.00% | 88 |
| `cAirPredictor::func_00123EC8` | Matching | 100.00% | 56 |
| `cAirPredictor::func_00123F00` | Matching | 100.00% | 8 |
| `cAirPredictor::func_00123F08(cBxReplayFrame *)` | Matching | 100.00% | 40 |
| `cAirPredictor::func_00123F30(cBxReplayFrame *)` | Matching | 100.00% | 24 |
| `cAirPredictor::func_00123B10` | Partial | 97.23% | 952 |

### `_Unknown/tu_00123FC8` (placeholder)

2 matching, 0 partial, 0 not started (2 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cBoarder::func_00123FC8` | Matching | 100.00% | 2392 |
| `cBoarder::func_00124920(cBoarder *, tAIUnknownSlot *, t4Vector const &, float)` | Matching | 100.00% | 1200 |

### `_Unknown/tu_00124DD0` (placeholder)

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cBoarder::func_00124DD0(t4Vector const &, int)` | Matching | 100.00% | 696 |

### `_Unknown/tu_00125088` (placeholder)

10 matching, 0 partial, 2 not started (12 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `global constructors keyed to cBoarder::func_00125088(void)` | Matching | 100.00% | 128 |
| `cBoarder::func_00125088` | Matching | 100.00% | 1816 |
| `cBoarder::func_001257A0(t4Vector const &)` | Matching | 100.00% | 608 |
| `cBoarder::func_00125A00(tInstanceRecord *, tAIUnknownWipeOut const &, tIntersectInfo const &, float)` | Matching | 100.00% | 584 |
| `cBoarder::func_00125C48(t4Vector const &)` | Matching | 100.00% | 112 |
| `cBoarder::func_00125CB8` | Matching | 100.00% | 1432 |
| `cBoarder::func_00126250` | Matching | 100.00% | 752 |
| `cBoarder::func_00126540(tAIUnknownWipeOut const &, t4Vector const &, float)` | Matching | 100.00% | 520 |
| `cBoarder::func_00126748` | Matching | 100.00% | 88 |
| `cBoarder::func_001267A0(t4Vector const &)` | Matching | 100.00% | 232 |

### `_Unknown/tu_00126948` (placeholder)

6 matching, 0 partial, 0 not started (6 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cBoarder::func_00126948(float)` | Matching | 100.00% | 384 |
| `cBoarder::func_00126AC8(float)` | Matching | 100.00% | 112 |
| `cBoarder::func_00126B38(float, float)` | Matching | 100.00% | 200 |
| `cBoarder::func_00126C00(float)` | Matching | 100.00% | 120 |
| `cBoarder::func_00126C78(float)` | Matching | 100.00% | 440 |
| `cBoarder::func_00126E30` | Matching | 100.00% | 400 |

### `_Unknown/tu_00126FC0` (placeholder)

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cBoarder::func_00126FC0` | Matching | 100.00% | 728 |

### `_Unknown/tu_00127298` (placeholder)

7 matching, 0 partial, 0 not started (7 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `global constructors keyed to cBoarder::func_00127298(void)` | Matching | 100.00% | 128 |
| `cBoarder::func_00127298` | Matching | 100.00% | 80 |
| `cBoarder::func_001272E8(bool, int)` | Matching | 100.00% | 1584 |
| `cBoarder::func_00127918(float, float)` | Matching | 100.00% | 1008 |
| `cBoarder::func_00127D08` | Matching | 100.00% | 376 |
| `cBoarder::func_00127E80` | Matching | 100.00% | 720 |
| `cBoarder::func_00128150` | Matching | 100.00% | 672 |

### `_Unknown/tu_00128470` (placeholder)

15 matching, 2 partial, 0 not started (17 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `global constructors keyed to cBoarder::func_00128470(void)` | Matching | 100.00% | 128 |
| `cBoarder::func_00128470` | Matching | 100.00% | 112 |
| `cBoarder::func_001284E0(float)` | Matching | 100.00% | 1336 |
| `func_00128A18(t4Vector const &, t4Vector const &)` | Matching | 100.00% | 208 |
| `cBoarder::func_00128AE8` | Matching | 100.00% | 824 |
| `cBoarder::func_00128E20` | Matching | 100.00% | 112 |
| `cBoarder::func_00128E90(t4Vector const &, float)` | Matching | 100.00% | 376 |
| `cBoarder::func_00129008` | Matching | 100.00% | 1272 |
| `cBoarder::func_00129500` | Matching | 100.00% | 296 |
| `cBoarder::func_0012B340(t4Vector &, t4Vector &, float, int)` | Matching | 100.00% | 1848 |
| `cBoarder::func_0012BA78(t4Vector const &, float &, float &)` | Matching | 100.00% | 1128 |
| `cBoarder::func_0012BEE0` | Matching | 100.00% | 272 |
| `func_0012C070(t4Vector*, float, float, float, float)` | Matching | 100.00% | 24 |
| `func_0012C088(const t4Vector&, float)` | Matching | 100.00% | 48 |
| `func_0012C0B8(const t3Vector&, float)` | Matching | 100.00% | 48 |
| `cBoarder::func_00129628` | Partial | 99.88% | 6128 |
| `cBoarder::func_0012AE18(float)` | Partial | 97.20% | 1320 |

### `_Unknown/tu_0012C0E8` (placeholder)

31 matching, 8 partial, 0 not started (39 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cAIUnknown3E0Part0::~cAIUnknown3E0Part0(void)` | Matching | 100.00% | 32 |
| `cAIUnknown3E0PartB600::~cAIUnknown3E0PartB600(void)` | Matching | 100.00% | 32 |
| `cAIUnknown3E0Part0::cAIUnknown3E0Part0(void)` | Matching | 100.00% | 112 |
| `cAIUnknown3E0Part1C20::cAIUnknown3E0Part1C20(void)` | Matching | 100.00% | 144 |
| `cAIUnknown3E0Part4B60::cAIUnknown3E0Part4B60(void)` | Matching | 100.00% | 80 |
| `cAIUnknown3E0Part8020::cAIUnknown3E0Part8020(void)` | Matching | 100.00% | 80 |
| `cAIUnknown3E0Part99B0::cAIUnknown3E0Part99B0(void)` | Matching | 100.00% | 120 |
| `cAIUnknown3E0PartA320::cAIUnknown3E0PartA320(void)` | Matching | 100.00% | 144 |
| `cAIUnknown3E0PartB600::cAIUnknown3E0PartB600(void)` | Matching | 100.00% | 112 |
| `cAIUnknown3E0PartA320::func_0012C178` | Matching | 100.00% | 24 |
| `cAIUnknown3E0PartA320::func_0012C190(tBoardSprayStrip &, float, t4Vector const &, t4Vector const &, t4Vector const &, float, float, float)` | Matching | 100.00% | 832 |
| `cAIUnknown3E0PartA320::func_0012C7E0(cBoarder *, t4Vector const &, t4Vector const &, t4Vector const &)` | Matching | 100.00% | 1256 |
| `cAIUnknown3E0PartA320::func_0012CCC8(cBoarder *, float)` | Matching | 100.00% | 1088 |
| `cAIUnknown3E0PartA320::func_0012D108(cBoarder *)` | Matching | 100.00% | 1464 |
| `cAIUnknown3E0PartA320::func_0012D6C0(tBoardSprayStrip const *, int, float)` | Matching | 100.00% | 464 |
| `cAIUnknown3E0PartA320::func_0012D890` | Matching | 100.00% | 1736 |
| `cAIUnknown3E0Part99B0::func_0012DFD0` | Matching | 100.00% | 56 |
| `cAIUnknown3E0Part99B0::func_0012E008(cBoarder *, t4Vector const &, t4Vector const &, t4Vector const &)` | Matching | 100.00% | 224 |
| `cAIUnknown3E0Part99B0::func_0012E0E8(cBoarder *, float)` | Matching | 100.00% | 584 |
| `cAIUnknown3E0Part99B0::func_0012E6E8(cBoarder *)` | Matching | 100.00% | 560 |
| `cAIUnknown3E0Part99B0::func_0012E918` | Matching | 100.00% | 752 |
| `cAIUnknown3E0Part0::func_0012EC98` | Matching | 100.00% | 16 |
| `cAIUnknown3E0Part0::func_0012ECA8(cBoarder *)` | Matching | 100.00% | 1232 |
| `cAIUnknown3E0PartB600::func_0012F4B0` | Matching | 100.00% | 16 |
| `cAIUnknown3E0PartB600::func_0012F4C0(cBoarder *)` | Matching | 100.00% | 1664 |
| `cAIUnknown3E0Part1C20::func_0012FED8` | Matching | 100.00% | 24 |
| `cAIUnknown3E0Part1C20::func_001306B0(t4Vector const &, t4Vector const &, t4Vector const &, t4Vector const &, float, float)` | Matching | 100.00% | 688 |
| `cAIUnknown3E0Part1C20::func_00130960(tBoarderRenderVector const &, bool)` | Matching | 100.00% | 568 |
| `cAIUnknown3E0Part1C20::func_00130B98` | Matching | 100.00% | 1400 |
| `cAIUnknown3E0Part4B60::func_00131160` | Matching | 100.00% | 80 |
| `cAIUnknown3E0Part8020::func_00132518` | Matching | 100.00% | 160 |
| `cAIUnknown3E0Part4B60::func_00132308` | Partial | 99.80% | 448 |
| `cAIUnknown3E0PartB600::func_0012FB40` | Partial | 99.35% | 776 |
| `cAIUnknown3E0Part0::func_0012F178` | Partial | 98.66% | 680 |
| `cAIUnknown3E0PartA320::func_0012C4D0(tBoardSprayStrip &, float, t4Vector const &, t4Vector const &, t4Vector const &, t4Vector const &, float, float, float)` | Partial | 97.86% | 784 |
| `cAIUnknown3E0Part99B0::func_0012E330(tBoarderRenderVector const &, t4Vector const &, t4Vector const &, t4Vector const &, float)` | Partial | 97.72% | 952 |
| `cAIUnknown3E0Part4B60::func_001311B0(cBoarder *)` | Partial | 95.35% | 4440 |
| `cAIUnknown3E0Part1C20::func_0012FEF0(cBoarder *)` | Partial | 94.90% | 1984 |
| `cAIUnknown3E0Part8020::func_001325B8(cBoarderHandler *, t4Vector const &)` | Partial | 83.94% | 144 |

### `_Unknown/tu_0013D6C0` (placeholder)

3 matching, 1 partial, 0 not started (4 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cRollerNode::Collision(tCollideInfo const *, tScriptPose const *)` | Matching | 100.00% | 424 |
| `cRollerNode::cRollerNode(int, cBxReplayFrame *)` | Matching | 100.00% | 464 |
| `cRollerNode::func_0013DBE8(t4Vector &)` | Matching | 100.00% | 344 |
| `cRollerNode::cRollerNode(int, tInstanceRecord *, cBoarder *, tCollideInfo const *, tScriptPose const *, tMakeRollerData *)` | Partial | 97.83% | 1320 |

### `_Unknown/tu_0014F510` (placeholder)

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/tu_0014F550` (placeholder)

0 matching, 0 partial, 4 not started (4 total)

### `_Unknown/tu_0014F608` (placeholder)

14 matching, 0 partial, 0 not started (14 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `tOverlapPool::~tOverlapPool(void)` | Matching | 100.00% | 88 |
| `tOverlapIndexPool::~tOverlapIndexPool(void)` | Matching | 100.00% | 88 |
| `cAIUnknown30::cAIUnknown30(void)` | Matching | 100.00% | 160 |
| `tOverlapPool::tOverlapPool(int)` | Matching | 100.00% | 192 |
| `tOverlapIndexPool::tOverlapIndexPool(int)` | Matching | 100.00% | 168 |
| `tOverlapPool::func_0014F720` | Matching | 100.00% | 32 |
| `tOverlapPool::func_0014F740(cBroadPhasePair *)` | Matching | 100.00% | 32 |
| `tOverlapPool::func_0014F760(int)` | Matching | 100.00% | 16 |
| `tOverlapPool::func_0014F770(cBroadPhasePair *)` | Matching | 100.00% | 16 |
| `tOverlapList::func_0014F780(tBroadPhaseEdge *)` | Matching | 100.00% | 40 |
| `tOverlapList::func_0014F7A8(tBroadPhaseEdge *)` | Matching | 100.00% | 56 |
| `tOverlapList::func_0014F7E0(tBroadPhaseEdge *)` | Matching | 100.00% | 64 |
| `tOverlapIndexPool::func_0014F920` | Matching | 100.00% | 32 |
| `tOverlapIndexPool::func_0014F940(int)` | Matching | 100.00% | 32 |

### `_Unknown/tu_0014FA00` (placeholder)

13 matching, 0 partial, 2 not started (15 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cAIUnknown30::~cAIUnknown30(void)` | Matching | 100.00% | 112 |
| `cAIUnknown30::func_0014FA70(cBroadPhaseBox *)` | Matching | 100.00% | 200 |
| `cAIUnknown30::func_0014FB38(cBroadPhaseBox *)` | Matching | 100.00% | 584 |
| `cAIUnknown30::func_0014FD80(cBroadPhasePair *)` | Matching | 100.00% | 56 |
| `cAIUnknown30::func_0014FDB8` | Matching | 100.00% | 96 |
| `cAIUnknown30::func_0014FE18` | Matching | 100.00% | 80 |
| `cAIUnknown30::func_0014FE68(cBroadPhaseBox *)` | Matching | 100.00% | 96 |
| `cAIUnknown30::func_0014FEC8(int)` | Matching | 100.00% | 256 |
| `cAIUnknown30::func_0014FFC8(int, cBroadPhaseBox *)` | Matching | 100.00% | 640 |
| `cAIUnknown30::func_00150248(int, tBroadPhaseEdge *)` | Matching | 100.00% | 360 |
| `cAIUnknown30::func_001503B0(int, int)` | Matching | 100.00% | 48 |
| `cAIUnknown30::func_001503E0(int, int)` | Matching | 100.00% | 72 |
| `cAIUnknown30::func_00150428` | Matching | 100.00% | 456 |

### `_Unknown/tu_00150670` (placeholder)

9 matching, 0 partial, 2 not started (11 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cBroadPhaseBox::cBroadPhaseBox(void)` | Matching | 100.00% | 104 |
| `cUnknown150A70::cUnknown150A70(cPadDevice *)` | Matching | 100.00% | 16 |
| `cBroadPhaseBox::func_001506D8(cBroadPhasePair *)` | Matching | 100.00% | 104 |
| `cBroadPhaseBox::func_00150740(cBroadPhasePair *)` | Matching | 100.00% | 168 |
| `cBroadPhaseBox::func_00150818(t3vect const *, t3vect const *)` | Matching | 100.00% | 48 |
| `cBroadPhaseBox::func_00150848` | Matching | 100.00% | 536 |
| `cUnknown150A70::func_00150A80(t4Vector const &, t4Vector const &)` | Matching | 100.00% | 360 |
| `cUnknown150A70::func_00150BE8(float)` | Matching | 100.00% | 304 |
| `cUnknown150A70::func_00150D18` | Matching | 100.00% | 288 |

### `_Unknown/tu_001537D0` (placeholder)

8 matching, 1 partial, 2 not started (11 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `global constructors keyed to cRigidBody::cRigidBody(void)` | Matching | 100.00% | 128 |
| `cRigidBody::cRigidBody(void)` | Matching | 100.00% | 56 |
| `cRigidBody::applyImpulse(t4Vector const &, t4Vector const &)` | Matching | 100.00% | 328 |
| `cRigidBody::readFromReplayFrame(cBxReplayFrame *)` | Matching | 100.00% | 24 |
| `cRigidBody::rigidImpact(float, float, t4Vector const &, t4Vector const &)` | Matching | 100.00% | 1104 |
| `cRigidBody::setW(t4Vector const &)` | Matching | 100.00% | 720 |
| `cRigidBody::updateImplicit` | Matching | 100.00% | 376 |
| `cRigidBody::writeToReplayFrame(cBxReplayFrame *)` | Matching | 100.00% | 40 |
| `cRigidBody::stepMotion(float, t4Vector const &, t4Vector const &)` | Partial | 99.34% | 664 |

### `_Unknown/tu_00154578` (placeholder)

5 matching, 0 partial, 1 not started (6 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `func_00154580()` | Matching | 100.00% | 56 |
| `func_001545B8()` | Matching | 100.00% | 16 |
| `func_001545C8(int, int, const tUnknown31E210&)` | Matching | 100.00% | 112 |
| `func_00154638(int, int)` | Matching | 100.00% | 40 |
| `func_00154660(int, int)` | Matching | 100.00% | 40 |

### `_Unknown/tu_00154688` (placeholder)

18 matching, 1 partial, 1 not started (20 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cTrickInfo::~cTrickInfo(void)` | Matching | 100.00% | 40 |
| `cGameTrickInfo::~cGameTrickInfo(void)` | Matching | 100.00% | 24 |
| `global constructors keyed to cTrickInfo::func_00154688(cInput *, int, int)` | Matching | 100.00% | 168 |
| `cTrickInfo::cTrickInfo(void)` | Matching | 100.00% | 32 |
| `cGameTrickInfo::cGameTrickInfo(void)` | Matching | 100.00% | 64 |
| `cTrickInfo type_info function` | Matching | 100.00% | 64 |
| `cGameTrickInfo type_info function` | Matching | 100.00% | 80 |
| `cTrickInfo::func_00154688(cInput *, int, int)` | Matching | 100.00% | 64 |
| `cGameTrickInfo::func_00154B18(cInput *, float, float)` | Matching | 100.00% | 520 |
| `cTrickInfo::func_00154E20(cInput *)` | Matching | 100.00% | 16 |
| `cGameTrickInfo::func_00154E20(cInput *)` | Matching | 100.00% | 376 |
| `func_00155040(void*, float, float, int, float, float)` | Matching | 100.00% | 24 |
| `cGameTrickInfo::func_001550C0(int)` | Matching | 100.00% | 8 |
| `func_001550C8()` | Matching | 100.00% | 8 |
| `cGameTrickInfo::func_001550E0(float *, int, float)` | Matching | 100.00% | 192 |
| `func_001550E0()` | Matching | 100.00% | 8 |
| `func_001550E8()` | Matching | 100.00% | 8 |
| `cTrickInfo::func_001550F0(cFont *)` | Matching | 100.00% | 8 |
| `func_001546C8(cInput*, char*, const tTrickKeys*)` | Partial | 91.74% | 1104 |

### `_Unknown/tu_001551C0` (placeholder)

45 matching, 1 partial, 0 not started (46 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `global constructors keyed to gGenTrickName(char *, tTrickNameDef const *)` | Matching | 100.00% | 168 |
| `cAIUnknown5820::cAIUnknown5820(void)` | Matching | 100.00% | 104 |
| `cAIUnknown5820::func_00155410` | Matching | 100.00% | 48 |
| `cAIUnknown5820::func_00155440` | Matching | 100.00% | 128 |
| `cAIUnknown5820::func_001554C0` | Matching | 100.00% | 120 |
| `cAIUnknown5820::func_00155538(int *)` | Matching | 100.00% | 80 |
| `cAIUnknown5820::func_00155588` | Matching | 100.00% | 1176 |
| `cAIUnknown5820::func_00155A20` | Matching | 100.00% | 136 |
| `cAIUnknown5820::func_00155AA8` | Matching | 100.00% | 104 |
| `cAIUnknown5820::func_00155B10(int)` | Matching | 100.00% | 168 |
| `cAIUnknown5820::func_00155BB8(float)` | Matching | 100.00% | 168 |
| `cAIUnknown5820::func_00155C60(int, float)` | Matching | 100.00% | 64 |
| `cAIUnknown5820::func_00155CA0(int)` | Matching | 100.00% | 40 |
| `cAIUnknown5820::func_00155CC8` | Matching | 100.00% | 8 |
| `cAIUnknown5820::func_00155CD0(float)` | Matching | 100.00% | 200 |
| `cAIUnknown5820::func_00155D98` | Matching | 100.00% | 48 |
| `cAIUnknown5820::func_00155DC8(float)` | Matching | 100.00% | 56 |
| `cAIUnknown5820::func_00155E00(int)` | Matching | 100.00% | 104 |
| `cAIUnknown5820::func_00155E68(int)` | Matching | 100.00% | 128 |
| `cAIUnknown5820::func_00155EE8(int)` | Matching | 100.00% | 360 |
| `cAIUnknown5820::func_00156050(int)` | Matching | 100.00% | 248 |
| `cAIUnknown5820::func_00156148(int, float)` | Matching | 100.00% | 1056 |
| `cAIUnknown5820::func_00156568(int)` | Matching | 100.00% | 176 |
| `cAIUnknown5820::func_00156618(int, int, int, int)` | Matching | 100.00% | 640 |
| `cAIUnknown5820::func_00156898` | Matching | 100.00% | 24 |
| `cAIUnknown5820::func_001568B0(int)` | Matching | 100.00% | 80 |
| `cAIUnknown5820::func_00156900(int)` | Matching | 100.00% | 104 |
| `cAIUnknown5820::func_00156968(float)` | Matching | 100.00% | 72 |
| `cAIUnknown5820::func_001569B0(int, int, int)` | Matching | 100.00% | 1072 |
| `cAIUnknown5820::func_00156DE0(int)` | Matching | 100.00% | 160 |
| `cAIUnknown5820::func_00156E80` | Matching | 100.00% | 392 |
| `cAIUnknown5820::func_00157008` | Matching | 100.00% | 128 |
| `cAIUnknown5820::func_00157088(tTrickNameDef const *, int)` | Matching | 100.00% | 272 |
| `cAIUnknown5820::func_00157198(int)` | Matching | 100.00% | 72 |
| `cAIUnknown5820::func_001571E0(int)` | Matching | 100.00% | 136 |
| `cAIUnknown5820::func_00157308(int)` | Matching | 100.00% | 40 |
| `cAIUnknown5820::func_00157330(int, int, int, float)` | Matching | 100.00% | 352 |
| `cAIUnknown5820::func_00157490(tTrickNameDef *, int, int, int)` | Matching | 100.00% | 1256 |
| `cAIUnknown5820::func_00157978` | Matching | 100.00% | 8 |
| `cAIUnknown5820::func_00157980(cBxReplayFrame *)` | Matching | 100.00% | 40 |
| `cAIUnknown5820::func_001579A8(cBxReplayFrame *)` | Matching | 100.00% | 56 |
| `cAIUnknown5820::func_001579E0(tTrickNameDef const *)` | Matching | 100.00% | 568 |
| `cAIUnknown5820::func_00157C18(tTrickNameDef const *, tTrickNameDef const *)` | Matching | 100.00% | 56 |
| `cAIUnknown5820::func_00157C50` | Matching | 100.00% | 96 |
| `gGenTrickName(char*, const tTrickNameDef*)` | Matching | 100.00% | 488 |
| `cAIUnknown5820::func_00157268(tTrickNameDef const *)` | Partial | 82.75% | 160 |

### `_Unknown/tu_00157DA0` (placeholder)

53 matching, 3 partial, 1 not started (57 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cAIUnknown3211A8::InitAnimationNameHash` | Matching | 100.00% | 96 |
| `tAnimMemBank::~tAnimMemBank(void)` | Matching | 100.00% | 88 |
| `tAnimMemBank::tAnimMemBank(void)` | Matching | 100.00% | 16 |
| `tSequenceAnim::tSequenceAnim(void)` | Matching | 100.00% | 104 |
| `cAIUnknown3211A8::cAIUnknown3211A8(void)` | Matching | 100.00% | 144 |
| `cBoarderSequence::cBoarderSequence(void)` | Matching | 100.00% | 72 |
| `tAnimMemBank::func_00157D68` | Matching | 100.00% | 56 |
| `tAnimMemBank::func_00157DA0(int)` | Matching | 100.00% | 112 |
| `tAnimMemBank::func_00157E68(int)` | Matching | 100.00% | 64 |
| `tAnimMemBank::func_00157EA8` | Matching | 100.00% | 48 |
| `tAnimBankEntry::func_001586C0(int, t4Vector &)` | Matching | 100.00% | 216 |
| `tAnimBankEntry::func_00158798(int, int)` | Matching | 100.00% | 80 |
| `tAnimBankEntry::func_001587E8(int, int)` | Matching | 100.00% | 48 |
| `tAnimBankEntry::func_00158818(int, int, int)` | Matching | 100.00% | 80 |
| `tAnimBankEntry::func_00158868(int)` | Matching | 100.00% | 160 |
| `tAnimBankEntry::func_00158908(int)` | Matching | 100.00% | 168 |
| `tAnimBankEntry::func_001589B8(cAsyncBigFile *, int)` | Matching | 100.00% | 120 |
| `tAnimBankEntry::func_00158A30(cAsyncBigFile *)` | Matching | 100.00% | 192 |
| `tAnimBankEntry::func_00158AF0` | Matching | 100.00% | 32 |
| `tAnimBankEntry::func_00158B10(tAnimKey *)` | Matching | 100.00% | 256 |
| `tAnimBankEntry::func_00158C10(char *)` | Matching | 100.00% | 40 |
| `cAIUnknown3211A8::func_00158CC8` | Matching | 100.00% | 80 |
| `cAIUnknown3211A8::func_00158D18(int)` | Matching | 100.00% | 80 |
| `cAIUnknown3211A8::func_00158D68(int)` | Matching | 100.00% | 88 |
| `cAIUnknown3211A8::func_00158DC0(tAnimKey)` | Matching | 100.00% | 224 |
| `cAIUnknown3211A8::func_00158EA0(int, int, int *, int)` | Matching | 100.00% | 288 |
| `cAIUnknown3211A8::func_00158FC0` | Matching | 100.00% | 176 |
| `cAIUnknown3211A8::func_00159070` | Matching | 100.00% | 208 |
| `cAIUnknown3211A8::func_00159140(int)` | Matching | 100.00% | 16 |
| `cAIUnknown3211A8::func_00159150(int)` | Matching | 100.00% | 1504 |
| `cAIUnknown3211A8::func_00159730(int)` | Matching | 100.00% | 8 |
| `cAIUnknown3211A8::func_001597D0` | Matching | 100.00% | 80 |
| `tSequenceAnim::func_001598E8(tSequenceFrames *, char *, char *)` | Matching | 100.00% | 40 |
| `tSequenceAnim::func_00159910(tAnimJoint const *, int)` | Matching | 100.00% | 368 |
| `tSequenceAnim::func_00159A80` | Matching | 100.00% | 136 |
| `cBoarderSequence::func_00159B50` | Matching | 100.00% | 88 |
| `cBoarderSequence::func_00159BA8(int, tSequenceAnim *)` | Matching | 100.00% | 16 |
| `cBoarderSequence::func_00159BB8(int, int)` | Matching | 100.00% | 464 |
| `cBoarderSequence::func_00159D88(int)` | Matching | 100.00% | 176 |
| `cBoarderSequence::func_00159E38(int)` | Matching | 100.00% | 72 |
| `cBoarderSequence::func_00159E80` | Matching | 100.00% | 104 |
| `cBoarderSequence::func_0015A030(float)` | Matching | 100.00% | 768 |
| `cBoarderSequence::func_0015A330(int)` | Matching | 100.00% | 120 |
| `tSkelSequenceList::func_0015A600(int)` | Matching | 100.00% | 88 |
| `tSkelSequenceList::func_0015A658(float)` | Matching | 100.00% | 56 |
| `tSkelSequenceList::func_0015A690(int)` | Matching | 100.00% | 56 |
| `tSkelSequenceList::func_0015A6C8(int)` | Matching | 100.00% | 56 |
| `tSkelSequenceList::func_0015A700` | Matching | 100.00% | 96 |
| `cBoarderSequence::readFromReplayFrame(cBxReplayFrame *)` | Matching | 100.00% | 336 |
| `cBoarderSequence::unknownSlot0` | Matching | 100.00% | 56 |
| `cBoarderSequence::unknownSlot1` | Matching | 100.00% | 272 |
| `cBoarderSequence::unknownSlot2` | Matching | 100.00% | 48 |
| `cBoarderSequence::writeToReplayFrame(cBxReplayFrame *)` | Matching | 100.00% | 216 |
| `tAnimTrack::func_00158030(unsigned char const *, float)` | Partial | 99.10% | 1680 |
| `tAnimTrack::func_00157ED8(float)` | Partial | 98.49% | 344 |
| `cAIUnknown3211A8::func_00159738(int, int)` | Partial | 88.76% | 152 |

### `_Unknown/tu_0015A760` (placeholder)

33 matching, 0 partial, 2 not started (35 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `tAnimBankEntry::~tAnimBankEntry(void)` | Matching | 100.00% | 80 |
| `cAIUnknown3211A8::~cAIUnknown3211A8(void)` | Matching | 100.00% | 192 |
| `global destructors keyed to tSkelSequenceList::func_0015A760(void)` | Matching | 100.00% | 16 |
| `global constructors keyed to tSkelSequenceList::func_0015A760(void)` | Matching | 100.00% | 136 |
| `cBoarderSequence type_info function` | Matching | 100.00% | 96 |
| `tSkelSequenceList::func_0015A760` | Matching | 100.00% | 56 |
| `tSkelSequenceList::func_0015A798(cBxReplayFrame *)` | Matching | 100.00% | 128 |
| `tSkelSequenceList::func_0015A818(cBxReplayFrame *)` | Matching | 100.00% | 168 |
| `cBoarderSequence::func_0015AA18` | Matching | 100.00% | 16 |
| `cBoarderSequence::func_0015AA28(int)` | Matching | 100.00% | 8 |
| `cBoarderSequence::func_0015AA30(int)` | Matching | 100.00% | 8 |
| `cBoarderSequence::func_0015AA38(int)` | Matching | 100.00% | 8 |
| `cBoarderSequence::func_0015AA40(int)` | Matching | 100.00% | 8 |
| `cBoarderSequence::func_0015AA48(int, float)` | Matching | 100.00% | 16 |
| `cBoarderSequence::func_0015AA58(int, float)` | Matching | 100.00% | 56 |
| `cBoarderSequence::func_0015AA90(int, float)` | Matching | 100.00% | 48 |
| `cBoarderSequence::func_0015AAC0(int)` | Matching | 100.00% | 8 |
| `cBoarderSequence::func_0015AAC8(int) const` | Matching | 100.00% | 16 |
| `cBoarderSequence::func_0015AAD8(int) const` | Matching | 100.00% | 16 |
| `cBoarderSequence::func_0015AAE8(int) const` | Matching | 100.00% | 16 |
| `cBoarderSequence::func_0015AAF8(int) const` | Matching | 100.00% | 16 |
| `cBoarderSequence::func_0015AB48(void) const` | Matching | 100.00% | 8 |
| `cBoarderSequence::func_0015AB50(void) const` | Matching | 100.00% | 8 |
| `cBoarderSequence::func_0015AB58(void) const` | Matching | 100.00% | 16 |
| `cBoarderSequence::func_0015AB68(int) const` | Matching | 100.00% | 24 |
| `cBoarderSequence::func_0015AB80(int) const` | Matching | 100.00% | 24 |
| `cBoarderSequence::func_0015AB98(void) const` | Matching | 100.00% | 8 |
| `cBoarderSequence::func_0015ABA0(int) const` | Matching | 100.00% | 16 |
| `cBoarderSequence::func_0015ABB0(int) const` | Matching | 100.00% | 16 |
| `cBoarderSequence::func_0015ABC0(void) const` | Matching | 100.00% | 8 |
| `cBoarderSequence::func_0015ABC8(int)` | Matching | 100.00% | 16 |
| `cBoarderSequence::func_0015ABD8(int) const` | Matching | 100.00% | 16 |
| `cBoarderSequence::hasEnded(void) const` | Matching | 100.00% | 64 |

### `_Unknown/tu_0015AD18` (placeholder)

0 matching, 0 partial, 2 not started (2 total)

### `_Unknown/tu_0015ADA8` (placeholder)

9 matching, 1 partial, 0 not started (10 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cAIUnknown46C0::cAIUnknown46C0(void)` | Matching | 100.00% | 200 |
| `func_0015ADA8(int, cBoarder*)` | Matching | 100.00% | 280 |
| `cAIUnknown46C0::func_0015EE30` | Matching | 100.00% | 144 |
| `cAIUnknown46C0::func_0015EEC0(int)` | Matching | 100.00% | 56 |
| `cAIUnknown46C0::func_0015EEF8(float)` | Matching | 100.00% | 80 |
| `cAIUnknown46C0::func_0015EF48(int)` | Matching | 100.00% | 80 |
| `cAIUnknown46C0::func_0015EF98(int)` | Matching | 100.00% | 136 |
| `cAIUnknown46C0::func_0015F020` | Matching | 100.00% | 48 |
| `cAIUnknown46C0::func_0015F050` | Matching | 100.00% | 16 |
| `func_0015AEC0()` | Partial | 99.17% | 16040 |

### `_Unknown/tu_0015F060` (placeholder)

36 matching, 5 partial, 0 not started (41 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `global constructors keyed to cAIUnknown46C0::func_0015F060(cBoarderSequence *, tSkelSequenceList *, int, int, int)` | Matching | 100.00% | 128 |
| `cAIUnknown46C0::func_0015F300(cBoarderSequence *)` | Matching | 100.00% | 144 |
| `cAIUnknown46C0::func_0015F390(float)` | Matching | 100.00% | 176 |
| `cAIUnknown46C0::func_0015F440(cBoarderSequence *, float)` | Matching | 100.00% | 376 |
| `cAIUnknown46C0::func_0015F5B8(cBoarderSequence *)` | Matching | 100.00% | 328 |
| `cAIUnknown46C0::func_0015F700` | Matching | 100.00% | 200 |
| `cAIUnknown46C0::func_0015FA40(int)` | Matching | 100.00% | 200 |
| `cAIUnknown46C0::func_0015FB08(int)` | Matching | 100.00% | 176 |
| `cAIUnknown46C0::func_0015FBB8(int, int)` | Matching | 100.00% | 320 |
| `cAIUnknown46C0::func_0015FCF8(int, int, int)` | Matching | 100.00% | 216 |
| `cAIUnknown46C0::func_0015FDD0(int)` | Matching | 100.00% | 16 |
| `cAIUnknown46C0::func_0015FDE0(int, int)` | Matching | 100.00% | 144 |
| `cAIUnknown46C0::func_0015FE70(int)` | Matching | 100.00% | 88 |
| `cAIUnknown46C0::func_0015FEC8(int)` | Matching | 100.00% | 120 |
| `cAIUnknown46C0::func_0015FF40(int)` | Matching | 100.00% | 120 |
| `cAIUnknown46C0::func_0015FFB8(int, int)` | Matching | 100.00% | 80 |
| `cAIUnknown46C0::func_00160008(int, int)` | Matching | 100.00% | 80 |
| `cAIUnknown46C0::func_00160058(cBxReplayFrame *)` | Matching | 100.00% | 120 |
| `cAIUnknown46C0::func_001600D0(cBxReplayFrame *)` | Matching | 100.00% | 112 |
| `cAIUnknown46C0::func_00160140(cBoarderSequence *)` | Matching | 100.00% | 144 |
| `cAIUnknown46C0::func_001605A0(cBoarderSequence *, float)` | Matching | 100.00% | 224 |
| `cAIUnknown46C0::func_00160680(cBoarderSequence *, float)` | Matching | 100.00% | 1136 |
| `cAIUnknown46C0::func_00160AF0(cBoarderSequence *)` | Matching | 100.00% | 48 |
| `cAIUnknown46C0::func_00161300(cBoarderSequence *)` | Matching | 100.00% | 64 |
| `cAIUnknown46C0::func_00161340(cBoarderSequence *, float)` | Matching | 100.00% | 8 |
| `cAIUnknown46C0::func_00161348(cBoarderSequence *, float)` | Matching | 100.00% | 8 |
| `cAIUnknown46C0::func_00161350(cBoarderSequence *, float)` | Matching | 100.00% | 8 |
| `cAIUnknown46C0::func_00161358(cBoarderSequence *, float)` | Matching | 100.00% | 8 |
| `cAIUnknown46C0::func_00161360(cBoarderSequence *)` | Matching | 100.00% | 64 |
| `cAIUnknown46C0::func_001613A0(cBoarderSequence *)` | Matching | 100.00% | 96 |
| `cAIUnknown46C0::func_00161400(cBoarderSequence *)` | Matching | 100.00% | 296 |
| `cAIUnknown46C0::func_00161528(cBoarderSequence *)` | Matching | 100.00% | 64 |
| `cAIUnknown46C0::func_00161568(cBoarderSequence *)` | Matching | 100.00% | 64 |
| `cAIUnknown46C0::func_001615A8(cBoarderSequence *)` | Matching | 100.00% | 64 |
| `cAIUnknown46C0::func_001615E8(cBoarderSequence *)` | Matching | 100.00% | 88 |
| `cAIUnknown46C0::func_00161640(cBoarderSequence *, int)` | Matching | 100.00% | 96 |
| `cAIUnknown46C0::func_00160B20(cBoarderSequence *)` | Partial | 98.90% | 1528 |
| `cAIUnknown46C0::func_001601D0(cBoarderSequence *)` | Partial | 98.81% | 976 |
| `cAIUnknown46C0::func_0015F060(cBoarderSequence *, tSkelSequenceList *, int, int, int)` | Partial | 97.20% | 672 |
| `cAIUnknown46C0::func_00161118(cBoarderSequence *, float)` | Partial | 96.19% | 488 |
| `cAIUnknown46C0::func_0015F7C8` | Partial | 94.37% | 632 |

### `_Unknown/tu_00161720` (placeholder)

3 matching, 0 partial, 0 not started (3 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `tAIUnknownTable::~tAIUnknownTable(void)` | Matching | 100.00% | 64 |
| `tAIUnknownTable::tAIUnknownTable(void)` | Matching | 100.00% | 48 |
| `func_00161720(cUnknown161720 const *, cUnknown161720 const *)` | Matching | 100.00% | 16 |

### `_Unknown/tu_00166840` (placeholder)

15 matching, 0 partial, 0 not started (15 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `global destructors keyed to tAIUnknownTable::func_00166840(void)` | Matching | 100.00% | 16 |
| `global constructors keyed to tAIUnknownTable::func_00166840(void)` | Matching | 100.00% | 136 |
| `tAIUnknownTable::func_00166840` | Matching | 100.00% | 48 |
| `tAIUnknownTable::func_00166870` | Matching | 100.00% | 48 |
| `tAIUnknownTable::func_001668A0` | Matching | 100.00% | 80 |
| `tAIUnknownCoursePart::func_001668F0(int, bool, int)` | Matching | 100.00% | 120 |
| `func_00166968(tAIUnknownCoursePart*, int, const tAIUnknownCourseEntry*)` | Matching | 100.00% | 240 |
| `tAIUnknownTable::func_00166A58` | Matching | 100.00% | 536 |
| `tAIUnknownTable::func_00166C70` | Matching | 100.00% | 64 |
| `tAIUnknownTable::func_00166CB0(int, tAIUnknown3294, int)` | Matching | 100.00% | 752 |
| `tAIUnknownTable::func_00166FA0(int, int, int)` | Matching | 100.00% | 64 |
| `tAIUnknownTable::func_00166FE0(int, int, int)` | Matching | 100.00% | 48 |
| `tAIUnknownTable::func_00167010(int, int)` | Matching | 100.00% | 40 |
| `tAIUnknownTable::func_00167038(int)` | Matching | 100.00% | 40 |
| `tAIUnknownTable::func_00167060(int)` | Matching | 100.00% | 272 |

### `_Unknown/tu_00167208` (placeholder)

11 matching, 2 partial, 0 not started (13 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `global constructors keyed to cAggressionManager::func_00167208(void)` | Matching | 100.00% | 128 |
| `cAggressionManager::func_00167208` | Matching | 100.00% | 2960 |
| `func_00167D98()` | Matching | 100.00% | 8 |
| `cAggressionManager::func_00167DA0(int, int)` | Matching | 100.00% | 32 |
| `cAggressionManager::func_00167DC0(int, int)` | Matching | 100.00% | 32 |
| `cAggressionManager::func_00167DE0(int, int)` | Matching | 100.00% | 32 |
| `cAggressionManager::func_00167E00(int, int)` | Matching | 100.00% | 32 |
| `cAggressionManager::func_00167E20(int)` | Matching | 100.00% | 64 |
| `cAggressionManager::func_00167E60(int)` | Matching | 100.00% | 64 |
| `cAggressionManager::func_00167EA0(int, tAIUnknownEntry *, tAIUnknownTableSlot *)` | Matching | 100.00% | 392 |
| `func_001682D8()` | Matching | 100.00% | 8 |
| `cAggressionManager::func_00168028(int, tAIUnknownEntry *)` | Partial | 96.60% | 344 |
| `cAggressionManager::func_00168180(int, tAIUnknownEntry *)` | Partial | 96.60% | 344 |

### `_Unknown/tu_00168360` (placeholder)

3 matching, 0 partial, 0 not started (3 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cAIUnknown32ECF0::~cAIUnknown32ECF0(void)` | Matching | 100.00% | 32 |
| `cAIUnknown32ECF0::cAIUnknown32ECF0(void)` | Matching | 100.00% | 808 |
| `cAIUnknown32ECF0::func_001686A8` | Matching | 100.00% | 120 |

### `_Unknown/tu_00168720` (placeholder)

22 matching, 0 partial, 0 not started (22 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `tRaceLoadList::~tRaceLoadList(void)` | Matching | 100.00% | 32 |
| `global destructors keyed to D_0032ECF0` | Matching | 100.00% | 48 |
| `global constructors keyed to D_0032ECF0` | Matching | 100.00% | 160 |
| `tRaceLoadList::tRaceLoadList(void)` | Matching | 100.00% | 40 |
| `cAIUnknown32ECF0::func_00168720(int, int, int, int)` | Matching | 100.00% | 208 |
| `cAIUnknown32ECF0::func_001687F0(int, int, int, int, tAIUnknown37B390 const *)` | Matching | 100.00% | 256 |
| `cAIUnknown32ECF0::func_001688F0(int, int, int, int, int const *, int, tAIUnknown37B390 const *)` | Matching | 100.00% | 240 |
| `cAIUnknown32ECF0::func_001689E0(tAIUnknown37B390 const *)` | Matching | 100.00% | 56 |
| `cAIUnknown32ECF0::func_00168A18(int, int, tAIUnknown37B390 const *, int, int, int, int)` | Matching | 100.00% | 360 |
| `cAIUnknown32ECF0::func_00168B80` | Matching | 100.00% | 8 |
| `cAIUnknown32ECF0::func_00168B88(tAIUnknownRoster *)` | Matching | 100.00% | 1640 |
| `cAIUnknown32ECF0::func_001691F0(int, int, tAIUnknown37B390 const *, int, int, int, int, int const *, int)` | Matching | 100.00% | 392 |
| `cAIUnknown32ECF0::func_00169378(tAIUnknownRoster *, int)` | Matching | 100.00% | 704 |
| `func_00169638()` | Matching | 100.00% | 8 |
| `tRaceLoadList::func_00169688` | Matching | 100.00% | 16 |
| `tRaceLoadList::func_00169698(tAIUnknownRoster *)` | Matching | 100.00% | 688 |
| `tRaceLoadList::func_00169948(int *)` | Matching | 100.00% | 88 |
| `tRaceLoadList::func_001699A0(int)` | Matching | 100.00% | 448 |
| `tRaceLoadList::func_00169B60(int *)` | Matching | 100.00% | 88 |
| `tRaceLoadList::func_00169BB8` | Matching | 100.00% | 48 |
| `tRaceLoadList::func_00169BE8(cBoarder *, int)` | Matching | 100.00% | 320 |
| `func_00169DF8(void*)` | Matching | 100.00% | 64 |

### `_Unknown/tu_00169E38` (placeholder)

21 matching, 0 partial, 0 not started (21 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cUnknown169E38::~cUnknown169E38(void)` | Matching | 100.00% | 32 |
| `cUnknown169E38::cUnknown169E38(void)` | Matching | 100.00% | 2880 |
| `tAIUnknownTable::func_0016A998(int)` | Matching | 100.00% | 64 |
| `cUnknown169E38::func_0016A9D8(tAIUnknownTableSlot *, tAIUnknownEntry *)` | Matching | 100.00% | 1168 |
| `cUnknown169E38::func_0016AE68(tAIUnknown331EA8 *, tSlotValue *, tAIUnknownEntry *)` | Matching | 100.00% | 872 |
| `cUnknown169E38::func_0016B1D0(int, int)` | Matching | 100.00% | 40 |
| `cUnknown169E38::func_0016B1F8(int, int)` | Matching | 100.00% | 40 |
| `cUnknown169E38::func_0016B220(int, int)` | Matching | 100.00% | 40 |
| `cUnknown169E38::func_0016B248(int, int)` | Matching | 100.00% | 40 |
| `cUnknown169E38::func_0016B270(int, int)` | Matching | 100.00% | 40 |
| `cUnknown169E38::func_0016B298(unsigned char *, unsigned char const *)` | Matching | 100.00% | 152 |
| `tAIUnknownTable::func_0016B330(int)` | Matching | 100.00% | 200 |
| `tAIUnknownTable::func_0016B3F8(int)` | Matching | 100.00% | 200 |
| `tAIUnknownTable::func_0016B4C0(int)` | Matching | 100.00% | 200 |
| `tAIUnknownTable::func_0016B588(int)` | Matching | 100.00% | 200 |
| `tAIUnknownTable::func_0016B650(int)` | Matching | 100.00% | 136 |
| `tAIUnknownTable::func_0016B6D8(int)` | Matching | 100.00% | 216 |
| `tAIUnknownTable::func_0016B7B0(int)` | Matching | 100.00% | 176 |
| `tAIUnknownTable::func_0016B860(int)` | Matching | 100.00% | 128 |
| `tAIUnknownTable::func_0016B8E0(int)` | Matching | 100.00% | 128 |
| `func_0016B960(void*)` | Matching (inline copy) | 100.00% | 64 |

### `_Unknown/tu_0016B9A0` (placeholder)

16 matching, 0 partial, 0 not started (16 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `tAIUnknown320C::~tAIUnknown320C(void)` | Matching | 100.00% | 8 |
| `tAIUnknown320C::tAIUnknown320C(void)` | Matching | 100.00% | 40 |
| `func_0016B9A0(int)` | Matching | 100.00% | 40 |
| `func_0016B9C8(int)` | Matching | 100.00% | 40 |
| `func_0016B9F0(int)` | Matching | 100.00% | 40 |
| `func_0016BA18(int, int*)` | Matching | 100.00% | 72 |
| `func_0016BA60(int, int*)` | Matching | 100.00% | 72 |
| `func_0016BAA8(int, int)` | Matching | 100.00% | 176 |
| `func_0016BB58(int)` | Matching | 100.00% | 24 |
| `tAIUnknown320C::func_0016BBA0(tAIUnknownTableSlot *)` | Matching | 100.00% | 48 |
| `tAIUnknown320C::func_0016BBD0` | Matching | 100.00% | 96 |
| `tAIUnknown320C::func_0016BC30` | Matching | 100.00% | 16 |
| `tAIUnknown320C::func_0016BC40` | Matching | 100.00% | 16 |
| `tAIUnknown320C::func_0016BC50` | Matching | 100.00% | 80 |
| `tAIUnknown320C::func_0016BCA0` | Matching | 100.00% | 8 |
| `tAIUnknown320C::func_0016BCA8` | Matching | 100.00% | 8 |

### `_Unknown/tu_0016BCB0` (placeholder)

13 matching, 0 partial, 0 not started (13 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `global constructors keyed to tAIUnknown320C::func_0016BCB0(void)` | Matching | 100.00% | 128 |
| `tAIUnknown320C::func_0016BCB0` | Matching | 100.00% | 856 |
| `tAIUnknown320C::func_0016C008(int, tAIUnknownEntry *, tAIUnknownTableSlot *)` | Matching | 100.00% | 544 |
| `func_0016C228(tAIUnknown320C*, int, tAIUnknownEntry*)` | Matching | 100.00% | 256 |
| `tAIUnknown320C::func_0016C328` | Matching | 100.00% | 136 |
| `tAIUnknown320C::func_0016C3B0` | Matching | 100.00% | 112 |
| `tAIUnknown320C::func_0016C420(int, int, int)` | Matching | 100.00% | 3000 |
| `tAIUnknown320C::func_0016CFD8(int, int)` | Matching | 100.00% | 208 |
| `tAIUnknown320C::func_0016D0A8` | Matching | 100.00% | 8 |
| `tAIUnknown320C::func_0016D0B0` | Matching | 100.00% | 328 |
| `tAIUnknown320C::func_0016D1F8(int)` | Matching | 100.00% | 56 |
| `tAIUnknown320C::func_0016D230` | Matching | 100.00% | 208 |
| `tAIUnknown320C::func_0016D300` | Matching | 100.00% | 1552 |

### `_Unknown/tu_0016D990` (placeholder)

12 matching, 0 partial, 0 not started (12 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `CamAnimation::~CamAnimation(void)` | Matching | 100.00% | 8 |
| `cOfflineObject::~cOfflineObject(void)` | Matching | 100.00% | 40 |
| `global constructors keyed to CamAnimation::CamAnimation(char const *)` | Matching | 100.00% | 128 |
| `CamAnimation::CamAnimation(char const *)` | Matching | 100.00% | 64 |
| `CamAnimation::CamAnimation(char const *, char const *)` | Matching | 100.00% | 64 |
| `CamAnimation type_info function` | Matching | 100.00% | 80 |
| `cOfflineObject type_info function` | Matching | 100.00% | 64 |
| `CamAnimation::func_0016DA10(int, bool, t4Vector const &, float)` | Matching | 100.00% | 152 |
| `CamAnimation::func_0016DAA8` | Matching | 100.00% | 224 |
| `CamAnimation::func_0016DB88` | Matching | 100.00% | 88 |
| `func_0016DBE0()` | Matching | 100.00% | 8 |
| `func_0016DD28(void*)` | Matching (inline copy) | 100.00% | 64 |

### `_Unknown/tu_0016DD68` (placeholder)

7 matching, 0 partial, 1 not started (8 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `CamCamera::~CamCamera(void)` | Matching | 100.00% | 8 |
| `global constructors keyed to CamCamera::CamCamera(char const *)` | Matching | 100.00% | 128 |
| `CamCamera::CamCamera(char const *)` | Matching | 100.00% | 64 |
| `CamCamera type_info function` | Matching | 100.00% | 80 |
| `CamCamera::func_0016DDA8` | Matching | 100.00% | 16 |
| `CamCamera::func_0016DDB8` | Matching | 100.00% | 24 |
| `CamCamera::func_0016DDD0` | Matching | 100.00% | 48 |

### `_Unknown/tu_0016DF00` (placeholder)

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/tu_0016DF40` (placeholder)

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `func_0016DF40(void*)` | Matching | 100.00% | 64 |

### `_Unknown/tu_0016DF80` (placeholder)

10 matching, 0 partial, 0 not started (10 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `func_0016DF80(const char*, int)` | Matching | 100.00% | 80 |
| `func_0016DFD0(void**, int)` | Matching | 100.00% | 16 |
| `func_0016DFE0(void**, int, const char*, int)` | Matching | 100.00% | 184 |
| `func_0016E098(void**, int, const char*, int)` | Matching | 100.00% | 208 |
| `func_0016E168(void**, const char*)` | Matching | 100.00% | 112 |
| `func_0016E1D8(void**, const char*)` | Matching | 100.00% | 112 |
| `func_0016E248(void**, const char*, int)` | Matching | 100.00% | 208 |
| `func_0016E318(void **, char const *, char const *, int)` | Matching | 100.00% | 240 |
| `func_0016E408(void**, int)` | Matching | 100.00% | 96 |
| `func_0016E468(void**, void*, int)` | Matching | 100.00% | 88 |

### `_Unknown/tu_0016E4C0` (placeholder)

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `func_0016E4C0(void**, const char*)` | Matching | 100.00% | 88 |

### `_Unknown/tu_0016E518` (placeholder)

3 matching, 0 partial, 0 not started (3 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `global constructors keyed to cOfflineObject::func_0016E518(char const *, int)` | Matching | 100.00% | 128 |
| `cOfflineObject::func_0016E518(char const *, int)` | Matching | 100.00% | 112 |
| `cOfflineObject::func_0016E588(char const *, char const *, int)` | Matching | 100.00% | 168 |

### `_Unknown/tu_0016E6B0` (placeholder)

4 matching, 0 partial, 1 not started (5 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `CamDirector::~CamDirector(void)` | Matching | 100.00% | 8 |
| `global constructors keyed to CamDirector::CamDirector(char const *)` | Matching | 100.00% | 128 |
| `CamDirector::CamDirector(char const *)` | Matching | 100.00% | 64 |
| `CamDirector type_info function` | Matching | 100.00% | 80 |

### `_Unknown/tu_0016E7F0` (placeholder)

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/tu_0016E830` (placeholder)

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `func_0016E830(void*)` | Matching | 100.00% | 64 |

### `_Unknown/tu_0016E870` (placeholder)

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `func_0016E870` | Matching | 100.00% | 128 |

### `_Unknown/tu_0016E8F0` (placeholder)

7 matching, 0 partial, 1 not started (8 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `global constructors keyed to tCamData::func_0016E8F0(float, float)` | Matching | 100.00% | 128 |
| `tCamData::func_0016E8F0(float, float)` | Matching | 100.00% | 16 |
| `tCamData::func_0016E900(tCamShot *, tCamTarget *, int, float *)` | Matching | 100.00% | 4616 |
| `func_0016FB08(t3Vector*, const t3Vector*, float)` | Matching | 100.00% | 856 |
| `func_0016FE60(t3Vector*, const t3Vector*, float)` | Matching | 100.00% | 1344 |
| `tCamData::func_001703A0(float, float, float)` | Matching | 100.00% | 24 |
| `tCamData::func_001703B8` | Matching | 100.00% | 8 |

### `_Unknown/tu_00170470` (placeholder)

9 matching, 1 partial, 2 not started (12 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `CamPath::~CamPath(void)` | Matching | 100.00% | 8 |
| `global constructors keyed to CamPath::CamPath(char const *)` | Matching | 100.00% | 128 |
| `CamPath::CamPath(char const *)` | Matching | 100.00% | 64 |
| `CamPath type_info function` | Matching | 100.00% | 80 |
| `func_001704B0(float, float, float, float, float)` | Matching | 100.00% | 96 |
| `CamPath::func_00170510(tCamTarget *)` | Matching | 100.00% | 256 |
| `CamPath::func_00170610(tCamShot const &, tCamShot const &, tCamShot const &, tCamShot const &, float, float *, float *)` | Matching | 100.00% | 728 |
| `CamPath::func_001708E8(tCamShot const &, tCamShot const &, tCamShot const &, tCamShot const &, float)` | Matching | 100.00% | 960 |
| `func_00171300()` | Matching | 100.00% | 8 |
| `CamPath::func_00170CA8(tCamTarget *, int *)` | Partial | 95.87% | 1624 |

### `_Unknown/tu_00171410` (placeholder)

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/tu_00171450` (placeholder)

0 matching, 0 partial, 2 not started (2 total)

### `_Unknown/tu_001714C0` (placeholder)

8 matching, 0 partial, 1 not started (9 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `CamRegion::~CamRegion(void)` | Matching | 100.00% | 8 |
| `global constructors keyed to CamRegion::CamRegion(char const *)` | Matching | 100.00% | 128 |
| `CamRegion::CamRegion(char const *)` | Matching | 100.00% | 64 |
| `CamRegion type_info function` | Matching | 100.00% | 80 |
| `CamRegion::func_00171500(tCamTarget *)` | Matching | 100.00% | 272 |
| `CamRegion::func_00171610(tCamTarget *)` | Matching | 100.00% | 2072 |
| `CamRegion::func_00171E28(tCamTarget *, tCamTarget *, int)` | Matching | 100.00% | 176 |
| `CamRegion::func_00171ED8` | Matching | 100.00% | 8 |

### `_Unknown/tu_00171FE0` (placeholder)

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/tu_00172020` (placeholder)

0 matching, 0 partial, 3 not started (3 total)

### `_Unknown/tu_001720C0` (placeholder)

5 matching, 0 partial, 1 not started (6 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `CamScene::~CamScene(void)` | Matching | 100.00% | 8 |
| `global constructors keyed to CamScene::CamScene(char const *)` | Matching | 100.00% | 128 |
| `CamScene::CamScene(char const *)` | Matching | 100.00% | 64 |
| `CamScene type_info function` | Matching | 100.00% | 80 |
| `CamScene::func_00172100(int, t4Vector *, float *)` | Matching | 100.00% | 104 |

### `_Unknown/tu_00172268` (placeholder)

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/tu_001722A8` (placeholder)

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/tu_001722E8` (placeholder)

7 matching, 0 partial, 0 not started (7 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `global constructors keyed to tCamLook::func_001722E8(tCamShot *, tCamTarget *, int, float *, int, int, float)` | Matching | 100.00% | 128 |
| `tCamLook::func_001722E8(tCamShot *, tCamTarget *, int, float *, int, int, float)` | Matching | 100.00% | 3544 |
| `tCamLook::func_001730C0(float, float, float, float)` | Matching | 100.00% | 24 |
| `tCamLook::func_001730D8` | Matching | 100.00% | 8 |
| `func_00173160(const t3Vector&, float)` | Matching | 100.00% | 56 |
| `func_00173198(t3Vector const &, t3Vector const &)` | Matching | 100.00% | 48 |
| `func_001731C8(const t3Vector&, float)` | Matching | 100.00% | 48 |

### `_Unknown/tu_001731F8` (placeholder)

25 matching, 2 partial, 0 not started (27 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cBxCamera::cBxCamera(void)` | Matching | 100.00% | 464 |
| `tCamTarget::func_001731F8` | Matching | 100.00% | 120 |
| `tCamTarget::func_00173270(int)` | Matching | 100.00% | 1456 |
| `cBxCamera::func_001739F0` | Matching | 100.00% | 112 |
| `cBxCamera::func_00173A60` | Matching | 100.00% | 40 |
| `cBxCamera::func_00173A88` | Matching | 100.00% | 16 |
| `cBxCamera::func_00173A98` | Matching | 100.00% | 384 |
| `cBxCamera::func_00173C48` | Matching | 100.00% | 8 |
| `cBxCamera::func_00173C50(cBoarder *)` | Matching | 100.00% | 440 |
| `cBxCamera::func_00173E08` | Matching | 100.00% | 104 |
| `cBxCamera::func_00173E70(int)` | Matching | 100.00% | 64 |
| `cBxCamera::func_00173EB0(int)` | Matching | 100.00% | 8 |
| `cBxCamera::func_00173EB8` | Matching | 100.00% | 168 |
| `cBxCamera::func_00173F60(int)` | Matching | 100.00% | 168 |
| `cBxCamera::func_00174008` | Matching | 100.00% | 8 |
| `cBxCamera::func_00174010` | Matching | 100.00% | 448 |
| `func_001741D0(float, float)` | Matching | 100.00% | 104 |
| `cBxCamera::func_00174888(char const *)` | Matching | 100.00% | 688 |
| `cBxCamera::func_00174B38` | Matching | 100.00% | 248 |
| `func_00174C30()` | Matching | 100.00% | 24 |
| `func_00174C48()` | Matching | 100.00% | 16 |
| `cBxCamera::func_00174C58(CamCamera &)` | Matching | 100.00% | 24 |
| `cBxCamera::func_00174C70(char const *)` | Matching | 100.00% | 40 |
| `cBxCamera::func_00174C98(char const *)` | Matching | 100.00% | 144 |
| `cBxCamera::func_00174D28(char const *, char const *, float)` | Matching | 100.00% | 1832 |
| `cBxCamera::func_00174238` | Partial | 97.54% | 1616 |
| `cBxCamera::func_00173C18` | Partial | 71.67% | 48 |

### `_Unknown/tu_00175450` (placeholder)

26 matching, 3 partial, 2 not started (31 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cBxCamera::~cBxCamera(void)` | Matching | 100.00% | 232 |
| `global destructors keyed to D_00335730` | Matching | 100.00% | 16 |
| `global constructors keyed to D_00335730` | Matching | 100.00% | 232 |
| `cBxCamera type_info function` | Matching | 100.00% | 64 |
| `cBxCamera::func_00175450(char const *, char const *, int, float)` | Matching | 100.00% | 1464 |
| `cBxCamera::func_00175A08(char const *, char const *, float, float, float, int, int, int)` | Matching | 100.00% | 408 |
| `cBxCamera::func_00175BA0(char const *, float, int)` | Matching | 100.00% | 208 |
| `cBxCamera::func_00175C70` | Matching | 100.00% | 64 |
| `cBxCamera::func_00175CB0` | Matching | 100.00% | 304 |
| `cBxCamera::func_00175DE0(char const *, int)` | Matching | 100.00% | 112 |
| `cBxCamera::func_00175E50` | Matching | 100.00% | 56 |
| `cBxCamera::func_00175E88(char const *)` | Matching | 100.00% | 48 |
| `cBxCamera::func_00175EB8(int)` | Matching | 100.00% | 152 |
| `cBxCamera::func_00175F50` | Matching | 100.00% | 2000 |
| `func_00176720(int *, int *, int *, int *)` | Matching | 100.00% | 304 |
| `cBxCamera::func_00177020` | Matching | 100.00% | 88 |
| `cBxCamera::func_00177640(int)` | Matching | 100.00% | 144 |
| `cBxCamera::func_001776D0(int)` | Matching | 100.00% | 32 |
| `cBxCamera::func_001776F0(int)` | Matching | 100.00% | 104 |
| `cBxCamera::func_00177758(float, float)` | Matching | 100.00% | 120 |
| `func_001777D0(int, t4Vector*, float*)` | Matching | 100.00% | 488 |
| `func_001779B8(int, t4Vector*, float*)` | Matching | 100.00% | 664 |
| `func_00177D48` | Matching | 100.00% | 80 |
| `cBxCamera::func_00177DA8` | Matching | 100.00% | 8 |
| `cBxCamera::func_00177DB0` | Matching | 100.00% | 32 |
| `cBxCamera::func_00177DD0` | Matching | 100.00% | 8 |
| `cBxCamera::func_00177078` | Partial | 95.13% | 1480 |
| `cBxCamera::func_00176F38` | Partial | 87.21% | 232 |
| `cBxCamera::func_00176850(tCamDirectorCue *)` | Partial | 79.68% | 1768 |

### `_Unknown/tu_00177F00` (placeholder)

0 matching, 0 partial, 15 not started (15 total)

### `_Unknown/tu_00178FA0` (placeholder)

0 matching, 0 partial, 7 not started (7 total)

### `_Unknown/tu_001790B8` (placeholder)

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `func_001790B8` | Matching | 100.00% | 128 |

### `_Unknown/tu_00179138` (placeholder)

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `func_00179138` | Matching | 100.00% | 128 |

### `_Unknown/tu_001791B8` (placeholder)

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `func_001791B8` | Matching | 100.00% | 128 |

### `_Unknown/tu_00179238` (placeholder)

9 matching, 0 partial, 0 not started (9 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cInput::func_00179238(cPadDevice *)` | Matching | 100.00% | 1312 |
| `cInput::func_00179758(int)` | Matching | 100.00% | 40 |
| `cInput::func_00179780(int)` | Matching | 100.00% | 40 |
| `cInput::func_001797A8(int)` | Matching | 100.00% | 40 |
| `cInput::func_001797D0(int)` | Matching | 100.00% | 40 |
| `cInput::func_001797F8(int)` | Matching | 100.00% | 32 |
| `cInput::func_00179818(int, unsigned int, int)` | Matching | 100.00% | 32 |
| `cInput::func_00179838(int, int, int)` | Matching | 100.00% | 24 |
| `cInput::func_00179850(int, int)` | Matching | 100.00% | 16 |

### `_Unknown/tu_0017AD10` (placeholder)

12 matching, 2 partial, 0 not started (14 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cPS2Device::ConvertToBxFormat(void *)` | Matching | 100.00% | 792 |
| `cPS2Device::GetInputBufferSize` | Matching | 100.00% | 8 |
| `cPS2Device::Read(void *)` | Matching | 100.00% | 8 |
| `cPS2Device::~cPS2Device(void)` | Matching | 100.00% | 80 |
| `cPS2Device type_info function` | Matching | 100.00% | 80 |
| `cPS2Device::func_0017AA58(int, int)` | Matching | 100.00% | 32 |
| `cPS2Device::func_0017AA60(int, float)` | Matching | 100.00% | 56 |
| `cPS2Device::func_0017AA68(int)` | Matching | 100.00% | 48 |
| `cPS2Device::func_0017AA70(int)` | Matching | 100.00% | 40 |
| `cPS2Device::func_0017AA80(tPadDeviceState *)` | Matching | 100.00% | 72 |
| `cPS2Device::func_0017AA88(tPadDeviceState *)` | Matching | 100.00% | 72 |
| `cPS2Device::func_0017AA90(int)` | Matching | 100.00% | 40 |
| `cPS2Device::cPS2Device(int, int, int, int)` | Partial | 93.94% | 208 |
| `cPS2Device::PadReadImpl(void *)` | Partial | 93.76% | 1288 |

### `_Unknown/tu_0017B748` (placeholder)

46 matching, 1 partial, 0 not started (47 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cApplication::AlsoInitLocale_(int)` | Matching | 100.00% | 128 |
| `cApplication::CreateModule` | Matching | 100.00% | 536 |
| `cApplication::InitLocale` | Matching | 100.00% | 112 |
| `cApplication::InitOnce` | Matching | 100.00% | 336 |
| `cApplication::Purge` | Matching | 100.00% | 352 |
| `cApplication::~cApplication(void)` | Matching | 100.00% | 80 |
| `cUnknown1CAEF8::~cUnknown1CAEF8(void)` | Matching | 100.00% | 32 |
| `cUnknown1F8C98::~cUnknown1F8C98(void)` | Matching | 100.00% | 32 |
| `cAppMan::~cAppMan(void)` | Matching | 100.00% | 40 |
| `global constructors keyed to cApplication::cApplication(cExecutionMan *)` | Matching | 100.00% | 168 |
| `cApplication::cApplication(cExecutionMan *)` | Matching | 100.00% | 256 |
| `cApplication type_info function` | Matching | 100.00% | 80 |
| `cAppMan type_info function` | Matching | 100.00% | 64 |
| `cApplication::func_0017B848(int)` | Matching | 100.00% | 96 |
| `cApplication::func_0017B8A8` | Matching | 100.00% | 144 |
| `cApplication::func_0017B938` | Matching | 100.00% | 56 |
| `cApplication::func_0017B970` | Matching | 100.00% | 16 |
| `cApplication::func_0017B980(float)` | Matching | 100.00% | 208 |
| `func_0017BDF0()` | Matching | 100.00% | 8 |
| `cApplication::func_0017C118` | Matching | 100.00% | 56 |
| `func_0017C1D0(void*)` | Matching | 100.00% | 8 |
| `cApplication::func_0017C2A0` | Matching | 100.00% | 8 |
| `cApplication::func_0017C2A8` | Matching | 100.00% | 8 |
| `cApplication::func_0017C2B0` | Matching | 100.00% | 16 |
| `cApplication::func_0017C2C0` | Matching | 100.00% | 8 |
| `cApplication::func_0017C2C8` | Matching | 100.00% | 16 |
| `cApplication::func_0017C2D8` | Matching | 100.00% | 8 |
| `cApplication::func_0017C2E0` | Matching | 100.00% | 8 |
| `cApplication::func_0017C2E8` | Matching | 100.00% | 8 |
| `cApplication::func_0017C2F0` | Matching | 100.00% | 8 |
| `cApplication::func_0017C2F8` | Matching | 100.00% | 8 |
| `cApplication::func_0017C300` | Matching | 100.00% | 8 |
| `cApplication::func_0017C308` | Matching | 100.00% | 16 |
| `cApplication::func_0017C318` | Matching | 100.00% | 16 |
| `cApplication::func_0017C328` | Matching | 100.00% | 8 |
| `cApplication::func_0017C330` | Matching | 100.00% | 8 |
| `cApplication::func_0017C338` | Matching | 100.00% | 8 |
| `cApplication::func_0017C340` | Matching | 100.00% | 8 |
| `cApplication::func_0017C348` | Matching | 100.00% | 8 |
| `cApplication::func_0017C350(cGame *)` | Matching | 100.00% | 8 |
| `cApplication::func_0017C358(cFE3D *)` | Matching | 100.00% | 8 |
| `cApplication::func_0017C360(int)` | Matching | 100.00% | 32 |
| `cApplication::func_0017C380(int)` | Matching | 100.00% | 32 |
| `cApplication::func_0017C3A0` | Matching | 100.00% | 8 |
| `cApplication::func_0017C3A8(int)` | Matching | 100.00% | 32 |
| `func_0017C4F0(void*)` | Matching (inline copy) | 100.00% | 64 |
| `cApplication::Init(int, char **)` | Partial | 92.73% | 392 |

### `_Unknown/tu_0017CC48` (placeholder)

11 matching, 0 partial, 0 not started (11 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `func_0017CC48(const unsigned short*)` | Matching | 100.00% | 56 |
| `func_0017CC80(unsigned short*, const unsigned short*)` | Matching | 100.00% | 56 |
| `func_0017CCB8(unsigned short*, const char*)` | Matching | 100.00% | 64 |
| `func_0017CCF8(char*, const unsigned short*)` | Matching | 100.00% | 56 |
| `func_0017CD30(unsigned short*, const unsigned short*, int)` | Matching | 100.00% | 64 |
| `func_0017CD70(unsigned short*, const char*, int)` | Matching | 100.00% | 72 |
| `func_0017CDB8(char*, const unsigned short*, int)` | Matching | 100.00% | 72 |
| `func_0017CE00(unsigned short*, const unsigned short*)` | Matching | 100.00% | 56 |
| `func_0017CE38(unsigned short*, const unsigned short*, ...)` | Matching | 100.00% | 56 |
| `func_0017CE70(unsigned short*, const char*, ...)` | Matching | 100.00% | 168 |
| `func_0017CF18(char*)` | Matching | 100.00% | 56 |

### `_Unknown/tu_0017E0F8` (placeholder)

41 matching, 3 partial, 1 not started (45 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cVideoLoadModule::~cVideoLoadModule(void)` | Matching | 100.00% | 24 |
| `cGame::~cGame(void)` | Matching | 100.00% | 896 |
| `global constructors keyed to cGame::cGame(void)` | Matching | 100.00% | 168 |
| `cGame::cGame(void)` | Matching | 100.00% | 80 |
| `cVideoLoadModule type_info function` | Matching | 100.00% | 80 |
| `cGame::func_0017F078` | Matching | 100.00% | 128 |
| `cGame::func_0017F0F8` | Matching | 100.00% | 96 |
| `func_0017F158(cGame*)` | Matching | 100.00% | 16 |
| `cGame::func_0017F168(int)` | Matching | 100.00% | 40 |
| `cGame::func_0017F190` | Matching | 100.00% | 16 |
| `cGame::func_0017F1A0(int)` | Matching | 100.00% | 80 |
| `cGame::func_0017F1F0(int)` | Matching | 100.00% | 312 |
| `cGame::func_0017F328` | Matching | 100.00% | 104 |
| `cGame::func_0017F390` | Matching | 100.00% | 3232 |
| `cGame::func_00180030` | Matching | 100.00% | 648 |
| `cGame::func_001802B8` | Matching | 100.00% | 152 |
| `func_00180350(cGame*)` | Matching | 100.00% | 456 |
| `cGame::func_00180518` | Matching | 100.00% | 584 |
| `cGame::func_00180760` | Matching | 100.00% | 232 |
| `cGame::func_00180848` | Matching | 100.00% | 456 |
| `cGame::func_00180A10` | Matching | 100.00% | 328 |
| `cGame::func_00180C70` | Matching | 100.00% | 152 |
| `func_00181470(int)` | Matching | 100.00% | 56 |
| `cGame::func_001814A8(int)` | Matching | 100.00% | 24 |
| `cGame::func_001814C0` | Matching | 100.00% | 224 |
| `cGame::func_001815A0` | Matching | 100.00% | 152 |
| `cGame::func_00181878` | Matching | 100.00% | 72 |
| `func_001818C0()` | Matching | 100.00% | 72 |
| `cUnknown337FE8::func_00181A48(tRGB const &)` | Matching | 100.00% | 16 |
| `func_00181A58()` | Matching | 100.00% | 8 |
| `func_00181A60()` | Matching | 100.00% | 8 |
| `cVideoLoadModule::func_00182060` | Matching | 100.00% | 8 |
| `cGame::func_00182068` | Matching | 100.00% | 232 |
| `cVideoLoadModule::unknownSlot1` | Matching | 100.00% | 8 |
| `cVideoLoadModule::unknownSlot2` | Matching | 100.00% | 8 |
| `cGame::unknownSlot2` | Matching | 100.00% | 16 |
| `cVideoLoadModule::unknownSlot3` | Matching | 100.00% | 8 |
| `cVideoLoadModule::unknownSlot5` | Matching | 100.00% | 8 |
| `cGame::unknownSlot5` | Matching | 100.00% | 928 |
| `cVideoLoadModule::unknownSlot6` | Matching | 100.00% | 8 |
| `cGame::unknownSlot6` | Matching | 100.00% | 720 |
| `cGame::func_00181638` | Partial | 98.92% | 576 |
| `func_00180B58(cGame*)` | Partial | 98.14% | 280 |
| `cGame::Init` | Partial | 97.44% | 2992 |

### `_Unknown/tu_00181AD0` (placeholder)

39 matching, 0 partial, 9 not started (48 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cGameState type_info function` | Matching | 100.00% | 80 |
| `cGameModule type_info function` | Matching | 100.00% | 64 |
| `cGame type_info function` | Matching | 100.00% | 96 |
| `func_00181B20()` | Matching | 100.00% | 8 |
| `cGame::func_00181B68` | Matching | 100.00% | 8 |
| `cGame::func_00181B70(int)` | Matching | 100.00% | 16 |
| `cGame::func_00181B80(t3Vector const &, int)` | Matching | 100.00% | 136 |
| `cGame::func_00181C08` | Matching | 100.00% | 24 |
| `cGame::func_00181C20(int)` | Matching | 100.00% | 16 |
| `cGame::func_00181C30` | Matching | 100.00% | 24 |
| `cGame::func_00181C48(int)` | Matching | 100.00% | 16 |
| `cGame::func_00181C58` | Matching | 100.00% | 24 |
| `cGame::func_00181C70(int)` | Matching | 100.00% | 16 |
| `cGame::func_00181C80(float)` | Matching | 100.00% | 24 |
| `cGame::func_00181C98` | Matching | 100.00% | 24 |
| `cGame::func_00181CB0` | Matching | 100.00% | 24 |
| `cGame::func_00181CC8` | Matching | 100.00% | 24 |
| `cGame::func_00181CE0(int)` | Matching | 100.00% | 16 |
| `cGame::func_00181CF0(int)` | Matching | 100.00% | 8 |
| `cGame::func_00181CF8` | Matching | 100.00% | 8 |
| `cGame::func_00181D00(int)` | Matching | 100.00% | 16 |
| `cGame::func_00181D10` | Matching | 100.00% | 24 |
| `cGame::func_00181D28` | Matching | 100.00% | 24 |
| `cGame::func_00181D40(int)` | Matching | 100.00% | 16 |
| `func_00181D50(cGame*)` | Matching | 100.00% | 16 |
| `cGame::func_00181D60` | Matching | 100.00% | 16 |
| `cGame::func_00181D70` | Matching | 100.00% | 8 |
| `cGame::func_00181D78` | Matching | 100.00% | 8 |
| `cGame::func_00181D80` | Matching | 100.00% | 16 |
| `cGame::func_00181D90` | Matching | 100.00% | 16 |
| `cGame::func_00181DA0` | Matching | 100.00% | 8 |
| `cGame::func_00181DA8` | Matching | 100.00% | 16 |
| `cGame::func_00181DB8` | Matching | 100.00% | 8 |
| `cGame::func_00181DC0` | Matching | 100.00% | 8 |
| `cGame::func_00181DC8` | Matching | 100.00% | 8 |
| `cGame::func_00181DD0(int)` | Matching | 100.00% | 8 |
| `cGame::func_00181DD8` | Matching | 100.00% | 8 |
| `cUnknown337FE8::func_00182040(float, float, float)` | Matching | 100.00% | 32 |
| `cGame::unknownSlot3` | Matching | 100.00% | 8 |

### `_Unknown/tu_00182060` (placeholder)

2 matching, 0 partial, 1 not started (3 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `func_00182060()` | Matching | 100.00% | 8 |
| `func_00182068()` | Matching | 100.00% | 8 |

### `_Unknown/tu_001820B0` (placeholder)

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `main` | Matching | 100.00% | 192 |

### `_Unknown/tu_001845A0` (placeholder)

7 matching, 0 partial, 1 not started (8 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `global constructors keyed to cStartScreenSingle::func_00182068(void)` | Matching | 100.00% | 168 |
| `cStartScreenSingle type_info function` | Matching | 100.00% | 80 |
| `cStartScreenSingle::func_00182068` | Matching | 100.00% | 64 |
| `cStartScreenSingle::func_001850E8(int)` | Matching | 100.00% | 808 |
| `cStartScreenSingle::unknownSlot5` | Matching | 100.00% | 2824 |
| `cStartScreenSingle::unknownSlot6` | Matching | 100.00% | 32 |
| `cStartScreenSingle::unknownSlot7` | Matching | 100.00% | 1168 |

### `_Unknown/tu_001859C0` (placeholder)

3 matching, 0 partial, 0 not started (3 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cCourseResolveUnknown::func_001859C0` | Matching | 100.00% | 104 |
| `cCourseResolveUnknown::func_00185A28` | Matching | 100.00% | 80 |
| `cCourseResolveUnknown::func_00185A78(int)` | Matching | 100.00% | 160 |

### `_Unknown/tu_00186268` (placeholder)

10 matching, 0 partial, 0 not started (10 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cAIUnknown64::~cAIUnknown64(void)` | Matching | 100.00% | 80 |
| `cAIUnknown64::cAIUnknown64(void)` | Matching | 100.00% | 40 |
| `cAIUnknown64::func_00186268` | Matching | 100.00% | 224 |
| `cAIUnknown64::func_00186348` | Matching | 100.00% | 8 |
| `func_00186350(cAIUnknown64*, int)` | Matching | 100.00% | 24 |
| `cAIUnknown64::func_00186368(int)` | Matching | 100.00% | 24 |
| `cAIUnknown64::func_00186380(char const *)` | Matching | 100.00% | 120 |
| `cAIUnknown64::func_001863F8(int)` | Matching | 100.00% | 72 |
| `cAIUnknown64::func_00186440(int)` | Matching | 100.00% | 32 |
| `func_00186460(void*)` | Matching (inline copy) | 100.00% | 64 |

### `_Unknown/tu_001864F8` (placeholder)

9 matching, 0 partial, 0 not started (9 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cVideoModule::Init` | Matching | 100.00% | 40 |
| `cVideoModule::~cVideoModule(void)` | Matching | 100.00% | 96 |
| `global constructors keyed to cVideoModule::cVideoModule(char const *, int)` | Matching | 100.00% | 168 |
| `cVideoModule::cVideoModule(char const *, int)` | Matching | 100.00% | 88 |
| `cVideoModule::func_00182068` | Matching | 100.00% | 72 |
| `cVideoModule::unknownSlot2` | Matching | 100.00% | 88 |
| `cVideoModule::unknownSlot3` | Matching | 100.00% | 8 |
| `cVideoModule::unknownSlot5` | Matching | 100.00% | 848 |
| `cVideoModule::unknownSlot6` | Matching | 100.00% | 144 |

### `_Unknown/tu_00186AB0` (placeholder)

1 matching, 0 partial, 3 not started (4 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `func_00186B68(void*)` | Matching | 100.00% | 64 |

### `_Unknown/tu_00186BB0` (placeholder)

33 matching, 0 partial, 0 not started (33 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cDebugMenu::~cDebugMenu(void)` | Matching | 100.00% | 208 |
| `cResolutionMenu::~cResolutionMenu(void)` | Matching | 100.00% | 192 |
| `cGameOptionsMenu::~cGameOptionsMenu(void)` | Matching | 100.00% | 112 |
| `cSoundVolumeMenu::~cSoundVolumeMenu(void)` | Matching | 100.00% | 184 |
| `cBezierOptionsMenu::~cBezierOptionsMenu(void)` | Matching | 100.00% | 136 |
| `cRenderOptionsMenu::~cRenderOptionsMenu(void)` | Matching | 100.00% | 176 |
| `global constructors keyed to cResolutionMenu::cResolutionMenu(void)` | Matching | 100.00% | 168 |
| `cDebugMenu::cDebugMenu(void)` | Matching | 100.00% | 640 |
| `cResolutionMenu::cResolutionMenu(void)` | Matching | 100.00% | 328 |
| `cGameOptionsMenu::cGameOptionsMenu(void)` | Matching | 100.00% | 384 |
| `cSoundVolumeMenu::cSoundVolumeMenu(void)` | Matching | 100.00% | 672 |
| `cBezierOptionsMenu::cBezierOptionsMenu(void)` | Matching | 100.00% | 760 |
| `cRenderOptionsMenu::cRenderOptionsMenu(void)` | Matching | 100.00% | 624 |
| `cDebugMenu type_info function` | Matching | 100.00% | 80 |
| `cResolutionMenu type_info function` | Matching | 100.00% | 80 |
| `cGameOptionsMenu type_info function` | Matching | 100.00% | 80 |
| `cSoundVolumeMenu type_info function` | Matching | 100.00% | 80 |
| `cBezierOptionsMenu type_info function` | Matching | 100.00% | 80 |
| `cRenderOptionsMenu type_info function` | Matching | 100.00% | 80 |
| `cDebugMenu::func_00187AD0` | Matching | 100.00% | 8 |
| `cSoundVolumeMenu::func_00187F58` | Matching | 100.00% | 264 |
| `cDebugMenu::func_001883B8` | Matching | 100.00% | 8 |
| `cSoundVolumeMenu::input` | Matching | 100.00% | 32 |
| `cGameOptionsMenu::onChange(cMenuItem *)` | Matching | 100.00% | 40 |
| `cSoundVolumeMenu::onChange(cMenuItem *)` | Matching | 100.00% | 656 |
| `cBezierOptionsMenu::onChange(cMenuItem *)` | Matching | 100.00% | 360 |
| `cRenderOptionsMenu::onChange(cMenuItem *)` | Matching | 100.00% | 208 |
| `cDebugMenu::onCommand(cMenuItem *, int)` | Matching | 100.00% | 248 |
| `cResolutionMenu::onCommand(cMenuItem *, int)` | Matching | 100.00% | 96 |
| `cGameOptionsMenu::onCommand(cMenuItem *, int)` | Matching | 100.00% | 216 |
| `cDebugMenu::onGainFocus(cMenuSys *)` | Matching | 100.00% | 80 |
| `cResolutionMenu::onGainFocus(cMenuSys *)` | Matching | 100.00% | 216 |
| `cDebugMenu::onLoseFocus` | Matching | 100.00% | 152 |

### `_Unknown/tu_0018E850` (placeholder)

8 matching, 1 partial, 0 not started (9 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cReplay::~cReplay(void)` | Matching | 100.00% | 224 |
| `cReplay::allocReplayFrame` | Matching | 100.00% | 88 |
| `cReplay::frameSync` | Matching | 100.00% | 8 |
| `cReplay::freeOneReplayFrame` | Matching | 100.00% | 128 |
| `cReplay::freeReplayFrame(cReplayFrame *)` | Matching | 100.00% | 128 |
| `cReplay::func_0018EEC0(cReplayFrame *)` | Matching | 100.00% | 96 |
| `cReplay::init` | Matching | 100.00% | 256 |
| `cReplay::reset` | Matching | 100.00% | 664 |
| `cReplay::cReplay(int, int, int)` | Partial | 97.06% | 408 |

### `_Unknown/tu_00196128` (placeholder)

22 matching, 0 partial, 0 not started (22 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `global constructors keyed to cUnknown195FF0::cUnknown195FF0(void)` | Matching | 100.00% | 168 |
| `cUnknown195FF0::cUnknown195FF0(void)` | Matching | 100.00% | 40 |
| `cUnknown195FF0::func_001957D8(int, int)` | Matching | 100.00% | 624 |
| `cUnknown195FF0::func_00195A48` | Matching | 100.00% | 576 |
| `cUnknown195FF0::func_00195C88(int, int)` | Matching | 100.00% | 344 |
| `cUnknown195FF0::func_00195DE0(int, int)` | Matching | 100.00% | 264 |
| `cUnknown195FF0::func_00195EE8` | Matching | 100.00% | 264 |
| `cUnknown195FF0::func_00195FF0` | Matching | 100.00% | 56 |
| `cUnknown195FF0::func_00196028(cFont *)` | Matching | 100.00% | 72 |
| `cUnknown195FF0::func_00196070(float, float, float, float)` | Matching | 100.00% | 24 |
| `cUnknown195FF0::func_00196088(unsigned short const *)` | Matching | 100.00% | 160 |
| `cUnknown195FF0::func_00196128(char const *)` | Matching | 100.00% | 192 |
| `cUnknown195FF0::func_001961E8(float)` | Matching | 100.00% | 8 |
| `cUnknown195FF0::func_001961F0(float, float)` | Matching | 100.00% | 40 |
| `cUnknown195FF0::func_00196218(int)` | Matching | 100.00% | 648 |
| `cUnknown195FF0::func_001964A0` | Matching | 100.00% | 56 |
| `cUnknown195FF0::func_001964D8` | Matching | 100.00% | 88 |
| `cUnknown195FF0::func_00196530` | Matching | 100.00% | 136 |
| `cUnknown195FF0::func_001965B8` | Matching | 100.00% | 48 |
| `cUnknown337FE8::func_00196690(tARGB const &)` | Matching | 100.00% | 24 |
| `func_001966A8(void*)` | Matching | 100.00% | 64 |
| `cUnknown337FE8::func_001966E8(float, float, float, float)` | Matching | 100.00% | 24 |

### `_Unknown/tu_00196990` (placeholder)

7 matching, 0 partial, 0 not started (7 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `global constructors keyed to cEventPath::populateDataWithDefaults(void)` | Matching | 100.00% | 104 |
| `cEventPath type_info function` | Matching | 100.00% | 80 |
| `cEventPath::getBaseDistanceLeft(void) const` | Matching | 100.00% | 8 |
| `cEventPath::getEventsInRange(float, float, tPathEventNode ***, int *, int)` | Matching | 100.00% | 40 |
| `cEventPath::isForkInPath(float, float)` | Matching | 100.00% | 128 |
| `cEventPath::populateDataWithDefaults` | Matching | 100.00% | 8 |
| `cEventPath::populateData(char *, int, int)` | Matching | 100.00% | 24 |

### `_Unknown/tu_00196B18` (placeholder)

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `func_00196B18` | Matching | 100.00% | 208 |

### `_Unknown/tu_00196BE8` (placeholder)

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `func_00196BE8` | Matching | 100.00% | 104 |

### `_Unknown/tu_00196C50` (placeholder)

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `func_00196C50` | Matching | 100.00% | 104 |

### `_Unknown/tu_00196CB8` (placeholder)

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `func_00196CB8` | Matching | 100.00% | 208 |

### `_Unknown/tu_00196D88` (placeholder)

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `func_00196D88` | Matching | 100.00% | 208 |

### `_Unknown/tu_00196E58` (placeholder)

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `func_00196E58` | Matching | 100.00% | 208 |

### `_Unknown/tu_00198810` (placeholder)

53 matching, 0 partial, 2 not started (55 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cAnimComboNode::~cAnimComboNode(void)` | Matching | 100.00% | 112 |
| `cAnimDeltaNode::~cAnimDeltaNode(void)` | Matching | 100.00% | 24 |
| `cAnimObjectNode::~cAnimObjectNode(void)` | Matching | 100.00% | 272 |
| `cAnimTexFlipNode::~cAnimTexFlipNode(void)` | Matching | 100.00% | 112 |
| `global constructors keyed to cAnimObjectNode::cAnimObjectNode(int, int, tInstanceRecord *, tAnimObjectData *, int, int)` | Matching | 100.00% | 128 |
| `cAnimComboNode::cAnimComboNode(int, cBxReplayFrame *)` | Matching | 100.00% | 256 |
| `cAnimComboNode::cAnimComboNode(int, tInstanceRecord *, tAnimObjectData *, int)` | Matching | 100.00% | 392 |
| `cAnimDeltaNode::cAnimDeltaNode(int, cBxReplayFrame *)` | Matching | 100.00% | 80 |
| `cAnimDeltaNode::cAnimDeltaNode(int, tInstanceRecord *, tAnimObjectData *, int)` | Matching | 100.00% | 88 |
| `cAnimObjectNode::cAnimObjectNode(int, cBxReplayFrame *)` | Matching | 100.00% | 608 |
| `cAnimObjectNode::cAnimObjectNode(int, int, tInstanceRecord *, tAnimObjectData *, int, int)` | Matching | 100.00% | 824 |
| `cAnimTexFlipNode::cAnimTexFlipNode(int, cBxReplayFrame *)` | Matching | 100.00% | 120 |
| `cAnimTexFlipNode::cAnimTexFlipNode(int, tInstanceRecord *, tAnimObjectData *, int)` | Matching | 100.00% | 344 |
| `cAnimComboNode type_info function` | Matching | 100.00% | 96 |
| `cAnimDeltaNode type_info function` | Matching | 100.00% | 88 |
| `cAnimObjectNode type_info function` | Matching | 100.00% | 96 |
| `cAnimTexFlipNode type_info function` | Matching | 100.00% | 96 |
| `cAnimComboNodeState type_info function` | Matching | 100.00% | 120 |
| `cAnimObjectNodeState type_info function` | Matching | 100.00% | 80 |
| `cAnimTexFlipNodeState type_info function` | Matching | 100.00% | 120 |
| `cAnimObjectNode::func_0013B748` | Matching | 100.00% | 8 |
| `cAnimObjectNode::func_0013B758(t4Vector const &, t3Vector const &)` | Matching | 100.00% | 8 |
| `cAnimObjectNode::func_0013B760` | Matching | 100.00% | 736 |
| `cAnimObjectNode::func_0013B798(tScriptRider *, tScriptPose const *, tScriptPose const *)` | Matching | 100.00% | 264 |
| `cAnimObjectNode::func_0013B7B0` | Matching | 100.00% | 16 |
| `cAnimObjectNode::func_0017DF00` | Matching | 100.00% | 64 |
| `cAnimTexFlipNode::func_0017DF00` | Matching | 100.00% | 64 |
| `cAnimObjectNode::func_00198FC0` | Matching | 100.00% | 112 |
| `cAnimObjectNode::func_00199030` | Matching | 100.00% | 40 |
| `cAnimComboNode::func_00199258` | Matching | 100.00% | 304 |
| `cAnimObjectNode::func_00199258` | Matching | 100.00% | 136 |
| `cAnimObjectNode::func_00199320(t4Matrix const *, int)` | Matching | 100.00% | 1328 |
| `cAnimTexFlipNode::func_00199320(t4Matrix const *, int)` | Matching | 100.00% | 80 |
| `cAnimObjectNode::func_001998D0(int)` | Matching | 100.00% | 40 |
| `cAnimObjectNode::func_00199CC8(t4Vector const &, t3Vector const &)` | Matching | 100.00% | 64 |
| `cAnimObjectNode::func_0019AA18` | Matching | 100.00% | 152 |
| `cAnimObjectNode::func_0019AAB0` | Matching | 100.00% | 408 |
| `cAnimObjectNode::func_0019ADE8` | Matching | 100.00% | 8 |
| `func_0019AE90(void*)` | Matching | 100.00% | 64 |
| `func_0019AED0(void*)` | Matching | 100.00% | 64 |
| `cAnimComboNode::loseFocus` | Matching | 100.00% | 128 |
| `cAnimObjectNode::loseFocus` | Matching | 100.00% | 88 |
| `cAnimComboNode::signal(int, float)` | Matching | 100.00% | 192 |
| `cAnimDeltaNode::signal(int, float)` | Matching | 100.00% | 48 |
| `cAnimObjectNode::signal(int, float)` | Matching | 100.00% | 128 |
| `cAnimComboNode::update` | Matching | 100.00% | 184 |
| `cAnimDeltaNode::update` | Matching | 100.00% | 248 |
| `cAnimObjectNode::update` | Matching | 100.00% | 424 |
| `cAnimTexFlipNode::update` | Matching | 100.00% | 312 |
| `cAnimComboNode::writeToReplayFrame(cBxReplayFrame *)` | Matching | 100.00% | 104 |
| `cAnimDeltaNode::writeToReplayFrame(cBxReplayFrame *)` | Matching | 100.00% | 64 |
| `cAnimObjectNode::writeToReplayFrame(cBxReplayFrame *)` | Matching | 100.00% | 240 |
| `cAnimTexFlipNode::writeToReplayFrame(cBxReplayFrame *)` | Matching | 100.00% | 88 |

### `_Unknown/tu_0019B090` (placeholder)

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/tu_0019B0D0` (placeholder)

12 matching, 2 partial, 0 not started (14 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `global constructors keyed to cUnknown337FE8::cUnknown337FE8(void)` | Matching | 100.00% | 16 |
| `cUnknown337FE8::cUnknown337FE8(void)` | Matching | 100.00% | 56 |
| `cUnknown337FE8::func_0019B108(float, float, float, float)` | Matching | 100.00% | 408 |
| `cUnknown337FE8::func_0019B2A0(float, float, float, float, tARGB const &, tARGB const &, tARGB const &, tARGB const &)` | Matching | 100.00% | 568 |
| `cUnknown337FE8::func_0019B4D8(float, float, float, float, tVec4F const &, tVec4F const &, tVec4F const &, tVec4F const &, float, float, float, float)` | Matching | 100.00% | 600 |
| `cUnknown337FE8::func_0019B730(float, float, float, float, float, float, float, float)` | Matching | 100.00% | 408 |
| `cUnknown337FE8::func_0019BDF8(float, float, float, float, float, float, float, float)` | Matching | 100.00% | 408 |
| `cUnknown337FE8::func_0019BF90(float, float, float, float, tVec4F const &, tVec4F const &, tVec4F const &, tVec4F const &, float, float, float, float)` | Matching | 100.00% | 600 |
| `cUnknown337FE8::func_0019C1E8(float, float, float, float)` | Matching | 100.00% | 296 |
| `cUnknown337FE8::func_0019C310(float, float, float, float, tARGB const &, tARGB const &)` | Matching | 100.00% | 328 |
| `cUnknown337FE8::func_0019C458(float, float, float, float)` | Matching | 100.00% | 456 |
| `cUnknown337FE8::func_0019C620(float, float, float, float, float, float)` | Matching | 100.00% | 344 |
| `cUnknown337FE8::func_0019BB48(float, float, float, float, float, float, float, float, float)` | Partial | 99.88% | 688 |
| `cUnknown337FE8::func_0019B8C8(float, float, float, float, float)` | Partial | 99.88% | 640 |

### `_Unknown/tu_0019C788` (placeholder)

5 matching, 0 partial, 0 not started (5 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cFont::~cFont(void)` | Matching | 100.00% | 80 |
| `cFont::cFont(char const *, int)` | Matching | 100.00% | 80 |
| `cFont::cFont(int)` | Matching | 100.00% | 48 |
| `cFont::loadFont(char const *, int)` | Matching | 100.00% | 120 |
| `cFont::purge` | Matching | 100.00% | 64 |

### `_Unknown/tu_0019E7A0` (placeholder)

2 matching, 0 partial, 0 not started (2 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `func_0019E7A0(int, tARGB*)` | Matching | 100.00% | 160 |
| `func_0019E840(int, tVec4F*)` | Matching | 100.00% | 72 |

### `_Unknown/tu_001C08A8` (placeholder)

9 matching, 0 partial, 0 not started (9 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cPS2IntC::func_001C08A8` | Matching | 100.00% | 72 |
| `cPS2IntC::func_001C08F0` | Matching | 100.00% | 48 |
| `cPS2IntC::func_001C0920` | Matching | 100.00% | 56 |
| `cPS2IntC::func_001C0958` | Matching | 100.00% | 56 |
| `cPS2IntC::func_001C0990` | Matching | 100.00% | 56 |
| `cPS2IntC::func_001C09C8` | Matching | 100.00% | 8 |
| `func_001C09D0(unsigned long*)` | Matching (hand-written asm) | 100.00% | 400 |
| `func_001C0B60(const unsigned long*)` | Matching (hand-written asm) | 100.00% | 272 |
| `func_001C0C70(int)` | Matching | 100.00% | 104 |

### `_Unknown/tu_001C7290` (placeholder)

2 matching, 0 partial, 0 not started (2 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `func_001C7290(cGame*)` | Matching | 100.00% | 88 |
| `func_001C72E8(cGame*)` | Matching | 100.00% | 1320 |

### `_Unknown/tu_001C7E90` (placeholder)

5 matching, 0 partial, 2 not started (7 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cPlayerShadow::AddShadow` | Matching | 100.00% | 112 |
| `cPlayerShadow::CalculateShadowProjection(t3Vector const &, t3Vector const &, t3Vector const &, t4Matrix const *, t4Vector const *)` | Matching | 100.00% | 3384 |
| `cPlayerShadow::LockShadowTexture` | Matching | 100.00% | 96 |
| `global constructors keyed to cPlayerShadow::CalculateShadowProjection(t3Vector const &, t3Vector const &, t3Vector const &, t4Matrix const *, t4Vector const *)` | Matching | 100.00% | 128 |
| `cPlayerShadow::cPlayerShadow(void)` | Matching | 100.00% | 56 |

### `_Unknown/tu_001CAEF8` (placeholder)

2 matching, 0 partial, 0 not started (2 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `global constructors keyed to cUnknown1CAEF8::cUnknown1CAEF8(void)` | Matching | 100.00% | 168 |
| `cUnknown1CAEF8::cUnknown1CAEF8(void)` | Matching | 100.00% | 216 |

### `_Unknown/tu_001CBB38` (placeholder)

0 matching, 0 partial, 2 not started (2 total)

### `_Unknown/tu_001CBDB8` (placeholder)

4 matching, 1 partial, 0 not started (5 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cLensFXObjNode::~cLensFXObjNode(void)` | Matching | 100.00% | 104 |
| `cLensFXObjNode::cLensFXObjNode(int)` | Matching | 100.00% | 496 |
| `cLensFXObjNode::func_0017DF00` | Matching | 100.00% | 616 |
| `cLensFXObjNode::func_001CC088(tLightRecord *, float)` | Matching | 100.00% | 264 |
| `cLensFXObjNode::func_001CC190` | Partial | 99.64% | 3760 |

### `_Unknown/tu_001D50B0` (placeholder)

28 matching, 0 partial, 0 not started (28 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `tNodeEffect::~tNodeEffect(void)` | Matching | 100.00% | 32 |
| `tNodeEffect::tNodeEffect(void)` | Matching | 100.00% | 8 |
| `tParticleEmitter::calcBoundBox(tBoundBox &)` | Matching | 100.00% | 10536 |
| `tNodeEffect::func_001D8490(t4Matrix const &, tParticleData const *)` | Matching | 100.00% | 1592 |
| `tNodeEffect::func_001D8AC8(float)` | Matching | 100.00% | 56 |
| `tNodeEffect::func_001D8B20` | Matching | 100.00% | 168 |
| `tNodeEffect::func_001D8BC8` | Matching | 100.00% | 384 |
| `func_001D8DC0` | Matching (inline copy) | 100.00% | 48 |
| `func_001D8DF0(void*)` | Matching (inline copy) | 100.00% | 64 |
| `tParticleEmitter::init(int, int, float, float, t4Vector const &, float)` | Matching | 100.00% | 208 |
| `tParticleEmitter::nextRand(float &)` | Matching | 100.00% | 40 |
| `tParticleEmitter::randomize` | Matching | 100.00% | 360 |
| `tNodeEffect::readFromReplayFrame(cBxReplayFrame *)` | Matching | 100.00% | 64 |
| `tParticleEmitter::setColour(t4Vector const &, t4Vector const &, t4Vector const &, t4Vector const &, float)` | Matching | 100.00% | 256 |
| `tParticleEmitter::setEternal` | Matching | 100.00% | 24 |
| `tParticleEmitter::setLife(float, float)` | Matching | 100.00% | 32 |
| `tParticleEmitter::setLine(t4Vector const &, t4Vector const &)` | Matching | 100.00% | 152 |
| `tParticleEmitter::setMotion(t4Vector const &, float)` | Matching | 100.00% | 104 |
| `tParticleEmitter::setPlane(t4Vector const &, t4Vector const &, t4Vector const &)` | Matching | 100.00% | 200 |
| `tParticleEmitter::setPoint(t4Vector const &)` | Matching | 100.00% | 72 |
| `tParticleEmitter::setSize(float, float)` | Matching | 100.00% | 24 |
| `tParticleEmitter::setTime(float)` | Matching | 100.00% | 16 |
| `tParticleEmitter::setVelocity(t4Vector const &, t4Vector const &, t4Vector const &, t4Vector const &)` | Matching | 100.00% | 336 |
| `tParticleEmitter::setVelocity(t4Vector const &, float)` | Matching | 100.00% | 544 |
| `tParticleEmitter::stepContinous(float)` | Matching | 100.00% | 304 |
| `tParticleEmitter::step(float)` | Matching | 100.00% | 24 |
| `tParticleEmitter::stopMotion` | Matching | 100.00% | 40 |
| `tNodeEffect::writeToReplayFrame(cBxReplayFrame *)` | Matching | 100.00% | 56 |

### `_Unknown/tu_001D9BA8` (placeholder)

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `global constructors keyed to D_003D0EF0` | Matching | 100.00% | 56 |

### `_Unknown/tu_001EA408` (placeholder)

8 matching, 2 partial, 1 not started (11 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cPS2LensFXObjNode::~cPS2LensFXObjNode(void)` | Matching | 100.00% | 24 |
| `cPS2LensFXObjNode::cPS2LensFXObjNode(int)` | Matching | 100.00% | 56 |
| `func_001EA408(int, int)` | Matching | 100.00% | 200 |
| `cPS2LensFXObjNode::func_001EA990` | Matching | 100.00% | 176 |
| `cPS2LensFXObjNode::func_001EAA40` | Matching | 100.00% | 40 |
| `cPS2LensFXObjNode::func_001EAA68(tViewInfo *)` | Matching | 100.00% | 288 |
| `cPS2LensFXObjNode::func_001EAB88` | Matching | 100.00% | 8 |
| `cPS2LensFXObjNode::sampleZBuffer(tLensRect &, tLensRect &, float)` | Matching | 100.00% | 1136 |
| `cPS2LensFXObjNode::func_001EB0A8(tLensSun *)` | Partial | 68.32% | 1240 |
| `cPS2LensFXObjNode::func_001EAB90(tLensHalo *)` | Partial | 48.38% | 1304 |

### `_Unknown/tu_001F08D0` (placeholder)

14 matching, 0 partial, 0 not started (14 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cUnknown1F0E58::~cUnknown1F0E58(void)` | Matching | 100.00% | 32 |
| `cUnknown1F10C0::~cUnknown1F10C0(void)` | Matching | 100.00% | 152 |
| `cUnknown1F0E58::cUnknown1F0E58(void)` | Matching | 100.00% | 8 |
| `cUnknown1F10C0::cUnknown1F10C0(void)` | Matching | 100.00% | 104 |
| `tBoarderRenderRecord::func_001F08D0(tBoarderRenderMatrix *)` | Matching | 100.00% | 1416 |
| `cUnknown1F0E58::func_001F0E80` | Matching | 100.00% | 200 |
| `cUnknown1F0E58::func_001F0F48` | Matching | 100.00% | 376 |
| `cUnknown1F10C0::func_001F11C0(int, int, int, int, int, int)` | Matching | 100.00% | 152 |
| `cUnknown1F10C0::func_001F1258` | Matching | 100.00% | 120 |
| `cUnknown1F10C0::func_001F12D0` | Matching | 100.00% | 224 |
| `cUnknown1F10C0::func_001F13B0` | Matching | 100.00% | 152 |
| `cUnknown1F10C0::func_001F1448(int)` | Matching | 100.00% | 64 |
| `cUnknown1F10C0::func_001F1488(int)` | Matching | 100.00% | 88 |
| `func_001F14E0` | Matching (inline copy) | 100.00% | 64 |

### `_Unknown/tu_001F1520` (placeholder)

4 matching, 0 partial, 0 not started (4 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cUnknown1F8C98::func_001F1520` | Matching | 100.00% | 96 |
| `cUnknown1F8C98::func_001F1580` | Matching | 100.00% | 11968 |
| `cUnknown1F8C98::func_001F4440` | Matching | 100.00% | 15080 |
| `cUnknown1F8C98::func_001F7F28` | Matching | 100.00% | 3440 |

### `_Unknown/tu_001F8C98` (placeholder)

19 matching, 2 partial, 1 not started (22 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `global constructors keyed to cUnknown1F8C98::func_001F8C98(void *)` | Matching | 100.00% | 56 |
| `cUnknown1F8C98::func_001F8C98(void *)` | Matching | 100.00% | 1000 |
| `cUnknown1F8C98::func_001F9080(void *)` | Matching | 100.00% | 840 |
| `cUnknown1F8C98::func_001F93C8(void *)` | Matching | 100.00% | 392 |
| `cUnknown1F8C98::func_001F9550(void *)` | Matching | 100.00% | 184 |
| `cUnknown1F8C98::func_001F9608(void *)` | Matching | 100.00% | 88 |
| `cUnknown1F8C98::func_001F9660(void *)` | Matching | 100.00% | 312 |
| `cUnknown1F8C98::func_001F9798(void *)` | Matching | 100.00% | 472 |
| `cUnknown1F8C98::func_001F9970(int, int)` | Matching | 100.00% | 136 |
| `cUnknown1F8C98::func_001F99F8(int, int)` | Matching | 100.00% | 136 |
| `cUnknown1F8C98::func_001F9A80(int, int)` | Matching | 100.00% | 136 |
| `cUnknown1F8C98::func_001F9B08(int, int)` | Matching | 100.00% | 136 |
| `cUnknown1F8C98::func_001F9B90(int, int)` | Matching | 100.00% | 136 |
| `cUnknown1F8C98::func_001F9C18(int, int)` | Matching | 100.00% | 136 |
| `func_001F9CA0(void*, int, int)` | Matching | 100.00% | 136 |
| `func_001F9E50(void*, int)` | Matching | 100.00% | 40 |
| `cUnknown1F8C98::func_001F9E78(int)` | Matching | 100.00% | 24 |
| `cUnknown1F8C98::func_001F9E90(int, int)` | Matching | 100.00% | 88 |
| `cUnknown1F8C98::func_001F9EE8(int, tOverlayRecord const &)` | Matching | 100.00% | 80 |
| `cUnknown1F8C98::func_001F9F38` | Partial | 98.49% | 344 |
| `func_001F9D28(void*)` | Partial | 97.47% | 296 |

### `_Unknown/tu_001FB4E0` (placeholder)

10 matching, 1 partial, 1 not started (12 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cPS2TexMan::Swizzle4Block(unsigned char *, unsigned char *)` | Matching | 100.00% | 288 |
| `cPS2TexMan::Swizzle4Tile(int, int, unsigned char *, unsigned char *)` | Matching | 100.00% | 656 |
| `cPS2TexMan::Swizzle4(int, int, unsigned char *, unsigned char *)` | Matching | 100.00% | 744 |
| `cPS2TexMan::Swizzle8Block(unsigned char *, unsigned char *)` | Matching | 100.00% | 144 |
| `cPS2TexMan::Swizzle8Tile(int, int, unsigned char *, unsigned char *)` | Matching | 100.00% | 656 |
| `cPS2TexMan::Swizzle8(int, int, char *, char *)` | Matching | 100.00% | 736 |
| `func_001FC178(void*, float, float, float, float, int)` | Matching | 100.00% | 440 |
| `func_001FC330(void *, float, float, int, float, float, tVec4F const &, tVec4F const &, tVec4F const &, tVec4F const &)` | Matching | 100.00% | 1016 |
| `func_001FC728(void*, float, float, float, float, int, float, float)` | Matching | 100.00% | 1440 |
| `func_001FEAF0(void*, float, float, float, int, float, float)` | Matching | 100.00% | 416 |
| `func_001FCCC8(void *, float, float, float, float, int, float, float, tVec4F const &, tVec4F const &, tVec4F const &, tVec4F const &)` | Partial | 99.29% | 7720 |

### `_Unknown/tu_001FECC8` (placeholder)

12 matching, 0 partial, 0 not started (12 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cAIUnknown72C::cAIUnknown72C(void)` | Matching | 100.00% | 32 |
| `cAIUnknown72C::func_001FECE8` | Matching | 100.00% | 792 |
| `cAIUnknown72C::func_001FF000` | Matching | 100.00% | 688 |
| `func_001FF2B0(cAIUnknown72C*, float)` | Matching | 100.00% | 536 |
| `cAIUnknown72C::func_001FF4C8(float)` | Matching | 100.00% | 200 |
| `cAIUnknown72C::func_001FF590` | Matching | 100.00% | 120 |
| `cAIUnknown72C::func_001FF608` | Matching | 100.00% | 64 |
| `func_001FF648(cAIUnknown72C*, const tRGB&, float, float, float, int)` | Matching | 100.00% | 80 |
| `func_001FF698()` | Matching | 100.00% | 8 |
| `cAIUnknown72C::func_001FF6A0` | Matching | 100.00% | 40 |
| `cUnknown337FE8::func_001FF6C8(tRGB, float)` | Matching | 100.00% | 16 |
| `cUnknown337FE8::func_001FF6D8(float, float, float, float)` | Matching | 100.00% | 24 |

### `_Unknown/tu_001FF6F0` (placeholder)

23 matching, 1 partial, 1 not started (25 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cVideoStream::AllocStreamShape(int, int, int)` | Matching | 100.00% | 424 |
| `cVideoStreamMan::CreateVideoStream(int, int)` | Matching | 100.00% | 192 |
| `cVideoStream::DecompressStreamChunk(unsigned char *)` | Matching | 100.00% | 96 |
| `cVideoStreamMan::GetGsMemoryHandle(int)` | Matching | 100.00% | 40 |
| `cVideoStream::Init` | Matching | 100.00% | 152 |
| `cVideoStream::OpenFile(char const *, int, int)` | Matching | 100.00% | 128 |
| `cVideoStreamMan::OpenFile(char const *, int, int, int, int)` | Matching | 100.00% | 360 |
| `cVideoStream::Stop` | Matching | 100.00% | 40 |
| `cVideoStream::UploadShape` | Matching | 100.00% | 88 |
| `cVideoStream::~cVideoStream(void)` | Matching | 100.00% | 112 |
| `cVideoStreamMan::~cVideoStreamMan(void)` | Matching | 100.00% | 144 |
| `cVideoStream::cVideoStream(int, int)` | Matching | 100.00% | 304 |
| `cVideoStreamMan::cVideoStreamMan(int)` | Matching | 100.00% | 96 |
| `cVideoStreamMan type_info function` | Matching | 100.00% | 80 |
| `cVideoStreamMan::func_0017DF00` | Matching | 100.00% | 120 |
| `cVideoStream::func_001FF988` | Matching | 100.00% | 8 |
| `cVideoStream::func_001FFA38` | Matching | 100.00% | 80 |
| `cVideoStreamMan::func_00200098(int)` | Matching | 100.00% | 88 |
| `cVideoStreamMan::func_002000F0(int)` | Matching | 100.00% | 88 |
| `cVideoStreamMan::func_00200148` | Matching | 100.00% | 88 |
| `cVideoStreamMan::func_002001C8(int)` | Matching | 100.00% | 48 |
| `cVideoStreamMan::func_002002E8(int)` | Matching | 100.00% | 24 |
| `cVideoStreamMan::update` | Matching | 100.00% | 120 |
| `cVideoStream::Update` | Partial | 94.79% | 248 |

### `_Unknown/tu_00200390` (placeholder)

3 matching, 0 partial, 0 not started (3 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `func_00200390(cObjUnknown346488*)` | Matching | 100.00% | 752 |
| `func_00200680(cObjUnknown346488*, tInstanceRecord*, const t4Matrix*, tLightMats*)` | Matching | 100.00% | 104 |
| `func_002006E8(cObjUnknown346488*, cLensFXObjNode*)` | Matching | 100.00% | 528 |

### `_Unknown/tu_002008F8` (placeholder)

2 matching, 0 partial, 1 not started (3 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `global constructors keyed to func_002008F8(cObjUnknown346488 *)` | Matching | 100.00% | 128 |
| `func_002008F8(cObjUnknown346488*)` | Matching | 100.00% | 1824 |

### `_Unknown/tu_002010C8` (placeholder)

11 matching, 1 partial, 0 not started (12 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cBdrLoad::func_002010C8(cBoarder *, int)` | Matching | 100.00% | 80 |
| `cBdrLoad::func_00201118(char const *, tCharModel *, cMdfArchive *)` | Matching | 100.00% | 32 |
| `cBdrLoad::func_00201788(int)` | Matching | 100.00% | 8 |
| `cBdrLoad::func_00201790(cBoarder *, int, tUnknown201A98)` | Matching | 100.00% | 680 |
| `tUnknown201A98::func_00201A38` | Matching | 100.00% | 32 |
| `tUnknown201A98::func_00201A58` | Matching | 100.00% | 32 |
| `tUnknown201A98::func_00201A78` | Matching | 100.00% | 32 |
| `tUnknown201A98::func_00201A98` | Matching | 100.00% | 32 |
| `tUnknown201A98::func_00201AB8` | Matching | 100.00% | 32 |
| `tUnknown201A98::func_00201AD8` | Matching | 100.00% | 56 |
| `tUnknown201A98::func_00201B10` | Matching | 100.00% | 64 |
| `cBdrLoad::func_00201138(tBdrLoadSlot *)` | Partial | 100.00% | 1616 |

### `_Unknown/tu_00201B50` (placeholder)

9 matching, 0 partial, 3 not started (12 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cAsyncBdrLoad::~cAsyncBdrLoad(void)` | Matching | 100.00% | 128 |
| `cBdrLoad::~cBdrLoad(void)` | Matching | 100.00% | 40 |
| `global constructors keyed to cAsyncBdrLoad::cAsyncBdrLoad(void)` | Matching | 100.00% | 128 |
| `cAsyncBdrLoad::cAsyncBdrLoad(void)` | Matching | 100.00% | 64 |
| `cAsyncBdrLoad::func_00201C10(cAsyncBigFile *, cAsyncBigFile *, cAsyncBigFile *)` | Matching | 100.00% | 16 |
| `cAsyncBdrLoad::func_00201C20(int)` | Matching | 100.00% | 272 |
| `cAsyncBdrLoad::func_00201D30(int)` | Matching | 100.00% | 312 |
| `cAsyncBdrLoad::func_00201E68(cBoarder *, int, tUnknown201A98)` | Matching | 100.00% | 912 |
| `cAsyncBdrLoad::func_002021F8(int)` | Matching | 100.00% | 432 |

### `_Unknown/tu_00202520` (placeholder)

8 matching, 0 partial, 0 not started (8 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `func_00202520(t3Vector const &, t3Vector const &)` | Matching | 100.00% | 568 |
| `func_00202758(t3Vector const &, t3Vector const &, t3Vector &, float)` | Matching | 100.00% | 152 |
| `func_002027F0(t3Vector **, t3Vector **, float *, int)` | Matching | 100.00% | 120 |
| `cAIUnknown7C0::func_00202868` | Matching | 100.00% | 200 |
| `cAIUnknown7C0::func_00202930(tSequenceAnim *, float, float, int, float, int)` | Matching | 100.00% | 96 |
| `cAIUnknown7C0::func_00202990` | Matching | 100.00% | 72 |
| `cAIUnknown7C0::func_002029D8` | Matching | 100.00% | 296 |
| `cAIUnknown7C0::func_00202B00` | Matching | 100.00% | 3904 |

### `_Unknown/tu_00203A40` (placeholder)

22 matching, 0 partial, 1 not started (23 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cSkelSequence::cSkelSequence(void)` | Matching | 100.00% | 56 |
| `cSkelSequence type_info function` | Matching | 100.00% | 80 |
| `cSkelSequenceState type_info function` | Matching | 100.00% | 80 |
| `tSkelSequenceList::func_00203AE0(cSkelSequence *)` | Matching | 100.00% | 32 |
| `tSkelSequenceList::func_00203B00(cSkelSequence *)` | Matching | 100.00% | 72 |
| `tSkelSequenceList::func_00203B48` | Matching | 100.00% | 24 |
| `tSkelSequenceList::func_00203B60(int)` | Matching | 100.00% | 56 |
| `tSkelSequenceList::func_00203B98` | Matching | 100.00% | 64 |
| `tSkelSequenceList::func_00203BD8(cSkelSequence *)` | Matching | 100.00% | 72 |
| `tSkelSequenceList::func_00203C20` | Matching | 100.00% | 112 |
| `cSkelSequence::func_00203C90(cSkelSequence *)` | Matching | 100.00% | 8 |
| `cSkelSequence::func_00203C98(cSkelSequence *)` | Matching | 100.00% | 8 |
| `cSkelSequence::func_00203CA0` | Matching | 100.00% | 8 |
| `cSkelSequence::func_00203CA8` | Matching | 100.00% | 8 |
| `cSkelSequence::func_00203CB0` | Matching | 100.00% | 40 |
| `cSkelSequence::func_00203CD8(cSkelSequence *)` | Matching | 100.00% | 32 |
| `func_00203E48` | Matching | 100.00% | 64 |
| `cSkelSequence::readFromReplayFrame(cBxReplayFrame *)` | Matching | 100.00% | 24 |
| `cSkelSequence::unknownSlot0` | Matching | 100.00% | 8 |
| `cSkelSequence::unknownSlot1` | Matching | 100.00% | 64 |
| `cSkelSequence::unknownSlot2` | Matching | 100.00% | 96 |
| `cSkelSequence::writeToReplayFrame(cBxReplayFrame *)` | Matching | 100.00% | 40 |

### `_Unknown/tu_00203E88` (placeholder)

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cAIUnknown79CTimer::cAIUnknown79CTimer(void)` | Matching | 100.00% | 16 |

### `_Unknown/tu_00203E98` (placeholder)

27 matching, 2 partial, 0 not started (29 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cAIUnknown4838::~cAIUnknown4838(void)` | Matching | 100.00% | 80 |
| `cUnknown205018::~cUnknown205018(void)` | Matching | 100.00% | 80 |
| `cAIUnknown79CTimer::~cAIUnknown79CTimer(void)` | Matching | 100.00% | 88 |
| `cAIUnknown4838::cAIUnknown4838(void)` | Matching | 100.00% | 40 |
| `cAIUnknown79CTimer::func_00203E98(int)` | Matching | 100.00% | 112 |
| `cAIUnknown79CTimer::func_00203F60(int)` | Matching | 100.00% | 64 |
| `cAIUnknown79CTimer::func_00203FA0` | Matching | 100.00% | 48 |
| `cAIUnknown4838::func_00204048` | Matching | 100.00% | 32 |
| `cAIUnknown4838::func_00204068` | Matching | 100.00% | 568 |
| `cAIUnknown4838::func_002042A0(char const *)` | Matching | 100.00% | 72 |
| `cAIUnknown4838::func_002043B0(char const *)` | Matching | 100.00% | 72 |
| `cAIUnknown4838::func_002043F8(void *)` | Matching | 100.00% | 200 |
| `cAIUnknown4838::func_002044C0(char const *)` | Matching | 100.00% | 200 |
| `cAIUnknown4838::func_00204588(int)` | Matching | 100.00% | 16 |
| `cAIUnknown4838::func_00204598(char const *)` | Matching | 100.00% | 160 |
| `func_00204810(tUnknown204638*, float)` | Matching | 100.00% | 416 |
| `func_002049B0(tUnknown204638*, float, int)` | Matching | 100.00% | 464 |
| `func_00204B80(tUnknown204638*, float)` | Matching | 100.00% | 312 |
| `func_00204CB8(tUnknown204638*, float)` | Matching | 100.00% | 328 |
| `func_00204E00(tUnknown204638*, float)` | Matching | 100.00% | 296 |
| `tMdfMaterial::func_00204F28(int, int, float)` | Matching | 100.00% | 240 |
| `cUnknown205018::func_00205068` | Matching | 100.00% | 24 |
| `cUnknown205018::func_00205080(tMdfModelHeader const *, void const *)` | Matching | 100.00% | 1096 |
| `cUnknown205018::func_002054C8(int, int *)` | Matching | 100.00% | 40 |
| `cUnknown205018::func_002054F0(float)` | Matching | 100.00% | 208 |
| `cUnknown205018::func_002055C0(cAIUnknown4838 *)` | Matching | 100.00% | 176 |
| `cUnknown205018::func_00205670(cAIUnknown4838 *)` | Matching | 100.00% | 304 |
| `cAIUnknown4838::func_002042E8(void *)` | Partial | 97.60% | 200 |
| `func_00204638(tUnknown204638*, float)` | Partial | 90.34% | 472 |

### `_Unknown/tu_002057A0` (placeholder)

32 matching, 3 partial, 4 not started (39 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `tCharModel::~tCharModel(void)` | Matching | 100.00% | 32 |
| `cAIUnknown79C::~cAIUnknown79C(void)` | Matching | 100.00% | 104 |
| `global constructors keyed to D_00341FC0` | Matching | 100.00% | 168 |
| `cAIUnknown79C::cAIUnknown79C(void)` | Matching | 100.00% | 192 |
| `cUnknown205018::func_002057A0(int, t4Matrix *)` | Matching | 100.00% | 600 |
| `cUnknown205018::func_002059F8(int, t4Matrix *)` | Matching | 100.00% | 128 |
| `cUnknown205018::func_00205A78(t4Matrix *, t4Vector const *, t4Vector const *)` | Matching | 100.00% | 1056 |
| `cUnknown205018::func_00205E98(int, int, int, t4Vector const *, t4Matrix *)` | Matching | 100.00% | 2432 |
| `cUnknown205018::func_00206818(cUnknown205018 **)` | Matching | 100.00% | 648 |
| `tCharModel::func_00206AC0(tMdfModelHeader const *, void const *)` | Matching | 100.00% | 160 |
| `func_00206B60(tMdfBlendedMatrixComponent const *, tMdfBlendedMatrixComponent const *)` | Matching | 100.00% | 40 |
| `func_00206B88(tMdfBlendedMatrix const *, tMdfBlendedMatrix const *)` | Matching | 100.00% | 136 |
| `tCharModel::func_00206C10` | Matching | 100.00% | 344 |
| `tCharModel::func_00206D68(int)` | Matching | 100.00% | 200 |
| `tCharModel::func_00206E30(float)` | Matching | 100.00% | 112 |
| `tCharModel::func_00206EA0(cAIUnknown4838 *)` | Matching | 100.00% | 112 |
| `tCharModel::func_00206F10(cAIUnknown4838 *)` | Matching | 100.00% | 112 |
| `cAIUnknown79C::func_002070A8` | Matching | 100.00% | 64 |
| `func_002070E8(cAIUnknown79C*)` | Matching | 100.00% | 176 |
| `cAIUnknown79C::func_00207B58(int)` | Matching | 100.00% | 216 |
| `cAIUnknown79C::func_00207E50(int)` | Matching | 100.00% | 200 |
| `cAIUnknown79C::func_00207F18(cPlayerShadow *, tARGB const &, tARGB const &)` | Matching | 100.00% | 248 |
| `cAIUnknown79C::func_00208220(float)` | Matching | 100.00% | 152 |
| `cAIUnknown79C::func_002082B8(cAIUnknown4838 *)` | Matching | 100.00% | 112 |
| `cAIUnknown79C::func_00208328(cAIUnknown4838 *)` | Matching | 100.00% | 112 |
| `cAIUnknown79C::func_00208398(int, int, t4Matrix *)` | Matching | 100.00% | 64 |
| `cAIUnknown79C::func_002083D8(t4Matrix *)` | Matching | 100.00% | 16 |
| `cAIUnknown79C::func_002083E8(t4Matrix *)` | Matching | 100.00% | 16 |
| `cAIUnknown79C::func_002083F8(t4Matrix *, t4Vector const *, t4Vector const *)` | Matching | 100.00% | 8 |
| `cAIUnknown79C::func_00208400` | Matching | 100.00% | 104 |
| `cMdfArchive::func_00208488(char const *, tCharModel *)` | Matching | 100.00% | 184 |
| `cMdfArchive::linkArchive(tMdfArchive const *)` | Matching | 100.00% | 32 |
| `cAIUnknown79C::func_00208010(int)` | Partial | 97.74% | 528 |
| `cAIUnknown79C::func_00207C30(int)` | Partial | 97.66% | 544 |
| `cAIUnknown79C::func_00207198(t4Matrix *, float)` | Partial | 90.69% | 2496 |

### `_Unknown/tu_002086D8` (placeholder)

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cAsyncSys::DoCancel(bool)` | Matching | 100.00% | 632 |

### `_Unknown/tu_0020C538` (placeholder)

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `func_0020C538(char*, ...)` | Matching | 100.00% | 40 |

### `_Unknown/tu_0020D928` (placeholder)

2 matching, 0 partial, 0 not started (2 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `func_0020D928(int, int)` | Matching | 100.00% | 200 |
| `func_0020D9F0(int)` | Matching | 100.00% | 96 |

### `_Unknown/tu_00227B00` (placeholder)

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `findSpeechBank(int)` | Matching | 100.00% | 56 |

### `_Unknown/tu_00228F88` (placeholder)

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `func_00228F88(char*, ...)` | Matching | 100.00% | 40 |

### `_Unknown/tu_0022A3C8` (placeholder)

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `func_0022A3C8()` | Matching | 100.00% | 168 |

### `_Unknown/tu_0022E4E0` (placeholder)

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `func_0022E4E0(int const &, int const &, int const &)` | Matching | 100.00% | 112 |

### `_Unknown/tu_0022E550` (placeholder)

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `func_0022E550()` | Matching | 100.00% | 88 |

### `_Unknown/tu_0022E5A8` (placeholder)

2 matching, 0 partial, 0 not started (2 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `global constructors keyed to cBXAudio::func_0022E5A8(int)` | Matching | 100.00% | 128 |
| `cBXAudio::func_0022E5A8(int)` | Matching | 100.00% | 128 |

### `_Unknown/tu_0022E6A8` (placeholder)

93 matching, 0 partial, 0 not started (93 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `func_0022E6A8(int const &, int const &, int const &, int const &, int const &, int, int, int const &)` | Matching | 100.00% | 208 |
| `func_0022E778(int)` | Matching | 100.00% | 72 |
| `func_0022E7C0(int const &, int const &, int const &)` | Matching | 100.00% | 120 |
| `func_0022E838(int const &, int const &, int const &, int const &)` | Matching | 100.00% | 136 |
| `func_0022E8C0()` | Matching | 100.00% | 56 |
| `func_0022E8F8(int const &, int const &, int const &, int const &)` | Matching | 100.00% | 136 |
| `func_0022E980()` | Matching | 100.00% | 56 |
| `func_0022E9B8(int const &, int const &, int const &)` | Matching | 100.00% | 120 |
| `func_0022EA30(int const &, int const &, int const &)` | Matching | 100.00% | 120 |
| `func_0022EAA8()` | Matching | 100.00% | 56 |
| `func_0022EAE0(const int&)` | Matching | 100.00% | 80 |
| `func_0022EB30()` | Matching | 100.00% | 56 |
| `func_0022EB68(const int&)` | Matching | 100.00% | 80 |
| `func_0022EBB8(const int&)` | Matching | 100.00% | 80 |
| `func_0022EC08()` | Matching | 100.00% | 56 |
| `func_0022EC40(const int&)` | Matching | 100.00% | 80 |
| `func_0022EC90(const int&)` | Matching | 100.00% | 80 |
| `func_0022ECE0(const int&)` | Matching | 100.00% | 80 |
| `func_0022ED30(int const &, int const &)` | Matching | 100.00% | 96 |
| `func_0022ED90()` | Matching | 100.00% | 56 |
| `func_0022EDC8()` | Matching | 100.00% | 56 |
| `func_0022EE00()` | Matching | 100.00% | 56 |
| `func_0022EE38(const int&)` | Matching | 100.00% | 80 |
| `func_0022EE88(const int&)` | Matching | 100.00% | 80 |
| `func_0022EED8(const int&)` | Matching | 100.00% | 80 |
| `func_0022EF28(int const &, int const &, int const &)` | Matching | 100.00% | 120 |
| `func_0022EFA0(int const &, int const &, int const &)` | Matching | 100.00% | 120 |
| `func_0022F018(const int&)` | Matching | 100.00% | 80 |
| `func_0022F068()` | Matching | 100.00% | 56 |
| `func_0022F0A0()` | Matching | 100.00% | 56 |
| `func_0022F0D8(const int&)` | Matching | 100.00% | 80 |
| `func_0022F128()` | Matching | 100.00% | 56 |
| `func_0022F160(const int&)` | Matching | 100.00% | 80 |
| `func_0022F1B0(const int&)` | Matching | 100.00% | 80 |
| `func_0022F200()` | Matching | 100.00% | 56 |
| `func_0022F238()` | Matching | 100.00% | 56 |
| `func_0022F270(const int&)` | Matching | 100.00% | 80 |
| `func_0022F2C0()` | Matching | 100.00% | 56 |
| `func_0022F2F8()` | Matching | 100.00% | 56 |
| `func_0022F330(int const &, int const &)` | Matching | 100.00% | 96 |
| `func_0022F390(int const &, int const &)` | Matching | 100.00% | 96 |
| `func_0022F3F0(int const &, int const &)` | Matching | 100.00% | 96 |
| `func_0022F450(int const &, int const &)` | Matching | 100.00% | 96 |
| `func_0022F4B0(int const &, int const &)` | Matching | 100.00% | 96 |
| `func_0022F510(int const &, int const &)` | Matching | 100.00% | 96 |
| `func_0022F570(int const &, int const &)` | Matching | 100.00% | 96 |
| `func_0022F5D0(const int&)` | Matching | 100.00% | 80 |
| `func_0022F620(int const &, int const &)` | Matching | 100.00% | 96 |
| `func_0022F680(int const &, int const &)` | Matching | 100.00% | 96 |
| `func_0022F6E0(const int&)` | Matching | 100.00% | 80 |
| `func_0022F730(const int&)` | Matching | 100.00% | 80 |
| `func_0022F780(const int&)` | Matching | 100.00% | 80 |
| `func_0022F7D0(const int&)` | Matching | 100.00% | 80 |
| `func_0022F820(const int&)` | Matching | 100.00% | 80 |
| `func_0022F870(int const &, int const &)` | Matching | 100.00% | 96 |
| `func_0022F8D0(int const &, int const &)` | Matching | 100.00% | 96 |
| `func_0022F930(int const &, int const &)` | Matching | 100.00% | 96 |
| `func_0022F990(const int&)` | Matching | 100.00% | 80 |
| `func_0022F9E0(const int&)` | Matching | 100.00% | 80 |
| `func_0022FA30(int const &, int const &)` | Matching | 100.00% | 96 |
| `func_0022FA90(const int&)` | Matching | 100.00% | 80 |
| `func_0022FAE0(const int&)` | Matching | 100.00% | 88 |
| `func_0022FB38(int const &, int const &)` | Matching | 100.00% | 88 |
| `func_0022FB90(int const &, int const &)` | Matching | 100.00% | 88 |
| `func_0022FBE8(int const &, int const &, int const &)` | Matching | 100.00% | 104 |
| `func_0022FC50(const int&)` | Matching | 100.00% | 88 |
| `func_0022FCA8(int const &, int const &)` | Matching | 100.00% | 88 |
| `func_0022FD00(int)` | Matching | 100.00% | 72 |
| `func_0022FD48(int const &, int const &)` | Matching | 100.00% | 96 |
| `func_0022FDA8(int, const int&)` | Matching | 100.00% | 96 |
| `func_0022FE08(int, const int&)` | Matching | 100.00% | 96 |
| `func_0022FE68(int, const int&)` | Matching | 100.00% | 96 |
| `func_0022FEC8(int, const int&)` | Matching | 100.00% | 96 |
| `func_0022FF28(int const &, int const &, int const &, int const &)` | Matching | 100.00% | 136 |
| `func_0022FFB0(int const &, int const &, int const &, int const &, int const &)` | Matching | 100.00% | 160 |
| `func_00230050(int const &, int const &, int const &)` | Matching | 100.00% | 120 |
| `func_002300C8(int const &, int const &, int const &, int const &, int const &)` | Matching | 100.00% | 160 |
| `func_00230168(int const &, int const &)` | Matching | 100.00% | 96 |
| `func_002301C8(int const &, int const &, int const &)` | Matching | 100.00% | 120 |
| `func_00230240(int const &, int const &, int const &, int const &)` | Matching | 100.00% | 136 |
| `func_002302C8(int const &, int const &)` | Matching | 100.00% | 96 |
| `func_00230328(int const &, int const &)` | Matching | 100.00% | 96 |
| `func_00230388(int const &, int const &, int const &)` | Matching | 100.00% | 120 |
| `func_00230400(int const &, int const &)` | Matching | 100.00% | 96 |
| `func_00230460(const int&)` | Matching | 100.00% | 80 |
| `func_002304B0(const int&)` | Matching | 100.00% | 80 |
| `func_00230500(int const &, int const &, int const &, int const &, int const &, int const &)` | Matching | 100.00% | 176 |
| `func_002305B0(int const &, int const &)` | Matching | 100.00% | 96 |
| `func_00230610(const int&)` | Matching | 100.00% | 80 |
| `func_00230660(int, const int&)` | Matching | 100.00% | 96 |
| `func_002306C0(int const &, int const &)` | Matching | 100.00% | 96 |
| `func_00230720(int)` | Matching | 100.00% | 104 |
| `func_00230788(int)` | Matching | 100.00% | 104 |

### `_Unknown/tu_002307F0` (placeholder)

61 matching, 3 partial, 0 not started (64 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `func_002307F0(int)` | Matching | 100.00% | 144 |
| `func_00230880(int)` | Matching | 100.00% | 144 |
| `func_00230910()` | Matching | 100.00% | 136 |
| `func_00230998(int)` | Matching | 100.00% | 16 |
| `func_002309A8(cBXAudio*)` | Matching | 100.00% | 88 |
| `cBXAudio::func_00230A00(char const *)` | Matching | 100.00% | 888 |
| `func_00230D78(cBXAudio*)` | Matching | 100.00% | 88 |
| `func_00230DD0(cBXAudio*, int)` | Matching | 100.00% | 272 |
| `func_00230EE0(cBXAudio*, int)` | Matching | 100.00% | 280 |
| `func_00230FF8(cBXAudio*)` | Matching | 100.00% | 208 |
| `func_002310C8(cBXAudio*, cBoarder*, int)` | Matching | 100.00% | 488 |
| `func_002312B0(cBXAudio*)` | Matching | 100.00% | 104 |
| `cBXAudio::func_00231318` | Matching | 100.00% | 128 |
| `cBXAudio::func_002314E0(int)` | Matching | 100.00% | 104 |
| `func_00231548(cBXAudio*)` | Matching | 100.00% | 152 |
| `func_002315E0(cBXAudio*, int)` | Matching | 100.00% | 544 |
| `func_00231800(cBXAudio*)` | Matching | 100.00% | 760 |
| `func_00231AF8(cBXAudio*)` | Matching | 100.00% | 344 |
| `cBXAudio::func_00231C50` | Matching | 100.00% | 936 |
| `cBXAudio::func_00232240(int)` | Matching | 100.00% | 240 |
| `cBXAudio::func_00232330` | Matching | 100.00% | 360 |
| `func_00233138(int*, int, int, int)` | Matching | 100.00% | 232 |
| `func_00233220(cBXAudio*, cBoarder*, int, int)` | Matching | 100.00% | 448 |
| `func_002333E0(cBXAudio*, cBoarder*)` | Matching | 100.00% | 104 |
| `func_00233448(cBXAudio*, cBoarder*)` | Matching | 100.00% | 104 |
| `func_002334B0(cBXAudio*)` | Matching | 100.00% | 520 |
| `cBXAudio::func_002336B8(cBoarder *, cBoarder *)` | Matching | 100.00% | 136 |
| `cBXAudio::func_00233740(cBoarder *)` | Matching | 100.00% | 136 |
| `cBXAudio::func_002337C8(cBoarder *)` | Matching | 100.00% | 144 |
| `func_00233858(cBXAudio *, cBoarder *, cBoarder *)` | Matching | 100.00% | 248 |
| `cBXAudio::func_00233950(cBoarder *, int)` | Matching | 100.00% | 200 |
| `cBXAudio::func_00233A18(cBoarder *)` | Matching | 100.00% | 152 |
| `func_00233AB0(int*, int, int)` | Matching | 100.00% | 192 |
| `func_00233B70(cBoarder*)` | Matching | 100.00% | 48 |
| `cBXAudio::func_00233BA0(cBoarder *, int, int)` | Matching | 100.00% | 280 |
| `func_00233CB8(cBXAudio*, cBoarder*)` | Matching | 100.00% | 128 |
| `cBXAudio::func_00233D38(cBoarder *)` | Matching | 100.00% | 216 |
| `cBXAudio::func_00233E10(cBoarder *)` | Matching | 100.00% | 104 |
| `cBXAudio::func_00233E78(cBoarder *)` | Matching | 100.00% | 104 |
| `cBXAudio::func_00233EE0(cBoarder *)` | Matching | 100.00% | 272 |
| `func_00233FF0(cBXAudio*, cBoarder*)` | Matching | 100.00% | 104 |
| `cBXAudio::func_00234058` | Matching | 100.00% | 96 |
| `func_002340B8(cBXAudio*, cBoarder*)` | Matching | 100.00% | 592 |
| `func_00234308(cBXAudio*, cBoarder*)` | Matching | 100.00% | 592 |
| `cBXAudio::func_00234558(cBoarder *, int)` | Matching | 100.00% | 184 |
| `cBXAudio::func_00234610(cBoarder *, int)` | Matching | 100.00% | 136 |
| `func_00234698(cBoarder*)` | Matching | 100.00% | 152 |
| `func_00234730(cBoarder*)` | Matching | 100.00% | 152 |
| `cBXAudio::func_002347C8(cBoarder *, cBoarder *)` | Matching | 100.00% | 1008 |
| `func_00234BB8(cBXAudio*, int)` | Matching | 100.00% | 128 |
| `func_00234C38(cBXAudio *, cBoarder *, cBoarder *)` | Matching | 100.00% | 200 |
| `func_00234D00(cBXAudio *, cBoarder *, cBoarder *, int, int)` | Matching | 100.00% | 616 |
| `func_00234F68(cBXAudio *, cBoarder *, cBoarder *)` | Matching | 100.00% | 296 |
| `cBXAudio::func_00235090(cBoarder *)` | Matching | 100.00% | 224 |
| `cBXAudio::func_00235170(cBoarder *, int)` | Matching | 100.00% | 296 |
| `func_00235298(cBXAudio*, cBoarder*, float)` | Matching | 100.00% | 256 |
| `func_00235398(cBXAudio*, cBoarder*, int)` | Matching | 100.00% | 208 |
| `func_00235468(cBXAudio*, cBoarder*)` | Matching | 100.00% | 192 |
| `func_00235528()` | Matching | 100.00% | 8 |
| `func_00235530(int)` | Matching | 100.00% | 152 |
| `cBXAudio::func_002355C8` | Matching | 100.00% | 216 |
| `cBXAudio::func_00232498(cBoarder *, tTrickNameDef const *, int)` | Partial | 98.42% | 3232 |
| `cBXAudio::func_00231FF8` | Partial | 97.25% | 584 |
| `cBXAudio::func_00231398(int)` | Partial | 92.48% | 328 |

### `_Unknown/tu_002356A0` (placeholder)

7 matching, 0 partial, 0 not started (7 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cBXAudio::func_002356A0` | Matching | 100.00% | 80 |
| `cBXAudio::func_002356F0(int)` | Matching | 100.00% | 32 |
| `cBXAudio::func_00235710` | Matching | 100.00% | 104 |
| `cBXAudio::func_00235778(int)` | Matching | 100.00% | 8 |
| `cBXAudio::func_00235780(cBoarder *, int)` | Matching | 100.00% | 1008 |
| `cBXAudio::func_00235B70` | Matching | 100.00% | 56 |
| `func_00235BA8(cBXAudio*, cBoarder*, int, int)` | Matching | 100.00% | 432 |

### `_Unknown/tu_00235D58` (placeholder)

5 matching, 0 partial, 0 not started (5 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `global constructors keyed to func_00235D58(cBXAudio *, int)` | Matching | 100.00% | 168 |
| `func_00235D58(cBXAudio*, int)` | Matching | 100.00% | 112 |
| `func_00235E70(cCircBuffer*, int)` | Matching | 100.00% | 88 |
| `func_00235EC8(void*)` | Matching | 100.00% | 64 |
| `func_00235F08(void*)` | Matching | 100.00% | 64 |

### `_Unknown/tu_00235F48` (placeholder)

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `func_00235F48` | Matching | 100.00% | 128 |

### `_Unknown/tu_00238AF0` (placeholder)

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `SphereTreeBufCache::initCache(int, int, int, int)` | Matching | 100.00% | 736 |

### `_Unknown/tu_00238DD0` (placeholder)

3 matching, 0 partial, 0 not started (3 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `SphereTreeBufCache::AllocBuf(tSphTreeInfo *)` | Matching | 100.00% | 568 |
| `func_00239188(void*)` | Matching | 100.00% | 64 |
| `SphereTreeBufCache::purgeCache` | Matching | 100.00% | 384 |

### `_Unknown/tu_002401A0` (placeholder)

6 matching, 0 partial, 0 not started (6 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cRandom::func_002401B0(cBxReplayFrame *)` | Matching | 100.00% | 24 |
| `cRandom::func_002401C8(cBxReplayFrame *)` | Matching | 100.00% | 24 |
| `func_00240370()` | Matching | 100.00% | 56 |
| `cRandom::init` | Matching | 100.00% | 16 |
| `cRandom::random` | Matching | 100.00% | 224 |
| `cRandom::seed(unsigned int)` | Matching | 100.00% | 176 |

### `_Unknown/tu_00250328` (placeholder)

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/tu_00250368` (placeholder)

4 matching, 0 partial, 0 not started (4 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `func_00250368(void*, int)` | Matching | 100.00% | 32 |
| `func_00250388(void*)` | Matching | 100.00% | 64 |
| `func_002503C8(void*)` | Matching | 100.00% | 64 |
| `func_00250408(t4vect*, float, float, float, float)` | Matching | 100.00% | 24 |

### `_Unknown/tu_00250428` (placeholder)

12 matching, 0 partial, 0 not started (12 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `global constructors keyed to t3Matrix::Identity` | Matching | 100.00% | 136 |
| `tPose::tPose(t4Matrix const &)` | Matching | 100.00% | 568 |
| `EA::Math::fASin(float)` | Matching | 100.00% | 296 |
| `EA::Math::fATan(float)` | Matching | 100.00% | 320 |
| `tPose::func_00250428(void) const` | Matching | 100.00% | 200 |
| `func_00250A48(tquat const &, tquat const &, float)` | Matching | 100.00% | 456 |
| `func_00250C10(float, float *, float *)` | Matching | 100.00% | 336 |
| `func_00250D60(float)` | Matching | 100.00% | 312 |
| `func_00250E98(float)` | Matching | 100.00% | 312 |
| `func_002512C0(tquat const &, tquat const &)` | Matching | 100.00% | 208 |
| `tquat::prerotateto(t4Vector const &, t4Vector const &)` | Matching | 100.00% | 400 |
| `tquat::rotateto(t4Vector const &, t4Vector const &)` | Matching | 100.00% | 400 |

### `_Unknown/tu_00251390` (placeholder)

12 matching, 0 partial, 0 not started (12 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `global constructors keyed to tAIUnknownRef80::func_00251390(float, t4vect *, t4vect *) const` | Matching | 100.00% | 128 |
| `tAIUnknownRef80::func_00251390(float, t4vect *, t4vect *) const` | Matching | 100.00% | 304 |
| `cUnknown2514C0::func_002514C0(int)` | Matching | 100.00% | 72 |
| `cUnknown2514C0::func_00251508(float)` | Matching | 100.00% | 96 |
| `cUnknown2514C0::func_00251568(float)` | Matching | 100.00% | 96 |
| `cUnknown2514C0::func_002515C8(t4vect *, t4vect *, float)` | Matching | 100.00% | 224 |
| `cUnknown2514C0::func_002516A8` | Matching | 100.00% | 160 |
| `cUnknown2514C0::func_00251748(tUnknown1FA108 const *)` | Matching | 100.00% | 544 |
| `cUnknown2514C0::func_00251968` | Matching | 100.00% | 72 |
| `cUnknown2514C0::func_002519B0(cBxReplayFrame *)` | Matching | 100.00% | 120 |
| `cUnknown2514C0::func_00251A28(cBxReplayFrame *)` | Matching | 100.00% | 112 |
| `tAIUnknownRef80::func_00251A98(void) const` | Matching | 100.00% | 136 |

### `_Unknown/tu_00256188` (placeholder)

9 matching, 0 partial, 2 not started (11 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cUnknown346480::~cUnknown346480(void)` | Matching | 100.00% | 32 |
| `cAIUnknown24::func_00256188` | Matching | 100.00% | 5160 |
| `cAIUnknown24::func_002575B0` | Matching | 100.00% | 8 |
| `cUnknown346480::func_002575B8` | Matching | 100.00% | 120 |
| `cUnknown346480::func_00257630` | Matching | 100.00% | 120 |
| `cUnknown346480::func_002576A8(t4Matrix const *)` | Matching (hand-written asm) | 100.00% | 96 |
| `cUnknown346480::func_00257708(t4Vector *)` | Matching | 100.00% | 120 |
| `cUnknown346480::func_00257780` | Matching | 100.00% | 16 |
| `func_002577D0(void*)` | Matching (inline copy) | 100.00% | 64 |

### `_Unknown/tu_00257DC0` (placeholder)

13 matching, 1 partial, 0 not started (14 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cAIUnknown28::func_00257DC0` | Matching | 100.00% | 4712 |
| `cAIUnknown28::func_00259028` | Matching | 100.00% | 8 |
| `func_00259030(cObjUnknown346488*, const t4Vector&, float*, int*, t4Vector*)` | Matching | 100.00% | 768 |
| `func_00259330(cObjUnknown346488 *, t4Vector const &, t4Vector const &, tIntersectInfo *)` | Matching | 100.00% | 3320 |
| `func_0025A028(float*, tBoarderRenderVector*, t4Vector*, const t4Vector*, const tBoarderRenderVector*)` | Matching | 100.00% | 312 |
| `func_0025AF70(float*, const tBoarderRenderVector*)` | Matching | 100.00% | 136 |
| `func_0025AFF8(cObjUnknown346488*, cWorldIntersectType*, tIntersectInfo*, tIntHint*)` | Matching | 100.00% | 2176 |
| `func_0025B878(cObjUnknown346488*, cWorldIntersectType*, tIntersectInfo*)` | Matching | 100.00% | 1744 |
| `func_0025BF48(cObjUnknown346488*, cWorldIntersectType*, tIntersectInfo*, tInstanceRecord*)` | Matching | 100.00% | 1864 |
| `func_0025C690(cObjUnknown346488*, cWorldIntersectType*, tIntersectInfo*)` | Matching | 100.00% | 192 |
| `cObjUnknown346488::func_0025C750(tPatchRecord const *, tAIFwdDiff **)` | Matching | 100.00% | 8 |
| `func_0025C758(const t4Matrix&, const t4Vector&)` | Matching | 100.00% | 64 |
| `func_0025C798(const t4Vector&, float)` | Matching | 100.00% | 48 |
| `func_0025A160(cObjUnknown346488 *, t4vect const *, tBoarderRenderVector *, tBoarderRenderVector *, tBoarderRenderVector *)` | Partial | 99.09% | 3600 |

### `_Unknown/tu_0025D7F0` (placeholder)

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cWorldLine::cWorldLine(t4Vector const &, t4Vector const &, float, tIntPrecision)` | Matching | 100.00% | 344 |

### `_Unknown/tu_0025EC60` (placeholder)

6 matching, 0 partial, 0 not started (6 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cObjUnknown346488::~cObjUnknown346488(void)` | Matching | 100.00% | 128 |
| `cUnknown25EC60::cUnknown25EC60(void)` | Matching | 100.00% | 40 |
| `cObjUnknown346488::cObjUnknown346488(void)` | Matching | 100.00% | 136 |
| `cUnknown25EC60::func_0025EC88` | Matching | 100.00% | 48 |
| `cUnknown25EC60::func_0025ECB8(int)` | Matching | 100.00% | 16 |
| `cUnknown25EC60::func_0025ECC8(tPS2TGroup *)` | Matching | 100.00% | 32 |

### `_Unknown/tu_0025EDF0` (placeholder)

14 matching, 3 partial, 0 not started (17 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `func_0025F498(cObjUnknown346488*, int)` | Matching | 100.00% | 256 |
| `func_0025F598(cObjUnknown346488*, const char*)` | Matching | 100.00% | 1960 |
| `func_0025FD40(cObjUnknown346488*)` | Matching | 100.00% | 312 |
| `func_0025FEB8(cObjUnknown346488*, int)` | Matching | 100.00% | 24 |
| `func_0025FED0(cAIUnknownRefMan*, void*)` | Matching | 100.00% | 400 |
| `func_00260108(cAIUnknownRefMan*, void*)` | Matching | 100.00% | 368 |
| `func_00260278(cObjUnknown346488*, const cAIUnknownView*, int)` | Matching | 100.00% | 480 |
| `func_00260458(cObjUnknown346488*, const cAIUnknownView*, float)` | Matching | 100.00% | 672 |
| `func_002606F8(cAIUnknownRefMan*, const char*)` | Matching | 100.00% | 416 |
| `func_00260898(cAIUnknownRefMan*, const char*)` | Matching | 100.00% | 264 |
| `func_002609A0()` | Matching | 100.00% | 8 |
| `func_002609A8()` | Matching | 100.00% | 8 |
| `func_002609B0(cAIUnknownRefMan*, int)` | Matching | 100.00% | 32 |
| `func_002609D0(cAIUnknownRefMan*, const char*, int**)` | Matching | 100.00% | 328 |
| `func_0025EDF0(cObjUnknown346488*, int)` | Partial | 98.01% | 1704 |
| `func_0025FE78(cObjUnknown346488*, tInstanceRecord*, int)` | Partial | 97.19% | 64 |
| `func_00260060(cAIUnknownRefMan*, void*)` | Partial | 56.26% | 168 |

### `_Unknown/tu_00260B18` (placeholder)

11 matching, 1 partial, 2 not started (14 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cUnknown25EC60::~cUnknown25EC60(void)` | Matching | 100.00% | 32 |
| `tSphereTreeList::~tSphereTreeList(void)` | Matching | 100.00% | 32 |
| `cObjUnknown346488::func_00260B18(t4Vector const &, int *, int *)` | Matching | 100.00% | 144 |
| `cObjUnknown346488::func_00260BA8(int, int)` | Matching | 100.00% | 248 |
| `cObjUnknown346488::func_00260CA0(tInstanceRecord const *)` | Matching | 100.00% | 24 |
| `func_00260D00()` | Matching | 100.00% | 8 |
| `cObjUnknown346488::func_00260D08(tPS2TGroup const *, float, float)` | Matching | 100.00% | 208 |
| `func_00260DD8(cObjUnknown346488*, const char*)` | Matching | 100.00% | 144 |
| `func_00260E68(cObjUnknown346488*, int)` | Matching | 100.00% | 48 |
| `cObjUnknown346488::func_00260F90` | Matching | 100.00% | 8 |
| `cObjUnknown346488::func_00260F98(tPS2TGroup *)` | Matching | 100.00% | 8 |
| `func_00260CB8(cAIUnknownRefMan*, int, int, int)` | Partial | 83.06% | 72 |

### `_Unknown/tu_00260FE0` (placeholder)

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/tu_00261030` (placeholder)

2 matching, 0 partial, 3 not started (5 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `func_002610A0(void*)` | Matching | 100.00% | 64 |
| `func_002610E0(void*)` | Matching | 100.00% | 64 |

### `_Unknown/tu_00261120` (placeholder)

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cWorldSphere::cWorldSphere(t4Vector const &, float)` | Matching | 100.00% | 144 |

### `_Unknown/tu_00261B38` (placeholder)

41 matching, 0 partial, 0 not started (41 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `func_00261B38(void*, int, int, int)` | Matching | 100.00% | 864 |
| `tFE3DUnknown70::func_00261E98` | Matching | 100.00% | 72 |
| `func_00261EE0(tFE3DUnknown70*, int)` | Matching | 100.00% | 64 |
| `func_00261F20(tFE3DUnknown70*)` | Matching | 100.00% | 64 |
| `func_00261F60(tFE3DUnknown70*)` | Matching | 100.00% | 64 |
| `func_00261FA0(tFE3DUnknown70*)` | Matching | 100.00% | 64 |
| `func_00261FE0(tFE3DUnknown70*)` | Matching | 100.00% | 64 |
| `func_00262020(tFE3DUnknown70*)` | Matching | 100.00% | 64 |
| `func_00262060(tFE3DUnknown70*)` | Matching | 100.00% | 64 |
| `func_002620A0(tFE3DUnknown70*)` | Matching | 100.00% | 64 |
| `func_002620E0(tFE3DUnknown70*)` | Matching | 100.00% | 64 |
| `func_00262120(tFE3DUnknown70*)` | Matching | 100.00% | 64 |
| `func_00262160(tFE3DUnknown70*)` | Matching | 100.00% | 64 |
| `func_002621A0(tFE3DUnknown70*)` | Matching | 100.00% | 136 |
| `func_00262228(tFE3DUnknown70*)` | Matching | 100.00% | 56 |
| `func_00262260(tFE3DUnknown70*)` | Matching | 100.00% | 104 |
| `func_002622C8(void*)` | Matching | 100.00% | 56 |
| `func_00262300(tFE3DUnknown70*)` | Matching | 100.00% | 56 |
| `func_00262338(tFE3DUnknown70*)` | Matching | 100.00% | 80 |
| `func_00262388(tFE3DUnknown70*)` | Matching | 100.00% | 80 |
| `func_002623D8(tFE3DUnknown70*)` | Matching | 100.00% | 24 |
| `func_002623F0(tFE3DUnknown70*)` | Matching | 100.00% | 72 |
| `func_00262438(tFE3DUnknown70*)` | Matching | 100.00% | 64 |
| `func_00262478(tFE3DUnknown70*)` | Matching | 100.00% | 64 |
| `func_002624B8(tFE3DUnknown70*)` | Matching | 100.00% | 80 |
| `func_00262508(tFE3DUnknown70*)` | Matching | 100.00% | 64 |
| `func_00262548(tFE3DUnknown70*)` | Matching | 100.00% | 64 |
| `func_00262588(tFE3DUnknown70*)` | Matching | 100.00% | 64 |
| `func_002625C8(tFE3DUnknown70*)` | Matching | 100.00% | 64 |
| `func_00262608(tFE3DUnknown70*)` | Matching | 100.00% | 104 |
| `func_00262670(tFE3DUnknown70*)` | Matching | 100.00% | 64 |
| `func_002626B0(tFE3DUnknown70*)` | Matching | 100.00% | 64 |
| `func_002626F0(tFE3DUnknown70*)` | Matching | 100.00% | 64 |
| `func_00262730(tFE3DUnknown70*)` | Matching | 100.00% | 64 |
| `func_00262770(tFE3DUnknown70*)` | Matching | 100.00% | 64 |
| `func_002627B0(tFE3DUnknown70*)` | Matching | 100.00% | 64 |
| `func_002627F0(tFE3DUnknown70*)` | Matching | 100.00% | 80 |
| `func_00262840(tFE3DUnknown70*)` | Matching | 100.00% | 80 |
| `func_00262890(tFE3DUnknown70*)` | Matching | 100.00% | 80 |
| `func_002628E0(tFE3DUnknown70*)` | Matching | 100.00% | 64 |
| `func_00262920(tFE3DUnknown70*)` | Matching | 100.00% | 64 |

### `_Unknown/tu_00265E50` (placeholder)

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/tu_00265E90` (placeholder)

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/tu_00268940` (placeholder)

64 matching, 0 partial, 6 not started (70 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cFE3DDialog::~cFE3DDialog(void)` | Matching | 100.00% | 24 |
| `cFE3DWGroup::~cFE3DWGroup(void)` | Matching | 100.00% | 80 |
| `cListOperator::~cListOperator(void)` | Matching | 100.00% | 40 |
| `cListFE3DFormatOp::~cListFE3DFormatOp(void)` | Matching | 100.00% | 8 |
| `cListFE3DOffsetOp::~cListFE3DOffsetOp(void)` | Matching | 100.00% | 8 |
| `cListFE3DRenderOp::~cListFE3DRenderOp(void)` | Matching | 100.00% | 8 |
| `cListFE3DUpdateOp::~cListFE3DUpdateOp(void)` | Matching | 100.00% | 8 |
| `cListFE3DOnInputOp::~cListFE3DOnInputOp(void)` | Matching | 100.00% | 8 |
| `cListFE3DGetExtentOp::~cListFE3DGetExtentOp(void)` | Matching | 100.00% | 8 |
| `cListFE3DRenderTextOp::~cListFE3DRenderTextOp(void)` | Matching | 100.00% | 8 |
| `cListFE3DSkipActivityOp::~cListFE3DSkipActivityOp(void)` | Matching | 100.00% | 8 |
| `cListFE3DResetActivityOp::~cListFE3DResetActivityOp(void)` | Matching | 100.00% | 8 |
| `cListFE3DUpdateActivityOp::~cListFE3DUpdateActivityOp(void)` | Matching | 100.00% | 8 |
| `global constructors keyed to cFE3DDialog::~cFE3DDialog(void)` | Matching | 100.00% | 168 |
| `cFE3DDialog::cFE3DDialog(cFE3DState *, cFE3DWidget *)` | Matching | 100.00% | 944 |
| `cFE3DDialog type_info function` | Matching | 100.00% | 80 |
| `cFE3DWGroup type_info function` | Matching | 100.00% | 80 |
| `cListOperator type_info function` | Matching | 100.00% | 64 |
| `cListFE3DFormatOp type_info function` | Matching | 100.00% | 80 |
| `cListFE3DOffsetOp type_info function` | Matching | 100.00% | 80 |
| `cListFE3DRenderOp type_info function` | Matching | 100.00% | 80 |
| `cListFE3DUpdateOp type_info function` | Matching | 100.00% | 80 |
| `cListFE3DOnInputOp type_info function` | Matching | 100.00% | 80 |
| `cListFE3DGetExtentOp type_info function` | Matching | 100.00% | 80 |
| `cListFE3DRenderTextOp type_info function` | Matching | 100.00% | 80 |
| `cListFE3DSkipActivityOp type_info function` | Matching | 100.00% | 80 |
| `cListFE3DResetActivityOp type_info function` | Matching | 100.00% | 80 |
| `cListFE3DUpdateActivityOp type_info function` | Matching | 100.00% | 80 |
| `cFE3DWGroup::destroyListNode` | Matching | 100.00% | 48 |
| `cFE3DDialog::func_00268308` | Matching | 100.00% | 952 |
| `cFE3DDialog::func_002686C0(float)` | Matching | 100.00% | 328 |
| `cFE3DDialog::func_00268808(float)` | Matching | 100.00% | 312 |
| `cUnknown337FE8::func_00268CE0(tARGB const &)` | Matching | 100.00% | 24 |
| `cFE3DDialog::func_00268D00(float)` | Matching | 100.00% | 8 |
| `cFE3DDialog::func_00268D08` | Matching | 100.00% | 8 |
| `cFE3DDialog::func_00268D10(tVec4F const &)` | Matching | 100.00% | 40 |
| `cFE3DDialog::func_00268D38` | Matching | 100.00% | 40 |
| `cFE3DDialog::func_00268D60(int, int)` | Matching | 100.00% | 16 |
| `cFE3DDialog::func_00268D70(int)` | Matching | 100.00% | 16 |
| `cFE3DDialog::func_00268D80(int)` | Matching | 100.00% | 8 |
| `cFE3DDialog::func_00268D88` | Matching | 100.00% | 8 |
| `cFE3DDialog::func_00268D90` | Matching | 100.00% | 32 |
| `cFE3DDialog::func_00268DB0` | Matching | 100.00% | 32 |
| `func_002695C8(void*)` | Matching | 100.00% | 64 |
| `func_00269608(t4Vector*, float, float, float, float)` | Matching | 100.00% | 24 |
| `cListFE3DFormatOp::onListNode(cListNode *)` | Matching | 100.00% | 48 |
| `cListFE3DOnInputOp::onListNode(cListNode *)` | Matching | 100.00% | 64 |
| `cListFE3DGetExtentOp::onListNode(cListNode *)` | Matching | 100.00% | 232 |
| `cListFE3DUpdateActivityOp::onListNode(cListNode *)` | Matching | 100.00% | 48 |
| `cFE3DDialog::unknownSlot10(int)` | Matching | 100.00% | 320 |
| `cFE3DWGroup::unknownSlot10(int)` | Matching | 100.00% | 216 |
| `cFE3DDialog::unknownSlot11` | Matching | 100.00% | 336 |
| `cFE3DWGroup::unknownSlot11` | Matching | 100.00% | 200 |
| `cFE3DDialog::unknownSlot12` | Matching | 100.00% | 104 |
| `cFE3DWGroup::unknownSlot12` | Matching | 100.00% | 96 |
| `cFE3DWGroup::unknownSlot13(t4Vector const &)` | Matching | 100.00% | 120 |
| `cFE3DDialog::unknownSlot16` | Matching | 100.00% | 8 |
| `cFE3DWGroup::unknownSlot21` | Matching | 100.00% | 8 |
| `cFE3DWGroup::unknownSlot28(tFE3DUnknown74 const *)` | Matching | 100.00% | 96 |
| `cFE3DWGroup::unknownSlot36(t4Vector *, t4Vector *)` | Matching | 100.00% | 120 |
| `cFE3DWGroup::unknownSlot39` | Matching | 100.00% | 56 |
| `cFE3DWGroup::unknownSlot6` | Matching | 100.00% | 80 |
| `cFE3DWGroup::unknownSlot7` | Matching | 100.00% | 80 |
| `cFE3DWGroup::unknownSlot8` | Matching | 100.00% | 80 |

### `_Unknown/tu_00269A70` (placeholder)

2 matching, 0 partial, 0 not started (2 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cFE3DGeometry::func_00269A70(char *)` | Matching | 100.00% | 96 |
| `cFE3DGeometry::func_00269AD0(t4Vector *)` | Matching | 100.00% | 56 |

### `_Unknown/tu_0026CDC8` (placeholder)

17 matching, 0 partial, 0 not started (17 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `CheatMatchHelper(int const *, int const *)` | Matching | 100.00% | 32 |
| `func_0026CDE8(const int*)` | Matching | 100.00% | 16 |
| `func_0026CDF8(const int*)` | Matching | 100.00% | 16 |
| `func_0026CE08(const tFE3DUnknown74*)` | Matching | 100.00% | 40 |
| `func_0026CE30(const tFE3DUnknown74*)` | Matching | 100.00% | 40 |
| `func_0026CE58(const tFE3DUnknown74*)` | Matching | 100.00% | 16 |
| `func_0026CE68(const int*)` | Matching | 100.00% | 16 |
| `func_0026CE78(const int*)` | Matching | 100.00% | 16 |
| `func_0026CE88(const int*)` | Matching | 100.00% | 16 |
| `func_0026CE98(const int*)` | Matching | 100.00% | 16 |
| `func_0026CEA8(const int*)` | Matching | 100.00% | 16 |
| `func_0026CEB8(const int*)` | Matching | 100.00% | 16 |
| `func_0026CEC8(const int*)` | Matching | 100.00% | 16 |
| `func_0026CED8(const int*)` | Matching | 100.00% | 16 |
| `func_0026CEE8(const int*)` | Matching | 100.00% | 16 |
| `func_0026CEF8(tFE3DUnknown74*)` | Matching | 100.00% | 48 |
| `func_0026CF28(tFE3DUnknown74*, int)` | Matching | 100.00% | 56 |

### `_Unknown/tu_0026CF60` (placeholder)

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `func_0026CF60(tFE3DUnknown74*)` | Matching | 100.00% | 608 |

### `_Unknown/tu_0026D1C0` (placeholder)

5 matching, 0 partial, 2 not started (7 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `global destructors keyed to D_00347E10` | Matching | 100.00% | 16 |
| `global constructors keyed to D_00347E10` | Matching | 100.00% | 232 |
| `tFE3DUnknown74::func_0026D1C0(int)` | Matching | 100.00% | 8 |
| `tFE3DUnknown74::func_0026D1C8` | Matching | 100.00% | 136 |
| `tFE3DUnknown74::func_0026D348` | Matching | 100.00% | 16 |

### `_Unknown/tu_0026FE50` (placeholder)

6 matching, 0 partial, 1 not started (7 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `global constructors keyed to func_0026FE50(cList *, unsigned int)` | Matching | 100.00% | 56 |
| `func_0026FE50(cList*, unsigned int)` | Matching | 100.00% | 96 |
| `cFE3DScene::func_0026FEB0` | Matching | 100.00% | 8 |
| `cFE3DScene::func_0026FEB8` | Matching | 100.00% | 136 |
| `cFE3DScene::func_0026FF40` | Matching | 100.00% | 72 |
| `cFE3DScene::func_0026FF88` | Matching | 100.00% | 72 |

### `_Unknown/tu_00270038` (placeholder)

5 matching, 0 partial, 10 not started (15 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cUnknown270218::~cUnknown270218(void)` | Matching | 100.00% | 32 |
| `cListFE3DFindHashNameOp::~cListFE3DFindHashNameOp(void)` | Matching | 100.00% | 8 |
| `cListFE3DFindHashNameOp type_info function` | Matching | 100.00% | 80 |
| `func_00270260` | Matching | 100.00% | 64 |
| `cListFE3DFindHashNameOp::onListNode(cListNode *)` | Matching | 100.00% | 24 |

### `_Unknown/tu_00270328` (placeholder)

58 matching, 0 partial, 0 not started (58 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cFE3DSound::~cFE3DSound(void)` | Matching | 100.00% | 80 |
| `global constructors keyed to cFE3DSound::cFE3DSound(int)` | Matching | 100.00% | 168 |
| `cFE3DSound::cFE3DSound(int)` | Matching | 100.00% | 72 |
| `cFE3DSound type_info function` | Matching | 100.00% | 80 |
| `cFE3DSound::func_002712E0(int)` | Matching | 100.00% | 16 |
| `cFE3DSound::func_002712E8` | Matching | 100.00% | 40 |
| `cFE3DSound::func_002712F0(float)` | Matching | 100.00% | 16 |
| `cFE3DSound::func_002712F8` | Matching | 100.00% | 40 |
| `cFE3DSound::func_00271308(float)` | Matching | 100.00% | 16 |
| `cFE3DSound::func_00271310` | Matching | 100.00% | 40 |
| `cFE3DSound::func_00271320(float)` | Matching | 100.00% | 16 |
| `cFE3DSound::func_00271328` | Matching | 100.00% | 16 |
| `cFE3DSound::func_00271338(float)` | Matching | 100.00% | 16 |
| `cFE3DSound::func_00271340` | Matching | 100.00% | 40 |
| `cFE3DSound::func_00271350(float)` | Matching | 100.00% | 16 |
| `cFE3DSound::func_00271358` | Matching | 100.00% | 40 |
| `cFE3DSound::func_00271368(float)` | Matching | 100.00% | 16 |
| `cFE3DSound::func_00271370` | Matching | 100.00% | 40 |
| `cFE3DSound::func_00271380(int)` | Matching | 100.00% | 16 |
| `cFE3DSound::func_00271388` | Matching | 100.00% | 16 |
| `cFE3DSound::func_00271390(int)` | Matching | 100.00% | 896 |
| `cFE3DSound::func_00271398` | Matching | 100.00% | 16 |
| `cFE3DSound::func_002713A0` | Matching | 100.00% | 40 |
| `cFE3DSound::func_002713A8` | Matching | 100.00% | 16 |
| `cFE3DSound::func_002713B0` | Matching | 100.00% | 208 |
| `cFE3DSound::func_002713B8` | Matching | 100.00% | 16 |
| `cFE3DSound::func_002713C0` | Matching | 100.00% | 16 |
| `cFE3DSound::func_002713C8` | Matching | 100.00% | 16 |
| `cFE3DSound::func_002713D0` | Matching | 100.00% | 40 |
| `cFE3DSound::func_002713D8` | Matching | 100.00% | 16 |
| `cFE3DSound::func_002713E0(int)` | Matching | 100.00% | 64 |
| `cFE3DSound::func_002713E8` | Matching | 100.00% | 16 |
| `cFE3DSound::func_002713F0` | Matching | 100.00% | 16 |
| `cFE3DSound::func_002713F8` | Matching | 100.00% | 16 |
| `cFE3DSound::func_00271400` | Matching | 100.00% | 72 |
| `cFE3DSound::func_00271408` | Matching | 100.00% | 16 |
| `cFE3DSound::func_00271410` | Matching | 100.00% | 48 |
| `cFE3DSound::func_00271418` | Matching | 100.00% | 16 |
| `cFE3DSound::func_00271420` | Matching | 100.00% | 16 |
| `cFE3DSound::func_00271428` | Matching | 100.00% | 16 |
| `cFE3DSound::func_00271430` | Matching | 100.00% | 48 |
| `cFE3DSound::func_00271438` | Matching | 100.00% | 16 |
| `cFE3DSound::func_00271440` | Matching | 100.00% | 16 |
| `cFE3DSound::func_00271448(int)` | Matching | 100.00% | 128 |
| `cFE3DSound::func_00271450(int)` | Matching | 100.00% | 88 |
| `cFE3DSound::func_00271458(int)` | Matching | 100.00% | 128 |
| `cFE3DSound::func_00271460(int)` | Matching | 100.00% | 80 |
| `cFE3DSound::func_00271468` | Matching | 100.00% | 16 |
| `cFE3DSound::func_00271470(int)` | Matching | 100.00% | 16 |
| `cFE3DSound::func_00271478(int)` | Matching | 100.00% | 352 |
| `cFE3DSound::func_00271480` | Matching | 100.00% | 16 |
| `cFE3DSound::func_00271488` | Matching | 100.00% | 16 |
| `cFE3DSound::func_00271490` | Matching | 100.00% | 16 |
| `cFE3DSound::func_00271498` | Matching | 100.00% | 16 |
| `cFE3DSound::func_002714A0(signed char)` | Matching | 100.00% | 224 |
| `cFE3DSound::func_002714A8(int)` | Matching | 100.00% | 40 |
| `cFE3DSound::func_002714B0(signed char)` | Matching | 100.00% | 248 |
| `cFE3DSound::func_002714B8(int)` | Matching | 100.00% | 88 |

### `_Unknown/tu_00271238` (placeholder)

56 matching, 0 partial, 1 not started (57 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cFE3DSoundBase::~cFE3DSoundBase(void)` | Matching | 100.00% | 40 |
| `cFE3DSoundBase type_info function` | Matching | 100.00% | 64 |
| `cFE3DSoundBase::func_002712E0(int)` | Matching | 100.00% | 8 |
| `cFE3DSoundBase::func_002712E8` | Matching | 100.00% | 8 |
| `cFE3DSoundBase::func_002712F0(float)` | Matching | 100.00% | 8 |
| `cFE3DSoundBase::func_002712F8` | Matching | 100.00% | 16 |
| `cFE3DSoundBase::func_00271308(float)` | Matching | 100.00% | 8 |
| `cFE3DSoundBase::func_00271310` | Matching | 100.00% | 16 |
| `cFE3DSoundBase::func_00271320(float)` | Matching | 100.00% | 8 |
| `cFE3DSoundBase::func_00271328` | Matching | 100.00% | 16 |
| `cFE3DSoundBase::func_00271338(float)` | Matching | 100.00% | 8 |
| `cFE3DSoundBase::func_00271340` | Matching | 100.00% | 16 |
| `cFE3DSoundBase::func_00271350(float)` | Matching | 100.00% | 8 |
| `cFE3DSoundBase::func_00271358` | Matching | 100.00% | 16 |
| `cFE3DSoundBase::func_00271368(float)` | Matching | 100.00% | 8 |
| `cFE3DSoundBase::func_00271370` | Matching | 100.00% | 16 |
| `cFE3DSoundBase::func_00271380(int)` | Matching | 100.00% | 8 |
| `cFE3DSoundBase::func_00271388` | Matching | 100.00% | 8 |
| `cFE3DSoundBase::func_00271390(int)` | Matching | 100.00% | 8 |
| `cFE3DSoundBase::func_00271398` | Matching | 100.00% | 8 |
| `cFE3DSoundBase::func_002713A0` | Matching | 100.00% | 8 |
| `cFE3DSoundBase::func_002713A8` | Matching | 100.00% | 8 |
| `cFE3DSoundBase::func_002713B0` | Matching | 100.00% | 8 |
| `cFE3DSoundBase::func_002713B8` | Matching | 100.00% | 8 |
| `cFE3DSoundBase::func_002713C0` | Matching | 100.00% | 8 |
| `cFE3DSoundBase::func_002713C8` | Matching | 100.00% | 8 |
| `cFE3DSoundBase::func_002713D0` | Matching | 100.00% | 8 |
| `cFE3DSoundBase::func_002713D8` | Matching | 100.00% | 8 |
| `cFE3DSoundBase::func_002713E0(int)` | Matching | 100.00% | 8 |
| `cFE3DSoundBase::func_002713E8` | Matching | 100.00% | 8 |
| `cFE3DSoundBase::func_002713F0` | Matching | 100.00% | 8 |
| `cFE3DSoundBase::func_002713F8` | Matching | 100.00% | 8 |
| `cFE3DSoundBase::func_00271400` | Matching | 100.00% | 8 |
| `cFE3DSoundBase::func_00271408` | Matching | 100.00% | 8 |
| `cFE3DSoundBase::func_00271410` | Matching | 100.00% | 8 |
| `cFE3DSoundBase::func_00271418` | Matching | 100.00% | 8 |
| `cFE3DSoundBase::func_00271420` | Matching | 100.00% | 8 |
| `cFE3DSoundBase::func_00271428` | Matching | 100.00% | 8 |
| `cFE3DSoundBase::func_00271430` | Matching | 100.00% | 8 |
| `cFE3DSoundBase::func_00271438` | Matching | 100.00% | 8 |
| `cFE3DSoundBase::func_00271440` | Matching | 100.00% | 8 |
| `cFE3DSoundBase::func_00271448(int)` | Matching | 100.00% | 8 |
| `cFE3DSoundBase::func_00271450(int)` | Matching | 100.00% | 8 |
| `cFE3DSoundBase::func_00271458(int)` | Matching | 100.00% | 8 |
| `cFE3DSoundBase::func_00271460(int)` | Matching | 100.00% | 8 |
| `cFE3DSoundBase::func_00271468` | Matching | 100.00% | 8 |
| `cFE3DSoundBase::func_00271470(int)` | Matching | 100.00% | 8 |
| `cFE3DSoundBase::func_00271478(int)` | Matching | 100.00% | 8 |
| `cFE3DSoundBase::func_00271480` | Matching | 100.00% | 8 |
| `cFE3DSoundBase::func_00271488` | Matching | 100.00% | 8 |
| `cFE3DSoundBase::func_00271490` | Matching | 100.00% | 8 |
| `cFE3DSoundBase::func_00271498` | Matching | 100.00% | 8 |
| `cFE3DSoundBase::func_002714A0(signed char)` | Matching | 100.00% | 8 |
| `cFE3DSoundBase::func_002714A8(int)` | Matching | 100.00% | 8 |
| `cFE3DSoundBase::func_002714B0(signed char)` | Matching | 100.00% | 8 |
| `cFE3DSoundBase::func_002714B8(int)` | Matching | 100.00% | 8 |

### `_Unknown/tu_002714C0` (placeholder)

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `func_002714C0(int)` | Matching | 100.00% | 264 |

### `_Unknown/tu_002AB860` (placeholder)

14 matching, 0 partial, 0 not started (14 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cFE3DStateVideo::~cFE3DStateVideo(void)` | Matching | 100.00% | 24 |
| `global constructors keyed to cFE3DStateVideo::func_00275148(void)` | Matching | 100.00% | 168 |
| `cFE3DStateVideo::cFE3DStateVideo(void)` | Matching | 100.00% | 72 |
| `cFE3DStateVideo type_info function` | Matching | 100.00% | 80 |
| `cFE3DStateVideo::func_002717E8` | Matching | 100.00% | 224 |
| `cFE3DStateVideo::func_00274DF0(cFE3DState *)` | Matching | 100.00% | 56 |
| `cFE3DStateVideo::func_00274EC0(cFE3DState *)` | Matching | 100.00% | 64 |
| `cFE3DStateVideo::func_00275148` | Matching | 100.00% | 176 |
| `cFE3DStateVideo::func_00276430` | Matching | 100.00% | 8 |
| `cFE3DStateVideo::func_00276460` | Matching | 100.00% | 8 |
| `cFE3DStateVideo::func_002ABA70(int)` | Matching | 100.00% | 8 |
| `cFE3DStateVideo::func_002ABB50(cFE3DState *)` | Matching | 100.00% | 8 |
| `cFE3DStateVideo::func_002ABB58(char const *)` | Matching | 100.00% | 8 |
| `cFE3DStateVideo::unknownSlot27` | Matching | 100.00% | 48 |

### `_Unknown/tu_002AD250` (placeholder)

28 matching, 0 partial, 1 not started (29 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cFE3DWidget::~cFE3DWidget(void)` | Matching | 100.00% | 24 |
| `global constructors keyed to cFE3DWidget::unknownSlot29(int)` | Matching | 100.00% | 168 |
| `cFE3DWidget::cFE3DWidget(cFE3DState *, cFE3DWidget *)` | Matching | 100.00% | 424 |
| `cFE3DWidget type_info function` | Matching | 100.00% | 80 |
| `cFE3DWidget::func_002AD7E0` | Matching | 100.00% | 8 |
| `cFE3DWidget::func_002AD7E8(float, float, float, float)` | Matching | 100.00% | 64 |
| `cFE3DWidget::func_002AD988` | Matching | 100.00% | 152 |
| `cFE3DWidget::func_002ADA38` | Matching | 100.00% | 8 |
| `cFE3DWidget::func_002ADA40` | Matching | 100.00% | 8 |
| `cFE3DWidget::func_002ADA48` | Matching | 100.00% | 8 |
| `cFE3DWidget::func_002ADA50` | Matching | 100.00% | 8 |
| `cFE3DWidget::func_002ADA58(int, int)` | Matching | 100.00% | 72 |
| `cFE3DWidget::unknownSlot15` | Matching | 100.00% | 8 |
| `cFE3DWidget::unknownSlot28(tFE3DUnknown74 const *)` | Matching | 100.00% | 8 |
| `cFE3DWidget::unknownSlot29(int)` | Matching | 100.00% | 8 |
| `cFE3DWidget::unknownSlot30(int)` | Matching | 100.00% | 8 |
| `cFE3DWidget::unknownSlot31(int)` | Matching | 100.00% | 8 |
| `cFE3DWidget::unknownSlot32(tVec4F const &)` | Matching | 100.00% | 40 |
| `cFE3DWidget::unknownSlot33(tVec4F const &)` | Matching | 100.00% | 40 |
| `cFE3DWidget::unknownSlot34(tVec4F const &)` | Matching | 100.00% | 40 |
| `cFE3DWidget::unknownSlot35(tVec4F const &)` | Matching | 100.00% | 40 |
| `cFE3DWidget::unknownSlot36(t4Vector *, t4Vector *)` | Matching | 100.00% | 160 |
| `cFE3DWidget::unknownSlot37(t4Vector *)` | Matching | 100.00% | 16 |
| `cFE3DWidget::unknownSlot38(t4Vector const &)` | Matching | 100.00% | 16 |
| `cFE3DWidget::unknownSlot39` | Matching | 100.00% | 8 |
| `cFE3DWidget::unknownSlot5` | Matching | 100.00% | 112 |
| `cFE3DWidget::unknownSlot7` | Matching | 100.00% | 192 |
| `cFE3DWidget::unknownSlot8` | Matching | 100.00% | 936 |

### `_Unknown/tu_002B51D8` (placeholder)

27 matching, 0 partial, 1 not started (28 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cFE3DWList::~cFE3DWList(void)` | Matching | 100.00% | 72 |
| `global constructors keyed to cFE3DWList::unknownSlot44(void)` | Matching | 100.00% | 168 |
| `cFE3DWList::cFE3DWList(void)` | Matching | 100.00% | 72 |
| `cFE3DWList::cFE3DWList(cFE3DState *, cFE3DWidget *, int, int, int, int)` | Matching | 100.00% | 96 |
| `cFE3DWList type_info function` | Matching | 100.00% | 80 |
| `cFE3DWList::destroyListNode` | Matching | 100.00% | 88 |
| `cFE3DWList::func_002B5668(cFE3DWidget *, cFE3DWidget *, int)` | Matching | 100.00% | 752 |
| `cFE3DWList::func_002B5958` | Matching | 100.00% | 216 |
| `cFE3DWList::func_002B67F8` | Matching | 100.00% | 8 |
| `cFE3DWList::func_002B6800(int)` | Matching | 100.00% | 8 |
| `cFE3DWList::func_002B6808(cFE3DWidget *)` | Matching | 100.00% | 8 |
| `cFE3DWList::func_002B6810` | Matching | 100.00% | 8 |
| `cFE3DWList::func_002B6818(int)` | Matching | 100.00% | 24 |
| `cFE3DWList::func_002B6830` | Matching | 100.00% | 8 |
| `cFE3DWList::unknownSlot10(int)` | Matching | 100.00% | 520 |
| `cFE3DWList::unknownSlot11` | Matching | 100.00% | 448 |
| `cFE3DWList::unknownSlot12` | Matching | 100.00% | 72 |
| `cFE3DWList::unknownSlot13(t4Vector const &)` | Matching | 100.00% | 216 |
| `cFE3DWList::unknownSlot17` | Matching | 100.00% | 8 |
| `cFE3DWList::unknownSlot36(t4Vector *, t4Vector *)` | Matching | 100.00% | 288 |
| `cFE3DWList::unknownSlot37(t4Vector *)` | Matching | 100.00% | 680 |
| `cFE3DWList::unknownSlot39` | Matching | 100.00% | 512 |
| `cFE3DWList::unknownSlot41` | Matching | 100.00% | 88 |
| `cFE3DWList::unknownSlot42` | Matching | 100.00% | 88 |
| `cFE3DWList::unknownSlot43(int)` | Matching | 100.00% | 280 |
| `cFE3DWList::unknownSlot44` | Matching | 100.00% | 1168 |
| `cFE3DWList::unknownSlot5` | Matching | 100.00% | 72 |

### `_Unknown/tu_002B69B0` (placeholder)

0 matching, 0 partial, 6 not started (6 total)

### `_Unknown/tu_002B6AE0` (placeholder)

18 matching, 0 partial, 0 not started (18 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `CCommDriver::~CCommDriver(void)` | Matching | 100.00% | 264 |
| `CCommDriver::CCommDriver(void)` | Matching | 100.00% | 176 |
| `CCommDriver type_info function` | Matching | 100.00% | 64 |
| `CCommDriver::func_002B6E60` | Matching | 100.00% | 8 |
| `CCommDriver::func_002B6E68` | Matching | 100.00% | 8 |
| `cUnknown2B70C0::func_002B70C0(int)` | Matching | 100.00% | 88 |
| `CCommDriver::unknownSlot10` | Matching | 100.00% | 8 |
| `CCommDriver::unknownSlot11(int (*)(CCommDriver *, int, void *), void *, int (*)(CCommDriver *, void *), void *, int (*)(CCommDriver *, void *), void *)` | Matching | 100.00% | 32 |
| `CCommDriver::unknownSlot12(int *)` | Matching | 100.00% | 16 |
| `CCommDriver::unknownSlot13(int)` | Matching | 100.00% | 176 |
| `CCommDriver::unknownSlot14(CString const &, CString const &)` | Matching | 100.00% | 192 |
| `CCommDriver::unknownSlot15(CString const &)` | Matching | 100.00% | 96 |
| `CCommDriver::unknownSlot1` | Matching | 100.00% | 8 |
| `CCommDriver::unknownSlot3(int *, int)` | Matching | 100.00% | 48 |
| `CCommDriver::unknownSlot4(int *, int)` | Matching | 100.00% | 144 |
| `CCommDriver::unknownSlot6` | Matching | 100.00% | 240 |
| `CCommDriver::unknownSlot8` | Matching | 100.00% | 8 |
| `CCommDriver::unknownSlot9(int (*)(int, void *, int, void *), void *)` | Matching | 100.00% | 16 |

### `_Unknown/tu_002B7118` (placeholder)

4 matching, 0 partial, 0 not started (4 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cUnknown2B70C0::~cUnknown2B70C0(void)` | Matching | 100.00% | 80 |
| `cUnknown2B70C0::func_002B7118` | Matching | 100.00% | 16 |
| `cUnknown2B70C0::func_002B7178` | Matching | 100.00% | 8 |
| `func_002B7180(const void*, int)` | Matching | 100.00% | 80 |

### `_Unknown/tu_002B71D0` (placeholder)

14 matching, 2 partial, 1 not started (17 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `CDeci2CopydataCommDriver::~CDeci2CopydataCommDriver(void)` | Matching | 100.00% | 24 |
| `CDeci2CopydataCommDriver::CDeci2CopydataCommDriver(void)` | Matching | 100.00% | 200 |
| `CDeci2CopydataCommDriver type_info function` | Matching | 100.00% | 80 |
| `CDeci2CopydataCommDriver::func_002B7530(tDeci2Header *, int, int, int, int, int)` | Matching | 100.00% | 32 |
| `CDeci2CopydataCommDriver::func_002B7570` | Matching | 100.00% | 32 |
| `func_002B7700()` | Matching | 100.00% | 24 |
| `func_002B7718(void*, int)` | Matching | 100.00% | 304 |
| `func_002B7848()` | Matching | 100.00% | 32 |
| `CDeci2CopydataCommDriver::unknownSlot1` | Matching | 100.00% | 192 |
| `CDeci2CopydataCommDriver::unknownSlot2(void const *, int)` | Matching | 100.00% | 256 |
| `CDeci2CopydataCommDriver::unknownSlot5(int)` | Matching | 100.00% | 248 |
| `CDeci2CopydataCommDriver::unknownSlot6` | Matching | 100.00% | 160 |
| `CDeci2CopydataCommDriver::unknownSlot7` | Matching | 100.00% | 8 |
| `CDeci2CopydataCommDriver::unknownSlot8` | Matching | 100.00% | 8 |
| `CDeci2CopydataCommDriver::func_002B7550(tDeci2Packet *)` | Partial | 99.50% | 32 |
| `CDeci2CopyDataDriver__DeciHandler` | Partial | 90.41% | 368 |

### `_Unknown/tu_002B79F8` (placeholder)

15 matching, 2 partial, 1 not started (18 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cUnknown2B7A08::~cUnknown2B7A08(void)` | Matching | 100.00% | 88 |
| `cUnknown2B7A08::cUnknown2B7A08(int)` | Matching | 100.00% | 264 |
| `cUnknown2B7A08::func_002B7B10(int, void *, int, void *)` | Matching | 100.00% | 8 |
| `cUnknown2B7A08::func_002B7B70` | Matching | 100.00% | 8 |
| `cUnknown2B7A08::func_002B7BE0(CCommDriver *, int, void *)` | Matching | 100.00% | 8 |
| `cUnknown2B7A08::func_002B7BE8(CCommDriver *, void *)` | Matching | 100.00% | 8 |
| `cUnknown2B7A08::func_002B7BF0(CCommDriver *, void *)` | Matching | 100.00% | 8 |
| `func_002B7BF8()` | Matching | 100.00% | 8 |
| `cUnknown2B7A08::func_002B7C00` | Matching | 100.00% | 8 |
| `cUnknown2B7A08::func_002B7C08` | Matching | 100.00% | 32 |
| `cUnknown2B7A08::func_002B7C28` | Matching | 100.00% | 8 |
| `cUnknown2B7A08::func_002B7C30(void (*)(tCommPacket *, char *), int)` | Matching | 100.00% | 32 |
| `cUnknown2B7A08::func_002B7D30(tCommPacket *, void *)` | Matching | 100.00% | 256 |
| `cUnknown2B7A08::func_002B7E30` | Matching | 100.00% | 72 |
| `cUnknown2B7A08::func_002B7E78` | Matching | 100.00% | 120 |
| `cUnknown2B7A08::func_002B7B78` | Partial | 98.46% | 104 |
| `cUnknown2B7A08::func_002B7C50(tCommPacket *, void const *, int)` | Partial | 95.36% | 224 |

### `_Unknown/tu_002B9FD8` (placeholder)

13 matching, 1 partial, 0 not started (14 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cPS2VideoPlayer::~cPS2VideoPlayer(void)` | Matching | 100.00% | 176 |
| `cPS2VideoPlayer::cPS2VideoPlayer(void)` | Matching | 100.00% | 248 |
| `cPS2VideoPlayer type_info function` | Matching | 100.00% | 80 |
| `func_002B9FD8()` | Matching | 100.00% | 192 |
| `cPS2VideoPlayer::func_002BA240(int)` | Matching | 100.00% | 80 |
| `func_002BA408(tMpeg *, void *, void *)` | Matching | 100.00% | 48 |
| `cPS2VideoPlayer::func_002BA438(tMpeg *, void *)` | Matching | 100.00% | 296 |
| `cPS2VideoPlayer::func_002BA998` | Matching | 100.00% | 96 |
| `cPS2VideoPlayer::unknownSlot1(char const *, int)` | Matching | 100.00% | 688 |
| `cPS2VideoPlayer::unknownSlot2` | Matching | 100.00% | 256 |
| `cPS2VideoPlayer::unknownSlot3(int)` | Matching | 100.00% | 392 |
| `cPS2VideoPlayer::unknownSlot4` | Matching | 100.00% | 8 |
| `cPS2VideoPlayer::unknownSlot5` | Matching | 100.00% | 8 |
| `cPS2VideoPlayer::func_002BA290(tMpeg *, unsigned char *)` | Partial | 85.09% | 376 |

### `_Unknown/tu_002BAB58` (placeholder)

3 matching, 0 partial, 2 not started (5 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cVideoPlayer::~cVideoPlayer(void)` | Matching | 100.00% | 40 |
| `cVideoPlayer type_info function` | Matching | 100.00% | 64 |
| `func_002BABC0(void*)` | Matching | 100.00% | 64 |

### `_Unknown/tu_002BECA0` (placeholder)

34 matching, 5 partial, 0 not started (39 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `PATHI_enternode(short, short, unsigned char)` | Matching | 100.00% | 392 |
| `PATHI_gettrackptr(unsigned int)` | Matching | 100.00% | 152 |
| `PATHI_init()` | Matching | 100.00% | 184 |
| `PATHI_nextnode(short, unsigned char)` | Matching | 100.00% | 208 |
| `PATHI_queuenode(PATHTRACK*, signed char)` | Matching | 100.00% | 680 |
| `PATHI_routenode(int, int)` | Matching | 100.00% | 144 |
| `PATHI_sampleoffset(int)` | Matching | 100.00% | 96 |
| `PATHI_seeknextnode(int)` | Matching | 100.00% | 624 |
| `PATHI_servicetimer()` | Matching | 100.00% | 592 |
| `PATHI_switchproject(int)` | Matching | 100.00% | 96 |
| `PATH_branchto(int, int, signed char)` | Matching | 100.00% | 424 |
| `PATH_clearallevents(int)` | Matching | 100.00% | 176 |
| `PATH_control(int, unsigned int)` | Matching | 100.00% | 248 |
| `PATH_createstream(int, int, char *, int, void *, int, int, char *, int)` | Matching | 100.00% | 872 |
| `PATH_fade(int, int, int)` | Matching | 100.00% | 304 |
| `PATH_getplayer(int)` | Matching | 100.00% | 40 |
| `PATH_latency(int, int)` | Matching | 100.00% | 56 |
| `PATH_numevents(unsigned int)` | Matching | 100.00% | 208 |
| `PATH_numtracks(unsigned int)` | Matching | 100.00% | 128 |
| `PATH_pause(int, signed char)` | Matching | 100.00% | 296 |
| `PATH_setprojectparms(unsigned int, int, int)` | Matching | 100.00% | 200 |
| `PATH_shutdown()` | Matching | 100.00% | 56 |
| `PATH_status(int, PATHSTATUS*)` | Matching | 100.00% | 248 |
| `PATH_stop(int)` | Matching | 100.00% | 248 |
| `PATH_streammemsize(int, int)` | Matching | 100.00% | 80 |
| `PATH_version()` | Matching | 100.00% | 16 |
| `PATH_volume(int, signed char)` | Matching | 100.00% | 344 |
| `func_002BEF08` | Matching | 100.00% | 208 |
| `func_002BF320` | Matching | 100.00% | 368 |
| `func_002BF490` | Matching | 100.00% | 120 |
| `func_002BF508` | Matching | 100.00% | 1392 |
| `func_002BFA78` | Matching | 100.00% | 320 |
| `func_002C0AF8` | Matching | 100.00% | 16 |
| `func_002C1500` | Matching | 100.00% | 200 |
| `PATHI_servicetask()` | Partial | 99.92% | 1040 |
| `PATH_event(int, short, int)` | Partial | 99.27% | 712 |
| `PATHI_calcwaitbeat(PATHFINDNODE *, PATHFINDNODE *, int *)` | Partial | 98.40% | 952 |
| `PATH_destroy(int)` | Partial | 97.19% | 352 |
| `PATH_addmapfile(char*)` | Partial | 95.66% | 424 |

### `_Unknown/tu_002C2088` (placeholder)

1 matching, 1 partial, 0 not started (2 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `UnpackStreamingShape` | Matching | 100.00% | 528 |
| `func_002C2088` | Partial | 99.30% | 656 |

### `_Unknown/tu_002C34D8` (placeholder)

2 matching, 0 partial, 0 not started (2 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `func_002C34D8` | Matching | 100.00% | 104 |
| `func_002C3540` | Matching | 100.00% | 496 |

### `_Unknown/tu_002C3730` (placeholder)

0 matching, 1 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `HUFF_decompress(const void*, void*, int)` | Partial | 96.44% | 3400 |

### `_Unknown/tu_002CD798` (placeholder)

4 matching, 0 partial, 0 not started (4 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `func_002CD798` | Matching | 100.00% | 136 |
| `func_002CD820` | Matching | 100.00% | 112 |
| `func_002CD890` | Matching | 100.00% | 32 |
| `func_002CD8B0` | Matching | 100.00% | 224 |

### `_Unknown/tu_002D0A80` (placeholder)

2 matching, 0 partial, 0 not started (2 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `SNDmemlargest` | Matching | 100.00% | 32 |
| `SNDmemlimits` | Matching | 100.00% | 32 |

### `_Unknown/tu_002D2DB0` (placeholder)

2 matching, 0 partial, 0 not started (2 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `SNDSTRM_createtap` | Matching | 100.00% | 56 |
| `SNDSTRM_queuerequestid` | Matching | 100.00% | 40 |

### `_Unknown/tu_002D65F0` (placeholder)

2 matching, 1 partial, 0 not started (3 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `func_002D65F0` | Matching | 100.00% | 40 |
| `func_002D68A8` | Matching | 100.00% | 104 |
| `func_002D6618` | Partial | 80.93% | 656 |

### `_Unknown/tu_002DECAC` (placeholder)

1 matching, 0 partial, 1 not started (2 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `func_002DECAC` | Matching (hand-written asm) | 100.00% | 276 |

### `_Unknown/tu_002E12A0` (placeholder)

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `MIX_setlowpass` | Matching | 100.00% | 192 |

### `_Unknown/tu_002E13F8` (placeholder)

3 matching, 0 partial, 0 not started (3 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `MIX_filterremove` | Matching | 100.00% | 136 |
| `SFILTER_add` | Matching | 100.00% | 96 |
| `SFILTER_remove` | Matching | 100.00% | 80 |

### `_Unknown/tu_002E1D80` (placeholder)

11 matching, 0 partial, 1 not started (12 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `SFILTER_unpackgetframexaf` | Matching | 100.00% | 8 |
| `SFILTER_unpackgetframexalf` | Matching | 100.00% | 8 |
| `SFILTER_unpackxaf` | Matching | 100.00% | 544 |
| `SFILTER_unpackxafinit` | Matching | 100.00% | 72 |
| `SFILTER_unpackxalf` | Matching | 100.00% | 560 |
| `SFILTER_unpackxalfinit` | Matching | 100.00% | 88 |
| `SFILTER_unpackxapf` | Matching | 100.00% | 688 |
| `SFILTER_unpackxapfinit` | Matching | 100.00% | 136 |
| `func_002E1FF0` | Matching | 100.00% | 656 |
| `func_002E2848` | Matching | 100.00% | 128 |
| `func_002E28C8` | Matching | 100.00% | 720 |

### `_Unknown/tu_002E39D0` (placeholder)

2 matching, 0 partial, 0 not started (2 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `SFILTER_ft16` | Matching | 100.00% | 120 |
| `SFILTER_ft16init(FT16STATE*)` | Matching | 100.00% | 20 |

### `_Unknown/tu_002E3A5C` (placeholder)

8 matching, 0 partial, 1 not started (9 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `func_002E3A5C` | Matching (hand-written asm) | 100.00% | 208 |
| `func_002E3B2C` | Matching (hand-written asm) | 100.00% | 132 |
| `func_002E3BB0` | Matching | 100.00% | 80 |
| `func_002E3C00` | Matching | 100.00% | 144 |
| `func_002E3C90` | Matching | 100.00% | 48 |
| `func_002E3CC0` | Matching | 100.00% | 40 |
| `func_002E3CE8` | Matching | 100.00% | 288 |
| `func_002E3E08` | Matching | 100.00% | 56 |

### `_Unknown/tu_002E3FE0` (placeholder)

4 matching, 0 partial, 0 not started (4 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `func_002E3FE0` | Matching | 100.00% | 600 |
| `func_002E4238` | Matching | 100.00% | 40 |
| `func_002E4260` | Matching | 100.00% | 32 |
| `func_002E4280` | Matching | 100.00% | 128 |

### `_Unknown/tu_002E4510` (placeholder)

5 matching, 1 partial, 1 not started (7 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `MIXI_mixscaled` | Matching (hand-written asm) | 100.00% | 224 |
| `SFILTER_rsf` | Matching | 100.00% | 912 |
| `SFILTER_rsfinit` | Matching | 100.00% | 128 |
| `SFILTER_rsfsetpitch` | Matching | 100.00% | 32 |
| `func_002E4510` | Matching (hand-written asm) | 100.00% | 144 |
| `func_002E45A0` | Partial | 84.80% | 296 |

### `_Unknown/tu_002E4CA0` (placeholder)

4 matching, 0 partial, 0 not started (4 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `func_002E4CA0` | Matching | 100.00% | 544 |
| `func_002E4EC0` | Matching | 100.00% | 88 |
| `func_002E4F18` | Matching | 100.00% | 128 |
| `func_002E4F98` | Matching | 100.00% | 640 |

### `_Unknown/tu_002E5650` (placeholder)

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/tu_002E62B0` (placeholder)

0 matching, 0 partial, 28 not started (28 total)

### `_Unknown/tu_002E82F0` (placeholder)

0 matching, 0 partial, 21 not started (21 total)

### `_Unknown/tu_002E9B98` (placeholder)

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/tu_002E9C48` (placeholder)

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/tu_002E9E70` (placeholder)

0 matching, 0 partial, 25 not started (25 total)

### `_Unknown/tu_002EA570` (placeholder)

0 matching, 0 partial, 5 not started (5 total)

### `_Unknown/tu_002EB630` (placeholder)

0 matching, 0 partial, 69 not started (69 total)

### `_Unknown/tu_002F44E0` (placeholder)

2 matching, 0 partial, 26 not started (28 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `func_002F4548()` | Matching | 100.00% | 8 |
| `func_002F4D50()` | Matching | 100.00% | 8 |

### `_Unknown/tu_002F67B0` (placeholder)

0 matching, 0 partial, 20 not started (20 total)

### `_Unknown/tu_002F81E0` (placeholder)

0 matching, 0 partial, 16 not started (16 total)

### `_Unknown/tu_002F8D68` (placeholder)

0 matching, 0 partial, 27 not started (27 total)

### `_Unknown/tu_002F9AF0` (placeholder)

0 matching, 0 partial, 31 not started (31 total)

### `_Unknown/unk_00106DC0` (placeholder)

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `func_00106DC0(cBoarder*)` | Matching | 100.00% | 8 |

### `_Unknown/unk_0010AFE0` (placeholder)

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cStaticMotion::resolve` | Matching | 100.00% | 8 |

### `_Unknown/unk_0014F508` (placeholder)

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `func_0014F508()` | Matching | 100.00% | 8 |

### `_Unknown/unk_001790B0` (placeholder)

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `func_001790B0()` | Matching | 100.00% | 8 |

### `_Unknown/unk_00181AB8` (placeholder)

3 matching, 0 partial, 0 not started (3 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `func_00181AB8()` | Matching | 100.00% | 8 |
| `func_00181AC0()` | Matching | 100.00% | 8 |
| `func_00181AC8()` | Matching | 100.00% | 8 |

### `_Unknown/unk_00186BA8` (placeholder)

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `func_00186BA8()` | Matching | 100.00% | 8 |

### `_Unknown/unk_00250420` (placeholder)

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `func_00250420()` | Matching | 100.00% | 8 |

### `_Unknown/unk_00265ED0` (placeholder)

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `func_00265ED0()` | Matching | 100.00% | 8 |

### `_Unknown/unk_002FB528` (placeholder)

2 matching, 0 partial, 0 not started (2 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `func_002FB528()` | Matching | 100.00% | 8 |
| `func_002FB530()` | Matching | 100.00% | 8 |

### `ai/ai`

21 matching, 0 partial, 0 not started (21 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cAI::forceAIState(tAIState)` | Matching | 100.00% | 296 |
| `cAI::func_001108F0` | Matching | 100.00% | 144 |
| `cAI::func_00110980` | Matching | 100.00% | 48 |
| `cAI::func_001109B0` | Matching | 100.00% | 144 |
| `cAI::func_00110A40` | Matching | 100.00% | 120 |
| `cAI::func_00110AB8` | Matching | 100.00% | 320 |
| `cAI::func_00110BF8` | Matching | 100.00% | 816 |
| `cAI::func_00110F28(int)` | Matching | 100.00% | 120 |
| `cAI::func_00110FA0` | Matching | 100.00% | 360 |
| `cAI::func_00111108(int, int)` | Matching | 100.00% | 968 |
| `cAI::func_001114D0` | Matching | 100.00% | 144 |
| `cAI::func_00111560` | Matching | 100.00% | 424 |
| `cAI::func_00111708` | Matching | 100.00% | 48 |
| `cAI::func_00111738(int)` | Matching | 100.00% | 184 |
| `cAI::func_001117F0` | Matching | 100.00% | 48 |
| `cAI::func_00111820(int)` | Matching | 100.00% | 3376 |
| `cAI::func_00112550` | Matching | 100.00% | 80 |
| `cAI::readFromReplayFrame(cBxReplayFrame *)` | Matching | 100.00% | 104 |
| `cAI::setAIState(tAIState)` | Matching | 100.00% | 40 |
| `cAI::update` | Matching | 100.00% | 160 |
| `cAI::writeToReplayFrame(cBxReplayFrame *)` | Matching | 100.00% | 80 |

### `ai/aistate`

42 matching, 0 partial, 0 not started (42 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cRaceHandler::OnGainState(cAI &)` | Matching | 100.00% | 224 |
| `cEndRaceHandler::OnGainState(cAI &)` | Matching | 100.00% | 976 |
| `cPreRaceHandler::OnGainState(cAI &)` | Matching | 100.00% | 392 |
| `cCountdownHandler::OnGainState(cAI &)` | Matching | 100.00% | 224 |
| `cStartRaceHandler::OnGainState(cAI &)` | Matching | 100.00% | 40 |
| `cEndRaceHandler::OnLoseState(cAI &)` | Matching | 100.00% | 8 |
| `cPreRaceHandler::OnLoseState(cAI &)` | Matching | 100.00% | 16 |
| `cCountdownHandler::OnLoseState(cAI &)` | Matching | 100.00% | 8 |
| `cStartRaceHandler::OnLoseState(cAI &)` | Matching | 100.00% | 80 |
| `cRaceHandler::OnUpdate(cAI &)` | Matching | 100.00% | 616 |
| `cEndRaceHandler::OnUpdate(cAI &)` | Matching | 100.00% | 1224 |
| `cPreRaceHandler::OnUpdate(cAI &)` | Matching | 100.00% | 1880 |
| `cCountdownHandler::OnUpdate(cAI &)` | Matching | 100.00% | 312 |
| `cStartRaceHandler::OnUpdate(cAI &)` | Matching | 100.00% | 48 |
| `cPreAI::~cPreAI(void)` | Matching | 100.00% | 24 |
| `cPostAI::~cPostAI(void)` | Matching | 100.00% | 24 |
| `global constructors keyed to cPreAI::~cPreAI(void)` | Matching | 100.00% | 288 |
| `cPreAI::cPreAI(int)` | Matching | 100.00% | 56 |
| `cPostAI::cPostAI(int)` | Matching | 100.00% | 56 |
| `cPreAI type_info function` | Matching | 100.00% | 80 |
| `cPostAI type_info function` | Matching | 100.00% | 80 |
| `cAI::func_00113A88` | Matching | 100.00% | 296 |
| `cAI::func_00113BB0` | Matching | 100.00% | 16 |
| `cAI::func_00113BC0` | Matching | 100.00% | 16 |
| `cAI::func_00113BD0` | Matching | 100.00% | 16 |
| `cAI::func_00113BE0` | Matching | 100.00% | 16 |
| `cEndRaceHandler::func_00113BF0(cAI &)` | Matching | 100.00% | 112 |
| `cEndRaceHandler::func_00113C60(cAI &)` | Matching | 100.00% | 136 |
| `cEndRaceHandler::func_00113CE8(cAI &)` | Matching | 100.00% | 112 |
| `cEndRaceHandler::func_00113D58(cAI &)` | Matching | 100.00% | 184 |
| `cPostAI::func_001147F8` | Matching | 100.00% | 216 |
| `cAI::func_001148D0` | Matching | 100.00% | 24 |
| `cAI::func_001148E8(int)` | Matching | 100.00% | 96 |
| `cAI::func_00114BA8` | Matching | 100.00% | 16 |
| `cAI::func_00114BB8` | Matching | 100.00% | 16 |
| `cAI::func_00114BC8` | Matching | 100.00% | 24 |
| `cAI::func_00114BE0` | Matching | 100.00% | 8 |
| `cAI::func_00114BE8` | Matching | 100.00% | 8 |
| `cAI::func_00114BF0` | Matching | 100.00% | 8 |
| `cAI::func_00114BF8` | Matching | 100.00% | 8 |
| `cPreAI::update` | Matching | 100.00% | 128 |
| `cPostAI::update` | Matching | 100.00% | 200 |

### `ai/aiworld` (descriptive)

16 matching, 2 partial, 0 not started (18 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cAIWorld::~cAIWorld(void)` | Matching | 100.00% | 24 |
| `global constructors keyed to cAIWorld::~cAIWorld(void)` | Matching | 100.00% | 128 |
| `cAIWorld::cAIWorld(int)` | Matching | 100.00% | 56 |
| `cAIWorld type_info function` | Matching | 100.00% | 80 |
| `func_00115DB8(cAIWorld*)` | Matching | 100.00% | 8 |
| `func_00115DC0(cAIWorld*)` | Matching | 100.00% | 40 |
| `func_00115DE8(cAIWorld*)` | Matching | 100.00% | 8 |
| `cAIWorld::func_00115DF0` | Matching | 100.00% | 56 |
| `func_00115FE8(cAIWorld*)` | Matching | 100.00% | 272 |
| `cAIWorld::func_001162C0` | Matching | 100.00% | 56 |
| `cAIWorld::func_001162F8` | Matching | 100.00% | 168 |
| `cAIWorld::func_001163A0` | Matching | 100.00% | 128 |
| `cAIWorld::func_00116420(int)` | Matching | 100.00% | 160 |
| `func_00116648(cAIWorld*)` | Matching | 100.00% | 8 |
| `cAIWorld::update` | Matching | 100.00% | 448 |
| `cAIWorld::writeToReplayFrame(cBxReplayFrame *)` | Matching | 100.00% | 24 |
| `cAIWorld::readFromReplayFrame(cBxReplayFrame *)` | Partial | 97.90% | 240 |
| `cAIWorld::func_001160F8(t4vect const &)` | Partial | 79.89% | 456 |

### `ai/boarder` (descriptive)

216 matching, 6 partial, 0 not started (222 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cAirMotion::~cAirMotion(void)` | Matching | 100.00% | 224 |
| `cBumpControl::~cBumpControl(void)` | Matching | 100.00% | 224 |
| `cJumpControl::~cJumpControl(void)` | Matching | 100.00% | 224 |
| `cSpinControl::~cSpinControl(void)` | Matching | 100.00% | 224 |
| `cVoidControl::~cVoidControl(void)` | Matching | 100.00% | 224 |
| `cAirPredictor::~cAirPredictor(void)` | Matching | 100.00% | 32 |
| `cBoarderCache::~cBoarderCache(void)` | Matching | 100.00% | 40 |
| `cGroundMotion::~cGroundMotion(void)` | Matching | 100.00% | 224 |
| `cStaticMotion::~cStaticMotion(void)` | Matching | 100.00% | 224 |
| `cAIUnknown5820::~cAIUnknown5820(void)` | Matching | 100.00% | 32 |
| `cCruiseControl::~cCruiseControl(void)` | Matching | 100.00% | 224 |
| `cWipeOutMotion::~cWipeOutMotion(void)` | Matching | 100.00% | 224 |
| `cBoarderHandler::~cBoarderHandler(void)` | Matching | 100.00% | 4648 |
| `cPrewindControl::~cPrewindControl(void)` | Matching | 100.00% | 224 |
| `cWipeOutControl::~cWipeOutControl(void)` | Matching | 100.00% | 224 |
| `cLandHardControl::~cLandHardControl(void)` | Matching | 100.00% | 224 |
| `cRailSlideMotion::~cRailSlideMotion(void)` | Matching | 100.00% | 224 |
| `cGate2BaseControl::~cGate2BaseControl(void)` | Matching | 100.00% | 224 |
| `cRailSlideControl::~cRailSlideControl(void)` | Matching | 100.00% | 224 |
| `cResetWaitControl::~cResetWaitControl(void)` | Matching | 100.00% | 224 |
| `cFinishLineControl::~cFinishLineControl(void)` | Matching | 100.00% | 224 |
| `cGateLaunchControl::~cGateLaunchControl(void)` | Matching | 100.00% | 224 |
| `cLandNormalControl::~cLandNormalControl(void)` | Matching | 100.00% | 224 |
| `cLessonWaitControl::~cLessonWaitControl(void)` | Matching | 100.00% | 224 |
| `cNaturalAirControl::~cNaturalAirControl(void)` | Matching | 100.00% | 224 |
| `cSitAndWaitControl::~cSitAndWaitControl(void)` | Matching | 100.00% | 224 |
| `cChangeFakieControl::~cChangeFakieControl(void)` | Matching | 100.00% | 224 |
| `cFakieCruiseControl::~cFakieCruiseControl(void)` | Matching | 100.00% | 224 |
| `cGetupFromSitControl::~cGetupFromSitControl(void)` | Matching | 100.00% | 224 |
| `cWipeOutRecoverMotion::~cWipeOutRecoverMotion(void)` | Matching | 100.00% | 224 |
| `cGateAnticipateControl::~cGateAnticipateControl(void)` | Matching | 100.00% | 224 |
| `cWipeOutRecoverControl::~cWipeOutRecoverControl(void)` | Matching | 100.00% | 224 |
| `cBoarder::~cBoarder(void)` | Matching | 100.00% | 136 |
| `global constructors keyed to cBoarder::cBoarder(void)` | Matching | 100.00% | 288 |
| `cBoarderState::cBoarderState(void)` | Matching | 100.00% | 184 |
| `cBoarderHandler::cBoarderHandler(int, short)` | Matching | 100.00% | 4864 |
| `cBoarder::cBoarder(void)` | Matching | 100.00% | 360 |
| `cAirMotion type_info function` | Matching | 100.00% | 96 |
| `cBumpControl type_info function` | Matching | 100.00% | 96 |
| `cJumpControl type_info function` | Matching | 100.00% | 88 |
| `cSpinControl type_info function` | Matching | 100.00% | 96 |
| `cVoidControl type_info function` | Matching | 100.00% | 88 |
| `cBoarderCache type_info function` | Matching | 100.00% | 64 |
| `cBoarderState type_info function` | Matching | 100.00% | 80 |
| `cGroundMotion type_info function` | Matching | 100.00% | 96 |
| `cStaticMotion type_info function` | Matching | 100.00% | 88 |
| `cCruiseControl type_info function` | Matching | 100.00% | 96 |
| `cAirMotionState type_info function` | Matching | 100.00% | 120 |
| `cBoarderHandler type_info function` | Matching | 100.00% | 328 |
| `cPrewindControl type_info function` | Matching | 100.00% | 96 |
| `cWipeOutControl type_info function` | Matching | 100.00% | 88 |
| `cLandHardControl type_info function` | Matching | 100.00% | 88 |
| `cRailSlideMotion type_info function` | Matching | 100.00% | 96 |
| `cBumpControlState type_info function` | Matching | 100.00% | 120 |
| `cGate2BaseControl type_info function` | Matching | 100.00% | 88 |
| `cRailSlideControl type_info function` | Matching | 100.00% | 96 |
| `cResetWaitControl type_info function` | Matching | 100.00% | 96 |
| `cSpinControlState type_info function` | Matching | 100.00% | 120 |
| `cFinishLineControl type_info function` | Matching | 100.00% | 96 |
| `cGateLaunchControl type_info function` | Matching | 100.00% | 88 |
| `cGroundMotionState type_info function` | Matching | 100.00% | 120 |
| `cLandNormalControl type_info function` | Matching | 100.00% | 96 |
| `cLessonWaitControl type_info function` | Matching | 100.00% | 96 |
| `cNaturalAirControl type_info function` | Matching | 100.00% | 96 |
| `cSitAndWaitControl type_info function` | Matching | 100.00% | 88 |
| `cChangeFakieControl type_info function` | Matching | 100.00% | 88 |
| `cCruiseControlState type_info function` | Matching | 100.00% | 120 |
| `cFakieCruiseControl type_info function` | Matching | 100.00% | 88 |
| `cReplayRecordHeader type_info function` | Matching | 100.00% | 64 |
| `cWipeoutMotionState type_info function` | Matching | 100.00% | 120 |
| `cGetupFromSitControl type_info function` | Matching | 100.00% | 88 |
| `cPrewindControlState type_info function` | Matching | 100.00% | 120 |
| `cRailSlideMotionState type_info function` | Matching | 100.00% | 120 |
| `cWipeOutRecoverMotion type_info function` | Matching | 100.00% | 96 |
| `cGateAnticipateControl type_info function` | Matching | 100.00% | 96 |
| `cRailSlideControlState type_info function` | Matching | 100.00% | 120 |
| `cResetWaitControlState type_info function` | Matching | 100.00% | 120 |
| `cWipeOutRecoverControl type_info function` | Matching | 100.00% | 88 |
| `cFinishLineControlState type_info function` | Matching | 100.00% | 120 |
| `cLandNormalControlState type_info function` | Matching | 100.00% | 120 |
| `cLessonWaitControlState type_info function` | Matching | 100.00% | 120 |
| `cNaturalAirControlState type_info function` | Matching | 100.00% | 120 |
| `cWipeOutRecoverMotionState type_info function` | Matching | 100.00% | 120 |
| `cGateAnticipateControlState type_info function` | Matching | 100.00% | 120 |
| `cBoarder type_info function` | Matching | 100.00% | 96 |
| `cBoarder::func_00116A18(int)` | Matching | 100.00% | 80 |
| `cBoarder::func_00116A68(int, tAIUnknownEntry *)` | Matching | 100.00% | 32 |
| `cBoarder::func_00116A88(int)` | Matching | 100.00% | 48 |
| `cBoarder::func_001170D0` | Matching | 100.00% | 160 |
| `cBoarder::func_00117170` | Matching | 100.00% | 16 |
| `cBoarder::func_00117180` | Matching | 100.00% | 16 |
| `cBoarder::func_00117190` | Matching | 100.00% | 8 |
| `cBoarder::func_00118068(cEventPath *, cAIPath *)` | Matching | 100.00% | 40 |
| `cBoarder::func_00118090` | Matching | 100.00% | 520 |
| `cBoarder::func_00118298` | Matching | 100.00% | 888 |
| `cBoarder::func_00118610(int)` | Matching | 100.00% | 544 |
| `cBoarder::func_00118830(int)` | Matching | 100.00% | 984 |
| `cBoarder::func_00118C08(float)` | Matching | 100.00% | 776 |
| `func_00119218(void*)` | Matching | 100.00% | 8 |
| `cBoarder::func_00119BE0(float, float)` | Matching | 100.00% | 176 |
| `cBoarder::func_00119C90(float, float, int)` | Matching | 100.00% | 160 |
| `cBoarder::func_00119D30(float, float, int)` | Matching | 100.00% | 752 |
| `cBoarder::func_0011A020(float, float, int)` | Matching | 100.00% | 120 |
| `cBoarder::func_0011A098(t4Matrix const &)` | Matching | 100.00% | 688 |
| `cBoarder::func_0011A348(tPathEventNode *)` | Matching | 100.00% | 1104 |
| `cBoarder::func_0011A798(t4Vector const &, t4Vector const &, t4Vector const &)` | Matching | 100.00% | 8 |
| `cBoarder::func_0011A7A0(float)` | Matching | 100.00% | 8 |
| `cBoarder::func_0011A7A8` | Matching | 100.00% | 8 |
| `cBoarder::func_0011A7B0` | Matching | 100.00% | 32 |
| `cBoarder::func_0011A7D0(int)` | Matching | 100.00% | 112 |
| `cBoarder::func_0011A840(int)` | Matching | 100.00% | 1896 |
| `cBoarder::func_0011AFA8` | Matching | 100.00% | 64 |
| `cBoarder::func_0011AFE8` | Matching | 100.00% | 48 |
| `cBoarder::func_0011B018(float)` | Matching | 100.00% | 480 |
| `cBoarder::func_0011B1F8` | Matching | 100.00% | 336 |
| `cBoarderHandler::func_0011C648(int)` | Matching | 100.00% | 104 |
| `cBoarderHandler::func_0011C6B0(int)` | Matching | 100.00% | 96 |
| `cBoarderHandler::func_0011C710(int)` | Matching | 100.00% | 96 |
| `cBoarderHandler::func_0011C770` | Matching | 100.00% | 104 |
| `cBoarderHandler::func_0011C7D8(int)` | Matching | 100.00% | 104 |
| `cBoarderHandler::func_0011C840(int)` | Matching | 100.00% | 168 |
| `cBoarderHandler::func_0011C8E8(int)` | Matching | 100.00% | 184 |
| `cBoarderHandler::func_0011C9A0(tControlCmd const &)` | Matching | 100.00% | 232 |
| `cBoarder::func_0011CA88` | Matching | 100.00% | 56 |
| `cBoarder::func_0011CAC0` | Matching | 100.00% | 40 |
| `cBoarder::func_0011CAE8(t4Vector const &, t4Vector const &, int, float, float)` | Matching | 100.00% | 1288 |
| `cBoarder::func_0011CFF0(float)` | Matching | 100.00% | 72 |
| `cBoarder::func_0011D038(bool, bool)` | Matching | 100.00% | 816 |
| `cBoarder::func_0011D368` | Matching | 100.00% | 112 |
| `cBoarder::func_0011D3D8` | Matching | 100.00% | 96 |
| `cBoarder::func_0011D438` | Matching | 100.00% | 176 |
| `cBoarder::func_0011D7B0` | Matching | 100.00% | 128 |
| `cBoarder::func_0011D830(tAIUnknownWipeOut const &)` | Matching | 100.00% | 360 |
| `cBoarder::func_0011D998` | Matching | 100.00% | 72 |
| `cBoarder::func_0011D9E0` | Matching | 100.00% | 96 |
| `cBoarder::func_0011DA40` | Matching | 100.00% | 192 |
| `cBoarder::func_0011DB00(t4Vector &, float &)` | Matching | 100.00% | 2824 |
| `cBoarder::func_0011E608(int)` | Matching | 100.00% | 88 |
| `cBoarder::func_0011E660(float)` | Matching | 100.00% | 152 |
| `cBoarder::func_0011E6F8(int)` | Matching | 100.00% | 424 |
| `cBoarder::func_0011E8A0(float)` | Matching | 100.00% | 112 |
| `cBoarder::func_0011E910(float)` | Matching | 100.00% | 32 |
| `cBoarder::func_0011E930(float)` | Matching | 100.00% | 40 |
| `cBoarder::func_0011E958(float)` | Matching | 100.00% | 48 |
| `cBoarder::func_0011E988` | Matching | 100.00% | 24 |
| `cBoarder::func_0011E9A0` | Matching | 100.00% | 56 |
| `cBoarder::func_0011E9D8` | Matching | 100.00% | 40 |
| `cBoarder::func_0011EA00` | Matching | 100.00% | 32 |
| `cBoarder::func_0011EA20` | Matching | 100.00% | 8 |
| `cBoarder::func_0011EA28` | Matching | 100.00% | 72 |
| `cBoarder::func_0011EA70(cBoarder *)` | Matching | 100.00% | 136 |
| `cBoarder::func_0011EAF8(cBoarder *)` | Matching | 100.00% | 256 |
| `cBoarder::func_0011EBF8(cBoarder *)` | Matching | 100.00% | 256 |
| `cBoarder::func_0011ECF8(cBoarder *)` | Matching | 100.00% | 520 |
| `cBoarder::func_0011EF00(int)` | Matching | 100.00% | 216 |
| `cBoarder::func_0011EFD8` | Matching | 100.00% | 120 |
| `cBoarder::func_0011F050(cBoarder *)` | Matching | 100.00% | 200 |
| `cBoarder::func_0011F118` | Matching | 100.00% | 392 |
| `cBoarder::func_0011F2A0` | Matching | 100.00% | 176 |
| `cBoarder::func_0011F350` | Matching | 100.00% | 104 |
| `cBoarder::func_0011F3B8(int, float)` | Matching | 100.00% | 64 |
| `cBoarder::func_0011F3F8(int)` | Matching | 100.00% | 56 |
| `cBoarder::func_0011F430` | Matching | 100.00% | 16 |
| `cBoarder::func_0011F440(int)` | Matching | 100.00% | 40 |
| `cBoarder::func_0011F468` | Matching | 100.00% | 32 |
| `cBoarder::func_0011F488` | Matching | 100.00% | 96 |
| `cBoarder::func_0011F608(int)` | Matching | 100.00% | 8 |
| `cBoarder::func_0011F610(int)` | Matching | 100.00% | 8 |
| `cBoarder::func_00122CE0(int)` | Matching | 100.00% | 32 |
| `cBoarder::func_00122D00(float, float, unsigned char)` | Matching | 100.00% | 56 |
| `cBoarder::func_00122D38` | Matching | 100.00% | 8 |
| `cBoarder::func_00122D40(int)` | Matching | 100.00% | 8 |
| `cBoarder::func_00122D48` | Matching | 100.00% | 8 |
| `cBoarder::func_00122D50(int)` | Matching | 100.00% | 8 |
| `cBoarder::func_00122D58` | Matching | 100.00% | 8 |
| `func_00122D60()` | Matching | 100.00% | 8 |
| `func_00122D68()` | Matching | 100.00% | 8 |
| `func_00122D70()` | Matching | 100.00% | 8 |
| `func_00122D78()` | Matching | 100.00% | 8 |
| `cBoarder::func_00122D80(float)` | Matching | 100.00% | 8 |
| `func_00122D88()` | Matching | 100.00% | 8 |
| `cBoarder::func_00122D90(int)` | Matching | 100.00% | 8 |
| `cBoarder::func_00122D98(t4Vector const &)` | Matching | 100.00% | 120 |
| `cBoarder::func_00122E10` | Matching | 100.00% | 8 |
| `cBoarder::func_00122E18(int)` | Matching | 100.00% | 8 |
| `cBoarder::func_00122E20` | Matching | 100.00% | 16 |
| `cBoarder::func_00122E30` | Matching | 100.00% | 8 |
| `cBoarder::func_00122E38` | Matching | 100.00% | 8 |
| `cBoarder::func_00122E40` | Matching | 100.00% | 8 |
| `cBoarder::func_00122E48` | Matching | 100.00% | 8 |
| `cBoarder::func_00122E50(tComputerInput *)` | Matching | 100.00% | 8 |
| `cBoarder::func_00122E58` | Matching | 100.00% | 16 |
| `cBoarder::func_00122E68` | Matching | 100.00% | 16 |
| `cBoarder::func_00122E78` | Matching | 100.00% | 24 |
| `cBoarder::func_00122E90` | Matching | 100.00% | 8 |
| `cBoarder::func_00122E98` | Matching | 100.00% | 16 |
| `cBoarder::func_00122EA8` | Matching | 100.00% | 8 |
| `func_00122FC8()` | Matching | 100.00% | 8 |
| `func_00122FD0()` | Matching | 100.00% | 8 |
| `func_00122FD8()` | Matching | 100.00% | 8 |
| `func_00122FE0()` | Matching | 100.00% | 8 |
| `func_00122FE8()` | Matching | 100.00% | 8 |
| `func_00122FF0()` | Matching | 100.00% | 8 |
| `cAIUnknown79C::func_00123060(int, int)` | Matching | 100.00% | 56 |
| `cBroadPhaseBox::func_00123098(t4vect *)` | Matching | 100.00% | 8 |
| `tBoarderValue::func_001230E0(float)` | Matching | 100.00% | 16 |
| `func_001230F0(tquat const &, tquat const &)` | Matching | 100.00% | 208 |
| `tquat::func_001231C0(float, float, float, float)` | Matching | 100.00% | 24 |
| `func_001231D8(const t4Vector&, float)` | Matching | 100.00% | 48 |
| `func_00123208(const t3vect&, float)` | Matching | 100.00% | 48 |
| `func_00123238(void*)` | Matching | 100.00% | 64 |
| `cBoarderHandler::func_0017DF00` | Matching | 100.00% | 8 |
| `cBoarderHandler::readFromReplayFrame(cBxReplayFrame *)` | Matching | 100.00% | 424 |
| `cBoarderHandler::update` | Matching | 100.00% | 8 |
| `cBoarder::update` | Matching | 100.00% | 2952 |
| `cBoarderHandler::writeToReplayFrame(cBxReplayFrame *)` | Matching | 100.00% | 416 |
| `cBoarder::func_00118F10(float)` | Partial | 99.28% | 776 |
| `cBoarder::func_00119220(float, int)` | Partial | 98.40% | 2496 |
| `cBoarder::func_0011D4E8` | Partial | 97.24% | 712 |
| `cBoarder::func_00116AB8` | Partial | 97.02% | 1560 |
| `cWipeOutMotion type_info function` | Partial | 95.21% | 96 |
| `func_00122C38(void*, const tAIUnknownMotion*, tAIUnknownMotion*)` | Partial | 60.36% | 168 |

### `ai/boarderrender` (descriptive)

40 matching, 1 partial, 6 not started (47 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cAIUnknown3E0::~cAIUnknown3E0(void)` | Matching | 100.00% | 104 |
| `cBoarderRender::~cBoarderRender(void)` | Matching | 100.00% | 304 |
| `global constructors keyed to cAIUnknown3E0Part8020::func_00132648(cBoarder *)` | Matching | 100.00% | 168 |
| `cAIUnknown3E4::cAIUnknown3E4(void)` | Matching | 100.00% | 136 |
| `cAIUnknown3E8::cAIUnknown3E8(void)` | Matching | 100.00% | 328 |
| `cBoarderRender::cBoarderRender(int)` | Matching | 100.00% | 848 |
| `cBoarderRender type_info function` | Matching | 100.00% | 88 |
| `cAIUnknown3E0Part8020::func_00132648(cBoarder *)` | Matching | 100.00% | 2912 |
| `cAIUnknown3E0Part8020::func_001331A8` | Matching | 100.00% | 536 |
| `cAIUnknown3E0Part8020::func_001333C0(int)` | Matching | 100.00% | 1096 |
| `cAIUnknown3E4::func_00133890` | Matching | 100.00% | 176 |
| `cAIUnknown3E4::func_00133940(cBoarder *)` | Matching | 100.00% | 736 |
| `cAIUnknown3E4::func_00133C20` | Matching | 100.00% | 1640 |
| `cAIUnknown3E8::func_001343D0(cBoarder *)` | Matching | 100.00% | 1120 |
| `cAIUnknown3E8::func_00134830` | Matching | 100.00% | 2192 |
| `cAIUnknown3E0::func_001350C0(cBoarder *)` | Matching | 100.00% | 176 |
| `cAIUnknown3E0::func_00135170` | Matching | 100.00% | 144 |
| `cAIUnknown3E0::func_00135200` | Matching | 100.00% | 88 |
| `cAIUnknown3E0::func_00135258(cBoarder *, t4Vector const &, t4Vector const &, t4Vector const &)` | Matching | 100.00% | 16 |
| `cAIUnknown3E0::func_00135268(cBoarder *, float)` | Matching | 100.00% | 16 |
| `cBoarderRender::func_00135EB8` | Matching | 100.00% | 656 |
| `cBoarderRender::func_00136148` | Matching | 100.00% | 552 |
| `cBoarderRender::func_00136370` | Matching | 100.00% | 352 |
| `cBoarderHandler::func_001364D0` | Matching | 100.00% | 1912 |
| `cBoarderRender::func_00136C48(tBoarderRenderMatrix *)` | Matching | 100.00% | 496 |
| `cBoarderRender::func_00136E38(tBoarderRenderMatrix *)` | Matching | 100.00% | 56 |
| `cBoarderHandler::func_00136E70(t4Vector const &, t4Vector const &, t4Vector const &)` | Matching | 100.00% | 32 |
| `cBoarderHandler::func_00136E90(float)` | Matching | 100.00% | 16 |
| `func_00136EA0(cBoarderHandler*)` | Matching | 100.00% | 64 |
| `cBoarderHandler::func_00136FF0(int)` | Matching | 100.00% | 16 |
| `cBoarderHandler::func_00137000(int)` | Matching | 100.00% | 16 |
| `cBoarderHandler::func_00137010` | Matching | 100.00% | 8 |
| `cBoarderHandler::func_00137018` | Matching | 100.00% | 8 |
| `cBoarderHandler::func_00137020` | Matching | 100.00% | 32 |
| `func_00137098()` | Matching | 100.00% | 8 |
| `func_001370A0()` | Matching | 100.00% | 8 |
| `func_001370A8()` | Matching | 100.00% | 8 |
| `func_001370B0()` | Matching | 100.00% | 8 |
| `func_001370B8()` | Matching | 100.00% | 8 |
| `func_001370C0()` | Matching | 100.00% | 8 |
| `cBoarderRender::update` | Partial | 99.99% | 1984 |

### `ai/cmpturn`

8 matching, 0 partial, 0 not started (8 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `global constructors keyed to cComputer::calcTilt(t4vect const &)` | Matching | 100.00% | 128 |
| `cComputer::attackTargetCruise(tComputerInput *)` | Matching | 100.00% | 936 |
| `cComputer::avoidTargetCruise(tComputerInput *)` | Matching | 100.00% | 928 |
| `cComputer::calcTilt(t4vect const &)` | Matching | 100.00% | 280 |
| `cComputer::calcTurn(t4vect const &)` | Matching | 100.00% | 720 |
| `cComputer::followPathCruise(tComputerInput *)` | Matching | 100.00% | 656 |
| `func_001381E0` | Matching (inline copy) | 100.00% | 48 |
| `cComputer::jumpSetupCruise(tComputerInput *)` | Matching | 100.00% | 448 |

### `ai/computer`

40 matching, 0 partial, 2 not started (42 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cComputer::~cComputer(void)` | Matching | 100.00% | 304 |
| `global constructors keyed to cComputer::cComputer(int, int)` | Matching | 100.00% | 128 |
| `cComputer::cComputer(int, int)` | Matching | 100.00% | 416 |
| `cComputerState type_info function` | Matching | 100.00% | 120 |
| `cComputer type_info function` | Matching | 100.00% | 96 |
| `cComputer::func_00116AB8` | Matching | 100.00% | 40 |
| `cComputer::func_00122E20` | Matching | 100.00% | 88 |
| `cComputer::func_00122E50(tComputerInput *)` | Matching | 100.00% | 368 |
| `cComputer::func_001383B0` | Matching | 100.00% | 136 |
| `cComputer::func_00138628(tComputerInput *)` | Matching | 100.00% | 448 |
| `cComputer::func_001387E8(tComputerInput *)` | Matching | 100.00% | 472 |
| `cComputer::func_001389C0(tComputerInput *)` | Matching | 100.00% | 8 |
| `cComputer::func_001389C8(tComputerInput *)` | Matching | 100.00% | 248 |
| `cComputer::func_00138AC0(tComputerInput *)` | Matching | 100.00% | 160 |
| `cComputer::func_00138B60(tComputerInput *)` | Matching | 100.00% | 88 |
| `cComputer::func_00138BB8(tComputerInput *)` | Matching | 100.00% | 424 |
| `cComputer::func_00138D60(tComputerInput *)` | Matching | 100.00% | 1200 |
| `cComputer::func_00139210` | Matching | 100.00% | 152 |
| `cComputer::func_001392A8(float *, int *, int *, int *)` | Matching | 100.00% | 312 |
| `cComputer::func_001393E0(float *, int *)` | Matching | 100.00% | 256 |
| `cComputer::func_001394E0(int *)` | Matching | 100.00% | 488 |
| `cComputer::func_001396C8(int *)` | Matching | 100.00% | 608 |
| `cComputer::func_00139928(int)` | Matching | 100.00% | 128 |
| `cComputer::func_001399A8` | Matching | 100.00% | 136 |
| `cComputer::func_00139A30` | Matching | 100.00% | 136 |
| `cComputer::func_00139AB8` | Matching | 100.00% | 672 |
| `cComputer::func_00139D58(int, int)` | Matching | 100.00% | 520 |
| `cComputer::func_00139F60(tComputerInput *)` | Matching | 100.00% | 200 |
| `cComputer::func_0013A028(tComputerInput *)` | Matching | 100.00% | 200 |
| `cComputer::func_0013A0F0` | Matching | 100.00% | 304 |
| `cComputer::func_0013A220` | Matching | 100.00% | 144 |
| `cComputer::func_0013A2B0` | Matching | 100.00% | 432 |
| `cComputer::func_0013A5A0(int)` | Matching | 100.00% | 40 |
| `func_0013A768()` | Matching | 100.00% | 8 |
| `func_0013A770()` | Matching | 100.00% | 8 |
| `func_0013A778()` | Matching | 100.00% | 8 |
| `func_0013A780()` | Matching | 100.00% | 8 |
| `func_0013A788` | Matching (inline copy) | 100.00% | 64 |
| `cComputer::readFromReplayFrame(cBxReplayFrame *)` | Matching | 100.00% | 104 |
| `cComputer::writeToReplayFrame(cBxReplayFrame *)` | Matching | 100.00% | 88 |

### `ai/player`

27 matching, 1 partial, 2 not started (30 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cPlayer::~cPlayer(void)` | Matching | 100.00% | 464 |
| `global constructors keyed to cPlayer::cPlayer(int, int)` | Matching | 100.00% | 168 |
| `cPlayer::cPlayer(int, int)` | Matching | 100.00% | 584 |
| `cPlayerState type_info function` | Matching | 100.00% | 120 |
| `cPlayer type_info function` | Matching | 100.00% | 96 |
| `cPlayer::func_0011A798(t4Vector const &, t4Vector const &, t4Vector const &)` | Matching | 100.00% | 144 |
| `cPlayer::func_0011A7A0(float)` | Matching | 100.00% | 64 |
| `cPlayer::func_00122D68` | Matching | 100.00% | 32 |
| `cPlayer::func_00122D70` | Matching | 100.00% | 32 |
| `cPlayer::func_00122D80(float)` | Matching | 100.00% | 56 |
| `cPlayer::func_00122D88(float)` | Matching | 100.00% | 56 |
| `cPlayer::func_00122D90(int)` | Matching | 100.00% | 32 |
| `cPlayer::func_00152770(cInput *)` | Matching | 100.00% | 2496 |
| `cPlayer::func_00153130` | Matching | 100.00% | 240 |
| `cPlayer::func_00153220(int, float)` | Matching | 100.00% | 160 |
| `cPlayer::func_00153538(int)` | Matching | 100.00% | 32 |
| `cPlayer::func_00153558(int)` | Matching | 100.00% | 56 |
| `cPlayer::func_00153660` | Matching | 100.00% | 8 |
| `func_001536C8()` | Matching | 100.00% | 8 |
| `func_001536D0()` | Matching | 100.00% | 8 |
| `func_001536D8()` | Matching | 100.00% | 8 |
| `func_001536E0()` | Matching | 100.00% | 8 |
| `func_001536E8()` | Matching | 100.00% | 8 |
| `func_001536F0()` | Matching | 100.00% | 8 |
| `cPlayer::readFromReplayFrame(cBxReplayFrame *)` | Matching | 100.00% | 64 |
| `cPlayer::update` | Matching | 100.00% | 104 |
| `cPlayer::writeToReplayFrame(cBxReplayFrame *)` | Matching | 100.00% | 88 |
| `cPlayer::func_00122E50(tComputerInput *)` | Partial | 99.85% | 5408 |

### `bx/appman`

8 matching, 1 partial, 2 not started (11 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cAppMan::OnVBlankEnd` | Matching | 100.00% | 360 |
| `cAppMan::Run(int, char **)` | Matching | 100.00% | 328 |
| `cAppMan::cAppMan(cExecutionMan *)` | Matching | 100.00% | 64 |
| `cAppMan::func_0017C6B8(cLoadModule *)` | Matching | 100.00% | 48 |
| `cAppMan::func_0017C908` | Matching | 100.00% | 144 |
| `cAppMan::func_0017C998` | Matching | 100.00% | 64 |
| `cAppMan::func_0017CB40` | Matching | 100.00% | 96 |
| `func_0017CBC8` | Matching | 100.00% | 64 |
| `cAppMan::RunModule` | Partial | 26.43% | 544 |

### `bx/asyncbigfile` (descriptive)

48 matching, 1 partial, 0 not started (49 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cAsyncBigFile::~cAsyncBigFile(void)` | Matching | 100.00% | 152 |
| `cMemoryBigFile::~cMemoryBigFile(void)` | Matching | 100.00% | 72 |
| `cUnknown23BB70::~cUnknown23BB70(void)` | Matching | 100.00% | 80 |
| `cAsyncBigFile::cAsyncBigFile(void)` | Matching | 100.00% | 128 |
| `cMemoryBigFile::cMemoryBigFile(void)` | Matching | 100.00% | 56 |
| `cUnknown23BB70::cUnknown23BB70(void)` | Matching | 100.00% | 40 |
| `cAsyncBigFile type_info function` | Matching | 100.00% | 64 |
| `cMemoryBigFile type_info function` | Matching | 100.00% | 80 |
| `cUnknown23BB70::func_0023BBE8` | Matching | 100.00% | 64 |
| `cUnknown23BB70::func_0023BC28(char const *, int)` | Matching | 100.00% | 152 |
| `cUnknown23BB70::func_0023BCC0` | Matching | 100.00% | 80 |
| `func_0023BE28()` | Matching | 100.00% | 24 |
| `func_0023BE40(int, int, cAsyncBigFile*)` | Matching | 100.00% | 72 |
| `func_0023BE88(int, int, cAsyncBigFile*)` | Matching | 100.00% | 8 |
| `cAsyncBigFile::func_0023BE90(char const *, int)` | Matching | 100.00% | 8 |
| `cMemoryBigFile::func_0023BE90(char const *, int)` | Matching | 100.00% | 48 |
| `cAsyncBigFile::func_0023BE98(char const *, int)` | Matching | 100.00% | 8 |
| `cAsyncBigFile::func_0023BEA0` | Matching | 100.00% | 8 |
| `cMemoryBigFile::func_0023BEA0` | Matching | 100.00% | 56 |
| `cAsyncBigFile::func_0023BEA8` | Matching | 100.00% | 8 |
| `func_0023BEB0(int)` | Matching | 100.00% | 104 |
| `func_0023BF18(int, void*, int)` | Matching | 100.00% | 248 |
| `cAsyncBigFile::func_0023C010(char const *, int)` | Matching | 100.00% | 64 |
| `cAsyncBigFile::func_0023C050(tBigFileRequest *)` | Matching | 100.00% | 56 |
| `cAsyncBigFile::func_0023C088` | Matching | 100.00% | 264 |
| `cMemoryBigFile::func_0023C088` | Matching | 100.00% | 8 |
| `cAsyncBigFile::func_0023C190(char *, char const *)` | Matching | 100.00% | 64 |
| `cMemoryBigFile::func_0023C190(char *, char const *)` | Matching | 100.00% | 32 |
| `cAsyncBigFile::func_0023C1D0` | Matching | 100.00% | 64 |
| `cAsyncBigFile::func_0023C370(int)` | Matching | 100.00% | 40 |
| `cMemoryBigFile::func_0023C370(int)` | Matching | 100.00% | 8 |
| `cAsyncBigFile::func_0023C398(int, int)` | Matching | 100.00% | 552 |
| `cMemoryBigFile::func_0023C398(int, int)` | Matching | 100.00% | 568 |
| `cAsyncBigFile::func_0023C5C0(int, int, char const *)` | Matching | 100.00% | 520 |
| `cMemoryBigFile::func_0023C5C0(int, int, char const *)` | Matching | 100.00% | 568 |
| `cAsyncBigFile::func_0023C7C8(int)` | Matching | 100.00% | 80 |
| `cAsyncBigFile::func_0023C818(int, void *)` | Matching | 100.00% | 184 |
| `cAsyncBigFile::func_0023C8D0(int)` | Matching | 100.00% | 256 |
| `cMemoryBigFile::func_0023C8D0(int)` | Matching | 100.00% | 152 |
| `cAsyncBigFile::func_0023D040` | Matching | 100.00% | 16 |
| `cAsyncBigFile::func_0023D050` | Matching | 100.00% | 8 |
| `cAsyncBigFile::func_0023D058` | Matching | 100.00% | 8 |
| `cAsyncBigFile::func_0023D060` | Matching | 100.00% | 16 |
| `cAsyncBigFile::func_0023D070` | Matching | 100.00% | 8 |
| `cAsyncBigFile::func_0023D078` | Matching | 100.00% | 8 |
| `cAsyncBigFile::func_0023D080` | Matching | 100.00% | 8 |
| `func_0023D0C8(void*)` | Matching (inline copy) | 100.00% | 64 |
| `func_0023D108(void*)` | Matching (inline copy) | 100.00% | 64 |
| `cAsyncBigFile::func_0023C210(char const *, int, int, int)` | Partial | 99.86% | 352 |

### `bx/blockman`

5 matching, 0 partial, 2 not started (7 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `MemPool_Alloc` | Matching | 100.00% | 112 |
| `cBlockMan::cBlockMan(void)` | Matching | 100.00% | 24 |
| `cBlockMan::func_0023D368` | Matching | 100.00% | 72 |
| `func_0023D420` | Matching | 100.00% | 40 |
| `cBlockMan::init(int, tBlockPoolDesc const *)` | Matching | 100.00% | 520 |

### `bx/bxobjnode` (descriptive)

70 matching, 0 partial, 0 not started (70 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cBxObjNode::~cBxObjNode(void)` | Matching | 100.00% | 104 |
| `cBxSortObjNode::~cBxSortObjNode(void)` | Matching | 100.00% | 24 |
| `cBxTypeObjNode::~cBxTypeObjNode(void)` | Matching | 100.00% | 24 |
| `cBucketMan::tBucketHeader::~tBucketHeader(void)` | Matching | 100.00% | 120 |
| `global constructors keyed to gBucketMan` | Matching | 100.00% | 16 |
| `cBucketMan::cBucketMan(void)` | Matching | 100.00% | 16 |
| `cBxObjNode::cBxObjNode(void)` | Matching | 100.00% | 32 |
| `cBxObjNode::cBxObjNode(int)` | Matching | 100.00% | 72 |
| `cBxObjNode::cBxObjNode(int, cBxReplayFrame *)` | Matching | 100.00% | 72 |
| `cBxSortObjNode::cBxSortObjNode(int, cBxReplayFrame *)` | Matching | 100.00% | 80 |
| `cBxSortObjNode::cBxSortObjNode(int, int)` | Matching | 100.00% | 152 |
| `cBxTypeObjNode::cBxTypeObjNode(void)` | Matching | 100.00% | 32 |
| `cBxTypeObjNode::cBxTypeObjNode(int, cBxReplayFrame *)` | Matching | 100.00% | 80 |
| `cBxTypeObjNode::cBxTypeObjNode(int, int)` | Matching | 100.00% | 72 |
| `cBxObjNode type_info function` | Matching | 100.00% | 64 |
| `cBxSortObjNode type_info function` | Matching | 100.00% | 96 |
| `cBxTypeObjNode type_info function` | Matching | 100.00% | 96 |
| `cBxSortObjNodeState type_info function` | Matching | 100.00% | 120 |
| `cBxTypeObjNodeState type_info function` | Matching | 100.00% | 80 |
| `cBucketMan::add(cBxObjNode *, int)` | Matching | 100.00% | 96 |
| `cBucketMan::addfirst(int)` | Matching | 100.00% | 40 |
| `cBucketMan::addnext(cBxObjNode *, int)` | Matching | 100.00% | 40 |
| `cBxObjNode::compare(cBxObjNode *) const` | Matching | 100.00% | 8 |
| `cBxSortObjNode::compare(cBxObjNode *) const` | Matching | 100.00% | 64 |
| `cBxObjNode::equal(cBxObjNode *) const` | Matching | 100.00% | 8 |
| `cBxSortObjNode::equal(cBxObjNode *) const` | Matching | 100.00% | 64 |
| `cBucketMan::first(int)` | Matching | 100.00% | 40 |
| `func_0017D1C8(cControllerNode&)` | Matching | 100.00% | 8 |
| `func_0017D1D0(void*)` | Matching | 100.00% | 8 |
| `cBxReplayFrame::func_0017D260` | Matching | 100.00% | 64 |
| `cBxReplayFrame::func_0017D2A0` | Matching | 100.00% | 64 |
| `cBucketMan::func_0017D740(cBxObjNode *, int)` | Matching | 100.00% | 72 |
| `cBucketMan::func_0017D788(int, int)` | Matching | 100.00% | 216 |
| `cBucketMan::func_0017D9D8(int)` | Matching | 100.00% | 120 |
| `cBucketMan::func_0017DB00(int, int)` | Matching | 100.00% | 264 |
| `cBxTypeObjNode::func_0017DD78` | Matching | 100.00% | 16 |
| `cBxTypeObjNode::func_0017DD88(int)` | Matching | 100.00% | 16 |
| `cBxTypeObjNode::func_0017DD98` | Matching | 100.00% | 8 |
| `cBxTypeObjNode::func_0017DDA0` | Matching | 100.00% | 16 |
| `cBxObjNode::func_0017DF00` | Matching | 100.00% | 8 |
| `cBxSortObjNode::func_0017DF00` | Matching | 100.00% | 8 |
| `cBxTypeObjNode::func_0017DF00` | Matching | 100.00% | 8 |
| `func_0017DF70(void*)` | Matching | 100.00% | 64 |
| `func_0017DFB0(void*)` | Matching | 100.00% | 64 |
| `func_0017E0B8` | Matching | 100.00% | 64 |
| `cBxObjNode::getSectionId` | Matching | 100.00% | 8 |
| `cBxSortObjNode::getSectionId` | Matching | 100.00% | 8 |
| `cBxObjNode::getSortIndex(void) const` | Matching | 100.00% | 8 |
| `cBxSortObjNode::getSortIndex(void) const` | Matching | 100.00% | 8 |
| `cBucketMan::init(int)` | Matching | 100.00% | 336 |
| `cBxSortObjNode::init` | Matching | 100.00% | 24 |
| `cBucketMan::last(int)` | Matching | 100.00% | 40 |
| `cBucketMan::mergeBucket(int)` | Matching | 100.00% | 408 |
| `cBxSortObjNode::nextNoSortIndex` | Matching | 100.00% | 24 |
| `cBxSortObjNode::nextSortIndex` | Matching | 100.00% | 24 |
| `cBucketMan::next(cBxObjNode *, int)` | Matching | 100.00% | 40 |
| `cBucketMan::prev(cBxObjNode *, int)` | Matching | 100.00% | 40 |
| `cBucketMan::purgeBucket(int)` | Matching | 100.00% | 144 |
| `cBucketMan::purge` | Matching | 100.00% | 168 |
| `cBxObjNode::readFromReplayFrame(cBxReplayFrame *)` | Matching | 100.00% | 8 |
| `cBucketMan::remove(cBxObjNode *)` | Matching | 100.00% | 48 |
| `cBucketMan::setsortflag(int)` | Matching | 100.00% | 32 |
| `cBucketMan::unlink(cBxObjNode *)` | Matching | 100.00% | 48 |
| `cBucketMan::updateBucket(int)` | Matching | 100.00% | 136 |
| `cBxObjNode::update` | Matching | 100.00% | 8 |
| `cBxSortObjNode::update` | Matching | 100.00% | 8 |
| `cBxTypeObjNode::update` | Matching | 100.00% | 8 |
| `cBxObjNode::writeToReplayFrame(cBxReplayFrame *)` | Matching | 100.00% | 8 |
| `cBxSortObjNode::writeToReplayFrame(cBxReplayFrame *)` | Matching | 100.00% | 88 |
| `cBxTypeObjNode::writeToReplayFrame(cBxReplayFrame *)` | Matching | 100.00% | 48 |

### `bx/bxutil`

10 matching, 0 partial, 0 not started (10 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `AIfrand(float, float)` | Matching | 100.00% | 104 |
| `AIrangernd(float, float)` | Matching | 100.00% | 80 |
| `BXrand()` | Matching | 100.00% | 32 |
| `BXsrand(unsigned int)` | Matching | 100.00% | 16 |
| `global constructors keyed to BXsrand(unsigned int)` | Matching | 100.00% | 48 |
| `debug_printf(const char*, ...)` | Matching | 100.00% | 40 |
| `func_0023D4C8(unsigned int)` | Matching | 100.00% | 16 |
| `func_0023D4D8()` | Matching | 100.00% | 32 |
| `func_0023D5B0(cBxReplayFrame*)` | Matching | 100.00% | 16 |
| `func_0023D5C0(cBxReplayFrame*)` | Matching | 100.00% | 16 |

### `bx/core/hashname`

2 matching, 0 partial, 0 not started (2 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `bxPjwHash(unsigned int*, char*)` | Matching | 100.00% | 88 |
| `bxStringHash(char*)` | Matching | 100.00% | 32 |

### `bx/core/logprint`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `bxLogPrint(char*, ...)` | Matching | 100.00% | 40 |

### `bx/ps2main`

16 matching, 0 partial, 0 not started (16 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cExecutionMan::~cExecutionMan(void)` | Matching | 100.00% | 40 |
| `cPS2ExecutionMan::~cPS2ExecutionMan(void)` | Matching | 100.00% | 24 |
| `cExecutionMan type_info function` | Matching | 100.00% | 64 |
| `cPS2ExecutionMan type_info function` | Matching | 100.00% | 80 |
| `cPS2ExecutionMan::_timerFunction` | Matching | 100.00% | 24 |
| `cPS2ExecutionMan::_timerThreadFunc(void *)` | Matching | 100.00% | 48 |
| `bxInitExecution()` | Matching | 100.00% | 104 |
| `bxInit()` | Matching | 100.00% | 848 |
| `callWithFpuSaved(int, void *, void *)` | Matching | 100.00% | 680 |
| `func_00182680(unsigned int *, unsigned int *, unsigned int *)` | Matching | 100.00% | 168 |
| `func_00182728()` | Matching | 100.00% | 304 |
| `func_00182CC8(void*)` | Matching | 100.00% | 64 |
| `cPS2ExecutionMan::init` | Matching | 100.00% | 328 |
| `cPS2ExecutionMan::purge` | Matching | 100.00% | 88 |
| `cPS2ExecutionMan::wait` | Matching | 100.00% | 72 |
| `cPS2ExecutionMan::wakeup` | Matching | 100.00% | 32 |

### `camera/camcontrol` (descriptive)

22 matching, 1 partial, 0 not started (23 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cCamControl::~cCamControl(void)` | Matching | 100.00% | 104 |
| `global destructors keyed to D_003366A0` | Matching | 100.00% | 120 |
| `global constructors keyed to D_003366A0` | Matching | 100.00% | 224 |
| `cCamControl::cCamControl(int)` | Matching | 100.00% | 128 |
| `cCamControl type_info function` | Matching | 100.00% | 80 |
| `func_001782A8(void *, void *)` | Matching | 100.00% | 40 |
| `func_001782D0()` | Matching | 100.00% | 64 |
| `func_00178310()` | Matching | 100.00% | 16 |
| `func_00178320()` | Matching | 100.00% | 16 |
| `func_00178330()` | Matching | 100.00% | 184 |
| `func_001785C0(int, int)` | Matching | 100.00% | 192 |
| `func_00178680(int)` | Matching | 100.00% | 64 |
| `func_001786C0()` | Matching | 100.00% | 16 |
| `func_001786D0(int)` | Matching | 100.00% | 664 |
| `func_00178968(float *, float *, float *, float *, int *)` | Matching | 100.00% | 192 |
| `func_00178A28(float, float, float, float, int, int)` | Matching | 100.00% | 448 |
| `func_00178BE8(int, float)` | Matching | 100.00% | 472 |
| `func_00178F20()` | Matching | 100.00% | 16 |
| `func_00178F30()` | Matching | 100.00% | 16 |
| `func_00178F40()` | Matching | 100.00% | 16 |
| `cCamControl::func_0017DF00` | Matching | 100.00% | 8 |
| `cCamControl::update` | Matching | 100.00% | 240 |
| `func_001783E8()` | Partial | 92.50% | 232 |

### `fe/fe3danim` (descriptive)

74 matching, 0 partial, 1 not started (75 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cFE3DCamera::~cFE3DCamera(void)` | Matching | 100.00% | 72 |
| `cFE3DGeometry::~cFE3DGeometry(void)` | Matching | 100.00% | 24 |
| `cFE3DAnimRotate::~cFE3DAnimRotate(void)` | Matching | 100.00% | 24 |
| `cFE3DAnimTranslate::~cFE3DAnimTranslate(void)` | Matching | 100.00% | 24 |
| `cFE3DMovieGeometry::~cFE3DMovieGeometry(void)` | Matching | 100.00% | 72 |
| `cFE3DCameraCombined::~cFE3DCameraCombined(void)` | Matching | 100.00% | 80 |
| `cFE3DCameraScripted::~cFE3DCameraScripted(void)` | Matching | 100.00% | 72 |
| `cFE3DAnim::~cFE3DAnim(void)` | Matching | 100.00% | 24 |
| `global constructors keyed to cFE3DAnim::~cFE3DAnim(void)` | Matching | 100.00% | 168 |
| `cFE3DCamera::cFE3DCamera(void)` | Matching | 100.00% | 280 |
| `cFE3DGeometry::cFE3DGeometry(void)` | Matching | 100.00% | 240 |
| `cFE3DAnimRotate::cFE3DAnimRotate(void)` | Matching | 100.00% | 248 |
| `cFE3DAnimTranslate::cFE3DAnimTranslate(void)` | Matching | 100.00% | 248 |
| `cFE3DMovieGeometry::cFE3DMovieGeometry(void)` | Matching | 100.00% | 240 |
| `cFE3DCameraCombined::cFE3DCameraCombined(void)` | Matching | 100.00% | 88 |
| `cFE3DCameraScripted::cFE3DCameraScripted(void)` | Matching | 100.00% | 208 |
| `cFE3DAnim::cFE3DAnim(void)` | Matching | 100.00% | 248 |
| `cFE3DCamera type_info function` | Matching | 100.00% | 80 |
| `cFE3DGeometry type_info function` | Matching | 100.00% | 80 |
| `cFE3DAnimRotate type_info function` | Matching | 100.00% | 80 |
| `cFE3DAnimTranslate type_info function` | Matching | 100.00% | 80 |
| `cFE3DMovieGeometry type_info function` | Matching | 100.00% | 80 |
| `cFE3DCameraCombined type_info function` | Matching | 100.00% | 80 |
| `cFE3DCameraScripted type_info function` | Matching | 100.00% | 80 |
| `cFE3DAnim type_info function` | Matching | 100.00% | 80 |
| `cFE3DCameraScripted::destroyListNode` | Matching | 100.00% | 72 |
| `func_00269BE8(cFE3DThing*, int, float)` | Matching | 100.00% | 64 |
| `cFE3DMovieGeometry::func_00269C70(char const *)` | Matching | 100.00% | 88 |
| `cFE3DMovieGeometry::func_00269CC8` | Matching | 100.00% | 72 |
| `cFE3DAnim::func_00269EA0` | Matching | 100.00% | 48 |
| `cFE3DCamera::func_0026A5D0(cAIUnknownView const *)` | Matching | 100.00% | 136 |
| `cFE3DCameraScripted::func_0026AC30` | Matching | 100.00% | 32 |
| `cFE3DCameraScripted::func_0026B2F0(int)` | Matching | 100.00% | 264 |
| `cFE3DCameraCombined::func_0026B4E8(char)` | Matching | 100.00% | 632 |
| `cFE3DCameraCombined::func_0026B760(char)` | Matching | 100.00% | 328 |
| `cFE3DCameraCombined::func_0026B8A8(char)` | Matching | 100.00% | 328 |
| `cFE3DCameraCombined::func_0026B9F0(char)` | Matching | 100.00% | 328 |
| `cFE3DCameraCombined::func_0026BB38(int)` | Matching | 100.00% | 384 |
| `cFE3DCameraCombined::func_0026BCB8(int)` | Matching | 100.00% | 384 |
| `cFE3DCameraCombined::func_0026BE38(int)` | Matching | 100.00% | 600 |
| `cFE3DCameraCombined::func_0026C090(char)` | Matching | 100.00% | 280 |
| `cFE3DCameraCombined::func_0026C1A8(char)` | Matching | 100.00% | 280 |
| `cFE3DCameraCombined::func_0026C2C0(char)` | Matching | 100.00% | 176 |
| `cFE3DCameraCombined::func_0026C370(int)` | Matching | 100.00% | 16 |
| `cFE3DCameraCombined::func_0026C428` | Matching | 100.00% | 8 |
| `cFE3DCameraCombined::func_0026C430` | Matching | 100.00% | 8 |
| `cFE3DCameraCombined::func_0026C438` | Matching | 100.00% | 24 |
| `cFE3DCameraScripted::func_0026C4F8` | Matching | 100.00% | 8 |
| `cFE3DCamera::func_0026C5A0(float)` | Matching | 100.00% | 8 |
| `cFE3DCamera::func_0026C5A8` | Matching | 100.00% | 8 |
| `cFE3DCamera::func_0026C5B0(float)` | Matching | 100.00% | 8 |
| `cFE3DCamera::func_0026C5B8` | Matching | 100.00% | 8 |
| `cFE3DCamera::func_0026C5C0(float)` | Matching | 100.00% | 8 |
| `cFE3DCamera::func_0026C5C8` | Matching | 100.00% | 8 |
| `cFE3DAnimTranslate::func_0026C668(t4Vector const &, t4Vector const &)` | Matching | 100.00% | 24 |
| `cFE3DAnimRotate::func_0026C7E0(t3Vector const &, t3Vector const &)` | Matching | 100.00% | 64 |
| `cFE3DAnim::func_0026C980(cFE3DThing *)` | Matching | 100.00% | 8 |
| `cFE3DAnim::func_0026C988(float)` | Matching | 100.00% | 8 |
| `cFE3DAnim::func_0026C990` | Matching | 100.00% | 8 |
| `cFE3DAnim::func_0026C998(float)` | Matching | 100.00% | 8 |
| `cFE3DCamera::unknownSlot10(int)` | Matching | 100.00% | 1288 |
| `cFE3DGeometry::unknownSlot10(int)` | Matching | 100.00% | 224 |
| `cFE3DAnimRotate::unknownSlot10(int)` | Matching | 100.00% | 1160 |
| `cFE3DAnimTranslate::unknownSlot10(int)` | Matching | 100.00% | 136 |
| `cFE3DMovieGeometry::unknownSlot10(int)` | Matching | 100.00% | 400 |
| `cFE3DCameraCombined::unknownSlot10(int)` | Matching | 100.00% | 56 |
| `cFE3DCameraScripted::unknownSlot10(int)` | Matching | 100.00% | 1560 |
| `cFE3DAnimRotate::unknownSlot12` | Matching | 100.00% | 192 |
| `cFE3DCameraCombined::unknownSlot12` | Matching | 100.00% | 48 |
| `cFE3DCameraScripted::unknownSlot12` | Matching | 100.00% | 64 |
| `cFE3DAnim::unknownSlot12` | Matching | 100.00% | 24 |
| `cFE3DCamera::unknownSlot28` | Matching | 100.00% | 8 |
| `cFE3DCameraCombined::unknownSlot28` | Matching | 100.00% | 48 |
| `cFE3DCameraScripted::unknownSlot28` | Matching | 100.00% | 8 |

### `fe/fe3dcharacter` (descriptive)

32 matching, 0 partial, 3 not started (35 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cFE3DCharacter::~cFE3DCharacter(void)` | Matching | 100.00% | 128 |
| `global constructors keyed to cFE3DCharacter::cFE3DCharacter(int)` | Matching | 100.00% | 168 |
| `cFE3DCharacter::cFE3DCharacter(int)` | Matching | 100.00% | 568 |
| `cFE3DCharacter type_info function` | Matching | 100.00% | 80 |
| `cFE3DCharacter::func_00266190(int)` | Matching | 100.00% | 88 |
| `cFE3DCharacter::func_002661E8(char)` | Matching | 100.00% | 8 |
| `cFE3DCharacter::func_002661F0` | Matching | 100.00% | 24 |
| `cFE3DCharacter::func_00266208` | Matching | 100.00% | 280 |
| `cFE3DCharacter::func_00266320` | Matching | 100.00% | 112 |
| `cFE3DCharacter::func_00266390` | Matching | 100.00% | 88 |
| `cFE3DCharacter::func_002663E8` | Matching | 100.00% | 16 |
| `cFE3DCharacter::func_002670A0` | Matching | 100.00% | 64 |
| `cFE3DCharacter::func_002670E0(int)` | Matching | 100.00% | 8 |
| `cFE3DCharacter::func_002670E8` | Matching | 100.00% | 784 |
| `cFE3DCharacter::func_002673F8(tFE3DCharacterLights *)` | Matching | 100.00% | 272 |
| `cFE3DCharacter::func_00267508(tFE3DCharacterLights *)` | Matching | 100.00% | 360 |
| `cFE3DCharacter::func_00267670(tFE3DCharacterLights *, tFE3DCharacterLights const *, tFE3DCharacterLights const *, float)` | Matching | 100.00% | 488 |
| `cFE3DCharacter::func_00267858(char, char, char)` | Matching | 100.00% | 184 |
| `cFE3DCharacter::func_00267910(char, char, char)` | Matching | 100.00% | 144 |
| `cFE3DCharacter::func_002679A0(char, char, char)` | Matching | 100.00% | 376 |
| `cFE3DCharacter::func_00267B18(char)` | Matching | 100.00% | 264 |
| `cFE3DCharacter::func_00267C20(char)` | Matching | 100.00% | 40 |
| `cFE3DCharacter::func_00267C48(char)` | Matching | 100.00% | 40 |
| `cFE3DCharacter::func_00267C70(int, char)` | Matching | 100.00% | 80 |
| `cFE3DCharacter::func_00267CC0(int, char)` | Matching | 100.00% | 200 |
| `cFE3DCharacter::func_00267E30` | Matching | 100.00% | 8 |
| `cFE3DCharacter::func_00267E38` | Matching | 100.00% | 8 |
| `cFE3DCharacter::func_00267E40(int)` | Matching | 100.00% | 8 |
| `cFE3DCharacter::func_00267E48` | Matching | 100.00% | 8 |
| `cAIUnknown7C0::func_00267F08` | Matching | 100.00% | 16 |
| `cFE3DCharacter::unknownSlot10(int)` | Matching | 100.00% | 2560 |
| `cFE3DCharacter::unknownSlot12` | Matching | 100.00% | 680 |

### `fe/fe3dmenu` (descriptive)

88 matching, 1 partial, 0 not started (89 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cListFE3DWMenuFormatOp::~cListFE3DWMenuFormatOp(void)` | Matching | 100.00% | 8 |
| `cListFE3DSetActiveDefaultStartDataOp::~cListFE3DSetActiveDefaultStartDataOp(void)` | Matching | 100.00% | 8 |
| `cFE3DMenu::~cFE3DMenu(void)` | Matching | 100.00% | 80 |
| `global constructors keyed to cFE3DMenu::~cFE3DMenu(void)` | Matching | 100.00% | 168 |
| `cFE3DMenu::cFE3DMenu(cFE3DState *, cFE3DWidget *, int, int, int)` | Matching | 100.00% | 672 |
| `cListFE3DWMenuFormatOp type_info function` | Matching | 100.00% | 80 |
| `cListFE3DSetActiveDefaultStartDataOp type_info function` | Matching | 100.00% | 80 |
| `cFE3DMenu type_info function` | Matching | 100.00% | 80 |
| `cFE3DMenu::destroyListNode` | Matching | 100.00% | 160 |
| `cFE3DMenu::func_0026D8C8` | Matching | 100.00% | 1176 |
| `cFE3DMenu::func_0026DD60(cFE3DWidget *, cFE3DWidget *)` | Matching | 100.00% | 504 |
| `cFE3DMenu::func_0026DF58(cFE3DWidget *, cFE3DWidget *)` | Matching | 100.00% | 504 |
| `cFE3DMenu::func_0026E538(cListNode *)` | Matching | 100.00% | 144 |
| `cFE3DMenu::func_0026E5C8(cListNode *)` | Matching | 100.00% | 144 |
| `cFE3DMenu::func_0026F678(int)` | Matching | 100.00% | 8 |
| `cFE3DMenu::func_0026F680` | Matching | 100.00% | 8 |
| `cFE3DMenu::func_0026F688(t4Vector const &)` | Matching | 100.00% | 16 |
| `cFE3DMenu::func_0026F698(float, float)` | Matching | 100.00% | 48 |
| `cFE3DMenu::func_0026F6C8(t4Vector *)` | Matching | 100.00% | 16 |
| `cFE3DMenu::func_0026F6D8` | Matching | 100.00% | 8 |
| `cFE3DMenu::func_0026F6E0(int)` | Matching | 100.00% | 8 |
| `cFE3DMenu::func_0026F6E8` | Matching | 100.00% | 8 |
| `cFE3DMenu::func_0026F6F0(float)` | Matching | 100.00% | 8 |
| `cFE3DMenu::func_0026F6F8` | Matching | 100.00% | 8 |
| `cFE3DMenu::func_0026F700(int)` | Matching | 100.00% | 8 |
| `cFE3DMenu::func_0026F708` | Matching | 100.00% | 8 |
| `cFE3DMenu::func_0026F710` | Matching | 100.00% | 16 |
| `cFE3DMenu::func_0026F720` | Matching | 100.00% | 16 |
| `cFE3DMenu::func_0026F730` | Matching | 100.00% | 16 |
| `cFE3DMenu::func_0026F740` | Matching | 100.00% | 16 |
| `cFE3DMenu::func_0026F750` | Matching | 100.00% | 16 |
| `cFE3DMenu::func_0026F760` | Matching | 100.00% | 16 |
| `cFE3DMenu::func_0026F770` | Matching | 100.00% | 16 |
| `cFE3DMenu::func_0026F780(int)` | Matching | 100.00% | 8 |
| `cFE3DMenu::func_0026F788` | Matching | 100.00% | 8 |
| `cFE3DMenu::func_0026F790` | Matching | 100.00% | 16 |
| `cFE3DMenu::func_0026F7A0` | Matching | 100.00% | 16 |
| `cFE3DMenu::func_0026F7B0(int)` | Matching | 100.00% | 8 |
| `cFE3DMenu::func_0026F7B8` | Matching | 100.00% | 8 |
| `cFE3DMenu::func_0026F7C0` | Matching | 100.00% | 112 |
| `cFE3DMenu::func_0026F830(int)` | Matching | 100.00% | 120 |
| `cFE3DMenu::func_0026F8A8(cFE3DThing *)` | Matching | 100.00% | 8 |
| `cFE3DMenu::func_0026F8B0` | Matching | 100.00% | 8 |
| `cFE3DMenu::func_0026F8B8(cFE3DThing *)` | Matching | 100.00% | 8 |
| `cFE3DMenu::func_0026F8C0` | Matching | 100.00% | 8 |
| `cFE3DMenu::func_0026F8C8(int)` | Matching | 100.00% | 8 |
| `cFE3DMenu::func_0026F8D0` | Matching | 100.00% | 8 |
| `cFE3DMenu::func_0026F958` | Matching | 100.00% | 8 |
| `cFE3DMenu::func_0026F960(int)` | Matching | 100.00% | 8 |
| `cFE3DMenu::func_0026F968` | Matching | 100.00% | 8 |
| `cFE3DMenu::func_0026F970(int)` | Matching | 100.00% | 32 |
| `cFE3DMenu::func_0026F990(int)` | Matching | 100.00% | 32 |
| `cFE3DMenu::func_0026F9B0(int, char)` | Matching | 100.00% | 16 |
| `cFE3DMenu::func_0026F9C0(int)` | Matching | 100.00% | 16 |
| `func_0026FA70` | Matching (inline copy) | 100.00% | 48 |
| `func_0026FAA0` | Matching | 100.00% | 80 |
| `func_0026FAF0` | Matching (inline copy) | 100.00% | 8 |
| `func_0026FB80` | Matching (inline copy) | 100.00% | 48 |
| `func_0026FBB0` | Matching | 100.00% | 80 |
| `func_0026FC00` | Matching (inline copy) | 100.00% | 8 |
| `func_0026FC08` | Matching (inline copy) | 100.00% | 8 |
| `func_0026FC10` | Matching (inline copy) | 100.00% | 48 |
| `func_0026FC40` | Matching | 100.00% | 80 |
| `func_0026FC90` | Matching (inline copy) | 100.00% | 8 |
| `func_0026FC98` | Matching (inline copy) | 100.00% | 48 |
| `func_0026FCC8` | Matching | 100.00% | 80 |
| `func_0026FD18` | Matching (inline copy) | 100.00% | 8 |
| `func_0026FD20` | Matching (inline copy) | 100.00% | 40 |
| `func_0026FD48` | Matching | 100.00% | 64 |
| `func_0026FD88(void*)` | Matching (inline copy) | 100.00% | 64 |
| `func_0026FDC8` | Matching (inline copy) | 100.00% | 56 |
| `func_0026FE00` | Matching | 100.00% | 80 |
| `cListFE3DWMenuFormatOp::onListNode(cListNode *)` | Matching | 100.00% | 464 |
| `cListFE3DSetActiveDefaultStartDataOp::onListNode(cListNode *)` | Matching | 100.00% | 48 |
| `cFE3DMenu::unknownSlot11` | Matching | 100.00% | 256 |
| `cFE3DMenu::unknownSlot12` | Matching | 100.00% | 168 |
| `cFE3DMenu::unknownSlot13(t4Vector const &)` | Matching | 100.00% | 184 |
| `cFE3DMenu::unknownSlot18` | Matching | 100.00% | 8 |
| `cFE3DMenu::unknownSlot28(tFE3DUnknown74 const *)` | Matching | 100.00% | 1000 |
| `cFE3DMenu::unknownSlot29(int)` | Matching | 100.00% | 240 |
| `cFE3DMenu::unknownSlot37(t4Vector *)` | Matching | 100.00% | 544 |
| `cFE3DMenu::unknownSlot39` | Matching | 100.00% | 616 |
| `cFE3DMenu::unknownSlot40(cListNode *)` | Matching | 100.00% | 8 |
| `cFE3DMenu::unknownSlot41` | Matching | 100.00% | 352 |
| `cFE3DMenu::unknownSlot42` | Matching | 100.00% | 352 |
| `cFE3DMenu::unknownSlot43(int)` | Matching | 100.00% | 128 |
| `cFE3DMenu::unknownSlot5` | Matching | 100.00% | 144 |
| `cFE3DMenu::unknownSlot7` | Matching | 100.00% | 80 |
| `cFE3DMenu::unknownSlot36(t4Vector *, t4Vector *)` | Partial | 99.65% | 920 |

### `fe/fe3dscene` (descriptive)

58 matching, 1 partial, 1 not started (60 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cFE3DScene::~cFE3DScene(void)` | Matching | 100.00% | 24 |
| `tFE3DUnknown70::~tFE3DUnknown70(void)` | Matching | 100.00% | 32 |
| `tFE3DUnknown74::~tFE3DUnknown74(void)` | Matching | 100.00% | 32 |
| `cFE3D::~cFE3D(void)` | Matching | 100.00% | 672 |
| `global constructors keyed to cFE3DScene::~cFE3DScene(void)` | Matching | 100.00% | 168 |
| `cFE3D::cFE3D(void)` | Matching | 100.00% | 176 |
| `cFE3D::cFE3D(int)` | Matching | 100.00% | 336 |
| `cFE3DScene type_info function` | Matching | 100.00% | 80 |
| `cFE3D type_info function` | Matching | 100.00% | 80 |
| `cFE3D::func_00182068` | Matching | 100.00% | 912 |
| `tFE3DUnknown70::func_00262960(char)` | Matching | 100.00% | 264 |
| `tFE3DUnknown70::func_00262A68` | Matching | 100.00% | 104 |
| `tFE3DUnknown70::func_00262AD0` | Matching | 100.00% | 168 |
| `tFE3DUnknown70::func_00262B78` | Matching | 100.00% | 88 |
| `tFE3DUnknown70::func_00262BD0` | Matching | 100.00% | 80 |
| `tFE3DUnknown70::func_00262C20` | Matching | 100.00% | 64 |
| `tFE3DUnknown70::func_00262C60` | Matching | 100.00% | 64 |
| `func_00262CA0()` | Matching | 100.00% | 56 |
| `tFE3DUnknown70::func_00262CD8` | Matching | 100.00% | 112 |
| `tFE3DUnknown70::func_00262D48` | Matching | 100.00% | 56 |
| `tFE3DUnknown70::func_00262D80(int)` | Matching | 100.00% | 456 |
| `tFE3DUnknown70::func_00262F48` | Matching | 100.00% | 56 |
| `func_00262F80()` | Matching | 100.00% | 64 |
| `func_00262FC0()` | Matching | 100.00% | 64 |
| `tFE3DUnknown70::func_00263000(char, int)` | Matching | 100.00% | 336 |
| `tFE3DUnknown70::func_00263150(char)` | Matching | 100.00% | 96 |
| `tFE3DUnknown70::func_002631B0` | Matching | 100.00% | 64 |
| `tFE3DUnknown70::func_002631F0` | Matching | 100.00% | 64 |
| `tFE3DUnknown70::func_00263230` | Matching | 100.00% | 64 |
| `tFE3DSceneEntry::func_00263270` | Matching | 100.00% | 16 |
| `cFE3D::func_00263670(char)` | Matching | 100.00% | 224 |
| `cFE3D::func_00265758` | Matching | 100.00% | 48 |
| `cFE3D::func_00265788(char)` | Matching | 100.00% | 32 |
| `cFE3D::func_002657A8` | Matching | 100.00% | 200 |
| `cFE3D::func_00265870` | Matching | 100.00% | 120 |
| `cFE3D::func_002658E8(char)` | Matching | 100.00% | 136 |
| `cFE3D::func_00265970(cFE3DState *)` | Matching | 100.00% | 232 |
| `cFE3D::func_00265A58(cFE3DState *)` | Matching | 100.00% | 160 |
| `cFE3D::func_00265AF8` | Matching | 100.00% | 24 |
| `tFE3DUnknown74::func_00265BB8` | Matching | 100.00% | 16 |
| `cFE3D::func_00265BE8` | Matching | 100.00% | 8 |
| `cFE3D::func_00265BF0` | Matching | 100.00% | 8 |
| `cFE3D::func_00265BF8(int)` | Matching | 100.00% | 8 |
| `cFE3D::func_00265C00(int)` | Matching | 100.00% | 16 |
| `cFE3D::func_00265C10(int, char)` | Matching | 100.00% | 16 |
| `func_00265C20()` | Matching | 100.00% | 8 |
| `cFE3D::func_00265C28` | Matching | 100.00% | 40 |
| `cFE3D::func_00265C50` | Matching | 100.00% | 8 |
| `cFE3D::func_00265C58(t4Vector const &)` | Matching | 100.00% | 16 |
| `cFE3D::func_00265C70` | Matching | 100.00% | 8 |
| `cFE3D::func_00265C78` | Matching | 100.00% | 16 |
| `cFE3D::func_00265C88(char)` | Matching | 100.00% | 8 |
| `cFE3D::func_00265C90` | Matching | 100.00% | 8 |
| `cFE3D::func_00265C98` | Matching | 100.00% | 8 |
| `cFE3D::unknownSlot2` | Matching | 100.00% | 80 |
| `cFE3D::unknownSlot3` | Matching | 100.00% | 8 |
| `cFE3D::unknownSlot5` | Matching | 100.00% | 960 |
| `cFE3D::unknownSlot6` | Matching | 100.00% | 960 |
| `cFE3D::Init` | Partial | 99.03% | 5288 |

### `fe/fe3dstate` (descriptive)

135 matching, 3 partial, 0 not started (138 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cFE3DState::~cFE3DState(void)` | Matching | 100.00% | 72 |
| `cFE3DTextIcon::~cFE3DTextIcon(void)` | Matching | 100.00% | 24 |
| `cFE3DWTextEntry::~cFE3DWTextEntry(void)` | Matching | 100.00% | 24 |
| `cFE3DUnknown2759F0::~cFE3DUnknown2759F0(void)` | Matching | 100.00% | 128 |
| `global constructors keyed to cFE3DState::func_002763F8(cFE3DWidget *)` | Matching | 100.00% | 168 |
| `cFE3DState::cFE3DState(void)` | Matching | 100.00% | 472 |
| `cFE3DState type_info function` | Matching | 100.00% | 80 |
| `cFE3DTextIcon type_info function` | Matching | 100.00% | 80 |
| `cFE3DWTextEntry type_info function` | Matching | 100.00% | 80 |
| `cFE3DState::func_002717E8` | Matching | 100.00% | 96 |
| `cFE3DState::func_00271848(int)` | Matching | 100.00% | 32 |
| `cFE3DState::func_00271868(char)` | Matching | 100.00% | 32 |
| `cFE3DState::func_00271888(char)` | Matching | 100.00% | 56 |
| `cFE3DState::func_002718C0(char)` | Matching | 100.00% | 48 |
| `cFE3DState::func_002718F0(int)` | Matching | 100.00% | 208 |
| `cFE3DState::func_00273F18(float, int)` | Matching | 100.00% | 232 |
| `cFE3DState::func_00274000(cFE3DWidget *)` | Matching | 100.00% | 264 |
| `cFE3DState::func_00274108(cFE3DWidget *)` | Matching | 100.00% | 256 |
| `cFE3DState::func_00274208(float, int, int)` | Matching | 100.00% | 112 |
| `cFE3DState::func_00274278(float, int, int)` | Matching | 100.00% | 112 |
| `cFE3DState::func_002742E8` | Matching | 100.00% | 1224 |
| `cFE3DState::func_002747B0` | Matching | 100.00% | 200 |
| `cFE3DState::func_00274878` | Matching | 100.00% | 376 |
| `cFE3DState::func_002749F0` | Matching | 100.00% | 344 |
| `cFE3DState::func_00274B48` | Matching | 100.00% | 152 |
| `cFE3DState::func_00274BE0` | Matching | 100.00% | 152 |
| `cFE3DState::func_00274C78` | Matching | 100.00% | 376 |
| `cFE3DState::func_00274DF0(cFE3DState *)` | Matching | 100.00% | 208 |
| `cFE3DState::func_00274EC0(cFE3DState *)` | Matching | 100.00% | 88 |
| `cFE3DState::func_00274F18` | Matching | 100.00% | 560 |
| `cFE3DState::func_00275148` | Matching | 100.00% | 800 |
| `cFE3DState::func_00275468(cFE3DWidget *)` | Matching | 100.00% | 112 |
| `cFE3DState::func_002754D8` | Matching | 100.00% | 272 |
| `cFE3DState::func_00275760(int)` | Matching | 100.00% | 296 |
| `cFE3DState::func_00275888(cFE3DWidget *)` | Matching | 100.00% | 56 |
| `cFE3DState::func_002758C0(cFE3DWidget *, cFE3DWidget *)` | Matching | 100.00% | 224 |
| `cFE3DState::func_002759A0(cFE3DWidget *)` | Matching | 100.00% | 40 |
| `cFE3DState::func_002759C8(int)` | Matching | 100.00% | 40 |
| `cFE3DUnknown2759F0::func_00275A70` | Matching | 100.00% | 88 |
| `cFE3DUnknown2759F0::func_00275AC8` | Matching | 100.00% | 72 |
| `cFE3DUnknown2759F0::func_00275B10(cFE3DState *)` | Matching | 100.00% | 128 |
| `cFE3DUnknown2759F0::func_00275B90` | Matching | 100.00% | 128 |
| `cFE3DUnknown2759F0::func_00275C10` | Matching | 100.00% | 80 |
| `cFE3DUnknown2759F0::func_00275C60` | Matching | 100.00% | 40 |
| `cFE3DTextIcon::func_00275D38` | Matching | 100.00% | 8 |
| `cFE3DWTextEntry::func_00275DB8` | Matching | 100.00% | 8 |
| `cFE3DTextIcon::func_00275DC0` | Matching | 100.00% | 8 |
| `cFE3DWTextEntry::func_00275DC0` | Matching | 100.00% | 8 |
| `func_00275E30` | Matching (inline copy) | 100.00% | 8 |
| `func_00275E38` | Matching (inline copy) | 100.00% | 80 |
| `func_00275E88` | Matching (inline copy) | 100.00% | 80 |
| `func_00275ED8` | Matching (inline copy) | 100.00% | 80 |
| `func_00275F28` | Matching (inline copy) | 100.00% | 96 |
| `func_00275F88` | Matching (inline copy) | 100.00% | 96 |
| `func_00275FE8` | Matching (inline copy) | 100.00% | 200 |
| `func_002760B0` | Matching (inline copy) | 100.00% | 216 |
| `func_00276188` | Matching (inline copy) | 100.00% | 56 |
| `func_002761C0` | Matching (inline copy) | 100.00% | 48 |
| `func_002761F0` | Matching (inline copy) | 100.00% | 120 |
| `func_00276268` | Matching (inline copy) | 100.00% | 120 |
| `cFE3DWGroup::func_002762E0(cListNode *)` | Matching | 100.00% | 8 |
| `func_002762E8` | Matching (inline copy) | 100.00% | 80 |
| `func_00276338` | Matching | 100.00% | 80 |
| `func_00276388` | Matching (inline copy) | 100.00% | 8 |
| `func_00276390` | Matching (inline copy) | 100.00% | 8 |
| `func_00276398` | Matching (inline copy) | 100.00% | 8 |
| `cFE3DState::func_002763A0(cFE3DWidget *)` | Matching | 100.00% | 8 |
| `cFE3DState::func_002763A8(cFE3DWidget *)` | Matching | 100.00% | 8 |
| `cFE3DState::func_002763B0(int const *)` | Matching | 100.00% | 8 |
| `cFE3DState::func_002763B8(int)` | Matching | 100.00% | 8 |
| `cFE3DState::func_002763C0` | Matching | 100.00% | 8 |
| `cFE3DState::func_002763C8` | Matching | 100.00% | 8 |
| `cFE3DState::func_002763D0` | Matching | 100.00% | 8 |
| `cFE3DState::func_002763D8` | Matching | 100.00% | 8 |
| `cFE3DState::func_002763E0` | Matching | 100.00% | 8 |
| `cFE3DState::func_002763E8` | Matching | 100.00% | 8 |
| `cFE3DState::func_002763F0(cFE3DWidget *)` | Matching | 100.00% | 8 |
| `cFE3DState::func_002763F8(cFE3DWidget *)` | Matching | 100.00% | 8 |
| `cFE3DState::func_00276400` | Matching | 100.00% | 8 |
| `cFE3DState::func_00276408` | Matching | 100.00% | 8 |
| `cFE3DState::func_00276410(char)` | Matching | 100.00% | 8 |
| `cFE3DState::func_00276418` | Matching | 100.00% | 8 |
| `cFE3DState::func_00276420` | Matching | 100.00% | 8 |
| `cFE3DState::func_00276428` | Matching | 100.00% | 8 |
| `cFE3DState::func_00276430` | Matching | 100.00% | 8 |
| `cFE3DState::func_00276438` | Matching | 100.00% | 8 |
| `cFE3DState::func_00276440` | Matching | 100.00% | 8 |
| `cFE3DState::func_00276448(char)` | Matching | 100.00% | 8 |
| `cFE3DState::func_00276450` | Matching | 100.00% | 8 |
| `cFE3DState::func_00276458(char)` | Matching | 100.00% | 8 |
| `cFE3DState::func_00276460` | Matching | 100.00% | 8 |
| `cFE3DState::func_00276468` | Matching | 100.00% | 8 |
| `cFE3DState::func_00276470(int)` | Matching | 100.00% | 8 |
| `cFE3DState::func_00276478(int)` | Matching | 100.00% | 8 |
| `cFE3DState::func_00276480(int)` | Matching | 100.00% | 8 |
| `cFE3DState::func_00276488` | Matching | 100.00% | 8 |
| `cFE3DState::func_00276490(int)` | Matching | 100.00% | 8 |
| `cFE3DState::func_00276498(int)` | Matching | 100.00% | 8 |
| `cFE3DState::func_002764A0` | Matching | 100.00% | 8 |
| `cFE3DState::func_002764A8` | Matching | 100.00% | 16 |
| `cFE3DState::func_002764B8` | Matching | 100.00% | 16 |
| `cFE3DState::func_002764C8` | Matching | 100.00% | 16 |
| `cFE3DState::func_002764D8` | Matching | 100.00% | 8 |
| `func_00276530` | Matching (inline copy) | 100.00% | 8 |
| `func_00276538` | Matching (inline copy) | 100.00% | 8 |
| `func_00276540` | Matching (inline copy) | 100.00% | 8 |
| `func_00276548` | Matching (inline copy) | 100.00% | 8 |
| `func_00276550` | Matching (inline copy) | 100.00% | 8 |
| `func_00276558` | Matching (inline copy) | 100.00% | 8 |
| `func_00276560` | Matching (inline copy) | 100.00% | 8 |
| `func_00276568` | Matching (inline copy) | 100.00% | 40 |
| `func_00276590` | Matching (inline copy) | 100.00% | 64 |
| `func_002765D0` | Matching (inline copy) | 100.00% | 232 |
| `func_002766B8` | Matching | 100.00% | 80 |
| `func_00276708` | Matching (inline copy) | 100.00% | 64 |
| `func_00276748` | Matching | 100.00% | 80 |
| `func_00276798` | Matching (inline copy) | 100.00% | 48 |
| `func_002767C8` | Matching | 100.00% | 80 |
| `func_00276818` | Matching (inline copy) | 100.00% | 48 |
| `func_00276848` | Matching | 100.00% | 80 |
| `func_00276898` | Matching (inline copy) | 100.00% | 48 |
| `func_002768C8` | Matching | 100.00% | 80 |
| `func_00276918` | Matching (inline copy) | 100.00% | 48 |
| `func_00276948` | Matching | 100.00% | 80 |
| `func_00276998` | Matching (inline copy) | 100.00% | 56 |
| `func_002769D0` | Matching | 100.00% | 80 |
| `func_00276A20` | Matching (inline copy) | 100.00% | 48 |
| `func_00276A50` | Matching | 100.00% | 80 |
| `func_00276AA0` | Matching (inline copy) | 100.00% | 48 |
| `func_00276AD0` | Matching | 100.00% | 80 |
| `func_00276B20` | Matching (inline copy) | 100.00% | 56 |
| `func_00276B58` | Matching | 100.00% | 80 |
| `func_00276BA8` | Matching | 100.00% | 64 |
| `cFE3DTextIcon::unknownSlot19` | Matching | 100.00% | 8 |
| `cFE3DTextIcon::unknownSlot22` | Matching | 100.00% | 8 |
| `cFE3DState::func_002755E8(float)` | Partial | 98.40% | 376 |
| `cFE3DState::func_002720F8(int, int, int)` | Partial | 96.31% | 7712 |
| `cFE3DState::func_002719C0(int, cFE3DWidget *)` | Partial | 93.50% | 1848 |

### `fe/fe3dstatemcoverlay` (descriptive)

57 matching, 2 partial, 0 not started (59 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cFEStateMCOverlay::OnHighlightNextDevice` | Matching | 100.00% | 64 |
| `cFEStateMCOverlay::OnHighlightNextFile` | Matching | 100.00% | 40 |
| `cFEStateMCOverlay::OnHighlightPrevDevice` | Matching | 100.00% | 64 |
| `cFEStateMCOverlay::OnHighlightPrevFile` | Matching | 100.00% | 40 |
| `cFEStateMCOverlay::SetAction(int)` | Matching | 100.00% | 64 |
| `cFEStateMCOverlay::SetState(int)` | Matching | 100.00% | 1528 |
| `cFE3DIconText::~cFE3DIconText(void)` | Matching | 100.00% | 24 |
| `cFE3DIconEntry::~cFE3DIconEntry(void)` | Matching | 100.00% | 24 |
| `cFEStateMCOverlay::~cFEStateMCOverlay(void)` | Matching | 100.00% | 96 |
| `global constructors keyed to cFEStateMCOverlay::cFEStateMCOverlay(int, int)` | Matching | 100.00% | 168 |
| `cFEStateMCOverlay::cFEStateMCOverlay(int, int)` | Matching | 100.00% | 288 |
| `cFE3DIconText type_info function` | Matching | 100.00% | 80 |
| `cFE3DIconEntry type_info function` | Matching | 100.00% | 80 |
| `cFEStateMCOverlay type_info function` | Matching | 100.00% | 96 |
| `cFEStateMCOverlay::callbackReadFailed` | Matching | 100.00% | 32 |
| `cFEStateMCOverlay::callbackReadUpdate(int)` | Matching | 100.00% | 168 |
| `cFEStateMCOverlay::callbackWriteEnd` | Matching | 100.00% | 40 |
| `cFEStateMCOverlay::callbackWriteUpdate(int)` | Matching | 100.00% | 8 |
| `cFEStateMCOverlay::func_001D0EC8` | Matching | 100.00% | 168 |
| `cFEStateMCOverlay::func_001D11B0` | Matching | 100.00% | 8 |
| `cFEStateMCOverlay::func_001D3A58` | Matching | 100.00% | 232 |
| `cFEStateMCOverlay::func_001D3A70(int)` | Matching | 100.00% | 376 |
| `cFEStateMCOverlay::func_001D3A88` | Matching | 100.00% | 8 |
| `cFEStateMCOverlay::func_001D3A90` | Matching | 100.00% | 8 |
| `cFEStateMCOverlay::func_001D3AD0` | Matching | 100.00% | 168 |
| `cFEStateMCOverlay::func_001D3AD8` | Matching | 100.00% | 32 |
| `cFEStateMCOverlay::func_001D3AE0` | Matching | 100.00% | 8 |
| `cFEStateMCOverlay::func_001D3AF8` | Matching | 100.00% | 40 |
| `cFEStateMCOverlay::func_001D3B00` | Matching | 100.00% | 488 |
| `cFEStateMCOverlay::func_002717E8` | Matching | 100.00% | 8 |
| `cFEStateMCOverlay::func_00274DF0(cFE3DState *)` | Matching | 100.00% | 72 |
| `cFEStateMCOverlay::func_00275148` | Matching | 100.00% | 416 |
| `cFEStateMCOverlay::func_00275888(cFE3DWidget *)` | Matching | 100.00% | 40 |
| `cFEStateMCOverlay::func_002759A0(cFE3DWidget *)` | Matching | 100.00% | 8 |
| `cFEStateMCOverlay::func_00276430` | Matching | 100.00% | 8 |
| `cFEStateMCOverlay::func_00276460` | Matching | 100.00% | 6648 |
| `cFEStateMCOverlay::func_00290FC8` | Matching | 100.00% | 8 |
| `cFEStateMCOverlay::func_00291DA8(int, int, int)` | Matching | 100.00% | 88 |
| `cFEStateMCOverlay::func_00291E00(unsigned short const *, int, int)` | Matching | 100.00% | 1464 |
| `cFEStateMCOverlay::func_002923B8` | Matching | 100.00% | 112 |
| `cFEStateMCOverlay::func_00292428(int)` | Matching | 100.00% | 168 |
| `cFEStateMCOverlay::func_002924D0(int)` | Matching | 100.00% | 360 |
| `cFEStateMCOverlay::func_00292638` | Matching | 100.00% | 368 |
| `cFEStateMCOverlay::func_002927A8` | Matching | 100.00% | 48 |
| `cFEStateMCOverlay::func_002927D8(int)` | Matching | 100.00% | 56 |
| `cFEStateMCOverlay::func_002928C0` | Matching | 100.00% | 88 |
| `cFEStateMCOverlay::func_00292968` | Matching | 100.00% | 776 |
| `cFEStateMCOverlay::func_00292D80` | Matching | 100.00% | 240 |
| `cFEStateMCOverlay::func_00292E70` | Matching | 100.00% | 568 |
| `cFEStateMCOverlay::func_002930A8` | Matching | 100.00% | 112 |
| `cFEStateMCOverlay::func_00293220` | Matching | 100.00% | 8 |
| `func_00293388` | Matching (inline copy) | 100.00% | 8 |
| `cFE3DIconText::unknownSlot19` | Matching | 100.00% | 8 |
| `cFE3DIconEntry::unknownSlot19` | Matching | 100.00% | 8 |
| `cFE3DIconText::unknownSlot22` | Matching | 100.00% | 8 |
| `cFE3DIconEntry::unknownSlot40` | Matching | 100.00% | 8 |
| `cFE3DIconText::unknownSlot41` | Matching | 100.00% | 8 |
| `cFEStateMCOverlay::callbackReadEnd` | Partial | 94.44% | 360 |
| `cFEStateMCOverlay::func_00292810(unsigned short const *)` | Partial | 88.36% | 176 |

### `fe/fe3dstates_character` (descriptive)

146 matching, 5 partial, 0 not started (151 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cFE3DStateHintBook::~cFE3DStateHintBook(void)` | Matching | 100.00% | 24 |
| `cFE3DStateTrickBook::~cFE3DStateTrickBook(void)` | Matching | 100.00% | 80 |
| `cFE3DStateCustomBody::~cFE3DStateCustomBody(void)` | Matching | 100.00% | 24 |
| `cFE3DStateCustomBoard::~cFE3DStateCustomBoard(void)` | Matching | 100.00% | 24 |
| `cFE3DStateRiderProfile::~cFE3DStateRiderProfile(void)` | Matching | 100.00% | 24 |
| `cFE3DStateCharacterAccept::~cFE3DStateCharacterAccept(void)` | Matching | 100.00% | 24 |
| `cFE3DStateCharacterModify::~cFE3DStateCharacterModify(void)` | Matching | 100.00% | 24 |
| `cFE3DStateCharacterSelect::~cFE3DStateCharacterSelect(void)` | Matching | 100.00% | 24 |
| `global constructors keyed to cFE3DStateCharacterSelect::cFE3DStateCharacterSelect(void)` | Matching | 100.00% | 168 |
| `cFE3DStateHintBook::cFE3DStateHintBook(void)` | Matching | 100.00% | 56 |
| `cFE3DStateTrickBook::cFE3DStateTrickBook(void)` | Matching | 100.00% | 112 |
| `cFE3DStateCustomBody::cFE3DStateCustomBody(void)` | Matching | 100.00% | 56 |
| `cFE3DStateCustomBoard::cFE3DStateCustomBoard(void)` | Matching | 100.00% | 136 |
| `cFE3DStateRiderProfile::cFE3DStateRiderProfile(void)` | Matching | 100.00% | 64 |
| `cFE3DStateCharacterAccept::cFE3DStateCharacterAccept(void)` | Matching | 100.00% | 56 |
| `cFE3DStateCharacterModify::cFE3DStateCharacterModify(void)` | Matching | 100.00% | 56 |
| `cFE3DStateCharacterSelect::cFE3DStateCharacterSelect(void)` | Matching | 100.00% | 136 |
| `cFE3DStateHintBook type_info function` | Matching | 100.00% | 80 |
| `cFE3DStateTrickBook type_info function` | Matching | 100.00% | 80 |
| `cFE3DStateCustomBody type_info function` | Matching | 100.00% | 80 |
| `cFE3DStateCustomBoard type_info function` | Matching | 100.00% | 80 |
| `cFE3DStateRiderProfile type_info function` | Matching | 100.00% | 80 |
| `cFE3DStateCharacterAccept type_info function` | Matching | 100.00% | 80 |
| `cFE3DStateCharacterModify type_info function` | Matching | 100.00% | 80 |
| `cFE3DStateCharacterSelect type_info function` | Matching | 100.00% | 80 |
| `cFE3DStateTrickBook::func_00274DF0(cFE3DState *)` | Matching | 100.00% | 672 |
| `cFE3DStateCustomBody::func_00274DF0(cFE3DState *)` | Matching | 100.00% | 232 |
| `cFE3DStateCustomBoard::func_00274DF0(cFE3DState *)` | Matching | 100.00% | 104 |
| `cFE3DStateRiderProfile::func_00274DF0(cFE3DState *)` | Matching | 100.00% | 544 |
| `cFE3DStateCharacterAccept::func_00274DF0(cFE3DState *)` | Matching | 100.00% | 160 |
| `cFE3DStateCharacterModify::func_00274DF0(cFE3DState *)` | Matching | 100.00% | 400 |
| `cFE3DStateCharacterSelect::func_00274DF0(cFE3DState *)` | Matching | 100.00% | 632 |
| `cFE3DStateTrickBook::func_00274EC0(cFE3DState *)` | Matching | 100.00% | 144 |
| `cFE3DStateCharacterAccept::func_00274EC0(cFE3DState *)` | Matching | 100.00% | 184 |
| `cFE3DStateCharacterSelect::func_00274F18` | Matching | 100.00% | 48 |
| `cFE3DStateTrickBook::func_00275148` | Matching | 100.00% | 944 |
| `cFE3DStateRiderProfile::func_00275148` | Matching | 100.00% | 80 |
| `cFE3DStateCharacterSelect::func_00275148` | Matching | 100.00% | 616 |
| `cFE3DStateTrickBook::func_00275888(cFE3DWidget *)` | Matching | 100.00% | 136 |
| `cFE3DStateCustomBody::func_00275888(cFE3DWidget *)` | Matching | 100.00% | 152 |
| `cFE3DStateCustomBoard::func_00275888(cFE3DWidget *)` | Matching | 100.00% | 152 |
| `cFE3DStateRiderProfile::func_00275888(cFE3DWidget *)` | Matching | 100.00% | 32 |
| `cFE3DStateTrickBook::func_002758C0(cFE3DWidget *, cFE3DWidget *)` | Matching | 100.00% | 552 |
| `cFE3DStateCustomBody::func_002758C0(cFE3DWidget *, cFE3DWidget *)` | Matching | 100.00% | 168 |
| `cFE3DStateCustomBoard::func_002758C0(cFE3DWidget *, cFE3DWidget *)` | Matching | 100.00% | 96 |
| `cFE3DStateRiderProfile::func_002758C0(cFE3DWidget *, cFE3DWidget *)` | Matching | 100.00% | 936 |
| `cFE3DStateCharacterAccept::func_002758C0(cFE3DWidget *, cFE3DWidget *)` | Matching | 100.00% | 80 |
| `cFE3DStateCharacterModify::func_002758C0(cFE3DWidget *, cFE3DWidget *)` | Matching | 100.00% | 368 |
| `cFE3DStateCharacterSelect::func_002758C0(cFE3DWidget *, cFE3DWidget *)` | Matching | 100.00% | 296 |
| `cFE3DStateHintBook::func_002759A0(cFE3DWidget *)` | Matching | 100.00% | 8 |
| `cFE3DStateTrickBook::func_002759A0(cFE3DWidget *)` | Matching | 100.00% | 528 |
| `cFE3DStateCustomBody::func_002759A0(cFE3DWidget *)` | Matching | 100.00% | 152 |
| `cFE3DStateCustomBoard::func_002759A0(cFE3DWidget *)` | Matching | 100.00% | 152 |
| `cFE3DStateRiderProfile::func_002759A0(cFE3DWidget *)` | Matching | 100.00% | 112 |
| `cFE3DStateCharacterAccept::func_002759A0(cFE3DWidget *)` | Matching | 100.00% | 152 |
| `cFE3DStateCharacterModify::func_002759A0(cFE3DWidget *)` | Matching | 100.00% | 24 |
| `cFE3DStateCharacterSelect::func_002759A0(cFE3DWidget *)` | Matching | 100.00% | 336 |
| `cFE3DStateTrickBook::func_002763A8(cFE3DWidget *)` | Matching | 100.00% | 288 |
| `cFE3DStateCharacterModify::func_00276418` | Matching | 100.00% | 152 |
| `cFE3DStateCustomBody::func_00276428` | Matching | 100.00% | 24 |
| `cFE3DStateCustomBoard::func_00276428` | Matching | 100.00% | 24 |
| `cFE3DStateCharacterSelect::func_00276428` | Matching | 100.00% | 40 |
| `cFE3DStateTrickBook::func_00276430` | Matching | 100.00% | 8 |
| `cFE3DStateCharacterAccept::func_00276430` | Matching | 100.00% | 8 |
| `cFE3DStateCharacterModify::func_00276430` | Matching | 100.00% | 8 |
| `cFE3DStateCharacterSelect::func_00276430` | Matching | 100.00% | 8 |
| `cFE3DStateHintBook::func_00276460` | Matching | 100.00% | 296 |
| `cFE3DStateCustomBody::func_00276460` | Matching | 100.00% | 504 |
| `cFE3DStateRiderProfile::func_00276460` | Matching | 100.00% | 1128 |
| `cFE3DStateCharacterAccept::func_00276460` | Matching | 100.00% | 320 |
| `cFE3DStateCharacterModify::func_00276460` | Matching | 100.00% | 376 |
| `cFE3DStateRiderProfile::func_002764A0` | Matching | 100.00% | 232 |
| `cFE3DStateCharacterModify::func_002764A0` | Matching | 100.00% | 1184 |
| `cFE3DStateCharacterSelect::func_002764A0` | Matching | 100.00% | 264 |
| `cFE3DStateCharacterSelect::func_00276D78` | Matching | 100.00% | 176 |
| `cFE3DStateCharacterSelect::func_00278840(cListNode *)` | Matching | 100.00% | 1824 |
| `cFE3DStateCharacterAccept::func_0027A240(cFE3DWidget *)` | Matching | 100.00% | 72 |
| `cFE3DStateTrickBook::func_0027A288(int)` | Matching | 100.00% | 544 |
| `cFE3DStateTrickBook::func_0027A4A8(int)` | Matching | 100.00% | 272 |
| `cFE3DStateRiderProfile::func_0027E918` | Matching | 100.00% | 3304 |
| `cFE3DStateRiderProfile::func_0027F600` | Matching | 100.00% | 14128 |
| `cFE3DStateRiderProfile::func_00282D30` | Matching | 100.00% | 8000 |
| `cFE3DStateRiderProfile::func_00284C70` | Matching | 100.00% | 752 |
| `cFE3DStateRiderProfile::func_00284F60` | Matching | 100.00% | 720 |
| `cFE3DStateCustomBoard::func_0028D668(cFE3DWidget *)` | Matching | 100.00% | 856 |
| `cFE3DStateCustomBody::func_0028DE90(cFE3DWidget *)` | Matching | 100.00% | 200 |
| `func_0028E000` | Matching (inline copy) | 100.00% | 8 |
| `func_0028E008` | Matching (inline copy) | 100.00% | 8 |
| `func_0028E010` | Matching (inline copy) | 100.00% | 8 |
| `func_0028E018` | Matching (inline copy) | 100.00% | 8 |
| `cFE3DTextIcon::func_0028E020(int, float, float)` | Matching | 100.00% | 8 |
| `func_0028E028` | Matching (inline copy) | 100.00% | 24 |
| `func_0028E040` | Matching | 100.00% | 80 |
| `func_0028E090` | Matching (inline copy) | 100.00% | 8 |
| `func_0028E098` | Matching (inline copy) | 100.00% | 8 |
| `func_0028E0A0` | Matching (inline copy) | 100.00% | 24 |
| `func_0028E0B8` | Matching | 100.00% | 80 |
| `cFE3DStateTrickBook::func_0028E358` | Matching | 100.00% | 8 |
| `func_0028E638` | Matching (inline copy) | 100.00% | 8 |
| `func_0028E640` | Matching (inline copy) | 100.00% | 80 |
| `func_0028E690` | Matching (inline copy) | 100.00% | 80 |
| `func_0028E6E0` | Matching (inline copy) | 100.00% | 80 |
| `func_0028E730` | Matching (inline copy) | 100.00% | 96 |
| `func_0028E790` | Matching (inline copy) | 100.00% | 96 |
| `func_0028E7F0` | Matching (inline copy) | 100.00% | 200 |
| `func_0028E8B8` | Matching (inline copy) | 100.00% | 216 |
| `func_0028E990` | Matching (inline copy) | 100.00% | 56 |
| `func_0028E9C8` | Matching (inline copy) | 100.00% | 48 |
| `func_0028E9F8` | Matching (inline copy) | 100.00% | 120 |
| `func_0028EA70` | Matching (inline copy) | 100.00% | 120 |
| `func_0028EAE8` | Matching (inline copy) | 100.00% | 8 |
| `func_0028EAF0` | Matching (inline copy) | 100.00% | 80 |
| `func_0028EB40` | Matching | 100.00% | 80 |
| `func_0028EB90` | Matching (inline copy) | 100.00% | 8 |
| `func_0028EB98` | Matching (inline copy) | 100.00% | 8 |
| `func_0028EBA0` | Matching (inline copy) | 100.00% | 8 |
| `func_0028EBA8` | Matching (inline copy) | 100.00% | 8 |
| `func_0028EBB0` | Matching (inline copy) | 100.00% | 8 |
| `func_0028EBB8` | Matching (inline copy) | 100.00% | 8 |
| `func_0028EBC0` | Matching (inline copy) | 100.00% | 8 |
| `func_0028EBC8` | Matching (inline copy) | 100.00% | 8 |
| `func_0028EBD0` | Matching (inline copy) | 100.00% | 8 |
| `func_0028EBD8` | Matching (inline copy) | 100.00% | 8 |
| `func_0028EBE0` | Matching (inline copy) | 100.00% | 40 |
| `func_0028EC08` | Matching (inline copy) | 100.00% | 64 |
| `func_0028EC48` | Matching (inline copy) | 100.00% | 232 |
| `func_0028ED30` | Matching | 100.00% | 80 |
| `func_0028ED80` | Matching (inline copy) | 100.00% | 64 |
| `func_0028EDC0` | Matching | 100.00% | 80 |
| `func_0028EE10` | Matching (inline copy) | 100.00% | 48 |
| `func_0028EE40` | Matching | 100.00% | 80 |
| `func_0028EE90` | Matching (inline copy) | 100.00% | 48 |
| `func_0028EEC0` | Matching | 100.00% | 80 |
| `func_0028EF10` | Matching (inline copy) | 100.00% | 48 |
| `func_0028EF40` | Matching | 100.00% | 80 |
| `func_0028EF90` | Matching (inline copy) | 100.00% | 48 |
| `func_0028EFC0` | Matching | 100.00% | 80 |
| `func_0028F010` | Matching (inline copy) | 100.00% | 56 |
| `func_0028F048` | Matching | 100.00% | 80 |
| `func_0028F098` | Matching (inline copy) | 100.00% | 48 |
| `func_0028F0C8` | Matching | 100.00% | 80 |
| `func_0028F118` | Matching (inline copy) | 100.00% | 48 |
| `func_0028F148` | Matching | 100.00% | 80 |
| `func_0028F198` | Matching (inline copy) | 100.00% | 56 |
| `func_0028F1D0` | Matching | 100.00% | 80 |
| `func_0028F220` | Matching | 100.00% | 64 |
| `cFE3DStateTrickBook::func_00276460` | Partial | 99.30% | 13984 |
| `cFE3DStateRiderProfile::func_00285230` | Partial | 98.91% | 26424 |
| `cFE3DStateCustomBoard::func_00276460` | Partial | 96.45% | 3392 |
| `cFE3DStateCharacterSelect::func_00276460` | Partial | 93.40% | 6000 |
| `cFE3DStateCharacterAccept::func_002764A0` | Partial | 88.06% | 144 |

### `fe/fe3dstates_options` (descriptive)

86 matching, 5 partial, 0 not started (91 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cFE3DStateOptions::~cFE3DStateOptions(void)` | Matching | 100.00% | 24 |
| `global constructors keyed to cFE3DStateOptions::cFE3DStateOptions(void)` | Matching | 100.00% | 168 |
| `cFE3DStateOptions::cFE3DStateOptions(void)` | Matching | 100.00% | 104 |
| `cFE3DStateOptions type_info function` | Matching | 100.00% | 80 |
| `cFE3DStateOptions::func_002717E8` | Matching | 100.00% | 80 |
| `cFE3DStateOptions::func_00274DF0(cFE3DState *)` | Matching | 100.00% | 248 |
| `cFE3DStateOptions::func_00274F18` | Matching | 100.00% | 376 |
| `cFE3DStateOptions::func_00275888(cFE3DWidget *)` | Matching | 100.00% | 608 |
| `cFE3DStateOptions::func_002758C0(cFE3DWidget *, cFE3DWidget *)` | Matching | 100.00% | 864 |
| `cFE3DStateOptions::func_002759A0(cFE3DWidget *)` | Matching | 100.00% | 968 |
| `cFE3DStateOptions::func_002763B0(int const *)` | Matching | 100.00% | 352 |
| `cFE3DStateOptions::func_002764A0` | Matching | 100.00% | 224 |
| `cFE3DStateOptions::func_0029E988` | Matching | 100.00% | 264 |
| `cFE3DStateOptions::func_0029EA90` | Matching | 100.00% | 304 |
| `cFE3DStateOptions::func_0029EBC0` | Matching | 100.00% | 176 |
| `cFE3DStateOptions::func_0029EC70` | Matching | 100.00% | 224 |
| `cFE3DStateOptions::func_0029ED50` | Matching | 100.00% | 224 |
| `cFE3DStateOptions::func_0029EF50` | Matching | 100.00% | 552 |
| `cFE3DStateOptions::func_0029F178` | Matching | 100.00% | 696 |
| `cFE3DStateOptions::func_0029F430` | Matching | 100.00% | 216 |
| `cFE3DStateOptions::func_0029F508` | Matching | 100.00% | 232 |
| `cFE3DStateOptions::func_0029F720` | Matching | 100.00% | 1056 |
| `cFE3DStateOptions::func_0029FB40` | Matching | 100.00% | 48 |
| `cFE3DStateOptions::func_0029FB70` | Matching | 100.00% | 15224 |
| `cFE3DStateOptions::func_002A53D0` | Matching | 100.00% | 11272 |
| `cFE3DStateOptions::func_002A8380` | Matching | 100.00% | 416 |
| `cFE3DStateOptions::func_002A8520` | Matching | 100.00% | 1296 |
| `cFE3DStateOptions::func_002A9350(cListNode *)` | Matching | 100.00% | 312 |
| `cFE3DStateOptions::func_002A9488` | Matching | 100.00% | 664 |
| `cFE3DStateOptions::func_002A9720(cFE3DWidget *, cFE3DWidget *)` | Matching | 100.00% | 296 |
| `cFE3DStateOptions::func_002A9848(cFE3DWidget *, cFE3DWidget *)` | Matching | 100.00% | 344 |
| `cFE3DStateOptions::func_002A99A0(cFE3DWidget *, cFE3DWidget *)` | Matching | 100.00% | 688 |
| `cFE3DStateOptions::func_002A9C50(cFE3DWidget *, cFE3DWidget *)` | Matching | 100.00% | 8 |
| `cFE3DStateOptions::func_002AA998(cListNode *)` | Matching | 100.00% | 280 |
| `func_002AABC0` | Matching (inline copy) | 100.00% | 8 |
| `func_002AABC8` | Matching (inline copy) | 100.00% | 8 |
| `func_002AABD0` | Matching (inline copy) | 100.00% | 24 |
| `func_002AABE8` | Matching | 100.00% | 80 |
| `func_002AAC38` | Matching (inline copy) | 100.00% | 8 |
| `func_002AAC40` | Matching (inline copy) | 100.00% | 80 |
| `func_002AAC90` | Matching (inline copy) | 100.00% | 80 |
| `func_002AACE0` | Matching (inline copy) | 100.00% | 80 |
| `func_002AAD30` | Matching (inline copy) | 100.00% | 96 |
| `func_002AAD90` | Matching (inline copy) | 100.00% | 96 |
| `func_002AADF0` | Matching (inline copy) | 100.00% | 200 |
| `func_002AAEB8` | Matching (inline copy) | 100.00% | 216 |
| `func_002AAF90` | Matching (inline copy) | 100.00% | 56 |
| `func_002AAFC8` | Matching (inline copy) | 100.00% | 48 |
| `func_002AAFF8` | Matching (inline copy) | 100.00% | 120 |
| `func_002AB070` | Matching (inline copy) | 100.00% | 120 |
| `func_002AB0E8` | Matching (inline copy) | 100.00% | 8 |
| `func_002AB0F0` | Matching (inline copy) | 100.00% | 80 |
| `func_002AB140` | Matching | 100.00% | 80 |
| `func_002AB190` | Matching (inline copy) | 100.00% | 8 |
| `func_002AB198` | Matching (inline copy) | 100.00% | 8 |
| `func_002AB1A0` | Matching (inline copy) | 100.00% | 8 |
| `func_002AB1A8` | Matching (inline copy) | 100.00% | 8 |
| `func_002AB1B0` | Matching (inline copy) | 100.00% | 8 |
| `func_002AB1B8` | Matching (inline copy) | 100.00% | 8 |
| `func_002AB1C0` | Matching (inline copy) | 100.00% | 8 |
| `func_002AB1C8` | Matching (inline copy) | 100.00% | 8 |
| `func_002AB1D0` | Matching (inline copy) | 100.00% | 8 |
| `func_002AB1D8` | Matching (inline copy) | 100.00% | 8 |
| `func_002AB1E0` | Matching (inline copy) | 100.00% | 40 |
| `func_002AB208` | Matching (inline copy) | 100.00% | 64 |
| `func_002AB248` | Matching (inline copy) | 100.00% | 232 |
| `func_002AB330` | Matching | 100.00% | 80 |
| `func_002AB380` | Matching (inline copy) | 100.00% | 64 |
| `func_002AB3C0` | Matching | 100.00% | 80 |
| `func_002AB410` | Matching (inline copy) | 100.00% | 48 |
| `func_002AB440` | Matching | 100.00% | 80 |
| `func_002AB490` | Matching (inline copy) | 100.00% | 48 |
| `func_002AB4C0` | Matching | 100.00% | 80 |
| `func_002AB510` | Matching (inline copy) | 100.00% | 48 |
| `func_002AB540` | Matching | 100.00% | 80 |
| `func_002AB590` | Matching (inline copy) | 100.00% | 48 |
| `func_002AB5C0` | Matching | 100.00% | 80 |
| `func_002AB610` | Matching (inline copy) | 100.00% | 56 |
| `func_002AB648` | Matching | 100.00% | 80 |
| `func_002AB698` | Matching (inline copy) | 100.00% | 48 |
| `func_002AB6C8` | Matching | 100.00% | 80 |
| `func_002AB718` | Matching (inline copy) | 100.00% | 48 |
| `func_002AB748` | Matching | 100.00% | 80 |
| `func_002AB798` | Matching (inline copy) | 100.00% | 56 |
| `func_002AB7D0` | Matching | 100.00% | 80 |
| `func_002AB820` | Matching | 100.00% | 64 |
| `cFE3DStateOptions::func_00276460` | Partial | 99.76% | 2008 |
| `cFE3DStateOptions::func_002A36E8` | Partial | 99.33% | 7400 |
| `cFE3DStateOptions::func_0029EE30` | Partial | 96.39% | 288 |
| `cFE3DStateOptions::func_0029F5F0` | Partial | 94.39% | 304 |
| `cFE3DStateOptions::func_002A7FD8` | Partial | 92.11% | 936 |

### `fe/fe3dstates_title` (descriptive)

154 matching, 3 partial, 0 not started (157 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cFE3DStateTitle::~cFE3DStateTitle(void)` | Matching | 100.00% | 24 |
| `cFE3DStateEventSel::~cFE3DStateEventSel(void)` | Matching | 100.00% | 24 |
| `cFE3DStateUserName::~cFE3DStateUserName(void)` | Matching | 100.00% | 24 |
| `cFE3DStateVenueSel::~cFE3DStateVenueSel(void)` | Matching | 100.00% | 24 |
| `cFE3DStateDVDContent::~cFE3DStateDVDContent(void)` | Matching | 100.00% | 24 |
| `cFE3DStateModeSelect::~cFE3DStateModeSelect(void)` | Matching | 100.00% | 24 |
| `cFE3DStateNumPlayers::~cFE3DStateNumPlayers(void)` | Matching | 100.00% | 24 |
| `cFE3DStateDifficultSel::~cFE3DStateDifficultSel(void)` | Matching | 100.00% | 24 |
| `global constructors keyed to cFE3DStateTitle::~cFE3DStateTitle(void)` | Matching | 100.00% | 168 |
| `cFE3DStateTitle::cFE3DStateTitle(void)` | Matching | 100.00% | 64 |
| `cFE3DStateEventSel::cFE3DStateEventSel(void)` | Matching | 100.00% | 56 |
| `cFE3DStateUserName::cFE3DStateUserName(void)` | Matching | 100.00% | 72 |
| `cFE3DStateVenueSel::cFE3DStateVenueSel(void)` | Matching | 100.00% | 56 |
| `cFE3DStateDVDContent::cFE3DStateDVDContent(void)` | Matching | 100.00% | 104 |
| `cFE3DStateModeSelect::cFE3DStateModeSelect(void)` | Matching | 100.00% | 56 |
| `cFE3DStateNumPlayers::cFE3DStateNumPlayers(void)` | Matching | 100.00% | 56 |
| `cFE3DStateDifficultSel::cFE3DStateDifficultSel(void)` | Matching | 100.00% | 56 |
| `cFE3DStateTitle type_info function` | Matching | 100.00% | 80 |
| `cFE3DStateEventSel type_info function` | Matching | 100.00% | 80 |
| `cFE3DStateUserName type_info function` | Matching | 100.00% | 80 |
| `cFE3DStateVenueSel type_info function` | Matching | 100.00% | 80 |
| `cFE3DStateDVDContent type_info function` | Matching | 100.00% | 80 |
| `cFE3DStateModeSelect type_info function` | Matching | 100.00% | 80 |
| `cFE3DStateNumPlayers type_info function` | Matching | 100.00% | 80 |
| `cFE3DStateDifficultSel type_info function` | Matching | 100.00% | 80 |
| `cFE3DStateTitle::func_00274DF0(cFE3DState *)` | Matching | 100.00% | 288 |
| `cFE3DStateEventSel::func_00274DF0(cFE3DState *)` | Matching | 100.00% | 224 |
| `cFE3DStateVenueSel::func_00274DF0(cFE3DState *)` | Matching | 100.00% | 208 |
| `cFE3DStateDVDContent::func_00274DF0(cFE3DState *)` | Matching | 100.00% | 128 |
| `cFE3DStateModeSelect::func_00274DF0(cFE3DState *)` | Matching | 100.00% | 288 |
| `cFE3DStateNumPlayers::func_00274DF0(cFE3DState *)` | Matching | 100.00% | 264 |
| `cFE3DStateDifficultSel::func_00274DF0(cFE3DState *)` | Matching | 100.00% | 88 |
| `cFE3DStateTitle::func_00274EC0(cFE3DState *)` | Matching | 100.00% | 128 |
| `cFE3DStateVenueSel::func_00274EC0(cFE3DState *)` | Matching | 100.00% | 136 |
| `cFE3DStateDVDContent::func_00274EC0(cFE3DState *)` | Matching | 100.00% | 72 |
| `cFE3DStateTitle::func_00274F18` | Matching | 100.00% | 128 |
| `cFE3DStateVenueSel::func_00274F18` | Matching | 100.00% | 48 |
| `cFE3DStateDVDContent::func_00275148` | Matching | 100.00% | 2992 |
| `cFE3DStateUserName::func_00275888(cFE3DWidget *)` | Matching | 100.00% | 224 |
| `cFE3DStateDVDContent::func_00275888(cFE3DWidget *)` | Matching | 100.00% | 600 |
| `cFE3DStateEventSel::func_002758C0(cFE3DWidget *, cFE3DWidget *)` | Matching | 100.00% | 248 |
| `cFE3DStateVenueSel::func_002758C0(cFE3DWidget *, cFE3DWidget *)` | Matching | 100.00% | 208 |
| `cFE3DStateDVDContent::func_002758C0(cFE3DWidget *, cFE3DWidget *)` | Matching | 100.00% | 1808 |
| `cFE3DStateModeSelect::func_002758C0(cFE3DWidget *, cFE3DWidget *)` | Matching | 100.00% | 248 |
| `cFE3DStateNumPlayers::func_002758C0(cFE3DWidget *, cFE3DWidget *)` | Matching | 100.00% | 128 |
| `cFE3DStateDifficultSel::func_002758C0(cFE3DWidget *, cFE3DWidget *)` | Matching | 100.00% | 216 |
| `cFE3DStateTitle::func_002759A0(cFE3DWidget *)` | Matching | 100.00% | 32 |
| `cFE3DStateEventSel::func_002759A0(cFE3DWidget *)` | Matching | 100.00% | 128 |
| `cFE3DStateUserName::func_002759A0(cFE3DWidget *)` | Matching | 100.00% | 448 |
| `cFE3DStateVenueSel::func_002759A0(cFE3DWidget *)` | Matching | 100.00% | 160 |
| `cFE3DStateDVDContent::func_002759A0(cFE3DWidget *)` | Matching | 100.00% | 480 |
| `cFE3DStateModeSelect::func_002759A0(cFE3DWidget *)` | Matching | 100.00% | 200 |
| `cFE3DStateNumPlayers::func_002759A0(cFE3DWidget *)` | Matching | 100.00% | 40 |
| `cFE3DStateDVDContent::func_002763A0(cFE3DWidget *)` | Matching | 100.00% | 8 |
| `cFE3DStateDVDContent::func_002763A8(cFE3DWidget *)` | Matching | 100.00% | 8 |
| `cFE3DStateTitle::func_00276418` | Matching | 100.00% | 104 |
| `cFE3DStateEventSel::func_00276418` | Matching | 100.00% | 128 |
| `cFE3DStateModeSelect::func_00276418` | Matching | 100.00% | 128 |
| `cFE3DStateNumPlayers::func_00276418` | Matching | 100.00% | 24 |
| `cFE3DStateTitle::func_00276420` | Matching | 100.00% | 64 |
| `cFE3DStateModeSelect::func_00276420` | Matching | 100.00% | 24 |
| `cFE3DStateNumPlayers::func_00276420` | Matching | 100.00% | 24 |
| `cFE3DStateEventSel::func_00276428` | Matching | 100.00% | 48 |
| `cFE3DStateVenueSel::func_00276428` | Matching | 100.00% | 48 |
| `cFE3DStateModeSelect::func_00276428` | Matching | 100.00% | 24 |
| `cFE3DStateTitle::func_00276430` | Matching | 100.00% | 8 |
| `cFE3DStateEventSel::func_00276430` | Matching | 100.00% | 8 |
| `cFE3DStateUserName::func_00276430` | Matching | 100.00% | 8 |
| `cFE3DStateVenueSel::func_00276430` | Matching | 100.00% | 8 |
| `cFE3DStateDVDContent::func_00276430` | Matching | 100.00% | 8 |
| `cFE3DStateModeSelect::func_00276430` | Matching | 100.00% | 8 |
| `cFE3DStateNumPlayers::func_00276430` | Matching | 100.00% | 8 |
| `cFE3DStateDifficultSel::func_00276430` | Matching | 100.00% | 8 |
| `cFE3DStateTitle::func_00276460` | Matching | 100.00% | 1040 |
| `cFE3DStateEventSel::func_00276460` | Matching | 100.00% | 712 |
| `cFE3DStateVenueSel::func_00276460` | Matching | 100.00% | 504 |
| `cFE3DStateModeSelect::func_00276460` | Matching | 100.00% | 432 |
| `cFE3DStateNumPlayers::func_00276460` | Matching | 100.00% | 544 |
| `cFE3DStateDifficultSel::func_00276460` | Matching | 100.00% | 544 |
| `cFE3DStateTitle::func_002764A0` | Matching | 100.00% | 344 |
| `cFE3DStateEventSel::func_002764A0` | Matching | 100.00% | 696 |
| `cFE3DStateUserName::func_002764A0` | Matching | 100.00% | 152 |
| `cFE3DStateVenueSel::func_002764A0` | Matching | 100.00% | 80 |
| `cFE3DStateDVDContent::func_002764A0` | Matching | 100.00% | 496 |
| `cFE3DStateModeSelect::func_002764A0` | Matching | 100.00% | 216 |
| `cFE3DStateNumPlayers::func_002764A0` | Matching | 100.00% | 96 |
| `cFE3DStateDifficultSel::func_002764A0` | Matching | 100.00% | 104 |
| `cFE3DStateDVDContent::func_00296870(int)` | Matching | 100.00% | 2312 |
| `cFE3DStateDVDContent::func_00297178` | Matching | 100.00% | 3624 |
| `cFE3DStateDVDContent::func_00297FA0` | Matching | 100.00% | 968 |
| `cFE3DStateDVDContent::func_00298368` | Matching | 100.00% | 856 |
| `cFE3DStateDVDContent::func_00299338(cFE3DWidget *)` | Matching | 100.00% | 400 |
| `cFE3DStateDVDContent::func_002994C8(int)` | Matching | 100.00% | 224 |
| `cFE3DStateDVDContent::func_002995A8(char const *)` | Matching | 100.00% | 224 |
| `cFE3DStateDVDContent::func_00299688` | Matching | 100.00% | 120 |
| `cFE3DStateModeSelect::func_0029A7A8(cListNode *)` | Matching | 100.00% | 88 |
| `cFE3DStateNumPlayers::func_0029AD28(cListNode *)` | Matching | 100.00% | 32 |
| `cFE3DStateEventSel::func_0029B5D0(cListNode *)` | Matching | 100.00% | 112 |
| `cFE3DStateDifficultSel::func_0029B9F8(cListNode *)` | Matching | 100.00% | 88 |
| `cFE3DStateVenueSel::func_0029BAA0` | Matching | 100.00% | 240 |
| `cFE3DStateVenueSel::func_0029C010(cFE3DWidget *)` | Matching | 100.00% | 552 |
| `func_0029D730` | Matching (inline copy) | 100.00% | 8 |
| `func_0029D738` | Matching (inline copy) | 100.00% | 8 |
| `func_0029D740` | Matching (inline copy) | 100.00% | 24 |
| `func_0029D758` | Matching | 100.00% | 80 |
| `cFE3DStateUserName::func_0029D7A8(int)` | Matching | 100.00% | 8 |
| `func_0029DCF8` | Matching (inline copy) | 100.00% | 8 |
| `func_0029DD00` | Matching (inline copy) | 100.00% | 80 |
| `func_0029DD50` | Matching (inline copy) | 100.00% | 80 |
| `func_0029DDA0` | Matching (inline copy) | 100.00% | 80 |
| `func_0029DDF0` | Matching (inline copy) | 100.00% | 96 |
| `func_0029DE50` | Matching (inline copy) | 100.00% | 96 |
| `func_0029DEB0` | Matching (inline copy) | 100.00% | 200 |
| `func_0029DF78` | Matching (inline copy) | 100.00% | 216 |
| `func_0029E050` | Matching (inline copy) | 100.00% | 56 |
| `func_0029E088` | Matching (inline copy) | 100.00% | 48 |
| `func_0029E0B8` | Matching (inline copy) | 100.00% | 120 |
| `func_0029E130` | Matching (inline copy) | 100.00% | 120 |
| `func_0029E1A8` | Matching (inline copy) | 100.00% | 8 |
| `func_0029E1B0` | Matching (inline copy) | 100.00% | 80 |
| `func_0029E200` | Matching | 100.00% | 80 |
| `func_0029E250` | Matching (inline copy) | 100.00% | 8 |
| `func_0029E258` | Matching (inline copy) | 100.00% | 8 |
| `func_0029E260` | Matching (inline copy) | 100.00% | 8 |
| `func_0029E268` | Matching (inline copy) | 100.00% | 8 |
| `func_0029E270` | Matching (inline copy) | 100.00% | 8 |
| `func_0029E278` | Matching (inline copy) | 100.00% | 8 |
| `func_0029E280` | Matching (inline copy) | 100.00% | 8 |
| `func_0029E288` | Matching (inline copy) | 100.00% | 8 |
| `func_0029E290` | Matching (inline copy) | 100.00% | 8 |
| `func_0029E298` | Matching (inline copy) | 100.00% | 8 |
| `func_0029E2A0` | Matching (inline copy) | 100.00% | 40 |
| `func_0029E2C8` | Matching (inline copy) | 100.00% | 64 |
| `func_0029E308` | Matching (inline copy) | 100.00% | 232 |
| `func_0029E3F0` | Matching | 100.00% | 80 |
| `func_0029E440` | Matching (inline copy) | 100.00% | 64 |
| `func_0029E480` | Matching | 100.00% | 80 |
| `func_0029E4D0` | Matching (inline copy) | 100.00% | 48 |
| `func_0029E500` | Matching | 100.00% | 80 |
| `func_0029E550` | Matching (inline copy) | 100.00% | 48 |
| `func_0029E580` | Matching | 100.00% | 80 |
| `func_0029E5D0` | Matching (inline copy) | 100.00% | 48 |
| `func_0029E600` | Matching | 100.00% | 80 |
| `func_0029E650` | Matching (inline copy) | 100.00% | 48 |
| `func_0029E680` | Matching | 100.00% | 80 |
| `func_0029E6D0` | Matching (inline copy) | 100.00% | 56 |
| `func_0029E708` | Matching | 100.00% | 80 |
| `func_0029E758` | Matching (inline copy) | 100.00% | 48 |
| `func_0029E788` | Matching | 100.00% | 80 |
| `func_0029E7D8` | Matching (inline copy) | 100.00% | 48 |
| `func_0029E808` | Matching | 100.00% | 80 |
| `func_0029E858` | Matching (inline copy) | 100.00% | 56 |
| `func_0029E890` | Matching | 100.00% | 80 |
| `func_0029E8E0` | Matching | 100.00% | 64 |
| `cFE3DStateUserName::func_00276460` | Partial | 99.76% | 3936 |
| `cFE3DStateDVDContent::func_00276460` | Partial | 99.58% | 10848 |
| `cFE3DStateUserName::func_00274DF0(cFE3DState *)` | Partial | 92.53% | 280 |

### `fe/fe3dwidgets` (descriptive)

254 matching, 2 partial, 5 not started (261 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cFE3DWText::~cFE3DWText(void)` | Matching | 100.00% | 80 |
| `cFE3DWEntry::~cFE3DWEntry(void)` | Matching | 100.00% | 72 |
| `cFE3DWListBox::~cFE3DWListBox(void)` | Matching | 100.00% | 80 |
| `cFE3DTiledIcon::~cFE3DTiledIcon(void)` | Matching | 100.00% | 24 |
| `cFE3DWNameEntry::~cFE3DWNameEntry(void)` | Matching | 100.00% | 72 |
| `cFE3DProgressBar::~cFE3DProgressBar(void)` | Matching | 100.00% | 72 |
| `cFE3DScrollingText::~cFE3DScrollingText(void)` | Matching | 100.00% | 24 |
| `cFE3DWColouredText::~cFE3DWColouredText(void)` | Matching | 100.00% | 24 |
| `cFE3DWSingleLineText::~cFE3DWSingleLineText(void)` | Matching | 100.00% | 24 |
| `cFE3DWBufferedSingleLineText::~cFE3DWBufferedSingleLineText(void)` | Matching | 100.00% | 24 |
| `cFE3DIcon::~cFE3DIcon(void)` | Matching | 100.00% | 24 |
| `global constructors keyed to cFE3DProgressBar::func_002B3950(float)` | Matching | 100.00% | 240 |
| `cFE3DWText::cFE3DWText(void)` | Matching | 100.00% | 448 |
| `cFE3DWText::cFE3DWText(cFE3DState *, cFE3DWidget *, cFont *)` | Matching | 100.00% | 584 |
| `cFE3DWEntry::cFE3DWEntry(void)` | Matching | 100.00% | 440 |
| `cFE3DWEntry::cFE3DWEntry(cFE3DState *, cFE3DWidget *, int, int)` | Matching | 100.00% | 560 |
| `cFE3DWListBox::cFE3DWListBox(void)` | Matching | 100.00% | 448 |
| `cFE3DWListBox::cFE3DWListBox(cFE3DState *, cFE3DWidget *)` | Matching | 100.00% | 448 |
| `cFE3DTiledIcon::cFE3DTiledIcon(void)` | Matching | 100.00% | 520 |
| `cFE3DTiledIcon::cFE3DTiledIcon(cFE3DState *, cFE3DWidget *)` | Matching | 100.00% | 536 |
| `cFE3DWNameEntry::cFE3DWNameEntry(void)` | Matching | 100.00% | 480 |
| `cFE3DWNameEntry::cFE3DWNameEntry(cFE3DState *, cFE3DWidget *, int)` | Matching | 100.00% | 480 |
| `cFE3DProgressBar::cFE3DProgressBar(void)` | Matching | 100.00% | 440 |
| `cFE3DProgressBar::cFE3DProgressBar(cFE3DState *, cFE3DWidget *)` | Matching | 100.00% | 680 |
| `cFE3DScrollingText::cFE3DScrollingText(void)` | Matching | 100.00% | 440 |
| `cFE3DScrollingText::cFE3DScrollingText(cFE3DState *, cFE3DWidget *, cFont *)` | Matching | 100.00% | 576 |
| `cFE3DWColouredText::cFE3DWColouredText(void)` | Matching | 100.00% | 64 |
| `cFE3DWColouredText::cFE3DWColouredText(cFE3DState *, cFE3DWidget *, cFont *)` | Matching | 100.00% | 120 |
| `cFE3DWSingleLineText::cFE3DWSingleLineText(void)` | Matching | 100.00% | 440 |
| `cFE3DWSingleLineText::cFE3DWSingleLineText(cFE3DState *, cFE3DWidget *, cFont *)` | Matching | 100.00% | 496 |
| `cFE3DWBufferedSingleLineText::cFE3DWBufferedSingleLineText(void)` | Matching | 100.00% | 64 |
| `cFE3DWBufferedSingleLineText::cFE3DWBufferedSingleLineText(cFE3DState *, cFE3DWidget *, cFont *)` | Matching | 100.00% | 56 |
| `cFE3DIcon::cFE3DIcon(void)` | Matching | 100.00% | 440 |
| `cFE3DIcon::cFE3DIcon(cFE3DState *, cFE3DWidget *)` | Matching | 100.00% | 512 |
| `cFE3DWText type_info function` | Matching | 100.00% | 80 |
| `cFE3DWEntry type_info function` | Matching | 100.00% | 80 |
| `cFE3DWListBox type_info function` | Matching | 100.00% | 80 |
| `cFE3DTiledIcon type_info function` | Matching | 100.00% | 80 |
| `cFE3DWNameEntry type_info function` | Matching | 100.00% | 80 |
| `cFE3DProgressBar type_info function` | Matching | 100.00% | 80 |
| `cFE3DScrollingText type_info function` | Matching | 100.00% | 80 |
| `cFE3DWColouredText type_info function` | Matching | 100.00% | 80 |
| `cFE3DWSingleLineText type_info function` | Matching | 100.00% | 80 |
| `cFE3DWBufferedSingleLineText type_info function` | Matching | 100.00% | 80 |
| `cFE3DIcon type_info function` | Matching | 100.00% | 80 |
| `cFE3DWEntry::destroyListNode` | Matching | 100.00% | 112 |
| `cFE3DWListBox::destroyListNode` | Matching | 100.00% | 48 |
| `cFE3DWNameEntry::destroyListNode` | Matching | 100.00% | 72 |
| `cFE3DProgressBar::destroyListNode` | Matching | 100.00% | 104 |
| `cFE3DIcon::func_002ADDB0(float, float, int)` | Matching | 100.00% | 144 |
| `cFE3DIcon::func_002ADE40(int, int, float, float)` | Matching | 100.00% | 216 |
| `cFE3DIcon::func_002ADF18` | Matching | 100.00% | 24 |
| `cFE3DIcon::func_002ADF30` | Matching | 100.00% | 24 |
| `cFE3DIcon::func_002ADF48` | Matching | 100.00% | 64 |
| `cFE3DIcon::func_002ADF88` | Matching | 100.00% | 64 |
| `cFE3DWEntry::func_002AE098(int, int)` | Matching | 100.00% | 408 |
| `cFE3DWEntry::func_002AE230(int, int)` | Matching | 100.00% | 400 |
| `cFE3DProgressBar::func_002AE3C0` | Matching | 100.00% | 928 |
| `cFE3DProgressBar::func_002AE760` | Matching | 100.00% | 144 |
| `cFE3DProgressBar::func_002AE7F0` | Matching | 100.00% | 144 |
| `cFE3DWListBox::func_002AFF90(cListNode *)` | Matching | 100.00% | 64 |
| `cFE3DWListBox::func_002AFFD0` | Matching | 100.00% | 48 |
| `cFE3DWNameEntry::func_002B0410` | Matching | 100.00% | 24 |
| `cFE3DWNameEntry::func_002B0428(char)` | Matching | 100.00% | 64 |
| `cFE3DWText::func_002B0F18(unsigned short const *)` | Matching | 100.00% | 80 |
| `func_002B0F68(cFE3DWidget*, int)` | Matching | 100.00% | 80 |
| `func_002B0FB8(cFE3DWidget*, const char*)` | Matching | 100.00% | 80 |
| `cFE3DWText::func_002B1008(unsigned short const *)` | Matching | 100.00% | 104 |
| `cFE3DWText::func_002B1070(int)` | Matching | 100.00% | 88 |
| `cFE3DWText::func_002B10C8(char const *)` | Matching | 100.00% | 112 |
| `cFE3DWSingleLineText::func_002B15D0(unsigned short const *)` | Matching | 100.00% | 24 |
| `cFE3DWBufferedSingleLineText::func_002B15D0(unsigned short const *)` | Matching | 100.00% | 64 |
| `cFE3DWSingleLineText::func_002B15E8(int)` | Matching | 100.00% | 80 |
| `cFE3DWBufferedSingleLineText::func_002B15E8(int)` | Matching | 100.00% | 16 |
| `cFE3DWSingleLineText::func_002B1638(char const *)` | Matching | 100.00% | 24 |
| `cFE3DWBufferedSingleLineText::func_002B1638(char const *)` | Matching | 100.00% | 64 |
| `cFE3DWColouredText::func_002B1A68` | Matching | 100.00% | 184 |
| `cFE3DScrollingText::func_002B1DA0(int)` | Matching | 100.00% | 72 |
| `cFE3DScrollingText::func_002B1DE8` | Matching | 100.00% | 112 |
| `cFE3DScrollingText::func_002B1E58` | Matching | 100.00% | 72 |
| `cFE3DScrollingText::func_002B1EA0` | Matching | 100.00% | 72 |
| `cFE3DScrollingText::func_002B1EE8` | Matching | 100.00% | 192 |
| `cFE3DScrollingText::func_002B1FA8` | Matching | 100.00% | 72 |
| `cFE3DScrollingText::func_002B1FF0(float)` | Matching | 100.00% | 88 |
| `cFE3DScrollingText::func_002B26B0(int)` | Matching | 100.00% | 8 |
| `cFE3DScrollingText::func_002B26B8(int)` | Matching | 100.00% | 8 |
| `cFE3DScrollingText::func_002B26C0` | Matching | 100.00% | 8 |
| `cFE3DScrollingText::func_002B26D8(float)` | Matching | 100.00% | 8 |
| `cFE3DScrollingText::func_002B26E0` | Matching | 100.00% | 8 |
| `cFE3DScrollingText::func_002B26E8` | Matching | 100.00% | 8 |
| `cFE3DScrollingText::func_002B26F0(int)` | Matching | 100.00% | 8 |
| `cFE3DScrollingText::func_002B26F8` | Matching | 100.00% | 8 |
| `cFE3DScrollingText::func_002B2700(int)` | Matching | 100.00% | 8 |
| `cFE3DScrollingText::func_002B2708` | Matching | 100.00% | 8 |
| `cFE3DScrollingText::func_002B2710(int)` | Matching | 100.00% | 8 |
| `cFE3DScrollingText::func_002B2718` | Matching | 100.00% | 8 |
| `cFE3DScrollingText::func_002B2720` | Matching | 100.00% | 8 |
| `cFE3DScrollingText::func_002B2728(int)` | Matching | 100.00% | 8 |
| `cFE3DScrollingText::func_002B2730` | Matching | 100.00% | 8 |
| `cFE3DScrollingText::func_002B2738(float)` | Matching | 100.00% | 8 |
| `cFE3DScrollingText::func_002B2740` | Matching | 100.00% | 8 |
| `cFE3DScrollingText::func_002B2748` | Matching | 100.00% | 8 |
| `cFE3DWNameEntry::func_002B2970(int, char)` | Matching | 100.00% | 16 |
| `cFE3DWNameEntry::func_002B2980(int)` | Matching | 100.00% | 16 |
| `cFE3DWNameEntry::func_002B2A08(cFE3DWidget *)` | Matching | 100.00% | 8 |
| `cFE3DWNameEntry::func_002B2A10(float)` | Matching | 100.00% | 8 |
| `cFE3DWNameEntry::func_002B2A18` | Matching | 100.00% | 8 |
| `cFE3DWNameEntry::func_002B2A20(int)` | Matching | 100.00% | 8 |
| `cFE3DWNameEntry::func_002B2A28` | Matching | 100.00% | 8 |
| `cFE3DWListBox::func_002B2CA8` | Matching | 100.00% | 8 |
| `cFE3DWEntry::func_002B3158` | Matching | 100.00% | 16 |
| `cFE3DWEntry::func_002B3168` | Matching | 100.00% | 16 |
| `cFE3DWEntry::func_002B3178` | Matching | 100.00% | 16 |
| `cFE3DWEntry::func_002B3188` | Matching | 100.00% | 16 |
| `cFE3DWEntry::func_002B3198` | Matching | 100.00% | 16 |
| `cFE3DWEntry::func_002B31A8` | Matching | 100.00% | 16 |
| `cFE3DWEntry::func_002B31B8` | Matching | 100.00% | 16 |
| `cFE3DWEntry::func_002B31C8(int)` | Matching | 100.00% | 8 |
| `cFE3DWEntry::func_002B31D0` | Matching | 100.00% | 8 |
| `cFE3DWEntry::func_002B31D8(t4Vector const &)` | Matching | 100.00% | 16 |
| `cFE3DWEntry::func_002B31E8` | Matching | 100.00% | 16 |
| `cFE3DWEntry::func_002B31F8` | Matching | 100.00% | 16 |
| `cFE3DWEntry::func_002B3208` | Matching | 100.00% | 16 |
| `cFE3DWEntry::func_002B3218` | Matching | 100.00% | 16 |
| `cFE3DWEntry::func_002B3228` | Matching | 100.00% | 16 |
| `cFE3DWEntry::func_002B3238` | Matching | 100.00% | 16 |
| `cFE3DWEntry::func_002B3248` | Matching | 100.00% | 16 |
| `cFE3DWEntry::func_002B3258` | Matching | 100.00% | 16 |
| `cFE3DWEntry::func_002B3268(int)` | Matching | 100.00% | 8 |
| `cFE3DWEntry::func_002B3270` | Matching | 100.00% | 8 |
| `cFE3DWEntry::func_002B3278(t4Vector const &)` | Matching | 100.00% | 16 |
| `cFE3DWEntry::func_002B3288` | Matching | 100.00% | 16 |
| `cFE3DWEntry::func_002B3298(float)` | Matching | 100.00% | 8 |
| `cFE3DWEntry::func_002B32A0` | Matching | 100.00% | 8 |
| `cFE3DWEntry::func_002B32A8(cFE3DWidget *)` | Matching | 100.00% | 80 |
| `cFE3DWEntry::func_002B32F8` | Matching | 100.00% | 8 |
| `cFE3DWEntry::func_002B3300(cFE3DWidget *)` | Matching | 100.00% | 80 |
| `cFE3DWEntry::func_002B3350` | Matching | 100.00% | 8 |
| `cFE3DProgressBar::func_002B37E8(float, float)` | Matching | 100.00% | 16 |
| `cFE3DProgressBar::func_002B37F8(float, float)` | Matching | 100.00% | 16 |
| `cFE3DProgressBar::func_002B3808(int)` | Matching | 100.00% | 8 |
| `cFE3DProgressBar::func_002B3810(int)` | Matching | 100.00% | 8 |
| `cFE3DProgressBar::func_002B3818(int)` | Matching | 100.00% | 8 |
| `cFE3DProgressBar::func_002B3820(float)` | Matching | 100.00% | 64 |
| `cFE3DProgressBar::func_002B3860(float)` | Matching | 100.00% | 64 |
| `cFE3DProgressBar::func_002B38A0(int)` | Matching | 100.00% | 8 |
| `cFE3DProgressBar::func_002B38A8(tVec4F const &)` | Matching | 100.00% | 40 |
| `cFE3DProgressBar::func_002B38D0(tVec4F const &)` | Matching | 100.00% | 40 |
| `cFE3DProgressBar::func_002B38F8(tVec4F const &)` | Matching | 100.00% | 40 |
| `cFE3DProgressBar::func_002B3920(tVec4F const &)` | Matching | 100.00% | 40 |
| `cFE3DProgressBar::func_002B3948(float)` | Matching | 100.00% | 8 |
| `cFE3DProgressBar::func_002B3950(float)` | Matching | 100.00% | 8 |
| `cFE3DProgressBar::func_002B3958(float)` | Matching | 100.00% | 8 |
| `cFE3DProgressBar::func_002B3960(float)` | Matching | 100.00% | 8 |
| `cFE3DProgressBar::func_002B3968(float)` | Matching | 100.00% | 8 |
| `cFE3DProgressBar::func_002B3970(float)` | Matching | 100.00% | 8 |
| `cFE3DProgressBar::func_002B3978` | Matching | 100.00% | 8 |
| `cFE3DProgressBar::func_002B3980` | Matching | 100.00% | 8 |
| `cFE3DProgressBar::func_002B3988` | Matching | 100.00% | 8 |
| `cFE3DProgressBar::func_002B3990` | Matching | 100.00% | 8 |
| `cFE3DProgressBar::func_002B3998` | Matching | 100.00% | 8 |
| `cFE3DProgressBar::func_002B39A0` | Matching | 100.00% | 8 |
| `cFE3DProgressBar::func_002B39A8` | Matching | 100.00% | 8 |
| `cFE3DProgressBar::func_002B39B0` | Matching | 100.00% | 8 |
| `cFE3DProgressBar::func_002B3EC8(cFE3DWidget *)` | Matching | 100.00% | 8 |
| `cFE3DProgressBar::func_002B3ED0` | Matching | 100.00% | 8 |
| `cFE3DProgressBar::func_002B3ED8(cFE3DWidget *)` | Matching | 100.00% | 8 |
| `cFE3DProgressBar::func_002B3EE0` | Matching | 100.00% | 8 |
| `cFE3DTiledIcon::func_002B3F40(float, float)` | Matching | 100.00% | 16 |
| `cFE3DTiledIcon::func_002B3F50` | Matching | 100.00% | 8 |
| `cFE3DTiledIcon::func_002B3F58` | Matching | 100.00% | 8 |
| `cFE3DIcon::func_002B43F0(int)` | Matching | 100.00% | 8 |
| `cFE3DIcon::func_002B43F8(int)` | Matching | 100.00% | 8 |
| `cFE3DIcon::func_002B4400` | Matching | 100.00% | 8 |
| `cFE3DWColouredText::func_002B4858(tVec4F)` | Matching | 100.00% | 80 |
| `cFE3DWColouredText::func_002B48A8` | Matching | 100.00% | 8 |
| `cFE3DWBufferedSingleLineText::func_002B4940` | Matching | 100.00% | 8 |
| `cFE3DWSingleLineText::func_002B4A28` | Matching | 100.00% | 8 |
| `cFE3DWSingleLineText::func_002B4A30` | Matching | 100.00% | 8 |
| `cFE3DWSingleLineText::func_002B4A38` | Matching | 100.00% | 8 |
| `cFE3DWSingleLineText::func_002B4A40` | Matching | 100.00% | 8 |
| `cFE3DWSingleLineText::func_002B4A48` | Matching | 100.00% | 8 |
| `cFE3DWSingleLineText::func_002B4A50` | Matching | 100.00% | 48 |
| `cFE3DWSingleLineText::func_002B4A80(float)` | Matching | 100.00% | 8 |
| `cFE3DWSingleLineText::func_002B4A88` | Matching | 100.00% | 8 |
| `cFE3DWSingleLineText::func_002B4A90(int)` | Matching | 100.00% | 8 |
| `cFE3DWSingleLineText::func_002B4A98` | Matching | 100.00% | 8 |
| `cFE3DWSingleLineText::func_002B4AA0(cFont *)` | Matching | 100.00% | 8 |
| `cFE3DWSingleLineText::func_002B4AA8` | Matching | 100.00% | 8 |
| `cFE3DWText::func_002B4CC0(float)` | Matching | 100.00% | 8 |
| `cFE3DWText::func_002B4CC8(float)` | Matching | 100.00% | 16 |
| `cFE3DWText::func_002B4CD8` | Matching | 100.00% | 16 |
| `cFE3DWText::func_002B4DE0(bool)` | Matching | 100.00% | 8 |
| `cFE3DWText::func_002B4DE8` | Matching | 100.00% | 8 |
| `cFE3DWText::func_002B4E60(int)` | Matching | 100.00% | 64 |
| `cFE3DWText::func_002B4EA0` | Matching | 100.00% | 8 |
| `cFE3DWText::func_002B4EA8(bool)` | Matching | 100.00% | 16 |
| `cFE3DWText::func_002B4EB8` | Matching | 100.00% | 8 |
| `cFE3DWText::func_002B4EC0(cFont *)` | Matching | 100.00% | 8 |
| `cFE3DWText::func_002B4EC8` | Matching | 100.00% | 8 |
| `cFE3DWText::unknownSlot11` | Matching | 100.00% | 160 |
| `cFE3DWEntry::unknownSlot11` | Matching | 100.00% | 200 |
| `cFE3DWListBox::unknownSlot11` | Matching | 100.00% | 168 |
| `cFE3DTiledIcon::unknownSlot11` | Matching | 100.00% | 208 |
| `cFE3DWNameEntry::unknownSlot11` | Matching | 100.00% | 808 |
| `cFE3DProgressBar::unknownSlot11` | Matching | 100.00% | 1704 |
| `cFE3DScrollingText::unknownSlot11` | Matching | 100.00% | 928 |
| `cFE3DWColouredText::unknownSlot11` | Matching | 100.00% | 648 |
| `cFE3DWSingleLineText::unknownSlot11` | Matching | 100.00% | 304 |
| `cFE3DIcon::unknownSlot11` | Matching | 100.00% | 200 |
| `cFE3DWText::unknownSlot12` | Matching | 100.00% | 40 |
| `cFE3DWEntry::unknownSlot12` | Matching | 100.00% | 128 |
| `cFE3DWNameEntry::unknownSlot12` | Matching | 100.00% | 112 |
| `cFE3DScrollingText::unknownSlot12` | Matching | 100.00% | 240 |
| `cFE3DWColouredText::unknownSlot12` | Matching | 100.00% | 8 |
| `cFE3DWSingleLineText::unknownSlot12` | Matching | 100.00% | 40 |
| `cFE3DWText::unknownSlot13(t4Vector const &)` | Matching | 100.00% | 80 |
| `cFE3DWEntry::unknownSlot13(t4Vector const &)` | Matching | 100.00% | 128 |
| `cFE3DIcon::unknownSlot19` | Matching | 100.00% | 8 |
| `cFE3DTiledIcon::unknownSlot20` | Matching | 100.00% | 8 |
| `cFE3DWEntry::unknownSlot22` | Matching | 100.00% | 8 |
| `cFE3DProgressBar::unknownSlot23` | Matching | 100.00% | 8 |
| `cFE3DWText::unknownSlot24` | Matching | 100.00% | 8 |
| `cFE3DWColouredText::unknownSlot25` | Matching | 100.00% | 8 |
| `cFE3DWNameEntry::unknownSlot26` | Matching | 100.00% | 8 |
| `cFE3DWEntry::unknownSlot28(tFE3DUnknown74 const *)` | Matching | 100.00% | 64 |
| `cFE3DWListBox::unknownSlot28(tFE3DUnknown74 const *)` | Matching | 100.00% | 288 |
| `cFE3DProgressBar::unknownSlot28(tFE3DUnknown74 const *)` | Matching | 100.00% | 400 |
| `cFE3DScrollingText::unknownSlot28(tFE3DUnknown74 const *)` | Matching | 100.00% | 176 |
| `cFE3DWEntry::unknownSlot29(int)` | Matching | 100.00% | 112 |
| `cFE3DWEntry::unknownSlot31(int)` | Matching | 100.00% | 112 |
| `cFE3DWEntry::unknownSlot32(tVec4F const &)` | Matching | 100.00% | 136 |
| `cFE3DWEntry::unknownSlot33(tVec4F const &)` | Matching | 100.00% | 136 |
| `cFE3DWEntry::unknownSlot34(tVec4F const &)` | Matching | 100.00% | 136 |
| `cFE3DWEntry::unknownSlot35(tVec4F const &)` | Matching | 100.00% | 136 |
| `cFE3DWText::unknownSlot37(t4Vector *)` | Matching | 100.00% | 120 |
| `cFE3DWEntry::unknownSlot37(t4Vector *)` | Matching | 100.00% | 624 |
| `cFE3DWListBox::unknownSlot37(t4Vector *)` | Matching | 100.00% | 56 |
| `cFE3DWNameEntry::unknownSlot37(t4Vector *)` | Matching | 100.00% | 120 |
| `cFE3DScrollingText::unknownSlot37(t4Vector *)` | Matching | 100.00% | 16 |
| `cFE3DWColouredText::unknownSlot37(t4Vector *)` | Matching | 100.00% | 104 |
| `cFE3DWSingleLineText::unknownSlot37(t4Vector *)` | Matching | 100.00% | 240 |
| `cFE3DWText::unknownSlot38(t4Vector const &)` | Matching | 100.00% | 88 |
| `cFE3DScrollingText::unknownSlot38(t4Vector const &)` | Matching | 100.00% | 56 |
| `cFE3DWText::unknownSlot39` | Matching | 100.00% | 80 |
| `cFE3DWEntry::unknownSlot39` | Matching | 100.00% | 792 |
| `cFE3DProgressBar::unknownSlot39` | Matching | 100.00% | 8 |
| `cFE3DScrollingText::unknownSlot39` | Matching | 100.00% | 64 |
| `cFE3DWColouredText::unknownSlot39` | Matching | 100.00% | 40 |
| `cFE3DWSingleLineText::unknownSlot39` | Matching | 100.00% | 72 |
| `cFE3DWEntry::unknownSlot3(int)` | Matching | 100.00% | 104 |
| `cFE3DWEntry::unknownSlot4(int)` | Matching | 100.00% | 104 |
| `cFE3DWText::unknownSlot9(tVec4F const &)` | Matching | 100.00% | 112 |
| `cFE3DWEntry::unknownSlot9(tVec4F const &)` | Matching | 100.00% | 136 |
| `cFE3DWEntry::unknownSlot36(t4Vector *, t4Vector *)` | Partial | 98.85% | 768 |
| `cFE3DWNameEntry::unknownSlot28(tFE3DUnknown74 const *)` | Partial | 98.06% | 832 |

### `gamesock/string_`

64 matching, 1 partial, 1 not started (66 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `CString::Length(void) const` | Matching | 100.00% | 8 |
| `CString::Set(void *, unsigned int)` | Matching | 100.00% | 184 |
| `CString::Valid(void) const` | Matching | 100.00% | 16 |
| `C8bitBuffer::~C8bitBuffer(void)` | Matching | 100.00% | 104 |
| `CString::~CString(void)` | Matching | 100.00% | 80 |
| `C8bitBuffer::C8bitBuffer(void)` | Matching | 100.00% | 24 |
| `C8bitBuffer::C8bitBuffer(CString const &)` | Matching | 100.00% | 56 |
| `CString::CString(void)` | Matching | 100.00% | 24 |
| `CString::CString(unsigned short const *, unsigned int)` | Matching | 100.00% | 128 |
| `CString::CString(char const *)` | Matching | 100.00% | 200 |
| `CString::CString(char const *, unsigned int)` | Matching | 100.00% | 168 |
| `CString::CString(CString const &)` | Matching | 100.00% | 120 |
| `CString::CString(char)` | Matching | 100.00% | 80 |
| `CString::CString(int)` | Matching | 100.00% | 80 |
| `CString::operator=(char const *)` | Matching | 100.00% | 168 |
| `CString::operator=(CString const &)` | Matching | 100.00% | 128 |
| `CString::operator=(char)` | Matching | 100.00% | 72 |
| `CString::operator==(char const *) const` | Matching | 100.00% | 200 |
| `CString::operator==(CString const &) const` | Matching | 100.00% | 184 |
| `CString::operator==(char) const` | Matching | 100.00% | 104 |
| `CString::operator!=(char const *) const` | Matching | 100.00% | 32 |
| `CString::operator!=(CString const &) const` | Matching | 100.00% | 32 |
| `CString::operator!=(char) const` | Matching | 100.00% | 40 |
| `C8bitBuffer type_info function` | Matching | 100.00% | 64 |
| `CString::func_002B83D0(void) const` | Matching | 100.00% | 72 |
| `CString::func_002B8418(char *, unsigned int) const` | Matching | 100.00% | 152 |
| `CString::func_002B84B0(void) const` | Matching | 100.00% | 200 |
| `CString::func_002B8578(CString const &)` | Matching | 100.00% | 128 |
| `CString::func_002B85F8(char)` | Matching | 100.00% | 96 |
| `CString::func_002B8658(char const *)` | Matching | 100.00% | 160 |
| `CString::func_002B8948(void) const` | Matching | 100.00% | 8 |
| `CString::func_002B8950(unsigned int)` | Matching | 100.00% | 112 |
| `CString::func_002B89D0` | Matching | 100.00% | 64 |
| `CString::func_002B8A18(CString const &, unsigned int *) const` | Matching | 100.00% | 264 |
| `CString::func_002B8B20(CString const &, unsigned int *) const` | Matching | 100.00% | 224 |
| `CString::func_002B8C00(CString const &)` | Matching | 100.00% | 72 |
| `CString::func_002B8C48(void) const` | Matching | 100.00% | 48 |
| `CString::func_002B8C78(void) const` | Matching | 100.00% | 56 |
| `CString::func_002B8CB0(unsigned int) const` | Matching | 100.00% | 160 |
| `CString::func_002B8D50(unsigned int) const` | Matching | 100.00% | 192 |
| `CString::func_002B8E10(unsigned int) const` | Matching | 100.00% | 88 |
| `CString::func_002B8E68(unsigned int, unsigned int) const` | Matching | 100.00% | 288 |
| `CString::func_002B8F88` | Matching | 100.00% | 120 |
| `CString::func_002B9000` | Matching | 100.00% | 40 |
| `CString::func_002B9028` | Matching | 100.00% | 184 |
| `CString::func_002B90E0` | Matching | 100.00% | 200 |
| `CString::func_002B91A8(CString const &)` | Matching | 100.00% | 176 |
| `CString::func_002B9258(CString const &, CString const &)` | Matching | 100.00% | 344 |
| `CString::func_002B93B0(void) const` | Matching | 100.00% | 80 |
| `CString::func_002B9400(void) const` | Matching | 100.00% | 88 |
| `CString::func_002B9458(char const *, ...)` | Matching | 100.00% | 200 |
| `CString::func_002B9520(void *) const` | Matching | 100.00% | 120 |
| `CString::func_002B9598(void) const` | Matching | 100.00% | 56 |
| `CString::func_002B9688(int) const` | Matching | 100.00% | 112 |
| `CString::func_002B96F8(tPackedString *)` | Matching | 100.00% | 120 |
| `CString::func_002B9770(int) const` | Matching | 100.00% | 88 |
| `CString::func_002B97C8(tPackedString *)` | Matching | 100.00% | 24 |
| `CString::func_002B97E0(int, tPackedString *) const` | Matching | 100.00% | 240 |
| `CString::func_002B98D0(tPackedString *)` | Matching | 100.00% | 192 |
| `CString::func_002B9990(CString const &)` | Matching | 100.00% | 104 |
| `CString::func_002B9B08` | Matching | 100.00% | 744 |
| `C8bitBuffer::unknownSlot1(unsigned int)` | Matching | 100.00% | 48 |
| `C8bitBuffer::unknownSlot2` | Matching | 100.00% | 8 |
| `C8bitBuffer::unknownSlot3(CString const &)` | Matching | 100.00% | 176 |
| `CString::func_002B99F8(CString &, bool)` | Partial | 89.25% | 272 |

### `input/input`

29 matching, 0 partial, 1 not started (30 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cInput type_info function` | Matching | 100.00% | 64 |
| `cInput::func_00179860(int)` | Matching | 100.00% | 48 |
| `cInput::func_00179890(int)` | Matching | 100.00% | 56 |
| `cInput::func_001798C8(int)` | Matching | 100.00% | 56 |
| `cInput::func_00179900(int)` | Matching | 100.00% | 64 |
| `cInput::func_00179940(int)` | Matching | 100.00% | 328 |
| `cInputParserUnknown::func_00179A88(int)` | Matching | 100.00% | 144 |
| `cInputParserUnknown::func_00179B18` | Matching | 100.00% | 640 |
| `cInputParserUnknown::func_00179D98(char const *)` | Matching | 100.00% | 200 |
| `cInputParserUnknown::func_00179E60(char const *)` | Matching | 100.00% | 336 |
| `cInputParserUnknown::func_00179FB0(char const *, char const *)` | Matching | 100.00% | 104 |
| `cInputParserUnknown::func_0017A018(int)` | Matching | 100.00% | 16 |
| `cInputParserUnknown::func_0017A028(int)` | Matching | 100.00% | 16 |
| `cInputParserUnknown::func_0017A038(char const *, char const *)` | Matching | 100.00% | 104 |
| `cInputParserUnknown::func_0017A0A0(char const *, char const *)` | Matching | 100.00% | 104 |
| `cInputParserUnknown::func_0017A108(int)` | Matching | 100.00% | 16 |
| `cInputParserUnknown::func_0017A118(int)` | Matching | 100.00% | 16 |
| `cInputParserUnknown::func_0017A128(int)` | Matching | 100.00% | 16 |
| `cInputParserUnknown::func_0017A138(int)` | Matching | 100.00% | 16 |
| `cInputParserUnknown::func_0017A148` | Matching | 100.00% | 96 |
| `cInputParserUnknown::func_0017A1A8` | Matching | 100.00% | 96 |
| `cInputParserUnknown::func_0017A208` | Matching | 100.00% | 136 |
| `cInput::func_0017A290(unsigned int *, int *, cInput::tAxis *)` | Matching | 100.00% | 104 |
| `cInput::func_0017A2F8(unsigned int *, int *, cInput::tAxis *)` | Matching | 100.00% | 96 |
| `cInput::func_0017A358(int)` | Matching | 100.00% | 16 |
| `cInput::func_0017A368(int)` | Matching | 100.00% | 16 |
| `cInput::func_0017A378` | Matching | 100.00% | 8 |
| `cInput::func_0017A380` | Matching | 100.00% | 16 |
| `cInput::func_0017A390` | Matching | 100.00% | 16 |

### `input/ps2pad`

38 matching, 0 partial, 0 not started (38 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cPadCache::GetInputs` | Matching | 100.00% | 240 |
| `cPadCache::GetPad(int)` | Matching | 100.00% | 16 |
| `cPadCache::ReadPads` | Matching | 100.00% | 216 |
| `cPadDevice::~cPadDevice(void)` | Matching | 100.00% | 40 |
| `cPadDevice::cPadDevice(void)` | Matching | 100.00% | 80 |
| `cPadDevice type_info function` | Matching | 100.00% | 64 |
| `cPadCache::func_0017A658` | Matching | 100.00% | 16 |
| `cPadCache::func_0017A840(int *)` | Matching | 100.00% | 88 |
| `cPadCache::func_0017A898(int)` | Matching | 100.00% | 24 |
| `cPadCache::func_0017A8B0` | Matching | 100.00% | 168 |
| `cPadDevice::func_0017A958` | Matching | 100.00% | 176 |
| `cPadDevice::func_0017AA58(int, int)` | Matching | 100.00% | 8 |
| `cPadDevice::func_0017AA60(int, float)` | Matching | 100.00% | 8 |
| `cPadDevice::func_0017AA68(int)` | Matching | 100.00% | 8 |
| `cPadDevice::func_0017AA70(int)` | Matching | 100.00% | 16 |
| `cPadDevice::func_0017AA80(tPadDeviceState *)` | Matching | 100.00% | 8 |
| `cPadDevice::func_0017AA88(tPadDeviceState *)` | Matching | 100.00% | 8 |
| `cPadDevice::func_0017AA90(int)` | Matching | 100.00% | 8 |
| `cPadDevice::func_0017AA98(int)` | Matching | 100.00% | 8 |
| `cPadDevice::func_0017AAA0` | Matching | 100.00% | 24 |
| `cPadDevice::func_0017AAB8(int)` | Matching | 100.00% | 24 |
| `cPadDevice::func_0017AAD0` | Matching | 100.00% | 8 |
| `cPadDevice::func_0017AAD8` | Matching | 100.00% | 8 |
| `cPadDevice::func_0017AAE0` | Matching | 100.00% | 8 |
| `cPadDevice::func_0017AAE8` | Matching | 100.00% | 8 |
| `cPadDevice::func_0017AAF0` | Matching | 100.00% | 8 |
| `cPadDevice::func_0017AAF8` | Matching | 100.00% | 8 |
| `cPadDevice::func_0017AB00` | Matching | 100.00% | 8 |
| `cPadDevice::func_0017AB08` | Matching | 100.00% | 8 |
| `cPadDevice::func_0017AB10` | Matching | 100.00% | 24 |
| `cPadDevice::func_0017AB28` | Matching | 100.00% | 24 |
| `cPadDevice::func_0017AB40` | Matching | 100.00% | 8 |
| `cPadDevice::func_0017AB48` | Matching | 100.00% | 8 |
| `cPadDevice::func_0017AB50` | Matching | 100.00% | 8 |
| `func_0017ABC0` | Matching (inline copy) | 100.00% | 64 |
| `func_0017AC00` | Matching (inline copy) | 100.00% | 64 |
| `cPadCache::init` | Matching | 100.00% | 416 |
| `cPadCache::purge` | Matching | 100.00% | 152 |

### `intersect/aifwddiff`

20 matching, 0 partial, 0 not started (20 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cAIFwdDiffCache::~cAIFwdDiffCache(void)` | Matching | 100.00% | 24 |
| `cBxCache::~cBxCache(void)` | Matching | 100.00% | 88 |
| `cAIFwdDiffCache::cAIFwdDiffCache(void)` | Matching | 100.00% | 56 |
| `cBxCache::cBxCache(void)` | Matching | 100.00% | 40 |
| `cAIFwdDiffCache type_info function` | Matching | 100.00% | 80 |
| `cBxCache type_info function` | Matching | 100.00% | 64 |
| `cBxCache::func_00251C20(int, int)` | Matching | 100.00% | 248 |
| `cBxCache::func_00251D18` | Matching | 100.00% | 88 |
| `cBxCache::func_00251D70` | Matching | 100.00% | 72 |
| `cBxCache::func_00251DB8` | Matching | 100.00% | 168 |
| `cBxCache::func_00251E60(int)` | Matching | 100.00% | 72 |
| `cAIFwdDiffCache::func_00251EF8(int)` | Matching | 100.00% | 88 |
| `cAIFwdDiffCache::func_00251F50(tPatchRecord const *, tAIFwdDiff **)` | Matching | 100.00% | 216 |
| `cAIFwdDiffCache::func_00252028(tAIFwdDiff *)` | Matching | 100.00% | 120 |
| `cAIFwdDiffCache::func_002520A0` | Matching | 100.00% | 32 |
| `cAIFwdDiffCache::func_002520C0` | Matching | 100.00% | 8 |
| `cBxCache::func_00252118` | Matching | 100.00% | 8 |
| `cBxCache::func_00252120` | Matching | 100.00% | 8 |
| `func_00252168(void*)` | Matching (inline copy) | 100.00% | 64 |
| `func_002521A8(void*)` | Matching (inline copy) | 100.00% | 64 |

### `intersect/bxtree`

9 matching, 0 partial, 1 not started (10 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `bxSphereTree::Draw` | Matching | 100.00% | 88 |
| `bxSphereTree::Is2SidedTriCollision(t4Vector const &, t4Vector const &, t4Vector const &, t4Vector const &, t4Vector &, t4Vector &)` | Matching | 100.00% | 312 |
| `bxSphereTree::IsRiderTreeCollision(cBoarderSphereTree const *, t4Vector &, t4Vector &)` | Matching | 100.00% | 280 |
| `bxSphereTree::Load(unsigned char *, int)` | Matching | 100.00% | 360 |
| `bxSphereTree::~bxSphereTree(void)` | Matching | 100.00% | 24 |
| `bxSphereTree::operator=(bxSphereTree const &)` | Matching | 100.00% | 344 |
| `bxSphereTree type_info function` | Matching | 100.00% | 80 |
| `bxSphereTree::drawLeaves(int, t4Vector const &, int, int)` | Matching | 100.00% | 400 |
| `func_002391C8(bool)` | Matching | 100.00% | 8 |

### `intersect/riderspheretree`

21 matching, 0 partial, 0 not started (21 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cBoarderSphereTree::ApplyOffset(t4Vector const &)` | Matching | 100.00% | 80 |
| `cBoarderSphereTree::ApplyTransform(t4Matrix const &)` | Matching | 100.00% | 152 |
| `cBoarderSphereTree::Draw(void) const` | Matching | 100.00% | 256 |
| `cBoarderSphereTree::GetBoundBox(tBoundBox &) const` | Matching | 100.00% | 216 |
| `cBoarderSphereTree::GetMaskBoundBox(t4Vector &, t4Vector &) const` | Matching | 100.00% | 464 |
| `cBoarderSphereTree::Is2SidedTriCollision(t4Vector const &, t4Vector const &, t4Vector const &, t4Vector const &, t4Vector &, t4Vector &)` | Matching | 100.00% | 2288 |
| `cBoarderSphereTree::IsBoxCollision(t3Vector const &, t3Vector const &, t4Vector &, t4Vector &)` | Matching | 100.00% | 408 |
| `cBoarderSphereTree::IsRiderCollision(cBoarderSphereTree const &, t4Vector &, t4Vector &)` | Matching | 100.00% | 440 |
| `cBoarderSphereTree::IsTriCollision(t4Vector const &, t4Vector const &, t4Vector const &, t4Vector const &, t4Vector &, t4Vector &)` | Matching | 100.00% | 2248 |
| `cBoarderSphereTree::Update` | Matching | 100.00% | 664 |
| `cBoarderSphereTree::~cBoarderSphereTree(void)` | Matching | 100.00% | 32 |
| `cBoarderSphereTree::cBoarderSphereTree(void)` | Matching | 100.00% | 56 |
| `cBoarderSphereTree::cBoarderSphereTree(cBoarderSphereTree const &)` | Matching | 100.00% | 80 |
| `cBoarderSphereTree::operator=(cBoarderSphereTree const &)` | Matching | 100.00% | 96 |
| `cBoarderSphereTree::func_00236050(float)` | Matching | 100.00% | 216 |
| `cBoarderSphereTree::func_00236128(t4Matrix *)` | Matching | 100.00% | 8 |
| `func_00236530(const cBoarderSphereTree*, float&, t4Vector&, float*)` | Matching | 100.00% | 552 |
| `cBoarderSphereTree::func_00237480(t4Vector const &, t4Vector const &, t4Vector const &, t4Vector const &, t4Vector &, t4Vector &)` | Matching | 100.00% | 2256 |
| `cBoarderSphereTree::func_002387D8(t4Vector const &, float, t4Vector &, t4Vector &)` | Matching | 100.00% | 424 |
| `func_00238A80(const t4Vector&, float)` | Matching (inline copy) | 100.00% | 48 |
| `func_00238AB0(void*)` | Matching (inline copy) | 100.00% | 64 |

### `intersect/tree`

30 matching, 0 partial, 0 not started (30 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `SphereTree::AddOffset(t4Vector const &)` | Matching | 100.00% | 128 |
| `SphereTree::GetCenterOfMass(void) const` | Matching | 100.00% | 16 |
| `SphereTree::GetCenter(void) const` | Matching | 100.00% | 8 |
| `SphereTree::GetInvMomentOfInertia(void) const` | Matching | 100.00% | 16 |
| `SphereTree::GetMomentOfInertia(void) const` | Matching | 100.00% | 16 |
| `SphereTree::GetRadius(void) const` | Matching | 100.00% | 72 |
| `SphereTree::IsBoxCollision(t3Vector const &, t3Vector const &, t4Vector &, t4Vector &)` | Matching | 100.00% | 176 |
| `SphereTree::IsPlaneCollision(t4Vector const &, t4Vector &, t4Vector &)` | Matching | 100.00% | 208 |
| `SphereTree::IsSphereCollision(t4Vector const &, float, t4Vector &, t4Vector &)` | Matching | 100.00% | 176 |
| `SphereTree::IsTreeCollision(SphereTree &, t4Vector &, t4Vector &)` | Matching | 100.00% | 224 |
| `SphereTree::IsTriCollision(t4Vector const &, t4Vector const &, t4Vector const &, t4Vector const &, t4Vector &, t4Vector &)` | Matching | 100.00% | 256 |
| `SphereTree::TransformRel(t4Matrix const &)` | Matching | 100.00% | 472 |
| `SphereTree::~SphereTree(void)` | Matching | 100.00% | 24 |
| `SphereTreeBufCache::~SphereTreeBufCache(void)` | Matching | 100.00% | 40 |
| `SphereTree::SphereTree(void)` | Matching | 100.00% | 144 |
| `SphereTree type_info function` | Matching | 100.00% | 88 |
| `SphereTreeBufCache type_info function` | Matching | 100.00% | 64 |
| `SphereTree::checkPlaneCollision(t4Vector const &, t4Vector const &, int, int, t4Vector &, t4Vector &)` | Matching | 100.00% | 552 |
| `SphereTree::checkTriCollision(t4Vector const &, t4Vector const &, t4Vector const &, t4Vector const &, t4Vector const &, int, int, t4Vector &, t4Vector &)` | Matching | 100.00% | 1528 |
| `func_00239960(unsigned char *, unsigned char *, int, int)` | Matching | 100.00% | 448 |
| `SphereTree::func_00239D18(t4Vector const &)` | Matching | 100.00% | 72 |
| `SphereTree::func_00239D60(t4Matrix const &)` | Matching | 100.00% | 552 |
| `func_0023B588` | Matching (inline copy) | 100.00% | 48 |
| `func_0023B5B8` | Matching (inline copy) | 100.00% | 64 |
| `SphereTree::isBoxCollision(t3Vector const &, t3Vector const &, t4Vector const &, int, int, t4Vector &, t4Vector &) const` | Matching | 100.00% | 472 |
| `SphereTree::isSphereCollision(t4Vector const &, float, t4Vector const &, int, int, t4Vector &, t4Vector &) const` | Matching | 100.00% | 632 |
| `SphereTree::isSphereInsideTri(t4Vector const &, t4Vector const &, t4Vector const &, t4Vector const &, float) const` | Matching | 100.00% | 56 |
| `SphereTree::isTreeCollision(SphereTree const &, t4Vector const &, int, int, t4Vector &, t4Vector &) const` | Matching | 100.00% | 440 |
| `SphereTree::populateSortAxis(t4Vector const &)` | Matching | 100.00% | 192 |
| `sphTreeUnRLE(unsigned char *, unsigned char *)` | Matching | 100.00% | 136 |

### `intersect/treedef`

4 matching, 0 partial, 0 not started (4 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `global constructors keyed to func_0023B5F8(t3Vector const &, t3Vector const &, t3Vector const &, t3Vector const &, float)` | Matching | 100.00% | 192 |
| `func_0023B5F8(t3Vector const &, t3Vector const &, t3Vector const &, t3Vector const &, float)` | Matching | 100.00% | 184 |
| `gIsBoxSphereInt(t3Vector const &, t3Vector const &, t4Vector const &, float, t4Vector &, t4Vector &, float &)` | Matching | 100.00% | 968 |
| `gIsPointInsideTri(t4Vector const &, t4Vector const &, t4Vector const &, t4Vector const &, float)` | Matching | 100.00% | 56 |

### `intersect/worldboarder` (descriptive)

15 matching, 0 partial, 0 not started (15 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cWorldBoarder::GetIdealParam(void) const` | Matching | 100.00% | 48 |
| `cWorldBoarder::Is2SidedTriInt(t4Vector const &, t4Vector const &, t4Vector const &, t4Vector const &, t4Vector &, t4Vector &, float &) const` | Matching | 100.00% | 168 |
| `cWorldBoarder::IsBoxInt(t3Vector const &, t3Vector const &, t4Vector *, t4Vector *, float *) const` | Matching | 100.00% | 168 |
| `cWorldBoarder::IsSphTreeInt(bxSphereTree *, t4Vector *, t4Vector *, float *) const` | Matching | 100.00% | 176 |
| `cWorldBoarder::IsTriInt(t4Vector const &, t4Vector const &, t4Vector const &, t4Vector const &, t4Vector &, t4Vector &, float &) const` | Matching | 100.00% | 200 |
| `cWorldBoarder::Transform(t4Matrix const &)` | Matching | 100.00% | 96 |
| `cWorldBoarder::UnTransform` | Matching | 100.00% | 16 |
| `cWorldBoarder::~cWorldBoarder(void)` | Matching | 100.00% | 96 |
| `cWorldBoarder::cWorldBoarder(cBoarderSphereTree *, bool)` | Matching | 100.00% | 176 |
| `cWorldBoarder type_info function` | Matching | 100.00% | 80 |
| `cWorldBoarder::func_00257C80(int)` | Matching | 100.00% | 8 |
| `cWorldBoarder::func_00257C88(t4Vector const &)` | Matching | 100.00% | 24 |
| `func_00257D50(const t4Vector&, float)` | Matching | 100.00% | 48 |
| `func_00257D80(void*)` | Matching | 100.00% | 64 |
| `cWorldBoarder::func_0025D7A8(t4Vector const &, float)` | Matching | 100.00% | 88 |

### `intersect/worldinttypes`

8 matching, 1 partial, 0 not started (9 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cWorldIntersectType::IntersectSubPatch(tPatchRecord const *, float, float, t4Vector &, t4Vector &, float &) const` | Matching | 100.00% | 8 |
| `cWorldIntersectType::IsInBox(t3Vector const &, t3Vector const &) const` | Matching | 100.00% | 160 |
| `cWorldIntersectType::IsInBox(t4Vector const &, t4Vector const &) const` | Matching | 100.00% | 160 |
| `cWorldIntersectType::IsMeshInt(tPolyModelMesh const *, bool, t4Vector *, t4Vector *, float *)` | Matching | 100.00% | 480 |
| `cWorldIntersectType type_info function` | Matching | 100.00% | 64 |
| `cWorldIntersectType::func_0025D5B8(void) const` | Matching | 100.00% | 8 |
| `cWorldIntersectType::func_0025D700(t4Vector const &, t4Vector const &) const` | Matching | 100.00% | 160 |
| `cWorldIntersectType::func_0025D7A8(t4Vector const &, float)` | Matching | 100.00% | 8 |
| `cWorldIntersectType::IsPatchInt(tPatchRecord const *, tAIFwdDiff *, t4Vector &, t4Vector &, float &, tIntHint *)` | Partial | 98.81% | 3088 |

### `intersect/worldline`

9 matching, 0 partial, 1 not started (10 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cWorldLine::GetIdealParam(void) const` | Matching | 100.00% | 8 |
| `cWorldLine::IntersectSubPatch(tPatchRecord const *, float, float, t4Vector &, t4Vector &, float &) const` | Matching | 100.00% | 3208 |
| `cWorldLine::Is2SidedTriInt(t4Vector const &, t4Vector const &, t4Vector const &, t4Vector const &, t4Vector &, t4Vector &, float &) const` | Matching | 100.00% | 296 |
| `cWorldLine::IsBoxInt(t3Vector const &, t3Vector const &, t4Vector *, t4Vector *, float *) const` | Matching | 100.00% | 776 |
| `cWorldLine::IsSphTreeInt(bxSphereTree *, t4Vector *, t4Vector *, float *) const` | Matching | 100.00% | 8 |
| `cWorldLine::IsTriInt(t4Vector const &, t4Vector const &, t4Vector const &, t4Vector const &, t4Vector &, t4Vector &, float &) const` | Matching | 100.00% | 312 |
| `cWorldLine::Transform(t4Matrix const &)` | Matching | 100.00% | 128 |
| `cWorldLine::UnTransform` | Matching | 100.00% | 24 |
| `cWorldLine type_info function` | Matching | 100.00% | 80 |

### `intersect/worldsphere`

8 matching, 0 partial, 1 not started (9 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cWorldSphere::GetIdealParam(void) const` | Matching | 100.00% | 40 |
| `cWorldSphere::Is2SidedTriInt(t4Vector const &, t4Vector const &, t4Vector const &, t4Vector const &, t4Vector &, t4Vector &, float &) const` | Matching | 100.00% | 384 |
| `cWorldSphere::IsBoxInt(t3Vector const &, t3Vector const &, t4Vector *, t4Vector *, float *) const` | Matching | 100.00% | 48 |
| `cWorldSphere::IsSphTreeInt(bxSphereTree *, t4Vector *, t4Vector *, float *) const` | Matching | 100.00% | 184 |
| `cWorldSphere::IsTriInt(t4Vector const &, t4Vector const &, t4Vector const &, t4Vector const &, t4Vector &, t4Vector &, float &) const` | Matching | 100.00% | 288 |
| `cWorldSphere::Transform(t4Matrix const &)` | Matching | 100.00% | 72 |
| `cWorldSphere::UnTransform` | Matching | 100.00% | 16 |
| `cWorldSphere type_info function` | Matching | 100.00% | 80 |

### `intersect/worldsphtree`

11 matching, 0 partial, 0 not started (11 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cWorldSphTree::GetIdealParam(void) const` | Matching | 100.00% | 56 |
| `cWorldSphTree::Is2SidedTriInt(t4Vector const &, t4Vector const &, t4Vector const &, t4Vector const &, t4Vector &, t4Vector &, float &) const` | Matching | 100.00% | 168 |
| `cWorldSphTree::IsBoxInt(t3Vector const &, t3Vector const &, t4Vector *, t4Vector *, float *) const` | Matching | 100.00% | 168 |
| `cWorldSphTree::IsSphTreeInt(bxSphereTree *, t4Vector *, t4Vector *, float *) const` | Matching | 100.00% | 168 |
| `cWorldSphTree::IsTriInt(t4Vector const &, t4Vector const &, t4Vector const &, t4Vector const &, t4Vector &, t4Vector &, float &) const` | Matching | 100.00% | 168 |
| `cWorldSphTree::Transform(t4Matrix const &)` | Matching | 100.00% | 96 |
| `cWorldSphTree::UnTransform` | Matching | 100.00% | 16 |
| `cWorldSphTree::~cWorldSphTree(void)` | Matching | 100.00% | 96 |
| `cWorldSphTree::cWorldSphTree(bxSphereTree *, bool)` | Matching | 100.00% | 200 |
| `cWorldSphTree type_info function` | Matching | 100.00% | 80 |
| `func_00261AF8(void*)` | Matching (inline copy) | 100.00% | 64 |

### `lib/path/pathdebug`

3 matching, 0 partial, 0 not started (3 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `PATHI_debugprintf(char*, ...)` | Matching | 100.00% | 56 |
| `PATHI_error(const char*, ...)` | Matching | 100.00% | 72 |
| `PATHI_printf(char*, ...)` | Matching | 100.00% | 56 |

### `lib/spch/spchbank`

12 matching, 2 partial, 0 not started (14 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `SPCH_FreeBank` | Matching | 100.00% | 40 |
| `SPCH_GetBankPtr` | Matching | 100.00% | 64 |
| `SPCH_GetBankPtrMemSize` | Matching | 100.00% | 8 |
| `SPCH_InitBankMem` | Matching | 100.00% | 56 |
| `func_002BB060` | Matching | 100.00% | 24 |
| `func_002BB078` | Matching | 100.00% | 24 |
| `func_002BB110` | Matching | 100.00% | 112 |
| `iSPCHBank_AddToQueue` | Matching | 100.00% | 152 |
| `iSPCH_FindBank` | Matching | 100.00% | 112 |
| `iSPCH_FindSubBank` | Matching | 100.00% | 128 |
| `iSPCH_SetCycleBits` | Matching | 100.00% | 192 |
| `iSPCH_TestSubBankBounds` | Matching | 100.00% | 64 |
| `iSPCHBank_GetSampleTimeInQueue` | Partial | 96.56% | 192 |
| `SPCH_AddBank` | Partial | 94.86% | 288 |

### `lib/spch/spchevnt`

28 matching, 3 partial, 0 not started (31 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `SPCH_AddEventV` | Matching | 100.00% | 112 |
| `SPCH_Play` | Matching | 100.00% | 144 |
| `func_002BB700` | Matching | 100.00% | 80 |
| `func_002BB750` | Matching | 100.00% | 80 |
| `func_002BB7D0` | Matching | 100.00% | 64 |
| `func_002BBD68` | Matching | 100.00% | 16 |
| `func_002BC170` | Matching | 100.00% | 120 |
| `func_002BC1E8` | Matching | 100.00% | 24 |
| `func_002BC490` | Matching | 100.00% | 48 |
| `func_002BC4C0` | Matching | 100.00% | 136 |
| `func_002BC5D8` | Matching | 100.00% | 8 |
| `func_002BC700` | Matching | 100.00% | 32 |
| `func_002BC720` | Matching | 100.00% | 24 |
| `func_002BC738` | Matching | 100.00% | 24 |
| `func_002BC750` | Matching | 100.00% | 24 |
| `func_002BC768` | Matching | 100.00% | 32 |
| `func_002BC788` | Matching | 100.00% | 24 |
| `iSPCH_CheckLastEventIndex` | Matching | 100.00% | 48 |
| `iSPCH_ChooseEvent` | Matching | 100.00% | 296 |
| `iSPCH_ChooseEventSearch` | Matching | 100.00% | 632 |
| `iSPCH_ClearEvent` | Matching | 100.00% | 288 |
| `iSPCH_ClearOldEvents` | Matching | 100.00% | 368 |
| `iSPCH_EventInFollowGroup` | Matching | 100.00% | 88 |
| `iSPCH_FindEvent` | Matching | 100.00% | 80 |
| `iSPCH_FindEventDatInfo` | Matching | 100.00% | 96 |
| `iSPCH_InitEventDat` | Matching | 100.00% | 48 |
| `iSPCH_InitEventQueue` | Matching | 100.00% | 200 |
| `iSPCH_SearchEventDat` | Matching | 100.00% | 64 |
| `SPCH_Choose` | Partial | 99.51% | 288 |
| `iSPCH_AddEvent` | Partial | 94.80% | 632 |
| `iSPCH_FindEventSlot` | Partial | 92.93% | 376 |

### `lib/spch/spchinit`

9 matching, 0 partial, 0 not started (9 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `SPCH_Deinit` | Matching | 100.00% | 72 |
| `SPCH_GetSampleDataRate` | Matching | 100.00% | 128 |
| `SPCH_Init` | Matching | 100.00% | 224 |
| `SPCH_InitRuleCallbacks` | Matching | 100.00% | 48 |
| `func_002BAEB8` | Matching | 100.00% | 24 |
| `func_002BAED0` | Matching | 100.00% | 24 |
| `func_002BAEE8` | Matching | 100.00% | 40 |
| `func_002BAF10` | Matching | 100.00% | 40 |
| `iSPCH_InitInGame` | Matching | 100.00% | 72 |

### `lib/spch/spchpick`

29 matching, 3 partial, 0 not started (32 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `func_002BCCD0` | Matching | 100.00% | 56 |
| `func_002BCF90` | Matching | 100.00% | 72 |
| `func_002BCFD8` | Matching | 100.00% | 160 |
| `func_002BD198` | Matching | 100.00% | 128 |
| `func_002BDAD0` | Matching | 100.00% | 16 |
| `func_002BDDF0` | Matching | 100.00% | 80 |
| `func_002BE208` | Matching | 100.00% | 16 |
| `iSPCH_CheckTemplateSample` | Matching | 100.00% | 168 |
| `iSPCH_ChooseSamples` | Matching | 100.00% | 416 |
| `iSPCH_ChooseSentenceIteratively` | Matching | 100.00% | 192 |
| `iSPCH_ChooseSingleSentence` | Matching | 100.00% | 200 |
| `iSPCH_ClearCycleBit` | Matching | 100.00% | 104 |
| `iSPCH_ConstantRuleSet` | Matching | 100.00% | 400 |
| `iSPCH_DecodeWeight` | Matching | 100.00% | 40 |
| `iSPCH_GetPhraseBank` | Matching | 100.00% | 232 |
| `iSPCH_InitSentenceChoice` | Matching | 100.00% | 136 |
| `iSPCH_IterateChoice` | Matching | 100.00% | 136 |
| `iSPCH_MakeSampleRequests` | Matching | 100.00% | 424 |
| `iSPCH_MatchSample` | Matching | 100.00% | 176 |
| `iSPCH_OneChosen` | Matching | 100.00% | 40 |
| `iSPCH_OrderSentences` | Matching | 100.00% | 368 |
| `iSPCH_PickPhraseSample` | Matching | 100.00% | 632 |
| `iSPCH_PlayChosen` | Matching | 100.00% | 344 |
| `iSPCH_RandomizeSentencePicks` | Matching | 100.00% | 208 |
| `iSPCH_RepeatEvent` | Matching | 100.00% | 72 |
| `iSPCH_SampleExists` | Matching | 100.00% | 176 |
| `iSPCH_SaveChosenSentence` | Matching | 100.00% | 264 |
| `iSPCH_SentenceLength` | Matching | 100.00% | 168 |
| `iSPCH_TestBit` | Matching | 100.00% | 56 |
| `iSPCH_SentenceMakeChoice` | Partial | 97.13% | 240 |
| `iSPCH_ChooseSentence` | Partial | 92.32% | 768 |
| `iSPCH_SentenceGetChoices` | Partial | 84.57% | 288 |

### `lib/spch/spchrand`

6 matching, 0 partial, 0 not started (6 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `func_002BE768` | Matching | 100.00% | 112 |
| `func_002BE7D8` | Matching | 100.00% | 168 |
| `func_002BE880` | Matching | 100.00% | 72 |
| `func_002BE8C8` | Matching | 100.00% | 64 |
| `func_002BE908` | Matching | 100.00% | 280 |
| `iSPCH_EACrandom` | Matching | 100.00% | 240 |

### `lib/spch/spchrslv`

3 matching, 0 partial, 0 not started (3 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `func_002BAC78` | Matching | 100.00% | 248 |
| `func_002BAD70` | Matching | 100.00% | 48 |
| `func_002BADA0` | Matching | 100.00% | 32 |

### `lib/spch/spchrule`

5 matching, 0 partial, 0 not started (5 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `iSPCH_GetRuleID` | Matching | 100.00% | 96 |
| `iSPCH_GetRuleSettings` | Matching | 100.00% | 488 |
| `iSPCH_RuleSet` | Matching | 100.00% | 344 |
| `iSPCH_SentenceUsesParm` | Matching | 100.00% | 152 |
| `iSPCH_TestRuleBits` | Matching | 100.00% | 40 |

### `lib/spch/spchsamp`

3 matching, 0 partial, 0 not started (3 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `func_002BEBB0` | Matching | 100.00% | 56 |
| `iSPCH_GetSampleSizeData` | Matching | 100.00% | 360 |
| `iSPCH_InitSampleRequest` | Matching | 100.00% | 40 |

### `libgcc/_main`

0 matching, 0 partial, 1 not started (1 total)

### `libgcc/_muldi3`

0 matching, 0 partial, 1 not started (1 total)

### `libgcc/_pure`

0 matching, 0 partial, 1 not started (1 total)

### `libgcc/_udivdi3`

0 matching, 0 partial, 1 not started (1 total)

### `libgcc/dp-bit`

0 matching, 0 partial, 15 not started (15 total)

### `main/courseresolve_common` (descriptive)

114 matching, 0 partial, 0 not started (114 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cCourseResolve_Common::InitCopy2_` | Matching | 100.00% | 40 |
| `cCourseResolve_Common::InitCopy_` | Matching | 100.00% | 40 |
| `cCourseResolve_Common::Init_` | Matching | 100.00% | 24 |
| `cCourseResolve_Common::ResolveAnimation(tPS2Animation *)` | Matching | 100.00% | 168 |
| `cCourseResolve_Common::ResolveCameraPointers(int, int *, int)` | Matching | 100.00% | 112 |
| `cCourseResolve_Common::ResolveCamera(tPS2Camera *)` | Matching | 100.00% | 616 |
| `cCourseResolve_Common::ResolveCameras(int, tPS2Camera *)` | Matching | 100.00% | 128 |
| `cCourseResolve_Common::ResolveChannel(tPS2Channel *)` | Matching | 100.00% | 64 |
| `cCourseResolve_Common::ResolveDataHeader(tResolveFile *)` | Matching | 100.00% | 1512 |
| `cCourseResolve_Common::ResolveData_(tPS2TGroupData *, tResolveFile *)` | Matching | 100.00% | 184 |
| `ResolveDebugPrint(const char*, ...)` | Matching | 100.00% | 40 |
| `cCourseResolve_Common::ResolveGrouplessData_(tResolveFile *)` | Matching | 100.00% | 104 |
| `cCourseResolve_Common::ResolveHashTable(tAIUnknownRefHashBlock *)` | Matching | 100.00% | 712 |
| `cCourseResolve_Common::ResolveINode(int, tPS2INode *)` | Matching | 100.00% | 656 |
| `cCourseResolve_Common::ResolveInstances(int, cAIUnknownRefItem *)` | Matching | 100.00% | 200 |
| `cCourseResolve_Common::ResolveMaterialBlocks(int, int *)` | Matching | 100.00% | 200 |
| `cCourseResolve_Common::ResolveMaterial(tPS2Material *)` | Matching | 100.00% | 48 |
| `cCourseResolve_Common::ResolveMaterials(int, tPS2Material *)` | Matching | 100.00% | 120 |
| `cCourseResolve_Common::ResolveMeshContext(tPS2MeshContext *)` | Matching | 100.00% | 8 |
| `cCourseResolve_Common::ResolveMesh(tPS2Mesh *)` | Matching | 100.00% | 424 |
| `cCourseResolve_Common::ResolveModelHierarchies(int, tPS2Hierarchy *)` | Matching | 100.00% | 472 |
| `cCourseResolve_Common::ResolveModelPointers(int, int *, int)` | Matching | 100.00% | 112 |
| `cCourseResolve_Common::ResolveModel(tPS2ModelDMA *)` | Matching | 100.00% | 424 |
| `cCourseResolve_Common::ResolveModels(int, tPS2ModelDMA *)` | Matching | 100.00% | 128 |
| `cCourseResolve_Common::ResolveParticleInstances(int, tAIUnknownRef70 *)` | Matching | 100.00% | 120 |
| `cCourseResolve_Common::ResolveParticleMesh(tPS2ParticleMesh *)` | Matching | 100.00% | 304 |
| `cCourseResolve_Common::ResolveParticleModelHierarchies(int, tPS2ParticleHierarchy *)` | Matching | 100.00% | 336 |
| `cCourseResolve_Common::ResolveParticleModelPointers(int, int *, int)` | Matching | 100.00% | 112 |
| `cCourseResolve_Common::ResolveParticleModel(tPS2ParticleModel *)` | Matching | 100.00% | 224 |
| `cCourseResolve_Common::ResolveParticleModels(int, tPS2ParticleModel *)` | Matching | 100.00% | 128 |
| `cCourseResolve_Common::ResolveSplineSegments(int, tAIUnknownRef28 *, tAIUnknownRef80 *)` | Matching | 100.00% | 192 |
| `cCourseResolve_Common::ResolveSplines(int, tAIUnknownRef28 *, tAIUnknownRef80 *)` | Matching | 100.00% | 136 |
| `cCourseResolve_Common::ResolveTGroupHeader(tPS2TGroupData *, tResolveFile *)` | Matching | 100.00% | 728 |
| `cCourseResolve_Common::ResolveTGroup(tPS2TGroup *)` | Matching | 100.00% | 936 |
| `cCourseResolve_Common::ResolveTGroups(tPS2TGroupData *)` | Matching | 100.00% | 152 |
| `cCourseResolve_Common::~cCourseResolve_Common(void)` | Matching | 100.00% | 88 |
| `cCourseResolve_Common::cCourseResolve_Common(void)` | Matching | 100.00% | 56 |
| `cCourseResolve_Common type_info function` | Matching | 100.00% | 64 |
| `cCourseResolve_Common::func_002522E0(int)` | Matching | 100.00% | 56 |
| `func_00252318(cObjUnknown346488*, int)` | Matching | 100.00% | 56 |
| `cAIUnknownRefMan::func_00254970(int)` | Matching | 100.00% | 48 |
| `cAIUnknownRefMan::func_002549A0(int)` | Matching | 100.00% | 40 |
| `cAIUnknownRefMan::func_002549C8(int)` | Matching | 100.00% | 48 |
| `cAIUnknownRefMan::func_002549F8(int)` | Matching | 100.00% | 48 |
| `cAIUnknownRefMan::func_00254A28(int)` | Matching | 100.00% | 40 |
| `cAIUnknownRefMan::func_00254A50(int)` | Matching | 100.00% | 48 |
| `cAIUnknownRefMan::func_00254A80(int)` | Matching | 100.00% | 48 |
| `cAIUnknownRefMan::func_00254AB0` | Matching | 100.00% | 32 |
| `cAIUnknownRefMan::func_00254AD0` | Matching | 100.00% | 32 |
| `cAIUnknownRefMan::func_00254AF0(int)` | Matching | 100.00% | 48 |
| `cAIUnknownRefMan::func_00254B20(int)` | Matching | 100.00% | 48 |
| `cAIUnknownRefMan::func_00254B50(int)` | Matching | 100.00% | 40 |
| `cAIUnknownRefMan::func_00254B78(int)` | Matching | 100.00% | 48 |
| `cAIUnknownRefMan::func_00254BA8` | Matching | 100.00% | 16 |
| `cAIUnknownRefMan::func_00254BB8` | Matching | 100.00% | 56 |
| `cAIUnknownRefMan::func_00254BF0` | Matching | 100.00% | 56 |
| `cAIUnknownRefMan::func_00254C28` | Matching | 100.00% | 56 |
| `cAIUnknownRefMan::func_00254C60` | Matching | 100.00% | 56 |
| `cAIUnknownRefMan::func_00254C98` | Matching | 100.00% | 56 |
| `cAIUnknownRefMan::func_00254CD0` | Matching | 100.00% | 56 |
| `cAIUnknownRefMan::func_00254D08` | Matching | 100.00% | 56 |
| `cAIUnknownRefMan::func_00254D40` | Matching | 100.00% | 56 |
| `cAIUnknownRefMan::func_00254D78` | Matching | 100.00% | 56 |
| `cAIUnknownRefMan::func_00254DB0` | Matching | 100.00% | 56 |
| `cAIUnknownRefMan::func_00254DE8` | Matching | 100.00% | 56 |
| `cAIUnknownRefMan::func_00254E20` | Matching | 100.00% | 56 |
| `cAIUnknownRefMan::func_00254E58` | Matching | 100.00% | 64 |
| `cAIUnknownRefMan::func_00254E98` | Matching | 100.00% | 64 |
| `func_00254ED8(int, int, unsigned int, tAIUnknownRefHash*)` | Matching | 100.00% | 88 |
| `cAIUnknownRefMan::func_00254F30(unsigned int)` | Matching | 100.00% | 136 |
| `cAIUnknownRefMan::func_00254FB8(unsigned int)` | Matching | 100.00% | 136 |
| `cAIUnknownRefMan::func_00255040(unsigned int)` | Matching | 100.00% | 136 |
| `cAIUnknownRefMan::func_002550C8(unsigned int)` | Matching | 100.00% | 136 |
| `cAIUnknownRefMan::func_00255150(unsigned int)` | Matching | 100.00% | 136 |
| `cAIUnknownRefMan::func_002551D8(unsigned int)` | Matching | 100.00% | 136 |
| `cAIUnknownRefMan::func_00255260(unsigned int, int *)` | Matching | 100.00% | 176 |
| `cAIUnknownRefMan::func_00255338(cAIUnknownRefHeader *)` | Matching | 100.00% | 8 |
| `cAIUnknownRefMan::func_00255340(cAIUnknownRefTable *)` | Matching | 100.00% | 8 |
| `cAIUnknownRefMan::func_00255348(int)` | Matching | 100.00% | 24 |
| `cAIUnknownRefMan::func_00255360` | Matching | 100.00% | 8 |
| `cAIUnknownRefMan::func_00255368(void **)` | Matching | 100.00% | 8 |
| `cAIUnknownRefMan::func_00255370(int)` | Matching | 100.00% | 24 |
| `cAIUnknownRefMan::func_00255388` | Matching | 100.00% | 8 |
| `cAIUnknownRefMan::func_00255390(void **)` | Matching | 100.00% | 8 |
| `cAIUnknownRefMan::func_00255398` | Matching | 100.00% | 16 |
| `cAIUnknownRefMan::func_002553A8` | Matching | 100.00% | 16 |
| `cAIUnknownRefMan::func_002553B8` | Matching | 100.00% | 16 |
| `cAIUnknownRefMan::func_002553C8` | Matching | 100.00% | 16 |
| `cAIUnknownRefMan::func_002553D8` | Matching | 100.00% | 16 |
| `cAIUnknownRefMan::func_002553E8` | Matching | 100.00% | 16 |
| `cAIUnknownRefMan::func_002553F8` | Matching | 100.00% | 16 |
| `cAIUnknownRefMan::func_00255408` | Matching | 100.00% | 16 |
| `cAIUnknownRefMan::func_00255418` | Matching | 100.00% | 16 |
| `cAIUnknownRefMan::func_00255428` | Matching | 100.00% | 16 |
| `cAIUnknownRefMan::func_00255438` | Matching | 100.00% | 16 |
| `cAIUnknownRefMan::func_00255448` | Matching | 100.00% | 16 |
| `cAIUnknownRefMan::func_00255458` | Matching | 100.00% | 16 |
| `cAIUnknownRefMan::func_00255468` | Matching | 100.00% | 16 |
| `cAIUnknownRefMan::func_00255478` | Matching | 100.00% | 16 |
| `cAIUnknownRefMan::func_00255488` | Matching | 100.00% | 16 |
| `cAIUnknownRefMan::func_00255498` | Matching | 100.00% | 16 |
| `cAIUnknownRefMan::func_002554A8` | Matching | 100.00% | 16 |
| `cAIUnknownRefMan::func_002554B8` | Matching | 100.00% | 16 |
| `cAIUnknownRefMan::func_002554C8` | Matching | 100.00% | 16 |
| `cAIUnknownRefMan::func_002554D8` | Matching | 100.00% | 16 |
| `cAIUnknownRefMan::func_002554E8` | Matching | 100.00% | 16 |
| `cAIUnknownRefMan::func_002554F8` | Matching | 100.00% | 16 |
| `cAIUnknownRefMan::func_00255508` | Matching | 100.00% | 16 |
| `cAIUnknownRefMan::func_00255518` | Matching | 100.00% | 16 |
| `cAIUnknownRefMan::func_00255528` | Matching | 100.00% | 16 |
| `cAIUnknownRefMan::func_00255538` | Matching | 100.00% | 16 |
| `cAIUnknownRefMan::func_00255548` | Matching | 100.00% | 16 |
| `cAIUnknownRefMan::func_00255558` | Matching | 100.00% | 8 |
| `cAIUnknownRefMan::func_00255560` | Matching | 100.00% | 8 |

### `main/courseresolve_ps2` (descriptive)

14 matching, 0 partial, 0 not started (14 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cCourseResolve_PS2::ResolveDataHeader(tResolveFile *)` | Matching | 100.00% | 1520 |
| `cCourseResolve_PS2::ResolveMeshContext(tPS2MeshContext *)` | Matching | 100.00% | 160 |
| `cCourseResolve_PS2::ResolveParticleMesh(tPS2ParticleMesh *)` | Matching | 100.00% | 304 |
| `cCourseResolve_PS2::~cCourseResolve_PS2(void)` | Matching | 100.00% | 72 |
| `cCourseResolve_PS2::cCourseResolve_PS2(void)` | Matching | 100.00% | 64 |
| `cCourseResolve_PS2 type_info function` | Matching | 100.00% | 80 |
| `func_00255DF0(cCourseResolve_PS2*, const tPS2CourseData*)` | Matching | 100.00% | 88 |
| `func_00255E48(cCourseResolve_PS2*, int, tPS2ModelDMA*)` | Matching | 100.00% | 112 |
| `func_00255EB8(cCourseResolve_PS2*, tPS2ModelDMA*)` | Matching | 100.00% | 80 |
| `func_00255F08(cCourseResolve_PS2*, int, tPS2HierarchyDMA*, int)` | Matching | 100.00% | 232 |
| `func_00255FF0(cCourseResolve_PS2*, tPS2MeshListDMA*, int)` | Matching | 100.00% | 144 |
| `func_00256080(cCourseResolve_PS2*, tPS2MeshDMA*, int)` | Matching | 100.00% | 128 |
| `func_00256100(const char*, ...)` | Matching | 100.00% | 40 |
| `func_00256128(cCourseResolve_PS2*)` | Matching | 100.00% | 16 |

### `main/gamedata` (descriptive)

94 matching, 0 partial, 0 not started (94 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `tAIUnknownTable::func_001617A0` | Matching | 100.00% | 152 |
| `tAIUnknownTable::func_00161838` | Matching | 100.00% | 8 |
| `tAIUnknownTable::func_00161840` | Matching | 100.00% | 96 |
| `tAIUnknownTable::func_001618A0` | Matching | 100.00% | 32 |
| `tAIUnknownTable::func_001618C0` | Matching | 100.00% | 32 |
| `tAIUnknownTable::func_001618E0` | Matching | 100.00% | 32 |
| `tAIUnknownTable::func_00161900(int)` | Matching | 100.00% | 40 |
| `tAIUnknownTable::func_00161928` | Matching | 100.00% | 368 |
| `tAIUnknownTable::func_00161A98` | Matching | 100.00% | 168 |
| `tAIUnknownTable::func_00161B40` | Matching | 100.00% | 6168 |
| `tAIUnknownTable::func_00163358` | Matching | 100.00% | 272 |
| `tAIUnknownTable::func_00163468(int, int)` | Matching | 100.00% | 88 |
| `tAIUnknownTable::func_001634C0(int)` | Matching | 100.00% | 240 |
| `tAIUnknownTable::func_001635B0` | Matching | 100.00% | 8 |
| `tAIUnknownTable::func_001635B8(int, int, int)` | Matching | 100.00% | 536 |
| `tAIUnknownTable::func_001637D0(int)` | Matching | 100.00% | 40 |
| `tAIUnknownTable::func_001637F8` | Matching | 100.00% | 392 |
| `tAIUnknownTable::func_00163980` | Matching | 100.00% | 296 |
| `tAIUnknownTable::func_00163AA8` | Matching | 100.00% | 8 |
| `tAIUnknownTable::func_00163AB0` | Matching | 100.00% | 96 |
| `tAIUnknownSlotInfo::func_00163B10(int)` | Matching | 100.00% | 40 |
| `tAIUnknownTable::func_00163B38(int)` | Matching | 100.00% | 128 |
| `tAIUnknownTable::func_00163BB8(int, int)` | Matching | 100.00% | 264 |
| `tAIUnknownTable::func_00163CC0(int)` | Matching | 100.00% | 112 |
| `tAIUnknownTable::func_00163D30(int, int)` | Matching | 100.00% | 104 |
| `tAIUnknownTable::func_00163D98(int, int)` | Matching | 100.00% | 104 |
| `tAIUnknownTable::func_00163E00` | Matching | 100.00% | 40 |
| `tAIUnknownTable::func_00163E28(int, int)` | Matching | 100.00% | 72 |
| `tAIUnknownTable::func_00163E70(int)` | Matching | 100.00% | 152 |
| `tAIUnknownSlotInfo::func_00163F08` | Matching | 100.00% | 8 |
| `tAIUnknownTable::func_00163F10(char const *)` | Matching | 100.00% | 8 |
| `tAIUnknownTable::func_00163F18(int)` | Matching | 100.00% | 56 |
| `tAIUnknownTable::func_00163F50(int)` | Matching | 100.00% | 56 |
| `tAIUnknownTable::func_00163F88(int)` | Matching | 100.00% | 96 |
| `tAIUnknownTable::func_00163FE8(int)` | Matching | 100.00% | 56 |
| `tAIUnknownSlotInfo::func_00164020(int)` | Matching | 100.00% | 64 |
| `tAIUnknownSlotInfo::func_00164060` | Matching | 100.00% | 72 |
| `func_001640A8(int)` | Matching | 100.00% | 96 |
| `func_00164108(int)` | Matching | 100.00% | 8 |
| `func_00164110(int)` | Matching | 100.00% | 104 |
| `tAIUnknownSlotInfo::func_00164178(int)` | Matching | 100.00% | 128 |
| `tAIUnknownSlotInfo::func_001641F8` | Matching | 100.00% | 96 |
| `tAIUnknownSlotInfo::func_00164258(int)` | Matching | 100.00% | 48 |
| `tAIUnknownTable::func_00164288` | Matching | 100.00% | 144 |
| `tAIUnknownTable::func_00164318(int)` | Matching | 100.00% | 24 |
| `tAIUnknownTable::func_00164330(int)` | Matching | 100.00% | 56 |
| `tAIUnknownTable::func_00164368(int)` | Matching | 100.00% | 48 |
| `tAIUnknownTable::func_00164398(int, int)` | Matching | 100.00% | 336 |
| `tAIUnknownTable::func_001644E8(int, int)` | Matching | 100.00% | 328 |
| `func_00164630()` | Matching | 100.00% | 8 |
| `tAIUnknownTable::func_00164638(int, tRiderStat *)` | Matching | 100.00% | 120 |
| `tAIUnknownTable::func_001646B0(int, int, tRiderStat *)` | Matching | 100.00% | 128 |
| `tAIUnknownTable::func_00164730(int)` | Matching | 100.00% | 216 |
| `tAIUnknownTable::func_00164808(int)` | Matching | 100.00% | 56 |
| `tAIUnknownTable::func_00164840(int)` | Matching | 100.00% | 216 |
| `tAIUnknownTable::func_00164918(int)` | Matching | 100.00% | 56 |
| `tAIUnknownTable::func_00164950(int, int)` | Matching | 100.00% | 24 |
| `tAIUnknownTable::func_00164968(int, char const *)` | Matching | 100.00% | 352 |
| `tAIUnknownTable::func_00164AC8(int)` | Matching | 100.00% | 72 |
| `tAIUnknownTable::func_00164B10(int, int)` | Matching | 100.00% | 80 |
| `tAIUnknownTable::func_00164B60(int)` | Matching | 100.00% | 72 |
| `tAIUnknownTable::func_00164BA8(int, int)` | Matching | 100.00% | 80 |
| `tAIUnknownTable::func_00164BF8(int)` | Matching | 100.00% | 72 |
| `tAIUnknownTable::func_00164C40(int, int)` | Matching | 100.00% | 80 |
| `tAIUnknownTable::func_00164C90(int)` | Matching | 100.00% | 72 |
| `tAIUnknownTable::func_00164CD8(int, int)` | Matching | 100.00% | 80 |
| `tAIUnknownTable::func_00164D28(int)` | Matching | 100.00% | 72 |
| `tAIUnknownTable::func_00164D70(int, int)` | Matching | 100.00% | 80 |
| `tAIUnknownTable::func_00164DC0(int)` | Matching | 100.00% | 56 |
| `tAIUnknownTable::func_00164DF8(int, int)` | Matching | 100.00% | 72 |
| `tAIUnknownTable::func_00164E40(int)` | Matching | 100.00% | 56 |
| `tAIUnknownTable::func_00164E78(int, int)` | Matching | 100.00% | 72 |
| `tAIUnknownTable::func_00164EC0(int)` | Matching | 100.00% | 56 |
| `tAIUnknownTable::func_00164EF8(int, int)` | Matching | 100.00% | 72 |
| `tAIUnknownTable::func_00164F40(int)` | Matching | 100.00% | 56 |
| `tAIUnknownTable::func_00164F78(int, int)` | Matching | 100.00% | 72 |
| `tAIUnknownTable::func_00164FC0` | Matching | 100.00% | 1088 |
| `tAIUnknownTable::func_00165400(int)` | Matching | 100.00% | 104 |
| `tAIUnknownTable::func_00165468(tAIUnknownTableSlot *, tBoardInfo *, tRiderStat *)` | Matching | 100.00% | 240 |
| `tAIUnknownTable::func_00165558` | Matching | 100.00% | 264 |
| `tAIUnknownTable::func_00165660(tAIUnknown331EA8 *, tAIUnknownRecord14 *)` | Matching | 100.00% | 40 |
| `tAIUnknownTable::func_00165688` | Matching | 100.00% | 240 |
| `tAIUnknownTable::func_00165778` | Matching | 100.00% | 712 |
| `tAIUnknownTable::func_00165A40` | Matching | 100.00% | 344 |
| `tAIUnknownTable::func_00165B98` | Matching | 100.00% | 344 |
| `tAIUnknownTable::func_00165CF0` | Matching | 100.00% | 1888 |
| `tAIUnknownTable::func_00166450` | Matching | 100.00% | 96 |
| `tAIUnknownTable::func_001664B0` | Matching | 100.00% | 56 |
| `tAIUnknownTable::func_001664E8(int)` | Matching | 100.00% | 104 |
| `tAIUnknownTable::func_00166550(int)` | Matching | 100.00% | 48 |
| `tAIUnknownTable::func_00166580(int)` | Matching | 100.00% | 24 |
| `tAIUnknownTable::func_00166598(int)` | Matching | 100.00% | 104 |
| `tAIUnknownTable::func_00166600(int)` | Matching | 100.00% | 512 |
| `tAIUnknownTable::func_00166800` | Matching | 100.00% | 64 |

### `main/lessonman` (descriptive)

97 matching, 2 partial, 0 not started (99 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cEndLessonHandler::OnGainState(cAI &)` | Matching | 100.00% | 40 |
| `cLessonEndHandler::OnGainState(cLessonMan &)` | Matching | 100.00% | 168 |
| `cPreLessonHandler::OnGainState(cAI &)` | Matching | 100.00% | 8 |
| `cLessonExitHandler::OnGainState(cLessonMan &)` | Matching | 100.00% | 8 |
| `cLessonInitHandler::OnGainState(cLessonMan &)` | Matching | 100.00% | 8 |
| `cLessonWaitHandler::OnGainState(cLessonMan &)` | Matching | 100.00% | 56 |
| `cLoadLessonHandler::OnGainState(cAI &)` | Matching | 100.00% | 16 |
| `cLessonIntroHandler::OnGainState(cLessonMan &)` | Matching | 100.00% | 120 |
| `cLessonStartHandler::OnGainState(cLessonMan &)` | Matching | 100.00% | 8 |
| `cLessonPerformHandler::OnGainState(cLessonMan &)` | Matching | 100.00% | 304 |
| `cLessonPreviewHandler::OnGainState(cLessonMan &)` | Matching | 100.00% | 312 |
| `cRestartLessonHandler::OnGainState(cAI &)` | Matching | 100.00% | 24 |
| `cLessonPracticeHandler::OnGainState(cLessonMan &)` | Matching | 100.00% | 240 |
| `cLessonPreviewEndHandler::OnGainState(cLessonMan &)` | Matching | 100.00% | 168 |
| `cLessonPracticeEndHandler::OnGainState(cLessonMan &)` | Matching | 100.00% | 200 |
| `cPreLessonHandler::OnLoseState(cAI &)` | Matching | 100.00% | 8 |
| `cLoadLessonHandler::OnLoseState(cAI &)` | Matching | 100.00% | 8 |
| `cLessonStateHandler::OnLoseState(cLessonMan &)` | Matching | 100.00% | 8 |
| `cLessonPerformHandler::OnLoseState(cLessonMan &)` | Matching | 100.00% | 40 |
| `cLessonPreviewHandler::OnLoseState(cLessonMan &)` | Matching | 100.00% | 48 |
| `cRestartLessonHandler::OnLoseState(cAI &)` | Matching | 100.00% | 8 |
| `cLessonPracticeHandler::OnLoseState(cLessonMan &)` | Matching | 100.00% | 8 |
| `cEndLessonHandler::OnUpdate(cAI &)` | Matching | 100.00% | 32 |
| `cLessonEndHandler::OnUpdate(cLessonMan &)` | Matching | 100.00% | 288 |
| `cPreLessonHandler::OnUpdate(cAI &)` | Matching | 100.00% | 8 |
| `cLessonExitHandler::OnUpdate(cLessonMan &)` | Matching | 100.00% | 88 |
| `cLessonInitHandler::OnUpdate(cLessonMan &)` | Matching | 100.00% | 8 |
| `cLessonWaitHandler::OnUpdate(cLessonMan &)` | Matching | 100.00% | 1144 |
| `cLoadLessonHandler::OnUpdate(cAI &)` | Matching | 100.00% | 128 |
| `cLessonIntroHandler::OnUpdate(cLessonMan &)` | Matching | 100.00% | 16 |
| `cLessonStartHandler::OnUpdate(cLessonMan &)` | Matching | 100.00% | 80 |
| `cLessonPerformHandler::OnUpdate(cLessonMan &)` | Matching | 100.00% | 32 |
| `cLessonPreviewHandler::OnUpdate(cLessonMan &)` | Matching | 100.00% | 64 |
| `cRestartLessonHandler::OnUpdate(cAI &)` | Matching | 100.00% | 64 |
| `cLessonPracticeHandler::OnUpdate(cLessonMan &)` | Matching | 100.00% | 112 |
| `cLessonPreviewEndHandler::OnUpdate(cLessonMan &)` | Matching | 100.00% | 464 |
| `cLessonPracticeEndHandler::OnUpdate(cLessonMan &)` | Matching | 100.00% | 288 |
| `cLessonMan::~cLessonMan(void)` | Matching | 100.00% | 136 |
| `cUnknown195FF0::~cUnknown195FF0(void)` | Matching | 100.00% | 32 |
| `global constructors keyed to cLessonMan::cLessonMan(cAsyncBdrLoad *, int)` | Matching | 100.00% | 288 |
| `cLessonMan type_info function` | Matching | 100.00% | 96 |
| `cEndLessonHandler type_info function` | Matching | 100.00% | 80 |
| `cLessonEndHandler type_info function` | Matching | 100.00% | 80 |
| `cPreLessonHandler type_info function` | Matching | 100.00% | 80 |
| `cLessonExitHandler type_info function` | Matching | 100.00% | 80 |
| `cLessonInitHandler type_info function` | Matching | 100.00% | 80 |
| `cLessonWaitHandler type_info function` | Matching | 100.00% | 80 |
| `cLoadLessonHandler type_info function` | Matching | 100.00% | 80 |
| `cLessonIntroHandler type_info function` | Matching | 100.00% | 80 |
| `cLessonStartHandler type_info function` | Matching | 100.00% | 80 |
| `cLessonStateHandler type_info function` | Matching | 100.00% | 64 |
| `cLessonPerformHandler type_info function` | Matching | 100.00% | 80 |
| `cLessonPreviewHandler type_info function` | Matching | 100.00% | 80 |
| `cRestartLessonHandler type_info function` | Matching | 100.00% | 80 |
| `cLessonPracticeHandler type_info function` | Matching | 100.00% | 80 |
| `cLessonPreviewEndHandler type_info function` | Matching | 100.00% | 80 |
| `cLessonPracticeEndHandler type_info function` | Matching | 100.00% | 80 |
| `cLessonMan::func_0014B5A8` | Matching | 100.00% | 144 |
| `cLessonMan::func_0014B638` | Matching | 100.00% | 304 |
| `cLessonMan::func_0014B768` | Matching | 100.00% | 96 |
| `cLessonMan::func_0014B7C8` | Matching | 100.00% | 224 |
| `cLessonMan::func_0014B8A8(tComputerInput *)` | Matching | 100.00% | 176 |
| `cLessonMan::func_0014B958` | Matching | 100.00% | 96 |
| `cLessonMan::func_0014BAA8(int)` | Matching | 100.00% | 96 |
| `cLessonMan::func_0014BB08(int)` | Matching | 100.00% | 224 |
| `cLessonMan::func_0014BD98` | Matching | 100.00% | 768 |
| `cLessonMan::func_0014C098(cScreenOverlay *)` | Matching | 100.00% | 528 |
| `cLessonMan::func_0014C2A8` | Matching | 100.00% | 16 |
| `cLessonMan::func_0014C2B8` | Matching | 100.00% | 8 |
| `func_0014C2C0(cLessonMan*, cScreenOverlay*)` | Matching | 100.00% | 8 |
| `func_0014C2C8(cLessonMan*, cScreenOverlay*)` | Matching | 100.00% | 8 |
| `cLessonMan::func_0014CF38(float, float)` | Matching | 100.00% | 120 |
| `func_0014CFB0(cLessonMan*, cScreenOverlay*)` | Matching | 100.00% | 392 |
| `func_0014D138(cLessonMan*, cScreenOverlay*)` | Matching | 100.00% | 488 |
| `func_0014D320(cLessonMan*, cScreenOverlay*)` | Matching | 100.00% | 704 |
| `cLessonMan::func_0014D5E0(int)` | Matching | 100.00% | 256 |
| `cLessonMan::func_0014D6E0` | Matching | 100.00% | 240 |
| `cLessonMan::func_0014D7D0` | Matching | 100.00% | 200 |
| `cLessonMan::func_0014D898` | Matching | 100.00% | 144 |
| `cLessonMan::func_0014D928(int)` | Matching | 100.00% | 8 |
| `cLessonMan::func_0014D930` | Matching | 100.00% | 24 |
| `cLessonMan::func_0014D948` | Matching | 100.00% | 128 |
| `cLessonMan::func_0014D9C8` | Matching | 100.00% | 112 |
| `cLessonMan::func_0014DA38` | Matching | 100.00% | 112 |
| `cLessonMan::func_0014DAA8` | Matching | 100.00% | 248 |
| `cLessonMan::func_0014ED88(int)` | Matching | 100.00% | 40 |
| `func_0014EED0(void*, float, float, int, float, float)` | Matching | 100.00% | 24 |
| `cUnknown337FE8::func_0014EEE8(tARGB const &)` | Matching | 100.00% | 24 |
| `cLessonMan::func_0014EF00` | Matching | 100.00% | 16 |
| `cLessonMan::func_0014EF10` | Matching | 100.00% | 8 |
| `cLessonMan::func_0014EF18` | Matching | 100.00% | 16 |
| `cLessonMan::func_0014EF28` | Matching | 100.00% | 16 |
| `cLessonMan::func_0014EF38` | Matching | 100.00% | 40 |
| `cLessonMan::func_0014EF60` | Matching | 100.00% | 8 |
| `cLessonMan::func_0014EF68` | Matching | 100.00% | 8 |
| `cLessonMan::func_0017DF00` | Matching | 100.00% | 432 |
| `cLessonMan::update` | Matching | 100.00% | 240 |
| `func_0014C2D0(cLessonMan*, cScreenOverlay*)` | Partial | 99.94% | 3176 |
| `cLessonMan::cLessonMan(cAsyncBdrLoad *, int)` | Partial | 99.74% | 2688 |

### `main/loadmodules` (descriptive)

103 matching, 2 partial, 1 not started (106 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cFirstLoad::~cFirstLoad(void)` | Matching | 100.00% | 24 |
| `c1PTrackLoad::~c1PTrackLoad(void)` | Matching | 100.00% | 88 |
| `c2PTrackLoad::~c2PTrackLoad(void)` | Matching | 100.00% | 88 |
| `cFELoadFromQuit::~cFELoadFromQuit(void)` | Matching | 100.00% | 104 |
| `cFlakeSpinnerLoad::~cFlakeSpinnerLoad(void)` | Matching | 100.00% | 184 |
| `cRiderRankingLoad::~cRiderRankingLoad(void)` | Matching | 100.00% | 88 |
| `cTrickTutorialLoad::~cTrickTutorialLoad(void)` | Matching | 100.00% | 88 |
| `c1PFELoad::~c1PFELoad(void)` | Matching | 100.00% | 88 |
| `c2PFELoad::~c2PFELoad(void)` | Matching | 100.00% | 88 |
| `global constructors keyed to func_00243B88(int, unsigned short *)` | Matching | 100.00% | 168 |
| `cFirstLoad::cFirstLoad(void)` | Matching | 100.00% | 168 |
| `c1PTrackLoad::c1PTrackLoad(void)` | Matching | 100.00% | 280 |
| `c2PTrackLoad::c2PTrackLoad(void)` | Matching | 100.00% | 280 |
| `cFELoadFromQuit::cFELoadFromQuit(int)` | Matching | 100.00% | 304 |
| `cFlakeSpinnerLoad::cFlakeSpinnerLoad(void)` | Matching | 100.00% | 368 |
| `cRiderRankingLoad::cRiderRankingLoad(void)` | Matching | 100.00% | 280 |
| `cTrickTutorialLoad::cTrickTutorialLoad(void)` | Matching | 100.00% | 280 |
| `c1PFELoad::c1PFELoad(void)` | Matching | 100.00% | 280 |
| `c2PFELoad::c2PFELoad(void)` | Matching | 100.00% | 280 |
| `cFirstLoad type_info function` | Matching | 100.00% | 80 |
| `c1PTrackLoad type_info function` | Matching | 100.00% | 80 |
| `c2PTrackLoad type_info function` | Matching | 100.00% | 80 |
| `cFELoadFromQuit type_info function` | Matching | 100.00% | 80 |
| `cFlakeSpinnerLoad type_info function` | Matching | 100.00% | 80 |
| `cRiderRankingLoad type_info function` | Matching | 100.00% | 80 |
| `cTrickTutorialLoad type_info function` | Matching | 100.00% | 80 |
| `c1PFELoad type_info function` | Matching | 100.00% | 80 |
| `c2PFELoad type_info function` | Matching | 100.00% | 80 |
| `c1PTrackLoad::func_00182060` | Matching | 100.00% | 56 |
| `c2PTrackLoad::func_00182060` | Matching | 100.00% | 56 |
| `cFELoadFromQuit::func_00182060` | Matching | 100.00% | 56 |
| `cFlakeSpinnerLoad::func_00182060` | Matching | 100.00% | 224 |
| `cRiderRankingLoad::func_00182060` | Matching | 100.00% | 56 |
| `cTrickTutorialLoad::func_00182060` | Matching | 100.00% | 56 |
| `c1PFELoad::func_00182060` | Matching | 100.00% | 56 |
| `c2PFELoad::func_00182060` | Matching | 100.00% | 56 |
| `func_00243B88(int, unsigned short*)` | Matching | 100.00% | 240 |
| `cFlakeSpinnerLoad::func_00244290(tLoadPicture *, int)` | Matching | 100.00% | 160 |
| `cFlakeSpinnerLoad::func_00244330` | Matching | 100.00% | 128 |
| `cFlakeSpinnerLoad::func_00244540(tSpinnerSlot *, int)` | Matching | 100.00% | 616 |
| `cFlakeSpinnerLoad::func_002447A8(tSpinnerSlot *, int, float, float, unsigned short const *, float, float, int)` | Matching | 100.00% | 592 |
| `cFlakeSpinnerLoad::func_002449F8(tSpinnerSlot *)` | Matching | 100.00% | 296 |
| `cFlakeSpinnerLoad::func_00244EE8(float, float)` | Matching | 100.00% | 224 |
| `cFlakeSpinnerLoad::func_00244FC8(tSpinnerSlot *)` | Matching | 100.00% | 1488 |
| `cFlakeSpinnerLoad::func_00245598` | Matching | 100.00% | 40 |
| `func_002459B0(int, char*)` | Matching | 100.00% | 152 |
| `func_00245A48(int, char*)` | Matching | 100.00% | 288 |
| `func_00245B68(int, char*)` | Matching | 100.00% | 336 |
| `c1PTrackLoad::func_00246700` | Matching | 100.00% | 2072 |
| `c2PTrackLoad::func_002485F8` | Matching | 100.00% | 1128 |
| `c2PTrackLoad::func_00249250(float, float, float, float)` | Matching | 100.00% | 400 |
| `cFELoadFromQuit::func_0024D1A0` | Matching | 100.00% | 496 |
| `cTrickTutorialLoad::func_0024E228` | Matching | 100.00% | 64 |
| `cRiderRankingLoad::func_0024F520` | Matching | 100.00% | 928 |
| `cUnknown337FE8::func_00250000(tARGB const &)` | Matching | 100.00% | 24 |
| `func_002502E8(void*, float, float, int, float, float)` | Matching | 100.00% | 24 |
| `cFirstLoad::unknownSlot10` | Matching | 100.00% | 168 |
| `c1PTrackLoad::unknownSlot10` | Matching | 100.00% | 2112 |
| `c2PTrackLoad::unknownSlot10` | Matching | 100.00% | 2208 |
| `cFELoadFromQuit::unknownSlot10` | Matching | 100.00% | 2112 |
| `cRiderRankingLoad::unknownSlot10` | Matching | 100.00% | 2112 |
| `cTrickTutorialLoad::unknownSlot10` | Matching | 100.00% | 2112 |
| `c1PFELoad::unknownSlot10` | Matching | 100.00% | 2112 |
| `c2PFELoad::unknownSlot10` | Matching | 100.00% | 2112 |
| `cFlakeSpinnerLoad::unknownSlot1` | Matching | 100.00% | 96 |
| `cFlakeSpinnerLoad::unknownSlot2` | Matching | 100.00% | 912 |
| `c1PTrackLoad::unknownSlot3` | Matching | 100.00% | 56 |
| `c2PTrackLoad::unknownSlot3` | Matching | 100.00% | 56 |
| `cFlakeSpinnerLoad::unknownSlot3` | Matching | 100.00% | 48 |
| `c2PFELoad::unknownSlot3` | Matching | 100.00% | 56 |
| `c1PTrackLoad::unknownSlot5` | Matching | 100.00% | 88 |
| `c2PTrackLoad::unknownSlot5` | Matching | 100.00% | 72 |
| `cFELoadFromQuit::unknownSlot5` | Matching | 100.00% | 88 |
| `cFlakeSpinnerLoad::unknownSlot5` | Matching | 100.00% | 128 |
| `cRiderRankingLoad::unknownSlot5` | Matching | 100.00% | 88 |
| `cTrickTutorialLoad::unknownSlot5` | Matching | 100.00% | 88 |
| `c1PFELoad::unknownSlot5` | Matching | 100.00% | 88 |
| `c2PFELoad::unknownSlot5` | Matching | 100.00% | 88 |
| `cFlakeSpinnerLoad::unknownSlot6` | Matching | 100.00% | 968 |
| `cFirstLoad::unknownSlot7` | Matching | 100.00% | 216 |
| `c1PTrackLoad::unknownSlot7` | Matching | 100.00% | 1016 |
| `c2PTrackLoad::unknownSlot7` | Matching | 100.00% | 1848 |
| `cFELoadFromQuit::unknownSlot7` | Matching | 100.00% | 232 |
| `cRiderRankingLoad::unknownSlot7` | Matching | 100.00% | 304 |
| `cTrickTutorialLoad::unknownSlot7` | Matching | 100.00% | 232 |
| `c1PFELoad::unknownSlot7` | Matching | 100.00% | 232 |
| `c2PFELoad::unknownSlot7` | Matching | 100.00% | 344 |
| `cFirstLoad::unknownSlot8` | Matching | 100.00% | 8 |
| `c1PTrackLoad::unknownSlot8` | Matching | 100.00% | 1672 |
| `c2PTrackLoad::unknownSlot8` | Matching | 100.00% | 888 |
| `cFELoadFromQuit::unknownSlot8` | Matching | 100.00% | 808 |
| `cRiderRankingLoad::unknownSlot8` | Matching | 100.00% | 1296 |
| `cTrickTutorialLoad::unknownSlot8` | Matching | 100.00% | 1656 |
| `c1PFELoad::unknownSlot8` | Matching | 100.00% | 1464 |
| `c2PFELoad::unknownSlot8` | Matching | 100.00% | 800 |
| `cFirstLoad::unknownSlot9` | Matching | 100.00% | 56 |
| `c1PTrackLoad::unknownSlot9` | Matching | 100.00% | 520 |
| `c2PTrackLoad::unknownSlot9` | Matching | 100.00% | 392 |
| `cFELoadFromQuit::unknownSlot9` | Matching | 100.00% | 72 |
| `cRiderRankingLoad::unknownSlot9` | Matching | 100.00% | 280 |
| `cTrickTutorialLoad::unknownSlot9` | Matching | 100.00% | 72 |
| `c1PFELoad::unknownSlot9` | Matching | 100.00% | 72 |
| `c2PFELoad::unknownSlot9` | Matching | 100.00% | 392 |
| `c2PFELoad::func_0024BBD0` | Partial | 99.52% | 1704 |
| `c1PFELoad::func_0024A188` | Partial | 98.85% | 1960 |

### `main/loadscreens`

21 matching, 3 partial, 1 not started (25 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cStartScreen::Init` | Matching | 100.00% | 208 |
| `cStartScreen::~cStartScreen(void)` | Matching | 100.00% | 80 |
| `global constructors keyed to cStartScreen::Init(void)` | Matching | 100.00% | 56 |
| `cStartScreen type_info function` | Matching | 100.00% | 80 |
| `cStartScreen::func_00182068` | Matching | 100.00% | 248 |
| `cStartScreen::func_001834A8` | Matching | 100.00% | 144 |
| `cStartScreen::func_00183538(unsigned short const *, int, int)` | Matching | 100.00% | 296 |
| `cStartScreen::func_00183660` | Matching | 100.00% | 296 |
| `cStartScreen::func_00183788(int, int)` | Matching | 100.00% | 864 |
| `cStartScreen::func_00183AE8(float, float, int, unsigned short const *)` | Matching | 100.00% | 312 |
| `cStartScreen::func_001843A0` | Matching | 100.00% | 8 |
| `func_001843E0(void*, float, float, int, float, float)` | Matching | 100.00% | 24 |
| `func_001844C8` | Matching | 100.00% | 64 |
| `func_00184508(void*, int)` | Matching | 100.00% | 32 |
| `cUnknown337FE8::func_00184528(tRGB const &)` | Matching | 100.00% | 16 |
| `func_00184538(void*)` | Matching | 100.00% | 64 |
| `func_00184578()` | Matching | 100.00% | 8 |
| `func_00184580(tARGB*, float, float, float)` | Matching | 100.00% | 32 |
| `cStartScreen::unknownSlot2` | Matching | 100.00% | 776 |
| `cStartScreen::unknownSlot3` | Matching | 100.00% | 8 |
| `cStartScreen::unknownSlot6` | Matching | 100.00% | 720 |
| `cStartScreen::func_001842A8(int)` | Partial | 97.14% | 112 |
| `cStartScreen::func_00183C20(int, int)` | Partial | 96.34% | 1672 |
| `func_00184318()` | Partial | 84.65% | 136 |

### `main/memcard`

133 matching, 1 partial, 0 not started (134 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cMCOverlayManager::CheckForCard(bool)` | Matching | 100.00% | 304 |
| `cMCOverlayManager::GatherDeviceInfo` | Matching | 100.00% | 376 |
| `cMCOverlayManager::GetDeviceDisplayString(int, unsigned short *, int)` | Matching | 100.00% | 512 |
| `cMCOverlayManager::GetMaxFiles` | Matching | 100.00% | 96 |
| `cMCOverlayManager::GetMessage(unsigned short *, int)` | Matching | 100.00% | 2096 |
| `cMCOverlayManager::ManagerGainState` | Matching | 100.00% | 72 |
| `cMCOverlayManager::ManagerLoseState` | Matching | 100.00% | 48 |
| `cMCOverlayManager::ManagerStart` | Matching | 100.00% | 96 |
| `cMCOverlayManager::OnHighlightNextDevice` | Matching | 100.00% | 56 |
| `cMCOverlayManager::OnHighlightNextFile` | Matching | 100.00% | 80 |
| `cMCOverlayManager::OnHighlightPrevDevice` | Matching | 100.00% | 48 |
| `cMCOverlayManager::OnHighlightPrevFile` | Matching | 100.00% | 72 |
| `cMCOverlayManager::ReadData(char *, int)` | Matching | 100.00% | 64 |
| `cMCOverlayManager::ReadFailed` | Matching | 100.00% | 104 |
| `cMCOverlayManager::SetAction(int)` | Matching | 100.00% | 64 |
| `cMCOverlayManager::SetState(int)` | Matching | 100.00% | 1072 |
| `cMCOverlayManager::SettingsWriteStart` | Matching | 100.00% | 200 |
| `cMCOverlayManager::UpdateCheckCards` | Matching | 100.00% | 400 |
| `cMCOverlayManager::UpdateCreateFile` | Matching | 100.00% | 152 |
| `cMCOverlayManager::UpdateDeleteDoneWait` | Matching | 100.00% | 256 |
| `cMCOverlayManager::UpdateDeleteProgress` | Matching | 100.00% | 152 |
| `cMCOverlayManager::UpdateFormatProgress` | Matching | 100.00% | 168 |
| `cMCOverlayManager::UpdateLoadProgress` | Matching | 100.00% | 424 |
| `cMCOverlayManager::UpdatePreSaveFileDelete` | Matching | 100.00% | 152 |
| `cMCOverlayManager::UpdatePreSaveFile` | Matching | 100.00% | 152 |
| `cMCOverlayManager::UpdateReadingCard` | Matching | 100.00% | 624 |
| `cMCOverlayManager::UpdateSaveFile` | Matching | 100.00% | 72 |
| `cMCOverlayManager::UpdateSaveProgress` | Matching | 100.00% | 384 |
| `cMCOverlayManager::WriteData(char *, int)` | Matching | 100.00% | 72 |
| `cMCOverlayManager::WriteFailed` | Matching | 100.00% | 112 |
| `cMCOverlayManager::WriteFile(unsigned short const *, char *, int)` | Matching | 100.00% | 88 |
| `cMCOverlayManager::WriteFile(char const *, char *, int)` | Matching | 100.00% | 88 |
| `cMCOverlayManager::WriteFile(int, char *, int)` | Matching | 100.00% | 88 |
| `cMCOverlayManager::~cMCOverlayManager(void)` | Matching | 100.00% | 48 |
| `global constructors keyed to cMCOverlayManager::mSaveInProgress` | Matching | 100.00% | 168 |
| `cMCOverlayManager::cMCOverlayManager(void)` | Matching | 100.00% | 240 |
| `cMCOverlayManager type_info function` | Matching | 100.00% | 64 |
| `cMCOverlayManager::callbackReadEnd` | Matching | 100.00% | 8 |
| `cMCOverlayManager::callbackReadFailed` | Matching | 100.00% | 8 |
| `cMCOverlayManager::callbackReadUpdate(int)` | Matching | 100.00% | 8 |
| `cMCOverlayManager::callbackWriteEnd` | Matching | 100.00% | 8 |
| `cMCOverlayManager::callbackWriteUpdate(int)` | Matching | 100.00% | 8 |
| `cMCOverlayManager::cleanUp` | Matching | 100.00% | 48 |
| `cMCOverlayManager::func_001CF628` | Matching | 100.00% | 32 |
| `cMCOverlayManager::func_001CF648` | Matching | 100.00% | 80 |
| `cMCOverlayManager::func_001CF698` | Matching | 100.00% | 80 |
| `cMCOverlayManager::func_001CF6E8` | Matching | 100.00% | 488 |
| `cMCOverlayManager::func_001CF8D0` | Matching | 100.00% | 72 |
| `cMCOverlayManager::func_001CFAA8` | Matching | 100.00% | 288 |
| `cMCOverlayManager::func_001CFCF8` | Matching | 100.00% | 488 |
| `cMCOverlayManager::func_001D0150` | Matching | 100.00% | 240 |
| `cMCOverlayManager::func_001D02E8` | Matching | 100.00% | 112 |
| `cMCOverlayManager::func_001D0358` | Matching | 100.00% | 200 |
| `cMCOverlayManager::func_001D0420` | Matching | 100.00% | 184 |
| `cMCOverlayManager::func_001D04D8` | Matching | 100.00% | 288 |
| `cMCOverlayManager::func_001D05F8` | Matching | 100.00% | 176 |
| `cMCOverlayManager::func_001D0A38` | Matching | 100.00% | 1168 |
| `cMCOverlayManager::func_001D0EC8` | Matching | 100.00% | 88 |
| `cMCOverlayManager::func_001D0F20` | Matching | 100.00% | 208 |
| `cMCOverlayManager::func_001D0FF0` | Matching | 100.00% | 200 |
| `cMCOverlayManager::func_001D10B8` | Matching | 100.00% | 248 |
| `cMCOverlayManager::func_001D11B0` | Matching | 100.00% | 184 |
| `cMCOverlayManager::func_001D1268` | Matching | 100.00% | 136 |
| `cMCOverlayManager::func_001D1498` | Matching | 100.00% | 648 |
| `cMCOverlayManager::func_001D1720` | Matching | 100.00% | 168 |
| `cMCOverlayManager::func_001D17C8` | Matching | 100.00% | 432 |
| `cMCOverlayManager::func_001D1A10` | Matching | 100.00% | 176 |
| `cMCOverlayManager::func_001D1BC0` | Matching | 100.00% | 112 |
| `cMCOverlayManager::func_001D1C30` | Matching | 100.00% | 336 |
| `cMCOverlayManager::func_001D22C8` | Matching | 100.00% | 88 |
| `cMCOverlayManager::func_001D2320` | Matching | 100.00% | 144 |
| `cMCOverlayManager::func_001D23B0` | Matching | 100.00% | 120 |
| `cMCOverlayManager::func_001D2428` | Matching | 100.00% | 120 |
| `cMCOverlayManager::func_001D24A0` | Matching | 100.00% | 88 |
| `cMCOverlayManager::func_001D24F8` | Matching | 100.00% | 144 |
| `cMCOverlayManager::func_001D2588` | Matching | 100.00% | 120 |
| `cMCOverlayManager::func_001D2600` | Matching | 100.00% | 72 |
| `cMCOverlayManager::func_001D2648` | Matching | 100.00% | 72 |
| `cMCOverlayManager::func_001D2690` | Matching | 100.00% | 72 |
| `cMCOverlayManager::func_001D26D8` | Matching | 100.00% | 152 |
| `cMCOverlayManager::func_001D2770` | Matching | 100.00% | 152 |
| `cMCOverlayManager::func_001D2808` | Matching | 100.00% | 152 |
| `cMCOverlayManager::func_001D28A0` | Matching | 100.00% | 152 |
| `cMCOverlayManager::func_001D2938` | Matching | 100.00% | 152 |
| `cMCOverlayManager::func_001D29D0` | Matching | 100.00% | 88 |
| `cMCOverlayManager::func_001D2A28` | Matching | 100.00% | 120 |
| `cMCOverlayManager::func_001D2AA0` | Matching | 100.00% | 152 |
| `cMCOverlayManager::func_001D2B38` | Matching | 100.00% | 88 |
| `cMCOverlayManager::func_001D2B90` | Matching | 100.00% | 88 |
| `cMCOverlayManager::func_001D2BE8` | Matching | 100.00% | 144 |
| `cMCOverlayManager::func_001D2C78` | Matching | 100.00% | 120 |
| `cMCOverlayManager::func_001D2CF0` | Matching | 100.00% | 96 |
| `func_001D2F50()` | Matching | 100.00% | 8 |
| `func_001D2F58()` | Matching | 100.00% | 8 |
| `func_001D2F98()` | Matching | 100.00% | 8 |
| `func_001D2FA0(char*, int)` | Matching | 100.00% | 32 |
| `func_001D2FC0()` | Matching | 100.00% | 8 |
| `func_001D2FC8(char*, int)` | Matching | 100.00% | 32 |
| `cMCOverlayManager::func_001D3A48` | Matching | 100.00% | 8 |
| `cMCOverlayManager::func_001D3A50` | Matching | 100.00% | 8 |
| `cMCOverlayManager::func_001D3A58` | Matching | 100.00% | 8 |
| `cMCOverlayManager::func_001D3A60` | Matching | 100.00% | 8 |
| `cMCOverlayManager::func_001D3A68` | Matching | 100.00% | 8 |
| `cMCOverlayManager::func_001D3A70(int)` | Matching | 100.00% | 8 |
| `cMCOverlayManager::func_001D3A78` | Matching | 100.00% | 8 |
| `cMCOverlayManager::func_001D3A80` | Matching | 100.00% | 8 |
| `cMCOverlayManager::func_001D3A88` | Matching | 100.00% | 8 |
| `cMCOverlayManager::func_001D3A90` | Matching | 100.00% | 8 |
| `cMCOverlayManager::func_001D3A98` | Matching | 100.00% | 8 |
| `cMCOverlayManager::func_001D3AA0` | Matching | 100.00% | 8 |
| `cMCOverlayManager::func_001D3AA8(unsigned short const *)` | Matching | 100.00% | 8 |
| `cMCOverlayManager::func_001D3AB0(unsigned short const *, unsigned short const *, unsigned short const *, int)` | Matching | 100.00% | 8 |
| `cMCOverlayManager::func_001D3AD0` | Matching | 100.00% | 8 |
| `cMCOverlayManager::func_001D3AD8` | Matching | 100.00% | 8 |
| `cMCOverlayManager::func_001D3AE0` | Matching | 100.00% | 8 |
| `cMCOverlayManager::func_001D3AF8` | Matching | 100.00% | 8 |
| `cMCOverlayManager::func_001D3B00` | Matching | 100.00% | 8 |
| `func_001D3B48(void*)` | Matching (inline copy) | 100.00% | 64 |
| `getProductCode(char*, int)` | Matching | 100.00% | 56 |
| `cMCOverlayManager::isManagerDone` | Matching | 100.00% | 16 |
| `cMCOverlayManager::isManagerLoaded` | Matching | 100.00% | 16 |
| `cMCOverlayManager::isManagerSaved` | Matching | 100.00% | 8 |
| `cMCOverlayManager::isSaveInProgress` | Matching | 100.00% | 16 |
| `cMCOverlayManager::managerDeviceSelectUpdate` | Matching | 100.00% | 200 |
| `cMCOverlayManager::readClose` | Matching | 100.00% | 48 |
| `cMCOverlayManager::readFile(int, char *, int)` | Matching | 100.00% | 72 |
| `cMCOverlayManager::readSetFileType(int)` | Matching | 100.00% | 264 |
| `cMCOverlayManager::readSetSize(int)` | Matching | 100.00% | 72 |
| `cMCOverlayManager::setTitleString(int)` | Matching | 100.00% | 256 |
| `cMCOverlayManager::update` | Matching | 100.00% | 152 |
| `cMCOverlayManager::writeClose` | Matching | 100.00% | 48 |
| `cMCOverlayManager::writeSetFileType(int)` | Matching | 100.00% | 264 |
| `cMCOverlayManager::writeSetSize(int)` | Matching | 100.00% | 72 |
| `cMCOverlayManager::ManagerLoadSaveUpdate` | Partial | 99.67% | 1512 |

### `mem/memalloc`

5 matching, 0 partial, 0 not started (5 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `REAL__MEM_alloc` | Matching | 100.00% | 40 |
| `_MEM_allocaligna` | Matching | 100.00% | 1360 |
| `func_002CC9A0` | Matching | 100.00% | 96 |
| `func_002CCF50` | Matching | 100.00% | 32 |
| `func_002CCF98` | Matching | 100.00% | 40 |

### `mem/memblock`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `MEM_initblock` | Matching | 100.00% | 232 |

### `mem/memclass`

6 matching, 3 partial, 0 not started (9 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `MEMCLASS_remove` | Matching | 100.00% | 112 |
| `func_002CD250` | Matching | 100.00% | 40 |
| `func_002CD278` | Matching | 100.00% | 648 |
| `func_002CD570` | Matching | 100.00% | 104 |
| `func_002CD5D8` | Matching | 100.00% | 72 |
| `func_002CD790` | Matching | 100.00% | 8 |
| `func_002CD620` | Partial | 97.22% | 144 |
| `func_002CD6B0` | Partial | 97.06% | 136 |
| `MEM_totalunused` | Partial | 95.45% | 88 |

### `mem/memfree`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `REAL__MEM_free` | Matching | 100.00% | 424 |

### `mem/memvalid`

7 matching, 0 partial, 0 not started (7 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `func_00252248` | Matching | 100.00% | 104 |
| `func_002CDCC8` | Matching | 100.00% | 248 |
| `func_002CDDC0` | Matching | 100.00% | 176 |
| `func_002CDE70` | Matching | 100.00% | 152 |
| `func_002CDF08` | Matching | 100.00% | 208 |
| `func_002CDFD8()` | Matching | 100.00% | 116 |
| `func_002CE04C(const void*, int)` | Matching (hand-written asm) | 100.00% | 200 |

### `mem/resize`

5 matching, 0 partial, 0 not started (5 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `MEM_tailsize` | Matching | 100.00% | 32 |
| `_MEM_resize` | Matching | 100.00% | 584 |
| `func_002CD9B0` | Matching | 100.00% | 8 |
| `func_002CD9B8` | Matching | 100.00% | 88 |
| `func_002CDA10` | Matching | 100.00% | 8 |

### `object/counternode`

54 matching, 0 partial, 0 not started (54 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cCounterNode::~cCounterNode(void)` | Matching | 100.00% | 24 |
| `cRestoreNode::~cRestoreNode(void)` | Matching | 100.00% | 24 |
| `cControllerNode::~cControllerNode(void)` | Matching | 100.00% | 72 |
| `cDeadNode::~cDeadNode(void)` | Matching | 100.00% | 64 |
| `global constructors keyed to cControllerNode::cControllerNode(int, int, tInstanceRecord *)` | Matching | 100.00% | 128 |
| `cCounterNode::cCounterNode(int, cBxReplayFrame *)` | Matching | 100.00% | 80 |
| `cCounterNode::cCounterNode(int, tInstanceRecord *, tMakeCounterData *)` | Matching | 100.00% | 112 |
| `cRestoreNode::cRestoreNode(tInstanceRecord *)` | Matching | 100.00% | 104 |
| `cRestoreNode::cRestoreNode(int, cBxReplayFrame *)` | Matching | 100.00% | 56 |
| `cControllerNode::cControllerNode(int, cBxReplayFrame *)` | Matching | 100.00% | 88 |
| `cControllerNode::cControllerNode(int, int, tInstanceRecord *)` | Matching | 100.00% | 72 |
| `cDeadNode::cDeadNode(tInstanceRecord *, int)` | Matching | 100.00% | 128 |
| `cCounterNode type_info function` | Matching | 100.00% | 96 |
| `cRestoreNode type_info function` | Matching | 100.00% | 88 |
| `cControllerNode type_info function` | Matching | 100.00% | 88 |
| `cCounterNodeState type_info function` | Matching | 100.00% | 80 |
| `cDeadNode type_info function` | Matching | 100.00% | 88 |
| `cControllerNode::clearActiveNode(tInstanceRecord *)` | Matching | 100.00% | 32 |
| `cCounterNode::expire(bool)` | Matching | 100.00% | 120 |
| `cRestoreNode::expire(bool)` | Matching | 100.00% | 8 |
| `cControllerNode::expire(bool)` | Matching | 100.00% | 120 |
| `cDeadNode::expire(bool)` | Matching | 100.00% | 8 |
| `cControllerNode::func_0013AAD0(void *, void *)` | Matching | 100.00% | 40 |
| `cControllerNode::func_0013AAF8(tScriptRider *, tScriptPose const *, tScriptPose const *)` | Matching | 100.00% | 248 |
| `cControllerNode::func_0013ABF0` | Matching | 100.00% | 152 |
| `cControllerNode::func_0013B748` | Matching | 100.00% | 8 |
| `func_0013B750()` | Matching | 100.00% | 8 |
| `cControllerNode::func_0013B758(t4Vector const &, t3Vector const &)` | Matching | 100.00% | 8 |
| `func_0013B760()` | Matching | 100.00% | 8 |
| `func_0013B768()` | Matching | 100.00% | 8 |
| `cControllerNode::func_0013B770(tCollideInfo const *, tCollideInfo const *)` | Matching | 100.00% | 40 |
| `func_0013B798()` | Matching | 100.00% | 8 |
| `func_0013B7A0()` | Matching | 100.00% | 8 |
| `cControllerNode::func_0013B7B0` | Matching | 100.00% | 8 |
| `cControllerNode::func_0013B7B8` | Matching | 100.00% | 8 |
| `func_0013B7C0()` | Matching | 100.00% | 8 |
| `func_0013B7C8()` | Matching | 100.00% | 8 |
| `cControllerNode::func_0013B7D0` | Matching | 100.00% | 8 |
| `func_0013B880` | Matching | 100.00% | 64 |
| `cControllerNode::func_0017DD98` | Matching | 100.00% | 8 |
| `cCounterNode::loseFocus` | Matching | 100.00% | 96 |
| `cControllerNode::loseFocus` | Matching | 100.00% | 88 |
| `cDeadNode::loseFocus` | Matching | 100.00% | 8 |
| `makeDead(tInstanceRecord*, const tMakeDeadData*)` | Matching | 100.00% | 624 |
| `cControllerNode::runExpireScript` | Matching | 100.00% | 80 |
| `cControllerNode::setActiveNode(tInstanceRecord *)` | Matching | 100.00% | 32 |
| `cCounterNode::signal(int, float)` | Matching | 100.00% | 560 |
| `cRestoreNode::signal(int, float)` | Matching | 100.00% | 8 |
| `cControllerNode::signal(int, float)` | Matching | 100.00% | 72 |
| `cDeadNode::signal(int, float)` | Matching | 100.00% | 8 |
| `cCounterNode::update` | Matching | 100.00% | 160 |
| `cCounterNode::writeToReplayFrame(cBxReplayFrame *)` | Matching | 100.00% | 88 |
| `cRestoreNode::writeToReplayFrame(cBxReplayFrame *)` | Matching | 100.00% | 8 |
| `cControllerNode::writeToReplayFrame(cBxReplayFrame *)` | Matching | 100.00% | 64 |

### `object/keyframeanim`

27 matching, 1 partial, 0 not started (28 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cAnimFrame::~cAnimFrame(void)` | Matching | 100.00% | 40 |
| `cCamAnimFrame::~cCamAnimFrame(void)` | Matching | 100.00% | 24 |
| `cMeshAnimFrame::~cMeshAnimFrame(void)` | Matching | 100.00% | 24 |
| `cAnimFrame::cAnimFrame(void)` | Matching | 100.00% | 56 |
| `cAnimFrame::cAnimFrame(tAnimRecord const *, float)` | Matching | 100.00% | 96 |
| `cCamAnimFrame::cCamAnimFrame(void)` | Matching | 100.00% | 64 |
| `cCamAnimFrame::cCamAnimFrame(tAnimRecord const *, float)` | Matching | 100.00% | 80 |
| `cMeshAnimFrame::cMeshAnimFrame(void)` | Matching | 100.00% | 72 |
| `cMeshAnimFrame::cMeshAnimFrame(tAnimRecord const *, float)` | Matching | 100.00% | 136 |
| `cAnimFrame type_info function` | Matching | 100.00% | 88 |
| `cCamAnimFrame type_info function` | Matching | 100.00% | 80 |
| `cMeshAnimFrame type_info function` | Matching | 100.00% | 80 |
| `func_001CBAF8(void*)` | Matching | 100.00% | 64 |
| `cCamAnimFrame::getAngles(t3Vector &) const` | Matching | 100.00% | 48 |
| `cCamAnimFrame::getFocalLength(float &) const` | Matching | 100.00% | 16 |
| `cMeshAnimFrame::getFrameMatrix(void) const` | Matching | 100.00% | 8 |
| `cCamAnimFrame::getPosition(t4Vector &) const` | Matching | 100.00% | 56 |
| `cAnimFrame::init` | Matching | 100.00% | 72 |
| `cMeshAnimFrame::init` | Matching | 100.00% | 48 |
| `cAnimChannel::nextSegment(int &, float)` | Matching | 100.00% | 192 |
| `cMeshAnimFrame::readFromReplayFrame(cBxReplayFrame *)` | Matching | 100.00% | 104 |
| `cAnimFrame::setAnimRecord(tAnimRecord const *, float)` | Matching | 100.00% | 120 |
| `cCamAnimFrame::setAnimRecord(tAnimRecord *, float)` | Matching | 100.00% | 8 |
| `cMeshAnimFrame::transform(t4Matrix const &)` | Matching | 100.00% | 192 |
| `cCamAnimFrame::update(float)` | Matching | 100.00% | 8 |
| `cMeshAnimFrame::update(float)` | Matching | 100.00% | 448 |
| `cMeshAnimFrame::writeToReplayFrame(cBxReplayFrame *)` | Matching | 100.00% | 120 |
| `cAnimFrame::update(float)` | Partial | 92.25% | 408 |

### `object/objnodes` (descriptive)

13 matching, 0 partial, 0 not started (13 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cModelsObjNode::~cModelsObjNode(void)` | Matching | 100.00% | 24 |
| `cSkyBoxObjNode::~cSkyBoxObjNode(void)` | Matching | 100.00% | 24 |
| `cTerrainObjNode::~cTerrainObjNode(void)` | Matching | 100.00% | 24 |
| `global constructors keyed to cTerrainObjNode::func_0017DF00(void)` | Matching | 100.00% | 168 |
| `cModelsObjNode::cModelsObjNode(int)` | Matching | 100.00% | 56 |
| `cSkyBoxObjNode::cSkyBoxObjNode(int)` | Matching | 100.00% | 208 |
| `cTerrainObjNode::cTerrainObjNode(int)` | Matching | 100.00% | 56 |
| `cModelsObjNode type_info function` | Matching | 100.00% | 80 |
| `cSkyBoxObjNode type_info function` | Matching | 100.00% | 80 |
| `cTerrainObjNode type_info function` | Matching | 100.00% | 80 |
| `cModelsObjNode::func_0017DF00` | Matching | 100.00% | 16 |
| `cSkyBoxObjNode::func_0017DF00` | Matching | 100.00% | 624 |
| `cTerrainObjNode::func_0017DF00` | Matching | 100.00% | 224 |

### `object/railmannode`

274 matching, 5 partial, 0 not started (279 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cBoostNode::~cBoostNode(void)` | Matching | 100.00% | 88 |
| `cFenceNode::~cFenceNode(void)` | Matching | 100.00% | 112 |
| `cMovieNode::~cMovieNode(void)` | Matching | 100.00% | 88 |
| `cTimerNode::~cTimerNode(void)` | Matching | 100.00% | 24 |
| `cCameraNode::~cCameraNode(void)` | Matching | 100.00% | 80 |
| `cRollerNode::~cRollerNode(void)` | Matching | 100.00% | 136 |
| `cZBoostNode::~cZBoostNode(void)` | Matching | 100.00% | 88 |
| `cCrackedNode::~cCrackedNode(void)` | Matching | 100.00% | 80 |
| `cEmitterNode::~cEmitterNode(void)` | Matching | 100.00% | 80 |
| `cRailManNode::~cRailManNode(void)` | Matching | 100.00% | 192 |
| `cTexFlipNode::~cTexFlipNode(void)` | Matching | 100.00% | 80 |
| `cCrowdBoxNode::~cCrowdBoxNode(void)` | Matching | 100.00% | 24 |
| `cDebounceNode::~cDebounceNode(void)` | Matching | 100.00% | 24 |
| `cLapBoostNode::~cLapBoostNode(void)` | Matching | 100.00% | 88 |
| `cMeshAnimNode::~cMeshAnimNode(void)` | Matching | 100.00% | 80 |
| `cParticleNode::~cParticleNode(void)` | Matching | 100.00% | 80 |
| `cUVScrollNode::~cUVScrollNode(void)` | Matching | 100.00% | 128 |
| `cCameraNodeState::~cCameraNodeState(void)` | Matching | 100.00% | 88 |
| `cRandomBoostNode::~cRandomBoostNode(void)` | Matching | 100.00% | 24 |
| `cTrickTriggerNode::~cTrickTriggerNode(void)` | Matching | 100.00% | 88 |
| `cTubeEndBoostNode::~cTubeEndBoostNode(void)` | Matching | 100.00% | 24 |
| `cCollideEmitterNode::~cCollideEmitterNode(void)` | Matching | 100.00% | 112 |
| `cUVScrollTexFlipNode::~cUVScrollTexFlipNode(void)` | Matching | 100.00% | 112 |
| `cTexFlip::~cTexFlip(void)` | Matching | 100.00% | 40 |
| `cFlagNode::~cFlagNode(void)` | Matching | 100.00% | 112 |
| `cRailNode::~cRailNode(void)` | Matching | 100.00% | 152 |
| `global constructors keyed to cRollerNode::~cRollerNode(void)` | Matching | 100.00% | 128 |
| `cBoostNode::cBoostNode(int, cBxReplayFrame *)` | Matching | 100.00% | 160 |
| `cBoostNode::cBoostNode(int, int, tInstanceRecord *, tMakeBoostData *)` | Matching | 100.00% | 248 |
| `cFenceNode::cFenceNode(int, cBxReplayFrame *)` | Matching | 100.00% | 184 |
| `cFenceNode::cFenceNode(int, tInstanceRecord *, tMakeFenceData *, tCollideInfo const *)` | Matching | 100.00% | 496 |
| `cFenceNode::cFenceNode(int, tInstanceRecord *, tMakeFenceData *, bool, float)` | Matching | 100.00% | 192 |
| `cMovieNode::cMovieNode(int, cBxReplayFrame *)` | Matching | 100.00% | 88 |
| `cMovieNode::cMovieNode(int, tInstanceRecord *, tMakeNodeData *)` | Matching | 100.00% | 96 |
| `cTimerNode::cTimerNode(int, cBxReplayFrame *)` | Matching | 100.00% | 80 |
| `cTimerNode::cTimerNode(int, tInstanceRecord *, tMakeTimerData *)` | Matching | 100.00% | 128 |
| `cCameraNode::cCameraNode(int, tMakeCameraData *)` | Matching | 100.00% | 168 |
| `cCameraNode::cCameraNode(int, tCameraNodeData const *)` | Matching | 100.00% | 144 |
| `cZBoostNode::cZBoostNode(int, cBxReplayFrame *)` | Matching | 100.00% | 160 |
| `cZBoostNode::cZBoostNode(int, tInstanceRecord *, tMakeZBoostData *)` | Matching | 100.00% | 240 |
| `cCrackedNode::cCrackedNode(int, cBxReplayFrame *)` | Matching | 100.00% | 120 |
| `cCrackedNode::cCrackedNode(int, tInstanceRecord *, tMakeCrackedData *, tCollideInfo const *)` | Matching | 100.00% | 208 |
| `cEmitterNode::cEmitterNode(int, cBxReplayFrame *)` | Matching | 100.00% | 152 |
| `cEmitterNode::cEmitterNode(int, tInstanceRecord *, tMakeParticleData *)` | Matching | 100.00% | 128 |
| `cRailManNode::cRailManNode(int)` | Matching | 100.00% | 112 |
| `cRailManNode::cRailManNode(int, cBxReplayFrame *)` | Matching | 100.00% | 160 |
| `cTexFlipNode::cTexFlipNode(int, cBxReplayFrame *)` | Matching | 100.00% | 120 |
| `cCrowdBoxNode::cCrowdBoxNode(int, cBxReplayFrame *)` | Matching | 100.00% | 88 |
| `cCrowdBoxNode::cCrowdBoxNode(int, tInstanceRecord *, tMakeCrowdBoxData *)` | Matching | 100.00% | 128 |
| `cDebounceNode::cDebounceNode(int, cBxReplayFrame *)` | Matching | 100.00% | 80 |
| `cDebounceNode::cDebounceNode(int, tInstanceRecord *, tMakeDebounceData const *)` | Matching | 100.00% | 104 |
| `cLapBoostNode::cLapBoostNode(int, cBxReplayFrame *)` | Matching | 100.00% | 160 |
| `cLapBoostNode::cLapBoostNode(int, tInstanceRecord *, tMakeLapBoostData *)` | Matching | 100.00% | 336 |
| `cMeshAnimNode::cMeshAnimNode(int, cBxReplayFrame *)` | Matching | 100.00% | 224 |
| `cMeshAnimNode::cMeshAnimNode(int, tInstanceRecord *, tMakeMeshAnimData *, tCollideInfo const *, cControllerNode *)` | Matching | 100.00% | 1880 |
| `cParticleNode::cParticleNode(int, cBxReplayFrame *)` | Matching | 100.00% | 136 |
| `cParticleNode::cParticleNode(int, tInstanceRecord *, tMakeParticleData *)` | Matching | 100.00% | 160 |
| `cUVScrollNode::cUVScrollNode(int, cBxReplayFrame *)` | Matching | 100.00% | 112 |
| `cUVScrollNode::cUVScrollNode(int, int, tInstanceRecord *, tMakeUVScrollData *)` | Matching | 100.00% | 200 |
| `cRandomBoostNode::cRandomBoostNode(int, cBxReplayFrame *)` | Matching | 100.00% | 120 |
| `cRandomBoostNode::cRandomBoostNode(int, tInstanceRecord *, tMakeRandomBoostData *)` | Matching | 100.00% | 224 |
| `cTrickTriggerNode::cTrickTriggerNode(int, cBxReplayFrame *)` | Matching | 100.00% | 176 |
| `cTrickTriggerNode::cTrickTriggerNode(int, tInstanceRecord *, tMakeTrickTriggerData *, cBoarder *)` | Matching | 100.00% | 224 |
| `cTubeEndBoostNode::cTubeEndBoostNode(int, cBxReplayFrame *)` | Matching | 100.00% | 168 |
| `cTubeEndBoostNode::cTubeEndBoostNode(int, tInstanceRecord *, tMakeTubeEndBoostData *)` | Matching | 100.00% | 376 |
| `cCollideEmitterNode::cCollideEmitterNode(int, cBxReplayFrame *)` | Matching | 100.00% | 200 |
| `cCollideEmitterNode::cCollideEmitterNode(int, tInstanceRecord *, cBoarder *, tScriptPose const *, tMakeParticleData *)` | Matching | 100.00% | 288 |
| `cUVScrollTexFlipNode::cUVScrollTexFlipNode(int, cBxReplayFrame *)` | Matching | 100.00% | 120 |
| `cTexFlip::cTexFlip(void)` | Matching | 100.00% | 40 |
| `cFlagNode::cFlagNode(int, cBxReplayFrame *)` | Matching | 100.00% | 184 |
| `cFlagNode::cFlagNode(int, tInstanceRecord *, tMakeFlagData *)` | Matching | 100.00% | 152 |
| `cRailNode::cRailNode(int, cBxReplayFrame *)` | Matching | 100.00% | 120 |
| `cRailNode::cRailNode(int, tInstanceRecord *, tMakeRailData *)` | Matching | 100.00% | 200 |
| `__builtin_vec_delete` | Matching | 100.00% | 64 |
| `cBoostNode type_info function` | Matching | 100.00% | 96 |
| `cFenceNode type_info function` | Matching | 100.00% | 96 |
| `cMovieNode type_info function` | Matching | 100.00% | 88 |
| `cRigidBody type_info function` | Matching | 100.00% | 80 |
| `cTimerNode type_info function` | Matching | 100.00% | 96 |
| `cCameraNode type_info function` | Matching | 100.00% | 96 |
| `cRollerNode type_info function` | Matching | 100.00% | 104 |
| `cZBoostNode type_info function` | Matching | 100.00% | 96 |
| `cCrackedNode type_info function` | Matching | 100.00% | 96 |
| `cEmitterNode type_info function` | Matching | 100.00% | 88 |
| `cRailManNode type_info function` | Matching | 100.00% | 88 |
| `cTexFlipNode type_info function` | Matching | 100.00% | 96 |
| `cCrowdBoxNode type_info function` | Matching | 100.00% | 96 |
| `cDebounceNode type_info function` | Matching | 100.00% | 88 |
| `cLapBoostNode type_info function` | Matching | 100.00% | 96 |
| `cMeshAnimNode type_info function` | Matching | 100.00% | 96 |
| `cParticleNode type_info function` | Matching | 100.00% | 88 |
| `cUVScrollNode type_info function` | Matching | 100.00% | 96 |
| `cFlagNodeState type_info function` | Matching | 100.00% | 120 |
| `cRailNodeState type_info function` | Matching | 100.00% | 120 |
| `cBoostNodeState type_info function` | Matching | 100.00% | 120 |
| `cFenceNodeState type_info function` | Matching | 100.00% | 120 |
| `cRigidBodyState type_info function` | Matching | 100.00% | 80 |
| `cTimerNodeState type_info function` | Matching | 100.00% | 120 |
| `cCameraNodeState type_info function` | Matching | 100.00% | 120 |
| `cRandomBoostNode type_info function` | Matching | 100.00% | 96 |
| `cRollerNodeState type_info function` | Matching | 100.00% | 120 |
| `cZBoostNodeState type_info function` | Matching | 100.00% | 120 |
| `cCrackedNodeState type_info function` | Matching | 100.00% | 120 |
| `cTexFlipNodeState type_info function` | Matching | 100.00% | 120 |
| `cTrickTriggerNode type_info function` | Matching | 100.00% | 96 |
| `cTubeEndBoostNode type_info function` | Matching | 100.00% | 96 |
| `cCrowdBoxNodeState type_info function` | Matching | 100.00% | 120 |
| `cLapBoostNodeState type_info function` | Matching | 100.00% | 120 |
| `cMeshAnimNodeState type_info function` | Matching | 100.00% | 120 |
| `cUVScrollNodeState type_info function` | Matching | 100.00% | 120 |
| `cCollideEmitterNode type_info function` | Matching | 100.00% | 96 |
| `cUVScrollTexFlipNode type_info function` | Matching | 100.00% | 96 |
| `cRandomBoostNodeState type_info function` | Matching | 100.00% | 120 |
| `cTrickTriggerNodeState type_info function` | Matching | 100.00% | 120 |
| `cTubeEndBoostNodeState type_info function` | Matching | 100.00% | 120 |
| `cCollideEmitterNodeState type_info function` | Matching | 100.00% | 120 |
| `cUVScrollTexFlipNodeState type_info function` | Matching | 100.00% | 120 |
| `cTexFlip type_info function` | Matching | 100.00% | 64 |
| `cFlagNode type_info function` | Matching | 100.00% | 96 |
| `cRailNode type_info function` | Matching | 100.00% | 96 |
| `cRailManNode::addRail(int, int)` | Matching | 100.00% | 296 |
| `cBoostNode::applyBoost(cBoarder *)` | Matching | 100.00% | 152 |
| `cRandomBoostNode::applyBoost(cBoarder *)` | Matching | 100.00% | 576 |
| `cTubeEndBoostNode::applyBoost(cBoarder *)` | Matching | 100.00% | 336 |
| `cBoostNode::boostEnd` | Matching | 100.00% | 8 |
| `cRandomBoostNode::boostEnd` | Matching | 100.00% | 128 |
| `cTubeEndBoostNode::boostEnd` | Matching | 100.00% | 128 |
| `cBoostNode::boostStart` | Matching | 100.00% | 8 |
| `cRandomBoostNode::boostStart` | Matching | 100.00% | 16 |
| `cTubeEndBoostNode::boostStart` | Matching | 100.00% | 16 |
| `cTimerNode::expire(bool)` | Matching | 100.00% | 96 |
| `cRollerNode::expire(bool)` | Matching | 100.00% | 72 |
| `cCrackedNode::expire(bool)` | Matching | 100.00% | 128 |
| `cDebounceNode::expire(bool)` | Matching | 100.00% | 96 |
| `cLapBoostNode::expire(bool)` | Matching | 100.00% | 24 |
| `cRailNode::expire(bool)` | Matching | 100.00% | 96 |
| `cFenceNode::func_0013B798(tScriptRider *, tScriptPose const *, tScriptPose const *)` | Matching | 100.00% | 168 |
| `cCrackedNode::func_0013B798(tScriptRider *, tScriptPose const *, tScriptPose const *)` | Matching | 100.00% | 32 |
| `cTexFlipNode::func_0013B798(tScriptRider *, tScriptPose const *, tScriptPose const *)` | Matching | 100.00% | 64 |
| `cUVScrollNode::func_0013B798(tScriptRider *, tScriptPose const *, tScriptPose const *)` | Matching | 100.00% | 64 |
| `cRollerNode::func_0013B7C0` | Matching | 100.00% | 8 |
| `cRollerNode::func_0013B7C8` | Matching | 100.00% | 16 |
| `cRollerNode::func_0013B7D0` | Matching | 100.00% | 8 |
| `cRollerNode::func_0013E6A0` | Matching | 100.00% | 448 |
| `cRollerNode::func_0013ED30(t4Vector const &)` | Matching | 100.00% | 120 |
| `cRollerNode::func_0013EDA8` | Matching | 100.00% | 1416 |
| `cRollerNode::func_0013F330(cControllerNode *)` | Matching | 100.00% | 280 |
| `cRollerNode::func_0013F448(cBoarder *)` | Matching | 100.00% | 384 |
| `cRollerNode::func_0013F5C8(cRollerNode *)` | Matching | 100.00% | 1072 |
| `cRailNode::func_001403C0` | Matching | 100.00% | 64 |
| `cRailNode::func_00140400` | Matching | 100.00% | 64 |
| `cUVScrollNode::func_001421A8` | Matching | 100.00% | 120 |
| `cUVScrollNode::func_00142220` | Matching | 100.00% | 192 |
| `cUVScrollNode::func_001427B8(tTexFlipMaterialBlockRecord *, int)` | Matching | 100.00% | 400 |
| `cTexFlip::func_00142C78(int)` | Matching | 100.00% | 200 |
| `cTexFlip::func_00142DA8` | Matching | 100.00% | 232 |
| `cFlagNode::func_00144938` | Matching | 100.00% | 1296 |
| `cFlagNode::func_00144EC8` | Matching | 100.00% | 912 |
| `cCrackedNode::func_00145808(tCollideInfo const *)` | Matching | 100.00% | 128 |
| `func_001458E0()` | Matching | 100.00% | 520 |
| `func_00145AE8()` | Matching | 100.00% | 64 |
| `cCrowdBoxNode::func_00145C00` | Matching | 100.00% | 136 |
| `cCrowdBoxNode::func_00145E08` | Matching | 100.00% | 440 |
| `cCameraNode::func_00148550` | Matching | 100.00% | 16 |
| `cCollideEmitterNode::func_00148748` | Matching | 100.00% | 328 |
| `func_00148900(cBoarder*)` | Matching | 100.00% | 72 |
| `cMovieNode::func_00148B28` | Matching | 100.00% | 416 |
| `cRailManNode::func_00148ED8(int)` | Matching | 100.00% | 152 |
| `cCameraNodeState::func_00149338(float &) const` | Matching | 100.00% | 16 |
| `cCameraNodeState::func_00149348(t3Vector &) const` | Matching | 100.00% | 56 |
| `cCameraNodeState::func_00149380(t4Vector &) const` | Matching | 100.00% | 64 |
| `func_001493C8()` | Matching | 100.00% | 8 |
| `func_001493D0()` | Matching | 100.00% | 8 |
| `func_001493D8()` | Matching | 100.00% | 8 |
| `func_001493E0()` | Matching | 100.00% | 8 |
| `func_00149A50()` | Matching | 100.00% | 56 |
| `func_00149A88()` | Matching | 100.00% | 24 |
| `func_00149B60(int, int)` | Matching | 100.00% | 24 |
| `cRollerNode::func_00149E30` | Matching | 100.00% | 8 |
| `cRollerNode::func_00149E38` | Matching | 100.00% | 8 |
| `cRollerNode::func_00149E40` | Matching | 100.00% | 8 |
| `func_00149EE8(void*, t4vect*)` | Matching | 100.00% | 8 |
| `func_00149EF0(t4Matrix&, const t4Vector&)` | Matching | 100.00% | 8 |
| `func_00149EF8(const tObjectUnknown149EF8*, int)` | Matching | 100.00% | 16 |
| `func_00149F08(tquat const &, tquat const &)` | Matching | 100.00% | 208 |
| `func_00149FD8(const t4Vector&, float)` | Matching | 100.00% | 48 |
| `func_0014A008(const t3Vector&, float)` | Matching | 100.00% | 48 |
| `func_0014A038(t4Vector&, const t4Vector&)` | Matching | 100.00% | 8 |
| `func_0014A080(void*)` | Matching | 100.00% | 64 |
| `func_0014A9F8(t4Vector&, const t4Vector&)` | Matching | 100.00% | 24 |
| `func_0014AA60` | Matching | 100.00% | 64 |
| `cFenceNode::func_0017DF00` | Matching | 100.00% | 408 |
| `cMovieNode::func_0017DF00` | Matching | 100.00% | 152 |
| `cCameraNode::func_0017DF00` | Matching | 100.00% | 8 |
| `cRollerNode::func_0017DF00` | Matching | 100.00% | 408 |
| `cCrackedNode::func_0017DF00` | Matching | 100.00% | 8 |
| `cEmitterNode::func_0017DF00` | Matching | 100.00% | 8 |
| `cTexFlipNode::func_0017DF00` | Matching | 100.00% | 32 |
| `cCrowdBoxNode::func_0017DF00` | Matching | 100.00% | 216 |
| `cLapBoostNode::func_0017DF00` | Matching | 100.00% | 8 |
| `cParticleNode::func_0017DF00` | Matching | 100.00% | 8 |
| `cUVScrollNode::func_0017DF00` | Matching | 100.00% | 232 |
| `cCollideEmitterNode::func_0017DF00` | Matching | 100.00% | 8 |
| `cUVScrollTexFlipNode::func_0017DF00` | Matching | 100.00% | 56 |
| `cFlagNode::func_0017DF00` | Matching | 100.00% | 408 |
| `cMeshAnimNode::init` | Matching | 100.00% | 752 |
| `cTimerNode::loseFocus` | Matching | 100.00% | 64 |
| `cRollerNode::loseFocus` | Matching | 100.00% | 56 |
| `cCrackedNode::loseFocus` | Matching | 100.00% | 96 |
| `cDebounceNode::loseFocus` | Matching | 100.00% | 64 |
| `cLapBoostNode::loseFocus` | Matching | 100.00% | 8 |
| `cMeshAnimNode::loseFocus` | Matching | 100.00% | 120 |
| `cRailNode::loseFocus` | Matching | 100.00% | 64 |
| `cFenceNode::makeNeighbour(tInstanceRecord *, bool)` | Matching | 100.00% | 480 |
| `cFenceNode::neighbourCollide(bool, float)` | Matching | 100.00% | 96 |
| `cCameraNode::readFromReplayFrame(cBxReplayFrame *)` | Matching | 100.00% | 8 |
| `cFenceNode::setForce(float)` | Matching | 100.00% | 168 |
| `cFenceNode::setupFence` | Matching | 100.00% | 1072 |
| `cTexFlip::setupMaterialRecords` | Matching | 100.00% | 104 |
| `cBoostNode::signal(int, float)` | Matching | 100.00% | 32 |
| `cTimerNode::signal(int, float)` | Matching | 100.00% | 56 |
| `cCrackedNode::signal(int, float)` | Matching | 100.00% | 64 |
| `cTexFlipNode::signal(int, float)` | Matching | 100.00% | 288 |
| `cParticleNode::signal(int, float)` | Matching | 100.00% | 64 |
| `cUVScrollNode::signal(int, float)` | Matching | 100.00% | 280 |
| `cUVScrollTexFlipNode::signal(int, float)` | Matching | 100.00% | 216 |
| `cRailNode::signal(int, float)` | Matching | 100.00% | 40 |
| `cFenceNode::updateGrid` | Matching | 100.00% | 808 |
| `cRollerNode::updateMOI` | Matching | 100.00% | 1376 |
| `cBoostNode::update` | Matching | 100.00% | 432 |
| `cFenceNode::update` | Matching | 100.00% | 360 |
| `cMovieNode::update` | Matching | 100.00% | 8 |
| `cTimerNode::update` | Matching | 100.00% | 264 |
| `cCameraNode::update` | Matching | 100.00% | 136 |
| `cRollerNode::update` | Matching | 100.00% | 1160 |
| `cZBoostNode::update` | Matching | 100.00% | 704 |
| `cCrackedNode::update` | Matching | 100.00% | 288 |
| `cEmitterNode::update` | Matching | 100.00% | 200 |
| `cTexFlipNode::update` | Matching | 100.00% | 704 |
| `cCrowdBoxNode::update` | Matching | 100.00% | 384 |
| `cDebounceNode::update` | Matching | 100.00% | 72 |
| `cLapBoostNode::update` | Matching | 100.00% | 1528 |
| `cMeshAnimNode::update` | Matching | 100.00% | 624 |
| `cParticleNode::update` | Matching | 100.00% | 136 |
| `cUVScrollNode::update` | Matching | 100.00% | 944 |
| `cTrickTriggerNode::update` | Matching | 100.00% | 456 |
| `cCollideEmitterNode::update` | Matching | 100.00% | 160 |
| `cUVScrollTexFlipNode::update` | Matching | 100.00% | 640 |
| `cFlagNode::update` | Matching | 100.00% | 128 |
| `cRailNode::update` | Matching | 100.00% | 72 |
| `cBoostNode::writeToReplayFrame(cBxReplayFrame *)` | Matching | 100.00% | 88 |
| `cFenceNode::writeToReplayFrame(cBxReplayFrame *)` | Matching | 100.00% | 104 |
| `cMovieNode::writeToReplayFrame(cBxReplayFrame *)` | Matching | 100.00% | 8 |
| `cTimerNode::writeToReplayFrame(cBxReplayFrame *)` | Matching | 100.00% | 88 |
| `cCameraNode::writeToReplayFrame(cBxReplayFrame *)` | Matching | 100.00% | 8 |
| `cRollerNode::writeToReplayFrame(cBxReplayFrame *)` | Matching | 100.00% | 96 |
| `cZBoostNode::writeToReplayFrame(cBxReplayFrame *)` | Matching | 100.00% | 88 |
| `cCrackedNode::writeToReplayFrame(cBxReplayFrame *)` | Matching | 100.00% | 88 |
| `cEmitterNode::writeToReplayFrame(cBxReplayFrame *)` | Matching | 100.00% | 88 |
| `cRailManNode::writeToReplayFrame(cBxReplayFrame *)` | Matching | 100.00% | 64 |
| `cTexFlipNode::writeToReplayFrame(cBxReplayFrame *)` | Matching | 100.00% | 88 |
| `cCrowdBoxNode::writeToReplayFrame(cBxReplayFrame *)` | Matching | 100.00% | 88 |
| `cDebounceNode::writeToReplayFrame(cBxReplayFrame *)` | Matching | 100.00% | 64 |
| `cLapBoostNode::writeToReplayFrame(cBxReplayFrame *)` | Matching | 100.00% | 88 |
| `cMeshAnimNode::writeToReplayFrame(cBxReplayFrame *)` | Matching | 100.00% | 88 |
| `cParticleNode::writeToReplayFrame(cBxReplayFrame *)` | Matching | 100.00% | 72 |
| `cUVScrollNode::writeToReplayFrame(cBxReplayFrame *)` | Matching | 100.00% | 104 |
| `cRandomBoostNode::writeToReplayFrame(cBxReplayFrame *)` | Matching | 100.00% | 88 |
| `cTrickTriggerNode::writeToReplayFrame(cBxReplayFrame *)` | Matching | 100.00% | 88 |
| `cTubeEndBoostNode::writeToReplayFrame(cBxReplayFrame *)` | Matching | 100.00% | 104 |
| `cCollideEmitterNode::writeToReplayFrame(cBxReplayFrame *)` | Matching | 100.00% | 128 |
| `cUVScrollTexFlipNode::writeToReplayFrame(cBxReplayFrame *)` | Matching | 100.00% | 88 |
| `cFlagNode::writeToReplayFrame(cBxReplayFrame *)` | Matching | 100.00% | 104 |
| `cRailNode::writeToReplayFrame(cBxReplayFrame *)` | Matching | 100.00% | 88 |
| `cTexFlip::func_00142AF0(tInstanceRecord *, int)` | Partial | 99.77% | 392 |
| `cMeshAnimNode::func_0017DF00` | Partial | 99.74% | 896 |
| `cTexFlipNode::cTexFlipNode(int, tInstanceRecord *, tMakeTexFlipData *)` | Partial | 98.98% | 432 |
| `cUVScrollTexFlipNode::cUVScrollTexFlipNode(int, tInstanceRecord *, tMakeUVScrollTexFlipData *)` | Partial | 98.78% | 360 |
| `cCameraNode::func_00148350(tCameraNodeData const *)` | Partial | 92.81% | 296 |

### `object/scriptnode` (descriptive)

22 matching, 1 partial, 0 not started (23 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cScriptNode::~cScriptNode(void)` | Matching | 100.00% | 24 |
| `global constructors keyed to cScriptNode::cScriptNode(int, int, void *, tScriptRider *, tScriptPose const *, tScriptPose const *)` | Matching | 100.00% | 128 |
| `cScriptNode::cScriptNode(int, cBxReplayFrame *)` | Matching | 100.00% | 224 |
| `cScriptNode::cScriptNode(int, char const *, tScriptRider *, tScriptPose const *, tScriptPose const *)` | Matching | 100.00% | 184 |
| `cScriptNode::cScriptNode(int, int, tScriptRider *, tScriptPose const *, tScriptPose const *)` | Matching | 100.00% | 168 |
| `cScriptNode::cScriptNode(int, int, void *, tScriptRider *, tScriptPose const *, tScriptPose const *)` | Matching | 100.00% | 184 |
| `cScriptNode type_info function` | Matching | 100.00% | 96 |
| `cScriptNodeState type_info function` | Matching | 100.00% | 80 |
| `cScriptNode::func_0013BA30(tScriptRider *, tScriptPose const *, tScriptPose const *)` | Matching | 100.00% | 168 |
| `func_0013BAD8(const char*)` | Matching | 100.00% | 176 |
| `func_0013BB88(const char*)` | Matching | 100.00% | 56 |
| `func_0013BBC0(int)` | Matching | 100.00% | 184 |
| `func_0013BD40(tInstanceRecord *, tScriptRider *, tScriptPose const *, tScriptPose const *)` | Matching | 100.00% | 312 |
| `cScriptNode::func_0013BFD0` | Matching | 100.00% | 1536 |
| `cScriptNode::func_0013C5D0(tScriptArgCommand *)` | Matching | 100.00% | 2792 |
| `cScriptNode::func_0013D0B8(tMakeCameraData *)` | Matching | 100.00% | 120 |
| `cScriptNode::func_0013D130(tScriptArgCommand *)` | Matching | 100.00% | 456 |
| `func_0013D538(int, void*)` | Matching | 100.00% | 144 |
| `cScriptNode::func_0013D5C8` | Matching | 100.00% | 8 |
| `func_0013D680` | Matching | 100.00% | 64 |
| `cScriptNode::update` | Matching | 100.00% | 8 |
| `cScriptNode::writeToReplayFrame(cBxReplayFrame *)` | Matching | 100.00% | 224 |
| `cScriptNode::func_0013BE78` | Partial | 99.30% | 344 |

### `object/splinepathnode` (descriptive)

17 matching, 0 partial, 0 not started (17 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cUnknown2514C0::~cUnknown2514C0(void)` | Matching | 100.00% | 32 |
| `cSplinePathNode::~cSplinePathNode(void)` | Matching | 100.00% | 96 |
| `global constructors keyed to cSplinePathNode::cSplinePathNode(int, tInstanceRecord *, tSplinePathData const *)` | Matching | 100.00% | 208 |
| `cSplinePathNode::cSplinePathNode(int, cBxReplayFrame *)` | Matching | 100.00% | 448 |
| `cSplinePathNode::cSplinePathNode(int, tInstanceRecord *, tSplinePathData const *)` | Matching | 100.00% | 888 |
| `cSplinePathNode type_info function` | Matching | 100.00% | 96 |
| `cSplinePathNodeState type_info function` | Matching | 100.00% | 120 |
| `cSplinePathNode::func_0017DF00` | Matching | 100.00% | 1504 |
| `cSplinePathNode::func_001FA838(t4Vector *)` | Matching | 100.00% | 160 |
| `cSplinePathNode::func_001FA8D8(int, t4Vector *, float)` | Matching | 100.00% | 504 |
| `cSplinePathNode::func_001FAAD0(t4Vector *)` | Matching | 100.00% | 248 |
| `cSplinePathNode::func_001FB300(tRGB const &)` | Matching | 100.00% | 80 |
| `cSplinePathNode::func_001FB350(float)` | Matching | 100.00% | 24 |
| `func_001FB3E8` | Matching (inline copy) | 100.00% | 64 |
| `func_001FB428` | Matching (inline copy) | 100.00% | 64 |
| `cSplinePathNode::update` | Matching | 100.00% | 408 |
| `cSplinePathNode::writeToReplayFrame(cBxReplayFrame *)` | Matching | 100.00% | 136 |

### `path/aipath`

8 matching, 0 partial, 0 not started (8 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `global constructors keyed to cAIPath::populateDataWithDefaults(void)` | Matching | 100.00% | 104 |
| `cAIPath type_info function` | Matching | 100.00% | 80 |
| `func_00196858(cAIPath*, float)` | Matching | 100.00% | 112 |
| `cAIPath::getIsResetPath(void) const` | Matching | 100.00% | 8 |
| `cAIPath::getPathAttributes(void) const` | Matching | 100.00% | 8 |
| `cAIPath::getResetPos(float &) const` | Matching | 100.00% | 256 |
| `cAIPath::populateDataWithDefaults` | Matching | 100.00% | 24 |
| `cAIPath::populateData(char *, int, int)` | Matching | 100.00% | 64 |

### `path/basepath`

22 matching, 0 partial, 0 not started (22 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `global constructors keyed to cPath::initPath(char *)` | Matching | 100.00% | 104 |
| `cPath type_info function` | Matching | 100.00% | 64 |
| `cPath::func_00197250(t4vect const &, t4vect *, float *)` | Matching | 100.00% | 552 |
| `cPath::func_00197478(t4vect const &, t4vect *, float *, tAIUnknown390 *)` | Matching | 100.00% | 704 |
| `cPath::func_00197738(float)` | Matching | 100.00% | 104 |
| `cPath::func_001977A0(int, int)` | Matching | 100.00% | 80 |
| `cPath::func_001977F0(int)` | Matching | 100.00% | 64 |
| `func_00197D70(const t4Vector&, float)` | Matching (inline copy) | 100.00% | 48 |
| `cPath::getAllEvents` | Matching | 100.00% | 8 |
| `cPath::getEventsInRange(float, float, tPathEventNode ***, int *, int)` | Matching | 100.00% | 232 |
| `cPath::getLength(void) const` | Matching | 100.00% | 64 |
| `cPath::getNumEvents(void) const` | Matching | 100.00% | 8 |
| `cPath::getPathPos(float, bool *) const` | Matching | 100.00% | 344 |
| `cPath::getProximity(t4vect const &) const` | Matching | 100.00% | 224 |
| `cPath::getStart(void) const` | Matching | 100.00% | 48 |
| `cPath::initPath(char *)` | Matching | 100.00% | 520 |
| `cPath::isForkInPath(float, float)` | Matching | 100.00% | 112 |
| `cPath::isPathInBox(t3Vector const &, t3Vector const &) const` | Matching | 100.00% | 120 |
| `cPath::populateDataWithDefaults` | Matching | 100.00% | 8 |
| `cPath::populateData(char *, int, int)` | Matching | 100.00% | 8 |
| `cPath::populateEvent(char *, tPathEventNode *)` | Matching | 100.00% | 224 |
| `cPath::populateNode(char *, cPath::tPathNode *)` | Matching | 100.00% | 64 |

### `path/pathsys`

17 matching, 0 partial, 0 not started (17 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `global constructors keyed to cPathSys::loadPaths(char const *)` | Matching | 100.00% | 104 |
| `cPathSys::func_00197EF0` | Matching | 100.00% | 8 |
| `cPathSys::func_00197EF8(int)` | Matching | 100.00% | 16 |
| `cPathSys::func_00197F08(t4vect const &, cAIPath **, int)` | Matching | 100.00% | 32 |
| `cPathSys::func_00197F28(t4vect const &, cAIPath **, int, int)` | Matching | 100.00% | 488 |
| `cPathSys::func_00198110(t4vect const &, cEventPath **, int)` | Matching | 100.00% | 448 |
| `cPathSys::func_001982D0(t4vect *, float)` | Matching | 100.00% | 256 |
| `cPathSys::func_00198688(cEventPath *)` | Matching | 100.00% | 80 |
| `cPathSys::func_001986D8(cAIPath *)` | Matching | 100.00% | 72 |
| `func_00198750(float*, const char*)` | Matching | 100.00% | 24 |
| `func_001987D0(void*)` | Matching (inline copy) | 100.00% | 64 |
| `cPathSys::loadAIPaths(char *)` | Matching | 100.00% | 368 |
| `cPathSys::loadPaths(char const *)` | Matching | 100.00% | 240 |
| `cPathSys::loadTrackPaths(char *)` | Matching | 100.00% | 328 |
| `pathREAD_t3Vector(t3Vector*, const char*)` | Matching | 100.00% | 24 |
| `pathREAD_tInt32(int*, const char*)` | Matching | 100.00% | 24 |
| `cPathSys::purgePaths` | Matching | 100.00% | 96 |

### `realcore/codec/cmn/refdecode`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `REF_decode(const void*, void*, int)` | Matching | 100.00% | 808 |

### `realcore/codec/cmn/unpack`

4 matching, 0 partial, 0 not started (4 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `REAL__unpack` | Matching | 100.00% | 432 |
| `REAL__unpack_wrapper_` | Matching | 100.00% | 32 |
| `REAL__unpacksize` | Matching | 100.00% | 480 |
| `REAL__unpacksize_wrapper_` | Matching | 100.00% | 32 |

### `realcore/file/cmn/hlafile`

20 matching, 0 partial, 0 not started (20 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `ASYNCFILE_cancel(int)` | Matching | 100.00% | 224 |
| `ASYNCFILE_getstatus(int)` | Matching | 100.00% | 88 |
| `ASYNCFILE_init` | Matching | 100.00% | 208 |
| `ASYNCFILE_load(const char*, int)` | Matching | 100.00% | 176 |
| `ASYNCFILE_loadat` | Matching | 100.00% | 200 |
| `ASYNCFILE_read(int, int, void*, int)` | Matching | 100.00% | 216 |
| `ASYNCFILE_release(int, void**, int*)` | Matching | 100.00% | 280 |
| `ASYNCFILE_restore` | Matching | 100.00% | 240 |
| `ASYNCFILE_setcallback(int, void (*)(int))` | Matching | 100.00% | 152 |
| `finishrequest(REQUESTSTRUCTtag*)` | Matching | 100.00% | 144 |
| `loadfileclosecallback(int, int, void*)` | Matching | 100.00% | 56 |
| `loadfileopencallback(int, int, void*)` | Matching | 100.00% | 256 |
| `loadfilereadcallback(int, int, void*)` | Matching | 100.00% | 240 |
| `loadfilesizecallback(int, int, void*)` | Matching | 100.00% | 216 |
| `locaterequest(int)` | Matching | 100.00% | 72 |
| `newrequestid(REQUESTSTRUCTtag*)` | Matching | 100.00% | 48 |
| `queueadd(REQUESTQUEUE*, REQUESTSTRUCTtag*)` | Matching | 100.00% | 104 |
| `queuefetch(REQUESTQUEUE*)` | Matching | 100.00% | 104 |
| `readfilereadcallback(int, int, void*)` | Matching | 100.00% | 200 |
| `releaserequest(REQUESTSTRUCTtag*)` | Matching | 100.00% | 96 |

### `realcore/file/cmn/hlsfile`

23 matching, 0 partial, 0 not started (23 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `FILE_exists` | Matching | 100.00% | 32 |
| `FILE_loadat` | Matching | 100.00% | 88 |
| `FILE_loadatz` | Matching | 100.00% | 80 |
| `FILE_loadbigheader` | Matching | 100.00% | 80 |
| `FILE_loadbigheaderz` | Matching | 100.00% | 80 |
| `FILE_loadsize` | Matching | 100.00% | 112 |
| `FILE_loadsizez` | Matching | 100.00% | 112 |
| `FILE_loadz` | Matching | 100.00% | 80 |
| `FILE_save` | Matching | 100.00% | 224 |
| `FILE_savez` | Matching | 100.00% | 240 |
| `FILE_scatterload` | Matching | 100.00% | 112 |
| `FILE_scatterloadz` | Matching | 100.00% | 104 |
| `FILE_size` | Matching | 100.00% | 80 |
| `FILE_sizez` | Matching | 100.00% | 72 |
| `FILE_unpacksize` | Matching | 100.00% | 40 |
| `FILE_unpacksizez` | Matching | 100.00% | 56 |
| `REAL__loadfileadr_` | Matching | 100.00% | 80 |
| `filesizeatom` | Matching | 100.00% | 112 |
| `loadbigheaderatom` | Matching | 100.00% | 352 |
| `loadfileatatom(int, void*)` | Matching | 100.00% | 152 |
| `loadfileatom(int, void*)` | Matching | 100.00% | 184 |
| `loadfilesizeatom(int, void*)` | Matching | 100.00% | 192 |
| `scatterloadatom` | Matching | 100.00% | 152 |

### `realcore/file/cmn/loadpack`

4 matching, 0 partial, 0 not started (4 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `FILE_loadpack` | Matching | 100.00% | 32 |
| `FILE_loadpackat` | Matching | 100.00% | 32 |
| `FILE_loadpackatz` | Matching | 100.00% | 312 |
| `FILE_loadpackz` | Matching | 100.00% | 312 |

### `realcore/file/cmn/locatbig`

10 matching, 1 partial, 0 not started (11 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `BIG_count` | Matching | 100.00% | 184 |
| `BIG_locate` | Matching | 100.00% | 48 |
| `BIG_locateentry` | Matching | 100.00% | 32 |
| `BIG_locatemany` | Matching | 100.00% | 144 |
| `BIG_locateoffset` | Matching | 100.00% | 48 |
| `BIG_locatez` | Matching | 100.00% | 72 |
| `BIG_name` | Matching | 100.00% | 88 |
| `BIG_pointer` | Matching | 100.00% | 72 |
| `BIG_sizeofheader` | Matching | 100.00% | 184 |
| `BIG_typeofheader` | Matching | 100.00% | 128 |
| `BIG_locateentryz` | Partial | 91.44% | 592 |

### `realcore/file/cmn/stream`

36 matching, 0 partial, 0 not started (36 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `STREAM_buffersize` | Matching | 100.00% | 56 |
| `STREAM_bufferusage` | Matching | 100.00% | 48 |
| `STREAM_cancelrequest` | Matching | 100.00% | 640 |
| `STREAM_create` | Matching | 100.00% | 552 |
| `STREAM_destroy` | Matching | 100.00% | 168 |
| `STREAM_get` | Matching | 100.00% | 264 |
| `STREAM_gettable` | Matching | 100.00% | 48 |
| `STREAM_isendofstream` | Matching | 100.00% | 72 |
| `STREAM_kill` | Matching | 100.00% | 464 |
| `STREAM_overhead` | Matching | 100.00% | 40 |
| `STREAM_queuefile` | Matching | 100.00% | 248 |
| `STREAM_queuemem` | Matching | 100.00% | 272 |
| `STREAM_release` | Matching | 100.00% | 224 |
| `STREAM_requeststate` | Matching | 100.00% | 80 |
| `STREAM_setfilter` | Matching | 100.00% | 224 |
| `STREAM_setgreedylevel` | Matching | 100.00% | 112 |
| `STREAM_setgreedystate` | Matching | 100.00% | 96 |
| `STREAM_setpriority` | Matching | 100.00% | 80 |
| `STREAM_state` | Matching | 100.00% | 48 |
| `STREAM_taphandle` | Matching | 100.00% | 96 |
| `STREAM_tapnum` | Matching | 100.00% | 48 |
| `STREAM_taprequestid` | Matching | 100.00% | 200 |
| `closecallback(int, int, void*)` | Matching | 100.00% | 88 |
| `decbufferusage(STREAMHEADERtag*, int)` | Matching | 100.00% | 144 |
| `filterchunk(STREAMHEADERtag*, STREAMCHUNKHDR*)` | Matching | 100.00% | 88 |
| `freerequest(STREAMHEADERtag*, REQUESTSTRUCTtag*)` | Matching | 100.00% | 112 |
| `getfreerequest(STREAMHEADERtag*)` | Matching | 100.00% | 128 |
| `inbetween(char *, char *, char *)` | Matching | 100.00% | 64 |
| `locaterequest(STREAMHEADERtag*, int)` | Matching | 100.00% | 72 |
| `opencallback(int, int, void*)` | Matching | 100.00% | 64 |
| `parsechunks(STREAMHEADERtag*)` | Matching | 100.00% | 552 |
| `queuerequest(STREAMHEADERtag*, REQUESTSTRUCTtag*)` | Matching | 100.00% | 120 |
| `readcallback(int, int, void*)` | Matching | 100.00% | 256 |
| `restartstream(STREAMHEADERtag*, int)` | Matching | 100.00% | 704 |
| `startnextrequest(STREAMHEADERtag*, int)` | Matching | 100.00% | 352 |
| `validatehandle(int, STREAMHEADERtag**, TAPSTRUCTtag**)` | Matching | 100.00% | 56 |

### `realcore/file/cmn/syncfile`

12 matching, 0 partial, 0 not started (12 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `FILESYS_addbigsync` | Matching | 100.00% | 112 |
| `FILESYS_closesync` | Matching | 100.00% | 88 |
| `FILESYS_delbigsync` | Matching | 100.00% | 88 |
| `FILESYS_existssync` | Matching | 100.00% | 88 |
| `FILESYS_opensync` | Matching | 100.00% | 112 |
| `FILESYS_readsync` | Matching | 100.00% | 32 |
| `FILESYS_sizesync` | Matching | 100.00% | 88 |
| `FILESYS_writesync` | Matching | 100.00% | 32 |
| `func_002C8EF8` | Matching | 100.00% | 88 |
| `func_002C9070` | Matching | 100.00% | 88 |
| `syncblockio(int, int, void*, int, int, int (*)(int, int, void*, int, int, void*))` | Matching | 100.00% | 168 |
| `synccallback(int, int, void*)` | Matching | 100.00% | 264 |

### `realcore/file/ps2/cdvd`

16 matching, 1 partial, 0 not started (17 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `CDVD_checkread` | Matching | 100.00% | 64 |
| `CDVD_findentry` | Matching | 100.00% | 80 |
| `CDVD_findfile` | Matching | 100.00% | 352 |
| `CDVD_getentry` | Matching | 100.00% | 112 |
| `CDVD_init` | Matching | 100.00% | 848 |
| `CDVD_issueread` | Matching | 100.00% | 192 |
| `CDVD_readcallback` | Matching | 100.00% | 40 |
| `CDVD_readerthread` | Matching | 100.00% | 400 |
| `CDVD_readsector` | Matching | 100.00% | 200 |
| `CDVD_recoverread` | Matching | 100.00% | 544 |
| `CDVD_scandir` | Matching | 100.00% | 544 |
| `func_002C9190` | Matching | 100.00% | 112 |
| `func_002C9420` | Matching | 100.00% | 32 |
| `func_002C9440` | Matching | 100.00% | 32 |
| `func_002C9460` | Matching | 100.00% | 40 |
| `func_002C9488` | Matching | 100.00% | 16 |
| `CDVD_readstep` | Partial | 97.95% | 656 |

### `realcore/file/ps2/filedev`

10 matching, 0 partial, 0 not started (10 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `FILEDEV_close(int)` | Matching | 100.00% | 88 |
| `FILEDEV_getsize(int)` | Matching | 100.00% | 104 |
| `FILEDEV_init(int, int)` | Matching | 100.00% | 104 |
| `FILEDEV_open(const char*, unsigned int, int*)` | Matching | 100.00% | 240 |
| `FILEDEV_readexec()` | Matching | 100.00% | 176 |
| `FILEDEV_readreq(int, void*, int, int)` | Matching | 100.00% | 128 |
| `FILEDEV_resolvename(const char*, char*, int*)` | Matching | 100.00% | 336 |
| `FILEDEV_write(int, void*, int, int)` | Matching | 100.00% | 112 |
| `func_002CC328` | Matching | 100.00% | 32 |
| `func_002CC348` | Matching | 100.00% | 32 |

### `realcore/file/ps2/filesys`

37 matching, 0 partial, 0 not started (37 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `FILESYS_addbig` | Matching | 100.00% | 312 |
| `FILESYS_atomic` | Matching | 100.00% | 96 |
| `FILESYS_bypassqueuefileinfo` | Matching | 100.00% | 408 |
| `FILESYS_callbackop` | Matching | 100.00% | 80 |
| `FILESYS_cancelop` | Matching | 100.00% | 104 |
| `FILESYS_close` | Matching | 100.00% | 168 |
| `FILESYS_completeop` | Matching | 100.00% | 256 |
| `FILESYS_delbig` | Matching | 100.00% | 440 |
| `FILESYS_exists` | Matching | 100.00% | 176 |
| `FILESYS_getcurrentpath` | Matching | 100.00% | 40 |
| `FILESYS_init` | Matching | 100.00% | 152 |
| `FILESYS_initadr` | Matching | 100.00% | 280 |
| `FILESYS_null` | Matching | 100.00% | 112 |
| `FILESYS_open` | Matching | 100.00% | 184 |
| `FILESYS_operror` | Matching | 100.00% | 48 |
| `FILESYS_opstatus` | Matching | 100.00% | 72 |
| `FILESYS_opuserdata` | Matching | 100.00% | 48 |
| `FILESYS_overhead` | Matching | 100.00% | 72 |
| `FILESYS_priorityop` | Matching | 100.00% | 352 |
| `FILESYS_read` | Matching | 100.00% | 216 |
| `FILESYS_setcurrentpath` | Matching | 100.00% | 232 |
| `FILESYS_setminpriority` | Matching | 100.00% | 40 |
| `FILESYS_size` | Matching | 100.00% | 152 |
| `FILESYS_waitop` | Matching | 100.00% | 208 |
| `FILESYS_write` | Matching | 100.00% | 192 |
| `freehandle(HANDLE_def*)` | Matching | 100.00% | 80 |
| `freeop(FILEOPERATION_def*)` | Matching | 100.00% | 80 |
| `func_002CB828()` | Matching | 100.00% | 8 |
| `func_002CBC78` | Matching | 100.00% | 16 |
| `iFILESYS_CommandCompleteCallback` | Matching | 100.00% | 168 |
| `iFILESYS_ExecCommand` | Matching | 100.00% | 1112 |
| `iFILE_addbigopencallback` | Matching | 100.00% | 176 |
| `iFILE_addbigreadcallback` | Matching | 100.00% | 280 |
| `iFILE_delbigclosecallback` | Matching | 100.00% | 48 |
| `iFILE_perror(FILEOPERATION_def*)` | Matching | 100.00% | 8 |
| `reservehandle()` | Matching | 100.00% | 192 |
| `reserveop()` | Matching | 100.00% | 328 |

### `realcore/std/cmn/locale`

5 matching, 0 partial, 0 not started (5 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `LOCALE_getstate` | Matching | 100.00% | 352 |
| `LOCALE_setstate` | Matching | 100.00% | 56 |
| `func_002C5070` | Matching | 100.00% | 64 |
| `func_002C5160(cUnknownTextTable*, int)` | Matching | 100.00% | 408 |
| `getstringidbyindex` | Matching | 100.00% | 176 |

### `realcore/std/cmn/ustrcore`

10 matching, 0 partial, 0 not started (10 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `USTR_compare` | Matching | 100.00% | 32 |
| `USTR_copy` | Matching | 100.00% | 32 |
| `USTR_copycstr` | Matching | 100.00% | 72 |
| `USTR_find` | Matching | 100.00% | 152 |
| `USTR_findchar` | Matching | 100.00% | 80 |
| `USTR_format1` | Matching | 100.00% | 32 |
| `USTR_format2` | Matching | 100.00% | 232 |
| `USTR_length` | Matching | 100.00% | 56 |
| `USTR_ncompare` | Matching | 100.00% | 96 |
| `USTR_ncopy` | Matching | 100.00% | 88 |

### `realcore/std/cmn/ustrspf`

5 matching, 1 partial, 0 not started (6 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `USTR_sprintf` | Matching | 100.00% | 72 |
| `USTR_vsprintf` | Matching | 100.00% | 1448 |
| `format_double` | Matching | 100.00% | 216 |
| `format_int` | Matching | 100.00% | 48 |
| `format_uint` | Matching | 100.00% | 96 |
| `output_number(unsigned short**, double, int, int, int, int, const unsigned short*)` | Partial | 97.73% | 776 |

### `realcore/system/cmn/abortmsg`

3 matching, 0 partial, 0 not started (3 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `func_002CE2C8` | Matching | 100.00% | 224 |
| `func_002CE3A8` | Matching | 100.00% | 16 |
| `func_002CE3B8` | Matching | 100.00% | 8 |

### `realcore/system/cmn/memcopy` (descriptive)

1 matching, 0 partial, 1 not started (2 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `MEM_copy` | Matching (hand-written asm) | 100.00% | 276 |

### `realcore/system/cmn/memfill`

4 matching, 0 partial, 0 not started (4 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `MEM_clear` | Matching | 100.00% | 32 |
| `MEM_fill` | Matching | 100.00% | 304 |
| `func_002CC958` | Matching | 100.00% | 40 |
| `func_002CC980` | Matching | 100.00% | 32 |

### `realcore/system/cmn/memmove`

3 matching, 0 partial, 0 not started (3 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `MEM_bcopy` | Matching | 100.00% | 40 |
| `MEM_move` | Matching | 100.00% | 112 |
| `func_002CE2C0` | Matching | 100.00% | 8 |

### `realcore/system/cmn/mutex2`

5 matching, 0 partial, 0 not started (5 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `MUTEX_create` | Matching | 100.00% | 72 |
| `MUTEX_destroy` | Matching | 100.00% | 32 |
| `MUTEX_lock` | Matching | 100.00% | 96 |
| `MUTEX_unlock` | Matching | 100.00% | 80 |
| `func_002CEBB0` | Matching | 100.00% | 8 |

### `realcore/system/cmn/printstr`

12 matching, 0 partial, 0 not started (12 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `PRINT_getchannelstate(PRINTCHANNEL)` | Matching | 100.00% | 72 |
| `PRINT_getdevicestate(PRINTDEVICE)` | Matching | 100.00% | 80 |
| `PRINT_init` | Matching | 100.00% | 272 |
| `PRINT_movechannel(PRINTCHANNEL, int)` | Matching | 100.00% | 208 |
| `PRINT_movedevice(PRINTDEVICE, int)` | Matching | 100.00% | 48 |
| `PRINT_restore()` | Matching | 100.00% | 24 |
| `PRINT_setchannelname(PRINTCHANNEL, const char*)` | Matching | 100.00% | 80 |
| `PRINT_setchannelstate` | Matching | 100.00% | 72 |
| `PRINT_setdevicename(PRINTDEVICE, const char*, void (*)(PRINTCHANNEL, const char*))` | Matching | 100.00% | 104 |
| `PRINT_setdevicestate` | Matching | 100.00% | 104 |
| `PRINT_string` | Matching | 100.00% | 248 |
| `PRINT_todevice(PRINTDEVICE, PRINTCHANNEL, const char*)` | Matching | 100.00% | 112 |

### `realcore/system/cmn/realexit`

4 matching, 0 partial, 0 not started (4 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `REAL_addexit` | Matching | 100.00% | 120 |
| `REAL_exit` | Matching | 100.00% | 32 |
| `REAL_removeexit` | Matching | 100.00% | 80 |
| `REAL_restore` | Matching | 100.00% | 96 |

### `realcore/system/cmn/ssort`

3 matching, 0 partial, 0 not started (3 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `PRINT_debuggerfunc(PRINTCHANNEL, const char*)` | Matching | 100.00% | 32 |
| `SORT_shell` | Matching | 100.00% | 256 |
| `func_002CFC00` | Matching | 100.00% | 400 |

### `realcore/system/cmn/systask`

5 matching, 0 partial, 0 not started (5 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `SYNCTASK_add` | Matching | 100.00% | 176 |
| `SYNCTASK_del` | Matching | 100.00% | 104 |
| `SYNCTASK_init` | Matching | 100.00% | 48 |
| `SYNCTASK_run` | Matching | 100.00% | 288 |
| `SYNCTASK_runticks` | Matching | 100.00% | 104 |

### `realcore/system/cmn/timer`

7 matching, 0 partial, 0 not started (7 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `TIMER_elapsedticks` | Matching | 100.00% | 48 |
| `TIMER_gettick` | Matching | 100.00% | 16 |
| `TIMER_reset` | Matching | 100.00% | 24 |
| `TIMER_settimeout` | Matching | 100.00% | 48 |
| `TIMER_testtimeout` | Matching | 100.00% | 48 |
| `TIMER_waitticks` | Matching | 100.00% | 80 |
| `TIMER_waittimeout` | Matching | 100.00% | 56 |

### `realcore/system/ps2/inittmr`

7 matching, 1 partial, 0 not started (8 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `TIMER_restore` | Matching | 100.00% | 72 |
| `func_002CF550` | Matching | 100.00% | 72 |
| `func_002CF598` | Matching | 100.00% | 112 |
| `func_002CF608` | Matching | 100.00% | 64 |
| `func_002CF7E0` | Matching (hand-written asm) | 100.00% | 264 |
| `func_002CF8E8` | Matching (hand-written asm) | 100.00% | 264 |
| `tmrint` | Matching | 100.00% | 208 |
| `REAL__inittimer` | Partial | 95.95% | 336 |

### `realcore/system/ps2/threads`

22 matching, 0 partial, 0 not started (22 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `THREAD_create` | Matching | 100.00% | 56 |
| `THREAD_createparam` | Matching | 100.00% | 216 |
| `THREAD_destroy` | Matching | 100.00% | 96 |
| `THREAD_exit` | Matching | 100.00% | 104 |
| `THREAD_getpriority` | Matching | 100.00% | 80 |
| `THREAD_init` | Matching | 100.00% | 56 |
| `THREAD_iscurrent` | Matching | 100.00% | 80 |
| `THREAD_setpriority` | Matching | 100.00% | 88 |
| `THREAD_testexit` | Matching | 100.00% | 32 |
| `THREAD_waitexit` | Matching | 100.00% | 64 |
| `THREAD_yield` | Matching | 100.00% | 88 |
| `THREAD_yieldticks` | Matching | 100.00% | 176 |
| `func_002CEE88` | Matching | 100.00% | 56 |
| `func_002CF068` | Matching | 100.00% | 144 |
| `func_002CF3C0` | Matching | 100.00% | 40 |
| `func_002CF3E8` | Matching | 100.00% | 32 |
| `func_002CF408` | Matching | 100.00% | 32 |
| `func_002CF428` | Matching | 100.00% | 32 |
| `func_002CF448` | Matching | 100.00% | 32 |
| `func_002CF468` | Matching | 100.00% | 72 |
| `func_002CF4B0` | Matching | 100.00% | 32 |
| `func_002CF4D0` | Matching | 100.00% | 128 |

### `render/bxps2ds`

7 matching, 0 partial, 0 not started (7 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cGSPacket::closeList(unsigned long *&, int)` | Matching | 100.00% | 520 |
| `cGSPacket::setAlpha(int, unsigned char, int)` | Matching | 100.00% | 272 |
| `cGSPacket::setClamp(int, int)` | Matching | 100.00% | 104 |
| `cGSPacket::setScissor(int, int, int, int)` | Matching | 100.00% | 120 |
| `cGSPacket::setTest(int, int, int, int)` | Matching | 100.00% | 200 |
| `cGSPacket::setZBuffer(unsigned int, unsigned int, int, int)` | Matching | 100.00% | 120 |
| `cGSPacket::texFlush` | Matching | 100.00% | 48 |

### `render/bxps2tex`

46 matching, 2 partial, 0 not started (48 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cPS2TexMan::AddClearPacket(int, tARGB const &, unsigned long *&)` | Matching | 100.00% | 392 |
| `cPS2TexMan::AddFrameTargetPacket(int, unsigned long *&)` | Matching | 100.00% | 280 |
| `cPS2TexMan::AddLockedFrameTexture(int, int, int)` | Matching | 100.00% | 760 |
| `cPS2TexMan::AddTexture(char const *, unsigned int, unsigned int, unsigned int, int, char const *, char const *, int, eGMTexLockType)` | Matching | 100.00% | 2248 |
| `cPS2TexMan::Init` | Matching | 100.00% | 208 |
| `cPS2TexMan::Purge` | Matching | 100.00% | 128 |
| `cPS2TexMan::SetNewTextureData(char const *, char const *, int)` | Matching | 100.00% | 504 |
| `tPS2DrawState type_info function` | Matching | 100.00% | 64 |
| `cPS2TexMan::func_001C0DA8` | Matching | 100.00% | 208 |
| `cPS2TexMan::func_001C1F50(int, int, int, int)` | Matching | 100.00% | 5112 |
| `cPS2TexMan::func_001C3348` | Matching | 100.00% | 312 |
| `cPS2TexMan::func_001C3480(int)` | Matching | 100.00% | 224 |
| `cPS2TexMan::func_001C3560` | Matching | 100.00% | 240 |
| `cPS2TexMan::func_001C3650(int, int)` | Matching | 100.00% | 272 |
| `cPS2TexMan::func_001C3760(int)` | Matching | 100.00% | 184 |
| `cPS2TexMan::func_001C3818(int, int, unsigned long *&)` | Matching | 100.00% | 912 |
| `cPS2TexMan::func_001C3BA8(int, int)` | Matching | 100.00% | 480 |
| `cPS2TexMan::func_001C3D88(int, unsigned long *&, int)` | Matching | 100.00% | 480 |
| `cPS2TexMan::func_001C3F68(int, unsigned long *&, int)` | Matching | 100.00% | 288 |
| `cPS2DrawStateMan::func_001C4088` | Matching | 100.00% | 208 |
| `cPS2DrawStateMan::func_001C4158` | Matching | 100.00% | 72 |
| `cPS2DrawStateMan::func_001C41A0` | Matching | 100.00% | 128 |
| `cPS2DrawStateMan::func_001C4220(tPS2DrawState *)` | Matching | 100.00% | 80 |
| `cPS2DrawStateMan::func_001C4270` | Matching | 100.00% | 48 |
| `cPS2DrawStateMan::func_001C42A0` | Matching | 100.00% | 160 |
| `cPS2DrawStateMan::func_001C4340` | Matching | 100.00% | 296 |
| `cPS2DrawStateMan::func_001C4638(int, int)` | Matching | 100.00% | 24 |
| `cPS2DrawStateMan::func_001C4650(t4Matrix const *)` | Matching | 100.00% | 1512 |
| `cPS2DrawStateMan::func_001C4C38(tWindowRect *)` | Matching | 100.00% | 248 |
| `cPS2DrawStateMan::func_001C4D30(int, int)` | Matching | 100.00% | 56 |
| `cPS2DrawStateMan::func_001C4D68(tPS2DrawState *)` | Matching | 100.00% | 384 |
| `cPS2DrawStateMan::func_001C4EE8(tPS2DrawState *)` | Matching | 100.00% | 64 |
| `cPS2DrawStateMan::func_001C4F28(unsigned long *, unsigned long *, int)` | Matching | 100.00% | 184 |
| `cPS2DrawStateMan::func_001C4FE0(unsigned long *&)` | Matching | 100.00% | 528 |
| `cPS2DrawStateMan::func_001C51F0(unsigned long *&)` | Matching | 100.00% | 376 |
| `cPS2DrawStateMan::func_001C5368(tDrawStateNode *, int, int, unsigned long *&)` | Matching | 100.00% | 832 |
| `cPS2DrawStateMan::func_001C56A8(int, unsigned long *&)` | Matching | 100.00% | 272 |
| `cPS2DrawStateMan::func_001C57B8(int, int, unsigned long *&)` | Matching | 100.00% | 608 |
| `cPS2DrawStateMan::func_001C5A18(int, int, unsigned long *&)` | Matching | 100.00% | 168 |
| `cPS2DrawStateMan::func_001C5AC0(int, int, unsigned long *&)` | Matching | 100.00% | 184 |
| `cPS2DrawStateMan::func_001C5B78(int, int, int, float, unsigned long *&)` | Matching | 100.00% | 272 |
| `func_001C6F98(tPS2DrawState const *, tPS2DrawState const *)` | Matching | 100.00% | 208 |
| `func_001C7068(tTexStateNode*, int, int)` | Matching | 100.00% | 32 |
| `cPS2DrawStateMan::func_001C7088` | Matching | 100.00% | 296 |
| `tPS2DrawState::func_001C71B0` | Matching | 100.00% | 96 |
| `func_001C7250(void*)` | Matching | 100.00% | 64 |
| `cPS2DrawStateMan::func_001C4468(int)` | Partial | 97.29% | 464 |
| `cPS2DrawStateMan::func_001C5C88(int, int, int, unsigned long *&)` | Partial | 91.24% | 4880 |

### `render/dmautil`

11 matching, 1 partial, 0 not started (12 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `RebaseChainRefs(unsigned long*)` | Matching | 100.00% | 168 |
| `dmaFromScratchpad(void *, void *, int, int)` | Matching | 100.00% | 160 |
| `dmaRecvVif1Normal(unsigned int, int, int)` | Matching | 100.00% | 192 |
| `dmaSendVif1Normal(unsigned int, int, int)` | Matching | 100.00% | 192 |
| `dmaToScratchpad(void *, void *, int, int)` | Matching | 100.00% | 160 |
| `func_002408C8(void*, int)` | Matching | 100.00% | 208 |
| `func_00240A98(int, int, int, int)` | Matching | 100.00% | 480 |
| `sendGifDma(void*, int, int)` | Matching | 100.00% | 208 |
| `sendVif0Dma(unsigned int, int, int)` | Matching | 100.00% | 192 |
| `sendVif1Chain(void*, int)` | Matching | 100.00% | 208 |
| `setDmaEnable(int)` | Matching | 100.00% | 88 |
| `func_00240C78(int, int, int, int)` | Partial | 99.12% | 520 |

### `render/fogman` (descriptive)

22 matching, 2 partial, 0 not started (24 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cFogObjMan::~cFogObjMan(void)` | Matching | 100.00% | 72 |
| `cFogVolume::~cFogVolume(void)` | Matching | 100.00% | 40 |
| `cPS2FogVolume::~cPS2FogVolume(void)` | Matching | 100.00% | 80 |
| `global constructors keyed to D_0033D810` | Matching | 100.00% | 48 |
| `cFogObjMan::cFogObjMan(int)` | Matching | 100.00% | 64 |
| `cFogVolume::cFogVolume(void)` | Matching | 100.00% | 24 |
| `cPS2FogVolume::cPS2FogVolume(void)` | Matching | 100.00% | 56 |
| `cFogObjMan type_info function` | Matching | 100.00% | 80 |
| `cFogVolume type_info function` | Matching | 100.00% | 64 |
| `cPS2FogVolume type_info function` | Matching | 100.00% | 80 |
| `cFogObjMan::func_0017DF00` | Matching | 100.00% | 1392 |
| `cFogObjMan::func_001C9CD0` | Matching | 100.00% | 128 |
| `func_001CAD28(void const *, void const *)` | Matching | 100.00% | 16 |
| `func_001CAE48` | Matching (inline copy) | 100.00% | 48 |
| `func_001CAE78` | Matching (inline copy) | 100.00% | 64 |
| `func_001CAEB8` | Matching (inline copy) | 100.00% | 64 |
| `cFogVolume::unknownSlot1(tPS2ParticleModel *)` | Matching | 100.00% | 8 |
| `cPS2FogVolume::unknownSlot1(tPS2ParticleModel *)` | Matching | 100.00% | 496 |
| `cFogVolume::unknownSlot2` | Matching | 100.00% | 8 |
| `cPS2FogVolume::unknownSlot2` | Matching | 100.00% | 8 |
| `cFogVolume::unknownSlot3(t4Matrix const &, int, float)` | Matching | 100.00% | 8 |
| `cFogObjMan::update` | Matching | 100.00% | 8 |
| `cPS2FogVolume::unknownSlot3(t4Matrix const &, int, float)` | Partial | 99.55% | 1928 |
| `cFogObjMan::func_001C9BA8` | Partial | 94.59% | 296 |

### `render/font`

33 matching, 0 partial, 0 not started (33 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cUnknown19DEC0::~cUnknown19DEC0(void)` | Matching | 100.00% | 32 |
| `cUnknown19E388::~cUnknown19E388(void)` | Matching | 100.00% | 8 |
| `global constructors keyed to cFont::linkFont(char const *, int, int)` | Matching | 100.00% | 128 |
| `cUnknown19DEC0::cUnknown19DEC0(void)` | Matching | 100.00% | 16 |
| `cUnknown19E388::cUnknown19E388(void)` | Matching | 100.00% | 40 |
| `cFont::centertext(float, float, unsigned short const *, float)` | Matching | 100.00% | 144 |
| `cFont::centertext(float, float, char const *, float)` | Matching | 100.00% | 104 |
| `cFont::charAdvance(unsigned short) const` | Matching | 100.00% | 40 |
| `cFont::charAdvance(char) const` | Matching | 100.00% | 40 |
| `cFont::downloadTexture(SHAPE const *)` | Matching | 100.00% | 712 |
| `cFont::findChar(int) const` | Matching | 100.00% | 152 |
| `cFont::func_0019D3F0(float, float, float, char const *, ...)` | Matching | 100.00% | 376 |
| `cFont::func_0019D568(float, float, float, unsigned short const *, ...)` | Matching | 100.00% | 376 |
| `cFont::func_0019D6E0(float, float, float, char const *)` | Matching | 100.00% | 144 |
| `cFont::func_0019D770(float, float, float, unsigned short const *)` | Matching | 100.00% | 144 |
| `cFont::func_0019D800(float, float, float, char const *)` | Matching | 100.00% | 104 |
| `cFont::func_0019D868(float, float, float, unsigned short const *)` | Matching | 100.00% | 120 |
| `cUnknown19DEC0::func_0019DEF0(int, char const *, float, float, float, int, int)` | Matching | 100.00% | 160 |
| `cUnknown19DEC0::func_0019DF90(int, float, float, float, unsigned short const *, int, int, int)` | Matching | 100.00% | 1008 |
| `cUnknown19DEC0::func_0019E380(cFont *)` | Matching | 100.00% | 8 |
| `cUnknown19E388::func_0019E3B8(int, char const *, float, float, float, int, int, int)` | Matching | 100.00% | 168 |
| `cUnknown19E388::func_0019E460(int, float, float, float, unsigned short const *, int, int, int)` | Matching | 100.00% | 576 |
| `func_0019E720(void*)` | Matching | 100.00% | 64 |
| `func_0019E760(void*)` | Matching | 100.00% | 64 |
| `cFont::linkFont(char const *, int, int)` | Matching | 100.00% | 768 |
| `cFont::righttext(float, float, unsigned short const *, float)` | Matching | 100.00% | 128 |
| `cFont::righttext(float, float, char const *, float)` | Matching | 100.00% | 104 |
| `cFont::textExtent(unsigned short const *, tRect *, float) const` | Matching | 100.00% | 584 |
| `cFont::textExtent(char const *, tRect *, float) const` | Matching | 100.00% | 584 |
| `cFont::text(float, float, unsigned short const *, float)` | Matching | 100.00% | 336 |
| `cFont::text(float, float, char const *, float)` | Matching | 100.00% | 336 |
| `cFont::textf(float, float, float, unsigned short const *, ...)` | Matching | 100.00% | 128 |
| `cFont::textf(float, float, float, char const *, ...)` | Matching | 100.00% | 128 |

### `render/lightman`

17 matching, 1 partial, 3 not started (21 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cLightMan::ClearChannel(int)` | Matching | 100.00% | 8 |
| `cLightMan::CreateAmbient(int, tARGB const &, float)` | Matching | 100.00% | 8 |
| `cLightMan::LoadLight(int, int)` | Matching | 100.00% | 8 |
| `cLightMan::SetChannel(int, int)` | Matching | 100.00% | 8 |
| `cLightMan::~cLightMan(void)` | Matching | 100.00% | 48 |
| `cLightMan::cLightMan(void)` | Matching | 100.00% | 32 |
| `t3Vector::operator/(float) const` | Matching | 100.00% | 56 |
| `t3Vector::operator*(t3Vector const &) const` | Matching | 100.00% | 48 |
| `cLightMan type_info function` | Matching | 100.00% | 64 |
| `cLensFXObjNode::_drawFrameCallBack(void *)` | Matching | 100.00% | 8 |
| `cLensFXObjNode::func_001CDC80` | Matching | 100.00% | 832 |
| `cLensFXObjNode::func_001CDFC0(float)` | Matching | 100.00% | 64 |
| `cLensFXObjNode::func_001CE000` | Matching | 100.00% | 8 |
| `func_001CE140(tLightMats *, t4Vector const *, t4Vector const *, t4Vector const *, t4Vector const *, t4Vector const *, t4Vector const *, t4Vector const *)` | Matching | 100.00% | 312 |
| `func_001CE278(tLightMats*)` | Matching | 100.00% | 152 |
| `func_001CE310(tLightMats*, const t4Matrix*)` | Matching | 100.00% | 208 |
| `cLightMan::getTheLightMan` | Matching | 100.00% | 16 |
| `cLensFXObjNode::func_001CD040` | Partial | 99.78% | 3128 |

### `render/particleman` (descriptive)

15 matching, 0 partial, 0 not started (15 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cParticleMan::~cParticleMan(void)` | Matching | 100.00% | 136 |
| `global constructors keyed to cParticleMan::cParticleMan(int)` | Matching | 100.00% | 128 |
| `cParticleMan::cParticleMan(int)` | Matching | 100.00% | 288 |
| `cParticleMan type_info function` | Matching | 100.00% | 80 |
| `cParticleMan::func_0017DF00` | Matching | 100.00% | 360 |
| `cParticleMan::func_001D8FD8` | Matching | 100.00% | 64 |
| `cParticleMan::func_001D9018(tDynamicParticle *)` | Matching | 100.00% | 72 |
| `cParticleMan::func_001D9060(tParticleSettings const *)` | Matching | 100.00% | 168 |
| `cParticleMan::func_001D9108(int)` | Matching | 100.00% | 48 |
| `cParticleMan::func_001D9138(int)` | Matching | 100.00% | 208 |
| `cParticleMan::func_001D9208(int, t4Vector const &, t4Vector const &)` | Matching | 100.00% | 1272 |
| `cParticleMan::func_001D9700(int)` | Matching | 100.00% | 504 |
| `func_001D9B38` | Matching (inline copy) | 100.00% | 48 |
| `func_001D9B68` | Matching (inline copy) | 100.00% | 64 |
| `cParticleMan::update` | Matching | 100.00% | 8 |

### `render/ps2bezierman`

34 matching, 1 partial, 0 not started (35 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cPS2BezierMan::AddPatch(tPatchRecord *, unsigned char const *, tPatchCacheRef const *, bool)` | Matching | 100.00% | 360 |
| `cPS2BezierMan::ClearPatches` | Matching | 100.00% | 48 |
| `cPS2BezierMan::DrawPatches(cPS2GraphicsMan *)` | Matching | 100.00% | 1648 |
| `cPS2BezierMan::EnableLightMaps(bool)` | Matching | 100.00% | 8 |
| `cPS2BezierMan::EnableShadows(bool)` | Matching | 100.00% | 8 |
| `cPS2BezierMan::EnableWireMode(bool)` | Matching | 100.00% | 8 |
| `cPS2BezierMan::GetFarLOD` | Matching | 100.00% | 8 |
| `cPS2BezierMan::GetNearLOD` | Matching | 100.00% | 8 |
| `cPS2BezierMan::Init` | Matching | 100.00% | 112 |
| `cPS2BezierMan::IsLightMapsEnabled` | Matching | 100.00% | 8 |
| `cPS2BezierMan::IsShadowsEnabled` | Matching | 100.00% | 8 |
| `cPS2BezierMan::IsWireModeEnabled` | Matching | 100.00% | 8 |
| `cPS2BezierMan::Purge` | Matching | 100.00% | 40 |
| `cPS2BezierMan::SetFarLOD(float)` | Matching | 100.00% | 8 |
| `cPS2BezierMan::SetLmapStart(int)` | Matching | 100.00% | 8 |
| `cPS2BezierMan::SetNearLOD(float)` | Matching | 100.00% | 8 |
| `cBezierMan::~cBezierMan(void)` | Matching | 100.00% | 40 |
| `cPS2BezierMan::~cPS2BezierMan(void)` | Matching | 100.00% | 72 |
| `global constructors keyed to cPS2BezierMan::cPS2BezierMan(void)` | Matching | 100.00% | 512 |
| `cPS2BezierMan::cPS2BezierMan(void)` | Matching | 100.00% | 96 |
| `cBezierMan type_info function` | Matching | 100.00% | 64 |
| `cPS2BezierMan type_info function` | Matching | 100.00% | 80 |
| `cPS2BezierMan::func_001D9EB8(t4Vector const *, t4Matrix const *, t4Matrix const *, float, int)` | Matching | 100.00% | 160 |
| `cPS2BezierMan::func_001DB150` | Matching | 100.00% | 120 |
| `cPS2BezierMan::func_001DB1C8` | Matching | 100.00% | 32 |
| `cPS2BezierMan::func_001DB1E8` | Matching | 100.00% | 784 |
| `cPS2BezierMan::func_001DB4F8` | Matching | 100.00% | 56 |
| `cPS2BezierMan::func_001DB530(float *&)` | Matching | 100.00% | 272 |
| `cPS2BezierMan::func_001DB898` | Matching | 100.00% | 8 |
| `cPS2BezierMan::func_001DB8A0` | Matching | 100.00% | 8 |
| `cPS2BezierMan::func_001DB8A8` | Matching | 100.00% | 8 |
| `cPS2BezierMan::func_001DB8B0` | Matching | 100.00% | 8 |
| `func_001DB970(void*)` | Matching (inline copy) | 100.00% | 64 |
| `func_001DB9B0(void*)` | Matching (inline copy) | 100.00% | 64 |
| `cPS2BezierMan::func_001DA5C8(cPS2GraphicsMan *)` | Partial | 99.86% | 2952 |

### `render/ps2graphicsman`

197 matching, 4 partial, 4 not started (205 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cPS2GraphicsMan::AddDMAToWorld(unsigned long *, unsigned long *, bool)` | Matching | 100.00% | 144 |
| `cPS2GraphicsMan::AddLockedFrameTexture(int, int, int)` | Matching | 100.00% | 32 |
| `cPS2GraphicsMan::AddTexture(SHAPE const *, char const *, eGMTexLockType)` | Matching | 100.00% | 208 |
| `cPS2GraphicsMan::AddTexture(char const *, char const *, unsigned int, unsigned int, unsigned int, int, int, char const *, eGMTexLockType)` | Matching | 100.00% | 72 |
| `cLineBuilder::AddVertex(tBxVertex const &, t4Vector const &)` | Matching | 100.00% | 224 |
| `cPS2GraphicsMan::AppendView(t4Matrix const &)` | Matching | 100.00% | 128 |
| `cPS2GraphicsMan::ApplyDisplayMode(unsigned int, unsigned int, unsigned int, unsigned int, short, short, short)` | Matching | 100.00% | 768 |
| `cLineBuilder::BeginStrip(tBxVertex const &, t4Vector const &)` | Matching | 100.00% | 440 |
| `cPS2GraphicsMan::CalcSortZ(t4Vector const &)` | Matching | 100.00% | 120 |
| `cPS2LightMan::ClearChannel(int)` | Matching | 100.00% | 8 |
| `cPS2GraphicsMan::ClipBoundBox(t4Vector const &, t4Vector const &, t4Matrix const &)` | Matching | 100.00% | 88 |
| `cPS2GraphicsMan::ClipLineSegment(tBxVertex *, t4Vector *, int *)` | Matching | 100.00% | 5120 |
| `cPS2GraphicsMan::ComputeNetMatrix` | Matching | 100.00% | 648 |
| `cPS2LightMan::CreateDirectional(int, tARGB const &, t3Vector const &, float)` | Matching | 100.00% | 8 |
| `cPS2GraphicsMan::CreateGridMesh(int, int, int)` | Matching | 100.00% | 360 |
| `cPS2LightMan::CreateLights(tLightRecord *, int, int)` | Matching | 100.00% | 8 |
| `cPS2LightMan::CreatePoint(int, tARGB const &, t3Vector const &, float, int)` | Matching | 100.00% | 8 |
| `cPS2LightMan::CreateSpot(int, tARGB const &, t3Vector const &, t3Vector const &, float, float, int, float)` | Matching | 100.00% | 8 |
| `DMAInterruptHandler(int, void *, void *)` | Matching | 100.00% | 56 |
| `cPS2GraphicsMan::DeleteGridMesh(cGridMesh *)` | Matching | 100.00% | 40 |
| `cPS2GraphicsMan::DisableFilter` | Matching | 100.00% | 8 |
| `cPS2GraphicsMan::DrawFrame` | Matching | 100.00% | 216 |
| `cPS2GraphicsMan::DrawMenuStrip(int, tBxVertex const *, int)` | Matching | 100.00% | 704 |
| `cPS2GraphicsMan::DrawSphere(t4Vector const &, float, tARGB const &, int)` | Matching | 100.00% | 1296 |
| `cPS2GraphicsMan::DrawSprite(t4Vector const &, t2Vector const &, t2Vector const &, t2Vector const &, tARGB const &)` | Matching | 100.00% | 1072 |
| `cPS2GraphicsMan::DrawString3D(cFont &, float, float, unsigned short const *, float, float, float, float, tARGB const &, float)` | Matching | 100.00% | 1768 |
| `cPS2GraphicsMan::DrawString3D(cFont &, float, float, char const *, float, float, float, float, tARGB const &, float)` | Matching | 100.00% | 1768 |
| `cPS2GraphicsMan::EnableFilter` | Matching | 100.00% | 16 |
| `cPS2GraphicsMan::EnumerateDisplayModes` | Matching | 100.00% | 280 |
| `GSInterruptHandler(int, void *, void *)` | Matching | 100.00% | 56 |
| `cPS2GraphicsMan::GS_ID` | Matching | 100.00% | 40 |
| `cPS2GraphicsMan::GS_Revision` | Matching | 100.00% | 40 |
| `cPS2GraphicsMan::GenerateBlendedMatrices(t4Matrix const *, int *, tMdfBlendedMatrix const *, int, t4Matrix *)` | Matching | 100.00% | 568 |
| `cPS2GraphicsMan::GetBufferBlocks(int, int, int, int)` | Matching | 100.00% | 176 |
| `cPS2GraphicsMan::GetCurrentField` | Matching | 100.00% | 40 |
| `cPS2GraphicsMan::GetDisplayModeName(int)` | Matching | 100.00% | 24 |
| `cPS2GraphicsMan::GetDisplayMode` | Matching | 100.00% | 8 |
| `cPS2GraphicsMan::GetDisplayMode(int, int, int, int)` | Matching | 100.00% | 184 |
| `cPS2LightMan::GetDynamicLight` | Matching | 100.00% | 8 |
| `cPS2GraphicsMan::GetFilterBrightness` | Matching | 100.00% | 8 |
| `cPS2LightMan::GetLightObj(int)` | Matching | 100.00% | 8 |
| `cPS2GraphicsMan::GetNumDisplayModes` | Matching | 100.00% | 8 |
| `cPS2GraphicsMan::GetOutCode(t4Vector const &)` | Matching | 100.00% | 928 |
| `cPS2GridMesh::GetPacketSize(int, int)` | Matching | 100.00% | 592 |
| `cPS2GraphicsMan::GetRGBScale` | Matching | 100.00% | 256 |
| `cPS2GraphicsMan::GetScreenBrightness` | Matching | 100.00% | 88 |
| `cPS2GraphicsMan::GetScreenCoord(t4Vector const &)` | Matching | 100.00% | 992 |
| `cPS2GraphicsMan::GetScreenHeight` | Matching | 100.00% | 32 |
| `cPS2GraphicsMan::GetScreenWidth` | Matching | 100.00% | 32 |
| `cPS2GraphicsMan::GetTVDisplayFormat` | Matching | 100.00% | 8 |
| `cPS2GraphicsMan::GetTextureHeight(int)` | Matching | 100.00% | 32 |
| `cPS2GraphicsMan::GetTextureMan` | Matching | 100.00% | 8 |
| `cPS2GraphicsMan::GetTextureWidth(int)` | Matching | 100.00% | 32 |
| `cPS2GraphicsMan::GetView` | Matching | 100.00% | 8 |
| `cPS2GraphicsMan::GetViewportFOV` | Matching | 100.00% | 24 |
| `cPS2GraphicsMan::GetViewportPerspective(float &, float &, float &)` | Matching | 100.00% | 48 |
| `cPS2GraphicsMan::GetViewportWindow` | Matching | 100.00% | 80 |
| `cPS2GraphicsMan::IdentityView` | Matching | 100.00% | 56 |
| `cPS2LightMan::Init(int)` | Matching | 100.00% | 8 |
| `cPS2GraphicsMan::Init` | Matching | 100.00% | 1680 |
| `cPS2GraphicsMan::IsFrameReady` | Matching | 100.00% | 80 |
| `cPS2GridMesh::IsOk` | Matching | 100.00% | 8 |
| `cGraphicsMan::IsRenderIdle` | Matching | 100.00% | 8 |
| `cPS2GraphicsMan::IsRenderIdle` | Matching | 100.00% | 32 |
| `cGraphicsMan::IsRenderReady` | Matching | 100.00% | 8 |
| `cPS2GraphicsMan::IsRenderReady` | Matching | 100.00% | 32 |
| `cPS2GraphicsMan::IsZFormatCompatible(int, int)` | Matching | 100.00% | 96 |
| `cPS2LightMan::LoadLight(int, int)` | Matching | 100.00% | 8 |
| `cPS2GraphicsMan::LockFrameToTexture(int)` | Matching | 100.00% | 88 |
| `cPS2GraphicsMan::OnDMAInterrupt` | Matching | 100.00% | 64 |
| `cPS2GraphicsMan::OnGSInterrupt` | Matching | 100.00% | 72 |
| `cPS2GridMesh::PackColour(short *, int, t3Vector const &)` | Matching | 100.00% | 104 |
| `cPS2GridMesh::PackUv(short *, int, t2Vector const &)` | Matching | 100.00% | 64 |
| `cPS2GridMesh::PackVertex(short *, int, t3Vector const &)` | Matching | 100.00% | 104 |
| `cPS2GraphicsMan::PageFlip(bool)` | Matching | 100.00% | 8 |
| `cPS2GraphicsMan::PopView` | Matching | 100.00% | 32 |
| `cPS2GraphicsMan::PopViewport` | Matching | 100.00% | 192 |
| `cPS2GraphicsMan::ProjectToClip(t4Vector const &)` | Matching | 100.00% | 72 |
| `cPS2GraphicsMan::ProjectToScreen(t4Vector const &)` | Matching | 100.00% | 96 |
| `cPS2LightMan::Purge` | Matching | 100.00% | 8 |
| `cPS2GraphicsMan::Purge` | Matching | 100.00% | 168 |
| `cPS2GraphicsMan::PushView` | Matching | 100.00% | 72 |
| `cPS2GraphicsMan::PushViewport` | Matching | 100.00% | 136 |
| `cPS2GraphicsMan::RenderLineStrip(int, tBxVertex const *, int)` | Matching | 100.00% | 2104 |
| `cPS2GraphicsMan::RenderModel(tModelRecord const *, tMaterialBlockRecord const *, t4Matrix const &, t4Matrix const *, t4Matrix const *, t2Vector const *)` | Matching | 100.00% | 2520 |
| `cPS2GraphicsMan::RenderParticleEmitter(tParticleEmitter const &)` | Matching | 100.00% | 1024 |
| `cPS2GraphicsMan::RenderSnowBoxFlakes(tSnowBoxData const &)` | Matching | 100.00% | 1024 |
| `cPS2GridMesh::Render(t4Matrix const *, tMaterialBlockRecord const *, t4Matrix *)` | Matching | 100.00% | 48 |
| `cPS2GridMesh::Render(t4Matrix const *, int, t4Matrix *)` | Matching | 100.00% | 1136 |
| `cPS2LightMan::ResetDynamicLights` | Matching | 100.00% | 8 |
| `cPS2GraphicsMan::RestoreFrameLock` | Matching | 100.00% | 312 |
| `cPS2GraphicsMan::RotateView(float, t4Vector const &)` | Matching | 100.00% | 376 |
| `cPS2GraphicsMan::RunDmaKickThread` | Matching | 100.00% | 328 |
| `cPS2LightMan::SetAmbient(tARGB const &)` | Matching | 100.00% | 8 |
| `cPS2LightMan::SetChannel(int, int)` | Matching | 100.00% | 8 |
| `cPS2GraphicsMan::SetDisplayMode(int)` | Matching | 100.00% | 136 |
| `cPS2GraphicsMan::SetDisplayMode(int, int, int, int)` | Matching | 100.00% | 96 |
| `cPS2GraphicsMan::SetDitherMatrix(long const *)` | Matching | 100.00% | 984 |
| `cPS2GraphicsMan::SetFilterBrightness(float)` | Matching | 100.00% | 64 |
| `cPS2GraphicsMan::SetLensFXCallBack(void (*)(void *), void *)` | Matching | 100.00% | 16 |
| `cPS2GraphicsMan::SetLightMats(tLightMats const &)` | Matching | 100.00% | 80 |
| `cPS2GraphicsMan::SetMinFlipWait(int)` | Matching | 100.00% | 8 |
| `cPS2GraphicsMan::SetNewTextureData(int, SHAPE const *)` | Matching | 100.00% | 392 |
| `cPS2GraphicsMan::SetNewTextureData(int, char const *, char const *)` | Matching | 100.00% | 352 |
| `cPS2GraphicsMan::SetRGBScale(tRGB const &)` | Matching | 100.00% | 256 |
| `cPS2GraphicsMan::SetScreenBrightness(float)` | Matching | 100.00% | 120 |
| `cPS2GraphicsMan::SetScreenClearColour(tRGB const &)` | Matching | 100.00% | 128 |
| `cGraphicsMan::SetShinyBoarder(bool)` | Matching | 100.00% | 8 |
| `cPS2GraphicsMan::SetShinyBoarder(bool)` | Matching | 100.00% | 8 |
| `cPS2GraphicsMan::SetTVDisplayFormat(GMDisplayFormat)` | Matching | 100.00% | 160 |
| `cPS2GraphicsMan::SetTVDisplayFormat(tTVDisplayFormat const &)` | Matching | 100.00% | 48 |
| `cPS2GraphicsMan::SetTexture(int, unsigned int)` | Matching | 100.00% | 64 |
| `cPS2GraphicsMan::SetView(t4Matrix const &)` | Matching | 100.00% | 48 |
| `cPS2GraphicsMan::SetView(float, float, float, t4Vector const &)` | Matching | 100.00% | 1248 |
| `cPS2GraphicsMan::SetViewportOrthographic(float, float, float, float, float, float)` | Matching | 100.00% | 1608 |
| `cPS2GraphicsMan::SetViewportPerspective(float, float, float)` | Matching | 100.00% | 2096 |
| `cPS2GraphicsMan::SetViewportWindow(tViewportWindow const &)` | Matching | 100.00% | 72 |
| `cPS2GraphicsMan::SetViewportWindow(float, float, float, float)` | Matching | 100.00% | 600 |
| `cPS2GraphicsMan::SetViewportZBias(float, t4Vector const &)` | Matching | 100.00% | 504 |
| `cPS2GraphicsMan::ShadowClearLockTexture(int, tARGB const &)` | Matching | 100.00% | 136 |
| `cPS2GraphicsMan::TranslateView(t4Vector const &)` | Matching | 100.00% | 56 |
| `cPS2GridMesh::Update(t2Vector *)` | Matching | 100.00% | 304 |
| `cPS2GridMesh::Update(t3Vector *)` | Matching | 100.00% | 312 |
| `cPS2GridMesh::Update(t3Vector *, t3Vector *)` | Matching | 100.00% | 392 |
| `cPS2GridMesh::Update(t3Vector *, t3Vector *, t2Vector *)` | Matching | 100.00% | 800 |
| `cPS2GraphicsMan::UploadImageRows(int, int, int, int, int, int, int, int)` | Matching | 100.00% | 544 |
| `cPS2GraphicsMan::UploadImage(int, int, int, int, int)` | Matching | 100.00% | 152 |
| `cPS2GraphicsMan::WaitVSync` | Matching | 100.00% | 88 |
| `cGraphicsMan::~cGraphicsMan(void)` | Matching | 100.00% | 40 |
| `cLineBuilder::~cLineBuilder(void)` | Matching | 100.00% | 344 |
| `cPS2GridMesh::~cPS2GridMesh(void)` | Matching | 100.00% | 80 |
| `cPS2LightMan::~cPS2LightMan(void)` | Matching | 100.00% | 8 |
| `cPS2GraphicsMan::~cPS2GraphicsMan(void)` | Matching | 100.00% | 8 |
| `cGridMesh::~cGridMesh(void)` | Matching | 100.00% | 40 |
| `cLineBuilder::cLineBuilder(unsigned long *&)` | Matching | 100.00% | 24 |
| `cPS2GridMesh::cPS2GridMesh(int, int, cPS2GraphicsMan *, int)` | Matching | 100.00% | 408 |
| `cPS2GraphicsMan::cPS2GraphicsMan(void)` | Matching | 100.00% | 112 |
| `cGraphicsMan type_info function` | Matching | 100.00% | 64 |
| `cPS2GridMesh type_info function` | Matching | 100.00% | 80 |
| `cPS2LightMan type_info function` | Matching | 100.00% | 80 |
| `cPS2GraphicsMan type_info function` | Matching | 100.00% | 80 |
| `cGridMesh type_info function` | Matching | 100.00% | 64 |
| `cGraphicsMan::construct` | Matching | 100.00% | 88 |
| `cLightMan::construct` | Matching | 100.00% | 104 |
| `cPS2GraphicsMan::func_001DEA88` | Matching | 100.00% | 184 |
| `cPS2GraphicsMan::func_001DEB40(tGraphicsNode *, int)` | Matching | 100.00% | 144 |
| `cPS2GraphicsMan::func_001DEBD0(tGraphicsNode *)` | Matching | 100.00% | 104 |
| `cPS2GraphicsMan::func_001DEC38(int)` | Matching | 100.00% | 184 |
| `cPS2GraphicsMan::func_001DEE80(int, unsigned long const *const *)` | Matching | 100.00% | 672 |
| `cPS2GraphicsMan::func_001DF120(float)` | Matching | 100.00% | 440 |
| `cPS2GraphicsMan::func_001DF2D8(int, unsigned long const *const *)` | Matching | 100.00% | 416 |
| `cPS2GraphicsMan::func_001DF478(tCharModel const *, t4Matrix const *)` | Matching | 100.00% | 2488 |
| `cPS2GraphicsMan::func_001DFE30(int, int, unsigned long const *, unsigned long const *, unsigned long const *)` | Matching | 100.00% | 344 |
| `cPS2GraphicsMan::func_001E1088(int)` | Matching | 100.00% | 8 |
| `cPS2GraphicsMan::func_001E1090` | Matching | 100.00% | 32 |
| `cPS2GraphicsMan::func_001E10B0` | Matching | 100.00% | 8 |
| `cPS2GraphicsMan::func_001E1B10(t4Vector const &, t4Vector const &)` | Matching | 100.00% | 768 |
| `cPS2GraphicsMan::func_001E1E68(t4Vector const &, t4Vector const &)` | Matching | 100.00% | 96 |
| `cPS2GraphicsMan::func_001E2948(tMeshQuadRecord const *, t3Vector *, t3Vector *, t2Vector *)` | Matching | 100.00% | 280 |
| `cPS2GraphicsMan::func_001E40F0` | Matching | 100.00% | 48 |
| `cPS2GraphicsMan::func_001E88C8` | Matching | 100.00% | 96 |
| `cPS2GraphicsMan::func_001E8FD8(t4Vector const *, t4Matrix const *, t4Matrix const *, float, int)` | Matching | 100.00% | 48 |
| `cPS2GraphicsMan::func_001E9008(tPatchRecord *, unsigned char const *, tPatchCacheRef const *, bool)` | Matching | 100.00% | 48 |
| `cPS2GraphicsMan::func_001E9038` | Matching | 100.00% | 48 |
| `cPS2GraphicsMan::func_001E9068` | Matching | 100.00% | 48 |
| `cPS2GraphicsMan::func_001E91A0(unsigned char, int)` | Matching | 100.00% | 72 |
| `cPS2GraphicsMan::func_001E91E8(int, int)` | Matching | 100.00% | 336 |
| `cPS2GraphicsMan::func_001E9338(int, int)` | Matching | 100.00% | 64 |
| `cPS2GraphicsMan::func_001E93B8(int, int)` | Matching | 100.00% | 48 |
| `cPS2GraphicsMan::func_001E93E8(int, int)` | Matching | 100.00% | 48 |
| `cPS2GraphicsMan::func_001E9418(int)` | Matching | 100.00% | 48 |
| `cPS2GraphicsMan::func_001E9448` | Matching | 100.00% | 16 |
| `cPS2GraphicsMan::func_001E9458(int)` | Matching | 100.00% | 32 |
| `cPS2GraphicsMan::func_001E9478(int, int, float)` | Matching | 100.00% | 112 |
| `cPS2GraphicsMan::func_001E94E8(int)` | Matching | 100.00% | 32 |
| `cPS2GraphicsMan::func_001E9508(tDrawStateSettings const &)` | Matching | 100.00% | 288 |
| `cPS2GraphicsMan::func_001E9628` | Matching | 100.00% | 72 |
| `cPS2GraphicsMan::func_001E9670` | Matching | 100.00% | 40 |
| `cPS2GraphicsMan::func_001E9698` | Matching | 100.00% | 112 |
| `cPS2GraphicsMan::func_001E9F48(int)` | Matching | 100.00% | 8 |
| `cPS2GraphicsMan::func_001E9F50(int)` | Matching | 100.00% | 8 |
| `cPS2GraphicsMan::func_001E9F58(int)` | Matching | 100.00% | 8 |
| `cPS2GraphicsMan::func_001E9FC0` | Matching | 100.00% | 8 |
| `cPS2GraphicsMan::func_001E9FC8` | Matching | 100.00% | 8 |
| `cPS2GraphicsMan::func_001E9FD0` | Matching | 100.00% | 8 |
| `cPS2GraphicsMan::func_001E9FE0` | Matching | 100.00% | 8 |
| `cGraphicsMan::func_001E9FF0` | Matching | 100.00% | 8 |
| `cPS2GraphicsMan::func_001E9FF0` | Matching | 100.00% | 8 |
| `cPS2GraphicsMan::func_001E9FF8` | Matching | 100.00% | 16 |
| `cPS2GraphicsMan::func_001EA008` | Matching | 100.00% | 16 |
| `cPS2GraphicsMan::func_001EA068` | Matching | 100.00% | 8 |
| `tPS2DrawState::func_001EA138` | Matching | 100.00% | 96 |
| `cGraphicsMan::func_001EA2E0` | Matching | 100.00% | 8 |
| `cGraphicsMan::func_001EA2E8(cUnknown205018 *, float *)` | Matching | 100.00% | 8 |
| `cGraphicsMan::func_001EA2F8` | Matching | 100.00% | 8 |
| `cGraphicsMan::func_001EA300` | Matching | 100.00% | 8 |
| `cPS2GraphicsMan::projOutCode(t4Vector const &)` | Matching | 100.00% | 176 |
| `cPS2GraphicsMan::func_001DFF88(int, int, cAIUnknown79C const *, tARGB const &)` | Partial | 96.93% | 1328 |
| `cPS2GraphicsMan::FlipDisplayBuffers(bool, bool)` | Partial | 90.03% | 2968 |
| `cPS2GridMesh::BuildPacket(int, int, tGridStrip *, char *)` | Partial | 57.05% | 1480 |
| `cPS2GraphicsMan::RenderThreadEntry(void *)` | Partial | 17.50% | 32 |

### `replay/replay`

168 matching, 0 partial, 0 not started (168 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cReplayCache::~cReplayCache(void)` | Matching | 100.00% | 32 |
| `cReplayFrame::~cReplayFrame(void)` | Matching | 100.00% | 32 |
| `cUnknown193118::~cUnknown193118(void)` | Matching | 100.00% | 80 |
| `cUnknown193A78::~cUnknown193A78(void)` | Matching | 100.00% | 32 |
| `global constructors keyed to cReplay::isPauseAI(void) const` | Matching | 100.00% | 168 |
| `cReplayCache::cReplayCache(void)` | Matching | 100.00% | 40 |
| `cBxReplayFrame::cBxReplayFrame(void)` | Matching | 100.00% | 24 |
| `cUnknown193118::cUnknown193118(int)` | Matching | 100.00% | 48 |
| `cReplay::addCache` | Matching | 100.00% | 144 |
| `cReplayCache::addCmdFrame(tControlCmd const &)` | Matching | 100.00% | 112 |
| `cReplayCache::addControlCmd(tControlCmd const &)` | Matching | 100.00% | 168 |
| `cReplayFrame::clearFrame` | Matching | 100.00% | 32 |
| `cReplay::endReplay` | Matching | 100.00% | 72 |
| `cReplay::func_0018F0D8` | Matching | 100.00% | 144 |
| `cReplay::func_0018F168` | Matching | 100.00% | 160 |
| `cReplay::func_0018F328(int, int)` | Matching | 100.00% | 288 |
| `cReplay::func_0018F448(cReplayFrame *, int, int)` | Matching | 100.00% | 384 |
| `cReplay::func_00190878(int)` | Matching | 100.00% | 944 |
| `cReplay::func_00190C28` | Matching | 100.00% | 24 |
| `cReplay::func_00190C40(unsigned int)` | Matching | 100.00% | 48 |
| `cReplay::func_00190C70(unsigned int)` | Matching | 100.00% | 24 |
| `cReplay::func_00190C88` | Matching | 100.00% | 48 |
| `cReplay::func_00190CB8(int)` | Matching | 100.00% | 136 |
| `cReplay::func_00190D40` | Matching | 100.00% | 72 |
| `cReplay::func_00190D88(int)` | Matching | 100.00% | 40 |
| `cReplay::func_00190DB0(unsigned int)` | Matching | 100.00% | 200 |
| `cReplay::func_00190E78(unsigned int)` | Matching | 100.00% | 112 |
| `cReplay::func_00190EE8(unsigned int)` | Matching | 100.00% | 112 |
| `cReplay::func_00190F58(int, cReplayFrame *)` | Matching | 100.00% | 104 |
| `cReplay::func_00190FC0(cReplayFrame *)` | Matching | 100.00% | 48 |
| `cReplay::func_00190FF0` | Matching | 100.00% | 72 |
| `cReplay::func_00191038(cReplayFrame *)` | Matching | 100.00% | 64 |
| `cReplay::func_00191078` | Matching | 100.00% | 72 |
| `cReplay::func_001910C0` | Matching | 100.00% | 64 |
| `cReplay::func_00191100` | Matching | 100.00% | 144 |
| `cReplay::func_00191190` | Matching | 100.00% | 80 |
| `cReplay::func_001911E0` | Matching | 100.00% | 80 |
| `cReplay::func_00191298` | Matching | 100.00% | 1168 |
| `cReplay::func_00191728(cReplayFrame *)` | Matching | 100.00% | 80 |
| `cReplay::func_00191778(int)` | Matching | 100.00% | 168 |
| `cReplay::func_00191820` | Matching | 100.00% | 16 |
| `cReplay::func_00191830` | Matching | 100.00% | 488 |
| `cReplay::func_00191A18(int)` | Matching | 100.00% | 168 |
| `cReplay::func_00191AC0(cUnknown193118 *)` | Matching | 100.00% | 88 |
| `cReplay::func_00191B18(cUnknown195440 *)` | Matching | 100.00% | 72 |
| `cReplay::func_00191B60(cUnknown195440 *)` | Matching | 100.00% | 128 |
| `cReplay::func_00191BE0` | Matching | 100.00% | 192 |
| `cReplay::func_00191D88(cUnknown1956B0 *)` | Matching | 100.00% | 296 |
| `cReplay::func_00191EB0(unsigned int, int)` | Matching | 100.00% | 424 |
| `cReplay::func_00192058(int, cUnknown193A78 *)` | Matching | 100.00% | 288 |
| `cReplay::func_00192178(int, unsigned int)` | Matching | 100.00% | 104 |
| `cReplay::func_001921E0` | Matching | 100.00% | 200 |
| `cReplay::func_001922A8` | Matching | 100.00% | 432 |
| `cReplay::func_00192458` | Matching | 100.00% | 72 |
| `cReplay::func_001924A0` | Matching | 100.00% | 344 |
| `cReplay::func_001925F8` | Matching | 100.00% | 248 |
| `cReplayCache::func_00192750` | Matching | 100.00% | 8 |
| `cBxReplayFrame::func_00192CE8(char *, int)` | Matching | 100.00% | 56 |
| `func_00192D20(cBxReplayFrame*)` | Matching | 100.00% | 64 |
| `func_00192DF0(cBxReplayFrame *, cBxReplayFrame *)` | Matching | 100.00% | 80 |
| `func_00192E40(cBxReplayFrame *, cBxObjNode *, cBxReplayFrame *)` | Matching | 100.00% | 128 |
| `func_00192EC0(cBxReplayFrame *, cBxReplayFrame *)` | Matching | 100.00% | 56 |
| `func_00192EF8(cBxReplayFrame *, cBxReplayFrame *)` | Matching | 100.00% | 56 |
| `func_00192F30(cBxReplayFrame *, cAIUnknownRefItem *, cBxReplayFrame *)` | Matching | 100.00% | 72 |
| `func_00192F78(cBxReplayFrame *, cBxObjNode *, cAIUnknownRefItem *, cBxReplayFrame *)` | Matching | 100.00% | 112 |
| `func_00192FE8(cBxReplayFrame *, char *, cBxReplayFrame *)` | Matching | 100.00% | 56 |
| `func_00193020(cBxReplayFrame *, char *, cBxReplayFrame *)` | Matching | 100.00% | 56 |
| `cUnknown193118::func_00193198` | Matching | 100.00% | 56 |
| `cUnknown193118::func_001931D0` | Matching | 100.00% | 128 |
| `cUnknown193118::func_00193250(int)` | Matching | 100.00% | 88 |
| `cUnknown193118::func_001932A8(int)` | Matching | 100.00% | 64 |
| `cUnknown193118::func_001932E8` | Matching | 100.00% | 8 |
| `cUnknown193118::func_001932F0` | Matching | 100.00% | 8 |
| `cUnknown193118::func_001932F8` | Matching | 100.00% | 120 |
| `cUnknown193118::func_00193370(int)` | Matching | 100.00% | 216 |
| `cUnknown193118::func_00193448` | Matching | 100.00% | 168 |
| `cUnknown193118::func_001934F0(int)` | Matching | 100.00% | 232 |
| `cUnknown193118::func_001935D8(cUnknown193A78 *)` | Matching | 100.00% | 504 |
| `cUnknown193118::func_001937D0` | Matching | 100.00% | 208 |
| `cUnknown193118::func_001938A0(cUnknown193A78 *)` | Matching | 100.00% | 40 |
| `cUnknown193118::func_001938C8(char **)` | Matching | 100.00% | 216 |
| `cUnknown193118::func_001939A0(char **)` | Matching | 100.00% | 216 |
| `cUnknown193A78::func_00193A78` | Matching | 100.00% | 40 |
| `cUnknown193A78::func_00193AA0(int)` | Matching | 100.00% | 48 |
| `cUnknown193A78::func_00193AD0` | Matching | 100.00% | 8 |
| `cUnknown193A78::func_00193AD8(int)` | Matching | 100.00% | 40 |
| `cUnknown193A78::func_00193B00(char **)` | Matching | 100.00% | 208 |
| `cUnknown193A78::func_00193BD0(char **)` | Matching | 100.00% | 152 |
| `cReplay::func_00193CE0(cBoarder *)` | Matching | 100.00% | 80 |
| `cReplay::func_00193D30` | Matching | 100.00% | 104 |
| `cReplay::func_00194230` | Matching | 100.00% | 56 |
| `cReplay::func_00194268` | Matching | 100.00% | 72 |
| `cReplay::func_00194400` | Matching | 100.00% | 24 |
| `cReplay::func_00194418` | Matching | 100.00% | 256 |
| `cReplay::func_001946B8` | Matching | 100.00% | 24 |
| `cReplay::func_001946D0` | Matching | 100.00% | 128 |
| `cReplay::func_00194870` | Matching | 100.00% | 80 |
| `cReplay::func_001948C0` | Matching | 100.00% | 80 |
| `cUnknown194D18::func_00194C88` | Matching | 100.00% | 56 |
| `cUnknown194D18::func_00194CC0` | Matching | 100.00% | 80 |
| `cUnknown194D18::func_00194D10` | Matching | 100.00% | 8 |
| `cUnknown194D18::func_00194D18(int)` | Matching | 100.00% | 96 |
| `cUnknown194D18::func_00194D78(unsigned int)` | Matching | 100.00% | 832 |
| `cUnknown194D18::func_001950B8(unsigned int)` | Matching | 100.00% | 280 |
| `cUnknown194D18::func_001951D0` | Matching | 100.00% | 40 |
| `cUnknown194D18::func_001951F8(unsigned int)` | Matching | 100.00% | 224 |
| `cUnknown194D18::func_001952D8(unsigned int)` | Matching | 100.00% | 104 |
| `cUnknown194D18::func_00195340(unsigned int)` | Matching | 100.00% | 96 |
| `cUnknown194D18::func_001953A0(int)` | Matching | 100.00% | 40 |
| `cUnknown194D18::func_001953C8` | Matching | 100.00% | 96 |
| `cUnknown195440::func_00195428` | Matching | 100.00% | 24 |
| `cUnknown195440::func_00195440` | Matching | 100.00% | 32 |
| `cUnknown195440::func_00195460` | Matching | 100.00% | 40 |
| `cUnknown195440::func_00195488` | Matching | 100.00% | 48 |
| `cUnknown195440::func_001954B8(unsigned int)` | Matching | 100.00% | 88 |
| `cUnknown195440::func_00195510(unsigned int)` | Matching | 100.00% | 144 |
| `cUnknown195440::func_001955A0` | Matching | 100.00% | 24 |
| `cUnknown195440::func_001955B8(cUnknown193A78 *)` | Matching | 100.00% | 40 |
| `cUnknown195440::func_001955E0(int)` | Matching | 100.00% | 8 |
| `cUnknown195440::func_00195690` | Matching | 100.00% | 32 |
| `cUnknown1956B0::func_001956B0` | Matching | 100.00% | 16 |
| `cUnknown193A78::func_001956C0` | Matching | 100.00% | 8 |
| `cUnknown193A78::func_001956C8` | Matching | 100.00% | 40 |
| `func_00195730(void*)` | Matching | 100.00% | 64 |
| `func_00195770(void*)` | Matching | 100.00% | 64 |
| `cReplayCache::getControlCmd(tControlCmd &)` | Matching | 100.00% | 168 |
| `cBxReplayFrame::getFrameBlock(bool)` | Matching | 100.00% | 8 |
| `cReplay::getSaveData(char **, int &)` | Matching | 100.00% | 456 |
| `cBxReplayFrame::initBlock(int)` | Matching | 100.00% | 112 |
| `cReplay::initSave` | Matching | 100.00% | 224 |
| `cReplay::isPauseAI(void) const` | Matching | 100.00% | 184 |
| `cBxReplayFrame::loadBlock(char **, tFramePtrSave *)` | Matching | 100.00% | 144 |
| `cReplayFrame::loadFrame(char **)` | Matching | 100.00% | 144 |
| `cReplayCache::load(char **)` | Matching | 100.00% | 224 |
| `cReplay::load(char **)` | Matching | 100.00% | 888 |
| `cReplayCache::moveTo(unsigned int)` | Matching | 100.00% | 128 |
| `cBxReplayFrame::purgeBlock` | Matching | 100.00% | 72 |
| `cReplay::purge` | Matching | 100.00% | 288 |
| `cBxReplayFrame::putFrameBlock(bool)` | Matching | 100.00% | 8 |
| `cBxReplayFrame::readRewind` | Matching | 100.00% | 16 |
| `cBxReplayFrame::read(char *, int)` | Matching | 100.00% | 72 |
| `cReplay::removeCache(cReplayCache *)` | Matching | 100.00% | 88 |
| `cReplayCache::reset` | Matching | 100.00% | 24 |
| `cReplay::restoreBucket(cBxReplayFrame *, int)` | Matching | 100.00% | 168 |
| `cReplay::restoreDeadBucket(cBxReplayFrame *)` | Matching | 100.00% | 248 |
| `cReplay::restoreFrame(cReplayFrame *)` | Matching | 100.00% | 8 |
| `cReplay::restoreFrame(cBxReplayFrame *)` | Matching | 100.00% | 320 |
| `cReplay::restoreObject(cBxReplayFrame *, int)` | Matching | 100.00% | 3512 |
| `cReplay::saveBucket(cBxReplayFrame *, int)` | Matching | 100.00% | 240 |
| `cReplay::saveDeadBucket(cBxReplayFrame *)` | Matching | 100.00% | 288 |
| `cReplay::startAutoReplay` | Matching | 100.00% | 48 |
| `cReplay::startRace` | Matching | 100.00% | 32 |
| `cReplay::stopAutoReplay` | Matching | 100.00% | 72 |
| `cReplayCache::updateControlCmd(tControlCmd &)` | Matching | 100.00% | 168 |
| `cReplay::writeBuffered` | Matching | 100.00% | 152 |
| `cReplay::writeCheckSumStart` | Matching | 100.00% | 24 |
| `cReplay::writeCheckSum` | Matching | 100.00% | 80 |
| `cReplay::writeFramesStart` | Matching | 100.00% | 64 |
| `cReplay::writeFrames` | Matching | 100.00% | 272 |
| `cReplay::writeHeaderStart` | Matching | 100.00% | 192 |
| `cReplay::writeHeader` | Matching | 100.00% | 56 |
| `cReplay::writeInputStart` | Matching | 100.00% | 56 |
| `cReplay::writeInput` | Matching | 100.00% | 360 |
| `cReplay::writePadStart` | Matching | 100.00% | 80 |
| `cReplay::writePad` | Matching | 100.00% | 104 |
| `cBxReplayFrame::writeRewind` | Matching | 100.00% | 16 |
| `cReplay::writeSetup(char *, int)` | Matching | 100.00% | 96 |
| `cBxReplayFrame::write(char const *, int)` | Matching | 100.00% | 144 |

### `sce/libcdvd/cdvd005`

0 matching, 0 partial, 1 not started (1 total)

### `sce/libcdvd/cdvd009`

0 matching, 0 partial, 1 not started (1 total)

### `sce/libcdvd/cdvd015`

0 matching, 0 partial, 1 not started (1 total)

### `sce/libcdvd/cdvd039`

0 matching, 0 partial, 1 not started (1 total)

### `sce/libdev/devvif0`

0 matching, 0 partial, 8 not started (8 total)

### `sce/libdma/libdma`

0 matching, 0 partial, 17 not started (17 total)

### `sce/libgraph/graph001`

0 matching, 0 partial, 2 not started (2 total)

### `sce/libgraph/graph002`

0 matching, 0 partial, 1 not started (1 total)

### `sce/libipu/ipuinit`

0 matching, 0 partial, 2 not started (2 total)

### `sce/libipu/libipu`

0 matching, 0 partial, 5 not started (5 total)

### `sce/libm/libm` (descriptive)

0 matching, 0 partial, 16 not started (16 total)

### `sce/libmc/libmc` (descriptive)

0 matching, 0 partial, 26 not started (26 total)

### `sce/libmpeg/alalc`

0 matching, 0 partial, 5 not started (5 total)

### `sce/libmpeg/defhandler`

0 matching, 0 partial, 6 not started (6 total)

### `sce/libmpeg/init`

0 matching, 0 partial, 15 not started (15 total)

### `sce/libpad/libpad` (descriptive)

0 matching, 0 partial, 30 not started (30 total)

### `shape/cmn/cluttype`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `SHAPE_cluttype` | Matching | 100.00% | 72 |

### `shape/cmn/locatshp`

2 matching, 0 partial, 0 not started (2 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `SHAPE_locate` | Matching | 100.00% | 32 |
| `SHAPE_locatez` | Matching | 100.00% | 200 |

### `shape/cmn/shplongname`

2 matching, 0 partial, 0 not started (2 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `SHAPE_longname` | Matching | 100.00% | 80 |
| `func_002C2660` | Matching (hand-written asm) | 100.00% | 12 |

### `shape/cmn/shpsubs`

2 matching, 0 partial, 0 not started (2 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `SHAPE_name` | Matching (hand-written asm) | 100.00% | 68 |
| `SHAPE_pointer(void*, int)` | Matching (hand-written asm) | 100.00% | 40 |

### `shape/cmn/shptype`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `SHAPE_type` | Matching | 100.00% | 240 |

### `shape/cmn/unpackf`

5 matching, 0 partial, 0 not started (5 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `ShapeUnpack` | Matching | 100.00% | 288 |
| `func_002C2B80` | Matching | 100.00% | 56 |
| `func_002C2BB8` | Matching | 100.00% | 64 |
| `func_002C2D18` | Matching | 100.00% | 200 |
| `s3DecodeRow` | Matching | 100.00% | 952 |

### `snd/cmn/SNDI_cos`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `SNDI_cos(float)` | Matching | 100.00% | 208 |

### `snd/cmn/SNDI_findprime`

2 matching, 0 partial, 0 not started (2 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `SNDI_cheapsqrt(int)` | Matching | 100.00% | 48 |
| `SNDI_findprime(int, int)` | Matching | 100.00% | 152 |

### `snd/cmn/SNDI_sin`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `SNDI_sin(float)` | Matching | 100.00% | 208 |

### `snd/cmn/s3dlow`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `SND3dpos` | Matching | 100.00% | 200 |

### `snd/cmn/salloc`

4 matching, 0 partial, 0 not started (4 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `SNDVOICEI_alloc(int, int, int*, int, int)` | Matching | 100.00% | 1136 |
| `SNDVOICEI_free(int)` | Matching | 100.00% | 408 |
| `SNDVOICEI_get(int)` | Matching | 100.00% | 88 |
| `SNDVOICEI_isreserved(int, int)` | Matching | 100.00% | 56 |

### `snd/cmn/sattrdef`

2 matching, 0 partial, 0 not started (2 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `SNDI_calcfxlevel` | Matching | 100.00% | 160 |
| `SND_attrsetdef` | Matching | 100.00% | 120 |

### `snd/cmn/sautovol`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `SNDautovol` | Matching | 100.00% | 192 |

### `snd/cmn/sbadd`

2 matching, 0 partial, 0 not started (2 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `SNDBANKI_userdatacallback(SNDIPATCHHEADER*, int)` | Matching | 100.00% | 256 |
| `SNDbankadd` | Matching | 100.00% | 616 |

### `snd/cmn/sballoc`

2 matching, 0 partial, 0 not started (2 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `SNDBANKI_alloc()` | Matching | 100.00% | 64 |
| `SNDBANKI_getppatch(BANKVER5*, int)` | Matching | 100.00% | 64 |

### `snd/cmn/sbend`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `SNDpitchbend(int, int)` | Matching | 100.00% | 184 |

### `snd/cmn/sbhdrcpy`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `SNDbankheadercopy` | Matching | 100.00% | 136 |

### `snd/cmn/sbhdrsze`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `SNDbankheadersize` | Matching | 100.00% | 32 |

### `snd/cmn/sbnkuse`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `SNDbankinuse` | Matching | 100.00% | 160 |

### `snd/cmn/sbpatinf`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `SNDBANK_patchinfo` | Matching | 100.00% | 272 |

### `snd/cmn/sbplay`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `SNDBANK_play` | Matching | 100.00% | 152 |

### `snd/cmn/sbremove`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `SNDbankremove` | Matching | 100.00% | 472 |

### `snd/cmn/sbvalid`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `SNDBANKI_valid` | Matching | 100.00% | 80 |

### `snd/cmn/sclcptch`

2 matching, 0 partial, 0 not started (2 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `iSNDcalcpitch(int)` | Matching | 100.00% | 200 |
| `iSNDdetunetolinear(int)` | Matching | 100.00% | 144 |

### `snd/cmn/sclnt100`

2 matching, 0 partial, 0 not started (2 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `SNDSYS_add100hzclient` | Matching | 100.00% | 56 |
| `SNDSYS_remove100hzclient` | Matching | 100.00% | 224 |

### `snd/cmn/sctlfilt`

2 matching, 0 partial, 0 not started (2 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `SNDCTRL_filteradd` | Matching | 100.00% | 104 |
| `SNDCTRL_filterremove` | Matching | 100.00% | 104 |

### `snd/cmn/seffect`

1 matching, 1 partial, 0 not started (2 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `SNDI_fxbuslevel` | Matching | 100.00% | 288 |
| `SNDI_fxrestore` | Partial | 96.80% | 176 |

### `snd/cmn/sfxlevel`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `SNDfxlevel` | Matching | 100.00% | 176 |

### `snd/cmn/sgetdata`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `SNDI_getb(void*, int)` | Matching | 100.00% | 136 |

### `snd/cmn/sgettag`

2 matching, 0 partial, 0 not started (2 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `SNDI_gettag(SNDTAGINFO*)` | Matching | 100.00% | 240 |
| `SNDMIX_setmasterlowpass(float)` | Matching | 100.00% | 8 |

### `snd/cmn/slib`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `iSNDcalcvol(int)` | Matching | 100.00% | 176 |

### `snd/cmn/smasterv`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `SNDmastervol` | Matching | 100.00% | 184 |

### `snd/cmn/smath64`

2 matching, 0 partial, 0 not started (2 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `iSNDdivu64` | Matching | 100.00% | 88 |
| `iSNDmulu64` | Matching | 100.00% | 280 |

### `snd/cmn/smemman`

4 matching, 1 partial, 0 not started (5 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `SNDMEMI_constrain(unsigned int*, int*)` | Matching | 100.00% | 48 |
| `SNDMEMI_free(void*)` | Matching | 100.00% | 200 |
| `SNDMEMI_init(void*, int)` | Matching | 100.00% | 112 |
| `SNDMEMI_percentused` | Matching | 100.00% | 56 |
| `SNDMEMI_allocz(int)` | Partial | 89.83% | 568 |

### `snd/cmn/smidaz`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `SNDMIDI_azimuth` | Matching | 100.00% | 224 |

### `snd/cmn/smidi`

13 matching, 0 partial, 0 not started (13 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `SNDI_midigetseqindex(int)` | Matching | 100.00% | 80 |
| `SNDI_midiparsecontrol(int, SNDMIDICHAN*, int, int)` | Matching | 100.00% | 488 |
| `SNDI_midiparsenoteoff(int, int, int)` | Matching | 100.00% | 160 |
| `SNDI_midiparsenoteon(int, SNDMIDICHAN*, int, int)` | Matching | 100.00% | 456 |
| `SNDI_midiparsepitchbend(int, SNDMIDICHAN*, int, int)` | Matching | 100.00% | 232 |
| `SNDI_midiprocesstick(int)` | Matching | 100.00% | 520 |
| `SNDI_midiseqover(int)` | Matching | 100.00% | 144 |
| `SNDI_midiserver()` | Matching | 100.00% | 288 |
| `SNDI_midiupdatefade(int)` | Matching | 100.00% | 256 |
| `SNDmidiinit` | Matching | 100.00% | 160 |
| `SNDmidirestore` | Matching | 100.00% | 64 |
| `SNDmidistopall` | Matching | 100.00% | 96 |
| `SNDseqstop` | Matching | 100.00% | 216 |

### `snd/cmn/smidplay`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `SNDMIDI_play` | Matching | 100.00% | 360 |

### `snd/cmn/smidptch`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `SNDMIDI_pitchmult` | Matching | 100.00% | 184 |

### `snd/cmn/sover`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `SNDover` | Matching | 100.00% | 32 |

### `snd/cmn/spantoaz`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `SNDI_pantoazimuth(int)` | Matching | 100.00% | 24 |

### `snd/cmn/spat2hdr`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `SNDI_patchtohdr(void*, TAGGEDPATCH*, SNDSAMPLEFORMAT*, SNDSAMPLEATTR*, SNDSAMPLEDESC*)` | Matching | 100.00% | 1344 |

### `snd/cmn/spatkey`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `iSNDpatchkey(int, int*)` | Matching | 100.00% | 192 |

### `snd/cmn/spitch`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `SNDpitchmult` | Matching | 100.00% | 168 |

### `snd/cmn/spktctoh`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `SNDPKTPLAYI_voicetopackethandle(int)` | Matching | 100.00% | 152 |

### `snd/cmn/spktplay`

11 matching, 4 partial, 0 not started (15 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `SNDPKTPLAYI_freeframes(int, int, int)` | Matching | 100.00% | 104 |
| `SNDPKTPLAYI_gethighchannel(int, int)` | Matching | 100.00% | 96 |
| `SNDPKTPLAYI_overhead(int)` | Matching | 100.00% | 16 |
| `SNDPKTPLAY_destroy` | Matching | 100.00% | 64 |
| `SNDPKTPLAY_framesoutstanding` | Matching | 100.00% | 40 |
| `SNDPKTPLAY_hardwareframesoutstanding` | Matching | 100.00% | 32 |
| `SNDPKTPLAY_overhead` | Matching | 100.00% | 48 |
| `SNDPKTPLAY_purge` | Matching | 100.00% | 8 |
| `SNDPKTPLAY_stop` | Matching | 100.00% | 176 |
| `SNDPKTPLAY_submitspace` | Matching | 100.00% | 56 |
| `SNDSTRMI_getrequestptr(int)` | Matching | 100.00% | 128 |
| `SNDPKTPLAYI_get(int, int, int *, int *)` | Partial | 99.29% | 592 |
| `SNDPKTPLAY_start` | Partial | 98.57% | 840 |
| `SNDPKTPLAY_submit` | Partial | 78.35% | 328 |
| `SNDPKTPLAY_create` | Partial | 68.72% | 312 |

### `snd/cmn/splysdef`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `SNDplaysetdef` | Matching | 100.00% | 80 |

### `snd/cmn/srandom`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `iSNDrandom()` | Matching | 100.00% | 240 |

### `snd/cmn/srelease`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `SNDrelease` | Matching | 100.00% | 216 |

### `snd/cmn/srender`

0 matching, 1 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `SNDI_validrendermode(int*, SNDIPATCHHEADER*)` | Partial | 97.16% | 232 |

### `snd/cmn/sresopat`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `SNDBANKI_asyncresolvepatch(int, TAGGEDPATCH*, char*, int*)` | Matching | 100.00% | 152 |

### `snd/cmn/srrange`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `randrange(int)` | Matching | 100.00% | 88 |

### `snd/cmn/sseqavol`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `SNDseqautovol` | Matching | 100.00% | 144 |

### `snd/cmn/sseqpaus`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `SNDseqpause` | Matching | 100.00% | 200 |

### `snd/cmn/sseqres`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `SNDseqresume` | Matching | 100.00% | 128 |

### `snd/cmn/sseqstat`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `SNDseqstatus` | Matching | 100.00% | 88 |

### `snd/cmn/sseqvol`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `SNDseqvol` | Matching | 100.00% | 240 |

### `snd/cmn/sserver`

3 matching, 1 partial, 0 not started (4 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `SNDSYSI_100hzserver()` | Matching | 100.00% | 624 |
| `SNDSYS_entercritical` | Matching | 100.00% | 48 |
| `SNDSYS_leavecritical` | Matching | 100.00% | 48 |
| `SNDSYSI_timerservice(int)` | Partial | 91.26% | 248 |

### `snd/cmn/sst`

17 matching, 4 partial, 0 not started (21 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `SNDSTRMI_calcdatarate` | Matching | 100.00% | 136 |
| `SNDSTRMI_destroyall` | Matching | 100.00% | 96 |
| `SNDSTRMI_getstreamptr(int)` | Matching | 100.00% | 56 |
| `SNDSTRMI_numcreated` | Matching | 100.00% | 56 |
| `SNDSTRMI_parsechunk` | Matching | 100.00% | 176 |
| `SNDSTRMI_parseheader` | Matching | 100.00% | 704 |
| `SNDSTRMI_queue` | Matching | 100.00% | 352 |
| `SNDSTRMI_releasecallback` | Matching | 100.00% | 56 |
| `SNDSTRMI_removerequest` | Matching | 100.00% | 288 |
| `SNDSTRMI_service` | Matching | 100.00% | 568 |
| `SNDSTRMI_startstream` | Matching | 100.00% | 144 |
| `SNDSTRM_create` | Matching | 100.00% | 32 |
| `SNDSTRM_destroy` | Matching | 100.00% | 160 |
| `SNDSTRM_purge` | Matching | 100.00% | 288 |
| `SNDSTRM_queuefile` | Matching | 100.00% | 32 |
| `func_002D1E30` | Matching | 100.00% | 88 |
| `func_002D2090` | Matching | 100.00% | 56 |
| `SNDSTRMI_framescallback` | Partial | 97.83% | 184 |
| `SNDSTRMI_parsedata` | Partial | 95.30% | 520 |
| `SNDSTRMI_create` | Partial | 83.44% | 584 |
| `SNDSTRMI_isheld` | Partial | 81.29% | 248 |

### `snd/cmn/sst3dpos`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `SNDSTRM_setazimuth` | Matching | 100.00% | 88 |

### `snd/cmn/sstautov`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `SNDSTRM_autovol` | Matching | 100.00% | 104 |

### `snd/cmn/ssthold`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `SNDSTRM_modifyhold` | Matching | 100.00% | 96 |

### `snd/cmn/sstop`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `SNDstop` | Matching | 100.00% | 88 |

### `snd/cmn/sstopall`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `SNDstopall` | Matching | 100.00% | 128 |

### `snd/cmn/sstovrhd`

2 matching, 0 partial, 0 not started (2 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `SNDSTRM_overhead` | Matching | 100.00% | 72 |
| `SNDSTRM_overheadtap` | Matching | 100.00% | 56 |

### `snd/cmn/sstpmult`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `SNDSTRM_pitchmult` | Matching | 100.00% | 64 |

### `snd/cmn/sstrstat`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `SNDSTRM_requeststatus` | Matching | 100.00% | 320 |

### `snd/cmn/sstsetgl`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `SNDSTRM_setgreedylevel` | Matching | 100.00% | 64 |

### `snd/cmn/sststat`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `SNDSTRM_status` | Matching | 100.00% | 264 |

### `snd/cmn/sstvol`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `SNDSTRM_vol` | Matching | 100.00% | 64 |

### `snd/cmn/ssysinit`

4 matching, 0 partial, 0 not started (4 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `SNDSYSI_init(void*, int, int)` | Matching | 100.00% | 464 |
| `SNDSYS_getopts` | Matching | 100.00% | 464 |
| `SNDSYS_restore` | Matching | 100.00% | 224 |
| `SNDSYS_setopts` | Matching | 100.00% | 480 |

### `snd/cmn/ssysreal`

4 matching, 0 partial, 0 not started (4 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `SNDREAL_abortmsg(char*)` | Matching | 100.00% | 8 |
| `SNDREAL_systemtask(int, int)` | Matching | 100.00% | 32 |
| `SNDSYS_inited` | Matching | 100.00% | 16 |
| `SNDSYS_vectortoreal` | Matching | 100.00% | 88 |

### `snd/cmn/ssysserv`

3 matching, 0 partial, 0 not started (3 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `SNDSYS_service` | Matching | 100.00% | 120 |
| `iSNDserveraddclient(void (*)(void))` | Matching | 100.00% | 40 |
| `iSNDserverremoveclient(void (*)(void))` | Matching | 100.00% | 160 |

### `snd/cmn/stagpat`

2 matching, 1 partial, 0 not started (3 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `SNDBANKI_findfreekey()` | Matching | 100.00% | 120 |
| `SNDBANKI_playtimbre(int, int, void*, SNDPLAYOPTS*, SNDIPATCHHEADER*, int, int, int)` | Matching | 100.00% | 1088 |
| `SNDBANKI_playpatch(void*, TAGGEDPATCH*, int, int, SNDPLAYOPTS*)` | Partial | 98.73% | 664 |

### `snd/cmn/stimerem`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `SNDtimeremaining` | Matching | 100.00% | 296 |

### `snd/cmn/stpparse`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `SNDI_parsetimbre(void**, SNDIPATCHHEADER*)` | Matching | 100.00% | 1360 |

### `snd/cmn/svol`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `SNDvol` | Matching | 100.00% | 176 |

### `snd/extern/coda/cmn/mtdecf`

8 matching, 0 partial, 0 not started (8 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `Snd::decodemut(Snd::UTALKSTATE_CODA *)` | Matching | 100.00% | 1080 |
| `Snd::discardbits(Snd::UTALKSTATE_CODA *, int)` | Matching | 100.00% | 80 |
| `Snd::filter(Snd::UTALKSTATE_CODA *, int, int)` | Matching | 100.00% | 96 |
| `Snd::getbits(Snd::UTALKSTATE_CODA *, int)` | Matching | 100.00% | 104 |
| `Snd::initmut(unsigned char *, Snd::UTALKSTATE_CODA *)` | Matching | 100.00% | 376 |
| `Snd::interpolate(float *)` | Matching | 100.00% | 120 |
| `Snd::readsamples(Snd::UTALKSTATE_CODA *, int, float *)` | Matching | 100.00% | 584 |
| `Snd::reftolpc(float *, float *)` | Matching | 100.00% | 256 |

### `snd/extern/coda/ps2/lpcsynthesis`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `Snd::lpcsynthesis(int, float const *, float *, float *)` | Matching (hand-written asm) | 100.00% | 944 |

### `snd/mix/sfclip`

3 matching, 0 partial, 0 not started (3 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `SFILTER_clip` | Matching | 100.00% | 384 |
| `SFILTER_clipinit` | Matching | 100.00% | 16 |
| `SFILTER_clipsetlevel` | Matching | 100.00% | 128 |

### `snd/mix/sinit16`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `MIXI_initunpack16` | Matching | 100.00% | 72 |

### `snd/mix/sinitut`

2 matching, 0 partial, 0 not started (2 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `MIXI_initunpackmt` | Matching | 100.00% | 56 |
| `SFILTER_unpackgetframemtf` | Matching | 100.00% | 8 |

### `snd/mix/sinitxa`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `MIXI_initunpackxa` | Matching | 100.00% | 72 |

### `snd/mix/smixclip`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `MIX_setclip` | Matching | 100.00% | 176 |

### `snd/mix/smixer`

16 matching, 1 partial, 0 not started (17 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `MIXI_stop` | Matching | 100.00% | 56 |
| `MIX_audioslice` | Matching | 100.00% | 552 |
| `MIX_create` | Matching | 100.00% | 496 |
| `MIX_destroy` | Matching | 100.00% | 216 |
| `MIX_play` | Matching | 100.00% | 128 |
| `MIX_playinit` | Matching | 100.00% | 488 |
| `MIX_reset` | Matching | 100.00% | 32 |
| `MIX_setfxdest` | Matching | 100.00% | 16 |
| `MIX_setresamplequality` | Matching | 100.00% | 16 |
| `MIX_stop` | Matching | 100.00% | 160 |
| `SNDMIXI_volramp` | Matching | 100.00% | 584 |
| `func_002E00E0` | Matching | 100.00% | 32 |
| `func_002E0980` | Matching | 100.00% | 104 |
| `func_002E0C10` | Matching | 100.00% | 48 |
| `func_002E0C40` | Matching | 100.00% | 80 |
| `func_002E1000` | Matching | 100.00% | 48 |
| `func_002E0C90` | Partial | 92.50% | 864 |

### `snd/mix/smixfilt`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `MIX_filteradd` | Matching | 100.00% | 152 |

### `snd/mix/smixfram`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `MIX_getframe` | Matching | 100.00% | 72 |

### `snd/mix/smixhip`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `MIX_sethighpass` | Matching | 100.00% | 184 |

### `snd/mix/smixptch`

1 matching, 1 partial, 0 not started (2 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `MIX_settimemult` | Matching | 100.00% | 8 |
| `MIX_setpitch` | Partial | 92.28% | 184 |

### `snd/mix/supf`

3 matching, 0 partial, 0 not started (3 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `SFILTER_unpackf` | Matching | 100.00% | 200 |
| `SFILTER_unpackfinit` | Matching | 100.00% | 56 |
| `SFILTER_unpacklfgetframe` | Matching | 100.00% | 8 |

### `snd/mix/suplf`

2 matching, 0 partial, 0 not started (2 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `SFILTER_unpacklf` | Matching | 100.00% | 184 |
| `SFILTER_unpacklfinit` | Matching | 100.00% | 64 |

### `snd/mix/supmutf`

2 matching, 0 partial, 0 not started (2 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `SFILTER_unpackmtf` | Matching | 100.00% | 352 |
| `SFILTER_unpackmtfinit` | Matching | 100.00% | 112 |

### `snd/mix/supmutlf`

3 matching, 0 partial, 0 not started (3 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `SFILTER_unpackfgetframe` | Matching | 100.00% | 8 |
| `SFILTER_unpackmtpf` | Matching | 100.00% | 408 |
| `SFILTER_unpackmtpfinit` | Matching | 100.00% | 120 |

### `snd/mix/suppf`

2 matching, 0 partial, 0 not started (2 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `SFILTER_unpackpf` | Matching | 100.00% | 288 |
| `SFILTER_unpackpfinit` | Matching | 100.00% | 120 |

### `snd/ps2/dtsencoder`

28 matching, 7 partial, 0 not started (35 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `DTSENC_copyblock` | Matching (hand-written asm) | 100.00% | 96 |
| `DTSENC_decimatelfe` | Matching (hand-written asm) | 100.00% | 248 |
| `DTSENC_dmafromspr` | Matching | 100.00% | 128 |
| `DTSENC_dmatospr` | Matching | 100.00% | 128 |
| `DTSENC_encodeframe` | Matching | 100.00% | 752 |
| `DTSENC_encodelfe` | Matching | 100.00% | 440 |
| `DTSENC_filterblock` | Matching | 100.00% | 896 |
| `DTSENC_getbuffersize` | Matching | 100.00% | 144 |
| `DTSENC_packscales40` | Matching | 100.00% | 1096 |
| `DTSENC_packscales51` | Matching | 100.00% | 1472 |
| `DTSENC_putbits` | Matching | 100.00% | 184 |
| `DTSENC_quantize12bit` | Matching (hand-written asm) | 100.00% | 116 |
| `DTSENC_quantize40` | Matching | 100.00% | 1056 |
| `DTSENC_quantize51` | Matching | 100.00% | 2288 |
| `DTSENC_quantize5bit` | Matching (hand-written asm) | 100.00% | 112 |
| `DTSENC_quantize8bit` | Matching (hand-written asm) | 100.00% | 96 |
| `DTSENC_s16tofloat` | Matching (hand-written asm) | 100.00% | 128 |
| `DTSENC_transform1` | Matching (hand-written asm) | 100.00% | 208 |
| `DTSENC_transform10` | Matching (hand-written asm) | 100.00% | 576 |
| `DTSENC_transform3` | Matching (hand-written asm) | 100.00% | 352 |
| `DTSENC_transform4` | Matching (hand-written asm) | 100.00% | 208 |
| `DTSENC_transform5` | Matching (hand-written asm) | 100.00% | 192 |
| `DTSENC_transform6` | Matching | 100.00% | 272 |
| `DTSENC_transform8` | Matching | 100.00% | 288 |
| `DTSENC_transform9` | Matching (hand-written asm) | 100.00% | 512 |
| `DTSENC_window6` | Matching (hand-written asm) | 100.00% | 272 |
| `DTSENC_writeheader` | Matching | 100.00% | 1240 |
| `SNDSYS_linkdtsencoder` | Matching | 100.00% | 56 |
| `DTSENC_window8` | Partial | 97.62% | 336 |
| `DTSENC_window4` | Partial | 96.43% | 224 |
| `DTSENC_bandpeaks` | Partial | 95.59% | 272 |
| `DTSENC_transform7` | Partial | 94.44% | 288 |
| `DTSENC_quantize10bit` | Partial | 93.55% | 124 |
| `DTSENC_transform2` | Partial | 91.67% | 144 |
| `DTSENC_init` | Partial | 90.75% | 936 |

### `snd/ps2/snddrv`

54 matching, 5 partial, 0 not started (59 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `SNDDRV_clipsegment` | Matching | 100.00% | 120 |
| `SNDDRV_dmafromspr` | Matching | 100.00% | 128 |
| `SNDDRV_dmatospr` | Matching | 100.00% | 128 |
| `SNDDRV_freeendedvoices` | Matching | 100.00% | 728 |
| `SNDDRV_freegroupvoice` | Matching | 100.00% | 48 |
| `SNDDRV_initfx` | Matching | 100.00% | 272 |
| `SNDDRV_initpacketbuffer` | Matching | 100.00% | 896 |
| `SNDDRV_iopcall` | Matching | 100.00% | 120 |
| `SNDDRV_kicktransfers` | Matching | 100.00% | 128 |
| `SNDDRV_memlargest` | Matching | 100.00% | 416 |
| `SNDDRV_mirrorgains` | Matching | 100.00% | 344 |
| `SNDDRV_queuedownload` | Matching | 100.00% | 272 |
| `SNDDRV_resetfx` | Matching | 100.00% | 104 |
| `SNDDRV_reverbmode` | Matching | 100.00% | 240 |
| `SNDDRV_sendblock` | Matching | 100.00% | 144 |
| `SNDDRV_setcliplevel` | Matching | 100.00% | 176 |
| `SNDDRV_setupiopfx` | Matching | 100.00% | 184 |
| `SNDDRV_sifcmdhandler` | Matching | 100.00% | 96 |
| `SNDDRV_sprrestore` | Matching | 100.00% | 176 |
| `SNDDRV_sprsave` | Matching | 100.00% | 168 |
| `SNDDRV_startnexttransfer` | Matching | 100.00% | 464 |
| `SNDDRV_strcat` | Matching | 100.00% | 72 |
| `SNDDRV_thread` | Matching | 100.00% | 344 |
| `SNDDRV_vu0restore` | Matching | 100.00% | 192 |
| `SNDDRV_vu0save` | Matching (hand-written asm) | 100.00% | 160 |
| `SNDDRV_vu0setmacflags` | Matching | 100.00% | 168 |
| `SNDDRV_waittransfer` | Matching | 100.00% | 80 |
| `SNDI_mutexalloc()` | Matching | 100.00% | 88 |
| `SNDI_mutexfree()` | Matching | 100.00% | 40 |
| `SNDI_mutexlock()` | Matching | 100.00% | 96 |
| `SNDI_mutexunlock()` | Matching | 100.00% | 112 |
| `SNDPLATFORM_asyncresolvetimbre` | Matching | 100.00% | 56 |
| `SNDPLATFORM_download` | Matching | 100.00% | 32 |
| `SNDPLATFORM_downloadcomplete` | Matching | 100.00% | 32 |
| `SNDPLATFORM_filteradd` | Matching | 100.00% | 192 |
| `SNDPLATFORM_filterremove` | Matching | 100.00% | 180 |
| `SNDPLATFORM_getcurframe(int)` | Matching | 100.00% | 176 |
| `SNDPLATFORM_getvoicerange(int, int *, int *)` | Matching | 100.00% | 120 |
| `SNDPLATFORM_highpass` | Matching | 100.00% | 176 |
| `SNDPLATFORM_lowpass(int, int)` | Matching | 100.00% | 224 |
| `SNDPLATFORM_memfree` | Matching | 100.00% | 216 |
| `SNDPLATFORM_memlimits(int, int)` | Matching | 100.00% | 120 |
| `SNDPLATFORM_outputset()` | Matching | 100.00% | 1232 |
| `SNDPLATFORM_playtimbre(SNDIPATCHHEADER*, void*, int, int, int, int, int)` | Matching | 100.00% | 1024 |
| `SNDPLATFORM_restore()` | Matching | 100.00% | 328 |
| `SNDPLATFORM_set3dpos(int)` | Matching | 100.00% | 1072 |
| `SNDPLATFORM_setfxlevel(int, int)` | Matching | 100.00% | 504 |
| `SNDPLATFORM_setpitch(int)` | Matching | 100.00% | 520 |
| `SNDPLATFORM_setvol(int)` | Matching | 100.00% | 928 |
| `SNDPLATFORM_stop(int)` | Matching | 100.00% | 424 |
| `SNDPLATFORM_timemult(int, int)` | Matching | 100.00% | 184 |
| `func_002DD3F0` | Matching | 100.00% | 24 |
| `func_002DE4A8` | Matching | 100.00% | 32 |
| `iSNDserve()` | Matching | 100.00% | 8 |
| `SNDPLATFORM_init()` | Partial | 98.31% | 1504 |
| `SNDPLATFORM_outputcaps()` | Partial | 96.92% | 400 |
| `SNDDRV_queuetransfer` | Partial | 87.86% | 336 |
| `SNDDRV_transferdone` | Partial | 82.62% | 96 |
| `SNDPLATFORM_memalloc` | Partial | 69.32% | 520 |

### `snd/ps2/snddrv_tail`

6 matching, 0 partial, 0 not started (6 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `SNDDRV_getmastervoice(int)` | Matching | 100.00% | 56 |
| `SNDDRV_getsamplechan(int)` | Matching | 100.00% | 128 |
| `SNDPLATFORM_packetoverhead()` | Matching | 100.00% | 8 |
| `SNDPLATFORM_packetplay(int, int, int, int, int, int, SNDSAMPLEFORMAT*, void**)` | Matching | 100.00% | 424 |
| `SNDPLATFORM_packetplaycreate(int, void*)` | Matching | 100.00% | 8 |
| `SNDPLATFORM_packetplaydestroy(int)` | Matching | 100.00% | 8 |

### `sound/asyncsys`

14 matching, 0 partial, 2 not started (16 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cAsyncSys::ASYNCSYS_Busy` | Matching | 100.00% | 8 |
| `cAsyncSys::ASYNCSYS_CancelAll` | Matching | 100.00% | 8 |
| `cAsyncSys::ASYNCSYS_CancelCurrent` | Matching | 100.00% | 8 |
| `cAsyncSys::ASYNCSYS_Cancel(int)` | Matching | 100.00% | 896 |
| `cAsyncSys::ASYNCSYS_DeInit` | Matching | 100.00% | 104 |
| `cAsyncSys::ASYNCSYS_GetCurrOperationUserHandle` | Matching | 100.00% | 64 |
| `cAsyncSys::ASYNCSYS_Init(unsigned int, int)` | Matching | 100.00% | 208 |
| `cAsyncSys::ASYNCSYS_QueueLoad(int, char *, int, int)` | Matching | 100.00% | 432 |
| `cAsyncSys::ASYNCSYS_StartLoad` | Matching | 100.00% | 552 |
| `cAsyncSys::ASYNCSYS_Update` | Matching | 100.00% | 1680 |
| `cCircBuffer::~cCircBuffer(void)` | Matching | 100.00% | 88 |
| `cAsyncSys::~cAsyncSys(void)` | Matching | 100.00% | 128 |
| `cAsyncSys::cAsyncSys(eSOUNDDEF_MODE)` | Matching | 100.00% | 424 |
| `cAsyncSys type_info function` | Matching | 100.00% | 80 |

### `sound/bankmanager`

33 matching, 0 partial, 0 not started (33 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cBankManager::ASYNCSYS_OnAsyncMainMemAlloc(int, int, int)` | Matching | 100.00% | 48 |
| `cBankManager::ASYNCSYS_OnBeginAsyncLoad(int)` | Matching | 100.00% | 24 |
| `cBankManager::ASYNCSYS_OnEndAsyncLoad(int, int, eAsyncSysEndState, char *, void *, int)` | Matching | 100.00% | 40 |
| `cBankInstance::AllocMem(int, int, int)` | Matching | 100.00% | 200 |
| `cBankManager::BANK_AllocMem(int, int, int, int)` | Matching | 100.00% | 32 |
| `cBankManager::BANK_AsyncLoad(int, char *, int)` | Matching | 100.00% | 176 |
| `cBankManager::BANK_DeallocMem(int)` | Matching | 100.00% | 24 |
| `cBankManager::BANK_Handle(int)` | Matching | 100.00% | 48 |
| `cBankManager::BANK_InUse(int)` | Matching | 100.00% | 128 |
| `cBankManager::BANK_Loading(int)` | Matching | 100.00% | 32 |
| `cBankManager::BANK_ShareBank(int, int)` | Matching | 100.00% | 32 |
| `cBankManager::BANK_Status(int)` | Matching | 100.00% | 24 |
| `cBankManager::BANK_SyncLoad(int, char *, int)` | Matching | 100.00% | 168 |
| `cBankManager::BANK_UnLoad(int)` | Matching | 100.00% | 24 |
| `cBankManager::BANK_UnshareBank(int)` | Matching | 100.00% | 24 |
| `cBankManager::BANK_Used(int)` | Matching | 100.00% | 32 |
| `cBankInstance::DeallocMem` | Matching | 100.00% | 120 |
| `cBankInstance::IsBankLoaded(char *)` | Matching | 100.00% | 72 |
| `cBankInstance::OnAsyncMainMemAlloc(int, int)` | Matching | 100.00% | 80 |
| `cBankInstance::OnBeginAsyncLoad` | Matching | 100.00% | 96 |
| `cBankInstance::OnEndAsyncLoad(int, eAsyncSysEndState, char *, void *, int)` | Matching | 100.00% | 136 |
| `cBankInstance::ShareBank(cBankInstance *)` | Matching | 100.00% | 104 |
| `cBankInstance::SharedUnload` | Matching | 100.00% | 80 |
| `cBankInstance::SyncLoad(char *, int)` | Matching | 100.00% | 536 |
| `cBankInstance::Unload` | Matching | 100.00% | 96 |
| `cBankInstance::UnshareBank` | Matching | 100.00% | 88 |
| `cBankManager::~cBankManager(void)` | Matching | 100.00% | 144 |
| `cBankInstance::~cBankInstance(void)` | Matching | 100.00% | 96 |
| `cBankManager::cBankManager(int, eSOUNDDEF_MODE)` | Matching | 100.00% | 224 |
| `cBankInstance::cBankInstance(void)` | Matching | 100.00% | 48 |
| `cBankManager type_info function` | Matching | 100.00% | 80 |
| `func_0020A808` | Matching (inline copy) | 100.00% | 64 |
| `func_0020A848` | Matching (inline copy) | 100.00% | 64 |

### `sound/bankmonitor`

47 matching, 0 partial, 0 not started (47 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cBankMonitor::BANKMONITOR_Active` | Matching | 100.00% | 120 |
| `cBankMonitor::BANKMONITOR_CameraChange` | Matching | 100.00% | 64 |
| `cBankMonitor::BANKMONITOR_Create(int, int, eMonitorType)` | Matching | 100.00% | 640 |
| `cBankMonitor::BANKMONITOR_DestroyAll` | Matching | 100.00% | 80 |
| `cBankMonitor::BANKMONITOR_DestroyAll(void (cController::*)(cBankMonitorInstance *, float))` | Matching | 100.00% | 184 |
| `cBankMonitor::BANKMONITOR_Destroy(int)` | Matching | 100.00% | 24 |
| `cBankMonitor::BANKMONITOR_DopplerEnabled` | Matching | 100.00% | 8 |
| `cBankMonitor::BANKMONITOR_FadeOut(int, float, eMonitorType)` | Matching | 100.00% | 72 |
| `cBankMonitor::BANKMONITOR_GetHandle(int, eMonitorType)` | Matching | 100.00% | 160 |
| `cBankMonitor::BANKMONITOR_GetInstance(int)` | Matching | 100.00% | 24 |
| `cBankMonitor::BANKMONITOR_Pause` | Matching | 100.00% | 88 |
| `cBankMonitor::BANKMONITOR_Paused` | Matching | 100.00% | 8 |
| `cBankMonitor::BANKMONITOR_PositionalEnabled` | Matching | 100.00% | 8 |
| `cBankMonitor::BANKMONITOR_Resume` | Matching | 100.00% | 88 |
| `cBankMonitor::BANKMONITOR_SetDoppler(bool)` | Matching | 100.00% | 8 |
| `cBankMonitor::BANKMONITOR_SetPositional(bool)` | Matching | 100.00% | 8 |
| `cBankMonitor::BANKMONITOR_StopHandle(int, float, eMonitorType)` | Matching | 100.00% | 104 |
| `cBankMonitor::BANKMONITOR_Used` | Matching | 100.00% | 104 |
| `cBankMonitorInstance::CheckActive(cBankMonitor *, float)` | Matching | 100.00% | 120 |
| `cBankMonitorInstance::Dist2Vol(int, float, float)` | Matching | 100.00% | 32 |
| `cBankMonitorInstance::DistSq(t4vect const &, t4vect const &)` | Matching | 100.00% | 64 |
| `cBankMonitorInstance::DonePlaying` | Matching | 100.00% | 248 |
| `cBankMonitorInstance::Doppler(float, float)` | Matching | 100.00% | 96 |
| `ExpScale(int, float, float)` | Matching | 100.00% | 112 |
| `cBankMonitorInstance::Fade(float, int, bool)` | Matching | 100.00% | 408 |
| `cBankMonitor::FindFreeInstance(int)` | Matching | 100.00% | 128 |
| `cBankMonitorInstance::IsFree` | Matching | 100.00% | 88 |
| `cBankMonitorInstance::Pause` | Matching | 100.00% | 104 |
| `cBankMonitorInstance::PitchUpdate(int)` | Matching | 100.00% | 240 |
| `cBankMonitorInstance::PosUpdate(int, int)` | Matching | 100.00% | 232 |
| `cBankMonitorInstance::Reset` | Matching | 100.00% | 72 |
| `cBankMonitorInstance::RestartSound(cBankMonitor *)` | Matching | 100.00% | 1328 |
| `cBankMonitorInstance::Resume` | Matching | 100.00% | 80 |
| `cBankMonitorInstance::SetBank(int, int)` | Matching | 100.00% | 16 |
| `cBankMonitorInstance::SetLastDistance(cBankMonitor *)` | Matching | 100.00% | 72 |
| `cBankMonitorInstance::SetMIDI(char *, int)` | Matching | 100.00% | 16 |
| `cBankMonitorInstance::SetStream(cStreamInstance *, char const *, int)` | Matching | 100.00% | 64 |
| `cBankMonitorInstance::StopSound` | Matching | 100.00% | 160 |
| `cBankMonitorInstance::Update3D(cBankMonitor *, float)` | Matching | 100.00% | 584 |
| `cBankMonitorInstance::VolUpdate(int)` | Matching | 100.00% | 656 |
| `cBankMonitor::~cBankMonitor(void)` | Matching | 100.00% | 136 |
| `cBankMonitorInstance::~cBankMonitorInstance(void)` | Matching | 100.00% | 32 |
| `cBankMonitor::cBankMonitor(eSOUNDDEF_MODE)` | Matching | 100.00% | 200 |
| `cBankMonitorInstance::cBankMonitorInstance(void)` | Matching | 100.00% | 56 |
| `cBankMonitor type_info function` | Matching | 100.00% | 80 |
| `func_0020C4B8(void*)` | Matching (inline copy) | 100.00% | 64 |
| `func_0020C4F8(void*)` | Matching (inline copy) | 100.00% | 64 |

### `sound/banksys`

14 matching, 0 partial, 0 not started (14 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cBankSys::Play2DCallback(cMonitorInstance *)` | Matching | 100.00% | 712 |
| `cBankSys::SFX_Bank(int)` | Matching | 100.00% | 24 |
| `cBankSys::SFX_Begin` | Matching | 100.00% | 440 |
| `cBankSys::SFX_Begin(int)` | Matching | 100.00% | 480 |
| `cBankSys::SFX_Begin(int, int)` | Matching | 100.00% | 504 |
| `cBankSys::SFX_End` | Matching | 100.00% | 1128 |
| `cBankSys::SFX_Patch(int)` | Matching | 100.00% | 24 |
| `cBankSys::SFX_Play2DVol(int, int, int)` | Matching | 100.00% | 672 |
| `cBankSys::SFX_Play2D(int, int)` | Matching | 100.00% | 520 |
| `cBankSys::~cBankSys(void)` | Matching | 100.00% | 112 |
| `global constructors keyed to cBankSys::cBankSys(int, eSOUNDDEF_MODE)` | Matching | 100.00% | 128 |
| `cBankSys::cBankSys(int, eSOUNDDEF_MODE)` | Matching | 100.00% | 176 |
| `cBankSys type_info function` | Matching | 100.00% | 80 |
| `func_0020D8E8(void*)` | Matching | 100.00% | 64 |

### `sound/bxaudio` (descriptive)

204 matching, 3 partial, 1 not started (208 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cBXAudio::BeginAllRiderSound` | Matching | 100.00% | 152 |
| `cBXAudio::BeginCarve(cBoarder *, int)` | Matching | 100.00% | 888 |
| `cBXAudio::BeginChatter(cBoarder *)` | Matching | 100.00% | 872 |
| `cBXAudio::BeginGlide(cBoarder *, int)` | Matching | 100.00% | 1656 |
| `cBXAudio::BeginRiderSound(cBoarder *)` | Matching | 100.00% | 128 |
| `cBXAudio::BeginWind` | Matching | 100.00% | 656 |
| `cBXAudio::Calc3DPos(cBankMonitorInstance const *, SNDPLAYOPTS *)` | Matching | 100.00% | 776 |
| `cBXAudio::CameraInRange(t4Vector const &, float)` | Matching | 100.00% | 208 |
| `cBXAudio::ChangePosition(cBoarder *, cBoarder *, cBoarder *, int, int)` | Matching | 100.00% | 808 |
| `cBXAudio::DecCurrVolume(int)` | Matching | 100.00% | 40 |
| `cBXAudio::DelayMonitorTriggers` | Matching | 100.00% | 40 |
| `cBXAudio::DuckVolume(unsigned int, float, float)` | Matching | 100.00% | 96 |
| `cBXAudio::EndWind` | Matching | 100.00% | 72 |
| `cBXAudio::GetAudioMode` | Matching | 100.00% | 8 |
| `cBXAudio::GetAudioUpdateState` | Matching | 100.00% | 8 |
| `cBXAudio::GetCameraPos(int)` | Matching | 100.00% | 104 |
| `cBXAudio::GetClosestCamera(t4vect *)` | Matching | 100.00% | 248 |
| `cBXAudio::GetClosestCamera(cBoarder const *)` | Matching | 100.00% | 128 |
| `cBXAudio::GetCrowdTrickLevel(int, int *, int *)` | Matching | 100.00% | 184 |
| `cBXAudio::GetCurrAppliedVolumePtr(int)` | Matching | 100.00% | 24 |
| `cBXAudio::GetCurrSetVolumePtr(int)` | Matching | 100.00% | 24 |
| `cBXAudio::GetCurrSetVolume(int)` | Matching | 100.00% | 24 |
| `cBXAudio::GetFocusRider(int)` | Matching | 100.00% | 312 |
| `cBXAudio::GetNumViews` | Matching | 100.00% | 40 |
| `cBXAudio::HandleAIGlide(cBankMonitorInstance *, float)` | Matching | 100.00% | 240 |
| `cBXAudio::HandleCarve(cBankMonitorInstance *, float)` | Matching | 100.00% | 272 |
| `cBXAudio::HandleChatter(cBankMonitorInstance *, float)` | Matching | 100.00% | 200 |
| `cBXAudio::HandleDelayMonitorTriggers(cMonitorInstance *)` | Matching | 100.00% | 48 |
| `cBXAudio::HandleGlide(cBankMonitorInstance *, float)` | Matching | 100.00% | 288 |
| `cBXAudio::HandleWind(cBankMonitorInstance *, float)` | Matching | 100.00% | 8 |
| `cBXAudio::HandleWipeoutSlide(cBankMonitorInstance *, float)` | Matching | 100.00% | 80 |
| `cBXAudio::InCameraView(t4Vector const &, float)` | Matching | 100.00% | 232 |
| `cBXAudio::IncCurrVolume(int)` | Matching | 100.00% | 40 |
| `cBXAudio::Land(cBoarder *, float)` | Matching | 100.00% | 1176 |
| `cBXAudio::MusicBeatCallback(cMonitorInstance *)` | Matching | 100.00% | 1320 |
| `cBXAudio::PauseAudio` | Matching | 100.00% | 96 |
| `cBXAudio::PlayHistoryAdd(int, int, int, int)` | Matching | 100.00% | 656 |
| `cBXAudio::PlayHistoryExists(int)` | Matching | 100.00% | 376 |
| `cBXAudio::PlayHistoryTimeout(int)` | Matching | 100.00% | 752 |
| `cBXAudio::PlayHistoryUpdate` | Matching | 100.00% | 832 |
| `cBXAudio::PlayPositional(int, char const *, int, t4vect *, int, void *, float)` | Matching | 100.00% | 768 |
| `cBXAudio::Punch(cBoarder *, cBoarder *)` | Matching | 100.00% | 752 |
| `cBXAudio::ReplayMode` | Matching | 100.00% | 64 |
| `cBXAudio::ResumeAudio` | Matching | 100.00% | 88 |
| `cBXAudio::SFX_Play2D(int, int)` | Matching | 100.00% | 560 |
| `SSXAUDIO_DeInit()` | Matching | 100.00% | 72 |
| `SSXAUDIO_Init(int)` | Matching | 100.00% | 128 |
| `cBXAudio::SetAudioUpdateState(int)` | Matching | 100.00% | 24 |
| `cBXAudio::SetCurrVolume(int, float)` | Matching | 100.00% | 368 |
| `cBXAudio::SetMode(eSOUNDDEF_MODE)` | Matching | 100.00% | 72 |
| `cBXAudio::SetPreset(int)` | Matching | 100.00% | 808 |
| `cBXAudio::SetRailSurface(int)` | Matching | 100.00% | 8 |
| `cBXAudio::SndRand` | Matching | 100.00% | 32 |
| `cBXAudio::StopAllRiderSounds` | Matching | 100.00% | 232 |
| `cBXAudio::Surface(cBoarder *)` | Matching | 100.00% | 144 |
| `cBXAudio::TurboUseCheck(cMonitorInstance *)` | Matching | 100.00% | 80 |
| `cBXAudio::Tweak(cBoarder *)` | Matching | 100.00% | 680 |
| `cBXAudio::Unknown_2` | Matching | 100.00% | 8 |
| `cBXAudio::UpdateDuck` | Matching | 100.00% | 504 |
| `cBXAudio::WipeoutHit(cBoarder *)` | Matching | 100.00% | 984 |
| `cBXAudio::WipeoutSlideEnd(cBoarder *)` | Matching | 100.00% | 72 |
| `cBXAudio::WipeoutSlideStart(cWipeOutMotion *)` | Matching | 100.00% | 976 |
| `cBXAudio::Wipeout(cBoarder *, float)` | Matching | 100.00% | 304 |
| `cBXAudio::WorldSound(tInstanceRecord *, int)` | Matching | 100.00% | 816 |
| `tAudioUnknown50::~tAudioUnknown50(void)` | Matching | 100.00% | 80 |
| `cBXAudio::~cBXAudio(void)` | Matching | 100.00% | 344 |
| `global constructors keyed to SSXAUDIO_Init(int)` | Matching | 100.00% | 168 |
| `cBXAudio::cBXAudio(int, int, eSOUNDDEF_MODE)` | Matching | 100.00% | 664 |
| `cBXAudio type_info function` | Matching | 100.00% | 80 |
| `cBXAudio::func_0020EE58(int, float)` | Matching | 100.00% | 776 |
| `cBXAudio::func_0020F160(int)` | Matching | 100.00% | 720 |
| `cBXAudio::func_0020F430` | Matching | 100.00% | 208 |
| `cBXAudio::func_0020F500` | Matching | 100.00% | 16 |
| `cBXAudio::func_0020F510` | Matching | 100.00% | 32 |
| `cBXAudio::func_0020F530` | Matching | 100.00% | 72 |
| `cBXAudio::func_0020F578` | Matching | 100.00% | 184 |
| `cBXAudio::func_00210C38` | Matching | 100.00% | 1120 |
| `cBXAudio::func_002116D8` | Matching | 100.00% | 648 |
| `cBXAudio::func_00211960` | Matching | 100.00% | 440 |
| `cBXAudio::func_00211B18` | Matching | 100.00% | 64 |
| `cBXAudio::func_00211B58` | Matching | 100.00% | 600 |
| `cBXAudio::func_00212210(float)` | Matching | 100.00% | 96 |
| `cBXAudio::func_00212270(int)` | Matching | 100.00% | 8 |
| `cBXAudio::func_00212278(int)` | Matching | 100.00% | 8 |
| `cBXAudio::func_002122C8` | Matching | 100.00% | 24 |
| `cBXAudio::func_002122E0` | Matching | 100.00% | 24 |
| `func_002122F8()` | Matching | 100.00% | 8 |
| `cBXAudio::func_00212300` | Matching | 100.00% | 72 |
| `cBXAudio::func_00212348` | Matching | 100.00% | 48 |
| `cBXAudio::func_00212378` | Matching | 100.00% | 16 |
| `cBXAudio::func_00212388` | Matching | 100.00% | 48 |
| `func_002123B8()` | Matching | 100.00% | 8 |
| `func_002123C0()` | Matching | 100.00% | 8 |
| `cBXAudio::func_002123C8` | Matching | 100.00% | 48 |
| `cBXAudio::func_002123F8` | Matching | 100.00% | 48 |
| `cBXAudio::func_00212428` | Matching | 100.00% | 600 |
| `cBXAudio::func_00212680` | Matching | 100.00% | 600 |
| `cBXAudio::func_002128D8` | Matching | 100.00% | 136 |
| `cBXAudio::func_00212960` | Matching | 100.00% | 152 |
| `cBXAudio::func_002129F8(int)` | Matching | 100.00% | 1184 |
| `cBXAudio::func_00212E98(int)` | Matching | 100.00% | 2648 |
| `cBXAudio::func_002138F0` | Matching | 100.00% | 584 |
| `cBXAudio::func_00213B38` | Matching | 100.00% | 552 |
| `cBXAudio::func_00213D60` | Matching | 100.00% | 552 |
| `cBXAudio::func_00213F88` | Matching | 100.00% | 584 |
| `cBXAudio::func_002141D0` | Matching | 100.00% | 600 |
| `cBXAudio::func_00214428` | Matching | 100.00% | 552 |
| `cBXAudio::func_00214650` | Matching | 100.00% | 552 |
| `cBXAudio::func_00214878` | Matching | 100.00% | 80 |
| `cBXAudio::func_002148C8` | Matching | 100.00% | 72 |
| `cBXAudio::func_00214910(int)` | Matching | 100.00% | 1024 |
| `cBXAudio::func_00214D10(int)` | Matching | 100.00% | 104 |
| `cBXAudio::func_00214D78` | Matching | 100.00% | 88 |
| `cBXAudio::func_00214DD0` | Matching | 100.00% | 48 |
| `cBXAudio::func_00214E00` | Matching | 100.00% | 8 |
| `cBXAudio::func_00214E08` | Matching | 100.00% | 88 |
| `cBXAudio::func_00214E60(int)` | Matching | 100.00% | 872 |
| `cBXAudio::func_002151C8` | Matching | 100.00% | 88 |
| `cBXAudio::func_00215220` | Matching | 100.00% | 104 |
| `cBXAudio::func_00215288` | Matching | 100.00% | 232 |
| `cBXAudio::func_00215370(int)` | Matching | 100.00% | 136 |
| `cBXAudio::func_00215458` | Matching | 100.00% | 48 |
| `cBXAudio::func_00215F18(cBoarder *, cBoarder *)` | Matching | 100.00% | 984 |
| `cBXAudio::func_002162F0(cBoarder *)` | Matching | 100.00% | 728 |
| `cBXAudio::func_002168F8(tInstanceRecord *)` | Matching | 100.00% | 56 |
| `cBXAudio::func_00216930` | Matching | 100.00% | 48 |
| `cBXAudio::func_00216C50(cBoarder *, tInstanceRecord *)` | Matching | 100.00% | 264 |
| `cBXAudio::func_00216D58(cBoarder *)` | Matching | 100.00% | 1952 |
| `cBXAudio::func_002174F8(cBoarder *, int)` | Matching | 100.00% | 2136 |
| `cBXAudio::func_00218318(cBoarder *)` | Matching | 100.00% | 16 |
| `cBXAudio::func_00218B68(cBoarder *)` | Matching | 100.00% | 16 |
| `cBXAudio::func_00218E20(cBoarder *)` | Matching | 100.00% | 8 |
| `cBXAudio::func_00218E28(cBoarder *)` | Matching | 100.00% | 136 |
| `cBXAudio::func_00218EB0(cBoarder *)` | Matching | 100.00% | 576 |
| `cBXAudio::func_002190F0` | Matching | 100.00% | 200 |
| `cBXAudio::func_002191B8` | Matching | 100.00% | 8 |
| `cBXAudio::func_002191C0(cBoarder *)` | Matching | 100.00% | 152 |
| `cBXAudio::func_002192A8(cBoarder *, int)` | Matching | 100.00% | 1208 |
| `cBXAudio::func_00219760(cBoarder *)` | Matching | 100.00% | 120 |
| `cBXAudio::func_002197D8(cBoarder *)` | Matching | 100.00% | 624 |
| `cBXAudio::func_00219D70(float)` | Matching | 100.00% | 592 |
| `cBXAudio::func_00219FC0(float)` | Matching | 100.00% | 592 |
| `cBXAudio::func_0021A210` | Matching | 100.00% | 600 |
| `cBXAudio::func_0021A468` | Matching | 100.00% | 48 |
| `cBXAudio::func_0021A498(char *)` | Matching | 100.00% | 176 |
| `cBXAudio::func_0021A548(int)` | Matching | 100.00% | 248 |
| `cBXAudio::func_0021A640(char *)` | Matching | 100.00% | 104 |
| `func_0021A6A8(cBoarder*)` | Matching | 100.00% | 72 |
| `func_0021A6F0(cBoarder*)` | Matching | 100.00% | 32 |
| `func_0021A710(cBoarder*)` | Matching | 100.00% | 48 |
| `func_0021A740(cBoarder*)` | Matching | 100.00% | 72 |
| `func_0021A788(cBoarder*)` | Matching | 100.00% | 64 |
| `func_0021A7C8(tAudioUnknown50 *, FileParser *, char const *, char const *)` | Matching | 100.00% | 1736 |
| `cBXAudio::func_0021BC68` | Matching | 100.00% | 32 |
| `cBXAudio::func_0021BC88` | Matching | 100.00% | 32 |
| `cBXAudio::func_0021C0A0(cBoarder *, int *, int)` | Matching | 100.00% | 680 |
| `cBXAudio::func_0021C348(int *)` | Matching | 100.00% | 40 |
| `cBXAudio::func_0021C370(cMonitorInstance *)` | Matching | 100.00% | 352 |
| `cBXAudio::func_0021C4D0` | Matching | 100.00% | 64 |
| `cBXAudio::func_0021C510(char const *)` | Matching | 100.00% | 224 |
| `cBXAudio::func_0021C5F0(int, int, int)` | Matching | 100.00% | 32 |
| `cBXAudio::func_0021C610(cBoarder *)` | Matching | 100.00% | 176 |
| `cBXAudio::func_0021C6C0` | Matching | 100.00% | 16 |
| `cBXAudio::func_0021C6D0` | Matching | 100.00% | 312 |
| `cBXAudio::func_0021C808` | Matching | 100.00% | 96 |
| `cBXAudio::func_0021C868` | Matching | 100.00% | 64 |
| `cBXAudio::func_0021C8A8` | Matching | 100.00% | 64 |
| `cBXAudio::func_0021C8E8` | Matching | 100.00% | 64 |
| `cBXAudio::func_0021C928` | Matching | 100.00% | 8 |
| `cBXAudio::func_0021C930` | Matching | 100.00% | 48 |
| `cBXAudio::func_0021C960` | Matching | 100.00% | 72 |
| `cBXAudio::func_0021C9A8` | Matching | 100.00% | 120 |
| `cBXAudio::func_0021CA20(FileParser *, char const *, char const *)` | Matching | 100.00% | 1112 |
| `cBXAudio::func_0021CE78(char const *)` | Matching | 100.00% | 192 |
| `cBXAudio::func_0021CF38` | Matching | 100.00% | 104 |
| `cBXAudio::func_0021CFA0(int)` | Matching | 100.00% | 128 |
| `cBXAudio::func_0021D020` | Matching | 100.00% | 8 |
| `cBXAudio::func_0021D028` | Matching | 100.00% | 80 |
| `cBXAudio::func_0021D078` | Matching | 100.00% | 56 |
| `cBXAudio::func_0021D0B0(int)` | Matching | 100.00% | 16 |
| `cBXAudio::func_0021D0C0` | Matching | 100.00% | 1288 |
| `cBXAudio::func_0021D5C8` | Matching | 100.00% | 72 |
| `cBXAudio::func_0021D610(int, float)` | Matching | 100.00% | 112 |
| `cBXAudio::func_0021D680(cBoarder *)` | Matching | 100.00% | 816 |
| `cBXAudio::func_0021D9B0(cBoarder *)` | Matching | 100.00% | 816 |
| `cBXAudio::func_0021DCE0(cBoarder *)` | Matching | 100.00% | 224 |
| `cBXAudio::func_0021DDC0` | Matching | 100.00% | 552 |
| `cBXAudio::func_0021DFE8` | Matching | 100.00% | 608 |
| `cBXAudio::func_0021E248` | Matching | 100.00% | 592 |
| `cBXAudio::func_0021E4F0` | Matching | 100.00% | 48 |
| `cBXAudio::func_0021E520` | Matching | 100.00% | 8 |
| `cBXAudio::func_0021E528(cBoarder *)` | Matching | 100.00% | 112 |
| `cBXAudio::func_0021E640` | Matching | 100.00% | 8 |
| `cBXAudio::func_0021E648(int)` | Matching | 100.00% | 8 |
| `cBXAudio::func_0021E650(int)` | Matching | 100.00% | 16 |
| `cBXAudio::func_0021E660` | Matching | 100.00% | 16 |
| `cBXAudio::func_0021E688` | Matching | 100.00% | 8 |
| `cBXAudio::func_0021E690` | Matching | 100.00% | 32 |
| `cBXAudio::func_0021E6B0` | Matching | 100.00% | 8 |
| `cBXAudio::func_0021E6B8` | Matching | 100.00% | 8 |
| `cBXAudio::func_0021E6E0(int)` | Matching | 100.00% | 8 |
| `cBankMonitorInstance::func_0021E7E0(int)` | Matching | 100.00% | 64 |
| `func_0021E820(void*)` | Matching | 100.00% | 64 |
| `func_0021E860(void*)` | Matching | 100.00% | 64 |
| `func_0021AE90(tAudioUnknown50 *, cBoarder *, int *, int *)` | Partial | 99.32% | 1448 |
| `cBXAudio::func_0021B828` | Partial | 98.10% | 1080 |
| `cBXAudio::func_00211098` | Partial | 97.89% | 1600 |

### `sound/controller`

9 matching, 0 partial, 0 not started (9 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cController::BANKMONITOR_Update(float)` | Matching | 100.00% | 120 |
| `cController::MONITOR_Update` | Matching | 100.00% | 96 |
| `cController::Update(float)` | Matching | 100.00% | 104 |
| `cMonitorInstance::Update(cController *)` | Matching | 100.00% | 200 |
| `cBankMonitorInstance::Update(cController *, float)` | Matching | 100.00% | 224 |
| `cController::~cController(void)` | Matching | 100.00% | 24 |
| `global constructors keyed to cController::cController(int, int, eSOUNDDEF_MODE)` | Matching | 100.00% | 128 |
| `cController::cController(int, int, eSOUNDDEF_MODE)` | Matching | 100.00% | 56 |
| `cController type_info function` | Matching | 100.00% | 80 |

### `sound/crowdsys`

45 matching, 0 partial, 0 not started (45 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cCrowdSys::BANKMONITOR_DestroyAll` | Matching | 100.00% | 40 |
| `cCrowdSys::BANKMONITOR_DestroyAll(void (cController::*)(cBankMonitorInstance *, float))` | Matching | 100.00% | 40 |
| `cCrowdSys::CROWD_GetData(int)` | Matching | 100.00% | 24 |
| `cCrowdSys::CROWD_Init(char const *, char const *, int, int)` | Matching | 100.00% | 496 |
| `cCrowdSys::CROWD_Open` | Matching | 100.00% | 440 |
| `cCrowdSys::CROWD_Play(int)` | Matching | 100.00% | 144 |
| `cCrowdSys::CROWD_ReadSection(FileParser &)` | Matching | 100.00% | 664 |
| `cCrowdSys::CROWD_SplitHandle(int, int *, int *)` | Matching | 100.00% | 24 |
| `cCrowdSys::CROWD_Stop(int, float)` | Matching | 100.00% | 104 |
| `cCrowdSys::CROWD_Update` | Matching | 100.00% | 96 |
| `tCrowdFileList::GetRandom` | Matching | 100.00% | 88 |
| `tCrowdFileList::Load(char const *, int)` | Matching | 100.00% | 104 |
| `tCrowdFileList::Purge` | Matching | 100.00% | 128 |
| `tCrowdFileList::~tCrowdFileList(void)` | Matching | 100.00% | 80 |
| `tCrowdInstance::~tCrowdInstance(void)` | Matching | 100.00% | 88 |
| `tCrowdLevelData::~tCrowdLevelData(void)` | Matching | 100.00% | 112 |
| `cCrowdSys::~cCrowdSys(void)` | Matching | 100.00% | 136 |
| `global constructors keyed to tCrowdFileList::tCrowdFileList(void)` | Matching | 100.00% | 128 |
| `tCrowdFileList::tCrowdFileList(void)` | Matching | 100.00% | 56 |
| `tCrowdInstance::tCrowdInstance(void)` | Matching | 100.00% | 232 |
| `cCrowdSys::cCrowdSys(int, int, eSOUNDDEF_MODE)` | Matching | 100.00% | 144 |
| `cCrowdSys type_info function` | Matching | 100.00% | 80 |
| `tCrowdInstance::func_0021EFB0` | Matching | 100.00% | 3256 |
| `tCrowdInstance::func_0021FC68(int, int)` | Matching | 100.00% | 48 |
| `tCrowdInstance::func_0021FC98(cSndPlayOpts &, int)` | Matching | 100.00% | 1376 |
| `tCrowdInstance::func_002201F8(int, float)` | Matching | 100.00% | 320 |
| `tCrowdInstance::func_00220338(float)` | Matching | 100.00% | 112 |
| `tCrowdInstance::func_002203A8(int)` | Matching | 100.00% | 400 |
| `tCrowdInstance::func_00220538(int)` | Matching | 100.00% | 400 |
| `tCrowdInstance::func_002206C8` | Matching | 100.00% | 24 |
| `tCrowdInstance::func_002206E0` | Matching | 100.00% | 64 |
| `tCrowdInstance::func_00220720` | Matching | 100.00% | 104 |
| `tCrowdInstance::func_00220788(cBankMonitorInstance *, float)` | Matching | 100.00% | 200 |
| `cCrowdSys::func_00220BB8` | Matching | 100.00% | 304 |
| `cCrowdSys::func_00221000(int, int)` | Matching | 100.00% | 104 |
| `cCrowdSys::func_00221068(int, int)` | Matching | 100.00% | 32 |
| `cCrowdSys::func_00221088(int, int)` | Matching | 100.00% | 32 |
| `cCrowdSys::func_002210A8(int)` | Matching | 100.00% | 32 |
| `cCrowdSys::func_002210C8(int)` | Matching | 100.00% | 32 |
| `cCrowdSys::func_00221330` | Matching | 100.00% | 152 |
| `cCrowdSys::func_002213F0(cBankMonitorInstance *, float)` | Matching | 100.00% | 8 |
| `cCrowdSys::func_002213F8(int)` | Matching | 100.00% | 48 |
| `func_002215A8(cBankMonitorInstance*, int)` | Matching | 100.00% | 64 |
| `func_002215E8(void*)` | Matching (inline copy) | 100.00% | 64 |
| `func_00221628(void*)` | Matching (inline copy) | 100.00% | 64 |

### `sound/fileparser`

20 matching, 0 partial, 0 not started (20 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `FileParser::AssignFloat(char const *, float *)` | Matching | 100.00% | 104 |
| `FileParser::AssignInt(char const *, int *)` | Matching | 100.00% | 104 |
| `FileParser::AssignString(char const *, char *)` | Matching | 100.00% | 120 |
| `FileParser::ExpectToken(char const *)` | Matching | 100.00% | 168 |
| `FileParser::FindEOL` | Matching | 100.00% | 120 |
| `FileParser::FindNextSection` | Matching | 100.00% | 240 |
| `FileParser::FindPartialSection(char const *)` | Matching | 100.00% | 136 |
| `FileParser::FindSection(char const *)` | Matching | 100.00% | 112 |
| `FileParser::GetChar` | Matching | 100.00% | 24 |
| `FileParser::GetFloat` | Matching | 100.00% | 72 |
| `FileParser::GetInt` | Matching | 100.00% | 72 |
| `FileParser::GetName` | Matching | 100.00% | 200 |
| `FileParser::GetString` | Matching | 100.00% | 168 |
| `FileParser::IsEOF` | Matching | 100.00% | 104 |
| `FileParser::SkipComment` | Matching | 100.00% | 88 |
| `FileParser::SkipSectionNames` | Matching | 100.00% | 112 |
| `FileParser::SkipSpace` | Matching | 100.00% | 208 |
| `FileParser::~FileParser(void)` | Matching | 100.00% | 80 |
| `FileParser::FileParser(char const *, int)` | Matching | 100.00% | 288 |
| `func_00222040(void*)` | Matching (inline copy) | 100.00% | 64 |

### `sound/icepick/worldsound`

13 matching, 0 partial, 0 not started (13 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cWorldSound::AddInstanceToGrid(tInstanceAudio *)` | Matching | 100.00% | 568 |
| `cWorldSound::CalcAudioVolumeBox(tAudioVolume *, t3Vector &, t3Vector &)` | Matching | 100.00% | 840 |
| `cWorldSound::CalcInstAudioBoundingBox(tInstanceAudio *, t3Vector &, t3Vector &)` | Matching | 100.00% | 544 |
| `cWorldSound::CreateAudioGrid` | Matching | 100.00% | 968 |
| `cWorldSound::InitWorldAudioFile(char const *)` | Matching | 100.00% | 112 |
| `cWorldSound::PurgeWorldAudioFile` | Matching | 100.00% | 104 |
| `cWorldSound::ResolveAudioFile` | Matching | 100.00% | 232 |
| `cWorldSound::~cWorldSound(void)` | Matching | 100.00% | 80 |
| `global constructors keyed to cWorldSound::cWorldSound(bool)` | Matching | 100.00% | 128 |
| `cWorldSound::cWorldSound(bool)` | Matching | 100.00% | 88 |
| `func_0022B2C0(t3Vector const &, t3Vector const &)` | Matching | 100.00% | 48 |
| `func_0022B2F0(void*)` | Matching (inline copy) | 100.00% | 64 |
| `func_0022B330(void*)` | Matching (inline copy) | 100.00% | 64 |

### `sound/icepick/worldtrigger`

5 matching, 0 partial, 0 not started (5 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cWorldSound::CalculateVolume(float, float)` | Matching | 100.00% | 296 |
| `cWorldSound::TriggerWorldAudio(t4Vector const &, int)` | Matching | 100.00% | 1928 |
| `global constructors keyed to cWorldSound::TriggerWorldAudio(t4Vector const &, int)` | Matching | 100.00% | 128 |
| `func_0022BAF8(void *, int, int &, int &, int &, int &)` | Matching | 100.00% | 328 |
| `func_0022BDE8(t3Vector const &, t3Vector const &)` | Matching | 100.00% | 48 |

### `sound/icepick/worldtriggermanager`

35 matching, 0 partial, 0 not started (35 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cWorldTriggerManager::AddHitObject(int)` | Matching | 100.00% | 104 |
| `cWorldTriggerManager::AfterCollisionTrigger(int)` | Matching | 100.00% | 48 |
| `cWorldTriggerInstance::CrowdTrigger(int)` | Matching | 100.00% | 16 |
| `cWorldTriggerManager::GetFreeInstance` | Matching | 100.00% | 48 |
| `cWorldTriggerManager::GetTriggerInstance(int, int, int)` | Matching | 100.00% | 168 |
| `cWorldTriggerManager::HandleCollision(int, int, cBoarder const *, int)` | Matching | 100.00% | 928 |
| `cWorldTriggerManager::HandleTrigger(int, int, int, int, float, bool, t3Vector)` | Matching | 100.00% | 272 |
| `cWorldTriggerManager::HasAfterCollisionTrigger(int)` | Matching | 100.00% | 136 |
| `cWorldTriggerManager::LoadChantBanks(char const *)` | Matching | 100.00% | 1240 |
| `cWorldTriggerManager::MonitorTriggers(bool, bool)` | Matching | 100.00% | 32 |
| `cWorldTriggerManager::ObjectHit(int)` | Matching | 100.00% | 96 |
| `cWorldTriggerManager::PlayingTriggerInstance(int, int, cWorldTriggerInstance *)` | Matching | 100.00% | 88 |
| `cWorldTriggerManager::ResetStates` | Matching | 100.00% | 40 |
| `cWorldTriggerManager::Reset` | Matching | 100.00% | 40 |
| `cWorldTriggerInstance::Reset` | Matching | 100.00% | 24 |
| `cWorldTriggerInstance::SameTriggerInstance(int, int, int)` | Matching | 100.00% | 48 |
| `cWorldTriggerManager::StopAllTriggers` | Matching | 100.00% | 120 |
| `cWorldTriggerManager::StopTrigger(int)` | Matching | 100.00% | 136 |
| `cWorldTriggerInstance::Stop` | Matching | 100.00% | 112 |
| `cWorldTriggerManager::SwapTriggerPlaying(int)` | Matching | 100.00% | 80 |
| `cWorldTriggerManager::SwapTrigger(int)` | Matching | 100.00% | 104 |
| `cWorldTriggerManager::TriggerToPatch(int, int &, int &, int)` | Matching | 100.00% | 912 |
| `cWorldTriggerInstance::TriggerToPatch(int, int &, int &, int)` | Matching | 100.00% | 40 |
| `cWorldTriggerManager::Update` | Matching | 100.00% | 152 |
| `cWorldTriggerInstance::Update` | Matching | 100.00% | 1600 |
| `WORLDTRIGGERMANAGER_DeInit()` | Matching | 100.00% | 56 |
| `WORLDTRIGGERMANAGER_Init()` | Matching | 100.00% | 112 |
| `cWorldTriggerManager::~cWorldTriggerManager(void)` | Matching | 100.00% | 32 |
| `cWorldTriggerInstance::~cWorldTriggerInstance(void)` | Matching | 100.00% | 32 |
| `global constructors keyed to WORLDTRIGGERMANAGER_Init(void)` | Matching | 100.00% | 128 |
| `cWorldTriggerManager::cWorldTriggerManager(void)` | Matching | 100.00% | 208 |
| `cWorldTriggerInstance::cWorldTriggerInstance(void)` | Matching | 100.00% | 80 |
| `cWorldTriggerInstance::func_0022C648(int, int &)` | Matching | 100.00% | 2616 |
| `cWorldTriggerManager::func_0022E3F0(int)` | Matching | 100.00% | 16 |
| `func_0022E4A0(void*)` | Matching | 100.00% | 64 |

### `sound/midisys`

8 matching, 0 partial, 0 not started (8 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cMidiSys::MIDI_Open(int, char *)` | Matching | 100.00% | 504 |
| `cMidiSys::MIDI_Play` | Matching | 100.00% | 1088 |
| `cMidiSys::~cMidiSys(void)` | Matching | 100.00% | 96 |
| `global constructors keyed to cMidiSys::cMidiSys(int, eSOUNDDEF_MODE)` | Matching | 100.00% | 128 |
| `cMidiSys::cMidiSys(int, eSOUNDDEF_MODE)` | Matching | 100.00% | 128 |
| `cMidiSys type_info function` | Matching | 100.00% | 80 |
| `cMidiSys::func_00222798(cMonitorInstance *)` | Matching | 100.00% | 240 |
| `func_00222958(void*)` | Matching (inline copy) | 100.00% | 64 |

### `sound/monitor`

24 matching, 0 partial, 0 not started (24 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cMonitorInstance::CountReset(int)` | Matching | 100.00% | 16 |
| `cMonitorInstance::Create(int, int (cController::*)(cMonitorInstance *), void *, int, int, int, int)` | Matching | 100.00% | 168 |
| `cMonitorInstance::Disable` | Matching | 100.00% | 8 |
| `cMonitorInstance::Enable` | Matching | 100.00% | 16 |
| `cMonitorInstance::IsFree` | Matching | 100.00% | 16 |
| `MONITOR_Callback()` | Matching | 100.00% | 48 |
| `cMonitor::MONITOR_Counter` | Matching | 100.00% | 16 |
| `cMonitor::MONITOR_Create(int, int (cController::*)(cMonitorInstance *), void *, int, int, int, int)` | Matching | 100.00% | 216 |
| `cMonitor::MONITOR_Delta` | Matching | 100.00% | 48 |
| `cMonitor::MONITOR_DestroyAll` | Matching | 100.00% | 64 |
| `cMonitor::MONITOR_DestroyAll(int (cController::*)(cMonitorInstance *))` | Matching | 100.00% | 168 |
| `cMonitor::MONITOR_Destroy(int)` | Matching | 100.00% | 24 |
| `cMonitor::MONITOR_GetFreeInstance(int)` | Matching | 100.00% | 112 |
| `cMonitor::MONITOR_Pause` | Matching | 100.00% | 16 |
| `cMonitor::MONITOR_Paused` | Matching | 100.00% | 8 |
| `cMonitor::MONITOR_Resume` | Matching | 100.00% | 8 |
| `cMonitor::MONITOR_Update` | Matching | 100.00% | 32 |
| `cMonitorInstance::Reset` | Matching | 100.00% | 48 |
| `cMonitorInstance::~cMonitorInstance(void)` | Matching | 100.00% | 32 |
| `cMonitor::~cMonitor(void)` | Matching | 100.00% | 144 |
| `cMonitorInstance::cMonitorInstance(void)` | Matching | 100.00% | 24 |
| `cMonitor::cMonitor(eSOUNDDEF_MODE)` | Matching | 100.00% | 144 |
| `cMonitor type_info function` | Matching | 100.00% | 80 |
| `func_00222F48(void*)` | Matching (inline copy) | 100.00% | 64 |

### `sound/musicsys`

108 matching, 0 partial, 0 not started (108 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cMusicStream::ApplyDelay(cMusicSys *)` | Matching | 100.00% | 72 |
| `cMusicStream::FadeOut(float)` | Matching | 100.00% | 104 |
| `cMusicStream::GetBarLength` | Matching | 100.00% | 64 |
| `cMusicStream::GetBeatLength` | Matching | 100.00% | 32 |
| `cMusicStream::GetCurrentBeat` | Matching | 100.00% | 72 |
| `cMusicStream::GetCurrentTime` | Matching | 100.00% | 72 |
| `cMusicStream::GetHandle` | Matching | 100.00% | 56 |
| `cMusicStream::GetRandomBank` | Matching | 100.00% | 80 |
| `cMusicStream::GetRequestStatus(SNDREQUESTSTATUS *)` | Matching | 100.00% | 56 |
| `cMusicStream::GetStatus(SNDSTREAMSTATUS *)` | Matching | 100.00% | 48 |
| `cMusicStream::GetTimeRemaining` | Matching | 100.00% | 32 |
| `cMusicStream::GetTimeToEnd` | Matching | 100.00% | 88 |
| `cMusicStream::GetTimeToNextBeat` | Matching | 100.00% | 96 |
| `cMusicStream::IsLoopBankBusy(cBankManager *)` | Matching | 100.00% | 144 |
| `cMusicSys::MUSIC_BeatCallback(cMonitorInstance *)` | Matching | 100.00% | 40 |
| `cMusicSys::MUSIC_BeatMonitorCallback(cMonitorInstance *)` | Matching | 100.00% | 120 |
| `cMusicSys::MUSIC_ClearBeatMonitor` | Matching | 100.00% | 16 |
| `cMusicSys::MUSIC_Current` | Matching | 100.00% | 8 |
| `cMusicSys::MUSIC_FadeVolumeCallback(cMonitorInstance *)` | Matching | 100.00% | 144 |
| `cMusicSys::MUSIC_FadeVolume(signed char, float)` | Matching | 100.00% | 144 |
| `cMusicSys::MUSIC_GetCurrentSongNum` | Matching | 100.00% | 8 |
| `cMusicSys::MUSIC_GetNumSongs` | Matching | 100.00% | 8 |
| `cMusicSys::MUSIC_GetStreamHandle` | Matching | 100.00% | 48 |
| `cMusicSys::MUSIC_LoadLoopBank` | Matching | 100.00% | 168 |
| `cMusicSys::MUSIC_LoopBankFreeCallback(cMonitorInstance *)` | Matching | 100.00% | 192 |
| `cMusicSys::MUSIC_Play(char const *, int, float *)` | Matching | 100.00% | 552 |
| `cMusicSys::MUSIC_QueueBeat(cMusicStream *)` | Matching | 100.00% | 208 |
| `cMusicSys::MUSIC_SongName` | Matching | 100.00% | 24 |
| `cMusicSys::MUSIC_StartBeatMonitor(int)` | Matching | 100.00% | 112 |
| `cMusicSys::MUSIC_Start(char const *, int)` | Matching | 100.00% | 432 |
| `cMusicSys::MUSIC_StopBeatMonitor(int)` | Matching | 100.00% | 120 |
| `cMusicSys::MUSIC_Stop` | Matching | 100.00% | 152 |
| `cMusicStream::~cMusicStream(void)` | Matching | 100.00% | 128 |
| `cMusicSys::~cMusicSys(void)` | Matching | 100.00% | 104 |
| `global constructors keyed to func_00222F88(char *, ...)` | Matching | 100.00% | 128 |
| `cMusicStream::cMusicStream(char const *, char const *, cMonitor *, signed char, float *, int)` | Matching | 100.00% | 1544 |
| `cMusicSys::cMusicSys(int, int, eSOUNDDEF_MODE)` | Matching | 100.00% | 504 |
| `cMusicSys type_info function` | Matching | 100.00% | 80 |
| `func_00222F88(char*, ...)` | Matching | 100.00% | 40 |
| `func_00222FB0()` | Matching | 100.00% | 56 |
| `func_00222FE8(int, const char*)` | Matching | 100.00% | 176 |
| `func_00223098(const char*)` | Matching | 100.00% | 144 |
| `func_00223128()` | Matching | 100.00% | 48 |
| `func_00223158()` | Matching | 100.00% | 80 |
| `func_002231A8(int, int)` | Matching | 100.00% | 48 |
| `func_002231D8(const char*, SNDPLAYOPTS*, int, int, void*, int)` | Matching | 100.00% | 536 |
| `func_002233F0(int)` | Matching | 100.00% | 48 |
| `func_00223420(int)` | Matching | 100.00% | 48 |
| `func_00223450(int)` | Matching | 100.00% | 144 |
| `func_002234E0(int)` | Matching | 100.00% | 192 |
| `func_002235A0(int)` | Matching | 100.00% | 168 |
| `func_00223648(int (*)(void), void (*)(void), void (*)(void))` | Matching | 100.00% | 200 |
| `func_00223710()` | Matching | 100.00% | 112 |
| `func_00223780(int, int *, int *)` | Matching | 100.00% | 464 |
| `func_00223A90(int, int)` | Matching | 100.00% | 48 |
| `func_00223AC0(int, int, int)` | Matching | 100.00% | 176 |
| `func_00223B70(int, int)` | Matching | 100.00% | 8 |
| `func_00223B78(int, signed char)` | Matching | 100.00% | 200 |
| `func_00223C40(int)` | Matching | 100.00% | 104 |
| `func_00223CA8(char const *, char const *, cMonitor *, signed char, float *, int)` | Matching | 100.00% | 184 |
| `cMusicStream::func_002243E8` | Matching | 100.00% | 56 |
| `cMusicStream::func_00224420` | Matching | 100.00% | 56 |
| `cMusicStream::func_00224458(int)` | Matching | 100.00% | 24 |
| `cMusicStream::func_00224470(int)` | Matching | 100.00% | 24 |
| `cMusicStream::func_00224488(int)` | Matching | 100.00% | 8 |
| `cMusicStream::func_00224490(int)` | Matching | 100.00% | 8 |
| `cMusicStream::func_00224498` | Matching | 100.00% | 288 |
| `cMusicStream::func_002246A8(int, int)` | Matching | 100.00% | 192 |
| `cMusicStream::func_00224768` | Matching | 100.00% | 40 |
| `cMusicSys::func_00224CF8(char const *)` | Matching | 100.00% | 368 |
| `cMusicSys::func_00225240` | Matching | 100.00% | 32 |
| `cMusicSys::func_00225260` | Matching | 100.00% | 32 |
| `cMusicSys::func_00225318(int)` | Matching | 100.00% | 104 |
| `cMusicSys::func_00225380(int)` | Matching | 100.00% | 104 |
| `cMusicSys::func_002253E8(int)` | Matching | 100.00% | 32 |
| `cMusicSys::func_00225408(int)` | Matching | 100.00% | 32 |
| `cMusicSys::func_00225428(signed char)` | Matching | 100.00% | 32 |
| `cMusicSys::func_00225448(float)` | Matching | 100.00% | 32 |
| `cMusicSys::func_00225588` | Matching | 100.00% | 56 |
| `cMusicSys::func_002255C0(int)` | Matching | 100.00% | 88 |
| `cMusicSys::func_00225618` | Matching | 100.00% | 72 |
| `cMusicSys::func_00225660` | Matching | 100.00% | 64 |
| `cMusicSys::func_002256A0` | Matching | 100.00% | 32 |
| `cMusicSys::func_00225A90` | Matching | 100.00% | 56 |
| `cMusicSys::func_00225AC8` | Matching | 100.00% | 72 |
| `cMusicSys::func_00225B10` | Matching | 100.00% | 72 |
| `cMusicSys::func_00225B58` | Matching | 100.00% | 72 |
| `cMusicSys::func_00225BA0` | Matching | 100.00% | 72 |
| `cMusicSys::func_00225BE8` | Matching | 100.00% | 72 |
| `cMusicSys::func_00225C30` | Matching | 100.00% | 16 |
| `cMusicSys::func_00225C40(cBoarder *)` | Matching | 100.00% | 104 |
| `cMusicSys::func_00225CA8` | Matching | 100.00% | 56 |
| `cMusicSys::func_00225CE0` | Matching | 100.00% | 64 |
| `cMusicSys::func_00225D20(int)` | Matching | 100.00% | 96 |
| `cMusicSys::func_00225E00` | Matching | 100.00% | 8 |
| `cMusicSys::func_00225E08` | Matching | 100.00% | 8 |
| `cMusicSys::func_00225E10(int)` | Matching | 100.00% | 8 |
| `cMusicSys::func_00225E18` | Matching | 100.00% | 8 |
| `cMusicSys::func_00225E20` | Matching | 100.00% | 8 |
| `cMusicSys::func_00225E28` | Matching | 100.00% | 8 |
| `cMusicSys::func_00225E30` | Matching | 100.00% | 8 |
| `cMusicSys::func_00225E38` | Matching | 100.00% | 8 |
| `cMusicSys::func_00225E40` | Matching | 100.00% | 16 |
| `cMusicSys::func_00225E58` | Matching | 100.00% | 24 |
| `cMusicSys::func_00225E88` | Matching | 100.00% | 8 |
| `func_00225F20(void*)` | Matching (inline copy) | 100.00% | 64 |
| `func_00225F60(void*)` | Matching (inline copy) | 100.00% | 64 |
| `pathxSND_play` | Matching | 100.00% | 320 |

### `sound/ps2soundman`

17 matching, 0 partial, 0 not started (17 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cPS2SoundManager::AllocBlock` | Matching | 100.00% | 64 |
| `cPS2SoundManager::AllocSoundMem(int)` | Matching | 100.00% | 344 |
| `cSoundManager::Construct` | Matching | 100.00% | 88 |
| `cPS2SoundManager::DeallocSoundMem(int)` | Matching | 100.00% | 304 |
| `cPS2SoundManager::FreeBlock(tSoundBlock *)` | Matching | 100.00% | 80 |
| `cPS2SoundManager::Init(eSOUNDDEF_MODE)` | Matching | 100.00% | 296 |
| `cPS2SoundManager::RestoreSoundMemLoadLimits` | Matching | 100.00% | 48 |
| `cPS2SoundManager::SetMode(eSOUNDDEF_MODE)` | Matching | 100.00% | 440 |
| `cPS2SoundManager::SetSoundMemLoadLimits(int)` | Matching | 100.00% | 40 |
| `cPS2SoundManager::Shutdown` | Matching | 100.00% | 80 |
| `cPS2SoundManager::~cPS2SoundManager(void)` | Matching | 100.00% | 104 |
| `cPS2SoundManager::cPS2SoundManager(void)` | Matching | 100.00% | 48 |
| `cSoundManager type_info function` | Matching | 100.00% | 64 |
| `cPS2SoundManager type_info function` | Matching | 100.00% | 80 |
| `func_00225FA0` | Matching | 100.00% | 8 |
| `func_002267C8(void*)` | Matching (inline copy) | 100.00% | 64 |
| `func_00226808(void*)` | Matching (inline copy) | 100.00% | 64 |

### `sound/sndplayopts`

46 matching, 0 partial, 0 not started (46 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cSndPlayOpts::OPTS_Azimuth(unsigned short)` | Matching | 100.00% | 32 |
| `cSndPlayOpts::OPTS_Bend(signed char)` | Matching | 100.00% | 32 |
| `cSndPlayOpts::OPTS_Callback(void (cController::*)(cBankMonitorInstance *, float))` | Matching | 100.00% | 48 |
| `cSndPlayOpts::OPTS_CloseOnEnd(bool)` | Matching | 100.00% | 24 |
| `cSndPlayOpts::OPTS_Close` | Matching | 100.00% | 24 |
| `cSndPlayOpts::OPTS_Current` | Matching | 100.00% | 24 |
| `cSndPlayOpts::OPTS_DelayCount(int)` | Matching | 100.00% | 24 |
| `cSndPlayOpts::OPTS_DelayFeedback(int)` | Matching | 100.00% | 24 |
| `cSndPlayOpts::OPTS_DelayLevel(int)` | Matching | 100.00% | 24 |
| `cSndPlayOpts::OPTS_DelayTime(int)` | Matching | 100.00% | 24 |
| `cSndPlayOpts::OPTS_Elevation(short)` | Matching | 100.00% | 32 |
| `cSndPlayOpts::OPTS_ExternalVol(bool)` | Matching | 100.00% | 24 |
| `cSndPlayOpts::OPTS_GetAzimuth` | Matching | 100.00% | 32 |
| `cSndPlayOpts::OPTS_GetCallback` | Matching | 100.00% | 64 |
| `cSndPlayOpts::OPTS_GetCloseOnEnd` | Matching | 100.00% | 24 |
| `cSndPlayOpts::OPTS_GetDelay` | Matching | 100.00% | 24 |
| `cSndPlayOpts::OPTS_GetElevation` | Matching | 100.00% | 32 |
| `cSndPlayOpts::OPTS_GetExternalVol` | Matching | 100.00% | 24 |
| `cSndPlayOpts::OPTS_GetPos` | Matching | 100.00% | 24 |
| `cSndPlayOpts::OPTS_GetPtr` | Matching | 100.00% | 24 |
| `cSndPlayOpts::OPTS_GetRadius` | Matching | 100.00% | 24 |
| `cSndPlayOpts::OPTS_GetStaticPos` | Matching | 100.00% | 24 |
| `cSndPlayOpts::OPTS_GetVanish` | Matching | 100.00% | 24 |
| `cSndPlayOpts::OPTS_GetViewport` | Matching | 100.00% | 24 |
| `cSndPlayOpts::OPTS_GetVolControl` | Matching | 100.00% | 24 |
| `cSndPlayOpts::OPTS_GetVol` | Matching | 100.00% | 24 |
| `cSndPlayOpts::OPTS_Instance` | Matching | 100.00% | 16 |
| `cSndPlayOpts::OPTS_Key(signed char)` | Matching | 100.00% | 32 |
| `cSndPlayOpts::OPTS_LibDefault` | Matching | 100.00% | 24 |
| `cSndPlayOpts::OPTS_Open` | Matching | 100.00% | 440 |
| `cSndPlayOpts::OPTS_Position(void const *)` | Matching | 100.00% | 24 |
| `cSndPlayOpts::OPTS_Ptr(void *)` | Matching | 100.00% | 24 |
| `cSndPlayOpts::OPTS_Radius(float, float)` | Matching | 100.00% | 80 |
| `cSndPlayOpts::OPTS_Reset` | Matching | 100.00% | 432 |
| `cSndPlayOpts::OPTS_ScaleVol(float)` | Matching | 100.00% | 320 |
| `cSndPlayOpts::OPTS_ScaleVol(int)` | Matching | 100.00% | 352 |
| `cSndPlayOpts::OPTS_SetDefault` | Matching | 100.00% | 80 |
| `cSndPlayOpts::OPTS_StaticPos` | Matching | 100.00% | 32 |
| `cSndPlayOpts::OPTS_Velocity(signed char)` | Matching | 100.00% | 32 |
| `cSndPlayOpts::OPTS_Viewport(int)` | Matching | 100.00% | 24 |
| `cSndPlayOpts::OPTS_VolControl(float *)` | Matching | 100.00% | 24 |
| `cSndPlayOpts::OPTS_Vol(int)` | Matching | 100.00% | 144 |
| `cSndPlayOpts::~cSndPlayOpts(void)` | Matching | 100.00% | 280 |
| `cSndPlayOpts::cSndPlayOpts(eSOUNDDEF_MODE)` | Matching | 100.00% | 1144 |
| `cSndPlayOpts type_info function` | Matching | 100.00% | 80 |
| `func_00227920(void*)` | Matching (inline copy) | 100.00% | 64 |

### `sound/soundsys`

6 matching, 0 partial, 0 not started (6 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cSoundSys::GetSoundManager` | Matching | 100.00% | 8 |
| `cSoundSys::SetMode(eSOUNDDEF_MODE)` | Matching | 100.00% | 48 |
| `cSoundSys::~cSoundSys(void)` | Matching | 100.00% | 128 |
| `cSoundSys::cSoundSys(eSOUNDDEF_MODE)` | Matching | 100.00% | 104 |
| `cSoundSys type_info function` | Matching | 100.00% | 64 |
| `func_00227AC0(void*)` | Matching (inline copy) | 100.00% | 64 |

### `sound/speechsys`

35 matching, 0 partial, 0 not started (35 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cSpeechInstance::AddBank(char const *, void *)` | Matching | 100.00% | 88 |
| `cSpeechBank::IsBank(int)` | Matching | 100.00% | 16 |
| `cSpeechInstance::IsPlaying` | Matching | 100.00% | 40 |
| `cSpeechInstance::LoadConfig(int, char const *)` | Matching | 100.00% | 1016 |
| `LoadSpeechBank(const char*, void*)` | Matching | 100.00% | 232 |
| `cSpeechInstance::Purge` | Matching | 100.00% | 24 |
| `cSpeechSys::SPEECH_Init` | Matching | 100.00% | 168 |
| `cSpeechSys::~cSpeechSys(void)` | Matching | 100.00% | 88 |
| `cSpeechBank::~cSpeechBank(void)` | Matching | 100.00% | 104 |
| `cSpeechInstance::~cSpeechInstance(void)` | Matching | 100.00% | 376 |
| `global constructors keyed to LoadSpeechBank(char const *, void *)` | Matching | 100.00% | 128 |
| `cSpeechSys::cSpeechSys(int, int, eSOUNDDEF_MODE)` | Matching | 100.00% | 176 |
| `cSpeechBank::cSpeechBank(void)` | Matching | 100.00% | 32 |
| `cSpeechInstance::cSpeechInstance(int, int, char const *, float *, int)` | Matching | 100.00% | 184 |
| `cSpeechSys type_info function` | Matching | 100.00% | 80 |
| `cSpeechInstance::func_002282E0` | Matching | 100.00% | 144 |
| `cSpeechInstance::func_00228370(int)` | Matching | 100.00% | 56 |
| `cSpeechInstance::func_00228400(tSpeechSample *)` | Matching | 100.00% | 728 |
| `cSpeechInstance::func_002286D8(int)` | Matching | 100.00% | 8 |
| `cSpeechInstance::func_002286E0(int)` | Matching | 100.00% | 8 |
| `cSpeechSys::func_002288D8` | Matching | 100.00% | 128 |
| `cSpeechSys::func_00228958(int)` | Matching | 100.00% | 64 |
| `cSpeechSys::func_00228998` | Matching | 100.00% | 104 |
| `cSpeechSys::func_00228A00(int, int, char const *, float *, int)` | Matching | 100.00% | 192 |
| `cSpeechSys::func_00228AC0(int, char const *)` | Matching | 100.00% | 40 |
| `cSpeechSys::func_00228AE8(tSpeechSample *)` | Matching | 100.00% | 160 |
| `cSpeechSys::func_00228B88(int, int)` | Matching | 100.00% | 40 |
| `cSpeechSys::func_00228BB0(int, int)` | Matching | 100.00% | 40 |
| `cSpeechSys::func_00228BD8(int, t4vect *, void (*)(int), int, float)` | Matching | 100.00% | 168 |
| `cSpeechSys::func_00228C80(int)` | Matching | 100.00% | 144 |
| `cSpeechSys::func_00228D10(int)` | Matching | 100.00% | 192 |
| `cSpeechSys::func_00228DD0(int)` | Matching | 100.00% | 64 |
| `cSpeechSys::func_00228E10(int)` | Matching | 100.00% | 40 |
| `func_00228F08(void*)` | Matching | 100.00% | 64 |
| `func_00228F48(void*)` | Matching | 100.00% | 64 |

### `sound/streamsys`

56 matching, 0 partial, 0 not started (56 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cStreamInstance::GetCurrActiveSampleHandle` | Matching | 100.00% | 48 |
| `cStreamInstance::GetRequestLength` | Matching | 100.00% | 80 |
| `cStreamInstance::GetRequestStatus(SNDREQUESTSTATUS *, SNDSTREAMSTATUS *)` | Matching | 100.00% | 88 |
| `cStreamInstance::GetStatus(SNDSTREAMSTATUS *)` | Matching | 100.00% | 72 |
| `cStreamInstance::GetTimeRemaining` | Matching | 100.00% | 72 |
| `cStreamInstance::GetTime` | Matching | 100.00% | 72 |
| `cStreamInstance::IsBufferFilled(int)` | Matching | 100.00% | 56 |
| `cStreamInstance::IsCurrRequestedRead` | Matching | 100.00% | 48 |
| `cStreamInstance::Pause` | Matching | 100.00% | 48 |
| `cStreamInstance::Playing` | Matching | 100.00% | 48 |
| `cStreamInstance::Purge` | Matching | 100.00% | 8 |
| `cStreamInstance::Queue(int, char const *, int)` | Matching | 100.00% | 128 |
| `cStreamInstance::Queue(int, int, int)` | Matching | 100.00% | 120 |
| `cStreamInstance::ReleaseHold` | Matching | 100.00% | 40 |
| `cStreamInstance::ReleaseHold(int)` | Matching | 100.00% | 16 |
| `cStreamInstance::Requests` | Matching | 100.00% | 32 |
| `cStreamInstance::Resume` | Matching | 100.00% | 48 |
| `cStreamSys::STREAM_CreateInstance(int, int, int)` | Matching | 100.00% | 240 |
| `cStreamSys::STREAM_Create(int, float *, int, int)` | Matching | 100.00% | 560 |
| `cStreamSys::STREAM_Destroy(int)` | Matching | 100.00% | 88 |
| `cStreamSys::STREAM_GetCurrActiveSampleHandle(int)` | Matching | 100.00% | 64 |
| `cStreamSys::STREAM_GetHandle(int)` | Matching | 100.00% | 40 |
| `cStreamSys::STREAM_GetInstance(int)` | Matching | 100.00% | 24 |
| `cStreamSys::STREAM_IsBufferFilled(int, int)` | Matching | 100.00% | 64 |
| `cStreamSys::STREAM_IsCurrRequestedRead(int)` | Matching | 100.00% | 64 |
| `cStreamSys::STREAM_IsRequestedDequeued(int)` | Matching | 100.00% | 88 |
| `cStreamSys::STREAM_IsRequestedPlaying(int)` | Matching | 100.00% | 88 |
| `cStreamSys::STREAM_Pause` | Matching | 100.00% | 104 |
| `cStreamSys::STREAM_Playing(int)` | Matching | 100.00% | 64 |
| `cStreamSys::STREAM_Purge(int)` | Matching | 100.00% | 40 |
| `cStreamSys::STREAM_Queue(int, int, char const *, int)` | Matching | 100.00% | 72 |
| `cStreamSys::STREAM_Queue(int, int, int, int)` | Matching | 100.00% | 72 |
| `cStreamSys::STREAM_ReleaseHoldCallback(cMonitorInstance *)` | Matching | 100.00% | 40 |
| `cStreamSys::STREAM_ReleaseHold(int)` | Matching | 100.00% | 40 |
| `cStreamSys::STREAM_ReleaseHold(int, int)` | Matching | 100.00% | 40 |
| `cStreamSys::STREAM_RequestLength(int)` | Matching | 100.00% | 64 |
| `cStreamSys::STREAM_Requests(int)` | Matching | 100.00% | 64 |
| `cStreamSys::STREAM_Resume` | Matching | 100.00% | 104 |
| `cStreamSys::STREAM_SetBaseVolume(int, int)` | Matching | 100.00% | 40 |
| `cStreamSys::STREAM_SetBigFile(int, char const *)` | Matching | 100.00% | 40 |
| `cStreamSys::STREAM_SetVolControl(int, float *)` | Matching | 100.00% | 32 |
| `cStreamSys::STREAM_TimeRemaining(int)` | Matching | 100.00% | 64 |
| `cStreamSys::STREAM_Update` | Matching | 100.00% | 104 |
| `cStreamInstance::Set3DPosition(int, int)` | Matching | 100.00% | 80 |
| `cStreamInstance::SetBaseVolume(int)` | Matching | 100.00% | 8 |
| `cStreamInstance::SetBigFile(char const *)` | Matching | 100.00% | 96 |
| `cStreamInstance::SetPitch(int)` | Matching | 100.00% | 64 |
| `cStreamInstance::Update` | Matching | 100.00% | 176 |
| `cStreamSys::~cStreamSys(void)` | Matching | 100.00% | 176 |
| `cStreamInstance::~cStreamInstance(void)` | Matching | 100.00% | 128 |
| `cStreamSys::cStreamSys(int, int, eSOUNDDEF_MODE)` | Matching | 100.00% | 184 |
| `cStreamInstance::cStreamInstance(cSndPlayOpts *, int, int)` | Matching | 100.00% | 672 |
| `cStreamInstance::cStreamInstance(int)` | Matching | 100.00% | 24 |
| `cStreamSys type_info function` | Matching | 100.00% | 80 |
| `func_0022A348(void*)` | Matching | 100.00% | 64 |
| `func_0022A388(void*)` | Matching | 100.00% | 64 |

### `ui/hudoverlay` (descriptive)

18 matching, 2 partial, 1 not started (21 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cHUDOverlay::~cHUDOverlay(void)` | Matching | 100.00% | 24 |
| `global constructors keyed to cHUDOverlay::cHUDOverlay(void)` | Matching | 100.00% | 288 |
| `cHUDOverlay::cHUDOverlay(void)` | Matching | 100.00% | 12496 |
| `cHUDOverlay type_info function` | Matching | 100.00% | 80 |
| `cHUDOverlay::func_001A1968` | Matching | 100.00% | 1256 |
| `cHUDOverlay::func_001A1E50(float, int)` | Matching | 100.00% | 96 |
| `cHUDOverlay::func_001A1EB0` | Matching | 100.00% | 104 |
| `cHUDOverlay::func_001A4F70(int, float, float, float, float)` | Matching | 100.00% | 6384 |
| `cHUDOverlay::func_001A6860(int)` | Matching | 100.00% | 152 |
| `cHUDOverlay::func_001A68F8(float, float)` | Matching | 100.00% | 160 |
| `cUnknown337FE8::func_001A6AB8(tARGB const &)` | Matching | 100.00% | 24 |
| `cHUDOverlay::func_001A6AD0(int)` | Matching | 100.00% | 16 |
| `cHUDOverlay::func_001A6AE0` | Matching | 100.00% | 16 |
| `cHUDOverlay::func_001A6AF0(int)` | Matching | 100.00% | 48 |
| `cHUDOverlay::func_001C0048(int)` | Matching | 100.00% | 8 |
| `cHUDOverlay::func_001C0050(int)` | Matching | 100.00% | 8 |
| `cHUDOverlay::func_001C0058` | Matching | 100.00% | 576 |
| `cHUDOverlay::func_001C0060` | Matching | 100.00% | 560 |
| `cHUDOverlay::func_001A88F8` | Partial | 99.55% | 2232 |
| `cHUDOverlay::func_001A2C40(int, float, float, float, float)` | Partial | 99.45% | 9008 |

### `ui/mockupeditor` (descriptive)

30 matching, 2 partial, 0 not started (32 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cUnknown1D3BB0::~cUnknown1D3BB0(void)` | Matching | 100.00% | 32 |
| `cUnknown1D42F0::~cUnknown1D42F0(void)` | Matching | 100.00% | 152 |
| `global constructors keyed to cUnknown1D3BB0::cUnknown1D3BB0(void)` | Matching | 100.00% | 168 |
| `cUnknown1D3BB0::cUnknown1D3BB0(void)` | Matching | 100.00% | 8 |
| `cUnknown1D42F0::cUnknown1D42F0(void)` | Matching | 100.00% | 128 |
| `cUnknown1D3BB0::func_001D3BB0` | Matching | 100.00% | 80 |
| `cUnknown1D3BB0::func_001D3C00(int)` | Matching | 100.00% | 576 |
| `cUnknown1D3BB0::func_001D3E40` | Matching | 100.00% | 240 |
| `cUnknown1D3BB0::func_001D3F30` | Matching | 100.00% | 240 |
| `cUnknown1D3BB0::func_001D4020` | Matching | 100.00% | 208 |
| `cUnknown1D3BB0::func_001D40F0` | Matching | 100.00% | 208 |
| `cUnknown1D3BB0::func_001D41C0(int)` | Matching | 100.00% | 8 |
| `cUnknown1D3BB0::func_001D41C8(float, float)` | Matching | 100.00% | 8 |
| `cUnknown1D3BB0::func_001D41D0(float, float)` | Matching | 100.00% | 8 |
| `cUnknown1D42F0::func_001D42F0` | Matching | 100.00% | 72 |
| `cUnknown1D42F0::func_001D4338` | Matching | 100.00% | 216 |
| `cUnknown1D42F0::func_001D4410(char const *, int, float, float, float, float, tARGB, int)` | Matching | 100.00% | 296 |
| `cUnknown1D42F0::func_001D4538(char const *, int, cFont *, float, float, float, tARGB, int)` | Matching | 100.00% | 296 |
| `cUnknown1D42F0::func_001D4660(char const *, char const *, cFont *, float, float, float, tARGB, int)` | Matching | 100.00% | 304 |
| `cUnknown1D42F0::func_001D4790` | Matching | 100.00% | 48 |
| `cUnknown1D42F0::func_001D47C0` | Matching | 100.00% | 48 |
| `cUnknown1D42F0::func_001D4CE0(float, float)` | Matching | 100.00% | 16 |
| `cUnknown1D42F0::func_001D4CF0` | Matching | 100.00% | 16 |
| `cUnknown1D42F0::func_001D4D00` | Matching | 100.00% | 8 |
| `cUnknown1D42F0::func_001D4D08` | Matching | 100.00% | 112 |
| `cUnknown1D42F0::func_001D4D78` | Matching | 100.00% | 112 |
| `cUnknown337FE8::func_001D5028(tARGB const &)` | Matching | 100.00% | 24 |
| `func_001D5040(void*, float, float, int, float, float)` | Matching | 100.00% | 24 |
| `func_001D5058(void*)` | Matching | 100.00% | 64 |
| `cUnknown337FE8::func_001D5098(float, float, float, float)` | Matching | 100.00% | 24 |
| `cUnknown1D42F0::func_001D47F0` | Partial | 99.61% | 1264 |
| `cUnknown1D42F0::func_001D4DE8(int)` | Partial | 97.06% | 408 |

### `ui/overlayman` (descriptive)

286 matching, 19 partial, 0 not started (305 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cSaveOverlay::OnHighlightNextDevice` | Matching | 100.00% | 72 |
| `cSaveOverlay::OnHighlightNextFile` | Matching | 100.00% | 72 |
| `cSaveOverlay::OnHighlightPrevDevice` | Matching | 100.00% | 56 |
| `cSaveOverlay::OnHighlightPrevFile` | Matching | 100.00% | 56 |
| `cOverlayMan::~cOverlayMan(void)` | Matching | 100.00% | 160 |
| `cSaveOverlay::~cSaveOverlay(void)` | Matching | 100.00% | 264 |
| `cLessonOverlay::~cLessonOverlay(void)` | Matching | 100.00% | 24 |
| `cScreenOverlay::~cScreenOverlay(void)` | Matching | 100.00% | 40 |
| `cResultsOverlay::~cResultsOverlay(void)` | Matching | 100.00% | 256 |
| `cBackdropOverlay::~cBackdropOverlay(void)` | Matching | 100.00% | 80 |
| `cHelpRaceOverlay::~cHelpRaceOverlay(void)` | Matching | 100.00% | 464 |
| `cNextRaceOverlay::~cNextRaceOverlay(void)` | Matching | 100.00% | 464 |
| `cUnlockedOverlay::~cUnlockedOverlay(void)` | Matching | 100.00% | 448 |
| `cBlackFadeOverlay::~cBlackFadeOverlay(void)` | Matching | 100.00% | 24 |
| `cCountdownOverlay::~cCountdownOverlay(void)` | Matching | 100.00% | 24 |
| `cPauseMenuOverlay::~cPauseMenuOverlay(void)` | Matching | 100.00% | 520 |
| `cPopFinishOverlay::~cPopFinishOverlay(void)` | Matching | 100.00% | 24 |
| `cRaceResultsOverlay::~cRaceResultsOverlay(void)` | Matching | 100.00% | 824 |
| `cPopAsyncLoadOverlay::~cPopAsyncLoadOverlay(void)` | Matching | 100.00% | 24 |
| `cViewHiScoresOverlay::~cViewHiScoresOverlay(void)` | Matching | 100.00% | 440 |
| `cHiScoreRecordOverlay::~cHiScoreRecordOverlay(void)` | Matching | 100.00% | 448 |
| `cSelectNextEventOverlay::~cSelectNextEventOverlay(void)` | Matching | 100.00% | 464 |
| `cSelectNextVenueOverlay::~cSelectNextVenueOverlay(void)` | Matching | 100.00% | 464 |
| `cLessonControllerOverlay::~cLessonControllerOverlay(void)` | Matching | 100.00% | 24 |
| `cPointDistributionOverlay::~cPointDistributionOverlay(void)` | Matching | 100.00% | 480 |
| `global constructors keyed to cScreenOverlay::~cScreenOverlay(void)` | Matching | 100.00% | 384 |
| `cOverlayMan::cOverlayMan(int)` | Matching | 100.00% | 1792 |
| `cSaveOverlay::cSaveOverlay(int)` | Matching | 100.00% | 240 |
| `cLessonOverlay::cLessonOverlay(void)` | Matching | 100.00% | 56 |
| `cScreenOverlay::cScreenOverlay(void)` | Matching | 100.00% | 64 |
| `cResultsOverlay::cResultsOverlay(int)` | Matching | 100.00% | 352 |
| `cHelpRaceOverlay::cHelpRaceOverlay(int)` | Matching | 100.00% | 288 |
| `cNextRaceOverlay::cNextRaceOverlay(int)` | Matching | 100.00% | 464 |
| `cUnlockedOverlay::cUnlockedOverlay(int)` | Matching | 100.00% | 824 |
| `cBlackFadeOverlay::cBlackFadeOverlay(void)` | Matching | 100.00% | 56 |
| `cCountdownOverlay::cCountdownOverlay(void)` | Matching | 100.00% | 56 |
| `cPauseMenuOverlay::cPauseMenuOverlay(int)` | Matching | 100.00% | 520 |
| `cPopFinishOverlay::cPopFinishOverlay(void)` | Matching | 100.00% | 56 |
| `cRaceResultsOverlay::cRaceResultsOverlay(int)` | Matching | 100.00% | 688 |
| `cPopAsyncLoadOverlay::cPopAsyncLoadOverlay(void)` | Matching | 100.00% | 56 |
| `cViewHiScoresOverlay::cViewHiScoresOverlay(int)` | Matching | 100.00% | 272 |
| `cSelectNextEventOverlay::cSelectNextEventOverlay(int)` | Matching | 100.00% | 288 |
| `cSelectNextVenueOverlay::cSelectNextVenueOverlay(int)` | Matching | 100.00% | 288 |
| `cLessonControllerOverlay::cLessonControllerOverlay(void)` | Matching | 100.00% | 56 |
| `cPointDistributionOverlay::cPointDistributionOverlay(int)` | Matching | 100.00% | 304 |
| `cOverlayMan type_info function` | Matching | 100.00% | 80 |
| `cSaveOverlay type_info function` | Matching | 100.00% | 96 |
| `cLessonOverlay type_info function` | Matching | 100.00% | 80 |
| `cScreenOverlay type_info function` | Matching | 100.00% | 64 |
| `cResultsOverlay type_info function` | Matching | 100.00% | 88 |
| `cBackdropOverlay type_info function` | Matching | 100.00% | 80 |
| `cHelpRaceOverlay type_info function` | Matching | 100.00% | 88 |
| `cNextRaceOverlay type_info function` | Matching | 100.00% | 88 |
| `cUnlockedOverlay type_info function` | Matching | 100.00% | 88 |
| `cBlackFadeOverlay type_info function` | Matching | 100.00% | 80 |
| `cCountdownOverlay type_info function` | Matching | 100.00% | 80 |
| `cPauseMenuOverlay type_info function` | Matching | 100.00% | 88 |
| `cPopFinishOverlay type_info function` | Matching | 100.00% | 80 |
| `cRaceResultsOverlay type_info function` | Matching | 100.00% | 96 |
| `cPopAsyncLoadOverlay type_info function` | Matching | 100.00% | 80 |
| `cViewHiScoresOverlay type_info function` | Matching | 100.00% | 88 |
| `cHiScoreRecordOverlay type_info function` | Matching | 100.00% | 88 |
| `cSelectNextEventOverlay type_info function` | Matching | 100.00% | 88 |
| `cSelectNextVenueOverlay type_info function` | Matching | 100.00% | 88 |
| `cLessonControllerOverlay type_info function` | Matching | 100.00% | 80 |
| `cPointDistributionOverlay type_info function` | Matching | 100.00% | 88 |
| `cPauseMenuOverlay::callbackWriteEnd` | Matching | 100.00% | 8 |
| `cRaceResultsOverlay::callbackWriteEnd` | Matching | 100.00% | 8 |
| `cPauseMenuOverlay::callbackWriteUpdate(int)` | Matching | 100.00% | 8 |
| `cRaceResultsOverlay::callbackWriteUpdate(int)` | Matching | 100.00% | 8 |
| `cOverlayMan::func_0017DF00` | Matching | 100.00% | 528 |
| `func_001A6BA0(int, unsigned short*)` | Matching | 100.00% | 240 |
| `func_001A6C90(int, unsigned short*)` | Matching | 100.00% | 168 |
| `cOverlayMan::func_001A7758` | Matching | 100.00% | 80 |
| `cOverlayMan::func_001A77A8` | Matching | 100.00% | 80 |
| `cOverlayMan::func_001A77F8` | Matching | 100.00% | 80 |
| `cOverlayMan::func_001A7848(int, int)` | Matching | 100.00% | 24 |
| `cOverlayMan::func_001A7860(int, int)` | Matching | 100.00% | 24 |
| `cOverlayMan::func_001A7878(int)` | Matching | 100.00% | 72 |
| `cOverlayMan::func_001A7B30` | Matching | 100.00% | 88 |
| `cOverlayMan::func_001A7B88` | Matching | 100.00% | 88 |
| `cOverlayMan::func_001A7BE0` | Matching | 100.00% | 48 |
| `cOverlayMan::func_001A7C10` | Matching | 100.00% | 48 |
| `cOverlayMan::func_001A7C40` | Matching | 100.00% | 8 |
| `cOverlayMan::func_001A7C48` | Matching | 100.00% | 8 |
| `cOverlayMan::func_001A7C50` | Matching | 100.00% | 8 |
| `cOverlayMan::func_001A7C58` | Matching | 100.00% | 48 |
| `cOverlayMan::func_001A7C88` | Matching | 100.00% | 48 |
| `cOverlayMan::func_001A7CB8` | Matching | 100.00% | 48 |
| `cOverlayMan::func_001A7CE8` | Matching | 100.00% | 48 |
| `cOverlayMan::func_001A7D18` | Matching | 100.00% | 48 |
| `cOverlayMan::func_001A7D48` | Matching | 100.00% | 48 |
| `cScreenOverlay::func_001A7DB8(int)` | Matching | 100.00% | 184 |
| `cScreenOverlay::func_001A7E70(int)` | Matching | 100.00% | 208 |
| `cScreenOverlay::func_001A7F40` | Matching | 100.00% | 464 |
| `cScreenOverlay::func_001A8110` | Matching | 100.00% | 464 |
| `func_001A82E0()` | Matching | 100.00% | 8 |
| `func_001A82E8(cScreenOverlay*, int, int, float, float, float, float)` | Matching | 100.00% | 832 |
| `cScreenOverlay::func_001A8628` | Matching | 100.00% | 16 |
| `cScreenOverlay::func_001A8638` | Matching | 100.00% | 16 |
| `cScreenOverlay::func_001A8648` | Matching | 100.00% | 16 |
| `cScreenOverlay::func_001A8658` | Matching | 100.00% | 16 |
| `cScreenOverlay::func_001A8668` | Matching | 100.00% | 16 |
| `cScreenOverlay::func_001A8678` | Matching | 100.00% | 16 |
| `cScreenOverlay::func_001A8688(int)` | Matching | 100.00% | 280 |
| `cScreenOverlay::func_001A87A0(int)` | Matching | 100.00% | 344 |
| `cScreenOverlay::func_001A88F8` | Matching | 100.00% | 8 |
| `cResultsOverlay::func_001A88F8` | Matching | 100.00% | 88 |
| `cBackdropOverlay::func_001A88F8` | Matching | 100.00% | 120 |
| `cHelpRaceOverlay::func_001A88F8` | Matching | 100.00% | 72 |
| `cNextRaceOverlay::func_001A88F8` | Matching | 100.00% | 72 |
| `cUnlockedOverlay::func_001A88F8` | Matching | 100.00% | 208 |
| `cCountdownOverlay::func_001A88F8` | Matching | 100.00% | 248 |
| `cPauseMenuOverlay::func_001A88F8` | Matching | 100.00% | 736 |
| `cPopFinishOverlay::func_001A88F8` | Matching | 100.00% | 920 |
| `cRaceResultsOverlay::func_001A88F8` | Matching | 100.00% | 1584 |
| `cPopAsyncLoadOverlay::func_001A88F8` | Matching | 100.00% | 16 |
| `cViewHiScoresOverlay::func_001A88F8` | Matching | 100.00% | 136 |
| `cHiScoreRecordOverlay::func_001A88F8` | Matching | 100.00% | 1056 |
| `cSelectNextEventOverlay::func_001A88F8` | Matching | 100.00% | 1160 |
| `cSelectNextVenueOverlay::func_001A88F8` | Matching | 100.00% | 1008 |
| `cPointDistributionOverlay::func_001A88F8` | Matching | 100.00% | 1112 |
| `cBackdropOverlay::func_001A89B0(int, float)` | Matching | 100.00% | 296 |
| `cBackdropOverlay::func_001A8AD8(int, float)` | Matching | 100.00% | 152 |
| `cBackdropOverlay::func_001A8B70(int, float)` | Matching | 100.00% | 104 |
| `cBackdropOverlay::func_001A8C50` | Matching | 100.00% | 448 |
| `cBackdropOverlay::func_001A8E10` | Matching | 100.00% | 280 |
| `cBackdropOverlay::func_001A8F28` | Matching | 100.00% | 120 |
| `cBackdropOverlay::func_001A8FA0(float, float, float, float)` | Matching | 100.00% | 552 |
| `cBackdropOverlay::func_001A91C8(float, float, float, float, float)` | Matching | 100.00% | 1880 |
| `func_001A9920()` | Matching | 100.00% | 8 |
| `cBackdropOverlay::func_001A9928(unsigned short const *, int, float)` | Matching | 100.00% | 656 |
| `cBackdropOverlay::func_001A9BB8(float, int)` | Matching | 100.00% | 968 |
| `cBackdropOverlay::func_001A9F80(int, float, float, float, float)` | Matching | 100.00% | 272 |
| `cBackdropOverlay::func_001AA090(unsigned short const *, unsigned short const *, unsigned short const *, unsigned short const *, unsigned short const *)` | Matching | 100.00% | 472 |
| `cBackdropOverlay::func_001AA268` | Matching | 100.00% | 960 |
| `cBackdropOverlay::func_001AA630(int, float, float, unsigned short const *, float, unsigned short const **, int, int, int, int, int, bool *)` | Matching | 100.00% | 1496 |
| `cBackdropOverlay::func_001AAC08(int)` | Matching | 100.00% | 168 |
| `cResultsOverlay::func_001AAE10(float, float)` | Matching | 100.00% | 120 |
| `cResultsOverlay::func_001AAE88` | Matching | 100.00% | 56 |
| `cResultsOverlay::func_001AAEC0(float)` | Matching | 100.00% | 360 |
| `cResultsOverlay::func_001AB028` | Matching | 100.00% | 288 |
| `cPauseMenuOverlay::func_001AC410(int)` | Matching | 100.00% | 368 |
| `cPauseMenuOverlay::func_001AC580` | Matching | 100.00% | 248 |
| `cPauseMenuOverlay::func_001AC678` | Matching | 100.00% | 360 |
| `cPauseMenuOverlay::func_001AC7E0` | Matching | 100.00% | 1568 |
| `cPauseMenuOverlay::func_001ACE00` | Matching | 100.00% | 920 |
| `cPauseMenuOverlay::func_001AD198` | Matching | 100.00% | 1168 |
| `cPauseMenuOverlay::func_001AD628` | Matching | 100.00% | 1792 |
| `cPauseMenuOverlay::func_001ADD28` | Matching | 100.00% | 1576 |
| `cRaceResultsOverlay::func_001B0188` | Matching | 100.00% | 1648 |
| `cRaceResultsOverlay::func_001B07F8` | Matching | 100.00% | 416 |
| `cRaceResultsOverlay::func_001B0998(tResultsRider *)` | Matching | 100.00% | 544 |
| `cRaceResultsOverlay::func_001B1AA8` | Matching | 100.00% | 256 |
| `cRaceResultsOverlay::func_001B1BA8` | Matching | 100.00% | 328 |
| `cRaceResultsOverlay::func_001B2158(tResultsRider *, int, float, float, float, float)` | Matching | 100.00% | 720 |
| `cNextRaceOverlay::func_001B4250` | Matching | 100.00% | 624 |
| `cNextRaceOverlay::func_001B44C0` | Matching | 100.00% | 976 |
| `cNextRaceOverlay::func_001B4890` | Matching | 100.00% | 192 |
| `cSaveOverlay::func_001B8658(tARGB const &, float, float, float, float)` | Matching | 100.00% | 192 |
| `cPointDistributionOverlay::func_001BA300` | Matching | 100.00% | 48 |
| `cUnknown337FE8::func_001BDA18(tARGB const &)` | Matching | 100.00% | 24 |
| `cSelectNextEventOverlay::func_001BDA30(bool)` | Matching | 100.00% | 8 |
| `cSelectNextVenueOverlay::func_001BDD88(bool)` | Matching | 100.00% | 8 |
| `cPauseMenuOverlay::func_001BE848` | Matching | 100.00% | 8 |
| `cResultsOverlay::func_001BF918(int, int, char const *, float)` | Matching | 100.00% | 104 |
| `cResultsOverlay::func_001BF980(int, int, float)` | Matching | 100.00% | 88 |
| `cResultsOverlay::func_001BF9D8(int, int, int, char const *)` | Matching | 100.00% | 48 |
| `cResultsOverlay::func_001BFA08(int, int, int)` | Matching | 100.00% | 40 |
| `cResultsOverlay::func_001BFA30(int, int, unsigned short const *)` | Matching | 100.00% | 32 |
| `cResultsOverlay::func_001BFA50(int, int, char const *)` | Matching | 100.00% | 32 |
| `cResultsOverlay::func_001BFA70(int, int)` | Matching | 100.00% | 32 |
| `cResultsOverlay::func_001BFA90(int, int) const` | Matching | 100.00% | 32 |
| `cResultsOverlay::func_001BFAB0(int, unsigned short const *)` | Matching | 100.00% | 24 |
| `cResultsOverlay::func_001BFAC8(int, char const *)` | Matching | 100.00% | 24 |
| `cResultsOverlay::func_001BFAE0(int)` | Matching | 100.00% | 24 |
| `cResultsOverlay::func_001BFAF8(int) const` | Matching | 100.00% | 24 |
| `cResultsOverlay::func_001BFB10(unsigned short const *)` | Matching | 100.00% | 16 |
| `cResultsOverlay::func_001BFB20(char const *)` | Matching | 100.00% | 16 |
| `cResultsOverlay::func_001BFB30` | Matching | 100.00% | 16 |
| `cResultsOverlay::func_001BFB40(void) const` | Matching | 100.00% | 16 |
| `cResultsOverlay::func_001BFB50(int, tResultsAlign)` | Matching | 100.00% | 24 |
| `cResultsOverlay::func_001BFB68(int) const` | Matching | 100.00% | 24 |
| `cResultsOverlay::func_001BFB80(int, float)` | Matching | 100.00% | 48 |
| `cResultsOverlay::func_001BFBB0(int) const` | Matching | 100.00% | 48 |
| `cResultsOverlay::func_001BFBE0(int, float)` | Matching | 100.00% | 24 |
| `cResultsOverlay::func_001BFBF8(int) const` | Matching | 100.00% | 24 |
| `cResultsOverlay::func_001BFC10(int, float)` | Matching | 100.00% | 48 |
| `cResultsOverlay::func_001BFC40(int) const` | Matching | 100.00% | 48 |
| `cSaveOverlay::func_001BFDE8` | Matching | 100.00% | 16 |
| `cSaveOverlay::func_001BFDF8(int)` | Matching | 100.00% | 8 |
| `cBackdropOverlay::func_001BFF68(void) const` | Matching | 100.00% | 16 |
| `cScreenOverlay::func_001C0018(void) const` | Matching | 100.00% | 8 |
| `cScreenOverlay::func_001C0020(int)` | Matching | 100.00% | 32 |
| `cScreenOverlay::func_001C0040` | Matching | 100.00% | 8 |
| `cPopFinishOverlay::func_001C0040` | Matching | 100.00% | 8 |
| `cScreenOverlay::func_001C0048(int)` | Matching | 100.00% | 8 |
| `cHelpRaceOverlay::func_001C0048(int)` | Matching | 100.00% | 8 |
| `cNextRaceOverlay::func_001C0048(int)` | Matching | 100.00% | 16 |
| `cUnlockedOverlay::func_001C0048(int)` | Matching | 100.00% | 16 |
| `cPopFinishOverlay::func_001C0048(int)` | Matching | 100.00% | 16 |
| `cRaceResultsOverlay::func_001C0048(int)` | Matching | 100.00% | 16 |
| `cHiScoreRecordOverlay::func_001C0048(int)` | Matching | 100.00% | 16 |
| `cPointDistributionOverlay::func_001C0048(int)` | Matching | 100.00% | 16 |
| `cScreenOverlay::func_001C0050(int)` | Matching | 100.00% | 8 |
| `cBackdropOverlay::func_001C0050(int)` | Matching | 100.00% | 8 |
| `cHelpRaceOverlay::func_001C0050(int)` | Matching | 100.00% | 88 |
| `cNextRaceOverlay::func_001C0050(int)` | Matching | 100.00% | 288 |
| `cCountdownOverlay::func_001C0050(int)` | Matching | 100.00% | 104 |
| `cPauseMenuOverlay::func_001C0050(int)` | Matching | 100.00% | 624 |
| `cPopFinishOverlay::func_001C0050(int)` | Matching | 100.00% | 56 |
| `cRaceResultsOverlay::func_001C0050(int)` | Matching | 100.00% | 544 |
| `cPopAsyncLoadOverlay::func_001C0050(int)` | Matching | 100.00% | 8 |
| `cViewHiScoresOverlay::func_001C0050(int)` | Matching | 100.00% | 1072 |
| `cHiScoreRecordOverlay::func_001C0050(int)` | Matching | 100.00% | 776 |
| `cSelectNextEventOverlay::func_001C0050(int)` | Matching | 100.00% | 504 |
| `cPointDistributionOverlay::func_001C0050(int)` | Matching | 100.00% | 232 |
| `cScreenOverlay::func_001C0058` | Matching | 100.00% | 8 |
| `cHelpRaceOverlay::func_001C0058` | Matching | 100.00% | 1248 |
| `cUnlockedOverlay::func_001C0058` | Matching | 100.00% | 1232 |
| `cPauseMenuOverlay::func_001C0058` | Matching | 100.00% | 176 |
| `cPopAsyncLoadOverlay::func_001C0058` | Matching | 100.00% | 8 |
| `cHiScoreRecordOverlay::func_001C0058` | Matching | 100.00% | 2488 |
| `cSelectNextEventOverlay::func_001C0058` | Matching | 100.00% | 1120 |
| `cLessonOverlay::func_001C0060` | Matching | 100.00% | 24 |
| `cScreenOverlay::func_001C0060` | Matching | 100.00% | 8 |
| `cHelpRaceOverlay::func_001C0060` | Matching | 100.00% | 96 |
| `cNextRaceOverlay::func_001C0060` | Matching | 100.00% | 1096 |
| `cUnlockedOverlay::func_001C0060` | Matching | 100.00% | 392 |
| `cBlackFadeOverlay::func_001C0060` | Matching | 100.00% | 336 |
| `cCountdownOverlay::func_001C0060` | Matching | 100.00% | 416 |
| `cPauseMenuOverlay::func_001C0060` | Matching | 100.00% | 528 |
| `cPopFinishOverlay::func_001C0060` | Matching | 100.00% | 456 |
| `cRaceResultsOverlay::func_001C0060` | Matching | 100.00% | 1128 |
| `cPopAsyncLoadOverlay::func_001C0060` | Matching | 100.00% | 320 |
| `cViewHiScoresOverlay::func_001C0060` | Matching | 100.00% | 152 |
| `cHiScoreRecordOverlay::func_001C0060` | Matching | 100.00% | 872 |
| `cLessonControllerOverlay::func_001C0060` | Matching | 100.00% | 8 |
| `cScreenOverlay::func_001C0068(int, float, float, int, float, float)` | Matching | 100.00% | 112 |
| `cScreenOverlay::func_001C00D8(void) const` | Matching | 100.00% | 16 |
| `cScreenOverlay::func_001C00E8(void) const` | Matching | 100.00% | 32 |
| `cScreenOverlay::func_001C0108(void) const` | Matching | 100.00% | 32 |
| `cScreenOverlay::func_001C0128(bool, bool)` | Matching | 100.00% | 16 |
| `cScreenOverlay::func_001C0138(cPadDevice *)` | Matching | 100.00% | 16 |
| `cScreenOverlay::func_001C0148` | Matching | 100.00% | 56 |
| `cScreenOverlay::func_001C0180` | Matching | 100.00% | 16 |
| `cScreenOverlay::func_001C0190` | Matching | 100.00% | 16 |
| `cScreenOverlay::func_001C01A0` | Matching | 100.00% | 8 |
| `cHelpRaceOverlay::func_001C01A0` | Matching | 100.00% | 8 |
| `cScreenOverlay::func_001C01A8` | Matching | 100.00% | 8 |
| `cNextRaceOverlay::func_001C01A8` | Matching | 100.00% | 8 |
| `cScreenOverlay::func_001C01B0` | Matching | 100.00% | 8 |
| `cSelectNextVenueOverlay::func_001C01B0` | Matching | 100.00% | 8 |
| `cScreenOverlay::func_001C01B8` | Matching | 100.00% | 8 |
| `cSelectNextEventOverlay::func_001C01B8` | Matching | 100.00% | 8 |
| `cScreenOverlay::func_001C01C0` | Matching | 100.00% | 8 |
| `cPointDistributionOverlay::func_001C01C0` | Matching | 100.00% | 8 |
| `cScreenOverlay::func_001C01C8` | Matching | 100.00% | 8 |
| `cPopFinishOverlay::func_001C01C8` | Matching | 100.00% | 8 |
| `cScreenOverlay::func_001C01D0` | Matching | 100.00% | 8 |
| `cRaceResultsOverlay::func_001C01D0` | Matching | 100.00% | 8 |
| `cScreenOverlay::func_001C01D8` | Matching | 100.00% | 8 |
| `cPauseMenuOverlay::func_001C01D8` | Matching | 100.00% | 8 |
| `cScreenOverlay::func_001C01E0` | Matching | 100.00% | 8 |
| `cOverlayMan::func_001C0250(int)` | Matching | 100.00% | 8 |
| `cOverlayMan::func_001C0258` | Matching | 100.00% | 8 |
| `func_001C02B0(void*, float, float, int, float, float)` | Matching | 100.00% | 24 |
| `func_001C02C8(void*, int)` | Matching | 100.00% | 32 |
| `func_001C02E8(void*)` | Matching | 100.00% | 64 |
| `cUnknown337FE8::func_001C0328(float, float, float, float)` | Matching | 100.00% | 24 |
| `cSaveOverlay::func_001D22C8` | Matching | 100.00% | 1184 |
| `cSaveOverlay::func_001D3A48` | Matching | 100.00% | 8 |
| `cSaveOverlay::func_001D3A50` | Matching | 100.00% | 8 |
| `cSaveOverlay::func_001D3A58` | Matching | 100.00% | 8 |
| `cSaveOverlay::func_001D3A88` | Matching | 100.00% | 336 |
| `cSaveOverlay::func_001D3A90` | Matching | 100.00% | 1392 |
| `cSaveOverlay::func_001D3AA8(unsigned short const *)` | Matching | 100.00% | 536 |
| `cPauseMenuOverlay::func_001D3AE0` | Matching | 100.00% | 8 |
| `cRaceResultsOverlay::func_001D3AE0` | Matching | 100.00% | 8 |
| `cPauseMenuOverlay::func_001D3AF8` | Matching | 100.00% | 8 |
| `cRaceResultsOverlay::func_001D3AF8` | Matching | 100.00% | 8 |
| `cSelectNextEventOverlay::func_001D3AF8` | Matching | 100.00% | 8 |
| `cSelectNextVenueOverlay::func_001D3AF8` | Matching | 100.00% | 8 |
| `cPointDistributionOverlay::func_001D3AF8` | Matching | 100.00% | 8 |
| `cSaveOverlay::func_001D3B00` | Matching | 100.00% | 32 |
| `cOverlayMan::update` | Matching | 100.00% | 96 |
| `cPointDistributionOverlay::func_001C0058` | Partial | 99.46% | 3816 |
| `cRaceResultsOverlay::func_001C0058` | Partial | 98.96% | 3736 |
| `cSaveOverlay::func_001D3AB0(unsigned short const *, unsigned short const *, unsigned short const *, int)` | Partial | 98.89% | 1080 |
| `cUnlockedOverlay::func_001C0050(int)` | Partial | 98.36% | 1376 |
| `cSelectNextVenueOverlay::func_001C0058` | Partial | 98.25% | 1920 |
| `cResultsOverlay::func_001C0058` | Partial | 97.24% | 2136 |
| `cNextRaceOverlay::func_001C0058` | Partial | 96.93% | 2784 |
| `cRaceResultsOverlay::func_001B16F0` | Partial | 96.71% | 952 |
| `cRaceResultsOverlay::func_001B0BB8` | Partial | 96.04% | 1728 |
| `cRaceResultsOverlay::func_001AF950` | Partial | 95.43% | 2104 |
| `cSelectNextVenueOverlay::func_001C0050(int)` | Partial | 92.94% | 1208 |
| `cBackdropOverlay::cBackdropOverlay(void)` | Partial | 92.61% | 176 |
| `cSaveOverlay::func_001D3AA0` | Partial | 91.96% | 2088 |
| `cPopFinishOverlay::func_001C0058` | Partial | 91.78% | 1488 |
| `cHiScoreRecordOverlay::func_001B81B8` | Partial | 90.37% | 912 |
| `func_001A6D38(const char*, float, float, float, float, const tARGB&, int)` | Partial | 87.81% | 640 |
| `cRaceResultsOverlay::func_001B1278(tResultsRider *, int)` | Partial | 84.87% | 1144 |
| `cUnlockedOverlay::func_001B5BF8(int, int)` | Partial | 82.36% | 768 |
| `cHiScoreRecordOverlay::cHiScoreRecordOverlay(int)` | Partial | 71.77% | 464 |

### `ui/replayoverlay` (descriptive)

44 matching, 1 partial, 3 not started (48 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cReplayOverlay::~cReplayOverlay(void)` | Matching | 100.00% | 480 |
| `cReplayControlOverlay::~cReplayControlOverlay(void)` | Matching | 100.00% | 24 |
| `global constructors keyed to cReplayOverlay::func_001F0588(void)` | Matching | 100.00% | 168 |
| `cReplayOverlay::cReplayOverlay(int)` | Matching | 100.00% | 320 |
| `cReplayControlOverlay::cReplayControlOverlay(void)` | Matching | 100.00% | 232 |
| `cReplayOverlay type_info function` | Matching | 100.00% | 88 |
| `cReplayControlOverlay type_info function` | Matching | 100.00% | 80 |
| `cReplayOverlay::callbackWriteEnd` | Matching | 100.00% | 24 |
| `cReplayOverlay::callbackWriteUpdate(int)` | Matching | 100.00% | 104 |
| `cReplayOverlay::func_001A88F8` | Matching | 100.00% | 160 |
| `cReplayControlOverlay::func_001A88F8` | Matching | 100.00% | 3704 |
| `cReplayOverlay::func_001C0048(int)` | Matching | 100.00% | 120 |
| `cReplayControlOverlay::func_001C0048(int)` | Matching | 100.00% | 48 |
| `cReplayOverlay::func_001C0050(int)` | Matching | 100.00% | 296 |
| `cReplayControlOverlay::func_001C0050(int)` | Matching | 100.00% | 416 |
| `cReplayOverlay::func_001C0060` | Matching | 100.00% | 184 |
| `cReplayControlOverlay::func_001C0060` | Matching | 100.00% | 1688 |
| `cReplayOverlay::func_001C01E0` | Matching | 100.00% | 8 |
| `cReplayOverlay::func_001D3AE0` | Matching | 100.00% | 24 |
| `cReplayOverlay::func_001D3AF8` | Matching | 100.00% | 248 |
| `cReplayOverlay::func_001D3B00` | Matching | 100.00% | 32 |
| `cReplayControlOverlay::func_001EC6E8` | Matching | 100.00% | 64 |
| `cReplayControlOverlay::func_001EC728` | Matching | 100.00% | 176 |
| `cReplayControlOverlay::func_001ECEA0` | Matching | 100.00% | 1520 |
| `cReplayControlOverlay::func_001ED490` | Matching | 100.00% | 2624 |
| `cReplayControlOverlay::func_001EDED0(int)` | Matching | 100.00% | 32 |
| `cReplayControlOverlay::func_001EDEF0` | Matching | 100.00% | 1904 |
| `cReplayControlOverlay::func_001EE660` | Matching | 100.00% | 136 |
| `cReplayControlOverlay::func_001EE6E8` | Matching | 100.00% | 56 |
| `cReplayControlOverlay::func_001EE720` | Matching | 100.00% | 1760 |
| `cReplayControlOverlay::func_001EEE00` | Matching | 100.00% | 2064 |
| `cReplayOverlay::func_001EF990(int)` | Matching | 100.00% | 1056 |
| `cReplayOverlay::func_001EFDB0(int)` | Matching | 100.00% | 136 |
| `cReplayOverlay::func_001EFEF0` | Matching | 100.00% | 472 |
| `cReplayOverlay::func_001F01E8` | Matching | 100.00% | 288 |
| `cUnknown337FE8::func_001F0560(tARGB const &)` | Matching | 100.00% | 24 |
| `cReplayOverlay::func_001F0578` | Matching | 100.00% | 8 |
| `cReplayOverlay::func_001F0580` | Matching | 100.00% | 8 |
| `cReplayOverlay::func_001F0588` | Matching | 100.00% | 8 |
| `cReplayOverlay::func_001F0590(int)` | Matching | 100.00% | 8 |
| `cReplayControlOverlay::func_001F07D8` | Matching | 100.00% | 8 |
| `cReplayControlOverlay::func_001F07E0` | Matching | 100.00% | 8 |
| `cReplayControlOverlay::func_001F07E8` | Matching | 100.00% | 16 |
| `cReplayControlOverlay::func_001F07F8` | Matching | 100.00% | 16 |
| `cReplayOverlay::func_001F00C8` | Partial | 89.07% | 288 |

### `ui/uidef`

111 matching, 0 partial, 9 not started (120 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cFE3DGroup::~cFE3DGroup(void)` | Matching | 100.00% | 80 |
| `cFE3DThing::~cFE3DThing(void)` | Matching | 100.00% | 24 |
| `cList::~cList(void)` | Matching | 100.00% | 112 |
| `cListNode::~cListNode(void)` | Matching | 100.00% | 88 |
| `global constructors keyed to func_002ABC18(t4Matrix *, t4Matrix const *)` | Matching | 100.00% | 168 |
| `cFE3DGroup::cFE3DGroup(void)` | Matching | 100.00% | 264 |
| `cFE3DThing::cFE3DThing(void)` | Matching | 100.00% | 224 |
| `cList::cList(void)` | Matching | 100.00% | 104 |
| `cListNode::cListNode(void)` | Matching | 100.00% | 40 |
| `cFE3DGroup type_info function` | Matching | 100.00% | 80 |
| `cFE3DThing type_info function` | Matching | 100.00% | 80 |
| `cList type_info function` | Matching | 100.00% | 64 |
| `cListNode type_info function` | Matching | 100.00% | 64 |
| `cList::addToEnd(cListNode *)` | Matching | 100.00% | 32 |
| `cList::addToFront(cListNode *)` | Matching | 100.00% | 32 |
| `cList::clear` | Matching | 100.00% | 24 |
| `cFE3DGroup::destroyListNode` | Matching | 100.00% | 48 |
| `cListNode::destroyListNode` | Matching | 100.00% | 8 |
| `cList::destroyList` | Matching | 100.00% | 112 |
| `cList::first` | Matching | 100.00% | 24 |
| `func_002ABC18(t4Matrix*, const t4Matrix*)` | Matching | 100.00% | 72 |
| `cFE3DGroup::func_002ABC60(cListNode *)` | Matching | 100.00% | 8 |
| `cFE3DGroup::func_002ABC68(cListNode *)` | Matching | 100.00% | 8 |
| `cListNode::func_002ABEC0` | Matching | 100.00% | 80 |
| `cFE3DThing::func_002AC348(int, t4Vector const &)` | Matching | 100.00% | 104 |
| `cFE3DThing::func_002AC3B0(int, t4Vector const &, int, int)` | Matching | 100.00% | 120 |
| `func_002AC4B0(void*, int)` | Matching | 100.00% | 40 |
| `cFE3DGroup::func_002AC698` | Matching | 100.00% | 32 |
| `func_002AC8A8` | Matching | 100.00% | 80 |
| `func_002AC930` | Matching | 100.00% | 80 |
| `func_002AC9C0` | Matching | 100.00% | 80 |
| `cFE3DThing::func_002ACA88(t3Vector const &)` | Matching | 100.00% | 32 |
| `cFE3DThing::func_002ACAA8(float, float, float)` | Matching | 100.00% | 40 |
| `cFE3DThing::func_002ACAD0(t3Vector *)` | Matching | 100.00% | 32 |
| `cFE3DThing::func_002ACAF0` | Matching | 100.00% | 8 |
| `cFE3DThing::func_002ACB20(t4Vector const &)` | Matching | 100.00% | 80 |
| `cFE3DThing::func_002ACB70(float, float, float, float)` | Matching | 100.00% | 48 |
| `cFE3DThing::func_002ACBA0(t4Vector *)` | Matching | 100.00% | 16 |
| `cFE3DThing::func_002ACBB0` | Matching | 100.00% | 8 |
| `cFE3DThing::func_002ACBF0` | Matching | 100.00% | 8 |
| `cFE3DThing::func_002ACBF8(int)` | Matching | 100.00% | 8 |
| `cFE3DThing::func_002ACC00(int)` | Matching | 100.00% | 8 |
| `cFE3DThing::func_002ACC08` | Matching | 100.00% | 8 |
| `cFE3DThing::func_002ACC10(tVec4F *)` | Matching | 100.00% | 40 |
| `cFE3DThing::func_002ACC38` | Matching | 100.00% | 8 |
| `cFE3DThing::func_002ACC40(float, float, float, float)` | Matching | 100.00% | 64 |
| `cFE3DThing::func_002ACCB0(int)` | Matching | 100.00% | 8 |
| `cFE3DThing::func_002ACCB8` | Matching | 100.00% | 8 |
| `cFE3DThing::func_002ACCC0(int)` | Matching | 100.00% | 8 |
| `cFE3DThing::func_002ACCC8` | Matching | 100.00% | 8 |
| `cFE3DThing::func_002ACCD0(int)` | Matching | 100.00% | 8 |
| `cFE3DThing::func_002ACCD8` | Matching | 100.00% | 8 |
| `cFE3DThing::func_002ACCE0(int)` | Matching | 100.00% | 8 |
| `cFE3DThing::func_002ACCE8` | Matching | 100.00% | 8 |
| `cFE3DThing::func_002ACD00` | Matching | 100.00% | 8 |
| `cFE3DThing::func_002ACD08` | Matching | 100.00% | 8 |
| `cListNode::func_002ACF40(int)` | Matching | 100.00% | 8 |
| `cListNode::func_002ACF48` | Matching | 100.00% | 8 |
| `func_002AD048` | Matching | 100.00% | 64 |
| `func_002AD0F8` | Matching | 100.00% | 80 |
| `func_002AD178` | Matching | 100.00% | 80 |
| `func_002AD200` | Matching | 100.00% | 80 |
| `cList::getByID(int)` | Matching | 100.00% | 96 |
| `cList::getByIndex(int)` | Matching | 100.00% | 120 |
| `cListNode::isSentinel` | Matching | 100.00% | 40 |
| `cList::last` | Matching | 100.00% | 24 |
| `cListNode::next` | Matching | 100.00% | 8 |
| `cListFE3DOffsetOp::onListNode(cListNode *)` | Matching | 100.00% | 56 |
| `cListFE3DRenderOp::onListNode(cListNode *)` | Matching | 100.00% | 56 |
| `cListFE3DUpdateOp::onListNode(cListNode *)` | Matching | 100.00% | 48 |
| `cListFE3DRenderTextOp::onListNode(cListNode *)` | Matching | 100.00% | 48 |
| `cListFE3DSkipActivityOp::onListNode(cListNode *)` | Matching | 100.00% | 48 |
| `cListFE3DResetActivityOp::onListNode(cListNode *)` | Matching | 100.00% | 48 |
| `cListNode::prev` | Matching | 100.00% | 8 |
| `cListNode::removeFromList` | Matching | 100.00% | 72 |
| `cListNode::setNext(cListNode *)` | Matching | 100.00% | 8 |
| `cListNode::setPrev(cListNode *)` | Matching | 100.00% | 8 |
| `cList::size` | Matching | 100.00% | 56 |
| `cList::traverseFlat(cListOperator *)` | Matching | 100.00% | 104 |
| `cListNode::traverseFlat(cListOperator *)` | Matching | 100.00% | 48 |
| `cFE3DGroup::unknownSlot10(int)` | Matching | 100.00% | 264 |
| `cFE3DThing::unknownSlot10(int)` | Matching | 100.00% | 8 |
| `cFE3DGroup::unknownSlot11` | Matching | 100.00% | 184 |
| `cFE3DThing::unknownSlot11` | Matching | 100.00% | 8 |
| `cFE3DGroup::unknownSlot12` | Matching | 100.00% | 96 |
| `cFE3DThing::unknownSlot12` | Matching | 100.00% | 40 |
| `cFE3DGroup::unknownSlot13(t4Vector const &)` | Matching | 100.00% | 120 |
| `cFE3DThing::unknownSlot13(t4Vector const &)` | Matching | 100.00% | 40 |
| `cFE3DThing::unknownSlot14` | Matching | 100.00% | 8 |
| `cFE3DThing::unknownSlot15` | Matching | 100.00% | 8 |
| `cFE3DThing::unknownSlot16` | Matching | 100.00% | 8 |
| `cFE3DThing::unknownSlot17` | Matching | 100.00% | 8 |
| `cFE3DThing::unknownSlot18` | Matching | 100.00% | 8 |
| `cFE3DThing::unknownSlot19` | Matching | 100.00% | 8 |
| `cFE3DThing::unknownSlot20` | Matching | 100.00% | 8 |
| `cFE3DThing::unknownSlot21` | Matching | 100.00% | 8 |
| `cFE3DThing::unknownSlot22` | Matching | 100.00% | 8 |
| `cFE3DThing::unknownSlot23` | Matching | 100.00% | 8 |
| `cFE3DThing::unknownSlot24` | Matching | 100.00% | 8 |
| `cFE3DThing::unknownSlot25` | Matching | 100.00% | 8 |
| `cFE3DThing::unknownSlot26` | Matching | 100.00% | 8 |
| `cFE3DThing::unknownSlot27` | Matching | 100.00% | 8 |
| `cFE3DThing::unknownSlot3(int)` | Matching | 100.00% | 8 |
| `cFE3DThing::unknownSlot4(int)` | Matching | 100.00% | 8 |
| `cFE3DThing::unknownSlot5` | Matching | 100.00% | 192 |
| `cFE3DGroup::unknownSlot6` | Matching | 100.00% | 80 |
| `cFE3DThing::unknownSlot6` | Matching | 100.00% | 80 |
| `cFE3DGroup::unknownSlot7` | Matching | 100.00% | 80 |
| `cFE3DThing::unknownSlot7` | Matching | 100.00% | 56 |
| `cFE3DThing::unknownSlot8` | Matching | 100.00% | 8 |
| `cFE3DThing::unknownSlot9(tVec4F const &)` | Matching | 100.00% | 40 |

### `util/bxmemcard`

5 matching, 1 partial, 0 not started (6 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `AsciiToShiftJIS(void*, unsigned short*, const char*)` | Matching | 100.00% | 88 |
| `cMemCard::CreateInstance` | Matching | 100.00% | 88 |
| `cMemCard::DeleteInstance(cMemCard *)` | Matching | 100.00% | 56 |
| `ShiftJISToAscii(void*, char*, const short*)` | Matching | 100.00% | 96 |
| `asciiToShiftJIS(unsigned char)` | Matching | 100.00% | 248 |
| `shiftJISToAscii(int)` | Partial | 88.88% | 160 |

### `util/bxps2memcard`

85 matching, 2 partial, 1 not started (88 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cPS2MemCard::CardChanged` | Matching | 100.00% | 32 |
| `cPS2MemCard::CardChanged(int)` | Matching | 100.00% | 24 |
| `cPS2MemCard::CheckDevice(int)` | Matching | 100.00% | 16 |
| `cPS2MemCard::CleanUp` | Matching | 100.00% | 144 |
| `cPS2MemCard::ClearCardChanged` | Matching | 100.00% | 64 |
| `cPS2MemCard::ClearDeviceInfo` | Matching | 100.00% | 40 |
| `cPS2MemCard::ClearDirEntry` | Matching | 100.00% | 16 |
| `cPS2MemCard::ClearFiles` | Matching | 100.00% | 88 |
| `cPS2MemCard::CreateFileSlot(unsigned short const *)` | Matching | 100.00% | 8 |
| `cPS2MemCard::CreateFileSlot(char const *)` | Matching | 100.00% | 80 |
| `cPS2MemCard::DeleteFileSlot(int)` | Matching | 100.00% | 16 |
| `cPS2MemCard::DidErrorOccur` | Matching | 100.00% | 32 |
| `cPS2MemCard::DidFormatFail` | Matching | 100.00% | 104 |
| `cPS2MemCard::DisableFullSlots` | Matching | 100.00% | 240 |
| `cPS2MemCard::Format` | Matching | 100.00% | 8 |
| `cPS2MemCard::GetBlockSize` | Matching | 100.00% | 8 |
| `cPS2MemCard::GetDataSize` | Matching | 100.00% | 8 |
| `cPS2MemCard::GetDeviceName(int, unsigned short *, int)` | Matching | 100.00% | 96 |
| `cPS2MemCard::GetDevice` | Matching | 100.00% | 8 |
| `cPS2MemCard::GetDir(unsigned short const *)` | Matching | 100.00% | 8 |
| `cPS2MemCard::GetDir(char const *)` | Matching | 100.00% | 48 |
| `cPS2MemCard::GetFileSlotName(int, char *)` | Matching | 100.00% | 24 |
| `cPS2MemCard::GetFreeDirEntries` | Matching | 100.00% | 8 |
| `cPS2MemCard::GetFreeSpace` | Matching | 100.00% | 32 |
| `cPS2MemCard::GetFreeSpace(int)` | Matching | 100.00% | 24 |
| `cPS2MemCard::GetLastError` | Matching | 100.00% | 32 |
| `cPS2MemCard::GetMaxDevices` | Matching | 100.00% | 8 |
| `cPS2MemCard::GetMaxFiles` | Matching | 100.00% | 8 |
| `cPS2MemCard::GetNumFiles` | Matching | 100.00% | 120 |
| `cPS2MemCard::GetResult(int)` | Matching | 100.00% | 96 |
| `cPS2MemCard::GetState` | Matching | 100.00% | 8 |
| `cPS2MemCard::GetStatus(unsigned short *)` | Matching | 100.00% | 16 |
| `cPS2MemCard::GetStatus(int, unsigned short *)` | Matching | 100.00% | 232 |
| `cPS2MemCard::GetTitleString(int, unsigned short *)` | Matching | 100.00% | 344 |
| `cPS2MemCard::GetTotalSpace` | Matching | 100.00% | 8 |
| `cPS2MemCard::HasFileName(int)` | Matching | 100.00% | 48 |
| `cPS2MemCard::IsAvailable` | Matching | 100.00% | 48 |
| `cPS2MemCard::IsAvailable(int)` | Matching | 100.00% | 88 |
| `cPS2MemCard::IsBusy` | Matching | 100.00% | 40 |
| `cPS2MemCard::IsDamaged` | Matching | 100.00% | 48 |
| `cPS2MemCard::IsDamaged(int)` | Matching | 100.00% | 8 |
| `cPS2MemCard::IsEncodingCorrect` | Matching | 100.00% | 8 |
| `cPS2MemCard::IsEncodingCorrect(int)` | Matching | 100.00% | 8 |
| `cPS2MemCard::IsFileSlotBroken(int)` | Matching | 100.00% | 56 |
| `cPS2MemCard::IsFileSlotDisabled(int)` | Matching | 100.00% | 24 |
| `cPS2MemCard::IsFormatted` | Matching | 100.00% | 48 |
| `cPS2MemCard::IsFormatted(int)` | Matching | 100.00% | 24 |
| `cPS2MemCard::IsInvalid` | Matching | 100.00% | 48 |
| `cPS2MemCard::IsInvalid(int)` | Matching | 100.00% | 32 |
| `cPS2MemCard::IsReadWaiting` | Matching | 100.00% | 16 |
| `cPS2MemCard::IsRemovable` | Matching | 100.00% | 48 |
| `cPS2MemCard::IsRemovable(int)` | Matching | 100.00% | 8 |
| `cPS2MemCard::IsSystemError(int)` | Matching | 100.00% | 16 |
| `cPS2MemCard::IsWriteWaiting` | Matching | 100.00% | 16 |
| `cPS2MemCard::ReadData(char *, int)` | Matching | 100.00% | 24 |
| `cPS2MemCard::RequestDeleteSlot(int)` | Matching | 100.00% | 16 |
| `cPS2MemCard::SetBadFile(int)` | Matching | 100.00% | 24 |
| `cPS2MemCard::SetBrokenFile(int)` | Matching | 100.00% | 24 |
| `cPS2MemCard::SetDataSize(int)` | Matching | 100.00% | 8 |
| `cPS2MemCard::SetFileSlotInfo(char const *, int)` | Matching | 100.00% | 24 |
| `cPS2MemCard::SetReadClose` | Matching | 100.00% | 8 |
| `cPS2MemCard::SetReadFailed` | Matching | 100.00% | 16 |
| `cPS2MemCard::SetState(int)` | Matching | 100.00% | 2136 |
| `cPS2MemCard::SetTitleString(unsigned short const *)` | Matching | 100.00% | 8 |
| `cPS2MemCard::SetTitleString(int)` | Matching | 100.00% | 8 |
| `cPS2MemCard::SetWriteClose` | Matching | 100.00% | 8 |
| `cPS2MemCard::SetWriteFailed` | Matching | 100.00% | 16 |
| `cPS2MemCard::SpaceRequired` | Matching | 100.00% | 48 |
| `cPS2MemCard::SpaceRequired(int)` | Matching | 100.00% | 32 |
| `cPS2MemCard::StartDeleteIcon` | Matching | 100.00% | 104 |
| `cPS2MemCard::StartDeleteLookup` | Matching | 100.00% | 192 |
| `cPS2MemCard::StartFileSlotRead(char const *, char *, int)` | Matching | 100.00% | 120 |
| `cPS2MemCard::StartFileSlotRead(int, char *, int)` | Matching | 100.00% | 88 |
| `cPS2MemCard::StartFileSlotWrite(unsigned short const *, char *, int)` | Matching | 100.00% | 8 |
| `cPS2MemCard::StartFileSlotWrite(char const *, char *, int)` | Matching | 100.00% | 120 |
| `cPS2MemCard::StartFileSlotWrite(int, char *, int)` | Matching | 100.00% | 96 |
| `cPS2MemCard::StartFormat` | Matching | 100.00% | 88 |
| `cPS2MemCard::StartGetInfo` | Matching | 100.00% | 96 |
| `cPS2MemCard::StartGetSaveDir` | Matching | 100.00% | 136 |
| `cPS2MemCard::WriteData(char *, int)` | Matching | 100.00% | 24 |
| `cPS2MemCard::~cPS2MemCard(void)` | Matching | 100.00% | 88 |
| `cMemCard::~cMemCard(void)` | Matching | 100.00% | 40 |
| `cPS2MemCard::cPS2MemCard(void)` | Matching | 100.00% | 56 |
| `cPS2MemCard type_info function` | Matching | 100.00% | 80 |
| `cMemCard type_info function` | Matching | 100.00% | 64 |
| `cPS2MemCard::Update` | Partial | 99.81% | 3480 |
| `cPS2MemCard::Init` | Partial | 98.70% | 368 |

### `util/courseresolve` (descriptive)

15 matching, 0 partial, 0 not started (15 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cCourseResolve::~cCourseResolve(void)` | Matching | 100.00% | 8 |
| `cCourseResolveUnknown::~cCourseResolveUnknown(void)` | Matching | 100.00% | 160 |
| `global destructors keyed to cCourseResolveUnknown::func_00185B18(int)` | Matching | 100.00% | 16 |
| `global constructors keyed to cCourseResolveUnknown::func_00185B18(int)` | Matching | 100.00% | 232 |
| `cCourseResolve type_info function` | Matching | 100.00% | 80 |
| `cCourseResolveUnknown::func_00185B18(int)` | Matching | 100.00% | 272 |
| `cCourseResolveUnknown::func_00185C28(char const *)` | Matching | 100.00% | 296 |
| `cCourseResolveUnknown::func_00185D50(int)` | Matching | 100.00% | 24 |
| `cCourseResolveUnknown::func_00185D68(int)` | Matching | 100.00% | 80 |
| `func_00185DB8()` | Matching | 100.00% | 8 |
| `cCourseResolveUnknown::func_00185DC0` | Matching | 100.00% | 8 |
| `cCourseResolveUnknown::func_00185DC8(int)` | Matching | 100.00% | 8 |
| `cCourseResolveUnknown::func_00185DD0(cCourseResolve *, char const *)` | Matching | 100.00% | 432 |
| `func_00186170(void*)` | Matching | 100.00% | 64 |
| `func_001861B0(void*)` | Matching | 100.00% | 64 |

### `util/huffread`

5 matching, 1 partial, 0 not started (6 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `HUFF_about` | Matching | 100.00% | 312 |
| `HUFF_decode` | Matching | 100.00% | 32 |
| `HUFF_is` | Matching | 100.00% | 176 |
| `HUFF_size` | Matching | 100.00% | 80 |
| `ggetm(const void*, int)` | Matching | 100.00% | 56 |
| `HUFF_decompress(unsigned char *, unsigned char *)` | Partial | 98.60% | 3264 |

### `util/huffwrite`

13 matching, 0 partial, 0 not started (13 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `HUFF_analysis(HuffEncodeContext*, unsigned int, unsigned int)` | Matching | 100.00% | 3184 |
| `HUFF_deltabytes(unsigned char *, unsigned char *, int)` | Matching | 100.00% | 64 |
| `HUFF_encode` | Matching | 100.00% | 296 |
| `HUFF_init(HuffEncodeContext*)` | Matching | 100.00% | 384 |
| `HUFF_maketree(HuffEncodeContext*)` | Matching | 100.00% | 536 |
| `HUFF_minrep(HuffEncodeContext*, unsigned int, unsigned int)` | Matching | 100.00% | 272 |
| `HUFF_pack(HuffEncodeContext*, HUFFMemStruct*, unsigned int)` | Matching | 100.00% | 1368 |
| `HUFF_packfile(HuffEncodeContext *, HUFFMemStruct *, HUFFMemStruct *, int, int)` | Matching | 100.00% | 416 |
| `HUFF_treechase(HuffEncodeContext*, unsigned int, unsigned int)` | Matching | 100.00% | 128 |
| `HUFF_writebits(HuffEncodeContext*, HUFFMemStruct*, unsigned int, unsigned int)` | Matching | 100.00% | 240 |
| `HUFF_writecode(HuffEncodeContext*, HUFFMemStruct*, unsigned int)` | Matching | 100.00% | 48 |
| `HUFF_writeexp(HuffEncodeContext*, HUFFMemStruct*, unsigned int)` | Matching | 100.00% | 120 |
| `HUFF_writenum(HuffEncodeContext*, HUFFMemStruct*, unsigned int)` | Matching | 100.00% | 432 |

### `util/menu`

202 matching, 2 partial, 1 not started (205 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cErrorMenu::~cErrorMenu(void)` | Matching | 100.00% | 88 |
| `cIntMenuItem::~cIntMenuItem(void)` | Matching | 100.00% | 8 |
| `cPopMenuItem::~cPopMenuItem(void)` | Matching | 100.00% | 8 |
| `cRGBMenuItem::~cRGBMenuItem(void)` | Matching | 100.00% | 104 |
| `cSubMenuItem::~cSubMenuItem(void)` | Matching | 100.00% | 8 |
| `cBoolMenuItem::~cBoolMenuItem(void)` | Matching | 100.00% | 8 |
| `cEnumMenuItem::~cEnumMenuItem(void)` | Matching | 100.00% | 8 |
| `cNullMenuItem::~cNullMenuItem(void)` | Matching | 100.00% | 8 |
| `cAngleMenuItem::~cAngleMenuItem(void)` | Matching | 100.00% | 8 |
| `cColorMenuItem::~cColorMenuItem(void)` | Matching | 100.00% | 8 |
| `cFloatMenuItem::~cFloatMenuItem(void)` | Matching | 100.00% | 8 |
| `cSpaceMenuItem::~cSpaceMenuItem(void)` | Matching | 100.00% | 8 |
| `cExpandMenuItem::~cExpandMenuItem(void)` | Matching | 100.00% | 64 |
| `cStringMenuItem::~cStringMenuItem(void)` | Matching | 100.00% | 8 |
| `cCommandMenuItem::~cCommandMenuItem(void)` | Matching | 100.00% | 8 |
| `cRGBTitleMenuItem::~cRGBTitleMenuItem(void)` | Matching | 100.00% | 8 |
| `cExpandMenuItemMenu::~cExpandMenuItemMenu(void)` | Matching | 100.00% | 8 |
| `cMenu::~cMenu(void)` | Matching | 100.00% | 40 |
| `cMenuSys::~cMenuSys(void)` | Matching | 100.00% | 32 |
| `cMenuItem::~cMenuItem(void)` | Matching | 100.00% | 40 |
| `global destructors keyed to cMenuItem::~cMenuItem(void)` | Matching | 100.00% | 16 |
| `global constructors keyed to cMenuItem::~cMenuItem(void)` | Matching | 100.00% | 216 |
| `cErrorMenu::cErrorMenu(void)` | Matching | 100.00% | 176 |
| `cErrorMenu::cErrorMenu(char const *, char const *)` | Matching | 100.00% | 192 |
| `cIntMenuItem::cIntMenuItem(int)` | Matching | 100.00% | 88 |
| `cIntMenuItem::cIntMenuItem(int, int *, int, int, char const *)` | Matching | 100.00% | 136 |
| `cPopMenuItem::cPopMenuItem(char const *)` | Matching | 100.00% | 72 |
| `cRGBMenuItem::cRGBMenuItem(int, char const *, tRGB *)` | Matching | 100.00% | 248 |
| `cSubMenuItem::cSubMenuItem(cMenu *, char const *)` | Matching | 100.00% | 88 |
| `cBoolMenuItem::cBoolMenuItem(int, bool *, char const *, char const *, char const *)` | Matching | 100.00% | 120 |
| `cEnumMenuItem::cEnumMenuItem(void)` | Matching | 100.00% | 72 |
| `cEnumMenuItem::cEnumMenuItem(int)` | Matching | 100.00% | 64 |
| `cEnumMenuItem::cEnumMenuItem(int, int *, char const *, int, tCFMEnumTag const *)` | Matching | 100.00% | 120 |
| `cNullMenuItem::cNullMenuItem(char const *)` | Matching | 100.00% | 72 |
| `cAngleMenuItem::cAngleMenuItem(int, float *, float, float, char const *)` | Matching | 100.00% | 144 |
| `cColorMenuItem::cColorMenuItem(tRGB *, int)` | Matching | 100.00% | 88 |
| `cFloatMenuItem::cFloatMenuItem(int, float *, float, float, char const *)` | Matching | 100.00% | 144 |
| `cSpaceMenuItem::cSpaceMenuItem(int)` | Matching | 100.00% | 72 |
| `cExpandMenuItem::cExpandMenuItem(void)` | Matching | 100.00% | 136 |
| `cExpandMenuItem::cExpandMenuItem(int, cMenuItem *)` | Matching | 100.00% | 168 |
| `cStringMenuItem::cStringMenuItem(int)` | Matching | 100.00% | 56 |
| `cStringMenuItem::cStringMenuItem(int, char const *, char *, int)` | Matching | 100.00% | 112 |
| `cCommandMenuItem::cCommandMenuItem(void)` | Matching | 100.00% | 56 |
| `cCommandMenuItem::cCommandMenuItem(int)` | Matching | 100.00% | 72 |
| `cCommandMenuItem::cCommandMenuItem(int, char const *, int)` | Matching | 100.00% | 88 |
| `cRGBTitleMenuItem::cRGBTitleMenuItem(char const *, tRGB *)` | Matching | 100.00% | 88 |
| `cMenu::cMenu(void)` | Matching | 100.00% | 40 |
| `cMenuSys::cMenuSys(void)` | Matching | 100.00% | 48 |
| `cMenuItem::cMenuItem(int)` | Matching | 100.00% | 32 |
| `cErrorMenu type_info function` | Matching | 100.00% | 80 |
| `cIntMenuItem type_info function` | Matching | 100.00% | 80 |
| `cPopMenuItem type_info function` | Matching | 100.00% | 80 |
| `cRGBMenuItem type_info function` | Matching | 100.00% | 80 |
| `cSubMenuItem type_info function` | Matching | 100.00% | 80 |
| `cBoolMenuItem type_info function` | Matching | 100.00% | 80 |
| `cEnumMenuItem type_info function` | Matching | 100.00% | 80 |
| `cNullMenuItem type_info function` | Matching | 100.00% | 80 |
| `cAngleMenuItem type_info function` | Matching | 100.00% | 80 |
| `cColorMenuItem type_info function` | Matching | 100.00% | 80 |
| `cFloatMenuItem type_info function` | Matching | 100.00% | 80 |
| `cSpaceMenuItem type_info function` | Matching | 100.00% | 80 |
| `cExpandMenuItem type_info function` | Matching | 100.00% | 80 |
| `cStringMenuItem type_info function` | Matching | 100.00% | 80 |
| `cCommandMenuItem type_info function` | Matching | 100.00% | 80 |
| `cRGBTitleMenuItem type_info function` | Matching | 100.00% | 80 |
| `cExpandMenuItemMenu type_info function` | Matching | 100.00% | 80 |
| `cMenu type_info function` | Matching | 100.00% | 64 |
| `cMenuItem type_info function` | Matching | 100.00% | 64 |
| `cMenuSys::activate(int)` | Matching | 100.00% | 8 |
| `cMenuItem::activate(int)` | Matching | 100.00% | 40 |
| `cExpandMenuItem::addItem(cMenuItem *, int)` | Matching | 100.00% | 8 |
| `cMenu::addItem(cMenuItem *, int)` | Matching | 100.00% | 168 |
| `cNullMenuItem::canHaveFocus` | Matching | 100.00% | 8 |
| `cSpaceMenuItem::canHaveFocus` | Matching | 100.00% | 8 |
| `cRGBTitleMenuItem::canHaveFocus` | Matching | 100.00% | 8 |
| `cMenuItem::canHaveFocus` | Matching | 100.00% | 72 |
| `cMenu::checkFocus` | Matching | 100.00% | 88 |
| `cMenuItem::func_00188B68(int)` | Matching | 100.00% | 32 |
| `cMenuItem::func_00188B88(int)` | Matching | 100.00% | 32 |
| `cMenuSys::func_00189720(int)` | Matching | 100.00% | 64 |
| `cMenuSys::func_00189760(int)` | Matching | 100.00% | 64 |
| `cMenuSys::func_001897A8` | Matching | 100.00% | 8 |
| `cUnknown337FE8::func_0018DF38(tRect const &)` | Matching | 100.00% | 40 |
| `cUnknown337FE8::func_0018DF60(tRGB, float)` | Matching | 100.00% | 16 |
| `func_0018E7D8(void*)` | Matching | 100.00% | 64 |
| `cUnknown337FE8::func_0018E818(float, float, float, float)` | Matching | 100.00% | 24 |
| `cUnknown337FE8::func_0018E830(float, float, float)` | Matching | 100.00% | 32 |
| `cExpandMenuItem::gainFocus(tMIGainFocus)` | Matching | 100.00% | 120 |
| `cMenuItem::gainFocus(tMIGainFocus)` | Matching | 100.00% | 8 |
| `cMenu::getFocusItem` | Matching | 100.00% | 48 |
| `cMenu::getFocus` | Matching | 100.00% | 40 |
| `cMenu::getFont` | Matching | 100.00% | 16 |
| `cMenuItem::getFont` | Matching | 100.00% | 16 |
| `cMenuItem::getID` | Matching | 100.00% | 8 |
| `cMenuSys::getKey` | Matching | 100.00% | 8 |
| `cMenuItem::getKey` | Matching | 100.00% | 32 |
| `cMenu::getMenuSys` | Matching | 100.00% | 8 |
| `cStringMenuItem::init(char const *, char *, int)` | Matching | 100.00% | 24 |
| `cCommandMenuItem::init(char const *, int)` | Matching | 100.00% | 16 |
| `cMenuSys::init` | Matching | 100.00% | 24 |
| `cIntMenuItem::input` | Matching | 100.00% | 368 |
| `cPopMenuItem::input` | Matching | 100.00% | 112 |
| `cRGBMenuItem::input` | Matching | 100.00% | 112 |
| `cSubMenuItem::input` | Matching | 100.00% | 112 |
| `cBoolMenuItem::input` | Matching | 100.00% | 208 |
| `cEnumMenuItem::input` | Matching | 100.00% | 648 |
| `cAngleMenuItem::input` | Matching | 100.00% | 432 |
| `cColorMenuItem::input` | Matching | 100.00% | 344 |
| `cFloatMenuItem::input` | Matching | 100.00% | 432 |
| `cExpandMenuItem::input` | Matching | 100.00% | 240 |
| `cCommandMenuItem::input` | Matching | 100.00% | 136 |
| `cMenu::input` | Matching | 100.00% | 136 |
| `cMenuSys::input` | Matching | 100.00% | 304 |
| `cMenuItem::input` | Matching | 100.00% | 128 |
| `cMenuSys::isActive` | Matching | 100.00% | 24 |
| `cMenuItem::isActive` | Matching | 100.00% | 16 |
| `cMenuItem::isLocked` | Matching | 100.00% | 16 |
| `cMenuItem::lock(int)` | Matching | 100.00% | 40 |
| `cExpandMenuItem::loseFocus` | Matching | 100.00% | 40 |
| `cMenuItem::loseFocus` | Matching | 100.00% | 8 |
| `cMenu::nextFocus` | Matching | 100.00% | 208 |
| `cExpandMenuItem::onChange(cMenuItem *)` | Matching | 100.00% | 48 |
| `cExpandMenuItemMenu::onChange(cMenuItem *)` | Matching | 100.00% | 48 |
| `cMenu::onChange(cMenuItem *)` | Matching | 100.00% | 8 |
| `cExpandMenuItem::onCommand(cMenuItem *, int)` | Matching | 100.00% | 48 |
| `cExpandMenuItemMenu::onCommand(cMenuItem *, int)` | Matching | 100.00% | 48 |
| `cMenu::onCommand(cMenuItem *, int)` | Matching | 100.00% | 8 |
| `cMenu::onGainFocus(cMenuSys *)` | Matching | 100.00% | 112 |
| `cMenu::onLoseFocus` | Matching | 100.00% | 72 |
| `cMenuSys::popMenu` | Matching | 100.00% | 176 |
| `cMenu::postRender` | Matching | 100.00% | 104 |
| `cIntMenuItem::preRender` | Matching | 100.00% | 56 |
| `cPopMenuItem::preRender` | Matching | 100.00% | 56 |
| `cSubMenuItem::preRender` | Matching | 100.00% | 56 |
| `cBoolMenuItem::preRender` | Matching | 100.00% | 264 |
| `cEnumMenuItem::preRender` | Matching | 100.00% | 280 |
| `cNullMenuItem::preRender` | Matching | 100.00% | 56 |
| `cAngleMenuItem::preRender` | Matching | 100.00% | 56 |
| `cColorMenuItem::preRender` | Matching | 100.00% | 568 |
| `cFloatMenuItem::preRender` | Matching | 100.00% | 56 |
| `cSpaceMenuItem::preRender` | Matching | 100.00% | 56 |
| `cExpandMenuItem::preRender` | Matching | 100.00% | 448 |
| `cStringMenuItem::preRender` | Matching | 100.00% | 224 |
| `cCommandMenuItem::preRender` | Matching | 100.00% | 88 |
| `cRGBTitleMenuItem::preRender` | Matching | 100.00% | 120 |
| `cMenu::preRender` | Matching | 100.00% | 144 |
| `cMenu::prevFocus` | Matching | 100.00% | 208 |
| `cMenuSys::pushMenu(cMenu *)` | Matching | 100.00% | 168 |
| `cExpandMenuItem::remAllItems` | Matching | 100.00% | 72 |
| `cMenu::remAllItems` | Matching | 100.00% | 16 |
| `cExpandMenuItem::remItem(int)` | Matching | 100.00% | 8 |
| `cMenu::remItem(int)` | Matching | 100.00% | 168 |
| `cMenu::renderDownArrow(tRect const &)` | Matching | 100.00% | 680 |
| `cMenu::renderUpArrow(tRect const &)` | Matching | 100.00% | 680 |
| `cIntMenuItem::render(tRect)` | Matching | 100.00% | 128 |
| `cPopMenuItem::render(tRect)` | Matching | 100.00% | 80 |
| `cSubMenuItem::render(tRect)` | Matching | 100.00% | 80 |
| `cBoolMenuItem::render(tRect)` | Matching | 100.00% | 160 |
| `cEnumMenuItem::render(tRect)` | Matching | 100.00% | 184 |
| `cNullMenuItem::render(tRect)` | Matching | 100.00% | 80 |
| `cAngleMenuItem::render(tRect)` | Matching | 100.00% | 160 |
| `cColorMenuItem::render(tRect)` | Matching | 100.00% | 1032 |
| `cFloatMenuItem::render(tRect)` | Matching | 100.00% | 160 |
| `cSpaceMenuItem::render(tRect)` | Matching | 100.00% | 8 |
| `cExpandMenuItem::render(tRect)` | Matching | 100.00% | 312 |
| `cStringMenuItem::render(tRect)` | Matching | 100.00% | 832 |
| `cCommandMenuItem::render(tRect)` | Matching | 100.00% | 144 |
| `cRGBTitleMenuItem::render(tRect)` | Matching | 100.00% | 248 |
| `cMenu::render` | Matching | 100.00% | 952 |
| `cMenuSys::render` | Matching | 100.00% | 64 |
| `cMenuSys::setActivePad(int)` | Matching | 100.00% | 8 |
| `cIntMenuItem::setCaption(char const *)` | Matching | 100.00% | 8 |
| `cPopMenuItem::setCaption(char const *)` | Matching | 100.00% | 8 |
| `cRGBMenuItem::setCaption(char const *)` | Matching | 100.00% | 8 |
| `cBoolMenuItem::setCaption(char const *)` | Matching | 100.00% | 8 |
| `cEnumMenuItem::setCaption(char const *)` | Matching | 100.00% | 8 |
| `cNullMenuItem::setCaption(char const *)` | Matching | 100.00% | 8 |
| `cAngleMenuItem::setCaption(char const *)` | Matching | 100.00% | 8 |
| `cFloatMenuItem::setCaption(char const *)` | Matching | 100.00% | 8 |
| `cCommandMenuItem::setCaption(char const *)` | Matching | 100.00% | 8 |
| `cRGBTitleMenuItem::setCaption(char const *)` | Matching | 100.00% | 8 |
| `cEnumMenuItem::setEnumTagsNullTerm(tCFMEnumTag const *)` | Matching | 100.00% | 64 |
| `cEnumMenuItem::setEnumTags(int, tCFMEnumTag const *)` | Matching | 100.00% | 16 |
| `cEnumMenuItem::setEnum(int *)` | Matching | 100.00% | 8 |
| `cMenu::setFocus(int)` | Matching | 100.00% | 176 |
| `cMenuItem::setID(int)` | Matching | 100.00% | 8 |
| `cSubMenuItem::setMenu(cMenu *)` | Matching | 100.00% | 8 |
| `cIntMenuItem::setMinMax(int, int)` | Matching | 100.00% | 64 |
| `cAngleMenuItem::setMinMax(float, float)` | Matching | 100.00% | 16 |
| `cFloatMenuItem::setMinMax(float, float)` | Matching | 100.00% | 16 |
| `cNullMenuItem::setStateText(char const *)` | Matching | 100.00% | 8 |
| `cCommandMenuItem::setStateText(char const *)` | Matching | 100.00% | 8 |
| `cExpandMenuItem::setTitle(cMenuItem *)` | Matching | 100.00% | 112 |
| `cAngleMenuItem::setValueScale(float, float)` | Matching | 100.00% | 16 |
| `cFloatMenuItem::setValueScale(float, float)` | Matching | 100.00% | 16 |
| `cIntMenuItem::setValue(int *)` | Matching | 100.00% | 8 |
| `cBoolMenuItem::setValue(bool *)` | Matching | 100.00% | 8 |
| `cAngleMenuItem::setValue(float *)` | Matching | 100.00% | 8 |
| `cFloatMenuItem::setValue(float *)` | Matching | 100.00% | 8 |
| `cMenuItem::textPreRender(char const *, char const *, char const *)` | Matching | 100.00% | 576 |
| `cMenuItem::textRender(tRect, char const *, char const *, char const *)` | Matching | 100.00% | 440 |
| `cMenuItem::textRender(tRect, char const *, char const *, char const *, tRGB, tRGB)` | Matching | 100.00% | 528 |
| `drawBox(tRect, tRGB, int)` | Partial | 98.72% | 936 |
| `cStringMenuItem::input` | Partial | 96.22% | 1032 |

### `visualfx/snowfall`

15 matching, 0 partial, 1 not started (16 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cSnowFallMan::~cSnowFallMan(void)` | Matching | 100.00% | 8 |
| `global constructors keyed to cSnowFallMan::cSnowFallMan(int)` | Matching | 100.00% | 128 |
| `cSnowFallMan::cSnowFallMan(int)` | Matching | 100.00% | 272 |
| `cSnowFallMan type_info function` | Matching | 100.00% | 80 |
| `cSnowFallMan::func_0017DF00` | Matching | 100.00% | 728 |
| `cSnowFallMan::func_001C8EC8` | Matching | 100.00% | 512 |
| `cSnowFallMan::func_001C90C8(float)` | Matching | 100.00% | 8 |
| `cSnowFallMan::func_001C90D0(float)` | Matching | 100.00% | 96 |
| `cSnowFallMan::func_001C9130(float)` | Matching | 100.00% | 144 |
| `cSnowFallMan::func_001C91C0(float, float)` | Matching | 100.00% | 72 |
| `cSnowFallMan::func_001C9208(t4Vector const &)` | Matching | 100.00% | 16 |
| `cSnowFallMan::func_001C9218` | Matching | 100.00% | 160 |
| `cSnowFallMan::func_001C9310(t4Vector const &, tSnowBoxData *)` | Matching | 100.00% | 120 |
| `cSnowFallMan::func_001C9388(t4Vector const &, int, int, int, int, int)` | Matching | 100.00% | 952 |
| `cSnowFallMan::update` | Matching | 100.00% | 88 |

