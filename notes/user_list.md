# What is left for you to decide, and what is good to know

As of 2026-12-25, branch land/batch54 (1811c471). All partials do the same as the original; the questions below are about how the
code may be written, not about whether the game works. "Tried" means compiled on a copy today and compared; "notes" means taken
from the workers' notes and not repeated. Trials ran one commit earlier (6df5b838); none of the places below changed since.

## A. For you to decide

**1. May five sound encoder functions get their padding?** (`snd/ps2/dtsencoder`: DTSENC_window4, DTSENC_window8,
DTSENC_transform2, DTSENC_bandpeaks, DTSENC_quantize10bit)
Every instruction is already the same. The original only has two or three empty filler instructions behind each, because EA wrote
them in assembly. We would need one assembler line for the alignment, which the rules don't allow now.
*Recommendation: yes, for these five only.* Gains 5 matches (notes; the line itself was not tried today).

**2. May a variable be marked "can change at any moment" (`volatile`) when only the match speaks for it?**
Normally we ask for proof that two threads use it. Two parts, one answer:
- Already in the code without that proof: five variables of the sound streams in `include/snd_internal.h` (firstpacket, lastpacket,
  totalchunks, maxrequests, numrequests). Without the mark SNDSTRMI_queue stops matching; without it on numrequests, six more
  functions change too (tried).
- Left out so far for the same reason; each matches with it (tried): SNDDRV_queuetransfer (SSX 3 has the mark on this variable),
  CDeci2CopyDataDriver__DeciHandler (its five neighbours have it), SNDSYSI_timerservice (two variables).

*Recommendation: yes to both, with a comment at each.* Gains 3 matches. With a no, the first five would have to go too.

**3. May the venue list's loop walk through its texts with a pointer?** (`ui/overlayman`, cSelectNextVenueOverlay::onShow)
`LineTexts[i] = *text++;` instead of `LineTexts[i] = texts[i];`. The original steps through the texts the same way.
*Recommendation: yes*, people write loops like that. Gains 1 match (tried).

**4. May the rider's board code get a test that is always true?** (`ai/boarderground`, cBoarder::poseBoard)
`float align = 1.0f; if (align > 0.0f && ...)`. For it: SSX 3 has such a test with a real value at the same place, and the original
loads the 1 and the 0 there. Against it: the name and the value are ours.
*Recommendation: yes, with a comment that says so.* It is the weakest yes here. Gains 1 match (tried).

**5. May three particle drawing functions read their count once for nothing?** (`ai/boarderrender`: render of cSnowPuffs,
cPowderPuffs and cBoardEmitters)
`int i = NumPuffs;`, and the loop then starts `i` at 0 again. All three match with it (tried).
*Recommendation: no.* Your rule against values that nobody reads covers it. It would gain 3 matches.

**6. Do these five stay out as well?** Each matches with a form that only helps the compiler:
- cAnimBankMan::loadBank (`ai/boardersequence`): a helper that spells out "if not there, return no, else return yes" (tried)
- cBXAudio::InGameLoad (`sound/bxaudio`): a second name for a list (tried)
- cSnowStrips::shapeFan (`ai/boarderrender`): one sum spread over several lines (tried)
- SFILTER_rsflinear (`snd/mix/sfrsf`): a value gets a name, but is then read again anyway (tried)
- SNDI_validrendermode (`snd/cmn/srender`): sets a 0 that is already there (notes; my quick rebuild of that form did not match)

*Recommendation: they stay out.*

**7. May these six stay in, although the rule against second names and constants in a variable speaks against them?**
Each matches now and stops matching when written plainly (all tried):
- `cBoarderAnim* animation = &RiderAnim;`: cBoarder::initAnimation (`ai/boarder`), cAirMotion::playLandAnim (`ai/motion/airmotion`),
  cSpinControl::playOutOfSpinAnim (`ai/control/spincontrol`), cChangeFakieControl::gainFocus (`ai/control/cruisecontrol`)
- `cGameData& data = gGameData;`: cFinishLineControl::update (`ai/control/finishlinecontrol`), used once
- `float roll = 0.0f; // always 0`: cSplinePathNode::updatePose (`object/splinepathnode`)

*Recommendation: keep.* They read normally; taking them out costs 6 matches.

