# Split pass: the undivided game code below 0x2C6000 (tricky-split, base 5fa07ac5)

"Real" = more than 12 instructions, not type info and not a static initialiser. Instruction counts are of real functions only.
Unit names are those after both split commits (gaps, then fold). Until the fold, some units are in pieces: the common base
ddf2970d (branch tricky-split-gaps) has those, with the same names and borders. The sign for each border, and the open
ones, are in doc/evidence/text_gap_borders.md of 45f51955 and later.

## Division for the workers

| # | Range | Subject | Real functions | Instructions | In new units | In existing units |
|---|---|---|---|---|---|---|
| 1 | 0x1000B8-0x108378 | rider states 1 | 41 | 6971 | 6971 | 0 |
| 2 | 0x109308-0x1108F0 | rider states 2 | 26 | 7153 | 7153 | 0 |
| 3 | 0x112848-0x12C0E8 | race handlers and rider physics | 49 | 8484 | 8444 | 40 |
| 4 | 0x12C0E8-0x1371E0 | boarder pose parts | 35 | 6466 | 6437 | 29 |
| 5 | 0x1371E0-0x15ADA8 | computer riders, object nodes, animation control | 76 | 5433 | 3928 | 1505 |
| 6 | 0x15ADA8-0x16E8F0 | rider sequences, game tables, aggression | 51 | 6565 | 6417 | 148 |
| 7 | 0x16E8F0-0x1820B0 | cameras | 66 | 7253 | 6905 | 348 |
| 8 | 0x182170-0x1D50B0 | replay, paths, text effects, drawing | 140 | 8152 | 3141 | 5011 |
| 9 | 0x1D50B0-0x1F1520 | particles | 32 | 4626 | 4484 | 142 |
| 10 | 0x1F1520-0x1F8C98 | HUD/texture tables | 4 | 7642 | 7642 | 0 |
| 11 | 0x1FA090-0x202520 | screen tint, textures, rider loading | 32 | 5236 | 5141 | 95 |
| 12 | 0x202520-0x20A888 | animation tracks and sound loading | 56 | 5666 | 4423 | 1243 |
| 13 | 0x20A888-0x2307F0 | sound and speech | 219 | 6446 | 2678 | 3768 |
| 14 | 0x2356A0-0x251BA0 | collision trees and maths | 84 | 7105 | 6865 | 240 |
| 15 | 0x251BA0-0x261B38 | world intersection | 39 | 6842 | 6556 | 286 |
| 16 | 0x261B38-0x2BAB58 | front end | 106 | 3464 | 1477 | 1987 |
| | | total | 1056 | 103504 | | |

### 1. rider states 1

State callbacks (enter, frame, record, exit) in the riders' state table: they drive cBoarder, cSpinControl and the animation classes; two are over 1,000 instructions of float code.

- New units: tu_001000B8 (4/2486), tu_001029D0 (2/304), tu_00102FB0 (17/2329), tu_00105A60 (1/28), tu_00105DC0 (5/409), tu_00106500 (1/15), tu_001065C8 (1/25), tu_00106A00 (2/160), tu_00106DC8 (3/534), tu_00107730 (2/583), tu_00108110 (2/76), tu_00108310 (1/22)

### 2. rider states 2

More state callbacks, with sound and world collision; func_0010C2F0 has 1,251 instructions; 15-30% inline VU0.

- New units: tu_00109308 (2/268), tu_00109858 (5/1426), tu_0010B068 (2/1011), tu_0010C198 (17/4448)

### 3. race handlers and rider physics

cAI/race handlers, then rider movement and collision response (intersect/worldboarder, cBoarder); func_00129628 has 1,532 instructions; 20-35% inline VU0.

- New units: tu_00112848 (4/206), tu_00115A30 (2/173), tu_001166F0 (1/46), tu_00123A88 (3/273), tu_00123FC8 (2/898), tu_00125088 (9/1529), tu_00126948 (6/412), tu_00127298 (6/1105), tu_00128470 (13/3802)
- Joined to existing units (their owners should take these): ai/aistate +1/13, ai/aiworld +1/14, ai/aiworld +1/13

### 4. boarder pose parts

The cAIUnknown3E0Part classes that ai/boarderrender owns: per-part pose and rider rendering data.

- New units: tu_0012C0E8 (33/6437)
- Joined to existing units (their owners should take these): ai/boarderrender +2/29

### 5. computer riders, object nodes, animation control

cComputer steering, controller/script/rail node ends, broad-phase boxes and overlap lists, rigid body, cAIUnknown5820 (animation player), skeleton sequences.

- New units: tu_001371E0 (6/989), tu_0013D6C0 (4/637), tu_0014F550 (1/15), tu_0014FA00 (14/777), tu_00150670 (7/463), tu_001537D0 (6/809), tu_00154578 (2/41), tu_0015A760 (9/212)
- Joined to existing units (their owners should take these): tu_00138210 +1/15, object/counternode +2/39, object/scriptnode +3/131, tu_001497A8 +1/19, tu_001497A8 +1/13, main/lessonman +1/15, tu_00150E38 +1/15, tu_00154688 +1/15, tu_001551C0 +16/1229, tu_00157DA0 +1/14

### 6. rider sequences, game tables, aggression

cAIUnknown46C0; two long integer table fillers (func_0015AEC0 with 4,010 instructions, func_00167208 with 740); game data tables; cAggressionManager; small camera helpers.

- New units: tu_0015ADA8 (8/4253), tu_00161720 (1/16), tu_00166840 (8/528), tu_00167208 (6/1042), tu_0016B9A0 (5/121), tu_0016DD68 (1/15), tu_0016DF40 (1/15), tu_0016DF80 (9/327), tu_0016E518 (2/70), tu_0016E6B0 (1/15), tu_0016E830 (1/15)
- Joined to existing units (their owners should take these): tu_0015F060 +5/89, tu_00168360 +1/29, tu_00168720 +1/15, tu_0016D990 +1/15

### 7. cameras

CamPath, CamRegion, CamScene, cBxCamera; mostly scalar float code (func_0016E900 has 1,154 instructions); input link; wide-string functions (SSX 3 util/bxustr).

- New units: tu_0016E8F0 (3/1703), tu_00170470 (6/929), tu_00171450 (1/15), tu_001714C0 (4/643), tu_00172020 (1/15), tu_001720C0 (2/41), tu_001722A8 (1/15), tu_001722E8 (2/899), tu_001731F8 (17/2132), tu_00179238 (1/328), tu_0017CC48 (11/185)
- Joined to existing units (their owners should take these): tu_00177F00 +3/45, camera/camcontrol +1/31, tu_00178FA0 +1/15, input/input +4/98, input/ps2pad +2/30, tu_0017AD10 +1/51, bx/appman +1/15, bx/bxobjnode +2/34, tu_00181AD0 +2/29

### 8. replay, paths, text effects, drawing

Replay save/load and overlay classes, path/pathsys, cUnknown337FE8, GS packets and the interrupt handlers (SSX 3 render/bxps2ds, render/bxps2intc), keyframes, cLensFXObjNode (939 instructions).

- New units: tu_001859C0 (3/85), tu_0018E850 (8/495), tu_00197DA0 (5/380), tu_0019B0D0 (13/1441), tu_0019C788 (4/83), tu_0019E7A0 (2/57), tu_001C08A8 (7/248), tu_001C7290 (2/352)
- Joined to existing units (their owners should take these): bx/ps2main +1/170, bx/ps2main +1/15, main/loadscreens +1/15, util/courseresolve +2/30, tu_00186268 +1/19, tu_00186268 +3/62, tu_001864F8 +1/21, tu_00186AB0 +1/15, util/menu +1/15, replay/replay +29/1247, tu_00196128 +8/584, tu_00196128 +5/245, path/aipath +2/91, path/pathsys +9/629, tu_001983D0 +3/52, render/font +2/30, ui/overlayman +1/15, tu_001C03E8 +1/29, tu_001C03E8 +4/235, render/bxps2tex +1/15, object/objnodes +1/13, render/fogman +1/15, render/fogman +2/30, object/keyframeanim +6/158, object/keyframeanim +2/28, tu_001CBDB8 +1/124, tu_001CBDB8 +2/1005, render/lightman +1/15, main/memcard +1/59, main/memcard +1/15, ui/mockupeditor +1/15

