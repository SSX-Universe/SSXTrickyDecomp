# Borders of the units made from the undivided asm below 0x2C6000

The `bx/text_` segments held game code that no unit covered. They are now units, most of them placeholders named by the
address of their first function. A segment was divided only where the executable shows the end of a file, and a part
was given to the unit beside it only with a sign that both are one file. The unit names say nothing about the original
file names.

What GCC writes into `.text` for one file: its functions, `_GLOBAL_$D$` and `_GLOBAL_$I$` (the static initialiser),
inline functions and type info (`__tf`), then the file's own copies of static helpers and of `__builtin_delete`. The
linker keeps one copy per file of these last ones: the 15-instruction `__builtin_delete` body is there 129 times below
0x2C6000. So each marks a separate file, near its end.

The reverse is no proof: a file that calls `operator delete` without a copy of its own need not be part of the next
one. `main/courseresolve_common` is a file of its own (it ends with type info 0x255568), its destructor 0x252220 calls
operator delete, and it has no copy. 99 units have every copy they need; the others without one are
`gamesock/string_` and three units at 0x2B6AE0-0x2B79F8. A missing copy only supports a join that another sign proves
(`util/courseresolve` stands on its list of type names, with the missing copy beside it).

Signs, strongest first: static initialiser; type info and vtables; per-file copies; `.rodata` order; the order of the
same functions in SSX 3. The last two only support a border. Alignment alone was not used. `_Unknown/unk_` units came
from splat's empty functions and are no evidence of a file.

## New units

"Open" means there is no sign of a border on that side: the code may belong to the same file as the unit named there.

