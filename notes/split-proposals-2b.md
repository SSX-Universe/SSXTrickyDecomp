# File borders and names, 0x170000 to 0x21FFFF

All 52 placeholder units have a target: 7 go into existing files, 45 become 42 new files. No unit had to be split.
Addresses, proofs and objections are in split-proposals-2b.tsv. Nothing was built or changed for this.
The type-name list and the static initialiser both come from headers, so together they count as one proof.

## Proven joins (two signs in retail)

- **render/font** also holds tu_0019C788: its functions call operator delete and delete[], and the only copies are at the end of render/font.
- **util/courseresolve** also holds tu_001859C0: same missing copy of delete[], and one list.
- **bx/core/logprint is not a file.** 0x188990 is the copy of bxLogPrint that ends tu_00186BB0, which becomes util/debugmenu.
- **tu_0020C538** is the same copy at the end of sound/bankmonitor, not the start of sound/banksys.
- **ui/hudoverlay** also holds tu_0019E7A0: its tables stand between hudoverlay's own variables in .data.

Nine units are only an initialiser and are files of their own (camempty2 and 3, pathempty1 to 6, recordempty). Each has its own .bss block and its own list.

## Likely joins (one sign in retail)

- sound/asyncsys + tu_002086D8 (SSX 3 has the same first four functions in the same order)
- main/gamerender = tu_00200390 + tu_002008F8
- input/input + tu_00179238
- object/objnodes + tu_001C7290 (the weakest; SSX 3 doesn't support it)
- animation/boardermodel = tu_00203E88 + tu_00203E98
- camera/camempty1 = unk_001790B0 + tu_001790B8

The .bss and .data order test was run for all joins. It proves hudoverlay and says nothing about these six, because their first parts have no variables that could stand on the wrong side.
Test for the first four: build the joined file and compare all of its .rodata up to the end of the list, 0 lost.

## Whole units

28 units keep their borders and get a name (likely), one more (render/bxps2intc) has no retail sign at either border.

- tu_001820B0 (main) must not go into bx/ps2main as SSX 3 suggests: each has its own list.
- tu_0017AD10 is input/ps2pad. The unit with that name now is SSX 3's input/padcache and has to be renamed first.
- Eight units get back .rodata that now lies in a neighbour's row or in a plain row, and so do the initialiser-only files. That is a separate step from the names.

## Open

- **tu_001F1520 and tu_001F8C98** share cPictureMan, but there are as many lists as files. Settled by building both ways and comparing .rodata.
- **tu_001F08D0**: tBoarderRenderRecord::draw could be a file of its own. No sign for or against, so it stays.
- **render/bxps2ds | tu_001C08A8 | render/bxps2tex**: borders only from classes and SSX 3.
- **Lists 0x38AB98, 0x391AA0 and 0x38C998** have no certain owner. The first two are probably path/aipath's and object/keyframeanim's; the compiled .rodata of these two would show it.
