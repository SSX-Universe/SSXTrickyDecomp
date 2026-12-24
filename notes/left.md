# What is left once all ranges are in (w07)

Made by notes/left.py from the sources and rows of the branches in notes/left_branches.txt, on the split's b8406d35 (notes/left_base.tsv). Nothing was built for the branches. Every function: notes/left.tsv.

## Totals

| | Functions | Bytes |
|---|---|---|
| not started: SDK | 421 | 77936 |
| not started: inline copy | 213 | 14656 |
| not started: type info | 165 | 13368 |
| not started: destructor copy | 102 | 1736 |
| not started: static initialiser | 73 | 10336 |
| not started: **real code** | 43 | 23128 |
| not started: tiny | 29 | 272 |
| not started: label | 11 | 0 |
| **not started, all** | 1057 | 141432 |
| partial, 99% and up | 69 | 172744 |
| partial, 95 to 99% | 124 | 165792 |
| partial, 80 to 95% | 125 | 75576 |
| partial, below 80% | 38 | 20720 |
| **partial, all** | 356 | 434832 |

Taken off by a body in a branch: 1433 not started (365936 bytes) and 175 partials.

## Bodies that no range on the split has yet

These functions have a body only in an older branch. They count as done or partial above, but somebody has to move them to the split.

| Branch | Worker | No percentage | Partial | Bytes | Between |
|---|---|---|---|---|---|
| worktree-agent-w14 | w14 | 28 | 11 | 25952 | 12C0E8-132648 |
| w04-screens | w04 | 0 | 3 | 23376 | 276E28-28D458 |
| w12-ai | w12 | 0 | 1 | 3376 | 111820-112550 |
| w06-range15 | w06 | 1 | 0 | 200 | 261638-261700 |
| w03-camshot | w03 | 1 | 0 | 104 | 17A290-17A2F8 |
| worktree-agent-w03 | w03 | 1 | 0 | 80 | 1668A0-1668F0 |
| worktree-agent-w05 | w05 | 1 | 0 | 24 | 1A6B88-1A6BA0 |

## Areas with most real code left

An area ends at about a sixteenth of all real code (1445 bytes) or at a gap of 0x8000 without any.

| Range | Functions | Bytes | Units (functions, bytes) |
|---|---|---|---|
| 108378-109308 | 1 | 3984 | _Unknown/tu_00108378 (1, 3984) |
| 2663F8-266DF8 | 1 | 2560 | fe/fe3dcharacter (1, 2560) |
| 1101C0-115A30 | 3 | 2512 | _Unknown/tu_00115100 (1, 2352), _Unknown/tu_0010C198 (2, 160) |
| 119220-119BE0 | 1 | 2496 | ai/boarder (1, 2496) |
| 25F498-25FD40 | 2 | 2216 | _Unknown/tu_0025EDF0 (2, 2216) |
| 1356F8-135EB8 | 1 | 1984 | ai/boarderrender (1, 1984) |
| 1A6FB8-1A76B8 | 1 | 1792 | ui/overlayman (1, 1792) |
| 25EDF0-25F498 | 1 | 1704 | _Unknown/tu_0025EDF0 (1, 1704) |
| 11CAE8-11CFF0 | 1 | 1288 | ai/boarder (1, 1288) |
| 250FD0-25EDF0 | 5 | 896 | _Unknown/tu_00250428 (2, 616), _Unknown/tu_0025EC60 (2, 264), _Unknown/tu_00256188 (1, 16) |
| 198110-1982D0 | 1 | 448 | _Unknown/tu_00197DA0 (1, 448) |
| 178078-17A358 | 6 | 368 | camera/camcontrol (1, 120), input/input (1, 96), _Unknown/tu_00179238 (2, 80), _Unknown/tu_00177F00 (1, 64), _Unknown/tu_00178FA0 (1, 8) |
| 25FD40-260EA8 | 2 | 328 | _Unknown/tu_0025EDF0 (1, 312), _Unknown/tu_00260B18 (1, 16) |
| 2B79A0-2BAC78 | 3 | 160 | _Unknown/tu_002B71D0 (1, 88), _Unknown/tu_002BAB58 (1, 56), _Unknown/tu_002B79F8 (1, 16) |
| 1507E8-15A990 | 3 | 120 | _Unknown/tu_001537D0 (1, 56), _Unknown/tu_00150670 (1, 48), _Unknown/tu_0015A760 (1, 16) |
| 21E788-21E7E0 | 1 | 88 | sound/bxaudio (1, 88) |
| 2085E8-208628 | 1 | 64 | _Unknown/tu_002057A0 (1, 64) |
| 1F0858-1F0878 | 1 | 32 | ui/replayoverlay (1, 32) |
| 267F08-26D260 | 2 | 32 | fe/fe3dcharacter (1, 16), _Unknown/tu_0026D1C0 (1, 16) |
| 167170-167180 | 1 | 16 | _Unknown/tu_00166840 (1, 16) |
| 28EAE8-293390 | 2 | 16 | fe/fe3dstates_character (1, 8), _Unknown/tu_00293388 (1, 8) |
| 2762E0-2762E8 | 1 | 8 | fe/fe3dstate (1, 8) |
| 29E1A8-29E1B0 | 1 | 8 | fe/fe3dstates_title (1, 8) |
| 2AB0E8-2AB0F0 | 1 | 8 | fe/fe3dstates_options (1, 8) |