| Range | Unit | Sign for its start | Open towards |
|---|---|---|---|
| 1000B8-102FB0 | `_Unknown/tu_001000B8` | crt0's own object ends: entry, _exit and _root are Sony's; from here on the code works on cBxReplayFrame and the riders' AI classes | - |
| 102FB0-105BC0 | `_Unknown/tu_00102FB0` | static initialiser 0x102E00; per-file inline copy 0x102F80 end the file before it | - |
| 105DC0-106500 | `_Unknown/tu_00105DC0` | none: it starts where the unit before ends | `_Unknown/tu_00105BC0` |
| 106500-1065C8 | `_Unknown/tu_00106500` | static initialiser 0x106480 ends the file before it | - |
| 1065C8-106668 | `_Unknown/tu_001065C8` | static initialiser 0x106548 ends the file before it | `_Unknown/tu_00106668` |
| 106A00-106DC0 | `_Unknown/tu_00106A00` | none: it starts where the unit before ends | `_Unknown/tu_00106668` |
| 106DC0-107628 | `_Unknown/tu_00106DC8` | static initialiser 0x106D18 ends the file before it | `_Unknown/tu_00107628` |
| 107730-108110 | `_Unknown/tu_00107730` | none: it starts where the unit before ends | `_Unknown/tu_00107628` |
| 108110-108310 | `_Unknown/tu_00108110` | static initialiser 0x108090 ends the file before it | - |
| 108310-108378 | `_Unknown/tu_00108310` | static initialiser 0x108290 ends the file before it | `_Unknown/tu_00108378` |
| 109858-10AFE0 | `_Unknown/tu_00109858` | static initialiser 0x1096A8; per-file inline copy 0x109828 end the file before it | - |
| 10AFE0-10B068 | `_Unknown/tu_0010AFE8` | static initialiser 0x10AF18; per-file inline copy 0x10AFB0 end the file before it | - |
| 10B068-10C198 | `_Unknown/tu_0010B068` | static initialiser 0x10AFE8 ends the file before it | - |
| 10C198-1108F0 | `_Unknown/tu_0010C198` | static initialiser 0x10C0A0; per-file inline copy 0x10C168 end the file before it | - |
| 115A30-115DB8 | `_Unknown/tu_00115A30` | none: it starts where the unit before ends | `_Unknown/tu_00115100` |
| 1166F0-116828 | `_Unknown/tu_001166F0` | static initialiser 0x1165C8; type info 0x1166A0 end the file before it | - |
| 123A88-123FC8 | `_Unknown/tu_00123A88` | type info 0x123A48 (18); per-file copy of __builtin_delete 0x123238 end the file before it | - |
| 123FC8-126948 | `_Unknown/tu_00123FC8` (joined 2026-12-24) | static initialiser 0x123F48 ends the file before it | - |
| 126948-126FC0 | `_Unknown/tu_00126948` | static initialiser 0x126888; per-file inline copy 0x126918 end the file before it | `_Unknown/tu_00126FC0` |
| 127298-128470 | `_Unknown/tu_00127298` | none: it starts where the unit before ends | `_Unknown/tu_00126FC0` |
| 128470-12C0E8 | `_Unknown/tu_00128470` | static initialiser 0x1283F0 ends the file before it | - |
| 12C0E8-132648 | `ai/boarderrender` (start; `_Unknown/tu_0012C0E8` until the join of 2026-12-24) | static initialiser 0x12BFF0; per-file inline copy 0x12C0B8 end the file before it | - |
| 1371E0-138210 | `ai/cmpturn` | type info 0x137040; per-file copy of __builtin_delete 0x1371A0 end the file before it | - |
| 13D6C0-14AAA0 | `object/railmannode` | type info 0x13D680 (3) ends the file before it | - |
| 14FA00-150670 | `_Unknown/tu_0014FA00` | none: it starts where the unit before ends | `_Unknown/tu_0014F608` |
| 150670-150E38 | `_Unknown/tu_00150670` | per-file copy of __builtin_delete 0x150630 ends the file before it | `ai/player` |
| 1537D0-154578 | `_Unknown/tu_001537D0` | type info 0x153758 (2); per-file copy of __builtin_delete 0x153718 end the file before it | - |
| 154578-154688 | `_Unknown/tu_00154578` | static initialiser 0x1544C0; per-file inline copy 0x154548 end the file before it | `_Unknown/tu_00154688` |
| 15ADA8-15F060 | `_Unknown/tu_0015ADA8` | type info 0x15AD68 (3); per-file copy of __builtin_delete 0x15ACD8 end the file before it | `_Unknown/tu_0015F060` (0x15EE30 shares class cAIUnknown46C0 with it) |
| 161720-1617A0 | `_Unknown/tu_00161720` | static initialiser 0x1616A0 ends the file before it | `main/gamedata` |
| 166840-167208 | `_Unknown/tu_00166840` | none: it starts where the unit before ends | `main/gamedata` |
| 167208-168360 | `_Unknown/tu_00167208` | static initialiser 0x167180 ends the file before it | - |
| 16B9A0-16BCB0 | `_Unknown/tu_0016B9A0` | per-file copy of __builtin_delete 0x16B960 ends the file before it | `_Unknown/tu_0016BCB0` (0x16BBA0 shares class tAIUnknown320C with it) |
| 16DD68-16DF80 | `_Unknown/tu_0016DD68` | static initialiser 0x16DBE8; type info 0x16DCE8 (2); per-file copy of __builtin_delete 0x16DD28 end the file before it | - |
| 16DF80-16E4C0 | `_Unknown/tu_0016DF80` | static initialiser 0x16DE00; type info 0x16DF00 (2); per-file copy of __builtin_delete 0x16DF40 end the file before it | `_Unknown/tu_0016E4C0` |
| 16E518-16E6B0 | `_Unknown/tu_0016E518` | none: it starts where the unit before ends | `_Unknown/tu_0016E4C0` |
| 16E6B0-16E870 | `_Unknown/tu_0016E6B0` | static initialiser 0x16E630 ends the file before it | - |
| 16E870-16E8F0 | `_Unknown/tu_0016E870` | static initialiser 0x16E6F0; type info 0x16E7F0 (2); per-file copy of __builtin_delete 0x16E830 end the file before it | - |
| 16E8F0-170470 | `_Unknown/tu_0016E8F0` | static initialiser 0x16E870 ends the file before it | - |
| 170470-1714C0 | `_Unknown/tu_00170470` | static initialiser 0x1703C0; per-file inline copy 0x170440 end the file before it | - |
| 1714C0-1720C0 | `_Unknown/tu_001714C0` | static initialiser 0x171308; type info 0x171410 (2); per-file copy of __builtin_delete 0x171480 end the file before it | - |
| 1720C0-1722E8 | `_Unknown/tu_001720C0` | static initialiser 0x171EE0; type info 0x171FE0 (2); per-file copy of __builtin_delete 0x172080 end the file before it | - |
| 1722E8-1731F8 | `_Unknown/tu_001722E8` | static initialiser 0x172168; type info 0x172268 (2); per-file copy of __builtin_delete 0x1722A8 end the file before it | - |
| 1731F8-1781C0 | `_Unknown/tu_001731F8` | static initialiser 0x1730E0; per-file inline copy 0x1731C8 end the file before it | - |
| 1790B0-179138 | `_Unknown/tu_001790B8` | static initialiser 0x178E40; type info 0x179028 (3); per-file copy of __builtin_delete 0x179070 end the file before it | - |
| 179138-1791B8 | `_Unknown/tu_00179138` | static initialiser 0x1790B8 ends the file before it | - |
| 1791B8-179238 | `_Unknown/tu_001791B8` | static initialiser 0x179138 ends the file before it | - |
| 179238-179860 | `input/inputmap` | static initialiser 0x1791B8 ends the file before it | `input/input` |
| 17CC48-17CF50 | `_Unknown/tu_0017CC48` | type info 0x17CBC8; per-file copy of __builtin_delete 0x17CC08 end the file before it | - |
| 1859C0-1861F0 | `util/courseresolve` (joined 2026-12-24) | static initialiser 0x1858C0; type info 0x185968; an inline destructor 0x1859B8 end the file before it | - |
| 18E850-18F020 | `replay/replay` (start; `_Unknown/tu_0018E850` until split pass 11) | static initialiser 0x18DE60; type info 0x18E798 (19); per-file copy of __builtin_delete 0x18E7D8 end the file before it | - |
| 196B18-196BE8 | `_Unknown/tu_00196B18` | static initialiser 0x196A58; type info 0x196AC8 end the file before it | - |
| 196BE8-196C50 | `_Unknown/tu_00196BE8` | static initialiser 0x196B18 ends the file before it | - |
| 196C50-196CB8 | `_Unknown/tu_00196C50` | static initialiser 0x196BE8 ends the file before it | - |
| 196CB8-196D88 | `_Unknown/tu_00196CB8` | static initialiser 0x196C50 ends the file before it | - |
| 196D88-196E58 | `_Unknown/tu_00196D88` | static initialiser 0x196CB8 ends the file before it | - |
| 196E58-196F28 | `_Unknown/tu_00196E58` | static initialiser 0x196D88 ends the file before it | - |
| 197DA0-1983D0 | `_Unknown/tu_00197DA0` | static initialiser 0x197C78; type info 0x197D30; per-file inline copy 0x197D70 end the file before it | `_Unknown/tu_001983D0` (0x197EF0 shares class cPathSys with it) |
| 19B0D0-19C788 | `_Unknown/tu_0019B0D0` | type info 0x19B090 (9); per-file copy of __builtin_delete 0x19AED0 end the file before it | - |
| 19C788-19C910 | `_Unknown/tu_0019C788` | static initialiser 0x19C778 ends the file before it | `render/font`: it calls operator delete and delete[] and has no copy, but one of the lists of four type names at 0x38C958 and 0x38C998 can be its own (joined and taken apart again on 2026-12-24) |
| 19E7A0-1A6BA0 | `ui/hudoverlay` (joined 2026-12-24) | static initialiser 0x19E6A0; per-file copy of __builtin_delete 0x19E760 end the file before it | - |
| 1C08A8-1C0CD8 | `_Unknown/tu_001C08A8` | SSX 3's order: render/bxps2ds (cGSPacket) ends, render/bxps2intc (cPS2IntC, saveRegisters 0x1C09D0, restoreRegisters, vif1IntcHandler) follows | - |
| 1C7290-1C7E90 | `object/objnodes` (joined 2026-12-24) | type info 0x1C7210; per-file copy of __builtin_delete 0x1C7250 end the file before it | - |
| 1D50B0-1D8BC8 | `_Unknown/tu_001D50B0` | static initialiser 0x1D4F80; per-file copy of __builtin_delete 0x1D5058 end the file before it | `render/particleman` (0x1D8488 shares class tNodeEffect with it) |
| 1D9BA8-1D9BE0 | `_Unknown/tu_001D9BA8` | static initialiser 0x1D9A68; type info 0x1D9AE8; per-file copy of __builtin_delete 0x1D9B68 end the file before it | - |
| 1F08D0-1F1520 | `_Unknown/tu_001F08D0` | type info 0x1F0808 (2); per-file copy of __builtin_delete 0x1F0878 end the file before it | - |
| 1F1520-1F8C98 | `_Unknown/tu_001F1520` | per-file copy of __builtin_delete 0x1F14E0 ends the file before it | `_Unknown/tu_001F8C98` |
| 1FB4E0-1FECC8 | `_Unknown/tu_001FB4E0` | static initialiser 0x1FB230; type info 0x1FB468 (2); per-file copy of __builtin_delete 0x1FB428 end the file before it | - |
| 1FECC8-1FF6F0 | `_Unknown/tu_001FECC8` | static initialiser 0x1FEC90 ends the file before it | `_Unknown/tu_001FF6F0` |
| 200390-2010C8 | `main/gamerender` (joined 2026-12-24) | type info 0x200300; per-file copy of __builtin_delete 0x200350 end the file before it | - |
| 2010C8-202520 | `_Unknown/tu_002010C8` (joined 2026-12-24) | static initialiser 0x201018; per-file inline copy 0x201098 end the file before it | - |
| 202520-203E88 | `_Unknown/tu_00202520` | static initialiser 0x2023A8; type info 0x2024A0 (2); per-file copy of __builtin_delete 0x2024E0 end the file before it | - |
| 203E88-203E98 | `_Unknown/tu_00203E88` | none: it starts where the unit before ends | `_Unknown/tu_00202520;`; `_Unknown/tu_00203E98` |
| 2057A0-2086D8 | `_Unknown/tu_00203E98` (end; `_Unknown/tu_002057A0` until the join of 2026-12-24) | end of file | the static initialiser 0x208540 and the copies 0x2085E8 to 0x208698 end the file | - |
| 2086D8-209C18 | `sound/asyncsys` (joined 2026-12-24) | static initialiser 0x208540; per-file copy of __builtin_delete 0x208698 end the file before it | - |
| 20D928-20DA50 | `sound/bxaudio` (start; `_Unknown/tu_0020D928` until split pass 11) | type info 0x20D898; per-file copy of __builtin_delete 0x20D8E8 end the file before it | - |
| 222998-222BA0 | `_Unknown/tu_00222998` | static initialiser 0x222888; type info 0x222908; per-file copy of __builtin_delete 0x222958 end the file before it | `sound/monitor` (0x222B10 shares class cMonitor with it) |
| 222F88-222FE8 | `sound/musicsys` (start; `_Unknown/tu_00222F88` until split pass 9) | type info 0x222EF8; per-file copy of __builtin_delete 0x222F48 end the file before it | - |
| 225A90-225FA0 | `_Unknown/tu_00225A90` | none: it starts where the unit before ends | `sound/musicsys` |
| 227B00-227B38 | `_Unknown/tu_00227B00` | type info 0x227A80 (2); per-file copy of __builtin_delete 0x227AC0 end the file before it | `sound/speechsys` |
| 228F88-228FB0 | `_Unknown/tu_00228F88` | static initialiser 0x228E38; type info 0x228EB8; per-file copy of __builtin_delete 0x228F48 end the file before it | `sound/streamsys` |
| 22A3C8-22A470 | `_Unknown/tu_0022A3C8` | type info 0x22A2F8; per-file copy of __builtin_delete 0x22A388 end the file before it | - |
| 22A470-22A6D8 | `_Unknown/tu_0022A470` | static initialiser 0x22A3C8 ends the file before it | `_Unknown/tu_0022A6D8` |
| 22E4E0-22E550 | `_Unknown/tu_0022E4E0` | static initialiser 0x22E420; per-file copy of __builtin_delete 0x22E4A0 end the file before it | `_Unknown/tu_0022E550` (not proved) |
| 22E5A8-22E6A8 | `_Unknown/tu_0022E550` (`_Unknown/tu_0022E5A8` until split pass 11) | none: it starts where the unit before ends | - |
| 22E6A8-2307F0 | `_Unknown/tu_0022E6A8` | static initialiser 0x22E628 ends the file before it | `_Unknown/tu_002307F0` |
| 2356A0-235D58 | `_Unknown/tu_002307F0` (`_Unknown/tu_002356A0` until split pass 11) | none: it starts where the unit before ends | - |
| 235F48-235FC8 | `_Unknown/tu_00235F48` | static initialiser 0x235DC8; per-file copy of __builtin_delete 0x235F08 end the file before it | - |
| 235FC8-236530 | `_Unknown/tu_00235FC8` | static initialiser 0x235F48 ends the file before it | `_Unknown/tu_00236530` |
| 236758-238AF0 | `_Unknown/tu_00236758` | none: it starts where the unit before ends | `_Unknown/tu_00236530` |
| 2391C8-239960 | `intersect/bxtree` | per-file copy of __builtin_delete 0x239188 ends the file before it | - |
| 239960-23B520 | `_Unknown/tu_00239960` | type info 0x2398E0; per-file inline copy 0x239930 end the file before it | `_Unknown/tu_0023B520` |
| 250420-251390 | `_Unknown/tu_00250428` | static initialiser 0x24FF58; type info 0x250328 (10); per-file copy of __builtin_delete 0x2503C8 end the file before it | - |
| 251390-251BA0 | `_Unknown/tu_00251390` | static initialiser 0x251238; per-file inline copy 0x2512C0 end the file before it | - |
| 256188-257810 | `_Unknown/tu_00256188` | type info 0x256138 ends the file before it | - |
| 257DC0-25C7C8 | `_Unknown/tu_00257DC0` | type info 0x257D00; per-file copy of __builtin_delete 0x257D80 end the file before it | `intersect/worldinttypes` |
| 25D7F0-25D948 | `_Unknown/tu_0025D7F0` | type info 0x25D7B0 ends the file before it | `intersect/worldline` |
| 25EC60-261120 | `_Unknown/tu_0025EC60` | type info 0x25EBE0; per-file inline copy 0x25EC30 end the file before it | - |
| 261120-2611B0 | `_Unknown/tu_00261120` | static initialiser 0x260EA8; type info 0x261060 (2); per-file copy of __builtin_delete 0x2610E0 end the file before it | `intersect/worldsphere` |
| 261B38-262960 | `fe/fe3dscene` (start) | type info 0x261AA8; per-file copy of __builtin_delete 0x261AF8 end the file before it | joined with `fe/fe3dscene`, see below |
| 269A70-269B08 | `fe/fe3danim` (start) | static initialiser 0x268C38; type info 0x269A20 (13); per-file copy of __builtin_delete 0x2695C8 end the file before it | joined with `fe/fe3danim`, see below |
| 26CDC8-26CF60 | `_Unknown/tu_0026CDC8` | type info 0x26CD48; per-file inline copy 0x26CD98 end the file before it | `_Unknown/tu_0026CF60` |
| 26D1C0-26D3B8 | `_Unknown/tu_0026CF60` (end; `_Unknown/tu_0026D1C0` until the join of 2026-12-24) | end of file | the static initialiser 0x26D260 and the copies 0x26D348, 0x26D358 and 0x26D378 end the file | - |
| 26FE50-270038 | `_Unknown/tu_0026FE50` | type info 0x26FE00 (8); per-file copy of __builtin_delete 0x26FD88 end the file before it | `_Unknown/tu_00270038` |
| 2714C0-2715C8 | `_Unknown/tu_002714C0` | none: it starts where the unit before ends | `_Unknown/tu_00270328`; `fe/fe3dstate` |
| 2B7118-2B71D0 | `_Unknown/tu_002B7118` | type info 0x2B7080; per-file inline copy 0x2B70C0 end the file before it | `_Unknown/tu_002B71D0` |
| 2B79F8-2B7EF0 | `_Unknown/tu_002B79F8` | type info 0x2B7950; per-file inline copy 0x2B79A0 end the file before it | `gamesock/string_` (which starts at 0x2B7EF0, class CString, since split pass 9) |

## `bx/appman` divided at 0x17C530

`cAppMan`'s destructor and type info are there twice (0x17C488 and 0x17C4B0; 0x17CBA0 and 0x17CBC8), and so is the
per-file copy of `__builtin_delete` (0x17C4F0 and 0x17CC08, the same bytes). GCC writes each of these once per file, after
the file's functions. The first set ends `cApplication`'s file (0x17B748-0x17C52F, with the static initialiser at
0x17C1D8), now `_Unknown/tu_0017B748`. `cAppMan`'s own functions follow from 0x17C530 and keep the name `bx/appman`.

## Parts that join an existing unit

The start of a part that joins the unit after it has its own sign, given in the last column.

