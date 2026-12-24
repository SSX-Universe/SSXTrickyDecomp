# The compiler of the game's code: 2.9-ee-991111b

Until 2026-12-23 the decompiled game code was compiled with 2.9-ee-991111-01. Four builds of ee-gcc 2.9 dated 991111 were then
compared on all 253 game `.cpp` units at commit 927d4855, which had 4,672 compiled functions:

| cc1plus | `as` | Matching | Gained | Lost |
|---|---|---|---|---|
| 991111-01 (native) | its own, after `tools/ee_as_hazards.py` | 4,284 | | |
| 991111 or 991111a (native) | as above | 4,293 | 9 | 0 |
| 991111 (native) | its own, no script | 4,295 | 11 | 0 |
| 991111b (SN's build for Windows) | 991111-01's, after the script | 4,297 | 13 | 0 |
| **991111b** | its own or 991111's, no script | 4,300 | 16 | 0 |

The last row, with 991111's `as`, is what `configure.py` uses. No function matches only with 991111-01.

When the build switched, at 46e1206c (with `-frtti` on both sides), 65 of 6,034 compiled functions changed: 35 partials became
matches (5,566 to 5,601), no match was lost, and 3 partials got lower: `getSegmentValue__10tAnimTrackPCUcf` (99.11% to 99.07%),
`FlipDisplayBuffers__15cPS2GraphicsManbb` (90.04% to 90.03%) and `func_0024F520__17cRiderRankingLoad` (85.46% to 85.44%). The
212 type-info functions are the same with both: 174 match and 38 don't. So are the 10 further copies that count as matches.

## `div.s`

2.9-ee-991111-01 writes two nops before every `div.s` as part of the same instruction template, so it can never put a `div.s`
in a branch delay slot. 991111, 991111a and 991111b write a bare `div.s`.

Retail, 0x100000-0x2BAC78: 606 `div.s`, none after two nops, 141 in a delay slot. Counting only split functions: 365 and 74, the
74 in 50 functions. 2.9-ee-991111-01 can't produce any of those 74.

Checked against 991111b: only one `div.s` stands directly before a branch whose delay slot is empty (0x104F54), and that branch
is itself a branch target, so the `div.s` could not have moved. No `div.s` site found contradicts 991111b.

## 991111b against the native builds

991111 and 991111a give the same output as each other in all 253 units. 991111b differs from them in 14 functions, in register
and stack slot choice. In 7 of the 14, retail has 991111b's code at every site where the two differ:

| Function | Unit | 991111 | 991111b |
|---|---|---|---|
| `_$_15cBoarderHandler` | `ai/boarder` | 99.42% | match |
| `__15cBoarderHandleris` | `ai/boarder` | 99.35% | match |
| `averageStats__15tAIUnknownTablePUcPCUc` | `_Unknown/tu_00168360` | 99.21% | match |
| `Update__12cPS2GridMeshP8t3Vector` | `render/ps2graphicsman` | 99.94% | match |
| `LoadBoardPrograms__8cBXAudio` | `sound/bxaudio` | 99.14% | match |
| `shutdown__3cAI` | `ai/ai` | 85.16% | 85.22% |
| `LoadNarratorBreakpoints__FP8cBXAudioPCc` | `_Unknown/tu_002307F0` | 96.21% | 96.24% |

The other 7 are partials whose source isn't settled, so they decide nothing. Four of them score 0.01 to 0.11 points lower with
991111b than with 991111-01: `getSegmentValue__10tAnimTrackPCUcf`, `setupSlot__15tAIUnknownTableiii`,
`Update__12cPS2GridMeshP8t3VectorT1P8t2Vector` and `func_0024F520__17cRiderRankingLoad`. `setupSlot` was the only
one that leaned the other way (3 of 12 sites). Its source has improved since, and at 101ec03f and 46e1206c both compilers give the same
code for it.

991111b has the 32 VU0 registers built in, which shifts its internal register numbers by 32 and changes the order of its GCSE
hash tables. That this causes the 14 differences is inferred. A Windows-style `qsort` and 53-bit floating point, tried in the
native build, changed nothing. The VU0 support itself doesn't show in retail: the common VU0 code there repeats fixed
sequences with fixed registers, which looks like inline asm.

This supports a compiler that gives the same output as 991111b. SN shipped that one for Windows.

## The preprocessor and the assembler

Only `cc1plus` is 991111b's. 991111's native `cpp` gives the same text as 991111b's `cpp.exe` in all 253 units, and the objects are
the same as when `ee-gcc.exe` runs both. Two predefined macros differ, and nothing under `src/` or `include/` uses either:
`__VERSION__`, and `__SIZE_TYPE__` (`unsigned` in 991111b, `unsigned int` in 991111).

991111's native `as` gives the same code, data and relocations as 991111b's `as.exe` in all 253 units. Unlike 991111-01's it
writes the nops after `mtc1`, `mfc1` and `mfc0` and between `c.<cond>.s` and `bc1t`/`bc1f`, as retail has them, and it pads
short loops slightly differently: three of the 16 gained functions (`loadTrackPaths__8cPathSysPc`, `loadAIPaths__8cPathSysPc`,
`__15cBoarderHandleris`) need that.
