# Findings of sp for 0x170000 and up

For sp2 and sp3. Written again on 2026-12-24 after the first copy was lost; the content is the same, with the notes marked "to be checked" added.
None of this is in a proposal table. Nothing was compiled for it. Check a finding before you use it.
The test by .bss and .data order (see split-proposals-howto.md) was NOT run on these ranges, only on single places named below.

## 0x170000-0x21FFFF (sp2)

- 1859C0 + util/courseresolve: JOIN. 0x185A78 calls delete[], only copy 0x186170; one list 0x388470.
- 19C788 + render/font: JOIN. 0x19C808, 0x19C858, 0x19C8D0 call delete/delete[], copies only at 0x19E720/0x19E760; initialiser 0x19C778 right before.
- 188990 (bx/core/logprint) -> end of tu_00186BB0; 20C538 -> end of sound/bankmonitor: copies of bxLogPrint. Its only three callers are in 186BB0, bankmonitor and speechsys, each with a copy right behind the unit. util/menu starts at 0x1889B8.
- 19E7A0 + ui/hudoverlay: JOIN. Its tables 0x338120-0x338194 (0x338120 also read by hudoverlay, the others only by 19E7A0) lie between hudoverlay's variables 0x338040 and 0x338198; no list of its own; D 0x19E760 before it.
- Joins by one list only, second proof missing: 179238 + input/input (SSX 3 input/input), 200390 + 2008F8 (list 0x39AFC0), 2086D8 + sound/asyncsys (SSX 3 has DoCancel there).
- 1C7290 + object/objnodes: no list of its own, but its data 0x33D7D8 stands before fogman's (0x33D810): open.
- 203E88: starts a file (copy 0x203E48 before it); constructor of cMdfMemBank, used by 203E98: probably that unit's first function.
- 1820B0 is probably not bx/ps2main: own string 0x3871A8 and four names 0x3871B8-0x3871F8. To be checked: whether its code reads TheAppMan; if not, the four names prove less.
- 17CC48 is probably its own file, SSX 3 util/bxustr (2 functions found there): four names 0x386410-0x386450. To be checked: the same as for 1820B0.
- 1D50B0: the four names 0x392CB8-0x392CF8 are its own, not ui/mockupeditor's. 1D9BA8: 0x392F78-0x392FB8. To be checked: the same as for 1820B0.
- 198810 whole: one initialiser 0x19A998 behind all four classes, the inline copies behind it. SSX 3 has three files (object/animobject, animdelta, animcombo).
- 1F08D0 | 1F1520 real (D 0x1F14E0 before the border). 1F1520 | 1F8C98: lists 0x394B48 and 0x39A6B0, but cPictureMan on both sides: open.
- 1FECC8 cTransitionMan (SSX 3 visualfx/transitionman) and 1FF6F0 cVideoStreamMan: two files. ui/overlayman: one file (one list of 107 names without a repeat).
- Units with only an initialiser have lists: 1790B8, 179138, 1791B8 (0x3840A0, 0x384710, 0x384D80), 1722E8 (0x3827B0), 196B18-196E58 (lists 76-81 in ro3.txt; which list belongs to which unit: to be checked).
- 0x1790B0 is an empty function before 1790B8, with no caller found. Its owner is open.
- Same functions in SSX 3: 1C08A8 render/bxps2intc (3 of 3), 1C7E90 render/bxshadow (4 of 4), 1D50B0 render/particle (18), 1FB4E0 render/ps2screentint (6).
- render/ps2graphicsman has two lists, 0x393D40 and 0x393DD0. A second file around 0x1E8DD0-0x1E91E8 is possible: to be checked.

## 0x220000 and up (sp3)

- 228F88 -> end of sound/speechsys (copy of bxLogPrint, caller 0x228830). 222F88 -> end of sound/monitor: likely, same body behind the D copies, but no caller found in monitor.
- 227B00 + sound/speechsys: JOIN. 0x343700 and 0x343708 are read only by these two, among speechsys' 0x3436FC and 0x343704; no list of its own.
- cBoolStack: pop (0x2B7118) and resize (0x2B70C0) have second copies 0x2B79F8 and 0x2B79A0.
  So 0x2B7118-0x2B7180 -> end of tu_002B6AE0; 0x2B79F8-0x2B7A08 -> end of tu_002B71D0; cDeci2PacketLink starts at 0x2B7A08.
  computeChecksum 0x2B7180-0x2B71D0 starts a new file; whether it goes on into 0x2B71D0 is open (its table is 0x348470).
- Joins by one list only, second proof missing: 22E4E0 + 22E550 (0x3A1FC8), 22E6A8 + 2307F0 (0x3A2EC8), 25D7F0 + intersect/worldline and 261120 + intersect/worldsphere (constructors, SSX 3 has them in these files), 26CDC8 + 26CF60 (0x3AC5A0), 2714C0 + fe/fe3dstate (weak).
- 238AF0 own file 0x238AF0-0x2391C8 (D before and after). 22A3C8 and 235F48: initialiser only, lists 0x3A0808 and 0x3A3908.
- 2BAB58: tail of tu_002B9FD8 according to doc/evidence/libsplit_2BAB58_2CFEB0.md; not checked by me.
- Lists 0x3A5CE0, 0x3A5DA8, 0x3A6498 but only two units (250428, 251390): probably files without code, to be checked.
- Names already used by other units: bx/bxutil, util/huffread. So 2401A0 (SSX 3 bx/bxutil) and 2C3730 (SSX 3 util/huffread) need other names.
- Same functions in SSX 3: 250428 bx/math3d (5), 256188 render/vu0patch (4), 2307F0 sound/ssxSpeech (only 2).
- Libraries: read doc/evidence/libsplit_*.md. smixer's end 0x2E0C10 has one retail sign (alignment, from landing-4.md) and SSX 3.