| Range | Unit | Kind | Sign that it is one file | Sign for the start |
|---|---|---|---|---|
| 114B20-114C00 | `ai/ai` (end) | class or vtable | type info of cPreAI and inline copies; rodata chunk 93 is used on both sides (ai/ai and 0x114C00) | - |
| 1150B0-115100 | `ai/ai` (end) | end of file | only what GCC writes at the end of a file, after the unit's functions: type info | - |
| 115DB8-115E28 | `ai/aiworld` (start) | class or vtable | `cAIWorld`'s functions (0x115DF0 here) lie on both sides and nowhere else | static initialiser 0x115CE8 ends the file before it |
| 116668-1166F0 | `ai/aiworld` (end) | class or vtable | `cAIWorld`'s functions (0x1166A0 here) lie on both sides and nowhere else | - |
| 137098-1371E0 | `ai/boarderrender` (end) | end of file | only what GCC writes at the end of a file, after the unit's functions: inline copies, per-file copy of __builtin_delete | - |
| 13A758-13A840 | `ai/computer` (end) | end of file | only what GCC writes at the end of a file, after the unit's functions: inline copies, per-file copy of __builtin_delete, type info | - |
| 13A840-13A8E0 | `object/counternode` (start) | class or vtable | `cControllerNode`'s functions (0x13A840 here) lie on both sides and nowhere else | per-file copy of __builtin_delete 0x13A788 and type info of cComputerState 0x13A7C8 end the file before it |
| 13B748-13B8C0 | `object/counternode` (end) | class or vtable | `cControllerNode`'s functions (0x13B7D8 here) lie on both sides and nowhere else | - |
| 13B8C0-13BAD8 | `object/scriptnode` (start) | class or vtable | `cScriptNode`'s functions (0x13B8C0 here) lie on both sides and nowhere else | static initialiser 0x13B578; type info 0x13B880 (6); per-file inline copy 0x13B750 end the file before it |
| 13D5C8-13D6C0 | `object/scriptnode` (end) | class or vtable | `cScriptNode`'s functions (0x13D5D0 here) lie on both sides and nowhere else | - |
| 1494F8-14AAA0 | `object/railmannode` (end) | end of file | only what GCC writes at the end of a file, after the unit's functions: the type info of all 25 classes of `object/railmannode.h`, last declared class first, with their inline copies between (0x149218-0x149EE0), then that of their state classes and the copy of `cReplayRecordHeader`'s (0x14A0C0-0x14AAA0). Compiled as one file, ours writes the same type info | static initialiser 0x149198 ends the functions before it |
| 14F020-14F608 | `main/lessonman` (end) | class or vtable | `cLoadLessonHandler`'s functions (0x14F4B8 here) lie on both sides and nowhere else | - |
| 1536C8-1537D0 | `ai/player` (end) | end of file | only what GCC writes at the end of a file, after the unit's functions: inline copies, per-file copy of __builtin_delete, type info | - |
| 155120-1551C0 | `_Unknown/tu_00154688` (end) | class or vtable | `cTrickInfo`'s functions (0x155140 here) lie on both sides and nowhere else | - |
| 156900-157D58 | `_Unknown/tu_001551C0` (end) | class or vtable | `cRiderMetrix`'s functions (0x157C50 here) lie on both sides and nowhere else | - |
| 157D58-157DA0 | `_Unknown/tu_00157DA0` (start) | class or vtable | `tAnimMemBank`'s functions (0x157D58 here) lie on both sides and nowhere else | the initialiser at 0x157CB0 ends the file before it |
| 161528-161720 | `_Unknown/tu_0015F060` (end) | class or vtable | `cAIUnknown46C0`'s functions (0x161640 here) lie on both sides and nowhere else | - |
| 168688-169E38 | `_Unknown/tu_00168360` (end) | one file, joined 2026-12-24 | `cRaceOpening`'s functions lie on both sides of 0x168720; the type names that code after it needs (cBoarderCache, cAppMan) stand once, at 0x37B300, before that code's const tables; its objects (0x32ECF0) come before the first part's tables (0x32F380) in .data; compiled as one file, .text, .data and .rodata have retail's bytes and sizes | - |
| 16B960-16B9A0 | `_Unknown/tu_00168360` (end) | end of file | only what GCC writes at the end of a file, after the unit's functions: per-file copy of __builtin_delete | - |
| 16DCC0-16DD68 | `_Unknown/tu_0016D990` (end) | end of file | only what GCC writes at the end of a file, after the unit's functions: inline copies, per-file copy of __builtin_delete, type info | - |
| 177EC0-177F00 | `_Unknown/tu_001731F8` (end) | class or vtable | `cBxCamera`'s functions (0x177EC0 here) lie on both sides and nowhere else | - |
| 178078-1781C0 | `_Unknown/tu_001731F8` (end) | end of file | only what GCC writes at the end of a file, after the unit's functions: inline copies, per-file copy of __builtin_delete | - |
| 1781C0-178240 | `camera/camcontrol` (start) | class or vtable | `cCamControl`'s functions (0x1781C0 here) lie on both sides and nowhere else | type info 0x178038 (5); per-file copy of __builtin_delete 0x178180 end the file before it |
| 178DC8-178FA0 | `camera/camcontrol` (end) | class or vtable | `cCamControl`'s functions (0x178F50 here) lie on both sides and nowhere else | - |
| 179068-1790B0 | `camera/camcontrol` (end) | end of file | only what GCC writes at the end of a file, after the unit's functions: per-file copy of __builtin_delete | - |
| 17A208-17A420 | `input/input` (end) | class or vtable | `cInput`'s functions (0x17A3A0 here) lie on both sides and nowhere else | - |
| 17ABC0-17AC40 | `input/padcache` (end) | end of file | only what GCC writes at the end of a file, after the unit's functions: per-file copy of __builtin_delete | - |
| 17AC40-17AD10 | `_Unknown/tu_0017AD10` (start) | class or vtable | `cPS2Device`'s functions (0x17AC40 here) lie on both sides and nowhere else | type info 0x17AB80; per-file copy of __builtin_delete 0x17AC00 end the file before it |
| 17CC08-17CC48 | `bx/appman` (end) | end of file | only what GCC writes at the end of a file, after the unit's functions: per-file copy of __builtin_delete | - |
| 17CF50-17CFE0 | `bx/bxobjnode` (start) | class or vtable | cBxObjNode's constructors; rodata chunk 402 is the unit's | SSX 3's util/bxustr has the string functions 0x17CC48-0x17CF18 in this order (strlen, strcpy, strncpy, ..., strtolower); cBxObjNode's constructors follow |
| 1819F8-181AD0 | `main/game` (end) | end of file | only what GCC writes at the end of a file, after the unit's functions: type info | - |
| 181F18-1820B0 | `main/game` (end) | end of file | only what GCC writes at the end of a file, after the unit's functions: inline copies, per-file copy of __builtin_delete, type info | - |
| 182170-182418 | `bx/ps2main` (start) | SSX 3 order | callWithFpuSaved, in SSX 3's bx/ps2main | - |
| 182CC8-182D08 | `bx/ps2main` (end) | end of file | only what GCC writes at the end of a file, after the unit's functions: per-file copy of __builtin_delete | - |
| 184508-1845A0 | `main/loadscreens` (end) | end of file | only what GCC writes at the end of a file, after the unit's functions: inline copies, per-file copy of __builtin_delete | - |
| 186170-1861F0 | `util/courseresolve` (end) | end of file | only what GCC writes at the end of a file, after the unit's functions: per-file copy of __builtin_delete | - |
| 1861F0-186268 | `_Unknown/tu_00186268` (start) | class or vtable | `cModelNameList`'s functions (0x1861F0 here) lie on both sides and nowhere else | type info 0x186118; per-file copy of __builtin_delete 0x1861B0 end the file before it |
| 186348-1864A0 | `_Unknown/tu_00186268` (end) | class or vtable | `cModelNameList`'s functions (0x186440 here) lie on both sides and nowhere else | - |
| 1864A0-1864F8 | `_Unknown/tu_001864F8` (start) | class or vtable | `cVideoModule`'s functions (0x1864A0 here) lie on both sides and nowhere else | per-file copy of __builtin_delete 0x186460 ends the file before it |
| 186B68-186BA8 | `_Unknown/tu_001864F8` (end) | end of file | only what GCC writes at the end of a file, after the unit's functions: per-file copy of __builtin_delete | - |
| 18E720-18E850 | `util/menu` (end) | class or vtable | `cMenuItem`'s functions (0x18E798 here) lie on both sides and nowhere else | - |
| 194138-1957B0 | `replay/replay` (end) | class or vtable | `cHighlight`'s functions (0x1956C0 here) lie on both sides and nowhere else | - |
| 1957B0-196128 | `_Unknown/tu_00196128` (start) | class or vtable | `cTextBlock`'s functions (0x1957B0 here) lie on both sides and nowhere else | static initialiser 0x1955E8; per-file copy of __builtin_delete 0x195770 end the file before it |
| 1961E8-196700 | `_Unknown/tu_00196128` (end) | class or vtable | `cTextBlock`'s functions (0x196530 here) lie on both sides and nowhere else | - |
| 196758-196990 | `path/aipath` (end) | class or vtable | `cAIPath`'s functions (0x196940 here) lie on both sides and nowhere else | - |
| 196A58-196B18 | `_Unknown/tu_00196990` (end) | class or vtable | `cEventPath`'s functions (0x196AC8 here) lie on both sides and nowhere else | - |
| 196F28-197910 | `path/pathsys` (start) | class or vtable | `cPath`'s functions (0x196F28 here) lie on both sides and nowhere else | static initialiser 0x196E58 ends the file before it |
| 197CF0-197DA0 | `path/pathsys` (end) | class or vtable | `cPath`'s functions (0x197D30 here) lie on both sides and nowhere else | - |
| 198688-198810 | `_Unknown/tu_001983D0` (end) | class or vtable | `cPathSys`'s functions (0x1986D8 here) lie on both sides and nowhere else | - |
| 19E6A0-19E7A0 | `render/font` (end) | end of file | only what GCC writes at the end of a file, after the unit's functions: its static initialiser, per-file copy of __builtin_delete | - |
| 1A6B38-1A6BA0 | `ui/hudoverlay` (end) | class or vtable | `cHUDOverlay`'s functions (0x1A6B38 here) lie on both sides and nowhere else | - |
| 1C0210-1C0340 | `ui/overlayman` (end) | class or vtable | `cOverlayMan`'s functions (0x1C0260 here) lie on both sides and nowhere else | - |
| 1C0340-1C03E8 | `render/bxps2ds` (start) | class or vtable | `cGSPacket`'s functions (0x1C0340 here) lie on both sides and nowhere else | type info 0x1C0260 (2); per-file copy of __builtin_delete 0x1C02E8 end the file before it |
| 1C04F8-1C08A8 | `render/bxps2ds` (end) | SSX 3 order | cGSPacket methods in the order of SSX 3 render/bxps2ds | - |
| 1C7210-1C7290 | `render/bxps2tex` (end) | class or vtable | `tPS2DrawState`'s functions (0x1C7210 here) lie on both sides and nowhere else | - |
| 1C7E08-1C7E90 | `object/objnodes` (end) | class or vtable | `cTerrainObjNode`'s functions (0x1C7E40 here) lie on both sides and nowhere else | - |
| 1C9AF0-1C9B20 | `visualfx/snowfall` (end) | inline copies | per-file inline copy behind the unit's initialiser 0x1C9A18 and type info | - |
| 1C9B20-1C9B60 | `render/fogman` (start) | class or vtable | rodata chunk 525 at 0x1C9B20 | static initialiser 0x1C9A18; type info 0x1C9A98; per-file inline copy 0x1C9AF0 end the file before it |
| 1CAD28-1CAEF8 | `render/fogman` (end) | class or vtable | `cFogVolume`'s functions (0x1CAE08 here) lie on both sides and nowhere else | - |
| 1CAFD0-1CB078 | `_Unknown/tu_001CAEF8` (end) | end of file | only what GCC writes at the end of a file, after the unit's functions: its static initialiser | - |
| 1CB078-1CB300 | `object/keyframeanim` (start) | class or vtable | `cAnimFrame`'s functions (0x1CB078 here) lie on both sides and nowhere else | static initialiser 0x1CAFD0 ends the file before it |
| 1CBA68-1CBBC8 | `object/keyframeanim` (end) | class or vtable | `cAnimFrame`'s functions (0x1CBAA0 here) lie on both sides and nowhere else | - |
| 1CBBC8-1CBDB8 | `object/lensfx` (start) | class or vtable | rodata chunk 530 at 0x1CBBC8 | type info 0x1CBB88 (5); per-file copy of __builtin_delete 0x1CBAF8 end the file before it |
| 1CE400-1CE490 | `render/lightman` (end) | end of file | only what GCC writes at the end of a file, after the unit's functions: per-file copy of __builtin_delete, type info | - |
| 1CE490-1CE580 | `main/memcard` (start) | class or vtable | `cMCOverlayManager`'s functions (0x1CE490 here) lie on both sides and nowhere else | type info 0x1CE410; per-file copy of __builtin_delete 0x1CE450 end the file before it |
| 1D3B08-1D3B88 | `main/memcard` (end) | class or vtable | `cMCOverlayManager`'s functions (0x1D3B08 here) lie on both sides and nowhere else | - |
| 1D3B88-1D3BB0 | `ui/mockupeditor` (start) | class or vtable | `cMockupItem`'s functions (0x1D3B88 here) lie on both sides and nowhere else | static initialiser 0x1D39A0; type info 0x1D3B08; per-file copy of __builtin_delete 0x1D3B48 end the file before it |
| 1D4F80-1D50B0 | `ui/mockupeditor` (end) | end of file | only what GCC writes at the end of a file, after the unit's functions: inline copies, its static initialiser, per-file copy of __builtin_delete | - |
| 1D9A68-1D9BA8 | `render/particleman` (end) | class or vtable | `cParticleMan`'s functions (0x1D9AE8 here) lie on both sides and nowhere else | - |
| 1D9BE0-1D9C40 | `render/ps2bezierman` (start) | class or vtable | `cPS2BezierMan`'s functions (0x1D9BE0 here) lie on both sides and nowhere else | static initialiser 0x1D9BA8 ends the file before it |
| 1DB898-1DB908 | `render/ps2bezierman` (end) | class or vtable | `cPS2BezierMan`'s functions (0x1DB8B8 here) lie on both sides and nowhere else | - |
| 1EA318-1EA408 | `render/ps2graphicsman` (end) | end of file | only what GCC writes at the end of a file, after the unit's functions: inline copies, per-file copy of __builtin_delete, type info | - |
| 1EB580-1EB5D0 | `_Unknown/tu_001EA408` (end) | class or vtable | `cPS2LensFXObjNode`'s functions (0x1EB580 here) lie on both sides and nowhere else | - |
| 1EB5D0-1EB6B8 | `ui/replayoverlay` (start) | class or vtable | rodata chunk 546 at 0x1EB5D0 | type info 0x1EB580 ends the file before it |
| 1F0858-1F08D0 | `ui/replayoverlay` (end) | end of file | only what GCC writes at the end of a file, after the unit's functions: inline copies, per-file copy of __builtin_delete | - |
| 1FA090-1FA108 | `_Unknown/tu_001F8C98` (end) | end of file | only what GCC writes at the end of a file, after the unit's functions: its static initialiser, per-file copy of __builtin_delete | - |
| 1FB230-1FB4E0 | `object/splinepathnode` (end) | class or vtable | `cSplinePathNode`'s functions (0x1FB368 here) lie on both sides and nowhere else | - |
| 200350-200390 | `_Unknown/tu_001FF6F0` (end) | end of file | only what GCC writes at the end of a file, after the unit's functions: per-file copy of __builtin_delete | - |
| 201018-2010C8 | `_Unknown/tu_002008F8` (end) | end of file | only what GCC writes at the end of a file, after the unit's functions: inline copies, its static initialiser | - |
| 202478-202520 | `_Unknown/tu_002010C8` (end) | end of file | only what GCC writes at the end of a file, after the unit's functions: inline copies, per-file copy of __builtin_delete, type info | - |
| 208C48-209C18 | `sound/asyncsys` (end) | class or vtable | `cAsyncSys`'s functions (0x209AF0 here) lie on both sides and nowhere else | - |
| 209C18-209F70 | `sound/bankmanager` (start) | class or vtable | `cBankInstance`'s functions (0x209C18 here) lie on both sides and nowhere else | type info 0x209AF0; per-file copy of __builtin_delete 0x209BD8 end the file before it |
| 20A6B0-20A888 | `sound/bankmanager` (end) | class or vtable | `cBankManager`'s functions (0x20A7B8 here) lie on both sides and nowhere else | - |
| 20A888-20BB98 | `sound/bankmonitor` (start) | SSX 3 order | 0x20A888 is SSX 3's `__20cBankMonitorInstance`, in the same unit there | type info 0x20A7B8; per-file copy of __builtin_delete 0x20A848 end the file before it |
| 20C200-20C560 | `sound/bankmonitor` (end) | class or vtable | `cBankMonitor`'s functions (0x20C468 here) lie on both sides and nowhere else; the copies 0x20C4B8, 0x20C4F8 and 0x20C538 end the file | - |
| 20D2D8-20D928 | `sound/banksys` (end) | class or vtable | `cBankSys`'s functions (0x20D898 here) lie on both sides and nowhere else | - |
| 21E6E0-21E8A0 | `sound/bxaudio` (end) | class or vtable | type info of cBXAudio at 0x21E6E8, then inline destructors and the per-file copy of __builtin_delete | - |
| 21E8A0-21E8D8 | `sound/controller` (start) | class or vtable | `cController`'s functions (0x21E8A0 here) lie on both sides and nowhere else | static initialiser 0x21E598; type info 0x21E6E8; per-file copy of __builtin_delete 0x21E860 end the file before it |
| 21EB70-21ECA8 | `sound/controller` (end) | class or vtable | `cController`'s functions (0x21EC58 here) lie on both sides and nowhere else | - |
| 21ECA8-21EFB0 | `sound/crowdsys` (start) | SSX 3 order | tCrowdFileList and tCrowdInstance, in SSX 3's sound/crowdsys | static initialiser 0x21EBD8; type info 0x21EC58 end the file before it |
| 2214D0-221668 | `sound/crowdsys` (end) | class or vtable | `cCrowdSys`'s functions (0x2214E8 here) lie on both sides and nowhere else | - |
| 221668-221A00 | `sound/midisys` (start) | class or vtable | `FileParser`'s functions (0x221668 here) lie on both sides and nowhere else | static initialiser 0x221428; type info 0x2214E8; per-file copy of __builtin_delete 0x221628 end the file before it |
| 222888-222998 | `sound/midisys` (end) | class or vtable | `cMidiSys`'s functions (0x222908 here) lie on both sides and nowhere else | - |
| 222C50-222F88 | `sound/monitor` (end) | class or vtable | `cMonitor`'s functions (0x222EF8 here) lie on both sides and nowhere else | - |
| 225FA0-225FD8 | `sound/ps2soundman` (start) | class or vtable | `cPS2SoundManager`'s functions (0x225FA8 here) lie on both sides and nowhere else | type info 0x225ED0; per-file copy of __builtin_delete 0x225F60 end the file before it |
| 2266A8-226848 | `sound/ps2soundman` (end) | class or vtable | `cSoundManager`'s functions (0x226788 here) lie on both sides and nowhere else | - |
| 226DD8-227960 | `sound/sndplayopts` (end) | class or vtable | `cSndPlayOpts`'s functions (0x2278D0 here) lie on both sides and nowhere else | - |
| 227960-2279C8 | `sound/soundsys` (start) | class or vtable | `cSoundSys`'s functions (0x227960 here) lie on both sides and nowhere else | per-file copy of __builtin_delete at 0x227920 ends the file before it |
| 227A78-227B00 | `sound/soundsys` (end) | class or vtable | `cSoundSys`'s functions (0x227A80 here) lie on both sides and nowhere else | - |
| 228AC0-228F88 | `sound/speechsys` (end) | class or vtable | `cSpeechSys`'s functions (0x228EB8 here) lie on both sides and nowhere else | - |
| 229AE8-22A3C8 | `sound/streamsys` (end) | class or vtable | `cStreamSys`'s functions (0x22A2F8 here) lie on both sides and nowhere else | - |
| 22BD68-22BE18 | `sound/icepick/worldtrigger` (end) | end of file | only what GCC writes at the end of a file, after the unit's functions: inline copies, its static initialiser | - |
| 22E4A0-22E4E0 | `sound/icepick/worldtriggermanager` (end) | end of file | only what GCC writes at the end of a file, after the unit's functions: per-file copy of __builtin_delete | - |
| 235DC8-235F48 | `_Unknown/tu_002307F0` (end; `_Unknown/tu_00235D58` until split pass 11) | end of file | only what GCC writes at the end of a file, after the unit's functions: inline copies, its static initialiser, per-file copy of __builtin_delete | - |
| 23D088-23D148 | `_Unknown/tu_0023B520` (end) | class or vtable | `cAsyncBigFile`'s functions (0x23D088 here) lie on both sides and nowhere else | - |
| 23D148-23D160 | `bx/blockman` (start) | class; per-file copies | `cBlockMan`'s constructor stands right before its `init`; the type info of `cAsyncBigFile` (0x23D088) and two per-file copies of operator delete (0x23D0C8, 0x23D108) end the file before it | - |
| 23D738-23D908 | `util/bxmemcard` (end) | SSX 3 order | SSX 3's util/bxmemcard order: DeleteInstance, asciiToShiftJIS, shiftJISToAscii | - |
| 23D908-23D940 | `util/bxps2memcard` (start) | class or vtable | `cPS2MemCard`'s functions (0x23D908 here) lie on both sides and nowhere else | SSX 3's util/bxmemcard ends with shiftJISToAscii (0x23D868); cPS2MemCard's constructor belongs to util/bxps2memcard |
| 2400A8-2400F8 | `util/bxps2memcard` (end) | class or vtable | `cPS2MemCard`'s functions (0x2400A8 here) lie on both sides and nowhere else | - |
| 24FF58-250420 | `main/loadmodules` (end) | class or vtable | `cFlakeSpinnerLoad`'s functions (0x250298 here) lie on both sides and nowhere else | - |
| 251BA0-251BC8 | `intersect/aifwddiff` (start) | class or vtable | `cBxCache`'s functions (0x251BA0 here) lie on both sides and nowhere else | static initialiser 0x251B20 ends the file before it |
| 251EF8-2521E8 | `intersect/aifwddiff` (end) | class or vtable | `cBxCache`'s functions (0x252128 here) lie on both sides and nowhere else | - |
| 2521E8-252220 | `main/courseresolve_common` (start) | class or vtable | rodata chunk 661 at 0x2521E8 | type info 0x252128 (2); per-file copy of __builtin_delete 0x2521A8 end the file before it |
| 2555A8-2555E8 | `main/courseresolve_ps2` (start) | class or vtable | `cCourseResolve_PS2`'s functions (0x2555A8 here) lie on both sides and nowhere else | type info 0x255568 ends the file before it |
| 257810-2578C0 | `intersect/worldboarder` (start) | class or vtable | rodata chunk 663 at 0x257810 | static initialiser 0x2577A0; per-file copy of __builtin_delete 0x2577D0 end the file before it |
| 257D00-257DC0 | `intersect/worldboarder` (end) | class or vtable | `cWorldBoarder`'s functions (0x257D00 here) lie on both sides and nowhere else | - |
| 25D7B0-25D7F0 | `intersect/worldinttypes` (end) | class or vtable | `cWorldIntersectType`'s functions (0x25D7B0 here) lie on both sides and nowhere else | - |
| 25EBE0-25EC60 | `intersect/worldline` (end) | class or vtable | `cWorldLine`'s functions (0x25EBE0 here) lie on both sides and nowhere else | - |
| 2615B8-261638 | `intersect/worldsphere` (end) | class or vtable | `cWorldSphere`'s functions (0x2615B8 here) lie on both sides and nowhere else | - |
| 261638-261700 | `intersect/worldsphtree` (start) | class or vtable | rodata chunk 676 at 0x261638 | type info 0x2615B8; per-file inline copy 0x261608 end the file before it |
| 261AA8-261B38 | `intersect/worldsphtree` (end) | class or vtable | `cWorldSphTree`'s functions (0x261AA8 here) lie on both sides and nowhere else | - |
| 265DD8-265ED0 | `fe/fe3dscene` (end) | end of file | only what GCC writes at the end of a file, after the unit's functions: inline copies, per-file copy of __builtin_delete, type info | - |
| 267F08-267F58 | `fe/fe3dcharacter` (end) | end of file | only what GCC writes at the end of a file, after the unit's functions: per-file copy of __builtin_delete | - |
| 267F58-268940 | `_Unknown/tu_00268940` (start) | class or vtable | `cFE3DDialog`'s functions (0x267F58 here) lie on both sides and nowhere else | static initialiser 0x267D88; type info 0x267EC8 (2); per-file copy of __builtin_delete 0x267F18 end the file before it |
| 269338-269388 | `_Unknown/tu_00268940` (end) | end of file | only what GCC writes at the end of a file, after the unit's functions: type info | - |
| 269A20-269A70 | `_Unknown/tu_00269388` (end) | class or vtable | `cListFE3DOffsetOp`'s functions (0x269A20 here) lie on both sides and nowhere else | - |
| 26CC58-26CDC8 | `fe/fe3danim` (end) | class or vtable | `cFE3DGeometry`'s functions (0x26CD48 here) lie on both sides and nowhere else | - |
| 26D3B8-26D658 | `fe/fe3dmenu` (start) | class or vtable | `cFE3DMenu`'s functions (0x26D3B8 here) lie on both sides and nowhere else | static initialiser 0x26D260; per-file copy of __builtin_delete 0x26D378 end the file before it |
| 26FA20-26FAA0 | `fe/fe3dmenu` (end) | class or vtable | `cFE3DMenu`'s functions (0x26FA20 here) lie on both sides and nowhere else | - |
| 2702A0-2702E0 | `_Unknown/tu_0026FE50` (end) | end of file | only what GCC writes at the end of a file, after the unit's functions: per-file copy of __builtin_delete | - |
| 2702E0-270328 | `_Unknown/tu_00270328` (start) | class or vtable | rodata chunk 722 at 0x2702E0 | static initialiser 0x26FFD0; type info 0x270260 (5); per-file copy of __builtin_delete 0x2702A0 end the file before it |
| 271140-271238 | `_Unknown/tu_00270328` | class or vtable | `cFE3DSound`'s functions (0x2711E8 here) lie on both sides and nowhere else | - |
| 2764B8-2766B8 | `fe/fe3dstate` (end) | class or vtable | `cFE3DState`'s functions (0x2764E0 here) lie on both sides and nowhere else | - |
| 276BE8-276C70 | `fe/fe3dstates_character` (start) | class or vtable | `cFE3DStateCharacterSelect`'s functions (0x276BE8 here) lie on both sides and nowhere else | type info 0x276BA8 (12); per-file copy of __builtin_delete 0x276590 end the file before it |
| 28E5E8-28EB40 | `fe/fe3dstates_character` (end) | class or vtable | `cFE3DStateCharacterSelect`'s functions (0x28E5E8 here) lie on both sides and nowhere else | - |
| 293338-293388 | `fe/fe3dstatemcoverlay` (end) | class or vtable | `cFE3DIconEntry`'s functions (0x293338 here) lie on both sides and nowhere else | - |
| 29DCA8-29E200 | `fe/fe3dstates_title` (end) | class or vtable | `cFE3DStateTitle`'s functions (0x29DCA8 here) lie on both sides and nowhere else | - |
| 2ABBC8-2ABC18 | `_Unknown/tu_002AB860` (end) | class or vtable | `cFE3DStateVideo`'s functions (0x2ABBC8 here) lie on both sides and nowhere else | - |
| 2ABC18-2ABC70 | `ui/uidef` (start) | class or vtable | `cFE3DGroup`'s functions (0x2ABC60 here) lie on both sides and nowhere else | type info 0x2ABBC8 ends the file before it |
| 2ADAC0-2ADCE8 | `_Unknown/tu_002AD250` (end) | class or vtable | `cFE3DWidget`'s functions (0x2ADC68 here) lie on both sides and nowhere else | - |
| 2B4F20-2B51D8 | `fe/fe3dwidgets` (end) | class or vtable | `cFE3DWText`'s functions (0x2B50E0 here) lie on both sides and nowhere else | - |
| 2B6880-2B69B0 | `_Unknown/tu_002B51D8` (end) | class or vtable | `cFE3DWList`'s functions (0x2B6928 here) lie on both sides and nowhere else | - |
| 2B6A70-2B6AE0 | `_Unknown/tu_002B51D8` (end) | end of file | only what GCC writes at the end of a file, after the unit's functions: inline copies, per-file copy of __builtin_delete | - |
| 2B70C0-2B7118 | `_Unknown/tu_002B6AE0` (end) | inline copies | inline copy (the same code at 0x2B79A0) behind the type info of CCommDriver | - |
| 2B79A0-2B79F8 | `_Unknown/tu_002B71D0` (end) | inline copies | inline copy (the same code at 0x2B70C0) behind the type info of CDeci2CopydataCommDriver | - |
| 2B9F90-2B9FD8 | `gamesock/string_` (end) | class or vtable | `C8bitBuffer`'s functions (0x2B9F98 here) lie on both sides and nowhere else | - |
| 2BAB08-2BAB58 | `_Unknown/tu_002B9FD8` (end) | class or vtable | `cPS2VideoPlayer`'s functions (0x2BAB08 here) lie on both sides and nowhere else | - |