**8. May the small helpers that are used only once stay?** They have true names, and each is marked as named by us, but they exist
because the function doesn't match without them. List in part B.
*Recommendation: keep.* Folding them back costs more than 20 matches and makes nothing easier to read.

**9. Does `floatToInt` stay?** (`src/math/eamath.h`) You allowed it "for now", to be looked at again at the end. It turns a number
with decimals into a whole one, in the exact way the original does; about 110 calls.
*Recommendation: keep.* We found no plain form that gives it (notes).

**10. Do the six path editor files keep their numbers?** (`path/patheditor1` to `6`) They contain almost nothing. Two sets of real
names fit about equally well, and no single file is proved.
*Recommendation: keep the numbers.*

**11. Do we make three more files that have no code of their own?** The original has traces of three files that only include others
(0x3A5D60, 0x3A5E38, 0x3A6498); today their bytes stay as plain data. `camera/camempty1` is such a file already.
*Recommendation: no.* We know no names, and nothing is missing without them.

## B. Only for information

### What you allowed
- Nine functions with otherwise banned forms. A result nobody reads: loadCameraFiles, cVideoStream::Update, PATHI_calcwaitbeat,
  BuildPacket. An empty loop: MEM_totalunused, MEM_largestunused, MEMCLASS_largestunused. A pointer set before a loop: cBxCamera::stopScene,
  cBoarder::putAtPath.
- cHUDOverlay::updateOverlay; and, because the evidence held, getSharedShot and setupFreerideResults.
- The empty helper for switched-off debug texts, `markLoadStep` (about 40 places).
- `= 0` at a declaration. Four functions came in with it: createStartScreen (`main/loadscreens`), createNextState of the "accept
  rider" screen (`fe/fe3dstates_character`) and two air turn functions (`ai/boarderanim`).
- `floatToInt` (question 9).

### Near the line, but kept (question 8)
| Function and file | What it is | Without it |
|---|---|---|
| SayFrontEndLine (`sound/fespeech`); SayUberStart, SayRankingChange, SayPunch (`sound/ssxSpeech`) | four one-line helpers that only pass a call on, one use each | no match (tried) |
| cBoarderModel::setupParts (`animation/boardermodel`) | setPartId, setTargets, setJoints, setPose, one use each | no match, each (tried) |
| cBdrLoad::buildBoarder (`animation/bdrload`) | setShadowModel, one use | no match (tried) |
| cBoarderAnim::setupAnimation (`ai/boarderanim`) | getNumSkeletons, one use | no match (tried) |
| cAppMan::RunModule (`bx/appman`) | runOneModule, one use; SSX 3 has it as a function too | no match (tried) |
| cApplication::Init (`main/application`) | `gPatchTessellator.open()`, one use | no match (tried) |
| cBxCamera::update (`camera/bxcamera`) | hasFinished, isReplayRunning, one use each | no match, each (tried) |
| cStartScreen::getText (`main/loadscreens`) | skipQuote, one use | no match (tried) |
| loadCourseScripts (`world/coursedata`) | getSphereTreeList and getPolyModelList, two uses each; one step forward written as two | no match, each (tried) |
| predictFlight (`ai/boarderground`) | getFlightChange, four uses, with helpers for gravity and drag | 57.8% (notes) |
| cBoarder::resetToPath (`ai/boarder`) | looks up the same rider twice | no match (tried) |
| coolRoster, coolRosterFirstRace (`ai/aggressionmanager`) | use `getRider()`, while others read the value directly | no match (tried) |
| cFE3D::Init (`fe/fe3dscene`) | uses `getFE3D()` twice, while others read the value directly | no match (tried) |
| SetViewportOrthographic (`render/ps2graphicsman`) | ZBufferRange is asked twice (three uses in all) | no match (tried) |
| SetNewTextureData (`render/ps2graphicsman`) | asks twice whether there is a palette | no match (tried) |
| SNDDRV_initpacketbuffer, SNDDRV_resetfx (`snd/ps2/snddrv`) | packetalloc, four uses; two ignore what it returns | no match (tried) |
| cFE3DStateDVDContent::createJukebox (`fe/fe3dstates_title`) | the spacing has a name of its own | no match (tried) |
| cHiScoreRecordOverlay's constructor (`ui/overlayman`) | a list that only gives its length; the original fills it too | no match (tried) |
| cSaveOverlay::drawSaveScreen (`ui/overlayman`) | step, x and y are used again for other things | 96.8 to 99.6% (notes) |
| iSPCH_PickPhraseSample (`lib/spch/spchpick`) | one variable is first a position, then what is found there | no match (tried); 99.3% (notes) |
| DTSENC_init (`snd/ps2/dtsencoder`) | tDtsHistory, a struct with a single number; only the compiler speaks for it | no match (notes) |