### 9. particles

Particle emitters and node effects (SSX 3 render/particle); func_001D5B60 has 2,633 instructions.

- New units: tu_001D50B0 (14/3715), tu_001F08D0 (12/769)
- Joined to existing units (their owners should take these): tu_001D8BC8 +1/15, render/ps2bezierman +1/24, render/ps2graphicsman +2/30, ui/replayoverlay +1/58, ui/replayoverlay +1/15

### 10. HUD/texture tables

Four functions only: three very long unrolled fillers of 28-byte records (id and floats; 2,991, 3,769 and 859 instructions). No calls, one pattern: best given to one worker.

- New units: tu_001F1520 (4/7642)

### 11. screen tint, textures, rider loading

cPS2TexMan swizzling, a 1,929-instruction draw function (func_001FCCC8), cAIUnknown72C, cBdrLoad (rider files).

- New units: tu_001FB4E0 (11/3557), tu_001FECC8 (7/618), tu_00200390 (3/344), tu_002010C8 (5/622)
- Joined to existing units (their owners should take these): tu_001F8C98 +1/15, object/splinepathnode +3/50, tu_001FF6F0 +1/15, tu_00201B50 +1/15

### 12. animation tracks and sound loading

TAnimTrack/tSequenceAnim, cAIUnknown79C (31 functions), cAsyncSys streaming, cBankInstance.

- New units: tu_00202520 (8/1346), tu_002057A0 (31/2920), tu_002086D8 (1/157)
- Joined to existing units (their owners should take these): sound/asyncsys +9/982, sound/bankmanager +4/199, sound/bankmanager +3/62

### 13. sound and speech

cBankMonitor, cStreamSys, cMusicSys, cSndPlayOpts, cSpeechSys; 93 near-identical speech event functions at 0x22E6A8 (SPCH library calls).

- New units: tu_0020D928 (2/74), tu_00222998 (2/78), tu_00222F88 (1/14), tu_00225A90 (12/206), tu_00227B00 (1/14), tu_0022A470 (5/150), tu_0022E4E0 (1/27), tu_0022E5A8 (1/31), tu_0022E6A8 (93/2084)
- Joined to existing units (their owners should take these): sound/bankmonitor +19/1188, sound/bankmonitor +7/166, sound/banksys +4/371, sound/bxaudio +5/87, sound/controller +1/14, sound/controller +1/25, sound/crowdsys +7/189, sound/crowdsys +4/72, sound/midisys +6/221, sound/midisys +1/15, sound/monitor +5/152, sound/ps2soundman +4/64, sound/sndplayopts +9/488, sound/soundsys +1/25, sound/soundsys +1/15, sound/speechsys +7/209, sound/streamsys +18/452, sound/icepick/worldtriggermanager +1/15

### 14. collision trees and maths

cBoarderSphereTree, bxSphereTree, SphereTree (triangle tests, 39% inline VU0), EA maths helpers (SSX 3 bx/math3d).

- New units: tu_002356A0 (5/419), tu_00235FC8 (7/333), tu_00236758 (10/2262), tu_00238DD0 (3/253), tu_002391D0 (6/444), tu_00239960 (20/1726), tu_00250368 (2/30), tu_00250428 (11/948), tu_00251390 (11/480)
- Joined to existing units (their owners should take these): tu_00235D58 +3/52, tu_0023B520 +2/30, util/bxmemcard +3/115, util/bxps2memcard +1/13, main/loadmodules +2/30

### 15. world intersection

SSX 3 render/vu0patch, forward differencing (func_00256188, 1,289 instructions), rider rendering against the world (func_00257DC0, 1,178).

- New units: tu_00256188 (6/1416), tu_00257DC0 (11/4720), tu_0025D7F0 (1/86), tu_0025EC60 (2/66), tu_00260B18 (5/203), tu_00261030 (2/30), tu_00261120 (1/35)
- Joined to existing units (their owners should take these): intersect/aifwddiff +5/135, main/courseresolve_common +1/13, main/courseresolve_ps2 +1/15, intersect/worldboarder +1/44, intersect/worldboarder +1/15, intersect/worldsphtree +1/49, intersect/worldsphtree +1/15

### 16. front end

Cameras of the 3D front end, dialogs, menu, cFE3DState pages, debug link strings. Small: pair it with "particles".

- New units: tu_00261B38 (40/869), tu_00265E90 (1/15), tu_00269A70 (2/37), tu_0026CDC8 (1/14), tu_0026D1C0 (2/49), tu_0026FE50 (4/91), tu_002714C0 (1/66), tu_00293388 (1/15), tu_002B7118 (2/39), tu_002B79F8 (8/297)
- Joined to existing units (their owners should take these): fe/fe3dscene +1/15, fe/fe3dcharacter +1/15, tu_00268940 +4/632, fe/fe3danim +1/59, fe/fe3dmenu +1/167, tu_00270038 +1/15, tu_00270328 +1/17, fe/fe3dstate +2/73, fe/fe3dstates_character +1/33, fe/fe3dstates_character +11/299, fe/fe3dstates_title +11/299, ui/uidef +1/17, tu_002AD250 +1/106, fe/fe3dwidgets +2/126, tu_002B51D8 +3/55, tu_002B69B0 +1/15, tu_002B6AE0 +1/22, tu_002B71D0 +1/22

In brackets: real functions/instructions. New units without real functions (initialisers, type info, tiny functions) are left out.

## The gaps (step 1)

Tiny = 12 instructions or fewer; TI = type info; init = static initialisers. "Declared" counts functions whose name (and class) an existing header has.