## Small units folded in

An existing unit of splat's empty functions was folded in only where one unit's code lies on both sides of it and no
sign of a border falls on its edges. A unit of type info was folded only into the unit before it, and only if that unit
has the class's vtable functions or methods.

| Small unit | Address | Now in |
|---|---|---|
| `_Unknown/unk_00104780` | 104780 | `_Unknown/tu_00102FB0` |
| `_Unknown/unk_00106540` | 106540 | `_Unknown/tu_00106500` |
| `_Unknown/unk_00106A40` | 106A40 | `_Unknown/tu_00106A00` |
| `_Unknown/unk_00108190` | 108190 | `_Unknown/tu_00108110` |
| `_Unknown/unk_0010EBC8` | 10EBC8 | `_Unknown/tu_0010C198` |
| `_Unknown/unk_001370A8` | 1370A8 | `ai/boarderrender` |
| `_Unknown/unk_0013A768` | 13A768 | `ai/computer` |
| `_Unknown/unk_0013B750` | 13B750 | `object/counternode` |
| `_Unknown/unk_0013B798` | 13B798 | `object/counternode` |
| `_Unknown/unk_0013B7C0` | 13B7C0 | `object/counternode` |
| `_Unknown/unk_0014F2F0` | 14F2F0 | `main/lessonman` |
| `_Unknown/unk_0014F348` | 14F348 | `main/lessonman` |
| `_Unknown/unk_0014F400` | 14F400 | `main/lessonman` |
| `_Unknown/unk_0014F458` | 14F458 | `main/lessonman` |
| `_Unknown/unk_0014F4B0` | 14F4B0 | `main/lessonman` |
| `_Unknown/unk_001536D8` | 1536D8 | `ai/player` |
| `_Unknown/unk_00167D98` | 167D98 | `_Unknown/tu_00167208` |
| `_Unknown/unk_001682D8` | 1682D8 | `_Unknown/tu_00167208` |
| `_Unknown/unk_001703B8` | 1703B8 | `_Unknown/tu_0016E8F0` |
| `_Unknown/unk_00171300` | 171300 | `_Unknown/tu_00170470` |
| `_Unknown/unk_001730D8` | 1730D8 | `_Unknown/tu_001722E8` |
| `_Unknown/unk_00181A58` | 181A58 | `main/game` |
| `_Unknown/unk_00184578` | 184578 | `main/loadscreens` |
| `_Unknown/unk_0018EBC8` | 18EBC8 | `replay/replay` |
| `_Unknown/unk_001C09C8` | 1C09C8 | `_Unknown/tu_001C08A8` |
| `_Unknown/tu_001EA318` | 1EA318 | `render/ps2graphicsman` |
| `_Unknown/unk_001FF698` | 1FF698 | `_Unknown/tu_001FECC8` |
| `_Unknown/unk_00235778` | 235778 | `_Unknown/tu_002307F0` |
| `_Unknown/unk_002575B0` | 2575B0 | `_Unknown/tu_00256188` |
| `_Unknown/unk_00259028` | 259028 | `_Unknown/tu_00257DC0` |
| `_Unknown/unk_002B7BF8` | 2B7BF8 | `_Unknown/tu_002B79F8` |