## Partials by unit, the 25 with most bytes

| Unit | From | Partials | Below 95% | Bytes |
|---|---|---|---|---|
| fe/fe3dstates_character | 276E28 | 7 | 2 | 53792 |
| ui/overlayman | 1A6D38 | 28 | 16 | 39624 |
| fe/fe3dstates_title | 293E10 | 8 | 3 | 23064 |
| _Unknown/tu_0015ADA8 | 15ADA8 | 3 | 1 | 16456 |
| _Unknown/tu_0012C0E8 | 12D890 | 11 | 0 | 14968 |
| ui/hudoverlay | 1A1F18 | 2 | 0 | 11240 |
| fe/fe3dstate | 2719C0 | 6 | 2 | 11208 |
| fe/fe3dstates_options | 29EE30 | 5 | 2 | 10936 |
| render/ps2graphicsman | 1DBAD8 | 9 | 5 | 10312 |
| main/gamedata | 161B40 | 7 | 2 | 10208 |
| _Unknown/tu_00128470 | 129628 | 3 | 2 | 9296 |
| _Unknown/tu_001FB4E0 | 1FCCC8 | 1 | 0 | 7720 |
| ui/replayoverlay | 1EB6D0 | 4 | 1 | 6952 |
| _Unknown/tu_0016E8F0 | 16E900 | 3 | 0 | 6816 |
| _Unknown/tu_002307F0 | 231C50 | 7 | 2 | 6312 |
| _Unknown/tu_001000B8 | 100908 | 1 | 0 | 6224 |
| main/lessonman | 14AAA0 | 3 | 1 | 5960 |
| render/bxps2tex | 1C0DA8 | 3 | 1 | 5552 |
| _Unknown/tu_00150E38 | 151250 | 2 | 1 | 5528 |
| _Unknown/tu_00175450 | 175F50 | 4 | 2 | 5480 |
| fe/fe3dscene | 263B30 | 1 | 0 | 5288 |
| ai/boarder | 116AB8 | 22 | 18 | 5200 |
| snd/ps2/snddrv | 2DAD58 | 7 | 4 | 4824 |
| main/loadmodules | 24A188 | 3 | 1 | 4592 |
| _Unknown/tu_00168720 | 168B88 | 2 | 0 | 4520 |

## Largest functions of real code

| Address | Size | Unit | Name |
|---|---|---|---|
| 00108378 | 3984 | _Unknown/tu_00108378 | `func_00108378__FPv` |
| 002663F8 | 2560 | fe/fe3dcharacter | `unknownSlot10__14cFE3DCharacteri` |
| 00119220 | 2496 | ai/boarder | `func_00119220__8cBoarderfi` |
| 00115100 | 2352 | _Unknown/tu_00115100 | `func_00115100__12cRaceHandlerR3cAI` |
| 001356F8 | 1984 | ai/boarderrender | `update__14cBoarderRender` |
| 0025F598 | 1960 | _Unknown/tu_0025EDF0 | `func_0025F598` |
| 001A6FB8 | 1792 | ui/overlayman | `__11cOverlayMani` |
| 0025EDF0 | 1704 | _Unknown/tu_0025EDF0 | `func_0025EDF0__FP17cObjUnknown346488i` |
| 0011CAE8 | 1288 | ai/boarder | `func_0011CAE8__8cBoarderRC8t4VectorT1iff` |
| 00198110 | 448 | _Unknown/tu_00197DA0 | `func_00198110__8cPathSysRC6t4vectPP10cEventPathi` |
| 002510F8 | 320 | _Unknown/tu_00250428 | `fATan__Q22EA4Mathf` |
| 0025FD40 | 312 | _Unknown/tu_0025EDF0 | `func_0025FD40` |
| 00250FD0 | 296 | _Unknown/tu_00250428 | `fASin__Q22EA4Mathf` |
| 0025F498 | 256 | _Unknown/tu_0025EDF0 | `func_0025F498__FP17cObjUnknown346488i` |
| 0025ECE8 | 136 | _Unknown/tu_0025EC60 | `cCourseResolve__cCourseResolve` |
| 0025ED70 | 128 | _Unknown/tu_0025EC60 | `cCourseResolve___cCourseResolve` |
| 00178DC8 | 120 | camera/camcontrol | `func_00178DC8` |
| 0017A2F8 | 96 | input/input | `func_0017A2F8__FP16cLessonRiderLinkP12tLessonBlockT1P17tLessonShortBlock` |
| 001101C0 | 88 | _Unknown/tu_0010C198 | `func_001101C0__FPvP14cBxReplayFrame` |
| 0021E788 | 88 | sound/bxaudio | `func_0021E788` |
| 002B79A0 | 88 | _Unknown/tu_002B71D0 | `func_002B79A0` |
| 00110218 | 72 | _Unknown/tu_0010C198 | `func_00110218__FPvP14cBxReplayFrame` |
| 00178078 | 64 | _Unknown/tu_00177F00 | `func_00178078__FRC8t4MatrixRC8t4Vector` |
| 002085E8 | 64 | _Unknown/tu_002057A0 | `func_002085E8` |
| 001537D0 | 56 | _Unknown/tu_001537D0 | `__13cAIUnknown560` |

