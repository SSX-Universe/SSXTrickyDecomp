# Static initialisers in the NTSC executable

The linker's constructor table starts at 0x34869C: 137 function addresses in link order, after their count (0x89) at
0x348698. Each entry is the `_GLOBAL_$I$...` function of one original object file, so 137 of the original files have
one. A file without static objects has no entry.

GCC writes this function after a file's ordinary functions. Only the file's inline functions (weak copies) and
type-info functions can come between it and the next file. "Ends at" is therefore the end of the file's ordinary code,
not always the end of the file.

A second list at 0x3488C8 holds a count (11) and the `_GLOBAL_$D$...` destructor functions: 0015A980, 00167170, 00169D28,
00177C50, 00178DC8, 00185F80, 0018DE50, 00257790, 00260E98, 0026D250 and 002BAC40.

The last entry of each list, 002BAC00 and 002BAC40, isn't from a source file and marks no file's end: it is the toolchain's
own code (`libgcc/ctors`). It builds no object. It passes the C++ runtime a table of 7 exception-frame tables (0x348678,
directly before these lists), and unlike the 136 others it is compiled without optimisation, with $30 as frame pointer. So 136
of the original files have a static initialiser, and 10 a destructor function.

Made from the executable, `config/us/ssxdvd.yaml` and the split asm on 2026-12-23. The unit names and the Place column
describe the split of that date.

Place is the initialiser's position in our unit:

- `last` (2): it is the unit's last function.
- `open (N)` (51): N functions follow it in the unit. The unit ends in the right place only if all N are weak copies or
  type-info functions; this hasn't been checked for each unit.
- `two` (6): the unit holds two initialisers, so it covers at least two original files (`tu_0016BCB0`, `tu_001C7E90` and
  `tu_0023D160`).
- `gap` (78): it is in the asm between units. Two initialisers in one gap mean at least two files there.

Overlay colours says whether the function builds the overlay colour constants (`lui` of 0x3D9B, part of 0.0758).