### Copies of inline functions

These units held only functions that GCC writes at the end of a file: copies of inline functions and type info. The
file before each one uses their classes. With the list operators, `cFE3DWGroup`, `cFE3DState` and the text entries
defined in their headers, the merged unit's object writes every function of the small unit, in retail's order, from the
unit's own code and with nothing left over. The one exception is the copy of `__builtin_delete`: it comes out in its
place too, but only once `operator delete` is inline (tested, not landed yet). The next unit starts with a file's own
code, so the file ends where the small unit ended.

| Small unit | Range | Now in | Static initialiser of that file | Sign that the small unit isn't a file of its own |
|---|---|---|---|---|
| `_Unknown/tu_00269388` | 269388-269A70 | `_Unknown/tu_00268940` | 268C38 | `cListFE3DOffsetOp`'s and `cFE3DWGroup`'s copies, used by `cFE3DDialog`; its end, `__tf17cListFE3DOffsetOp`, is the last function of our object |
| `_Unknown/tu_0026FAA0` | 26FAA0-26FE50 | `fe/fe3dmenu` | 26F1F8 | the operators' copies, used by `cFE3DMenu`; its end, `__tf17cListFE3DOffsetOp`, is the last function of our object |
| `_Unknown/tu_002766B8` | 2766B8-276BE8 | `fe/fe3dstate` | 275C88 | the operators' type info, used by `cFE3DWGroup`'s copies before it; its end, `__tf13cListOperator`, is the last function of our object |
| `_Unknown/tu_0028EB40` | 28EB40-28F260 | `fe/fe3dstates_character` | 28DF58 | as above |
| `_Unknown/tu_0029E200` | 29E200-29E920 | `fe/fe3dstates_title` | 29D688 | as above |

