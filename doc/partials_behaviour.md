# Do the partials do the same as retail?

A partial is a function whose code isn't equal to retail's yet. This list says for each one whether what our version does is equal
all the same. The PC port runs these versions. State: ea9e3e12, 102 partials; the code of none of them has changed since 99fffdc9 but
for the offsets of a few texts.

- **same**: only registers, the order of independent instructions, stack slots, the form of branches or alignment differ. Every load,
  store, call, constant and condition has its counterpart, or a remark says why the extra one has no effect.
- **different**: something is missing, extra, or has another value, order, sign, width or condition.
- **not sure**: neither could be shown.

Result: 102 same, 0 different, 0 not sure.

## How it was checked

`tools/partials_check.py` runs retail's code and ours side by side with symbols in place of values and compares conditions, calls with
their arguments, loads, stores (address, width, value, and their order where two could touch the same place), constants, jump tables
and results. Its docstring says what it takes for granted; what one function needed of that is in the remarks. It clears
72 of the 102. The other 30 were read side by side by hand; their remark gives the place that stopped the script (retail's
address / offset in our function) and why it doesn't matter. "Left-over register" is an argument register that the called function
doesn't take and that holds something else from earlier code.

Two things show that "same" from the script can be relied on:
- `tools/partials_check.py --selftest` puts one wrong instruction (offset, width, sign, constant, condition, operator,
  a store left out) into matching functions. Of 2,702 in two runs
  (`--selftest` and `--selftest=7`, 476 functions) 40 weren't noticed. All 40 were read: none changes what the function does
  (an argument that the called function never reads, a loop without a body, code that can't be reached, a bit that is cleared anyway).
- Ten functions that it clears were read by hand as well ("script, by hand"; the tenth, getSharedShot, matches by now), most of them
  with a low percentage. It was right each time.

What this doesn't say: that a function behaves on the PC as on the PS2. Alignment, pointer size and float rounding are the port's
matter, and names, types and member names aren't checked. When a partial or a type it uses changes, run the script again:
`./configure.py -c --objects && ninja && python3 tools/partials_check.py <unit> <symbol>`. Take the row out when the function matches.

After a merge, `tools/partials_check.py --list` compares all of them with this list and prints only what changed. `READ` is a place, or
a kind of difference at a place, that hasn't been read; when it has been, and the remark is right, `--list=write` takes the new
places and percentages over.

## The functions

| Unit | Function | Retail | Match | Result | Checked | Remark |
|---|---|---|---|---|---|---|
| ai/aistate | `UpdateRankingPlacement__12cRaceHandlerR3cAI` | 0x00115100 | 99.52% | same | script |  |
| ai/boarderground | `func_0012AE18__8cBoarderf` | 0x0012AE18 | 97.20% | same | script |  |
| ai/boarderrender | `shapeFan__21cAIUnknown3E0PartA320R16tBoardSprayStripfRC8t4VectorT3T3T3fff` | 0x0012C4D0 | 97.86% | same | by hand | 0x0012C754 / +284: a multiplication and a subtraction stand before a call instead of after it, their result in the same kept register; same operations on the same values |
| ai/boarderrender | `addParticle__21cAIUnknown3E0Part99B0RC20tBoarderRenderVectorRC8t4VectorT2T2f` | 0x0012E330 | 97.72% | same | script |  |
| ai/boarderrender | `render__18cAIUnknown3E0Part0` | 0x0012F178 | 99.28% | same | script |  |
| ai/boarderrender | `render__21cAIUnknown3E0PartB600` | 0x0012FB40 | 99.89% | same | script |  |
| ai/boarderrender | `update__21cAIUnknown3E0Part4B60P8cBoarder` | 0x001311B0 | 99.97% | same | script |  |
| ai/boarderrender | `render__21cAIUnknown3E0Part4B60` | 0x00132308 | 99.80% | same | script |  |
| object/railmannode | `render__13cMeshAnimNode` | 0x00147518 | 99.74% | same | by hand | 0x001477D4 / +2BC: which of two frame addresses stays in a register and which goes to the stack is swapped, also where they are read again; left-over registers at a virtual call (0x00147738 / +220) |
| main/lessonman | `drawTrickMenu__FP10cLessonManP14cScreenOverlay` | 0x0014C2D0 | 99.94% | same | script | locals at other places in the frame (0x284 in ours is 0x290, 0x28C in ours is 0x284 in retail) |
| object/rollermodifier | `stepMotion__10cRigidBodyfRC8t4VectorT2` | 0x00153C50 | 99.34% | same | script |  |
| ai/boardersequence | `getSegmentValue__10tAnimTrackPCUcf` | 0x00158030 | 99.10% | same | script | stack frame 0x70, ours 0x60 |
| ai/boardersequence | `loadBank__12cAnimBankManii` | 0x00159738 | 88.76% | same | script |  |
| camera/bxcamera | `startScene__9cBxCameraP15tCamDirectorCue` | 0x00176850 | 79.68% | same | by hand | 0x00176A9C / +240: our list of the free riders is filled and read with an index and a byte offset instead of two pointers (same entries, same order); 0x00176978 / +12C, 0x00176B20 / +2E4: the cue is loaded again only after calls, retail loads it every time round; jump table compared case by case |
| main/game | `restartRace__FP5cGame` | 0x00180B58 | 97.93% | same | script |  |
| main/game | `updateGame__5cGame` | 0x00181638 | 98.92% | same | script |  |
| main/loadscreens | `drawButtons__12cStartScreenii` | 0x00183C20 | 96.34% | same | script |  |
| replay/replay | `__7cReplayiii` | 0x0018E850 | 97.06% | same | script |  |
| ui/hudoverlay | `drawPictures__11cHUDOverlayiffff` | 0x001A2C40 | 99.45% | same | by hand | 0x001A2EC0 / +280: a local is set to -1 before a call instead of after it, and its address isn't given to the call; 0x001A2F50 / +318: the loop over the number scales reads the same members through another pointer; left-over registers at virtual calls (the first in the script's list is 0x001A3D84 / +114C, which takes `this`, two integers and a float) |
| ui/overlayman | `renderFront__15cResultsOverlay` | 0x001AB1A0 | 97.22% | same | by hand | 0x001AB828 / +68C: left-over registers at three calls of textShadowed, which takes further arguments as printf does, and there are none; retail loads a local once more without using it |
| ui/overlayman | `setupCircuitRaceResults__19cRaceResultsOverlay` | 0x001AF950 | 95.45% | same | by hand | 0x001AFDA8 / +444: LOCALE_getstr is called on two paths in retail and once behind them in ours, with the same text id on each path; a counter is raised before a call instead of in its delay slot |
| ui/overlayman | `setupShowoffResults__19cRaceResultsOverlay` | 0x001B0BB8 | 96.04% | same | script | the overlay's members, what they point to and the globals are taken for different places |
| ui/overlayman | `setFreerideStats__19cRaceResultsOverlayP13tResultsRideri` | 0x001B1278 | 84.94% | same | by hand | 0x001B1354 / +D0: the column numbers are put into their locals in another order; each call gets the same number |
| ui/overlayman | `renderFront__19cRaceResultsOverlay` | 0x001B2428 | 99.39% | same | script |  |
| ui/overlayman | `onShow__16cUnlockedOverlayi` | 0x001B5EF8 | 99.40% | same | by hand | 0x001B61C8 / +2D0: left-over registers at addUnlockLine, which passes them on as printf does, for texts without arguments; else only registers |
| ui/overlayman | `showNextRecord__21cHiScoreRecordOverlay` | 0x001B81B8 | 96.50% | same | script |  |
| ui/overlayman | `drawQuestion__12cSaveOverlayPCUsT1T1i` | 0x001B9530 | 98.89% | same | script |  |
| ui/overlayman | `onShow__23cSelectNextVenueOverlayi` | 0x001BB678 | 91.43% | same | by hand | 0x001BB94C / +2D0: the loop that sets the name pointers has an index instead of two pointers and a counter; same entries, same values |
| render/bxps2tex | `SelectDrawState__16cPS2DrawStateMani` | 0x001C4468 | 97.29% | same | script | the object's members and the state's entry in the list are taken for different places |
| render/bxps2tex | `WriteVu1ProgramSetup__16cPS2DrawStateManiiiRPUl` | 0x001C5C88 | 93.07% | same | by hand | 0x001C5FAC / +324 and three like it: left-over registers at a virtual call that only takes `this`; the packet has the same words at the same offsets, the packet pointer is moved on before the last words instead of after them |
| object/lensfx | `placeSun__14cLensFXObjNode` | 0x001CD040 | 99.78% | same | by hand | 0x001CD90C / +8CC: retail has an unused local of 64 bytes; all 133 stack offsets compared, each differs by exactly 64 |
| render/ps2graphicsman | `DrawCharShadowModel__15cPS2GraphicsManiiPC13cBoarderModelRC5tARGB` | 0x001DFF88 | 96.93% | same | by hand | 0x001E0170 / +1DC: retail writes the local at 0x108 twice, before the loops over the bones and after them, and nothing reads the first value; for this store the script takes the loops' ends (0x001E010C / +17C, 0x001E0134 / +1A0) for two different loads, both read the same number of bones at the same point; left-over registers at 0x001E0214 / +27C |
| render/ps2graphicsman | `FlipDisplayBuffers__15cPS2GraphicsManbb` | 0x001E4288 | 90.03% | same | script | the object's members and the drawing environments in .bss are taken for different places; stack frame 0x130, ours 0x120 |
| visualfx/ps2lensfx | `drawHalo__17cPS2LensFXObjNodeP9tLensHalo` | 0x001EAB90 | 48.38% | same | script | the packet, the halo's data and the object's own members are taken for different places; stack frame 0xE0, ours 0xF0 |
| visualfx/ps2lensfx | `drawSun__17cPS2LensFXObjNodeP8tLensSun` | 0x001EB0A8 | 77.58% | same | script | the packet, the sun's data and the object's own members are taken for different places |
| ui/replayoverlay | `updateQuitMessage__14cReplayOverlay` | 0x001F00C8 | 89.07% | same | by hand | 0x001F014C / +80: the search over the pads ends with a test of the index in ours, retail leaves directly; ours loads the number of pads once more, nothing changes it |
| render/pictureman | `finishPictureLoad__FPv` | 0x001F9D28 | 97.47% | same | script |  |
| animation/boardermodel | `loadTextures__16cBoarderTexturesPv` | 0x002042E8 | 97.60% | same | script |  |
| animation/boardermodel | `func_00204638__FP7tDmaTagf` | 0x00204638 | 90.34% | same | script, by hand |  |
| sound/bxaudio | `InGameLoad__8cBXAudio` | 0x00211098 | 98.70% | same | script |  |
| sound/ssxSpeech | `SayLessonLine__8cBXAudioi` | 0x00231398 | 92.60% | same | by hand | 0x00231494 / +E8: a local is set to 1 after GetSpeechLanguageMask instead of before it; the call doesn't get its address |
| sound/ssxSpeech | `SayNextRace__8cBXAudio` | 0x00231FF8 | 97.25% | same | by hand | 0x00232174 / +17C: the member's offset 0x24 is added to the pointer before the loop instead of at the load; same address |
| sound/ssxSpeech | `SayTrick__8cBXAudioP8cBoarderPC13tTrickNameDefi` | 0x00232498 | 98.51% | same | by hand | 0x00232540 / +CC: 1 or 2 is chosen with movn instead of a branch, from the same test (points below 4000); two constants are kept in registers whose old values aren't used any more |
| bx/asyncbigfile | `requestFile__13cAsyncBigFilePCciii` | 0x0023C210 | 99.86% | same | script |  |
| util/bxmemcard | `shiftJISToAscii__Fi` | 0x0023D868 | 88.00% | same | by hand | 0x0023D88C / +24, 0x0023D8A4 / +3C: retail shifts the character right by 8 without its sign, ours with it; both keep only the low byte of the result |
| util/huffread | `HUFF_decompress__FPUcT0` | 0x00240EF8 | 98.60% | same | script, by hand | the output and the tables on the stack are taken for different places; also read by hand; locals at other places in the frame (0x4CC in ours is 0x4D4, 0x4D0 in ours is 0x4CC in retail) |
| main/loadmodules | `setupTexts__9c1PFELoad` | 0x0024A188 | 98.93% | same | script |  |
| main/loadmodules | `setupTexts__9c2PFELoad` | 0x0024BBD0 | 99.59% | same | script |  |
| intersect/intersect | `getLightsAt__FP11cCourseDataPC6t4vectP20tBoarderRenderVectorT2T2` | 0x0025A160 | 99.09% | same | by hand | 0x0025A3C8 / +268: stores to different stack slots in another order; a minimum is chosen with movz instead of movn |
| intersect/worldinttypes | `IsPatchInt__19cWorldIntersectTypePC12tPatchRecordP10tAIFwdDiffR8t4VectorT3RfP8tIntHint` | 0x0025C7C8 | 98.81% | same | by hand | 0x0025CFD0 / +804, 0x0025D000 / +834: two addresses in the object are worked out behind the two paths instead of on each; same addresses, same floats compared |
| world/coursedata | `loadCourse__FP11cCourseDatai` | 0x0025EDF0 | 98.34% | same | by hand | 0x0025F3C4 / +5CC: stack slots of the path buffers swapped throughout; the last loop keeps its pointer in another register |
| world/coursedata | `markGroupActive__FP13cCourseRefManPv` | 0x00260060 | 56.26% | same | by hand | 0x002600F4 / +9C: the number of groups is loaded again only after the inner loop, retail loads it every time round; nothing else could change it |
| world/coursedata | `getGroupPatch__FP13cCourseRefManiii` | 0x00260CB8 | 83.06% | same | script, by hand |  |
| fe/fe3dstate | `createFrame__10cFE3DStateiii` | 0x002720F8 | 96.38% | same | script | a float and an integer access are taken not to overlap |
| fe/fe3dstates_character | `onCreateScreen__25cFE3DStateCharacterSelect` | 0x00276E28 | 98.76% | same | by hand | 0x00276FE0 / +1B4, 0x00277DE4 / +FBC: a left-over register at virtual calls |
| fe/fe3dstates_character | `onCreateScreen__21cFE3DStateCustomBoard` | 0x0028C718 | 99.86% | same | script | new widgets and the function's own locals are taken for different places; locals at other places in the frame (0x38 in ours is 0x40, 0x40 in ours is 0x38 in retail) |
| fe/fe3dstatemcoverlay | `showMessage__17cFEStateMCOverlayPCUs` | 0x00292810 | 88.36% | same | script, by hand | stack frame 0x40, ours 0x20 |
| fe/fe3dstates_title | `onCreateScreen__20cFE3DStateDVDContent` | 0x00293E10 | 99.94% | same | script | new widgets and the function's own locals are taken for different places; locals at other places in the frame (0xA0 in ours is 0xB0, 0xA4 in ours is 0xA0 in retail) |
| fe/fe3dstates_title | `onGainFocus__18cFE3DStateUserNameP10cFE3DState` | 0x0029D2D0 | 92.53% | same | script | stack frame 0x80, ours 0x70 |
| fe/fe3dstates_options | `restoreGameSettings__17cFE3DStateOptions` | 0x0029EE30 | 96.39% | same | script |  |
| fe/fe3dstates_options | `showGameOptions__17cFE3DStateOptions` | 0x0029F5F0 | 94.39% | same | script |  |
| fe/fe3dstates_options | `createMemoryCardPage__17cFE3DStateOptions` | 0x002A7FD8 | 92.13% | same | script |  |
| gamesock/deci2copydatacommdriver | `receivePacket__24CDeci2CopydataCommDriverP12tDeci2Packet` | 0x002B7550 | 99.50% | same | script | stack frame 0x4F0, ours 0x10 |
| gamesock/deci2copydatacommdriver | `CDeci2CopyDataDriver__DeciHandler` | 0x002B7590 | 90.41% | same | by hand | 0x002B76F4 / +15C: only $v0 at the end differs, and the function returns nothing |
| gamesock/deci2packetlink | `open__16cDeci2PacketLink` | 0x002B7B78 | 98.46% | same | script |  |
| gamesock/deci2packetlink | `sendPacket__16cDeci2PacketLinkP11tCommPacketPCvi` | 0x002B7C50 | 95.36% | same | script |  |
| gamesock/string_ | `GetLine__7CStringR7CStringb` | 0x002B99F8 | 89.25% | same | script, by hand | stack frame 0x90, ours 0xA0 |
| video/ps2videoplayer | `drawPicture__15cPS2VideoPlayerP5tMpegPUc` | 0x002BA290 | 85.09% | same | script |  |
| lib/spch/spchbank | `iSPCHBank_GetSampleTimeInQueue` | 0x002BB370 | 96.56% | same | script |  |
| lib/spch/spchbank | `SPCH_AddBank` | 0x002BB4F0 | 94.86% | same | script |  |
| lib/spch/spchevnt | `iSPCH_FindEventSlot` | 0x002BB8D8 | 92.93% | same | script |  |
| lib/spch/spchevnt | `iSPCH_AddEvent` | 0x002BBA80 | 94.61% | same | script |  |
| lib/spch/spchevnt | `SPCH_Choose` | 0x002BC5E0 | 99.51% | same | script |  |
| lib/spch/spchpick | `iSPCH_SentenceGetChoices` | 0x002BD078 | 84.57% | same | script |  |
| lib/spch/spchpick | `iSPCH_SentenceMakeChoice` | 0x002BD6A8 | 97.13% | same | script |  |
| lib/spch/spchpick | `iSPCH_ChooseSentence` | 0x002BDE40 | 95.04% | same | by hand | 0x002BDEAC / +6C, 0x002BE084 / +240: the filter word is kept in a register instead of a stack slot, the other slots move by 4; same values; 0x002BE010 / +1D0: the sentence's number is read from the list at the start of the frame, which the store of the filter word (0x160) can't touch |
| lib/path/pathfinder | `PATH_destroy` | 0x002C1A38 | 97.19% | same | script |  |
| shape/cmn/unpackstream | `unpackMipmaps` | 0x002C2088 | 99.30% | same | script | locals at other places in the frame (0x20 in ours is 0x24, 0x24 in ours is 0x20 in retail) |
| realcore/codec/cmn/huffdecode | `HUFF_decompress__FPCvPvi` | 0x002C3730 | 96.44% | same | script |  |
| realcore/std/cmn/ustrspf | `output_number__FPPUsdiiiiPCUs` | 0x002C45E0 | 97.73% | same | script |  |
| realcore/file/ps2/cdvd | `CDVD_readstep` | 0x002C9E20 | 98.01% | same | script |  |
| snd/cmn/sserver | `SNDSYSI_timerservice__Fi` | 0x002D05A0 | 91.26% | same | script |  |
| snd/cmn/smemman | `SNDMEMI_allocz__Fi` | 0x002D0B98 | 89.83% | same | script, by hand |  |
| snd/cmn/sst | `SNDSTRMI_framescallback` | 0x002D1AB8 | 97.83% | same | script |  |
| snd/cmn/sst | `SNDSTRMI_parsedata` | 0x002D1E88 | 89.38% | same | script |  |
| snd/cmn/sst | `SNDSTRMI_isheld` | 0x002D2178 | 81.29% | same | script, by hand |  |
| snd/cmn/sst | `SNDSTRMI_create` | 0x002D24E0 | 83.44% | same | by hand | 0x002D2568 / +74, 0x002D2584 / +98: whether the search found a free entry is decided by comparing the index with the number of entries again; same outcome in both cases |
| snd/cmn/seffect | `SNDI_fxrestore` | 0x002D3548 | 97.02% | same | script |  |
| snd/cmn/stagpat | `SNDBANKI_playpatch__FPvP11TAGGEDPATCHiiP11SNDPLAYOPTS` | 0x002D5E18 | 98.80% | same | by hand | 0x002D5F80 / +164: ours tests the result for a failure once more after the loop; without effect, the number of voices is 0 then |
| snd/ps2/dtsencoder | `DTSENC_window4` | 0x002D95F0 | 96.43% | same | script |  |
| snd/ps2/dtsencoder | `DTSENC_window8` | 0x002D97E0 | 97.62% | same | script |  |
| snd/ps2/dtsencoder | `DTSENC_transform2` | 0x002D9A00 | 91.67% | same | script |  |
| snd/ps2/dtsencoder | `DTSENC_transform7` | 0x002D9E90 | 94.44% | same | script |  |
| snd/ps2/dtsencoder | `DTSENC_bandpeaks` | 0x002DA510 | 95.59% | same | script |  |
| snd/ps2/dtsencoder | `DTSENC_quantize10bit` | 0x002DA694 | 93.55% | same | script |  |
| snd/ps2/snddrv | `SNDPLATFORM_init__Fv` | 0x002DBC10 | 98.31% | same | by hand | 0x002DC1B8 / +5A8: a byte is loaded again instead of kept; nothing writes it in between |
| snd/ps2/snddrv | `SNDDRV_queuetransfer` | 0x002DE108 | 87.86% | same | script, by hand |  |
| snd/ps2/snddrv | `SNDPLATFORM_memalloc` | 0x002DE640 | 69.40% | same | by hand | 0x002DE744 / +F4, 0x002DE83C / +22C: the entry's byte offset is counted along with the index instead of worked out from it; the stores into the new entry stand on two paths in ours; same loads and stores on each path |
| snd/cmn/srender | `SNDI_validrendermode__FPiP15SNDIPATCHHEADER` | 0x002DEF00 | 97.16% | same | by hand | 0x002DEF90 / +90, 0x002DEFD8 / +D8: the branch at +54 is turned round, so that values meet in other registers; same tests and values on each path |
| snd/cmn/spktplay | `SNDPKTPLAY_create` | 0x002DF278 | 68.72% | same | by hand | 0x002DF2F8 / +74, 0x002DF300 / +90: found or not found is decided by comparing the index with the number of players again; same outcome in both cases |
| snd/mix/smixptch | `MIX_setpitch` | 0x002E1078 | 92.50% | same | script, by hand |  |
| snd/mix/sfrsf | `SFILTER_rsflinear` | 0x002E45A0 | 99.73% | same | script |  |