| Initialiser | Ends at | Function | Unit or gap | Place | Overlay colours |
|---|---|---|---|---|---|
| 00102E00 | 00102E7C | `func_00102E00` | `bx/text_001029D0` | gap | yes |
| 00105B10 | 00105B8C | `func_00105B10` | `bx/text_00105A60` | gap | yes |
| 00106480 | 001064FC | `func_00106480` | `bx/text_00105DC0` | gap | yes |
| 00106548 | 001065C4 | `func_00106548` | `bx/text_00106548` | gap | yes |
| 00106D18 | 00106DBC | `func_00106D18` | `bx/text_00106A48` | gap | yes |
| 00108090 | 0010810C | `func_00108090` | `bx/text_00107730` | gap | yes |
| 00108290 | 0010830C | `func_00108290` | `bx/text_00108198` | gap | yes |
| 001096A8 | 00109724 | `func_001096A8` | `bx/text_00109308` | gap | yes |
| 0010AF18 | 0010AFAC | `func_0010AF18` | `bx/text_00109308` | gap | yes |
| 0010AFE8 | 0010B064 | `func_0010AFE8` | `bx/text_0010AFE8` | gap | yes |
| 0010C0A0 | 0010C11C | `func_0010C0A0` | `bx/text_0010AFE8` | gap | yes |
| 001107B0 | 0011082C | `func_001107B0` | `bx/text_0010EBD0` | gap | yes |
| 00114948 | 00114A64 | `func_00114948__Fv` | `ai/ai` | open (4) | yes |
| 00115CE8 | 00115DB8 | `func_00115CE8` | `bx/text_00115A30` | gap | yes |
| 001165C8 | 00116644 | `func_001165C8__Fv` | `ai/aiworld` | open (2) | yes |
| 001167A8 | 00116824 | `func_001167A8` | `bx/text_00116668` | gap | yes |
| 0011F4E8 | 0011F604 | `func_0011F4E8` | `ai/boarder` | open (118) | yes |
| 00123F48 | 00123FC4 | `func_00123F48` | `bx/text_00123A88` | gap | yes |
| 00126888 | 00126904 | `func_00126888` | `bx/text_00125088` | gap | yes |
| 001283F0 | 0012846C | `func_001283F0` | `bx/text_00127298` | gap | yes |
| 0012BFF0 | 0012C06C | `func_0012BFF0` | `bx/text_00127298` | gap | yes |
| 00136EE0 | 00136F88 | `func_00136EE0` | `ai/boarderrender` | open (7) | yes |
| 00138160 | 001381DC | `func_00138160` | `bx/text_001370C8` | gap | yes |
| 0013A520 | 0013A59C | `func_0013A520` | `ai/computer` | open (3) | yes |
| 0013B578 | 0013B5F4 | `func_0013B578` | `object/counternode` | open (4) | yes |
| 0013D4B8 | 0013D534 | `func_0013D4B8` | `object/scriptnode` | open (1) | yes |
| 00149198 | 00149214 | `func_00149198__Fv` | `object/railmannode` | open (9) | yes |
| 0014EDB0 | 0014EECC | `func_0014EDB0` | `main/lessonman` | open (11) | yes |
| 00153490 | 00153534 | `func_00153490` | `ai/player` | open (9) | yes |
| 001544C0 | 0015453C | `func_001544C0` | `bx/text_001536F8` | gap | yes |
| 00154F98 | 0015503C | `func_00154F98` | `_Unknown/tu_00154688` | open (7) | yes |
| 00157CB0 | 00157D54 | `func_00157CB0` | `bx/text_00156900` | gap | yes |
| 0015A990 | 0015AA14 | `func_0015A990` | `bx/text_0015A760` | gap | yes |
| 001616A0 | 0016171C | `func_001616A0` | `bx/text_00161528` | gap | yes |
| 00167180 | 00167204 | `func_00167180` | `bx/text_00166840` | gap | yes |
| 001682E0 | 0016835C | `func_001682E0` | `bx/text_001682E0` | gap | yes |
| 00169D58 | 00169DF8 | `func_00169D58` | `_Unknown/tu_00168360` | open (21) | yes |
| 0016D910 | 0016D98C | `func_0016D910` | `_Unknown/tu_0016BCB0` | two | yes |
| 0016DBE8 | 0016DC64 | `func_0016DBE8` | `_Unknown/tu_0016BCB0` | two | yes |
| 0016DE00 | 0016DE7C | `func_0016DE00` | `bx/text_0016DCC0` | gap | yes |
| 0016E630 | 0016E6AC | `func_0016E630` | `bx/text_0016E518` | gap | yes |
| 0016E6F0 | 0016E76C | `func_0016E6F0` | `bx/text_0016E518` | gap | yes |
| 0016E870 | 0016E8EC | `func_0016E870` | `bx/text_0016E830` | gap | yes |
| 001703C0 | 0017043C | `func_001703C0` | `bx/text_001703C0` | gap | yes |
| 00171308 | 00171384 | `func_00171308` | `bx/text_00171308` | gap | yes |
| 00171EE0 | 00171F5C | `func_00171EE0` | `bx/text_00171450` | gap | yes |
| 00172168 | 001721E4 | `func_00172168` | `bx/text_00172020` | gap | yes |
| 001730E0 | 0017315C | `func_001730E0` | `bx/text_001730E0` | gap | yes |
| 00177C60 | 00177D48 | `func_00177C60` | `_Unknown/tu_00175450` | open (7) | yes |
| 00178E40 | 00178F20 | `func_00178E40` | `bx/text_00178DC8` | gap | yes |
| 001790B8 | 00179134 | `func_001790B8` | `bx/text_001790B8` | gap | yes |
| 00179138 | 001791B4 | `func_00179138` | `bx/text_001790B8` | gap | yes |
| 001791B8 | 00179234 | `func_001791B8` | `bx/text_001790B8` | gap | yes |
| 0017C1D8 | 0017C27C | `_GLOBAL_$I$__12cApplicationP13cExecutionMan` | `bx/appman` | open (41) | yes |
| 0017DC08 | 0017DC14 | `_GLOBAL_$I$gBucketMan` | `bx/bxobjnode` | open (28) | no |
| 00181908 | 001819AC | `_GLOBAL_$I$isPaused__5cGame` | `_Unknown/tu_0017E0F8` | open (3) | yes |
| 001843A8 | 001843E0 | `_GLOBAL_$I$func_001843A0__Fv` | `main/loadscreens` | open (6) | no |
| 001858C0 | 00185964 | `func_001858C0` | `_Unknown/tu_001845A0` | open (2) | yes |
| 00185F90 | 00186078 | `func_00185F90__Fv` | `util/courseresolve` | open (3) | no |
| 00186A00 | 00186AA4 | `_GLOBAL_$I$_$_12cVideoModule` | `_Unknown/tu_001864F8` | open (1) | yes |
| 00188310 | 001883B4 | `func_00188310` | `_Unknown/tu_00186BB0` | open (13) | yes |
| 0018DE60 | 0018DF38 | `_GLOBAL_$I$__9cMenuItemi` | `util/menu` | open (60) | no |
| 001955E8 | 0019568C | `func_001955E8` | `bx/text_00194138` | gap | yes |
| 001965E8 | 0019668C | `func_001965E8` | `bx/text_001961E8` | gap | yes |
| 001968C8 | 0019692C | `func_001968C8` | `bx/text_00196758` | gap | no |
| 00196A58 | 00196ABC | `func_00196A58` | `bx/text_00196A58` | gap | no |
| 00196B18 | 00196BE8 | `func_00196B18` | `bx/text_00196A58` | gap | yes |
| 00196BE8 | 00196C4C | `func_00196BE8` | `bx/text_00196A58` | gap | no |
| 00196C50 | 00196CB4 | `func_00196C50` | `bx/text_00196A58` | gap | no |
| 00196CB8 | 00196D88 | `func_00196CB8` | `bx/text_00196A58` | gap | yes |
| 00196D88 | 00196E58 | `func_00196D88` | `bx/text_00196A58` | gap | yes |
| 00196E58 | 00196F28 | `func_00196E58` | `bx/text_00196A58` | gap | yes |
| 00197C78 | 00197CDC | `func_00197C78` | `path/pathsys` | last | no |
| 00198768 | 001987CC | `func_00198768` | `bx/text_00198688` | gap | no |
| 0019A998 | 0019AA14 | `func_0019A998` | `_Unknown/tu_00198810` | open (18) | yes |
| 0019C778 | 0019C784 | `func_0019C778` | `bx/text_0019B0D0` | gap | no |
| 0019E6A0 | 0019E71C | `func_0019E6A0` | `bx/text_0019E6A0` | gap | yes |
| 001A6998 | 001A6AB4 | `func_001A6998` | `ui/hudoverlay` | open (5) | yes |
| 001BD898 | 001BDA18 | `func_001BD898` | `ui/overlayman` | open (121) | yes |
| 001C7C58 | 001C7CFC | `func_001C7C58` | `object/objnodes` | open (5) | yes |
| 001C8CD0 | 001C8D4C | `func_001C8CD0` | `_Unknown/tu_001C7E90` | two | yes |
| 001C9A18 | 001C9A94 | `func_001C9A18` | `_Unknown/tu_001C7E90` | two | yes |
| 001CAD38 | 001CAD64 | `func_001CAD38` | `bx/text_001CAD28` | gap | no |
| 001CAFD0 | 001CB074 | `func_001CAFD0` | `bx/text_001CAFD0` | gap | yes |
| 001D39A0 | 001D3A44 | `func_001D39A0` | `main/memcard` | open (4) | yes |
| 001D4F80 | 001D5024 | `func_001D4F80` | `bx/text_001D4F80` | gap | yes |
| 001D9A68 | 001D9AE4 | `func_001D9A68` | `bx/text_001D9A68` | gap | yes |
| 001D9BA8 | 001D9BE0 | `func_001D9BA8` | `bx/text_001D9A68` | gap | no |
| 001DB640 | 001DB83C | `func_001DB640` | `render/ps2bezierman` | open (11) | no |
| 001F04B8 | 001F055C | `func_001F04B8` | `ui/replayoverlay` | open (13) | yes |
| 001FA090 | 001FA0C8 | `func_001FA090` | `bx/text_001FA090` | gap | no |
| 001FB230 | 001FB300 | `func_001FB230` | `bx/text_001FB230` | gap | yes |
| 001FEC90 | 001FECC8 | `func_001FEC90` | `bx/text_001FB230` | gap | no |
| 00201018 | 00201094 | `func_00201018` | `bx/text_00201018` | gap | yes |
| 002023A8 | 00202424 | `func_002023A8` | `_Unknown/tu_00201B50` | open (1) | yes |
| 00208540 | 002085E4 | `func_00208540` | `bx/text_002057A0` | gap | yes |
| 0020CDB0 | 0020CE2C | `func_0020CDB0__Fv` | `sound/banksys` | open (2) | yes |
| 0021E598 | 0021E63C | `func_0021E598` | `sound/bxaudio` | open (12) | yes |
| 0021EBD8 | 0021EC54 | `func_0021EBD8` | `bx/text_0021EB70` | gap | yes |
| 00221428 | 002214A4 | `func_00221428__Fv` | `sound/crowdsys` | open (1) | yes |
| 00222888 | 00222904 | `func_00222888` | `bx/text_00222888` | gap | yes |
| 00225D80 | 00225DFC | `func_00225D80` | `bx/text_00225A90` | gap | yes |
| 00228E38 | 00228EB4 | `func_00228E38` | `bx/text_00228AC0` | gap | yes |
| 0022A3C8 | 0022A46C | `func_0022A3C8` | `bx/text_00229AE8` | gap | yes |
| 0022B240 | 0022B2BC | `func_0022B240` | `sound/icepick/worldtrigger` | open (6) | yes |
| 0022BD68 | 0022BDE4 | `func_0022BD68` | `bx/text_0022BD68` | gap | yes |
| 0022E420 | 0022E49C | `func_0022E420` | `sound/icepick/worldtriggermanager` | last | yes |
| 0022E628 | 0022E6A4 | `func_0022E628` | `bx/text_0022E5A8` | gap | yes |
| 00235DC8 | 00235E6C | `func_00235DC8` | `bx/text_00235DC8` | gap | yes |
| 00235F48 | 00235FC4 | `func_00235F48` | `bx/text_00235DC8` | gap | yes |
| 0023BAB0 | 0023BB6C | `func_0023BAB0` | `_Unknown/tu_0023B520` | open (41) | no |
| 0023D448 | 0023D454 | `func_0023D448` | `_Unknown/tu_0023D160` | two | no |
| 0023D5F8 | 0023D624 | `func_0023D5F8` | `_Unknown/tu_0023D160` | two | no |
| 0024FF58 | 0024FFFC | `func_0024FF58` | `bx/text_0024FF58` | gap | yes |
| 00251238 | 002512C0 | `func_00251238` | `bx/text_00250428` | gap | no |
| 00251B20 | 00251B9C | `func_00251B20` | `bx/text_00250428` | gap | yes |
| 002577A0 | 002577AC | `func_002577A0` | `bx/text_002575B8` | gap | no |
| 00260EA8 | 00260F90 | `func_00260EA8` | `bx/text_00260B18` | gap | yes |
| 00265B10 | 00265BB4 | `func_00265B10__Fv` | `fe/fe3dscene` | open (20) | yes |
| 00267D88 | 00267E2C | `func_00267D88` | `fe/fe3dcharacter` | open (7) | yes |
| 00268C38 | 00268CDC | `func_00268C38` | `_Unknown/tu_00268940` | open (27) | yes |
| 0026C380 | 0026C424 | `func_0026C380` | `fe/fe3danim` | open (36) | yes |
| 0026D260 | 0026D344 | `func_0026D260` | `bx/text_0026D1C0` | gap | yes |
| 0026F1F8 | 0026F29C | `func_0026F1F8` | `fe/fe3dmenu` | open (48) | yes |
| 0026FFD0 | 00270008 | `func_0026FFD0` | `bx/text_0026FE50` | gap | no |
| 00271140 | 002711E4 | `func_00271140` | `bx/text_00271140` | gap | yes |
| 00275C88 | 00275D2C | `func_00275C88` | `fe/fe3dstate` | open (55) | yes |
| 0028DF58 | 0028DFFC | `func_0028DF58` | `fe/fe3dstates_character` | open (37) | yes |
| 00293168 | 0029320C | `func_00293168` | `fe/fe3dstatemcoverlay` | open (11) | yes |
| 0029D688 | 0029D72C | `func_0029D688` | `fe/fe3dstates_title` | open (35) | yes |
| 002AAAB0 | 002AAB54 | `func_002AAAB0` | `fe/fe3dstates_options` | open (54) | yes |
| 002ABA78 | 002ABB1C | `func_002ABA78` | `_Unknown/tu_002AB860` | open (6) | yes |
| 002AC4D8 | 002AC57C | `func_002AC4D8` | `ui/uidef` | open (88) | yes |
| 002AD728 | 002AD7CC | `func_002AD728` | `_Unknown/tu_002AD250` | open (21) | yes |
| 002B25C0 | 002B26AC | `func_002B25C0` | `fe/fe3dwidgets` | open (168) | yes |
| 002B64B8 | 002B655C | `func_002B64B8` | `_Unknown/tu_002B51D8` | open (12) | yes |
| 002BAC00 | 002BAC40 | `func_002BAC00` | `libgcc/ctors` | not a static initialiser, see above | no |