`_Unknown/tu_00293388` (293388-2933D0) held one function of each neighbour, so the border is 0x293390:

- 0x293388 is a copy of `cFE3DWGroup`'s inline `addToEnd`. The object of `fe/fe3dstatemcoverlay` writes that copy
  as its last function, after `__tf14cFE3DIconEntry` (0x293338), as in retail.
- 0x293390 is `cFE3DStateTitle`'s constructor, an ordinary function. The object of `fe/fe3dstates_title` writes it
  first.

### Ends of files that the name strings prove

GCC writes the name string of each type-info function into the .rodata of the same object, all of them in one run at its
end, each name once. So a part belongs to the file before it when the strings of both stand in one run with no other data
than base tables (pairs of a type-info object and an offset) between them and no name twice. The part itself holds
only what GCC writes at the end of a file.

| Part | Now in | Sign that it is one file | Sign for the end |
|---|---|---|---|
| 13B880-13B8C0 | `object/counternode` | the name string of its type info (cReplayRecordHeader, 0x36B5E0) follows cCounterNodeState's (0x36B5C8, used by 0x13B830 of the unit) directly | cScriptNode's constructor 0x13B8C0 starts the next file |
| 13D680-13D6C0 | `object/scriptnode` | the name string of its type info (cReplayRecordHeader, 0x36C1B0) follows cScriptNodeState's (0x36C198, used by 0x13D630 of the unit) directly | the file's last type info; ordinary functions follow from 0x13D6C0 |
| 14F508-14F608 | `main/lessonman` | the name strings of its type info (cAIStateHandler 0x36EDD0, cLessonManState 0x36F010) stand in one run with cLoadLessonHandler's (0x36EDB8, used by 0x14F4B8 of the unit), 25 strings without a repeat or other data | type info 0x14F5B0 and the copies 0x14F570 (operator delete) and 0x14F5F0 end the file |
| 182060-1820B0 | `main/game` | the name string of its type info (cReplayRecordHeader, 0x386FD0) follows cGameState's (0x386FC0, used by 0x181FF0 of the unit) directly; the vtable of cLoadModule at 0x386F40 holds 0x182060 | type info 0x182070 ends the file; ordinary functions follow from 0x1820B0 |
| 15AD18-15ADA8 | `_Unknown/tu_00157DA0` | the name strings of its type info (cBoarderSequenceState 0x3790C8, cReplayRecordHeader 0x3790E0) follow cBoarderSequence's (0x3790A0, used by 0x15ABE8 of the unit) with only that class's base table (0x3790B8) between | type info 0x15AD68 ends the file, after the copies of operator delete 0x15AC98 and 0x15ACD8 |
| 15A760-15ADA8 | `_Unknown/tu_00157DA0` (end) | joined 2026-12-24: the copy of operator delete[] 0x15AC98 has no user after 0x15A760, only `delete[] Buffer` in tAnimMemBank before it, and a file writes a copy only for its own use; gAnimBankMan (0x3211A8), which the initialiser 0x15A990 builds, comes before the first part's tables (0x3242A0) in .data; the type names stand once; compiled as one file, .data and .rodata have retail's bytes | type info 0x15AD68 ends the file |
| 19B090-19B0D0 | `_Unknown/tu_00198810` | the name string of its type info (cReplayRecordHeader, 0x38C910) follows cAnimObjectNodeState's (0x38C8F8, used by 0x19AF10 of the unit) directly, and the unit's own 0x19AF60 and 0x19AFD8 use the same string | the file's last type info; ordinary functions follow from 0x19B0D0 |
| 1CBB38-1CBBC8 | `object/keyframeanim` | the name strings of its type info (cAnimFrameState 0x391BA8, cReplayRecordHeader 0x391BC0) follow cAnimFrame's (0x391B90, used by 0x1CBAA0 of the unit) with only that class's base table between | type info 0x1CBB88 ends the file, after the copy of operator delete 0x1CBAF8 |
| 250328-250420 | `main/loadmodules` | the name string of its type info (cLoadModule, 0x3A5A98) follows cFlakeSpinnerLoad's (0x3A5A70, used by 0x250298 of the unit) in one run; after it come only inline copies | the copies of operator delete 0x250388 and 0x2503C8 end the file |
| 265E50-265ED0 | `fe/fe3dscene` | the name string of its type info (cGameModule, 0x3A97A0) stands in one run with cFE3DScene's (0x3A9580, used by 0x265DD8 of the unit), 24 strings without a repeat | the copy of operator delete 0x265E90 ends the file |
| 2B69B0-2B6AE0 | `_Unknown/tu_002B51D8` | the name strings of its type info (cListFE3DOffsetOp 0x3B86B0, cListOperator 0x3B8760) stand in one run with cFE3DWList's (0x3B81C8, used by 0x2B6928 of the unit), 51 strings and their base tables without a repeat | the copy of operator delete 0x2B6AA0 ends the file |
| 16DF00-16DF80 | `_Unknown/tu_0016DD68` | the name string of its type info (cOfflineObject, 0x37F988) follows CamCamera's (0x37F978, used by 0x16DE80 of the unit) directly | the copy of operator delete 0x16DF40 ends the file |
| 171410-1714C0 | `_Unknown/tu_00170470` | the name string of its type info (cOfflineObject, 0x381900) stands in one run with CamPath's (0x3818D0, used by 0x171388 of the unit), 4 strings with nothing between | the copy of operator delete 0x171480 ends the file |
| 171FE0-1720C0 | `_Unknown/tu_001714C0` | the name string of its type info (cOfflineObject, 0x381F60) stands in one run with CamRegion's (0x381B30, used by 0x171F60 of the unit), 39 strings and their base tables without a repeat | the copy of operator delete 0x172080 ends the file |
| 172268-1722E8 | `_Unknown/tu_001720C0` | the name string of its type info (cOfflineObject, 0x3825B0) stands in one run with CamScene's (0x382570, used by 0x1721E8 of the unit), 5 strings with nothing between | the copy of operator delete 0x1722A8 ends the file |
| 177F00-1781C0 | `_Unknown/tu_001731F8` | the name strings of its type info (CamScene 0x3835A8, CamPath 0x3835B8, CamAnimation 0x3835C8, cOfflineObject 0x3835E8) stand in one run with cBxCamera's (0x3831B8, used by 0x177EC0 of the unit), 39 strings and their base tables without a repeat | the copy of operator delete 0x178180 ends the file |
| 270038-2702E0 | `_Unknown/tu_0026FE50` | it holds the type info, destructors and inline functions of the list operators that this file's own functions create (0x26FE50, 0x26FEB8, 0x26FF40, 0x26FF88), behind the static initialiser; the object compiled from this file writes those same operators | the copy of operator delete 0x2702A0 ends the file; cFE3DSound's constructor 0x2702E0 is an ordinary function |
| 238DD0-2391C8 | `_Unknown/tu_00238AF0` | both hold functions of SphereTreeBufCache (initCache 0x238AF0; purgeCache 0x238DD0 and AllocBuf 0x238F50) one after the other, with nothing between that GCC writes at the end of a file | the copy of operator delete 0x239188 ends the file; an ordinary function follows at 0x2391C8 |
| 186AB0-186BA8 | `_Unknown/tu_001864F8` | it holds only cVideoModule's and cGameModule's type info, cGameModule's destructor and a copy of operator delete, behind this file's static initialiser (0x186A00); the object compiled from this file writes both type infos there since cVideoModule's slot 3 is inline in the header (936c79f3) | the copy of operator delete 0x186B68 ends the file |
| 114C00-115100 | `ai/ai` | the name string of its first type info (cAI, 0x364928) follows cPreAI's (0x364920, used by 0x114B58 of the unit) directly, 66 strings without a repeat; it holds only what GCC writes behind a file's functions and static initialiser (0x114948) | type info 0x1150B0 ends the file; ordinary functions follow from 0x115100 |
| 112848-115100 | `ai/ai` | one file, joined with the owner's agreement: cAI's inline functions, constructor and type info stand behind the static initialiser 0x114948, and the compiler writes them only in the file with the class's first virtual function that isn't inline (cAI::update, 0x1126F0); 0x1108F0-0x115100 has only this one initialiser and no other end of a file; ai/ai calls operator delete, and the copy is at 0x114F80 | type info 0x1150B0 ends the file; ordinary functions follow from 0x115100 |

### Files joined by the copies of their inline functions

GCC writes a copy of an inline function only into an object that needs it. So a unit that calls one without a copy of its
own belongs to the file whose end has the copy. The linker sends every call to the first copy in retail, so the address
in the `jal` says nothing about the file. The owner agreed to these joins on 2026-12-24.