## Branches read

| Kind | Branch | Commit | Worker | Bodies or percentages of its own |
|---|---|---|---|---|
| land | land/early-2 | 65297728 | - | 137 |
| land | w07-parts | 45174719 | w07 | 28 |
| land | w07-filter | 41a44aa3 | w07 | 30 |
| land | w06-open | 414a392c | w06 | 8 |
| land | w13-next | 0b169d63 | w13 | 7 |
| land | w15-partials | bb637a6e | w15 | 13 |
| land | w16-spch-rest | b4c87815 | w16 | 36 |
| land | w12-language | e1c0f3b2 | w12 | 37 |
| split | 33324248 | 33324248 | w01 | 275 |
| split | w03-onsplit | 2fba0878 | w03 | 130 |
| split | w03-onsplit-cam | 0fc0c5ad | w03 | 138 |
| split | w04-onsplit | 54107d63 | w04 | 133 |
| split | w05-onsplit | 59dbfc5d | w05 | 281 |
| split | w06-onsplit | 6a43cf50 | w06 | 121 |
| split | w07-onsplit | f7519d9c | w07 | 89 |
| split | w08-onsplit | f25066f3 | w08 | 151 |
| split | w09-onsplit | 4aa39754 | w09 | 308 |
| split | w10-onsplit | 75b93d02 | w10 | 66 |
| split | 71b7dad4 | 71b7dad4 | w10 | 68 |
| split | 403d39ce | 403d39ce | w10 | 138 |
| split | w11-onsplit | bbe6fc52 | w11 | 224 |
| split | w13-onsplit | 881c14bb | w13 | 123 |
| split | w14-onsplit | 125fae17 | w14 | 140 |
| split | w15-onsplit | 94a465cb | w15 | 584 |
| split | w16-onsplit | 77b09e0f | w16 | 313 |
| split | worktree-agent-w09j | c7883c24 | w09 | 91 |
| split | split-stack | ec440d1f | w05 | 530 |
| old | fe99a928 | fe99a928 | w02 | 144 |
| old | w02-trial | 86aaf385 | w02 | 371 |
| old | 690b5180 | 690b5180 | w09 | 258 |
| old | w07-range3c | cc0e205c | w07 | 275 |
| old | 2d6f1629 | 2d6f1629 | w12 | 299 |
| old | w14-overlayman | ff7d276f | w14 | 57 |
| old | w11-lensfx | 188b3216 | w11 | 3 |
| fill | worktree-agent-w14 | b5eae71d | w14 | 78 |
| fill | worktree-agent-w16-tree | e0972c82 | w16 | 202 |
| fill | worktree-agent-w16-card | e9025802 | w16 | 63 |
| fill | w04-screens | 0b4592ab | w04 | 151 |
| fill | w12-ai | 9e8c864d | w12 | 2 |
| fill | w05-restoreobject | 31c3df9c | w05 | 49 |
| fill | w06-range15 | 3c68706a | w06 | 184 |
| fill | w03-camshot | e6430cab | w03 | 131 |
| fill | worktree-agent-w03 | 56efc0e9 | w03 | 130 |
| fill | worktree-agent-w05 | bc09ed0d | w05 | 380 |

## How sure this is

- "Done" means: a body, no row and no "see doc" percentage in that branch. No branch was built for it. Bodies from older branches had the old compiler, so some may fall below 100% on the split.
- Check against a build: with w09-onsplit alone the script gives 443 partials, the same as w09's report (~/tw/w09/.scratch/MATCHING_onsplit.md), and 26 functions more as not started (2,405 against 2,379). I expect these to be functions the compiler writes, which the sources can't show, but I haven't looked them up one by one.
- For the same reason type info, static initialisers, destructor copies and inline copies are too high here: many come by themselves with the class in the right unit.
- "tiny" is four instructions or less with the same bytes as a function that has a body. "SDK" is everything from 0x2E5000 up.
- Work that isn't committed, and drafts in notes, are not seen.

To run it again: change left_branches.txt if there are new branches (names are read at their tip), then `python3 ~/tricky-workers/notes/left.py` in any worktree, about half a minute. left_base.tsv only changes with the split's base (left_base.py says how).
