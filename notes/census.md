# Census of the not started functions, main 46e1206c (w04)

Read from the objects, retail's ELF and asm, the rows and the branches' git objects at about 21:30. Nothing was built.
Scripts: ~/tw/w04/.scratch/census_collect.py, census_br.py, c5.py, census_md.py (all together about a minute). Every function with its sort: notes/census.tsv.

## Totals

| Sort | Functions | Bytes | How |
|---|---|---|---|
| type info | 161 | 13056 | pattern: tools/type_info.py's scan of retail |
| static initialiser | 4 | 824 | name or initialiser table; asm read |
| destructor copy | 75 | 1136 | pattern: a jump to the base destructor, or only a vtable store and __builtin_delete |
| inline copy | 109 | 6776 | byte for byte the same as a function that has a body, calls included; 15 short ones read |
| SDK, libc, libgcc (stays asm) | 408 | 76872 | by unit; from 0x2E5000 up by address, unit and the names in it. I did not read each one |
| label | 11 | 0 | size 0: a label inside another function |
| **real code** | 79 | 117792 | what no pattern took |
| total | 847 | 216456 | |

Real code, 79 functions, 117792 bytes:

| State | Functions | Bytes |
|---|---|---|
| match on a queued branch (body, no percentage or row left there) | 38 | 35688 |
| partial on a queued branch | 8 | 23128 |
| draft or claim in a worker's notes, not on a queued branch | 11 | 23776 |
| **open, no body found** | 22 | 35200 |

## Open real code, by size

I read the calls of all of these, and the beginning of some; not every instruction. "SSX 3": looked up by name and address in its symbol file, "-" = no name found, which does not prove there is no counterpart.

| Address | Size | Unit | Function | SSX 3 | Note |
|---|---|---|---|---|---|
| 0027A5B8 | 13984 | fe/fe3dstates_character | `func_00276460__19cFE3DStateTrickBook` | - | w12's unit |
| 00276E28 | 6000 | fe/fe3dstates_character | `func_00276460__25cFE3DStateCharacterSelect` | - | w12's unit |
| 0028C718 | 3392 | fe/fe3dstates_character | `func_00276460__21cFE3DStateCustomBoard` | - | w12's unit |
| 002663F8 | 2560 | fe/fe3dcharacter | `unknownSlot10__14cFE3DCharacteri` | - | w11 lists it as left |
| 0025F598 | 1960 | _Unknown/tu_0025EDF0 | `func_0025F598` | - | w11: needs cObjUnknown346488's members |
| 0025EDF0 | 1704 | _Unknown/tu_0025EDF0 | `func_0025EDF0__FP17cObjUnknown346488i` | - | w11: same |
| 00255630 | 1520 | main/courseresolve_ps2 | `ResolveDataHeader__18cCourseResolve_PS2P12tResolveFile` | - |  |
| 002C2088 | 656 | _Unknown/tu_002C2088 | `func_002C2088` | - | $gp, recursive shape unpacking |
| 001C79E8 | 624 | object/objnodes | `func_0017DF00__14cSkyBoxObjNode` | cSkyBox::render, by name only |  |
| 002C2318 | 528 | _Unknown/tu_002C2088 | `UnpackStreamingShape` | - | $gp |
| 002C3540 | 496 | _Unknown/tu_002C34D8 | `func_002C3540` | - | $gp, byte-pair tree decoder (magic 0x47FB) |
| 002914D0 | 376 | fe/fe3dstatemcoverlay | `func_001D3A70__17cFEStateMCOverlayi` | - | w13's unit |
| 0025FD40 | 312 | _Unknown/tu_0025EDF0 | `func_0025FD40` | - | w11: same |
| 0025F498 | 256 | _Unknown/tu_0025EDF0 | `func_0025F498__FP17cObjUnknown346488i` | - | w11: same |
| 002AB918 | 224 | _Unknown/tu_002AB860 | `func_002717E8__15cFE3DStateVideo` | - |  |
| 002CE2C8 | 224 | realcore/system/cmn/abortmsg | `func_002CE2C8` | abortmsg: REAL_abortmessage or SYSTEM_abortmessage | $gp |
| 001CB658 | 192 | object/keyframeanim | `func_001CB658__14cMeshAnimFrameRC8t4Matrix` | cMeshAnimFrame::transform (object/keyframeanim) |  |
| 002C34D8 | 104 | _Unknown/tu_002C34D8 | `func_002C34D8` | - | $gp, helper of func_002C3540 |
| 0023B6B0 | 56 | _Unknown/tu_0023B520 | `gIsPointInsideTri__FRC8t4VectorT0T0T0f` | gIsPointInsideTri (intersect/worldinttypes) | calls a VU0 microprogram: only as C with inline asm, needs an evidence row |
| 002CE3A8 | 16 | realcore/system/cmn/abortmsg | `func_002CE3A8` | - | $gp |
| 001589B0 | 8 | _Unknown/tu_00157DA0 | `func_001589B0` | - | read: returns 0, nothing calls it |
| 002CE3B8 | 8 | realcore/system/cmn/abortmsg | `func_002CE3B8` | - | $gp |