| Range | Unit | Joined from | Sign | Its end |
|---|---|---|---|---|
| 1000B8-102FB0 | `_Unknown/tu_001000B8` | `_Unknown/tu_001000B8`, `_Unknown/tu_00102800`, `_Unknown/tu_001029D0` | cSpinControl::update (0x100908, first unit) calls t4Vector's product with a float, which GCC writes into every object that needs it (34 copies in retail). The first unit has no copy; the next one is 0x102F50, at the end of the third unit, whose own code doesn't call it. cSpinControl's functions stand in all three, and the only static initialiser is 0x102E00 | the copies 0x102E80, 0x102F50 and 0x102F80 behind the static initialiser end the file |
| 102FB0-105BC0 | `_Unknown/tu_00102FB0` | `_Unknown/tu_00102FB0`, `_Unknown/tu_001055F0`, `_Unknown/tu_00105A60` | cLandNormalControl::gainFocus (0x1049F8, first unit) calls t4Vector's product with a float (34 copies in retail) and the first unit has no copy; the next one is 0x105B90, at the end of the third unit, whose own code doesn't call it. cPrewindControl's functions stand in all three, and the only static initialiser is 0x105B10 | the copy 0x105B90 behind the static initialiser ends the file |
| 108378-109858 | `_Unknown/tu_00108378` | `_Unknown/tu_00108378`, `_Unknown/tu_00109308` | cAirMotion::resolve (0x108378, first unit) calls the product of two quaternions (5 copies in retail) and t3Vector's scaling (13 copies) and the first unit has no copy; the next ones are 0x109728 and 0x109828, at the end of the second unit, whose own code calls neither. Both units hold only cAirMotion's functions, and the only static initialiser is 0x1096A8 | the copies 0x109728 to 0x109828 behind the static initialiser end the file |
| 1CBBC8-1CE0F0 | `object/lensfx` | `_Unknown/tu_001CBDB8`, the first part of `render/lightman` | cLensFXObjNode::placeHalos calls t3Vector's division by a float (6 copies in retail) and product by parts (10 copies); its copies are 0x1CE088 and 0x1CE0C0, behind cLensFXObjNode's type info 0x1CE008 | copies stand only at a file's end, and ordinary functions of cLightMan follow from 0x1CE0F0; none of them calls the three functions copied. In .rodata the sun's ray table (0x391CF8), which only cLensFXObjNode reads, stands behind the first list of type names, and cLightMan's vtable with its own list from 0x391E20 |
| 2010C8-202520 | `_Unknown/tu_002010C8` | `_Unknown/tu_002010C8`, `_Unknown/tu_00201B50` | Six tables of file names (kBodyModelFilenames, kHeadModelFilenames, kHeadTextureFilenames, kBoardModelFiles, kBoardTextureFilenames, kpBoardModelFilename) are read by loadBoarder in the first unit and startLoad in the second and by nothing else in the game. Both units read the rider's members, whose header leaves a list of type names in every file; there is one, 0x39DE50-0x39E468, behind the first unit's strings, and cBdrLoad's destructor and type info stand at the end of the second unit | the copy of operator delete 0x2024E0 ends the file |
| 202520-203E88 | `_Unknown/tu_00202520` | `_Unknown/tu_00202520`, `_Unknown/tu_00203A40` | blendAngles and mixJoints (first unit) call t3Vector's scaling (13 copies in retail) and the first unit has no copy; the next one is 0x203DC8 in the second unit, whose own code doesn't call it. No static initialiser and nothing else that GCC writes at the end of a file stands between | type info 0x203DF8 and the copies up to 0x203E88 end the file |
| 123FC8-126948 | `_Unknown/tu_00123FC8` | `_Unknown/tu_00123FC8`, `_Unknown/tu_00124DD0`, `_Unknown/tu_00125088` | The first unit calls cBroadPhasePair::isSecond (4 copies in retail) and t4Vector's product with a float (34) and has no copy of either; the next ones are 0x126908 and 0x126918 at the end of the third unit. All three hold only cBoarder's functions, so three files would have three lists of type names; there is one, 0x368558-0x368BE0, behind doBump's table (second unit). Compiled as one, our object writes its names in retail's order (cLessonStateHandler and cMemCard are missing) | the only static initialiser 0x126888 and the two copies end the file |
| 12C0E8-1371E0 | `ai/boarderrender` | `_Unknown/tu_0012C0E8`, `ai/boarderrender` | 14 functions of the first unit call t4Vector's product with a float (34 copies in retail) and it has no copy; the next one is 0x1370D8 in the second unit. .rodata has no list of type names for the first unit | the copy of operator delete 0x1371A0 ends the file |
| 203E98-2086D8 | `_Unknown/tu_00203E98` | `_Unknown/tu_00203E98`, `_Unknown/tu_002057A0` | Both read cAppMan::TheAppMan, so two files would have two lists of type names; there is one, 0x39E538-0x39E610, behind the first unit's strings. The copy of operator delete[] 0x208658 at the end of the second unit has a user only in the first. Compiled as one, .rodata (0x39E4F0-0x39E610) and .data (0x341FC0-0x342C40) are retail's | the copy of operator delete 0x208698 ends the file |
| 26CF60-26D3B8 | `_Unknown/tu_0026CF60` | `_Unknown/tu_0026CF60`, `_Unknown/tu_0026D1C0` | .data: gKeyMessage of the second unit stands in front of the first unit's 0x347E60. Both read cAppMan::TheAppMan, so two files would have two lists of type names; there is one (0x3AC5A0-0x3ACD08). tFE3DUnknown74's functions stand in both, and the only static initialiser is 0x26D260 | the copy of operator delete 0x26D378 ends the file |
| 16E6B0-16E870 | `_Unknown/tu_0016E6B0` | `_Unknown/tu_0016E6B0`, `_Unknown/tu_0016E7F0`, `_Unknown/tu_0016E830` | CamDirector's destructor (0x16E7C0, first unit) calls operator delete, which GCC writes into every object that needs it, and the first unit has no copy; the next one is 0x16E830, the whole third unit. The second unit is the type info of cOfflineObject, CamDirector's base, and its name string (0x380640) stands in one run with CamDirector's (0x380210, used by 0x16E770): 39 strings and their base tables without a repeat | the copy of operator delete 0x16E830 ends the file; tCamData's code follows from 0x16E870 |
| 1731F8-1781C0 | `_Unknown/tu_001731F8` | `_Unknown/tu_001731F8`, `_Unknown/tu_00175450` | tCamTarget::update (first unit) calls t3Vector's division by a float (6 copies in retail), product by parts (10) and scaling (13), and the first unit has no copy; the next ones are 0x1780E8, 0x178120 and 0x178150 at the end of the second unit, whose own code calls none of them. cBxCamera's functions stand in both. In .data the guards of the two statics of blendCameras (first unit) are 0x336648 and 0x33664C, between the mode names and the riders' suffixes that only the second unit uses | the copy of operator delete 0x178180 ends the file |
| 1781C0-1790B0 | `camera/camcontrol` | `camera/camcontrol`, `_Unknown/tu_00178FA0` | One list of type names without a repeat runs over the old .rodata border 0x383E80: cCamControl 0x3839B8 (used by 0x178F50 of the first unit), CamAnimation 0x383E80 and cOfflineObject 0x383EA0 (0x178FA0 and 0x179028 of the second); the next list starts at 0x3840B0. func_00179068 of the second unit is called only by cCamControl's destructor (0x178268, 0x178274, 0x178280), and retail has no other copy of it. Compiled, the first unit writes the functions of the second itself behind its static initialiser: type info of CamAnimation, three destructors, type info of cOfflineObject, func_00179068 and operator delete, each with retail's length. Against it: nothing |
| 17E0F8-1820B0 | `main/game` | `_Unknown/tu_0017E0F8`, `_Unknown/unk_00181AB8`, `_Unknown/tu_00181AD0` | cGame's functions stand in both units, with three empty functions between them. The first unit calls cGameModule's destructor and cLoadModule's type info, which GCC writes into every object that needs them, and has no copy; the next ones are 0x181EB0 and 0x181E70 in the last unit. The name string of cReplayEndRaceHandler (0x386E90, used by 0x181A68, first unit) and that of cSelectLessonHandler (0x386EA8, used by 0x181AD0, last unit) adjoin in one run of 10 strings without a repeat. The only static initialiser is 0x181908 (first unit), the only copy of operator delete 0x181FB0 (last unit) | type info 0x182070 ends the file; main (0x1820B0) is an ordinary function of the next one |
| 25EC60-261120 | `_Unknown/tu_0025EC60` | `_Unknown/tu_0025EC60`, `_Unknown/tu_0025EDF0`, `_Unknown/tu_00260B18`, `_Unknown/tu_00260FE0`, `_Unknown/tu_00261030` | One list of type names runs through the three old .rodata rows (0x3A7D58-0x3A8528); the strings behind it (0x3A8528-0x3A8550) are read only by loadCourse, the first function of the second unit. The initialiser 0x260EA8 builds gCourseData, whose .data (0x346488) lies before loadCourse's table (0x346F60). func_00260FE0 is a copy of cCourseResolve's type info function and reads a name out of the middle of the list. Compiled as one file, .rodata has retail's size and order and every function but the three partials retail's bytes. |
| 13D6C0-14AAA0 | `object/railmannode` | `_Unknown/tu_0013D6C0`, `object/railmannode` | Its constructors (0x13DB88, 0x13E064, first unit) are the only callers of cBroadPhaseBox::func_00123098 in the two units, and retail has 2 copies of it: 0x123098 in ai/boarder and 0x149EE8 at the end of the second unit. cRollerNode's functions stand on both sides of 0x13E0B8: its constructors, launch and Collision before, its destructor and the rest after, its vtable, type info and inline members in the second unit. The constructor calls t3Vector's scaling (0x13D97C, 13 copies in retail) and t4Vector's += (0x13DA0C), Collision t4Vector's product with a float (0x13DDB8, 34 copies), which GCC writes into every object that needs them; the first unit has no copy, and the next ones are 0x14A008, 0x14A038 and 0x149FD8 at the end of the second. The first unit has no static initialiser, type info or .rodata of its own; the file before it has its initialiser at 0x13D4B8 and its type info up to 0x13D6C0, and the next initialiser is 0x149198 in the second unit. One list of type names follows object/scriptnode's | the type info and copies up to 0x14AAA0 end the file |
| 261B38-265ED0 | `fe/fe3dscene` | `_Unknown/tu_00261B38`, `fe/fe3dscene` | One .data block (0x347080-0x347201): the tables that the first unit's functions read (0x3470C8, 0x347100, 0x347180) alternate with ones that only the second's read (0x3470B8, 0x347130, 0x347158, 0x3471D0, 0x3471F8-0x347200). In .rodata the constant 0x3A8AF0, which the first unit never reads, stands between the name strings of two of the tables, and the strings of the second unit's first function follow them. closeEntry (0x261E98) stands in the first unit, openEntry and the class's other functions in the second. The first unit has no static initialiser. Compiled as one file, .data has retail's bytes | the copies behind the static initialiser 0x265B10 |
| 1864A0-186BB0 | `_Unknown/tu_001864F8` | `_Unknown/tu_001864F8`, `_Unknown/unk_00186BA8` | cGameModule's vtable in the unit's .rodata holds the empty gainFocus (0x388A34), so the file writes a copy of that inline function, and the unit has none. 0x186BA8 is that empty function, directly behind the file's copy of operator delete, and nothing in retail refers to it (see `fe/fe3dscene` above). Our object writes the copy at the same place | the last of its copies |
| 269A70-26CDC8 | `fe/fe3danim` | `_Unknown/tu_00269A70`, `fe/fe3danim` | GCC writes the type names of all classes with virtual functions that a file declares into its .rodata. The first unit defines two functions of cFE3DGeometry and reads the course's cCourseResolve, but it has no .rodata at all; our object of it alone writes 53 such names. The one list in fe/fe3danim's .rodata has both classes (0x3AC100, 0x3AC2A0). cFE3DGeometry's other functions are all in the second unit. The first unit has no static initialiser | the copy of vector times float 0x26CD98 |
| 261B38-265ED8 | `fe/fe3dscene` | `fe/fe3dscene`, `_Unknown/unk_00265ED0` | cGameModule's vtable in fe/fe3dscene's .rodata holds the empty gainFocus (0x3A97EC), so the file writes a copy of that inline function, and the unit has none. 0x265ED0 is that empty function, directly behind the file's copy of operator delete, and nothing in retail refers to it. The same holds one to one for the other vtables with it: 0x3877A4 (main/loadscreens, copy 0x184578) and 0x388A34 (`_Unknown/tu_001864F8`, copy 0x186BA8). Our object writes the copy at the same place | the last of its copies |
| 1859C0-1861F0 | `util/courseresolve` | `_Unknown/tu_001859C0`, `util/courseresolve` | cCourseResolvers::free (0x185A78, first unit) calls operator delete[], which GCC writes into every object that needs it, and the first unit has no copy; the next one is 0x186170, at the end of the second unit. Both units use cCourseResolvers, whose header leaves a list of type names in every file; there is one, 0x388470, behind the strings 0x388000-0x3880C0 of the first unit's table. Compiled as one, .data (0x337CB8-0x337DE4) and .rodata (0x388000-0x3884F0) are retail's. Compiled alone, the first unit writes 0xD1 bytes of .rodata, the strings and directly behind them the name of cCourseResolve; retail has the strings at 0x388000, but kCourseFiles behind them (0x3880C0), and the 0xD1 bytes nowhere. | the copies of operator delete[] and operator delete (0x186170, 0x1861B0) end the file |
| 186BB0-1889B8 | `_Unknown/tu_00186BB0` | `_Unknown/tu_00186BB0`, `bx/core/logprint` | 0x188990 is a copy of the empty bxLogPrint, which takes variable arguments, so GCC writes it into every object that calls it. Retail has three, with the same bytes, and three callers: 0x187C20 (this unit), 0x20BD68 (sound/bankmonitor, copy 0x20C538) and 0x228830 (sound/speechsys, copy 0x228F88), each copy directly behind its caller's file. Without 0x188990 this unit has a caller and no copy. It stands behind type info and inline destructors, where only a file's copies can stand. Our object writes the copy at the same place. Compiled alone, 0x188990 as an ordinary function writes no .rodata, and the debug menus with the inline one write retail's .text up to 0x1889B8. | the copy 0x188990 ends the file |
| 20A888-20C560 | `sound/bankmonitor` | `sound/bankmonitor`, `_Unknown/tu_0020C538` | BANKMONITOR_Create (0x20BD68) calls the empty bxLogPrint, which takes variable arguments, so GCC writes it into every object that calls it, and the first unit has no copy. 0x20C538 has the bytes of the other two (0x188990, `_Unknown/tu_00186BB0`; 0x228F88, behind sound/speechsys), stands directly behind the unit's copies of operator delete, and nothing in retail refers to it: a further copy, whose calls the linker sent to the first one. Our object writes it at the same place. Compiled alone, 0x20C538 as an ordinary function writes no .rodata, and the first unit with the inline one writes retail's .text up to 0x20C560. | the copy 0x20C538 ends the file |
| 19E7A0-1A6BA0 | `ui/hudoverlay` | `_Unknown/tu_0019E7A0`, `ui/hudoverlay` | .data: the colours of the scores (0x338124-0x338194), which only the first unit's two functions read apart from their first word, stand between variables that only the second unit reads (0x338008-0x338040 and 0x338198-0x3381A4), so one object wrote all three. The table's first word (0x338120) is read in both units. The first unit has no static initialiser and nothing else that GCC writes at a file's end. Compiled alone, the first unit writes a list of type names (0x50 bytes: cListOperator, cAppMan, cLoadModule, cGameModule, cExecutionMan); retail has none between the end of render/font's (0x38D020) and the second unit's first strings, which start there. The second unit's .data (0x338008-0x3381E8, 0x1E0 bytes) equals retail's in one piece with the table in it. | the inline copy 0x1A6B88 ends the file |
| 2086D8-209C18 | `sound/asyncsys` | `_Unknown/tu_002086D8`, `sound/asyncsys` | DoCancel (0x2086D8, first unit) is a member of cAsyncSys, whose header writes CircFIFOBuff and cSoundManager's type name into every file: compiled alone the first unit writes 0x20 bytes of .rodata. Retail has no room for them: the file before ends with its list at 0x39E610, and there the .rodata of the second unit starts. Compiled as one, all 0xA8 bytes of .rodata (0x39E610-0x39E6B8) are retail's in one run. All of cAsyncSys's functions lie in the range and nowhere else; SSX 3's sound/asyncsys starts with DoCancel too. | the copy of operator delete 0x209BD8 ends the file |
| 200390-2010C8 | `main/gamerender` | `_Unknown/tu_00200390`, `_Unknown/tu_002008F8` | Both read cAppMan::TheAppMan, whose header writes type names into every file: compiled alone, the first unit writes at least the four of bx/appman.h, and with the headers of the second the whole list. Retail has one list, 0x39AFC0-0x39B0E0, between those of video/videostreamman (ends at 0x39AFB0) and animation/bdrload (from 0x39B0E0), behind the table that renderPatches (0x2008F8, second unit) reads. Compiled as one, all 0x130 bytes of .rodata (0x39AFB0-0x39B0E0: the string of object/scriptnode.h, the table, fifteen type names) are retail's in one run. The first unit has no static initialiser and no copies. SSX 3's main/gamerender has renderModels and renderPatches too. | the static initialiser 0x201018 and the copy 0x201098 end the file |
| 1C7290-1C7E90 | `object/objnodes` | `_Unknown/tu_001C7290`, `object/objnodes` | func_001C72E8 (first unit) reads cAppMan::TheAppMan, the lessons and the PS2 graphics manager, whose headers write type names into every file: compiled alone, the first unit writes a list with its own headers (0x69C bytes of .rodata) and with the second unit's (0x75C bytes), and retail has neither. render/bxps2tex, the file before, writes the list 0x390B10-0x390BA8 itself (it is whole in its compiled .rodata), and the next .rodata, from 0x390BB8, is the second unit's. Compiled as one with cAI's and cReplay's headers added, all 0x89C bytes of .rodata (0x390BB8-0x391454) and all 0x34 bytes of .data (0x33D7D8) are retail's in one run. The first unit has no static initialiser and no copies. The 16 zero bytes at 0x390BA8, which nothing reads, stand in front of nearly every list with the camera's classes and are camera/camera.h's. | the static initialiser 0x1C7C58, inline functions and type info (0x1C7E40) end the file |

