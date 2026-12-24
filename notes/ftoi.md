# Float to int through a fixed $f4 (w01)

Source: every `cvt.w.s` in `asm/` (781 sites). Only the 511 followed by `mfc1` within five instructions convert to an int register; the rest store the result (168) or go back to float (102, `fTrunc`). Register liveness is from a script over the asm, not from the compiler.

## 1. Registers

- `$f4`, `mfc1` in the next instruction: 173 of 173 sites, in 73 functions.
- Other registers: 338 sites (`mfc1` next at 333), in 142 functions: $f0 108, $f1 145, $f2 46, $f3 11, $f5 6, $f6 5, $f7 6, $f8 4, $f9 3, $f10 1, $f11 1, $f15 2.
- 17 more `cvt.w.s $f4` sites store with `swc1` and are not this form.

**Units with $f4 only**: _Unknown/tu_001551C0 12, _Unknown/tu_00168720 4, _Unknown/tu_00198810 4, _Unknown/tu_002008F8 4, _Unknown/tu_0025EDF0 2, ai/aistate 1, ai/aiworld 2, bx/text_00194138 4, fe/fe3dstates_character 3, main/loadmodules 9, object/railmannode 20, render/ps2bezierman 12

**Units with other registers only**: _Unknown/tu_00115100 1, _Unknown/tu_00138210 10, _Unknown/tu_00150E38 16, _Unknown/tu_00157DA0 5, _Unknown/tu_0017AD10 1, _Unknown/tu_0019C910 8, _Unknown/tu_001D8BC8 2, _Unknown/tu_00235D58 1, _Unknown/tu_002E1D80 2, _Unknown/tu_002E3A5C 7, ai/boarderrender 5, bx/appman 2, bx/text_001370C8 4, bx/text_0014FA00 2, bx/text_00156900 1, bx/text_00166840 2, bx/text_001961E8 2, bx/text_0019B0D0 32, bx/text_001F0858 2, bx/text_001FB230 4, bx/text_0020A6B0 8, bx/text_00226DD8 1, bx/text_002391D0 1, bx/text_00250428 3, bx/text_00260B18 4, fe/fe3danim 1, fe/fe3dstates_title 1, lib/sdk/sce/crt0 2, main/gamedata 4, object/objnodes 1, render/fogman 10, render/lightman 2, sce/libm/libm 6, sound/banksys 1, sound/crowdsys 1, sound/icepick/worldtrigger 7, sound/icepick/worldtriggermanager 1, sound/midisys 1, sound/musicsys 10, sound/speechsys 4, sound/streamsys 2, ui/replayoverlay 1, util/menu 3

**Mixed units ($f4 / other)**: _Unknown/tu_001C7E90 2/6, _Unknown/tu_001EA408 1/30, ai/boarder 2/6, bx/text_00127298 1/13, bx/text_001CC088 2/2, bx/text_00259030 10/2, render/bxps2tex 5/1, render/ps2graphicsman 20/62, snd/ps2/dtsencoder 2/5, sound/bxaudio 41/13, ui/hudoverlay 5/4, ui/overlayman 5/10

**Functions that mix them ($f4 / other)**: func_001C9740 2/1, func_001EB0A8 1/16, func_00130B98__21cAIUnknown3E0Part1C20 1/7, func_001CC190 2/2, func_0025A160 2/2, DrawSprite__15cPS2GraphicsManRC8t4VectorRC8t2VectorT2T2RC5tARGB 1/9, FlipDisplayBuffers__15cPS2GraphicsManbb 3/1, func_001DFF88 1/3, func_002D76D0 1/1, func_002D7F38 1/1, func_0020E730 1/1, func_001A2C40 1/1, func_001B1278 4/2

## 2. Is $f4 just the first free register?

No, going by the counts: a register of $f0-$f3 is free after 169 of the 173 conversions, and $f0 itself after 126. (The other registers are not always the lowest free one either: 183 of 338 are.)

Control: the C++ units of this worktree, compiled by our compiler, have 68 `cvt.w.s`+`mfc1` pairs, none through $f4: $f0 19, $f1 36, $f2 12, $f7 1.

Functions with only other-register conversions that already match: 5. So retail has plain casts as well, and the helper is not a replacement for every cast.

## 3. SNDI_ftoiround

Not found: no $f4 site has 0.5/-0.5 and a compare before it. What does precede it: `* 10000.0f + 5.0f` (tu_001551C0), an inlined ceiling (`fTrunc`, compare, `+ 1.0f`; railmannode, tu_00198810), and grid lookups `(x - origin + size) / size`.

## 4. Functions with `cvt.w.s $f4`

Tested with the helper, uncommitted and reverted: OnUpdate__17cCountdownHandlerR3cAI, func_00155BB8__14cAIUnknown5820f and func_00155CD0__14cAIUnknown5820f match; func_001160F8__8cAIWorldRC6t4vect got lower.

Partials (20):