Not measured: `tLightMats::getMatrices()` (6 uses), `cTextBlock::getLineHeight()` (1 use) and `vu0CalcSortZ` (2 uses; it doesn't tell
the compiler that it also reads the matrix, which is harmless as long as nobody writes the matrix just before).

### Small clean-ups that need no decision (for a worker)
- `bx/math3d`: the same three assembler lines stand in fSinCos, fSin and fCos. One shared helper still matches (tried).
- cBoarder::checkLanding (`ai/boarderground`): the second name `sequences` isn't needed; it matches without (tried).
- `floatBits` is written twice (`render/ps2graphicsman` and `render/fogman`). Sharing it was not tried.

### File borders
85 rows of file borders and joins are done. Most have two independent signs. The weaker ones:
- Known only from SSX 3's file layout: snd/cmn/smemlmt and smemlargest; sstqreqi and sstcrtap; snd/mix/smixfilt and sfilter. The border
  between smixer and smixfx also leans on SSX 3 and the PSP build.
- Start not proved: sound/fespeech (0x2307F0); libgcc's frame.
- Undecidable from the disc, kept apart: ai/trickdefs and trickinfo; animation/mdfmembank and boardermodel; camera/camstub and
  camempty1; input/input and the file before it; render/fontload and render/font; ai/motion/motionempty and staticmotion;
  fe/flagindex (one function, its own file or the start of fe/fe3dstate).
- No owner known: the camera shake table (0x337798) and three small data blocks of EA's library (0x3BB978, 0x3BBA50, 0x3BBA6C).

125 of 368 file names are ours (marked "descriptive"), 243 are real, none is a placeholder.

### The 102 functions that don't fully match
| How many | Why |
|---|---|
| 50 | The code does the same, but the compiler picks other registers, places on the stack or order. No readable form found. |
| 20 | The original leaves a loop or a block with a jump (`goto`), which stays banned. A few don't fully match even with it. |
| 14 | Asked before, they stay out: showMessage, placeSun, receivePacket, SayLessonLine, SayTrick, setupTexts (2), onGainFocus of the user name screen, sendPacket, createMemoryCardPage, unpackMipmaps, renderFront of the race results; also setFreerideStats and setupShowoffResults, which you allowed only with enough evidence, and there wasn't enough. |
| 13 | They match with a form we didn't allow: questions 2 to 6. |
| 5 | Only the padding: question 1. |

The grouping is mine, made from each function's note. If you follow the recommendations, 10 of the 102 become matches.

### The 12 files whose C++ isn't in the built game yet
Their functions count as usual, but the game is still built from the original's bytes for these files. The reasons are from the
notes and were not tested again today.
- 11 files: the original has 16 empty bytes among its texts that our compiler never puts there, and we didn't find out where they come
  from: main/application, main/game, main/lessonman, replay/replay, object/scriptnode, sound/bxaudio, sound/icepick/icepick_init,
  ui/hudoverlay, ui/overlayman, ui/mockupeditor, ui/replayoverlay.
- render/ps2graphicsman: some small functions stand at another place in the original.

### Mistakes of the original game
25 are collected, all read from the code, none tried in the running game. We keep them. The five most interesting:
1. **Speed units:** while you move through the options, km/h shows mph and the other way round. Leaving the page sets it right.
2. **Third player's name:** resetting the trick books does 13 riders, but there are 12. The 13th damages the third player's name.
3. **Replay highlights:** there is room for 40, but only 10 get used. With more than 10 for all players together, the game would write
   to an invalid place.
4. **Films without sound** never end by themselves: they stay on the last picture until a button skips them.
5. **Glowing hands:** after a trick boost the hands should glow and light up the rider, but the speed of the glow is 0, so it never shows.