## Small units kept

| Unit | Address | Why it stays |
|---|---|---|
| `_Unknown/unk_00106DC0` | 106DC0 | a border sign at its start |
| `_Unknown/unk_0010AFE0` | 10AFE0 | a border sign at its start |
| `_Unknown/unk_001790B0` | 1790B0 | a border sign at its start |

## .rodata without a reader

Type names and header strings that no code reads can only be given to a file by what its headers write and by its
place. Two proofs each (2026-12-24, 0x170000-0x21FFFF):

- *place*: between two files whose .rodata is known there are as many lists as files, and both stand in the same order;
- *list needed*: the file reads `cAppMan::TheAppMan`, so bx/appman.h writes its four names into it;
- *compiled*: the file compiled alone, with the headers in the order that the list shows, writes the whole block, and it
  is a block of several hundred bytes, not only the four names of bx/appman.h, which retail has in over 130 places.

| Unit | .rodata | Bytes compiled = retail | Proofs |
|---|---|---|---|
| `camera/camlook` | 3827C0-382DE0 | 0x61C | place (the only list between `camera/camscene` and `camera/bxcamera`); compiled: CamAnimation before CamCamera, in no other list of retail |
| `camera/camempty1`, `2`, `3` | 3840B0, 384720, 384D90 | 0x65C each | place; compiled: three equal lists for three equal files. `camera/camstub` and `input/inputmap` beside them write nothing |
| `path/pathempty1`, `4`, `5` | 38AC58, 38B3D8, 38BAA0 | 0x65C, 0x6B4, 0x65C | place (six lists for six files); compiled, each with another order of the headers |
| `path/pathempty3`, `6` | 38B308, 38C100 | 0xC0, 0xE8 | the same |
| `render/2drender` | 38C958-38C998 | 0x40 | list needed; place (two lists for this file and `render/fontload`) |
| `render/particle` | 392CB8-392D18 | 0x60 | list needed; compiled: the four names and behind them the table of blend modes (static, 0x392CF8), together only here in retail |
| `render/valuetimeline` | 394B08-394B48 | 0x40 | list needed; place (two lists for this file and `render/picturecoords`) |
| `object/splinepathnode` (start) | 39A6F0-39AE10 | 0x71F | the string "Script" at 0x39A6F0 stands behind a list of type names, which ends a file; compiled: with object/scriptnode.h, whose string it is, the file writes the whole block |
| `render/ps2screentint` | 39AE10-39AE98 | 0x87 | list needed; compiled: tPS2DrawState, cPS2LightMan, cLightMan_Generic and cBezierMan in front of the four names; until now these stood at the end of `object/splinepathnode` |
| `visualfx/transitionman` | 39AE98-39AED8 | 0x40 | list needed; place (the only list between `render/ps2screentint` and `video/videostreamman`) |

One proof (the place) only, so a plain `rodata` row with a comment: 0x386410 (`util/bxustr`), 0x38B2B8
(`path/pathempty2`), 0x38C998 (`render/fontload`), 0x392F78 (`render/recordempty`), 0x394B48 (`render/picturecoords`).
Their files read nothing that would need the names.