| unit | function | sites | now |
|---|---|---|---|
| _Unknown/tu_001551C0 | `func_00155440__14cAIUnknown5820` | 1 | 79.8% |
| _Unknown/tu_001551C0 | `func_001554C0__14cAIUnknown5820` | 1 | 78.5% |
| _Unknown/tu_001551C0 | `func_00155BB8__14cAIUnknown5820f` | 4 | 61.5% |
| _Unknown/tu_001551C0 | `func_00155C60__14cAIUnknown5820if` | 2 | 48.8% |
| _Unknown/tu_001551C0 | `func_00155CD0__14cAIUnknown5820f` | 4 | 69.5% |
| ai/aistate | `OnUpdate__17cCountdownHandlerR3cAI` | 1 | 91.9% |
| ai/aiworld | `func_001160F8__8cAIWorldRC6t4vect` | 2 | 57.1% |
| ai/boarder | `func_0011D438__8cBoarder` | 2 | 35.9% |
| object/railmannode | `__10cBoostNodeiiP15tInstanceRecordP14tMakeBoostData` | 1 | 35.6% |
| object/railmannode | `__12cTexFlipNodeiP15tInstanceRecordP16tMakeTexFlipData` | 2 | 61.2% |
| object/railmannode | `__13cDebounceNodeiP15tInstanceRecordPC17tMakeDebounceData` | 1 | 66.7% |
| object/railmannode | `__13cUVScrollNodeiiP15tInstanceRecordP17tMakeUVScrollData` | 1 | 55.4% |
| object/railmannode | `func_00142C78__8cTexFlipi` | 1 | 95.8% |
| object/railmannode | `signal__10cTimerNodeif` | 1 | 81.1% |
| object/railmannode | `signal__12cCrackedNodeif` | 1 | 79.4% |
| object/railmannode | `signal__12cTexFlipNodeif` | 1 | 75.8% |
| object/railmannode | `signal__20cUVScrollTexFlipNodeif` | 1 | 68.4% |
| render/bxps2tex | `AddClearPacket__10cPS2TexManiRC5tARGBRPUl` | 4 | 25.8% |
| sound/bxaudio | `func_0021A6F0__FP8cBoarder` | 1 | 98.8% |
| sound/bxaudio | `func_0021A710__FP8cBoarder` | 1 | 85.8% |

No C++ body yet (53):

| unit | function | sites |
|---|---|---|
| _Unknown/tu_00168720 | `func_0016A9D8` | 2 |
| _Unknown/tu_00168720 | `func_0016AE68` | 2 |
| _Unknown/tu_00198810 | `__15cAnimObjectNodeiiP15tInstanceRecordP15tAnimObjectDataii` | 1 |
| _Unknown/tu_00198810 | `func_0019A5A8` | 1 |
| _Unknown/tu_00198810 | `func_0019A778` | 1 |
| _Unknown/tu_00198810 | `signal__15cAnimObjectNodeif` | 1 |
| _Unknown/tu_001C7E90 | `func_001C9740` | 2 |
| _Unknown/tu_001EA408 | `func_001EB0A8` | 1 |
| _Unknown/tu_002008F8 | `func_002008F8__FP17cObjUnknown346488` | 4 |
| _Unknown/tu_0025EDF0 | `func_00260278__FP17cObjUnknown346488PC14cAIUnknownViewi` | 2 |
| bx/text_00127298 | `func_00130B98__21cAIUnknown3E0Part1C20` | 1 |
| bx/text_00194138 | `func_001957D8` | 2 |
| bx/text_00194138 | `func_00195A48` | 2 |
| bx/text_001CC088 | `func_001CC190` | 2 |
| bx/text_00259030 | `func_00259030` | 2 |
| bx/text_00259030 | `func_00259330` | 2 |
| bx/text_00259030 | `func_0025A160` | 2 |
| bx/text_00259030 | `func_0025AFF8` | 2 |
| bx/text_00259030 | `func_0025B878` | 2 |
| fe/fe3dstates_character | `func_00285230` | 3 |
| main/loadmodules | `func_0024A188` | 3 |
| main/loadmodules | `func_0024BBD0` | 6 |
| object/railmannode | `func_0013FDD0` | 2 |
| object/railmannode | `func_001400D8` | 1 |
| object/railmannode | `func_001430B8` | 1 |
| object/railmannode | `func_00144938` | 1 |
| object/railmannode | `func_00145458` | 1 |
| object/railmannode | `func_001460F0` | 1 |
| object/railmannode | `func_001462D0` | 1 |
| object/railmannode | `func_001466B8` | 1 |
| object/railmannode | `func_001478F0` | 1 |
| render/bxps2tex | `func_001C0DA8__10cPS2TexMan` | 1 |
| render/ps2bezierman | `func_001D9F58` | 6 |
| render/ps2bezierman | `func_001DA5C8` | 6 |
| render/ps2graphicsman | `DrawSprite__15cPS2GraphicsManRC8t4VectorRC8t2VectorT2T2RC5tARGB` | 1 |
| render/ps2graphicsman | `FlipDisplayBuffers__15cPS2GraphicsManbb` | 3 |
| render/ps2graphicsman | `func_001DC3E0` | 4 |
| render/ps2graphicsman | `func_001DCE08` | 4 |
| render/ps2graphicsman | `func_001DFF88` | 1 |
| render/ps2graphicsman | `func_001E1730` | 3 |
| render/ps2graphicsman | `func_001E89C0` | 4 |
| snd/ps2/dtsencoder | `func_002D76D0` | 1 |
| snd/ps2/dtsencoder | `func_002D7F38` | 1 |
| sound/bxaudio | `func_0020E730` | 1 |
| sound/bxaudio | `func_0020EE58__8cBXAudioif` | 1 |
| sound/bxaudio | `func_00216D58` | 16 |
| sound/bxaudio | `func_002174F8` | 16 |
| sound/bxaudio | `func_0021A6A8__FP8cBoarder` | 1 |
| sound/bxaudio | `func_0021AE90__FP15tAudioUnknown50P8cBoarderPiT2` | 4 |
| ui/hudoverlay | `func_001A2C40` | 1 |
| ui/hudoverlay | `func_001A88F8__11cHUDOverlay` | 4 |
| ui/overlayman | `func_001B0998` | 1 |
| ui/overlayman | `func_001B1278` | 4 |