## Where the script stops

Retail's addresses, each with the kinds of difference reported there (`r8?` is an argument register that a call may not read). The remarks
above say why they don't matter. The order here has no meaning: a function isn't changed because the script names another place first.

<!-- written by tools/partials_check.py --list=write -->
- `shapeFan__21cAIUnknown3E0PartA320R16tBoardSprayStripfRC8t4VectorT3T3T3fff`: 0012C5A8 stores before this point differed already; 0012C754 argument f12; 0012C7D4 stores before this point differed already
- `render__13cMeshAnimNode`: 00147738 f12?, f13?; 001477D4 stores differ; 001477FC stores differ; 00147820 argument r11, argument r8
- `startScene__9cBxCameraP15tCamDirectorCue`: 00176978 condition; 00176A9C condition; 00176AF0 condition; 00176B20 condition
- `drawPictures__11cHUDOverlayiffff`: 001A2E30 r5?, r8?; 001A2EC0 r8?, stores differ; 001A2F50 argument f12, argument f13, argument f14, argument r5, stores before this point differed already; 001A37B4 r5?, r8?; 001A3AF0 r8?; 001A3D84 f13?, r8?; 001A3EA0 f14?; 001A4444 r6?, r7?, r8?; 001A4534 r8?; 001A4890 argument r8
- `renderFront__15cResultsOverlay`: 001AB828 argument r6, argument r8; 001AB860 argument r6, argument r8; 001AB890 argument r6, argument r8
- `setupCircuitRaceResults__19cRaceResultsOverlay`: 001AFDA8 argument r4
- `setFreerideStats__19cRaceResultsOverlayP13tResultsRideri`: 001B1354 stores differ; 001B1370 stores differ; 001B1388 stores differ
- `onShow__16cUnlockedOverlayi`: 001B61C8 argument r10, argument r11, argument r8, argument r9
- `onShow__23cSelectNextVenueOverlayi`: 001BB94C condition
- `WriteVu1ProgramSetup__16cPS2DrawStateManiiiRPUl`: 001C5E38 r10?, r5?, r6?, r7?, r8?; 001C5FAC r10?, r5?, r6?, r7?, r8?; 001C6118 r10?, r5?, r6?, r7?, r8?; 001C628C r10?, r5?, r6?, r7?, r8?
- `placeSun__14cLensFXObjNode`: 001CD90C condition
- `DrawCharShadowModel__15cPS2GraphicsManiiPC13cBoarderModelRC5tARGB`: 001E010C condition; 001E0134 condition; 001E0170 r11?, stores differ; 001E0214 r7?
- `updateQuitMessage__14cReplayOverlay`: 001F014C retail has a call 0x001AAC08
- `SayLessonLine__8cBXAudioi`: 00231494 stores differ; 002314A8 stores differ
- `SayNextRace__8cBXAudio`: 00232174 condition
- `SayTrick__8cBXAudioP8cBoarderPC13tTrickNameDefi`: 00232540 retail has a branch on lt
- `getLightsAt__FP11cCourseDataPC6t4vectP20tBoarderRenderVectorT2T2`: 0025A3C8 condition
- `IsPatchInt__19cWorldIntersectTypePC12tPatchRecordP10tAIFwdDiffR8t4VectorT3RfP8tIntHint`: 0025CFD0 condition; 0025D000 condition
- `loadCourse__FP11cCourseDatai`: 0025F3C4 condition
- `markGroupActive__FP13cCourseRefManPv`: 00260084 condition; 002600F4 condition
- `onCreateScreen__25cFE3DStateCharacterSelect`: 00276FE0 r6?; 00277DE4 r6?
- `CDeci2CopyDataDriver__DeciHandler`: 002B76F4 r2 at the end
- `iSPCH_ChooseSentence`: 002BDEAC stores differ; 002BE010 condition; 002BE084 condition; 002BE134 stores before this point differed already
- `SNDSTRMI_create`: 002D2568 condition; 002D2584 retail has a call 0x002FB468
- `SNDBANKI_playpatch__FPvP11TAGGEDPATCHiiP11SNDPLAYOPTS`: 002D5F80 condition
- `SNDPLATFORM_init__Fv`: 002DC1B8 stores differ
- `SNDPLATFORM_memalloc`: 002DE744 stores differ; 002DE83C stores differ
- `SNDI_validrendermode__FPiP15SNDIPATCHHEADER`: 002DEF90 condition; 002DEFB0 condition; 002DEFB8 condition; 002DEFD8 condition
- `SNDPKTPLAY_create`: 002DF2F8 condition; 002DF300 retail has a call 0x002D0938; 002DF314 retail has a call 0x002E52D8