$gp: the brief says to skip those, but 75 functions with $gp match on main already, so the 7 here are listed as open. Your decision.

## With a draft or a claim, not on a queued branch

| Address | Size | Unit | Function | Who | State, from their notes | SSX 3 |
|---|---|---|---|---|---|---|
| 00108378 | 3984 | _Unknown/tu_00108378 | `func_00108378__FPv` | w12 | draft 95.3% | cAirMotion::resolve (same name, 0x139C88) |
| 0018F8A8 | 3512 | replay/replay | `restoreObject__7cReplayP14cBxReplayFramei` | w05 | branch w05-restoreobject 31c3df9c, waits for w02 and w08 | - |
| 00111820 | 3376 | ai/ai | `func_00111820__3cAIi` | w12 | 99.4%, branch w12-ai 9e8c864d | - |
| 00119220 | 2496 | ai/boarder | `func_00119220__8cBoarderfi` | w12, w01 | nothing written, waits for the common base | - |
| 00115100 | 2352 | _Unknown/tu_00115100 | `func_00115100__12cRaceHandlerR3cAI` | w14 | draft 98.8% | maybe cAI::UpdateRankingPlacement, by name only |
| 001356F8 | 1984 | ai/boarderrender | `update__14cBoarderRender` | w14 | draft, "all instructions match" | - |
| 001A6FB8 | 1792 | ui/overlayman | `__11cOverlayMani` | w06 | draft 99.3% | - |
| 00133C20 | 1640 | ai/boarderrender | `func_00133C20__13cAIUnknown3E4` | w14 | draft 96.7% | - |
| 0011CAE8 | 1288 | ai/boarder | `func_0011CAE8__8cBoarderRC8t4VectorT1iff` | w12 | draft, percentage not noted | - |
| 00110BF8 | 816 | ai/ai | `func_00110BF8__3cAI` | w12 | draft, only callee names differ | maybe cAI::InitPlayers, by name only |
| 001331A8 | 536 | ai/boarderrender | `func_001331A8__21cAIUnknown3E0Part8020` | w14 | draft, match per landing-4 | - |

## On a queued branch

I did not look up SSX 3 for these.