| Gap | Bytes | Functions | Real | Tiny | TI | Init | Before | After | Calls most | Declared in |
|---|---|---|---|---|---|---|---|---|---|---|
| 1000B8-102800 | 0x2748 | 7 | 4 | 3 | 0 | 0 | lib/sdk/sce/crt0 | tu_00102800 | gap 00127298 13, gap 001029D0 11, tu_0015F060 9 | - |
| 1029D0-104780 | 0x1DB0 | 26 | 11 | 14 | 0 | 1 | tu_00102800 | unk_00104780 | tu_0015F060 16, ai/boarder 16, gap 001029D0 9 | - |
| 104790-1055F0 | 0xE60 | 11 | 8 | 3 | 0 | 0 | unk_00104780 | tu_001055F0 | ai/boarder 11, gap 00125088 6, tu_0015F060 5 | - |
| 105A60-105BC0 | 0x160 | 5 | 1 | 3 | 0 | 1 | tu_001055F0 | tu_00105BC0 | replay/replay 2 | - |
| 105DC0-106540 | 0x780 | 10 | 6 | 3 | 0 | 1 | tu_00105BC0 | unk_00106540 | ai/boarder 9, tu_0015F060 5, replay/replay 2 | - |
| 106548-106668 | 0x120 | 4 | 1 | 2 | 0 | 1 | unk_00106540 | tu_00106668 | - | 2: ai/boarderhandler.h 2 |
| 106A00-106A40 | 0x40 | 2 | 0 | 2 | 0 | 0 | tu_00106668 | unk_00106A40 | replay/replay 2 | - |
| 106A48-106DC0 | 0x378 | 6 | 2 | 3 | 0 | 1 | unk_00106A40 | unk_00106DC0 | tu_00175450 4, ui/overlayman 2, ai/boarder 2 | - |
| 106DC8-107628 | 0x860 | 3 | 3 | 0 | 0 | 0 | unk_00106DC0 | tu_00107628 | gap 0015ADA8 13, gap 00107730 12, gap 00125088 4 | - |
| 107730-108190 | 0xA60 | 7 | 3 | 3 | 0 | 1 | tu_00107628 | unk_00108190 | tu_0015F060 7, gap 0015ADA8 4, tu_001551C0 2 | - |
| 108198-108378 | 0x1E0 | 5 | 2 | 2 | 0 | 1 | unk_00108190 | tu_00108378 | ai/boarder 6, tu_0015F060 1, gap 00123A88 1 | - |
| 109308-10AFE0 | 0x1CD8 | 18 | 7 | 9 | 0 | 2 | tu_00108378 | unk_0010AFE0 | gap 001029D0 14, ai/boarder 7, gap 00127298 5 | - |
| 10AFE8-10EBC8 | 0x3BE0 | 17 | 9 | 6 | 0 | 2 | unk_0010AFE0 | unk_0010EBC8 | gap 001029D0 41, gap 0010EBD0 13, gap 00125088 9 | - |
| 10EBD0-1108F0 | 0x1D20 | 23 | 10 | 12 | 0 | 1 | unk_0010EBC8 | ai/ai | gap 00127298 17, gap 001029D0 15, tu_0015F060 15 | - |
| 112848-112B88 | 0x340 | 4 | 4 | 0 | 0 | 0 | ai/ai | ai/aistate | tu_00201B50 8, gap 00201018 2, ui/overlayman 2 | 4: ai/ai.h 4 |
| 114B20-114C00 | 0xE0 | 9 | 1 | 7 | 1 | 0 | ai/aistate | tu_00114C00 | gap 0017CC08 1, bx/bxobjnode 1, tu_002F8D68 1 | 1: ai/ai.h 1 |
| 1150B0-115100 | 0x50 | 1 | 0 | 0 | 1 | 0 | tu_00114C00 | tu_00115100 | tu_00114C00 1, tu_002F8D68 1 | - |
| 115A30-115E28 | 0x3F8 | 7 | 3 | 3 | 0 | 1 | tu_00115100 | ai/aiworld | gap 00115A30 3, gap 00250428 1, ai/aiworld 1 | 5: ai/aiworld.h 3, ai/ai.h 2 |
| 116668-116828 | 0x1C0 | 4 | 2 | 0 | 1 | 1 | ai/aiworld | ai/boarder | gap 0017CC08 1, bx/bxobjnode 1, tu_002F8D68 1 | 1: ai/aiworld.h 1 |
| 123A88-124DD0 | 0x1348 | 10 | 5 | 4 | 0 | 1 | ai/boarder | tu_00124DD0 | ai/boarder 23, gap 00123A88 5, gap 001029D0 5 | 3: ai/ai.h 3 |
| 125088-126FC0 | 0x1F38 | 18 | 15 | 2 | 0 | 1 | tu_00124DD0 | tu_00126FC0 | gap 001029D0 13, gap 00125088 13, ai/boarder 9 | 1: ai/ai.h 1 |
| 127298-132648 | 0xB3B0 | 63 | 52 | 9 | 0 | 2 | tu_00126FC0 | ai/boarderrender | gap 001029D0 84, tu_0015F060 35, gap 00127298 34 | 1: ai/ai.h 1 |
| 137098-1370A8 | 0x10 | 2 | 0 | 2 | 0 | 0 | ai/boarderrender | unk_001370A8 | - | - |
| 1370C8-138210 | 0x1148 | 14 | 8 | 5 | 0 | 1 | unk_001370A8 | tu_00138210 | tu_00138210 18, gap 001370C8 8, gap 001029D0 3 | - |
| 13A758-13A768 | 0x10 | 2 | 0 | 2 | 0 | 0 | tu_00138210 | unk_0013A768 | - | - |
| 13A788-13A8E0 | 0x158 | 4 | 3 | 0 | 1 | 0 | unk_0013A768 | object/counternode | tu_002F8D68 2, bx/bxobjnode 2, bx/blockman 1 | 2: object/counternode.h 2 |
| 13B748-13B750 | 0x8 | 1 | 0 | 1 | 0 | 0 | object/counternode | unk_0013B750 | - | 1: object/counternode.h 1 |
| 13B770-13B798 | 0x28 | 1 | 0 | 1 | 0 | 0 | unk_0013B750 | unk_0013B798 | - | 1: object/counternode.h 1 |
| 13B7A8-13B7C0 | 0x18 | 3 | 0 | 3 | 0 | 0 | unk_0013B798 | unk_0013B7C0 | - | 2: object/counternode.h 2 |
| 13B7D0-13B880 | 0xB0 | 3 | 0 | 1 | 2 | 0 | unk_0013B7C0 | tu_0013B880 | tu_002F8D68 2, bx/bxobjnode 1, ai/boarder 1 | 2: object/counternode.h 2 |
| 13B8C0-13BAD8 | 0x218 | 3 | 3 | 0 | 0 | 0 | tu_0013B880 | object/scriptnode | bx/bxobjnode 2, gap 0013B8C0 2, object/scriptnode 2 | 3: object/scriptnode.h 3 |
| 13D5C8-13D680 | 0xB8 | 3 | 0 | 1 | 2 | 0 | object/scriptnode | tu_0013D680 | tu_002F8D68 2, gap 0013D5C8 1, bx/bxobjnode 1 | 1: object/scriptnode.h 1 |
| 13D6C0-13E0B8 | 0x9F8 | 4 | 4 | 0 | 0 | 0 | tu_0013D680 | object/railmannode | gap 002391D0 18, gap 001536F8 6, gap 0014FA00 4 | - |
| 1494F8-149550 | 0x58 | 1 | 0 | 0 | 1 | 0 | object/railmannode | tu_00149550 | bx/bxobjnode 1, tu_002F8D68 1 | 1: object/railmannode.h 1 |
| 1496F8-1497A8 | 0xB0 | 2 | 1 | 0 | 1 | 0 | tu_00149550 | tu_001497A8 | tu_001497A8 1, object/counternode 1, tu_00149B00 1 | 1: object/railmannode.h 1 |
| 149A50-149B00 | 0xB0 | 3 | 1 | 1 | 1 | 0 | tu_001497A8 | tu_00149B00 | realcore/system/cmn/memfill 1, tu_00149B00 1, gap 0013B7D0 1 | 2: ai/aiworld.h 1, object/railmannode.h 1 |
| 14F020-14F2F0 | 0x2D0 | 9 | 0 | 0 | 9 | 0 | main/lessonman | unk_0014F2F0 | gap 0014F350 9, tu_002F8D68 9 | - |
| 14F2F8-14F348 | 0x50 | 1 | 0 | 0 | 1 | 0 | unk_0014F2F0 | unk_0014F348 | gap 0014F350 1, tu_002F8D68 1 | - |
| 14F350-14F400 | 0xB0 | 3 | 0 | 1 | 2 | 0 | unk_0014F348 | unk_0014F400 | tu_002F8D68 2, tu_00114C00 2 | 1: fe/fe3dwidgets.h 1 |
| 14F408-14F458 | 0x50 | 1 | 0 | 0 | 1 | 0 | unk_0014F400 | unk_0014F458 | tu_00114C00 1, tu_002F8D68 1 | - |
| 14F460-14F4B0 | 0x50 | 1 | 0 | 0 | 1 | 0 | unk_0014F458 | unk_0014F4B0 | tu_00114C00 1, tu_002F8D68 1 | - |
| 14F4B8-14F508 | 0x50 | 1 | 0 | 0 | 1 | 0 | unk_0014F4B0 | unk_0014F508 | tu_00114C00 1, tu_002F8D68 1 | - |
| 14F550-14F608 | 0xB8 | 4 | 1 | 2 | 1 | 0 | tu_0014F510 | tu_0014F608 | tu_00114C00 1, bx/blockman 1, mem/memfree 1 | 2: input/input.h 1, render/unknown337fe8.h 1 |
| 14FA00-150E38 | 0x1438 | 26 | 21 | 5 | 0 | 0 | tu_0014F608 | tu_00150E38 | tu_0014F608 21, gap 0014FA00 21, gap 0010EBD0 10 | 8: ai/ai.h 6, object/broadphasebox.h 2 |
| 1536C8-1536D8 | 0x10 | 2 | 0 | 2 | 0 | 0 | tu_00150E38 | unk_001536D8 | - | - |
| 1536F8-154688 | 0xF90 | 20 | 9 | 9 | 1 | 1 | unk_001536D8 | tu_00154688 | gap 001029D0 5, tu_002F8D68 2, gap 0010EBD0 2 | 5: fe/fe3dstates_character.h 2, ai/boarderhandler.h 1 |
| 155120-1551C0 | 0xA0 | 3 | 1 | 1 | 1 | 0 | tu_00154688 | tu_001551C0 | tu_002F8D68 1, bx/blockman 1, mem/memfree 1 | 1: _Unknown/tu_00154688.h 1 |
| 156900-157DA0 | 0x14A0 | 22 | 17 | 4 | 0 | 1 | tu_001551C0 | tu_00157DA0 | gap 00156900 24, tu_001551C0 10, main/gamedata 4 | 15: ai/ai.h 12, ai/animbank.h 2 |
| 15A760-15AD18 | 0x5B8 | 35 | 9 | 23 | 1 | 2 | tu_00157DA0 | tu_0015AD18 | tu_00157DA0 4, tu_00203A40 2, replay/replay 2 | 4: ai/skelsequence.h 3, ai/boardersequence.h 1 |
| 15ADA8-15F060 | 0x42B8 | 10 | 8 | 2 | 0 | 0 | tu_0015AD18 | tu_0015F060 | tu_00203A40 5, tu_00157DA0 3, gap 0015ADA8 2 | 4: ai/ai.h 4 |
| 161528-1617A0 | 0x278 | 9 | 6 | 2 | 0 | 1 | tu_0015F060 | main/gamedata | tu_00203A40 5, tu_0015F060 4, tu_00168720 2 | 5: ai/ai.h 5 |
| 166840-167D98 | 0x1558 | 16 | 9 | 5 | 0 | 2 | main/gamedata | unk_00167D98 | main/gamedata 3, gap 00161528 2, mem/memfree 1 | 8: main/gamedata.h 8 |
| 167DA0-1682D8 | 0x538 | 9 | 5 | 4 | 0 | 0 | unk_00167D98 | unk_001682D8 | gap 00167DA0 6, main/gamedata 1 | 1: _Unknown/tu_002307F0.h 1 |
| 1682E0-168360 | 0x80 | 1 | 0 | 0 | 0 | 1 | unk_001682D8 | tu_00168360 | - | - |
| 168688-168720 | 0x98 | 2 | 1 | 1 | 0 | 0 | tu_00168360 | tu_00168720 | tu_00114C00 1 | 2: _Unknown/tu_00168720.h 2 |
| 16B960-16BCB0 | 0x350 | 17 | 6 | 11 | 0 | 0 | tu_00168720 | tu_0016BCB0 | gap 0016B960 3, tu_00168720 2, tu_0016BCB0 2 | 12: main/gamedata.h 7, ui/overlayman_callees.h 4 |
| 16DCC0-16DF00 | 0x240 | 11 | 2 | 6 | 2 | 1 | tu_0016D990 | tu_0016DF00 | tu_00114C00 2, tu_002F8D68 2, gap 0016DCC0 2 | 7: ai/ai.h 7 |
| 16DF40-16E4C0 | 0x580 | 11 | 10 | 1 | 0 | 0 | tu_0016DF00 | tu_0016E4C0 | gap 0016DF40 22, gap 002FB538 3, bx/blockman 1 | - |
| 16E518-16E7F0 | 0x2D8 | 8 | 3 | 2 | 1 | 2 | tu_0016E4C0 | tu_0016E7F0 | gap 0016DF40 6, gap 0016E518 2, gap 0016DCC0 2 | 5: ai/ai.h 5 |
| 16E830-1703B8 | 0x1B88 | 7 | 4 | 2 | 0 | 1 | tu_0016E7F0 | unk_001703B8 | gap 00250428 6, gap 0025D7B0 5, gap 00259030 5 | 3: ai/ai.h 3 |
| 1703C0-171300 | 0xF40 | 8 | 6 | 1 | 0 | 1 | unk_001703B8 | unk_00171300 | gap 001730E0 15, gap 001703C0 13, gap 0016DCC0 7 | 3: ai/ai.h 3 |
| 171308-171410 | 0x108 | 5 | 0 | 3 | 1 | 1 | unk_00171300 | tu_00171410 | gap 0016DCC0 3, tu_002F8D68 1, tu_00114C00 1 | 2: ai/ai.h 2 |
| 171450-171FE0 | 0xB90 | 11 | 5 | 4 | 1 | 1 | tu_00171410 | tu_00171FE0 | gap 00171450 5, gap 001370C8 2, gap 00250428 2 | 3: ai/ai.h 3 |
| 172020-172268 | 0x248 | 9 | 3 | 4 | 1 | 1 | tu_00171FE0 | tu_00172268 | gap 0016DCC0 2, bx/blockman 1, mem/memfree 1 | 4: ai/ai.h 4 |
| 1722A8-1730D8 | 0xE30 | 3 | 2 | 1 | 0 | 0 | tu_00172268 | unk_001730D8 | gap 001370C8 8, gap 00250428 3, gap 001029D0 2 | 2: ai/ai.h 2 |
| 1730E0-175450 | 0x2370 | 31 | 18 | 12 | 0 | 1 | unk_001730D8 | tu_00175450 | gap 001730E0 29, gap 0016DCC0 19, gap 001370C8 11 | 16: ai/ai.h 15, main/lessonman.h 1 |
| 177EC0-177F00 | 0x40 | 1 | 0 | 0 | 1 | 0 | tu_00175450 | tu_00177F00 | tu_002F8D68 1 | 1: ai/ai.h 1 |
| 178078-178240 | 0x1C8 | 7 | 4 | 3 | 0 | 0 | tu_00177F00 | camera/camcontrol | bx/blockman 1, mem/memfree 1, gap 0017CC08 1 | 1: camera/camcontrol.h 1 |
| 178DC8-178FA0 | 0x1D8 | 6 | 0 | 3 | 1 | 2 | camera/camcontrol | tu_00178FA0 | tu_00175450 1, gap 001730E0 1, bx/bxobjnode 1 | 1: camera/camcontrol.h 1 |
| 179068-1790B0 | 0x48 | 2 | 1 | 1 | 0 | 0 | tu_00178FA0 | unk_001790B0 | tu_00114C00 1, bx/blockman 1, mem/memfree 1 | 1: camera/camcontrol.h 1 |
| 1790B8-179860 | 0x7A8 | 12 | 1 | 8 | 0 | 3 | unk_001790B0 | input/input | gap 001790B8 56, input/input 1 | 5: input/input.h 3, main/lessonman.h 2 |
| 17A208-17A420 | 0x218 | 10 | 4 | 5 | 1 | 0 | input/input | input/ps2pad | realcore/system/cmn/memcopy 6, tu_002F8D68 1, bx/blockman 1 | 2: input/input.h 1, main/lessonman.h 1 |
| 17ABC0-17AD10 | 0x150 | 3 | 3 | 0 | 0 | 0 | input/ps2pad | tu_0017AD10 | bx/blockman 2, mem/memfree 2, input/ps2pad 1 | 1: input/padcache.h 1 |
| 17CC08-17CFE0 | 0x3D8 | 14 | 14 | 0 | 0 | 0 | bx/appman | bx/bxobjnode | realcore/std/cmn/ustrspf 2, bx/bxobjnode 2, bx/blockman 1 | 7: ui/overlayman_callees.h 3, bx/bxobjnode.h 2 |
| 1819F8-181A58 | 0x60 | 2 | 0 | 1 | 1 | 0 | tu_0017E0F8 | unk_00181A58 | tu_00181AD0 1, tu_002F8D68 1, gap 00181F18 1 | 1: render/unknown337fe8.h 1 |
| 181A68-181AB8 | 0x50 | 1 | 0 | 0 | 1 | 0 | unk_00181A58 | unk_00181AB8 | tu_00114C00 1, tu_002F8D68 1 | - |
| 181F18-182060 | 0x148 | 6 | 2 | 3 | 1 | 0 | tu_00181AD0 | tu_00182060 | bx/blockman 1, mem/memfree 1, ai/boarder 1 | 1: render/unknown337fe8.h 1 |
| 182170-182418 | 0x2A8 | 1 | 1 | 0 | 0 | 0 | tu_001820B0 | bx/ps2main | - | 1: bx/ps2main.h 1 |
| 182CC8-182D08 | 0x40 | 1 | 1 | 0 | 0 | 0 | bx/ps2main | main/loadscreens | bx/blockman 1, mem/memfree 1 | - |
| 184508-184578 | 0x70 | 3 | 1 | 2 | 0 | 0 | main/loadscreens | unk_00184578 | tu_00114C00 1, gap 00181F18 1, bx/blockman 1 | - |
| 184580-1845A0 | 0x20 | 1 | 0 | 1 | 0 | 0 | unk_00184578 | tu_001845A0 | - | - |
| 1859C0-185B18 | 0x158 | 3 | 3 | 0 | 0 | 0 | tu_001845A0 | util/courseresolve | util/courseresolve 7, gap 001859C0 1, tu_00149B00 1 | - |
| 186170-186268 | 0xF8 | 4 | 3 | 1 | 0 | 0 | util/courseresolve | tu_00186268 | bx/blockman 2, mem/memfree 2, gap 00186348 2 | 2: bx/appman.h 2 |
| 186348-1864F8 | 0x1B0 | 8 | 4 | 4 | 0 | 0 | tu_00186268 | tu_001864F8 | gap 002FB538 2, bx/blockman 1, mem/memfree 1 | 5: bx/appman.h 4, video/videomodule.h 1 |
| 186B68-186BA8 | 0x40 | 1 | 1 | 0 | 0 | 0 | tu_00186AB0 | unk_00186BA8 | bx/blockman 1, mem/memfree 1 | - |
| 18E720-18EBC8 | 0x4A8 | 13 | 4 | 7 | 2 | 0 | util/menu | unk_0018EBC8 | gap 00194138 4, replay/replay 3, tu_002F8D68 2 | 3: util/menu.h 2, replay/replay.h 1 |
| 18EBD0-18F020 | 0x450 | 5 | 5 | 0 | 0 | 0 | unk_0018EBC8 | replay/replay | replay/replay 4, gap 0018EBD0 4, gap 00194138 3 | 3: replay/replay.h 3 |
| 194138-196128 | 0x1FF0 | 59 | 37 | 21 | 0 | 1 | replay/replay | tu_00196128 | replay/replay 21, gap 00194138 13, camera/camcontrol 12 | 42: replay/replay.h 34, fe/fe3dwidgets.h 7 |
| 1961E8-196700 | 0x518 | 11 | 5 | 5 | 0 | 1 | tu_00196128 | path/aipath | gap 001961E8 3, render/font 3, gap 0017CC08 1 | 6: fe/fe3dwidgets.h 6 |
| 196758-196990 | 0x238 | 6 | 2 | 2 | 1 | 1 | path/aipath | tu_00196990 | path/pathsys 1, gap 00197CF0 1, tu_002F8D68 1 | - |
| 196A58-197910 | 0xEB8 | 18 | 9 | 1 | 1 | 7 | tu_00196990 | path/pathsys | gap 00198688 14, gap 001029D0 4, gap 00196A58 2 | 4: path/pathsys.h 4 |
| 197CF0-1983D0 | 0x6E0 | 13 | 5 | 7 | 1 | 0 | path/pathsys | tu_001983D0 | gap 00198688 4, tu_00149B00 3, tu_001983D0 2 | 5: path/pathsys.h 5 |
| 198688-198810 | 0x188 | 7 | 3 | 3 | 0 | 1 | tu_001983D0 | tu_00198810 | realcore/system/cmn/memcopy 3, bx/blockman 1, mem/memfree 1 | 4: path/pathsys.h 4 |
| 19B0D0-19C910 | 0x1840 | 19 | 17 | 1 | 0 | 1 | tu_0019B090 | render/font | gap 00250428 4, gap 0019B0D0 3, tu_00149B00 2 | 8: render/unknown337fe8.h 4, main/loadmodules.h 4 |
| 19E6A0-19E888 | 0x1E8 | 5 | 4 | 0 | 0 | 1 | render/font | ui/hudoverlay | bx/blockman 2, mem/memfree 2 | 1: fe/fe3dstates_character.h 1 |
| 1A6B38-1A6BA0 | 0x68 | 2 | 0 | 1 | 1 | 0 | ui/hudoverlay | ui/overlayman | gap 001C0210 1, tu_002F8D68 1 | 1: ui/hudoverlay.h 1 |
| 1C0210-1C03E8 | 0x1D8 | 10 | 2 | 6 | 2 | 0 | ui/overlayman | tu_001C03E8 | tu_002F8D68 2, bx/bxobjnode 1, gap 001FB230 1 | 3: ui/overlayman.h 2, render/bxps2tex.h 1 |
| 1C04F8-1C09C8 | 0x4D0 | 9 | 8 | 1 | 0 | 0 | tu_001C03E8 | unk_001C09C8 | gap 002FB538 5, gap 001C04F8 3 | 6: render/bxps2tex.h 4, render/ps2intc.h 2 |
| 1C09D0-1C0CD8 | 0x308 | 3 | 3 | 0 | 0 | 0 | unk_001C09C8 | render/bxps2tex | gap 001C09D0 2 | - |
| 1C7210-1C7810 | 0x600 | 4 | 3 | 0 | 1 | 0 | render/bxps2tex | object/objnodes | render/ps2graphicsman 2, util/menu 2, tu_002F8D68 1 | - |
| 1C7E08-1C7E90 | 0x88 | 2 | 1 | 0 | 1 | 0 | object/objnodes | tu_001C7E90 | gap 0017CC08 1, bx/bxobjnode 1, tu_002F8D68 1 | 1: object/objnodes.h 1 |
| 1C9AF0-1C9B60 | 0x70 | 2 | 1 | 1 | 0 | 0 | visualfx/snowfall | render/fogman | gap 0017CC08 1, render/fogman 1 | - |
| 1CAD28-1CAEF8 | 0x1D0 | 8 | 2 | 2 | 3 | 1 | render/fogman | tu_001CAEF8 | tu_002F8D68 3, bx/blockman 2, mem/memfree 2 | 3: render/fogman.h 3 |
| 1CAFD0-1CB300 | 0x330 | 7 | 6 | 0 | 0 | 1 | tu_001CAEF8 | object/keyframeanim | replay/replay 4, gap 001CAFD0 3, realcore/system/cmn/memfill 2 | 3: object/keyframeanim.h 3 |
| 1CBA68-1CBB38 | 0xD0 | 3 | 2 | 0 | 1 | 0 | object/keyframeanim | tu_001CBB38 | gap 001CAFD0 1, tu_001CBB38 1, tu_002F8D68 1 | 2: object/keyframeanim.h 2 |
| 1CBBC8-1CBDB8 | 0x1F0 | 1 | 1 | 0 | 0 | 0 | tu_001CBB38 | tu_001CBDB8 | gap 0017CC08 1 | - |
| 1CC088-1CD040 | 0xFB8 | 2 | 2 | 0 | 0 | 0 | tu_001CBDB8 | render/lightman | gap 00250428 4, gap 001370C8 2 | 1: object/lensfx.h 1 |
| 1CE400-1CE580 | 0x180 | 4 | 2 | 1 | 1 | 0 | render/lightman | main/memcard | realcore/system/cmn/memfill 2, tu_002F8D68 1, bx/blockman 1 | 2: render/lightman.h 1, main/memcard.h 1 |
| 1D3B08-1D3BB0 | 0xA8 | 4 | 1 | 2 | 1 | 0 | main/memcard | ui/mockupeditor | tu_002F8D68 1, bx/blockman 1, mem/memfree 1 | 1: main/memcard.h 1 |
| 1D4F80-1D8BC8 | 0x3C48 | 28 | 15 | 12 | 0 | 1 | ui/mockupeditor | tu_001D8BC8 | gap 001029D0 63, gap 001D4F80 23, bx/bxutil 9 | 5: object/railmannode.h 5 |
| 1D9A68-1D9C40 | 0x1D8 | 6 | 2 | 1 | 1 | 2 | tu_001D8BC8 | render/ps2bezierman | bx/bxobjnode 1, tu_002F8D68 1, bx/blockman 1 | 1: render/ps2bezierman.h 1 |
| 1DB898-1DB908 | 0x70 | 5 | 0 | 4 | 1 | 0 | render/ps2bezierman | render/ps2graphicsman | render/ps2graphicsman 1, tu_002F8D68 1 | 1: render/ps2bezierman.h 1 |
| 1EA358-1EA408 | 0xB0 | 3 | 2 | 1 | 0 | 0 | tu_001EA318 | tu_001EA408 | bx/blockman 2, mem/memfree 2 | - |
| 1EB580-1EB6B8 | 0x138 | 2 | 1 | 0 | 1 | 0 | tu_001EA408 | ui/replayoverlay | render/lightman 1, tu_002F8D68 1, ui/overlayman 1 | - |
| 1F0858-1F8C98 | 0x8440 | 21 | 17 | 4 | 0 | 0 | ui/replayoverlay | tu_001F8C98 | gap 001F0858 7, bx/blockman 2, mem/memfree 2 | 8: main/loadmodules.h 7, bx/appman.h 1 |
| 1FA090-1FA108 | 0x78 | 2 | 1 | 0 | 0 | 1 | tu_001F8C98 | object/splinepathnode | bx/blockman 1, mem/memfree 1 | - |
| 1FB230-1FF698 | 0x4468 | 28 | 21 | 3 | 2 | 2 | object/splinepathnode | unk_001FF698 | gap 0019B0D0 22, gap 002FA1B8 12, gap 001FB230 5 | 9: ai/ai.h 5, main/loadmodules.h 2 |
| 1FF6A0-1FF6F0 | 0x50 | 3 | 0 | 3 | 0 | 0 | unk_001FF698 | tu_001FF6F0 | gap 0014F550 1 | - |
| 200350-2008F8 | 0x5A8 | 4 | 4 | 0 | 0 | 0 | tu_001FF6F0 | tu_002008F8 | gap 0025EBE0 2, bx/blockman 1, mem/memfree 1 | 1: object/objnodes.h 1 |
| 201018-201B50 | 0xB38 | 14 | 5 | 8 | 0 | 1 | tu_002008F8 | tu_00201B50 | gap 002057A0 11, gap 00201018 11, realcore/file/cmn/loadpack 8 | 6: _Unknown/tu_00201B50.h 6 |
| 202478-203A40 | 0x15C8 | 11 | 9 | 1 | 1 | 0 | tu_00201B50 | tu_00203A40 | tu_00157DA0 9, gap 00202478 6, gap 001029D0 5 | 5: ai/ai.h 3, _Unknown/tu_00201B50.h 2 |
| 203E88-203E98 | 0x10 | 1 | 0 | 1 | 0 | 0 | tu_00203A40 | tu_00203E98 | - | - |
| 2057A0-208950 | 0x31B0 | 40 | 32 | 7 | 0 | 1 | tu_00203E98 | sound/asyncsys | gap 00250428 26, gap 002057A0 16, tu_00203E98 12 | 5: ai/ai.h 5 |
| 208C48-209F70 | 0x1328 | 18 | 13 | 4 | 1 | 0 | sound/asyncsys | sound/bankmanager | gap 00208C48 12, realcore/file/cmn/hlafile 7, snd/cmn/sbadd 4 | 11: sound/asyncsys.h 6, sound/bankmanager.h 5 |
| 20A6B0-20BB98 | 0x14E8 | 31 | 22 | 8 | 1 | 0 | sound/bankmanager | sound/bankmonitor | snd/cmn/sserver 33, gap 0020A6B0 20, sound/streamsys 6 | 15: sound/bankmonitor.h 13, sound/bankmanager.h 2 |
| 20C200-20C560 | 0x360 | 15 | 7 | 7 | 1 | 0 | sound/bankmonitor | sound/banksys | gap 0020A6B0 5, bx/blockman 2, mem/memfree 2 | 4: sound/bankmonitor.h 4 |
| 20D2D8-20DA50 | 0x778 | 9 | 6 | 2 | 1 | 0 | sound/banksys | sound/bxaudio | gap 002FA1B8 3, gap 0020A6B0 1, tu_002F8D68 1 | 1: sound/banksys.h 1 |
| 21E6E0-21E8D8 | 0x1F8 | 8 | 6 | 1 | 1 | 0 | sound/bxaudio | sound/controller | tu_00114C00 3, snd/cmn/sserver 2, bx/blockman 2 | 4: sound/bxaudio.h 2, sound/bankmonitor.h 2 |
| 21EB70-21EFB0 | 0x440 | 10 | 8 | 0 | 1 | 1 | sound/controller | sound/crowdsys | sound/crowdsys 3, tu_00114C00 2, gap 00208C48 1 | 9: sound/crowdsys.h 7, sound/controller.h 1 |
| 2214D0-221A00 | 0x530 | 13 | 10 | 2 | 1 | 0 | sound/crowdsys | sound/midisys | gap 002214D0 6, gap 0021EB70 3, tu_00114C00 3 | 8: sound/fileparser.h 7, sound/crowdsys.h 1 |
| 222888-222BA0 | 0x318 | 13 | 3 | 8 | 1 | 1 | sound/midisys | sound/monitor | gap 00222888 6, gap 0020D2D8 1, tu_002F8D68 1 | 5: sound/monitor.h 4, sound/midisys.h 1 |
| 222C50-222FE8 | 0x398 | 14 | 6 | 7 | 1 | 0 | sound/monitor | sound/musicsys | gap 00222888 5, gap 00222C50 1, gap 00226DD8 1 | 4: sound/monitor.h 4 |
| 225A90-225FD8 | 0x548 | 33 | 12 | 19 | 1 | 1 | sound/musicsys | sound/ps2soundman | sound/musicsys 12, bx/blockman 2, mem/memfree 2 | 14: sound/musicsys.h 12, snd.h 1 |
| 2266A8-226848 | 0x1A0 | 6 | 4 | 0 | 2 | 0 | sound/ps2soundman | sound/sndplayopts | tu_002F8D68 2, bx/blockman 2, mem/memfree 2 | 3: sound/ps2soundman.h 3 |
| 226DD8-2279C8 | 0xBF0 | 45 | 10 | 34 | 1 | 0 | sound/sndplayopts | sound/soundsys | gap 002FA1B8 2, snd/cmn/splysdef 1, gap 00227A78 1 | 4: sound/sndplayopts.h 3, sound/soundsys.h 1 |
| 227A78-227B38 | 0xC0 | 4 | 2 | 1 | 1 | 0 | sound/soundsys | sound/speechsys | tu_002F8D68 1, bx/blockman 1, mem/memfree 1 | 2: sound/soundsys.h 1, sound/speechsys.h 1 |
| 228AC0-228FB0 | 0x4F0 | 14 | 7 | 5 | 1 | 1 | sound/speechsys | sound/streamsys | sound/speechsys 6, gap 00228AC0 2, bx/blockman 2 | 7: sound/speechsys.h 3, _Unknown/tu_002307F0.h 3 |
| 229AE8-22A6D8 | 0xBF0 | 34 | 23 | 9 | 1 | 1 | sound/streamsys | tu_0022A6D8 | sound/streamsys 19, snd/cmn/sserver 4, mem/memfree 3 | 18: sound/streamsys.h 16, _Unknown/tu_002307F0.h 2 |
| 22BD68-22BE18 | 0xB0 | 2 | 0 | 1 | 0 | 1 | sound/icepick/worldtrigger | sound/icepick/worldtriggermanager | - | - |
| 22E4A0-22E550 | 0xB0 | 2 | 2 | 0 | 0 | 0 | sound/icepick/worldtriggermanager | tu_0022E550 | bx/blockman 1, mem/memfree 1, gap 002FA1B8 1 | - |
| 22E5A8-2307F0 | 0x2248 | 95 | 94 | 0 | 0 | 1 | tu_0022E550 | tu_002307F0 | lib/spch/spchevnt 91, gap 002FA1B8 85, gap 00228AC0 1 | 58: _Unknown/tu_002307F0.h 57, sound/bxaudio.h 1 |
| 2356A0-235778 | 0xD8 | 3 | 2 | 1 | 0 | 0 | tu_002307F0 | unk_00235778 | gap 00228AC0 2, gap 00229AE8 2, gap 00208C48 1 | 2: sound/bxaudio.h 2 |
| 235780-235D58 | 0x5D8 | 3 | 3 | 0 | 0 | 0 | unk_00235778 | tu_00235D58 | gap 00228AC0 6, sound/bxaudio 4, gap 0020C200 2 | 2: sound/bxaudio.h 2 |
| 235DC8-236530 | 0x768 | 14 | 10 | 2 | 0 | 2 | tu_00235D58 | tu_00236530 | gap 001029D0 6, tu_00114C00 2, bx/blockman 2 | 5: intersect/worldboarder.h 5 |
| 236758-238AF0 | 0x2398 | 11 | 10 | 1 | 0 | 0 | tu_00236530 | tu_00238AF0 | tu_0023B520 8, gap 001029D0 3, bx/blockman 1 | 4: intersect/tree.h 3, intersect/worldboarder.h 1 |
| 238DD0-2391C8 | 0x3F8 | 3 | 3 | 0 | 0 | 0 | tu_00238AF0 | unk_002391C8 | tu_00149B00 6, gap 002391D0 2, bx/blockman 1 | - |
| 2391D0-23B520 | 0x2350 | 35 | 26 | 7 | 2 | 0 | unk_002391C8 | tu_0023B520 | unk_002391C8 24, gap 002391D0 21, realcore/system/cmn/memcopy 8 | 11: intersect/tree.h 11 |
| 23D088-23D160 | 0xD8 | 4 | 2 | 1 | 1 | 0 | tu_0023B520 | bx/blockman | bx/blockman 2, mem/memfree 2, tu_002F8D68 1 | 1: ai/asyncbigfile.h 1 |
| 23D738-23D940 | 0x208 | 4 | 4 | 0 | 0 | 0 | util/bxmemcard | util/bxps2memcard | util/bxps2memcard 1 | 2: main/memcard.h 1, util/bxps2memcard.h 1 |
| 2400A8-2400F8 | 0x50 | 1 | 0 | 0 | 1 | 0 | util/bxps2memcard | tu_002400F8 | tu_002400F8 1, tu_002F8D68 1 | 1: util/bxps2memcard.h 1 |
| 24FF58-250328 | 0x3D0 | 13 | 0 | 3 | 9 | 1 | main/loadmodules | tu_00250328 | tu_002F8D68 9, gap 0024FF58 8, gap 0014F550 1 | 9: main/loadmodules.h 9 |
| 250368-250420 | 0xB8 | 4 | 2 | 2 | 0 | 0 | tu_00250328 | unk_00250420 | bx/blockman 2, mem/memfree 2, tu_00114C00 1 | - |
| 250428-251BC8 | 0x17A0 | 25 | 22 | 1 | 0 | 2 | unk_00250420 | intersect/aifwddiff | gap 00250428 16, replay/replay 4, gap 001029D0 2 | 6: math/eamath.h 2, _Unknown/tu_002307F0.h 1 |
| 251EF8-252220 | 0x328 | 12 | 6 | 4 | 2 | 0 | intersect/aifwddiff | main/courseresolve_common | intersect/aifwddiff 4, gap 002575B8 3, gap 00251EF8 2 | 2: intersect/aifwddiff.h 2 |
| 2555A8-2555E8 | 0x40 | 1 | 1 | 0 | 0 | 0 | main/courseresolve_common | main/courseresolve_ps2 | gap 00251EF8 1, main/courseresolve_common 1 | 1: main/courseresolve_ps2.h 1 |
| 256188-2575B0 | 0x1428 | 1 | 1 | 0 | 0 | 0 | main/courseresolve_ps2 | unk_002575B0 | - | - |
| 2575B8-2578C0 | 0x308 | 10 | 6 | 2 | 0 | 2 | unk_002575B0 | intersect/worldboarder | gap 002FB538 2, gap 002575B8 1, tu_00114C00 1 | - |
| 257D00-259028 | 0x1328 | 4 | 2 | 1 | 1 | 0 | intersect/worldboarder | unk_00259028 | gap 0025D7B0 1, tu_002F8D68 1, bx/blockman 1 | 1: intersect/worldboarder.h 1 |
| 259030-25C7C8 | 0x3798 | 12 | 10 | 2 | 0 | 0 | unk_00259028 | intersect/worldinttypes | gap 00259030 8, gap 001029D0 3, bx/bxobjnode 2 | - |
| 25D7B0-25D948 | 0x198 | 2 | 1 | 0 | 1 | 0 | intersect/worldinttypes | intersect/worldline | tu_002F8D68 1 | - |
| 25EBE0-25EDF0 | 0x210 | 8 | 2 | 5 | 1 | 0 | intersect/worldline | tu_0025EDF0 | gap 0025EBE0 2, intersect/aifwddiff 2, gap 0025D7B0 1 | 3: object/objunknown346488.h 3 |
| 260B18-260FE0 | 0x4C8 | 14 | 5 | 7 | 0 | 2 | tu_0025EDF0 | tu_00260FE0 | gap 0025EBE0 4, tu_00114C00 2, gap 00260B18 1 | 4: object/scriptnode.h 2, object/objunknown346488.h 2 |
| 261030-2611B0 | 0x180 | 6 | 3 | 2 | 1 | 0 | tu_00260FE0 | intersect/worldsphere | bx/blockman 2, mem/memfree 2, main/courseresolve_ps2 1 | 1: _Unknown/tu_0023B520.h 1 |
| 2615B8-261700 | 0x148 | 3 | 1 | 1 | 1 | 0 | intersect/worldsphere | intersect/worldsphtree | gap 002391D0 2, gap 0025D7B0 1, tu_002F8D68 1 | - |
| 261AA8-262960 | 0xEB8 | 43 | 41 | 1 | 1 | 0 | intersect/worldsphtree | fe/fe3dscene | fe/fe3dscene 8, fe/fe3danim 6, bx/core/hashname 4 | 36: fe/fe3dstates_title.h 17, fe/fe3dstates_character.h 12 |
| 265DD8-265E50 | 0x78 | 2 | 0 | 1 | 1 | 0 | fe/fe3dscene | tu_00265E50 | ui/uidef 1, tu_002F8D68 1, tu_00114C00 1 | 1: fe/fe3dscene.h 1 |
| 265E90-265ED0 | 0x40 | 1 | 1 | 0 | 0 | 0 | tu_00265E50 | unk_00265ED0 | bx/blockman 1, mem/memfree 1 | - |
| 267F08-268940 | 0xA38 | 6 | 5 | 1 | 0 | 0 | fe/fe3dcharacter | tu_00268940 | ui/uidef 14, gap 001FB230 7, main/lessonman 2 | 4: _Unknown/tu_00268940.h 4 |
| 269338-269388 | 0x50 | 1 | 0 | 0 | 1 | 0 | tu_00268940 | tu_00269388 | gap 002ADAC0 1, tu_002F8D68 1 | 1: fe/fe3dstate.h 1 |
| 269A20-269B08 | 0xE8 | 3 | 2 | 0 | 1 | 0 | tu_00269388 | fe/fe3danim | tu_00269388 1, tu_002F8D68 1, bx/core/hashname 1 | - |
| 26CC58-26CF60 | 0x308 | 20 | 2 | 17 | 1 | 0 | fe/fe3danim | tu_0026CF60 | input/ps2pad 2, ui/uidef 1, tu_002F8D68 1 | 11: fe/fe3dmenu.h 7, fe/fe3dstatemcoverlay.h 3 |
| 26D1C0-26D658 | 0x498 | 8 | 3 | 3 | 0 | 2 | tu_0026CF60 | fe/fe3dmenu | input/ps2pad 2, fe/fe3dscene 2, tu_00114C00 1 | 3: fe/fe3dscene.h 2, fe/fe3dmenu.h 1 |
| 26FA20-26FAA0 | 0x80 | 2 | 0 | 1 | 1 | 0 | fe/fe3dmenu | tu_0026FAA0 | gap 002ADAC0 1, tu_002F8D68 1 | 1: fe/fe3dmenu.h 1 |
| 26FE50-270038 | 0x1E8 | 7 | 4 | 2 | 0 | 1 | tu_0026FAA0 | tu_00270038 | tu_00269388 3, tu_00270038 2, ui/uidef 1 | 1: fe/fe3dscene.h 1 |
| 2702A0-270328 | 0x88 | 2 | 2 | 0 | 0 | 0 | tu_00270038 | tu_00270328 | bx/blockman 1, mem/memfree 1, sound/bxaudio 1 | - |
| 271140-271238 | 0xF8 | 2 | 0 | 0 | 1 | 1 | tu_00270328 | tu_00271238 | tu_00271238 1, tu_002F8D68 1 | 1: fe/fe3dsound.h 1 |
| 2714C0-2715C8 | 0x108 | 1 | 1 | 0 | 0 | 0 | tu_00271238 | fe/fe3dstate | - | - |
| 2764B8-2766B8 | 0x200 | 14 | 2 | 11 | 1 | 0 | fe/fe3dstate | tu_002766B8 | tu_00269388 7, ui/uidef 1, tu_002F8D68 1 | 1: fe/fe3dstatebase.h 1 |
| 276BE8-276C70 | 0x88 | 1 | 1 | 0 | 0 | 0 | tu_002766B8 | fe/fe3dstates_character | fe/fe3dstate 1 | 1: fe/fe3dstates_character.h 1 |
| 28E5E8-28EB40 | 0x558 | 15 | 11 | 3 | 1 | 0 | fe/fe3dstates_character | tu_0028EB40 | ui/uidef 15, tu_00269388 11, tu_002AD250 3 | 1: fe/fe3dstates_character.h 1 |
| 293338-2933D0 | 0x98 | 3 | 1 | 1 | 1 | 0 | fe/fe3dstatemcoverlay | fe/fe3dstates_title | fe/fe3dwidgets 1, tu_002F8D68 1, ui/uidef 1 | 1: fe/fe3dtextentry.h 1 |
| 29DCA8-29E200 | 0x558 | 15 | 11 | 3 | 1 | 0 | fe/fe3dstates_title | tu_0029E200 | ui/uidef 15, tu_00269388 11, tu_002AD250 3 | 1: fe/fe3dstates_title.h 1 |
| 2ABBC8-2ABC70 | 0xA8 | 4 | 1 | 2 | 1 | 0 | tu_002AB860 | ui/uidef | ui/uidef 2, gap 002764B8 1, tu_002F8D68 1 | 4: ui/uidef.h 3, _Unknown/tu_002AB860.h 1 |
| 2ADAC0-2ADCE8 | 0x228 | 3 | 1 | 1 | 1 | 0 | tu_002AD250 | fe/fe3dwidgets | tu_002AD250 1, ui/uidef 1, tu_002F8D68 1 | 1: fe/fe3dstate.h 1 |
| 2B4F20-2B51D8 | 0x2B8 | 7 | 2 | 4 | 1 | 0 | fe/fe3dwidgets | tu_002B51D8 | tu_002AD250 1, gap 00194138 1, gap 002ADAC0 1 | 1: fe/fe3dwidgets.h 1 |
| 2B6880-2B69B0 | 0x130 | 4 | 3 | 0 | 1 | 0 | tu_002B51D8 | tu_002B69B0 | gap 0026D1C0 2, gap 0026FA20 1, tu_002F8D68 1 | 1: _Unknown/tu_002B51D8.h 1 |
| 2B6A70-2B6AE0 | 0x70 | 2 | 1 | 1 | 0 | 0 | tu_002B69B0 | tu_002B6AE0 | bx/blockman 1, mem/memfree 1 | - |
| 2B70C0-2B71D0 | 0x110 | 5 | 3 | 2 | 0 | 0 | tu_002B6AE0 | tu_002B71D0 | gap 002B70C0 3, gap 002FB538 1, tu_00114C00 1 | 4: _Unknown/tu_002B6AE0.h 4 |
| 2B79A0-2B7BF8 | 0x258 | 10 | 4 | 6 | 0 | 0 | tu_002B71D0 | unk_002B7BF8 | gap 002B7C00 2, tu_002B71D0 2, gap 002FB538 1 | - |
| 2B7C00-2B7F58 | 0x358 | 10 | 5 | 5 | 0 | 0 | unk_002B7BF8 | tu_002B7F58 | tu_002B71D0 7, gap 002B70C0 2, gap 002FA1B8 2 | 2: _Unknown/tu_002B7F58.h 2 |
| 2B9F90-2B9FD8 | 0x48 | 2 | 0 | 1 | 1 | 0 | tu_002B7F58 | tu_002B9FD8 | tu_002F8D68 1 | 1: _Unknown/tu_002B7F58.h 1 |
| 2BAB08-2BAB58 | 0x50 | 1 | 0 | 0 | 1 | 0 | tu_002B9FD8 | tu_002BAB58 | tu_002BAB58 1, tu_002F8D68 1 | - |

By subject (the division above, so borders between subjects are approximate):

| Subject | Gaps | Functions | Real | Instructions |
|---|---|---|---|---|
| ai/rider | 24 | 276 | 157 | 30063 |
| object + animation | 25 | 158 | 70 | 4444 |
| animation + main | 11 | 101 | 54 | 8268 |
| camera | 17 | 131 | 63 | 5550 |
| replay/path/render | 33 | 267 | 154 | 11867 |
| render | 5 | 37 | 22 | 8553 |
| render + loading | 6 | 62 | 40 | 6582 |
| animation + sound | 4 | 90 | 67 | 5508 |
| sound | 16 | 317 | 200 | 5258 |
| intersect + maths | 12 | 120 | 84 | 7105 |
| intersect | 12 | 116 | 79 | 7711 |
| fe | 27 | 151 | 66 | 2595 |