| Address | Size | Unit | Function | Branch | State |
|---|---|---|---|---|---|
| 001C7E90 | 3384 | _Unknown/tu_001C7E90 | `func_001C7E90__14cUnknown1C8C38RC6t3vectRC6t4vectT1PC8t4MatrixT4` | w08-render2 | match |
| 0013C5D0 | 2792 | object/scriptnode | `func_0013C5D0` | land/early-1 | match |
| 00248B18 | 1848 | main/loadmodules | `func_00248B18` | worktree-agent-w11 | match |
| 002473D8 | 1672 | main/loadmodules | `func_002473D8` | worktree-agent-w11 | match |
| 0024E3A8 | 1656 | main/loadmodules | `func_0024E3A8` | worktree-agent-w11 | match |
| 001D9F58 | 1648 | render/ps2bezierman | `func_001D9F58` | w08-render2 | match |
| 0013BFD0 | 1536 | object/scriptnode | `func_0013BFD0__11cScriptNode` | land/early-1 | match |
| 00244FC8 | 1488 | main/loadmodules | `func_00244FC8__17cFlakeSpinnerLoadP12tSpinnerSlot` | worktree-agent-w11 | match |
| 0024AA70 | 1464 | main/loadmodules | `func_0024AA70` | worktree-agent-w11 | match |
| 0024FA48 | 1296 | main/loadmodules | `func_0024FA48` | worktree-agent-w11 | match |
| 001D9208 | 1272 | _Unknown/tu_001D8BC8 | `func_001D9208` | w08-render2 | match |
| 00246FE0 | 1016 | main/loadmodules | `func_00246FE0` | worktree-agent-w11 | match |
| 00244B20 | 968 | main/loadmodules | `unknownSlot6__17cFlakeSpinnerLoad` | worktree-agent-w11 | match |
| 00264FD8 | 960 | fe/fe3dscene | `unknownSlot6__5cFE3D` | worktree-agent-w11 | match |
| 00265398 | 960 | fe/fe3dscene | `unknownSlot5__5cFE3D` | worktree-agent-w11 | match |
| 00106668 | 920 | _Unknown/tu_00106668 | `func_00106668__FPvi` | worktree-agent-w01 | match |
| 00243F00 | 912 | main/loadmodules | `unknownSlot2__17cFlakeSpinnerLoad` | worktree-agent-w11 | match |
| 002637A0 | 912 | fe/fe3dscene | `func_00182068__5cFE3D` | worktree-agent-w11 | match |
| 002493E0 | 888 | main/loadmodules | `func_002493E0` | worktree-agent-w11 | match |
| 0024D4D0 | 808 | main/loadmodules | `func_0024D4D0` | worktree-agent-w11 | match |
| 0024C428 | 800 | main/loadmodules | `func_0024C428` | worktree-agent-w11 | match |
| 001DB1E8 | 784 | render/ps2bezierman | `func_001DB1E8__13cPS2BezierMan` | w08-render2 | match |
| 00124DD0 | 696 | _Unknown/tu_00124DD0 | `func_00124DD0` | worktree-agent-w07-range3b | match |
| 002633D0 | 672 | fe/fe3dscene | `_$_5cFE3D` | worktree-agent-w11 | match |
| 002447A8 | 592 | main/loadmodules | `func_002447A8` | worktree-agent-w11 | match |
| 001D9700 | 504 | _Unknown/tu_001D8BC8 | `func_001D9700__12cParticleMani` | w08-render2 | match |
| 001CA3A8 | 496 | render/fogman | `unknownSlot1__13cPS2FogVolumeP14tFogVolumeData` | w08-render2 | match |
| 0013D130 | 456 | object/scriptnode | `func_0013D130` | land/early-1 | match |
| 00249250 | 400 | main/loadmodules | `func_00249250` | worktree-agent-w11 | match |
| 001D8BC8 | 384 | _Unknown/tu_001D8BC8 | `func_001D8BC8__11tNodeEffect` | w08-render2 | match |
| 0024C2D0 | 344 | main/loadmodules | `func_0024C2D0` | worktree-agent-w11 | match |
| 001CE140 | 312 | render/lightman | `func_001CE140__FP10tLightMatsPC8t4VectorT1T1T1T1T1T1` | w08-render2 | match |
| 0024F918 | 304 | main/loadmodules | `func_0024F918` | worktree-agent-w11 | match |
| 00245760 | 216 | main/loadmodules | `func_00245760` | worktree-agent-w11 | match |
| 001CE310 | 208 | render/lightman | `func_001CE310__FP10tLightMatsPC8t4Matrix` | w08-render2 | match |
| 001E3FA8 | 56 | render/ps2graphicsman | `GSInterruptHandler__FiPvT1` | worktree-agent-w07-gfx2 | match |
| 001E4028 | 56 | render/ps2graphicsman | `DMAInterruptHandler__FiPvT1` | worktree-agent-w07-gfx2 | match |
| 0017D1C8 | 8 | bx/bxobjnode | `func_0017D1C8__FP15cControllerNode` | land/early-1 | match |
| 00161B40 | 6168 | main/gamedata | `func_00161B40__15tAIUnknownTable` | worktree-agent-w03 | 98.9% |
| 00263B30 | 5288 | fe/fe3dscene | `Init__5cFE3D` | worktree-agent-w11 | 98.7% |
| 001CD040 | 3128 | render/lightman | `func_001CD040__14cLensFXObjNode` | w08-render2 | 99.4% |
| 001DA5C8 | 2952 | render/ps2bezierman | `func_001DA5C8` | w08-render2 | 99.9% |
| 00246700 | 2072 | main/loadmodules | `func_00246700__12c1PTrackLoad` | worktree-agent-w11 | 97.6% |
| 001CA5A0 | 1928 | render/fogman | `unknownSlot3__13cPS2FogVolume` | w08-render2 | 99.6% |
| 001C9D58 | 1392 | render/fogman | `func_0017DF00__10cFogObjMan` | w08-render2 | 99.2 |
| 002657A8 | 200 | fe/fe3dscene | `func_002657A8__5cFE3D` | worktree-agent-w11 | 96.0% |

## The 440 partials that are not type info

| State | Functions |
|---|---|
| match with 991111b as they are on main (MATCHING.md of tricky-cc991111b 2eb84b64, a build) | 35 |
| match with 991111b by a row or commit on a branch, with the branch's body | 12 |
| match on a queued branch (116: changed body, row and percentage gone; 7: only by the commit message, the row is still there) | 123 |
| open, a branch has another body for it, still partial | 134 |
| open, no branch changes it | 136 |

On main itself only 2 rows name 991111b, so the first line comes from the compiler branch, not from the rows. Rows on some branches lag behind (w05-title, w09h), so a few "open" ones may match already.
"No branch changes it" is not the same as nobody on it: work that is not committed does not show.

### No branch changes them (136), by unit

| Unit | Functions, best % |
|---|---|
| ui/overlayman | `func_001A9BB8__16cBackdropOverlayfi` 100.0, `func_001A88F8__25cPointDistributionOverlay` 99.5, `func_001B0998__19cRaceResultsOverlayP13tResultsRider` 96.9, `func_001A9F80__16cBackdropOverlayiffff` 93.4, `__16cBackdropOverlay` 92.6, `func_001B1278__19cRaceResultsOverlayP13tResultsRideri` 84.9, `func_001B5BF8__16cUnlockedOverlayii` 82.2, `__21cHiScoreRecordOverlayi` 71.8 |
| snd/ps2/snddrv | `SNDPLATFORM_set3dpos__Fi` 99.5, `SNDDRV_initpacketbuffer` 98.3, `SNDDRV_queuetransfer` 87.9, `SNDDRV_transferdone` 82.6, `SNDPLATFORM_memalloc` 69.3, `SNDPLATFORM_outputcaps__Fv` 53.9 |
| ai/ai | `func_001108F0__3cAI` 99.5, `func_00110AB8__3cAI` 95.2, `func_001114D0__3cAI` 87.7, `func_00110FA0__3cAI` 85.2, `func_00111560__3cAI` 69.4 |
| _Unknown/tu_0023B520 | `func_0023C210__13cAsyncBigFilePCciii` 99.9, `func_0023C5C0__14cMemoryBigFileiiPCc` 99.7, `func_0023C398__14cMemoryBigFileii` 99.0, `gIsBoxSphereInt__FRC8t3VectorT0RC8t4VectorfR8t4VectorT4Rf` 93.6, `func_0023BF18__FiPvi` 72.7 |
| fe/fe3dstates_options | `func_00276460__17cFE3DStateOptions` 99.7, `func_002A36E8__17cFE3DStateOptions` 99.0, `func_0029EE30__17cFE3DStateOptions` 96.4, `func_0029F5F0__17cFE3DStateOptions` 94.4, `func_002A7FD8__17cFE3DStateOptions` 92.1 |
| fe/fe3dstate | `func_00274000__10cFE3DStateP11cFE3DWidget` 99.7, `func_002720F8__10cFE3DStateiii` 96.3, `func_002719C0__10cFE3DStateiP11cFE3DWidget` 93.5, `func_00274DF0__10cFE3DStateP10cFE3DState` 71.3 |
| fe/fe3dstatemcoverlay | `func_00292E70__17cFEStateMCOverlay` 95.7, `callbackReadUpdate__17cFEStateMCOverlayi` 95.2, `callbackReadEnd__17cFEStateMCOverlay` 94.4, `func_001D3AD0__17cFEStateMCOverlay` 89.5 |
| _Unknown/tu_00157DA0 | `func_00158030__10tAnimTrackPCUcf` 99.1, `func_00157ED8__10tAnimTrackf` 98.4, `func_00159738__16cAIUnknown3211A8ii` 88.8 |
| main/gamedata | `func_00164968__15tAIUnknownTableiPCc` 92.9, `func_00164258__18tAIUnknownSlotInfoi` 82.5, `func_001640A8__Fi` 58.5 |
| main/loadscreens | `func_001842A8__12cStartScreeni` 97.1, `func_00183C20__12cStartScreenii` 96.3, `func_00184318__Fv` 84.4 |
| render/bxps2tex | `func_001C1F50__10cPS2TexManiiii` 99.8, `func_001C4468__16cPS2DrawStateMani` 97.3, `func_001C5368__16cPS2DrawStateManP14tDrawStateNodeiiRPUl` 96.6 |
| _Unknown/tu_002307F0 | `func_00233BA0__8cBXAudioP8cBoarderii` 96.3, `func_002337C8__8cBXAudioP8cBoarder` 82.5, `func_00233CB8__FP8cBXAudioP8cBoarder` 80.1 |
| fe/fe3dstates_character | `func_0027E918__22cFE3DStateRiderProfile` 98.8, `func_00274DF0__22cFE3DStateRiderProfileP10cFE3DState` 97.4, `func_002764A0__25cFE3DStateCharacterAccept` 88.1 |
| _Unknown/tu_002BECA0 | `PATH_destroy__Fi` 97.2, `PATH_event__Fisi` 97.2, `PATH_addmapfile__FPc` 92.8 |
| mem/memclass | `func_002CD620` 97.2, `func_002CD6B0` 97.1, `MEM_totalunused` 95.5 |
| snd/cmn/spktplay | `SNDPKTPLAYI_get__FiiPiT2` 99.3, `SNDPKTPLAY_start` 98.6, `SNDPKTPLAY_submit` 78.4 |
| ai/boarder | `func_0011D4E8__8cBoarder` 97.2, `func_00122C38__FPvPC16tAIUnknownMotionP16tAIUnknownMotion` 60.4 |
| _Unknown/tu_00138210 | `func_001383B0__9cComputer` 96.3, `func_00122E20__9cComputer` 92.7 |
| ui/mockupeditor | `func_001D47F0__14cUnknown1D42F0` 98.1, `func_001D4DE8__14cUnknown1D42F0i` 97.1 |
| render/ps2graphicsman | `Update__12cPS2GridMeshP8t3VectorT1P8t2Vector` 99.9, `Update__12cPS2GridMeshP8t3VectorT1` 99.9 |
| _Unknown/tu_001F8C98 | `func_001F9F38__14cUnknown1F8C98` 98.2, `func_001F9D28__FPv` 97.5 |
| _Unknown/tu_001FF6F0 | `Update__12cVideoStream` 94.8, `AllocStreamShape__12cVideoStreamiii` 93.1 |
| _Unknown/tu_00203E98 | `func_002042E8__14cAIUnknown4838Pv` 97.5, `func_00204B80__FP14tUnknown204638f` 95.6 |
| main/loadmodules | `func_0024BBD0__9c2PFELoad` 99.5, `func_0024F520__17cRiderRankingLoad` 85.5 |
| fe/fe3dstates_title | `func_00274DF0__18cFE3DStateUserNameP10cFE3DState` 92.5, `func_002759A0__18cFE3DStateVenueSelP11cFE3DWidget` 88.5 |
| _Unknown/tu_002B51D8 | `func_002B5958__10cFE3DWList` 99.9, `unknownSlot44__10cFE3DWList` 99.5 |
| _Unknown/tu_002B9FD8 | `_$_15cPS2VideoPlayer` 95.5, `func_002BA290__15cPS2VideoPlayerP5tMpegPUc` 85.1 |
| lib/spch/spchpick | `iSPCH_SentenceMakeChoice` 84.4, `func_002BCF90` 68.3 |
| realcore/file/cmn/loadpack | `FILE_loadpackz` 96.2, `FILE_loadpackatz` 94.9 |
| snd/cmn/sst | `SNDSTRMI_create` 83.4, `SNDSTRMI_isheld` 81.3 |
| snd/ps2/dtsencoder | `DTSENC_transform7` 94.4, `DTSENC_init` 90.8 |
| ai/boarderrender | `func_00136C48__14cBoarderRenderP20tBoarderRenderMatrix` 88.9 |
| object/scriptnode | `func_0013BE78__11cScriptNode` 99.3 |
| object/railmannode | `func_00145E08__13cCrowdBoxNode` 97.3 |
| main/lessonman | `func_0014BD98__10cLessonMan` 95.3 |
| _Unknown/tu_00154688 | `func_001546C8__FP6cInputPcPC10tTrickKeys` 91.6 |
| _Unknown/tu_0015F060 | `func_0015F060__14cAIUnknown46C0P16cBoarderSequenceP17tSkelSequenceListiii` 97.2 |
| _Unknown/tu_00175450 | `func_00176F38__9cBxCamera` 87.2 |
| camera/camcontrol | `func_001783E8__Fv` 92.3 |
| _Unknown/tu_0017AD10 | `PadReadImpl__10cPS2DevicePv` 93.7 |
| bx/appman | `RunModule__7cAppMan` 26.4 |
| util/courseresolve | `func_00185C28__21cCourseResolveUnknownPCc` 90.9 |
| util/menu | `preRender__14cColorMenuItem` 99.8 |
| object/keyframeanim | `update__10cAnimFramef` 92.2 |
| sound/bxaudio | `func_0021AE90__FP15tAudioUnknown50P8cBoarderPiT2` 99.3 |
| sound/midisys | `MIDI_Open__8cMidiSysiPc` 83.7 |
| _Unknown/tu_002400F8 | `func_00240C78__Fiiii` 99.1 |
| util/huffread | `HUFF_decompress__FPUcT0` 98.6 |
| _Unknown/tu_0025EDF0 | `func_00260060__FP16cAIUnknownRefManPv` 56.3 |
| fe/fe3dmenu | `unknownSlot36__9cFE3DMenuP8t3VectorT1` 99.6 |
| ui/uidef | `func_002ACA88__10cFE3DThingRC8t3Vector` 98.5 |
| _Unknown/tu_002AD250 | `unknownSlot36__11cFE3DWidgetP8t3VectorT1` 86.5 |
| fe/fe3dwidgets | `unknownSlot36__11cFE3DWEntryP8t3VectorT1` 98.9 |
| _Unknown/tu_002B71D0 | `CDeci2CopyDataDriver__DeciHandler` 90.3 |
| _Unknown/tu_002B7F58 | `func_002B99F8__7CStringR7CStringb` 89.2 |
| lib/spch/spchbank | `iSPCHBank_GetSampleTimeInQueue` 93.3 |
| lib/spch/spchevnt | `iSPCH_FindEventSlot` 92.9 |
| _Unknown/tu_002C3730 | `HUFF_decompress__FPCvPvi` 96.4 |
| realcore/std/cmn/ustrspf | `output_number__FPPUsdiiiiPCUs` 97.7 |
| realcore/std/cmn/locale | `func_002C5160__FP17cUnknownTextTablei` 96.1 |
| realcore/file/ps2/cdvd | `CDVD_readstep` 97.5 |
| realcore/file/ps2/filesys | `FILESYS_delbig` 99.9 |
| realcore/file/cmn/locatbig | `BIG_locateentryz` 91.4 |
| realcore/system/ps2/threads | `THREAD_createparam` 99.5 |
| realcore/system/ps2/inittmr | `REAL__inittimer` 96.0 |
| snd/cmn/seffect | `SNDI_fxrestore` 96.8 |
| snd/cmn/stagpat | `SNDBANKI_playpatch__FPvP11TAGGEDPATCHiiP11SNDPLAYOPTS` 98.7 |
| _Unknown/tu_002D65F0 | `func_002D6618` 80.9 |
| snd/cmn/srender | `SNDI_validrendermode__FPiP15SNDIPATCHHEADER` 97.2 |
| _Unknown/tu_002E00E0 | `func_002E0C90` 92.3 |
| snd/mix/smixptch | `MIX_setpitch` 92.3 |
| _Unknown/tu_002E1D80 | `func_002E1FF0` 99.3 |
| _Unknown/tu_002E4510 | `func_002E45A0` 84.8 |
