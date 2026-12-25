# How readable is the game code? (sp3, 2026-12-24, measured on land/batch46 = e687a02f)

EA's game code: src without lib, snd, mem, shape, realcore, gamesock, sce, libc, libgcc. 5,028 functions with a body, 97,500 lines.

## 1. The sample

150 functions, Python `random.seed(20261224)`, `random.sample` over the list in file order. Read as somebody who knows C++ but not
this project. One reader, so the edge cases are a matter of taste.

- **99 of 150 read naturally (66%; with 150 functions that means roughly 58 to 74%).**
- It depends almost wholly on length:

| lines | functions | read naturally |
|---|---|---|
| up to 6 | 54 | 42 (78%) |
| 7 to 15 | 53 | 40 (75%) |
| 16 to 40 | 26 | 15 (58%) |
| over 40 | 17 | 2 (12%) |

So by lines, the thing one sees when opening a file, only 39% (1,164 of 2,952) stand in functions without trouble.

What stopped me in the other 51 (a function can count twice):

| class | functions | example |
|---|---|---|
| U names still missing (UnknownNN, func_) | 23, in 16 the only trouble | cVisualAnger, cBoarder::putAtGate |
| N numbers whose meaning can be known | 20 | gBucketMan.first(0xD), MUSIC_Event(2) |
| R the same block several times | 6 | cPS2GraphicsMan::RenderLineStrip, cSaveOverlay::drawSaving |
| M a comment that explains only the match | 6 | "the function drops to 88.6%" |
| X code like compiler output (order, conditions, loops) | 5 | cScreenOverlay::getPressedRepeat, cRiderMetrix::buildTrickName |
| D comment that says the same twice, or the name again | 3 | getScoreColour, PurgeSpeechIfPlaying |
| C steps through memory by cast or offset | 2 | cPS2GraphicsMan::SetNewTextureData |

By folder (natural / read): ai 8/19, animation 2/3, bx 1/1, camera 4/6, fe 15/20, input 3/3, intersect 3/6, main 12/15, object 10/13,
render 5/9, replay 6/8, sound 18/25, ui 4/12, util 7/7, video 0/2, visualfx 1/1. Too few per folder to compare more than ai and ui.

## 2. Counted over all of it

Script: ~/tw/sp3/.scratch/rd/count.py (list per function: count.tsv). "After" is with the patches of section 3.

| class | places | functions | after |
|---|---|---|---|
| UnknownNN, func_, D_ in a body | 2,726 | 626 (12.5%) | 2,725 |
| bare number compared or as a case | 640 | 215 (4.3%) | 549 |
| bare number in a call that has names for it (blend mode, bucket, layer, music event) | 353 | 202 (4.0%) | 253 |
| array index as a bare number | 2,797 | 455 (9.0%) | 2,234 |
| float with 5 or more decimals | 877 | 196 (3.9%) | 877 |
| (array + i)->, or a cast of an address + offset | 35 | 28 (0.6%) | 35 |
| reinterpret_cast | 921 | 407 (8.1%) | 921 |
| lines in tables written out (8 or more alike in a row) | 5,234 | 95 (1.9%) | 4,913 |
| lines in blocks of 5 or more that stand there 3 times or more | 4,715 | 96 (1.9%) | 4,604 |
| declared, then set in the next line | 9 | 9 | 3 |
| do ... while | 60 | 52 (1.0%) | 52 |
| a = a + b | 36 | 18 (0.4%) | 10 |
| condition or loop 6 levels deep | 177 | 41 (0.8%) | 177 |
| comment on the match (retail, %, compiler, inline) | 207 | 183 (3.6%) | 207 |
| line over 130 | 4 | 4 | 4 |
| comment doubled in front of "Descriptive name" | 10 | 10 | 10 |

How to read it: the script sees patterns, not sense. Most reinterpret_casts, and many floats, are right as they are (reading files,
tuned values). A table with one line for each entry is a table, not trouble. Of the match comments, 53 are the line a partial must have.
At least one class other than floats, casts and indexes: 1,240 functions (25%); the sample says 34%, because a script does not see an odd order or a puzzling name.

**The 10 worst files** (by the counts, corrected by reading)

| file | owner | why |
|---|---|---|
| ai/boarderrender.cpp | w08 | by far the worst: class and member names missing (cAIUnknown3E0Part...), surface and picture numbers |
| ai/control/spincontrol.cpp | p1 | the spin's state is Unknown0C to Unknown5C; unreadable without them |
| ai/player.cpp | n1 | input->Air.UnknownNN, though the actions beside them have EA's names |
| ai/ai.cpp | n1 | rankRiders, cEndRaceHandler |
| fe/fe3dstates_character.cpp | w15 | the same 15 to 25 lines for every line of text on the screen |
| fe/fe3dstates_options.cpp | w15 | the same: one block for each option |
| fe/fe3danim.cpp | w15 | a case for each character; retail has them, so it stays long |
| render/bxps2tex.cpp | p2 | WriteVu1ProgramSetup: packets built by number, 422 lines |
| render/pictureman.cpp, picturecoords.cpp | p2 | tables by number (patch below) |
| main/loadmodules.cpp | n2 | tables and texts by number (patch below for the greater part) |

**The 25 worst functions** (left out: initRelations, initAnimMap, cWorldConf::initConfigs, cRosterFiller, setPowerOfAnim, evReleaseGrab
and FindSwapBank: long, but already one line for each entry or all named)

| | function | owner | trouble |
|---|---|---|---|
| 1 | cPS2DrawStateMan::WriteVu1ProgramSetup, render/bxps2tex | p2 | 422 lines, p[N] 131 times, blocks repeated |
| 2 | cPlayer::getControlCmd, ai/player | n1 | 129 unknown members beside named actions |
| 3 | cAIUnknown3E0Part4B60::update, ai/boarderrender | w08 | 100 unknown members, surfaces 9, 18, 19 |
| 4 | cSpinControl::update, ai/control/spincontrol | p1 | 104 unknown members in 255 lines |
| 5 | cAI::rankRiders, ai/ai | n1 | 9 times the same else-if chain, 6 to 7 levels deep, UnknownNN |
| 6 | cFE3DStateRiderProfile::createBiographyPage, fe/fe3dstates_character | w15 | one block 15 times |
| 7 | cFE3DStateRiderProfile::createBestsPage, same file | w15 | one block 14 times, 521 lines |
| 8 | cPictureMan::setFrontEndPictures, render/pictureman | p2 | table by number (patch: loads folded) |
| 9 | cPictureMan::setOverlayPictures, render/pictureman | p2 | same (patch: names) |
| 10 | cPictureMan::placeOverlayPictures, render/picturecoords | p2 | table by number (patch: names, one short line each) |
| 11 | cPictureMan::placeFrontEndPictures, render/picturecoords | p2 | same (patch: folded, numbers stay) |
| 12 | setSpinnerSlots, main/loadmodules | n2 | 196 lines for 28 pictures (patch: 28 lines) |
| 13 | cWorldTriggerManager::TriggerToPatch, sound/icepick/worldtriggermanager | p1 | 91 cases by number (folded by p1, in land/batch48; 88 triggers without a name) |
| 14 | cBXAudio::SayTrick, sound/ssxSpeech | n2 | 1,074 lines; lines of speech by number (0x8B ...) |
| 15 | cVisualAnger::render, ai/boarderrender | w08 | 70 unknown members |
| 16 | cVisualAnger::update, ai/boarderrender | w08 | 90 unknown members |
| 17 | cPlayerIndicator::update, ai/boarderrender | w08 | 51 unknown members |
| 18 | cSpinControl::gainFocus, ai/control/spincontrol | p1 | 54 unknown members |
| 19 | cFE3DStateOptions::createSoundPage, fe/fe3dstates_options | w15 | one block for each option |
| 20 | cFE3DStateOptions::createGamePage, fe/fe3dstates_options | w15 | same |
| 21 | cReplayControlOverlay::updateOverlay, ui/replayoverlay | w15 | the same three-level test for each direction |
| 22 | cSurfPropCache::init, util/surfprop | p1 | 115 lines of settings, floats that look rounded from other units |
| 23 | cHUDOverlay::drawPictures, ui/hudoverlay | w15 | 553 lines, layers and limits by number |
| 24 | cBXAudio::RiderMusicEvent (and MusicEventCallback), sound/bxaudio | n2 | MUSIC_Event(1 to 6), sections 1 to 3 written out |
| 25 | cBxCamera::updateScript, camera/bxcamera | p2 | director.Data->Cues[index] 20 times, UnknownNN |

## 3. Tried, with the match kept

All on e687a02f, each function by itself, then every touched unit against retail with tools/check_func.py --unit: no function fell.
No full gate: the owners run it when they take the patches. Patches: notes/readability/{n1,n2,p1,p2,sp2,w08,w15}.patch (27 files, 766 lines in,
1,233 out). They touch .cpp files only.

| class | tried | keeps the match | in the patches |
|---|---|---|---|
| numbers with a name that exists: GM_BLEND_, GM_DEPTHTEST_, GM_ALPHATEST_, GM_ALPHASORT_, GM_CLAMP_ | 52 functions | 52 | yes |
| buckets (kBucket_Objects, kBucket_Dead), camera views, PICTURE_ | 7 | 7 | yes |
| colour in four lines -> setColour(a, r, g, b) | 12 | 12 | yes |
| table folded, one line for each entry | 6 | 6 | yes |
| a = a + b -> a += b | 14 | 12 | yes |
| guarded do ... while -> for | 6 | 3 | yes |
| counting do ... while -> for | 8 | 5 | yes (2 of the failures are the script's or the loop's own exit) |
| declared, then set -> in one line | 19 | 8 | yes |
| (array + i)-> to array[i]. | 14 | **0** | no: the odd form is what EA's code compiles to |

Lesson: a number that has a name, a colour and a table fold for free. Loops and declarations are about half. (array + i)-> stays; it
wants one short comment at each place ("array[i] doesn't match"), and has one at only 2 of them. Don't spend more time on that class.

Before and after, one for each frequent class:

Numbers (cReplay::saveDeadBucket)

    for (node = gBucketMan.first(0xD); node; node = gBucketMan.next(node, 0xD)) {
    for (node = gBucketMan.first(kBucket_Dead); node; node = gBucketMan.next(node, kBucket_Dead)) {

Table (setSpinnerSlots, 28 times seven lines)

    screen->Slots[0].Id = textures->TextureIds[0];          SET_SLOT(0, 0, 1.0f, 227.0f, 1.0f, 355.0f, 178.0f, 114.0f);
    screen->Slots[0].X = 1.0f / 512.0f;
    screen->Slots[0].H = 227.0f / 512.0f;  ... four more

Repeated block (cSaveOverlay::drawSaving, four times)

    gShapeRenderer.Colour.A = 1.0f;                          gShapeRenderer.setColour(1.0f, 1.0f, 1.0f, 1.0f);
    gShapeRenderer.Colour.R = 1.0f;  ... two more

Loop like compiler output (cPostAI::update)

    int i = 0;                                               for (int i = 0; i < ...NumberOfRidersAllocated; i++) {
    if (i < ...NumberOfRidersAllocated) {                        ...
        do { ...  i++;                                       }
        } while (i < ...NumberOfRidersAllocated);
    }

Tried and lost: cAI::rankRiders with one conditional expression for each course (79.1%) or a table for each (76.8%);
cAI::isPadInUse as a for loop (98.3%, other forms 69 to 96.5%); cScreenOverlay::getPressed and getPressedRepeat as for loops
(51.6%, 48.4%); cFEStateMCOverlay::clearFileList as a for loop (26.4%).

## 4. What would help most

1. **Names of members in ai/boarderrender, ai/control/spincontrol and ai/player** (w08, p1, n1). In 16 of the 51 the missing name is the
   only trouble, and 7 of the 25 worst functions are that alone.
2. **Numbers that already have a name.** The patches do the graphics calls. Left: 88 sound triggers and the lines of speech (n2),
   MUSIC_Event and the music sections (n2), surfaces 9 to 19 (w08, n1), bucket 4 without a name (p2), the flags of new, which stand there as
   0x40000000, 0x80000000 and 0x10 164 times (n1: names for the bits that include/realmem.h tests).
3. **The repeated blocks of the front end** (w15): createBiographyPage 15, createBestsPage 14, the pages of the options screen. A marked
   local macro is allowed from ten identical repetitions on.
4. **Below ten repetitions** nothing may be folded: rankRiders has 9 blocks, RenderLineStrip 3. Left as they are; a decision for the user if
   they should be shorter.
5. **Comments on the match**: 154 of the 207 are not the line a partial must have. Many could be one short line without the percentage; the
   percentage belongs in doc/problematic_functions.md.

Owners as in bulletin 204; for util, main/lessonman, replay and camera, which it does not name, as before. The patches also apply to c392709e (batch 47).

## 5. Second measurement, ce563e75 (sp3, 25 December)

The first 150 functions (seed 20261224 on e687a02f) found again by mangled name or address, and 150 new ones (seed 20261225 on ce563e75, without the first 150), drawn before any was read. Same question and same trouble classes as in section 1. The workers' own verdicts were not looked at.

| | first 150, at e687a02f | first 150, now | 150 new ones, now |
|---|---|---|---|
| natural | 99 (66%) | 116 (77%) | 119 (79%) |
| lines in natural functions | 1,164 of 2,952 (39%) | 1,467 of 2,891 (51%) | 1,780 of 3,015 (59%) |
| up to 6 lines | 42 of 54 | 48 of 54 | 41 of 46 |
| 7 to 15 | 40 of 53 | 45 of 53 | 44 of 53 |
| 16 to 40 | 15 of 26 | 18 of 26 | 27 of 34 |
| **over 40** | 2 of 17 | **5 of 17** (374 of 1,491 lines) | **7 of 17** (484 of 1,397 lines) |
| without those over 40 | 97 of 133 (73%) | 111 of 133 (83%) | 112 of 133 (84%) |
| U / N / R / M / X / D / C | 23 / 20 / 6 / 6 / 5 / 3 / 2 | 9 / 13 / 3 / 9 / 6 / 3 / 1 | 11 / 12 / 6 / 4 / 5 / 1 / 0 |

One verdict of the first time was wrong: cBxCamera's mixed() has the same comment about the match as its neighbour asT3, and only the neighbour was marked. Right would have been 98. With 150 functions each number can be off by about 7 points.
113 of the first 150 have not changed at all; 18 became natural, 16 of them were U or N the first time. Nine M against six: 6 lost its comment, 133 got one, and 24, 28 and 137 had theirs before, too, only I had not marked it.

A statement without effect (a call whose result nobody uses, a loop for nothing) counts as X where no comment says that the original has it: that was so in five functions of the two samples. It is not the workers' fault, one line of comment is enough.

## 6. Worst functions per worker of BULLETIN 216

First the functions of the two samples that did not pass, with the reason (read). Then the highest counts of count.py in the worker's files (counted, not read: a data table can stand there rightly).

### n1

46 functions over 40 lines.

Read:
- main/raceprogress.cpp:408 cWorldCircuit::addPrizes (208 lines): six blocks per page twice; points of the ranks as ten ifs; bits 1 to 6 and 11
- main/gamedata.cpp:1475 cGameData::setupRace (188 lines): the same exchange of two places written out five times
- main/memcard.cpp:401 cMCOverlayManager::ManagerLoadSaveUpdate (186 lines): func_001D3A80, func_001D3A78
- main/raceprogress.cpp:390 cWorldCircuit::nextRace (14 lines): func_0016D0A8
- main/raceprogress.cpp:244 cWorldCircuit::givePrizes (7 lines): comment about the match
- main/raceopening.cpp:634 resetSequences (6 lines): comment about the match
- main/gamedata.cpp:882 func_00164630 (3 lines): func_00164630

Counted:
- main/raceprogress.cpp:408 cWorldCircuit::addPrizes (208 lines): 58 lines in repeated blocks, 30 lines of one-line repeats, 2 numbers compared
- main/riderstats.cpp:76 cRosterFiller::cRosterFiller (106 lines): 84 lines of one-line repeats
- main/raceopening.cpp:32 cRaceOpening::cRaceOpening (116 lines): 73 lines of one-line repeats, 11 numbers as index
- main/loadmodules.cpp:1535 c1PFELoad::renderTexts (53 lines): 38 lines of one-line repeats, 10 numbers compared, 1 numbers in calls
- main/gamedata.cpp:176 cGameData::resetOptions (128 lines): 55 lines of one-line repeats, 4 numbers as index, 2 unknown names
- main/loadmodules.cpp:1420 c1PFELoad::setupTexts (78 lines): 23 lines in repeated blocks, 20 lines of one-line repeats, 14 numbers as index
- main/gamedata.cpp:347 cGameData::getRankName (34 lines): 30 lines of one-line repeats, 8 numbers compared
- main/loadmodules.cpp:828 c1PTrackLoad::setupTexts (96 lines): 23 lines in repeated blocks, 9 numbers as index, 8 lines of one-line repeats
- main/memcard.cpp:401 cMCOverlayManager::ManagerLoadSaveUpdate (186 lines): 28 lines in repeated blocks, 7 unknown names
- main/loadmodules.cpp:1674 c2PFELoad::setupTexts (77 lines): 15 lines in repeated blocks, 10 lines of one-line repeats, 6 numbers as index
- main/loadmodules.cpp:687 getRiderPictureName (41 lines): 36 lines of one-line repeats
- main/raceopening.cpp:311 cRaceOpening::chooseForRoster (100 lines): 31 lines in repeated blocks, 1 unknown names, 1 numbers compared
- main/loadmodules.cpp:779 setSpinnerSlots (32 lines): 28 lines of one-line repeats, 1 match comments
- main/loadmodules.cpp:1146 c2PTrackLoad::setupTexts (71 lines): 23 lines in repeated blocks, 4 numbers as index, 2 numbers compared
- main/gamedata.cpp:907 cGameData::getRankTextId (36 lines): 30 lines of one-line repeats

### n2

63 functions over 40 lines.

Read:
- sound/bankmanager.cpp:54 cBankInstance::SyncLoad (58 lines): SNDbankadd results 7 and 8
- ui/hudoverlay.cpp:50 getScoreColour (23 lines): two comments saying the same
- ui/hudoverlay.cpp:1912 cHUDOverlay::selectLayout (17 lines): layouts 0, 1, 2
- sound/streamsys.cpp:18 cStreamInstance::cStreamInstance (16 lines): 8, 300 twice
- sound/speechevents.cpp:1019 func_00230720 (15 lines): func_00230720, bits without names
- sound/ssxSpeech.cpp:3059 SayBumped (15 lines): SPEECH_SetRequest(..., 13, ...)
- sound/ssxSpeech.cpp:2858 PurgeSpeechIfPlaying (13 lines): two comments saying the same; static_cast<eMonitorType>(3)
- sound/bxaudio.cpp:3903 cBXAudio::DuckToStream (12 lines): mode == 4
- sound/speechevents.cpp:725 func_0022FCA8 (11 lines): func_0022FCA8
- sound/speechevents.cpp:711 func_0022FC50 (10 lines): func_0022FC50
- ui/hudoverlay.cpp:700 cHUDOverlay::chooseShownParts (10 lines): HUD detail 0 and 1

Counted:
- sound/icepick/worldtriggermanager.cpp:663 cWorldTriggerManager::TriggerToPatch (118 lines): 92 numbers compared, 91 lines of one-line repeats
- ui/hudoverlay.cpp:293 cHUDOverlay::cHUDOverlay (271 lines): 125 lines of one-line repeats, 72 numbers as index, 21 lines in repeated blocks
- sound/ssxSpeech.cpp:1028 cBXAudio::SayTrick (1074 lines): 934 lines of one-line repeats, 20 numbers compared, 15 lines in repeated blocks
- sound/icepick/worldtriggermanager.cpp:201 cWorldTriggerInstance::FindSwapBank (141 lines): 83 lines of one-line repeats, 1 numbers as index
- ui/hudoverlay.cpp:940 cHUDOverlay::drawPictures (553 lines): 31 lines in repeated blocks, 12 numbers compared, 10 numbers in calls
- sound/bxaudio.cpp:3372 cBXAudio::RiderMusicEvent (91 lines): 69 lines in repeated blocks, 6 numbers compared
- sound/ssxSpeech.cpp:558 GetResultBits (103 lines): 66 lines of one-line repeats
- sound/bxaudio.cpp:2841 CompileBoardProgram (81 lines): 36 lines in repeated blocks, 16 lines of one-line repeats
- ui/hudoverlay.cpp:1499 cHUDOverlay::drawText (409 lines): 17 numbers as index, 15 lines in repeated blocks, 6 numbers compared
- sound/ssxSpeech.cpp:2253 SayEventStart (86 lines): 31 lines of one-line repeats, 15 lines in repeated blocks
- sound/bxaudio.cpp:3477 cBXAudio::MusicEventCallback (51 lines): 36 lines in repeated blocks, 4 numbers compared
- sound/ps2soundman.cpp:70 cPS2SoundManager::SetMode (65 lines): 33 lines in repeated blocks, 6 numbers as index, 2 numbers compared
- sound/bxaudio.cpp:1421 cBXAudio::UpdateDuck (45 lines): 25 lines in repeated blocks, 3 numbers compared
- sound/ssxSpeech.cpp:468 cBXAudio::SayLessonLine (43 lines): 15 lines in repeated blocks, 6 numbers compared, 1 match comments
- sound/bankmonitor.cpp:248 cBankMonitorInstance::VolUpdate (60 lines): 30 lines in repeated blocks

### w15

146 functions over 40 lines.

Read:
- fe/fe3dstates_title.cpp:696 cFE3DStateDVDContent::createJukebox (113 lines): y, x, scale declared first; text set-up written out four times
- ui/overlayman.cpp:2093 cPauseMenuOverlay::drawOptionsPage (78 lines): camera values 0 to 3, page 1; coordinates
- ui/overlayman.cpp:2029 cPauseMenuOverlay::setUpOptionsPage (56 lines): five textExtent calls and an appText for nothing, without a word
- ui/overlayman.cpp:4879 cSaveOverlay::drawSaving (55 lines): comment about the match; coordinates
- fe/fe3dstates_character.cpp:1144 cFE3DStateTrickBook::onUpdate (53 lines): character is the slot id; slot is a trick book
- ui/overlayman.cpp:4202 cUnlockedOverlay::addUnlockLine (43 lines): courses 6 and 7; the same three lines seven times
- ui/overlayman.cpp:4535 cHiScoreRecordOverlay::renderBack (43 lines): two textExtent calls whose result nobody uses, without a word
- ui/overlayman.cpp:737 cScreenOverlay::getPressedRepeat (43 lines): do-while with a comment about the match
- fe/fe3dscene.cpp:121 showCharactersAround (39 lines): signal 2 four times, the same look-up of a thing four times
- fe/fe3danim.cpp:1272 cFE3DCameraCombined::moveToNextVenue (36 lines): kFECam_VenueCycleRight + 1 to + 9 in ten cases
- fe/fe3dstates_options.cpp:1386 cFE3DStateOptions::createNextState (19 lines): first and second: the constructor calls them fileType and save
- fe/fe3dstates_title.cpp:44 cFE3DStateTitle::createNextState (14 lines): selection 0 and 1
- fe/fe3dstates_character.cpp:856 cFE3DStateTrickBook::showPageTotal (13 lines): parameter count is the page (countDoneOnPage(int page)); slot is a trick book
- fe/fe3dsound.cpp:301 cFE3DSound::playCharacterTransition (9 lines): func_0021C928
- fe/fe3dstates_character.cpp:2525 cFE3DStateCustomBody::onBack (8 lines): getSlotIdPointer called for nothing, without a word
- fe/fe3dinput.cpp:152 isUpperLKey (4 lines): the comment repeats the name
- fe/fe3dstates_character.cpp:1891 trackRecord (4 lines): the comment repeats the name

Counted:
- fe/fe3dstates_options.cpp:779 cFE3DStateOptions::createGamePage (187 lines): 81 lines in repeated blocks, 58 lines of one-line repeats, 1 declared then set
- ui/replayoverlay.cpp:89 cReplayControlOverlay::updateOverlay (400 lines): 105 lines in repeated blocks, 22 nested 6 deep
- fe/fe3dstates_options.cpp:411 cFE3DStateOptions::createSoundPage (194 lines): 157 lines in repeated blocks, 1 declared then set
- fe/fe3dstates_character.cpp:1528 cFE3DStateRiderProfile::createRecordsPage (218 lines): 41 lines in repeated blocks, 30 lines of one-line repeats, 8 numbers compared
- fe/flagindex.cpp:6 getFlagIndex (52 lines): 48 lines of one-line repeats, 16 numbers compared
- fe/fe3dstates_title.cpp:1211 cFE3DStateDVDContent::onSelectionChange (122 lines): 76 lines of one-line repeats, 1 match comments
- fe/fe3dstates_options.cpp:629 cFE3DStateOptions::createControllerPage (144 lines): 68 lines in repeated blocks, 1 numbers compared, 1 numbers as index
- fe/fe3danim.cpp:970 cFE3DCameraCombined::moveForBoard (82 lines): 72 lines of one-line repeats
- fe/fe3danim.cpp:1056 cFE3DCameraCombined::moveForBody (82 lines): 72 lines of one-line repeats
- fe/fe3danim.cpp:741 cFE3DCameraCombined::moveToCharacter (84 lines): 70 lines of one-line repeats
- fe/fe3dstates_character.cpp:875 cFE3DStateTrickBook::onCreateScreen (265 lines): 59 lines in repeated blocks, 2 long floats, 2 casts
- ui/overlayman.cpp:3886 cNextRaceOverlay::setupNextShowoff (82 lines): 40 lines of one-line repeats, 9 numbers as index, 6 numbers compared
- fe/fe3dstates_character.cpp:1454 cFE3DStateRiderProfile::createBiographyPage (67 lines): 50 lines of one-line repeats
- fe/fe3dstates_character.cpp:1812 cFE3DStateRiderProfile::createBackstoryPage (76 lines): 48 lines of one-line repeats
- fe/fe3danim.cpp:1232 cFE3DCameraCombined::moveToPreviousVenue (36 lines): 28 lines of one-line repeats, 8 numbers compared

### w08

91 functions over 40 lines.

Read:
- ai/ridermetrix.cpp:1064 cRiderMetrix::buildTrickName (117 lines): three ways of counting spins and flips; 11, 10, 3, 21, 7
- ai/computer.cpp:95 cComputer::getControlCmd (53 lines): 31 (full stick) twice
- ai/control/cruisecontrol.cpp:122 cCruiseControl::tauntRider (38 lines): PissedOffType < 3 && >= 0; boneMask(3) and eleven more, kRiderJoint_ names exist
- ai/boarderrender.cpp:188 cSnowStrips::addLanding (30 lines): 490.53 and 154.46 have no name
- ai/boarderrender.cpp:2403 cBoarderRender::updateLOD (28 lines): Unknown3FC; the distances have no meaning
- ai/motion/wipeoutmotion.cpp:267 cWipeOutMotion::setupBody (16 lines): comment about the match only
- ai/boarderanim.cpp:1019 cBoarderAnim::stopKind (13 lines): comment about the match
- ai/trickinfo.cpp:214 cGameTrickInfo::cGameTrickInfo (6 lines): Unknown14, Unknown18
- ai/boarderrender.cpp:1277 brightness (4 lines): comment about the match

Counted:
- ai/boarderanim.cpp:95 initAnimMap (854 lines): 570 lines in repeated blocks, 248 lines of one-line repeats
- ai/ridermetrix.cpp:485 cRiderMetrix::evReleaseGrab (120 lines): 52 lines of one-line repeats, 45 lines in repeated blocks, 1 long floats
- ai/aggressionmanager.cpp:18 cAggressionManager::initRelations (176 lines): 144 lines of one-line repeats
- ai/ridermetrix.cpp:315 setPowerOfAnim (129 lines): 124 lines in repeated blocks
- ai/boardercontrol.cpp:152 cBoarder::playPrewindAnim (65 lines): 60 lines of one-line repeats
- ai/ai.cpp:374 cAI::rankRiders (166 lines): 25 lines in repeated blocks, 24 lines of one-line repeats, 4 numbers as index
- ai/player.cpp:129 cPlayer::getControlCmd (219 lines): 52 lines of one-line repeats, 1 unknown names, 1 casts
- ai/computer.cpp:690 cComputer::initSkill (69 lines): 24 lines of one-line repeats, 11 long floats, 6 numbers compared
- ai/player.cpp:353 cPlayer::setInput (80 lines): 44 lines of one-line repeats
- ai/aistate.cpp:19 cRaceHandler::UpdateRankingPlacement (207 lines): 28 lines in repeated blocks, 11 long floats, 8 numbers as index
- ai/boarderanim.cpp:1939 cBoarderAnim::onExpireINTO_SPIN_CYC (52 lines): 37 lines of one-line repeats
- ai/motion/wipeoutmotion.cpp:551 cWipeOutMotion::playFallAnim (53 lines): 37 lines in repeated blocks
- ai/ai.cpp:812 cPreRaceHandler::OnUpdate (156 lines): 33 lines in repeated blocks
- ai/ai.cpp:1241 cEndRaceHandler::OnGainState (105 lines): 20 lines in repeated blocks, 6 numbers compared
- ai/boarderrender.cpp:1451 cBoardTrailRing::update (194 lines): 11 numbers compared, 6 long floats, 3 numbers as index

### p1

63 functions over 40 lines.

Read:
- intersect/worldconf.cpp:65 cWorldConf::initConfigs (124 lines): Unknown7C
- object/lensfx.cpp:127 cLensFXObjNode::placeHalos (120 lines): Unknown08; the same rectangle written out twice, the edges three times
- object/railmannode.cpp:2649 cMeshAnimNode::cMeshAnimNode (68 lines): Unknown6C0; the matrix of a mesh written out twice; getFrameCount called for nothing
- intersect/worldline.cpp:95 cWorldLine::IsBoxInt (60 lines): four pointers stepped side by side
- util/huffread.cpp:454 HUFF_about (25 lines): Unknown14 to Unknown20
- object/railmannode.cpp:2797 cMeshAnimNode::loseFocus (11 lines): Type == 1, >> 16
- object/railmannode.cpp:2732 cMeshAnimNode::~cMeshAnimNode (6 lines): Unknown6C0
- object/railmannode.cpp:3100 findCamera (4 lines): comment about the match

Counted:
- intersect/worldconf.cpp:65 cWorldConf::initConfigs (124 lines): 88 lines in repeated blocks, 44 long floats, 12 unknown names
- util/surfprop.cpp:45 cSurfPropCache::init (120 lines): 184 long floats
- util/bxps2memcard.cpp:383 cPS2MemCard::SetState (343 lines): 81 lines in repeated blocks, 2 numbers as index
- util/huffread.cpp:120 HUFF_decompress (330 lines): 19 lines in repeated blocks, 18 nested 6 deep, 7 numbers as index
- input/ps2pad.cpp:59 cPS2Device::PadReadImpl (192 lines): 33 numbers as index, 12 lines of one-line repeats, 3 numbers compared
- input/inputmap.cpp:9 cInput::setDefaults (63 lines): 40 lines of one-line repeats
- intersect/riderspheretree.cpp:99 cBoarderSphereTree::Update (26 lines): 36 numbers as index, 14 lines of one-line repeats
- util/bxps2memcard.cpp:973 cPS2MemCard::Update (290 lines): 39 lines in repeated blocks, 1 casts
- world/coursedata.cpp:149 loadCourse (193 lines): 25 lines in repeated blocks, 3 numbers as index, 3 casts
- util/huffwrite.cpp:218 HUFF_writenum (53 lines): 35 lines of one-line repeats
- ai/control/railslidecontrol.cpp:206 cRailSlideControl::turnOnRail (101 lines): 30 lines in repeated blocks, 2 unknown names
- main/lessonman.cpp:81 cLessonMan::cLessonMan (96 lines): 30 lines of one-line repeats, 1 numbers as index, 1 casts
- intersect/riderspheretree.cpp:39 cBoarderSphereTree::init (25 lines): 18 lines of one-line repeats, 16 numbers as index
- object/railmannode.cpp:3309 cMovieNode::openMovie (44 lines): 28 lines of one-line repeats, 1 numbers as index
- world/coursedata.cpp:383 loadCourseScripts (139 lines): 19 casts, 2 unknown names, 2 match comments

### p2

105 functions over 40 lines.

Read:
- camera/bxcamera.cpp:1342 cBxCamera::update (131 lines): Unknown172, case 9, i++ in the middle of the while loop, file chosen by i
- render/pictureman.cpp:46 cPictureMan::setFrontEndPictures (118 lines): 104 lines Pictures[i].TextureId with bare numbers
- render/ps2graphicsman.cpp:1437 cPS2GraphicsMan::DrawCharShadowModel (60 lines): parameter unknown; part id 1; raw DMA words
- render/ps2graphicsman.cpp:3860 cPS2GraphicsMan::SetSecondTextureMode (55 lines): six blocks of seven lines that differ in two names
- replay/replay.cpp:1715 cReplayCache::updateControlCmd (30 lines): cases listed only to break; fall through without a comment
- render/ps2graphicsman.cpp:1846 cPS2GraphicsMan::SetNewTextureData (28 lines): refpack header read by cast and offset
- camera/bxcamera.cpp:376 cBxCamera::updateTargets (23 lines): targets 8, 10 + i, 16: kCamActor_ names exist
- camera/bxcamera.cpp:1294 cBxCamera::stopScene (16 lines): comment about the match; (ActorAnimations + i)->
- replay/replay.cpp:250 cReplay::freeOneReplayFrame (13 lines): loop over next whose result nobody uses, without a word
- camera/bxcamera.cpp:135 cBxCamera::cBxCamera (8 lines): D_00336600
- animation/boardermodel.cpp:887 asT3 (4 lines): comment about the match
- animation/skelsequence.cpp:176 refX (4 lines): comment about the match; name refX
- camera/bxcamera.cpp:61 mixed (4 lines): comment about the match

Counted:
- render/pictureman.cpp:168 cPictureMan::setOverlayPictures (149 lines): 98 numbers as index, 92 lines of one-line repeats, 27 lines in repeated blocks
- render/pictureman.cpp:46 cPictureMan::setFrontEndPictures (118 lines): 204 numbers as index, 104 lines of one-line repeats
- render/bxps2tex.cpp:2108 cPS2DrawStateMan::WriteVu1ProgramSetup (259 lines): 128 lines in repeated blocks, 70 numbers as index, 13 casts
- render/picturecoords.cpp:166 cPictureMan::placeOverlayPictures (143 lines): 92 lines of one-line repeats, 27 lines in repeated blocks
- render/picturecoords.cpp:32 cPictureMan::placeFrontEndPictures (129 lines): 120 lines of one-line repeats, 3 numbers as index
- render/bxps2tex.cpp:160 cPS2TexMan::AddTexture (118 lines): 60 lines in repeated blocks, 8 casts
- render/ps2bezierman.cpp:523 cPS2BezierMan::InitTables (84 lines): 59 lines in repeated blocks, 8 casts
- render/ps2graphicsman.cpp:2902 cPS2GraphicsMan::ClipLineSegment (171 lines): 58 lines in repeated blocks
- render/ps2graphicsman.cpp:2617 cPS2GraphicsMan::FlipDisplayBuffers (200 lines): 35 lines in repeated blocks, 22 numbers as index, 3 casts
- camera/bxcamera.cpp:868 cBxCamera::updateScript (220 lines): 15 numbers compared, 15 lines in repeated blocks, 6 unknown names
- render/ps2graphicsman.cpp:3271 cPS2GridMesh::Render (52 lines): 44 numbers as index, 22 lines of one-line repeats, 2 casts
- render/ps2graphicsman.cpp:2080 cPS2GraphicsMan::RenderModel (100 lines): 43 numbers as index, 16 lines of one-line repeats, 3 casts
- render/pictureman.cpp:321 cPictureMan::setLoadingPictures (38 lines): 28 lines of one-line repeats, 27 numbers as index
- render/ps2graphicsman.cpp:3860 cPS2GraphicsMan::SetSecondTextureMode (55 lines): 46 lines in repeated blocks
- render/ps2graphicsman.cpp:1154 cPS2GraphicsMan::sendLightsAndMatrices (36 lines): 22 lines of one-line repeats, 15 casts, 10 numbers as index

### sp2

6 functions over 40 lines.

Read:

Counted:
- ui/mockupeditor.cpp:518 cMockupEditor::update (91 lines): 44 lines in repeated blocks, 3 unknown names
- bx/ps2main.cpp:222 bxInit (67 lines): 15 lines in repeated blocks, 9 casts
- bx/random.cpp:46 cRandom::random (27 lines): 15 numbers as index, 4 x = x + n
- ui/mockupeditor.cpp:291 cMockupItem::nextField (34 lines): 15 lines in repeated blocks
- ui/mockupeditor.cpp:329 cMockupItem::previousField (34 lines): 15 lines in repeated blocks
- bx/math3d.cpp:57 tPose::tPose (36 lines): 16 numbers as index

## 7. EA's libraries, 96f48393 (sp3, 25 December)

The EA folders gamesock, lib, mem, realcore, shape and snd: 970 functions, 20,570 lines. First sp2's sample (seed 20261224; my draw gives the same
80 functions and the same 1,252 lines), then 80 others (seed 20261226), both drawn before any was read. Same question and trouble classes as in
section 1. EA's own style (macros, short names, declarations at the top, hand-written asm under a line that says what it does) is no fault in
itself. My verdicts were written down before I opened sp2's; I had only seen its total.

| | sp2's 80 | 80 new ones | both |
|---|---|---|---|
| natural | 75 (94%) | 71 (89%) | 146 of 160 (91%) |
| lines in natural functions | 1,086 of 1,252 (87%) | 1,326 of 1,702 (78%) | 2,412 of 2,954 (82%) |
| up to 6 lines | 18 of 19 | 13 of 13 | 31 of 32 |
| 7 to 15 | 33 of 34 | 33 of 33 | 66 of 67 |
| 16 to 40 | 23 of 24 | 17 of 24 | 40 of 48 |
| over 40 | 1 of 3 | 8 of 10 | 9 of 13 |
| without functions of inline asm | 71 of 76, 1,061 of 1,227 lines (86%) | 62 of 70, 1,000 of 1,341 lines (75%) | |
| if every edge case counted as trouble | 71 (89%) | 66 (83%) | |

- sp2 counts 77 and 1,167 lines in its sample. Its three are among my five; I add DTSENC_getbuffersize and SNDPLATFORM_setvol.
- The two samples differ by 5 points, which can be chance: 80 functions are good for about 6 or 7 points either way. sp2 has known its own 80
  since the first count, so the new 80 are the better estimate.
- The game code stood at 79% of the functions and 59% of the lines in the new sample of section 5. The libraries are clearly better, above all in
  the long functions. Four of the ten long ones in the new sample are asm, though, which reads well only because of the line above it.

What stopped me (a function can count twice): N 4, C 3, U 3, X 2, M 2, R 1, D 0.

### List for sp2

"Tried" means: compiled on a copy at 96f48393, every function of the object compared with the unchanged one. Nothing is in the source.

| function | class | what stopped me | tried |
|---|---|---|---|
| filesys.cpp:611 iFILESYS_ExecCommand | N | `command->value & 1`: value is the open mode (line 286), 1 is FILEMODE_READ. The only stop in 137 lines | FILEMODE_READ: same code |
| spchrule.cpp:62 iSPCH_RuleSet | N C | the cast for a sentence is spchpick.cpp's sentenceAt; of the kinds 0 to 5 only 4 has a name | sentenceAt: same code (it has to move to a header). Kinds: one comment, 0 and 3 are reported to the game, the others not |
| snddrv.cpp:1564 SNDDRV_queuetransfer | M | "the match needs it unsigned" | `size &= ~63u;` without a comment: same code |
| snddrv.cpp:26 SNDDRV_vu0setmacflags, also :120 SNDDRV_vu0restore | M | the first line speaks of the match and the evidence file only; the description under it is good | comment only |
| dtsencoder.cpp:634 DTSENC_getbuffersize | N | 512 and 0xC00. 512 is the samples of a frame (line 219); 0xC00 holds tDtsWork (0xA40) and the tables that encodeframe copies behind it (18 quadwords, 0x120) | `sizeof(float)` and `sizeof(tDtsWork)`: other code. A comment does it |
| srender.cpp:11 SNDI_validrendermode | N | `result & 0x80`, a speaker bit without a name beside RENDERMODE_PAN and _SURROUND. What the code shows: only patches with one channel may have it | - |
| spchpick.cpp:849 iSPCH_ChooseSentence | C | `contextData(rec) + 4` read as halfwords: the wanted mask of each sentence, behind the context word. A comment does it (your try with a helper stands in r3-sp2.md) | - |
| pathfinder.c:210 PATHI_routenode | C | a node's address written out where getNode exists | getNode: other code. A comment |
| spchevnt.cpp:306 SPCH_AddEventV | X | a count-down do-while inside an if, for a plain loop | two forms of `for`: other code. One line of comment |
| dtsencoder.cpp:1663 DTSENC_transform6 | X | `i = 3` and `i--` stand between asm helpers | `for`: other code. One line: the counter's place is the original's |
| snddrv.cpp:916 SNDPLATFORM_setvol | R | the same pair of assignments five times, only the gain and the voice change | not tried: four lines, five times, under the limit for short blocks |
| spchpick.cpp:718 iSPCH_InitSentenceChoice | U | Unknown06 and Unknown0B are only ever cleared: say that at the members | - |
| syncfile.cpp:214 func_002C9070, deci2packetlink.cpp:83 func_002B7C00 | U | no name known | - |

Edge cases, counted as natural: PATH_setprojectparms (`first`, `second`), iSPCH_GetPhraseBank (halfwords out of a table of ints), iSPCH_ClearCycleBit (why
`+ 1`), SYNCTASK_run (a function pointer cast to another signature), PATH_addmapfile (50 and 10), iSPCH_SearchEventDat (the same cast as sentenceAt),
iSPCH_ClearEvent (tests `linked == 0` a second time), SNDPKTPLAY_start (`pad2`), SNDDRV_waittransfer (`(signed char)`).

### Counted over all 970 (section 2's script, not read)

Unknown or func_ names in 17 functions, six of them the function's own name (func_002B7BF8/7C00/7C28, func_002C8EF8, func_002C9070, func_002CD790); compared or
switched numbers in 46, steps by cast in 28. "Matches only with this" stands three times in mem/memclass.cpp (125, 154, 183) with a reason after
it: "a macro that is empty in this build" would be enough. The comment in snddrv.cpp:478 also ends in what the match needs. Highest scores
that were in neither sample: DTSENC_packscales40/51, DTSENC_quantize51/40, HUFF_decompress, SNDI_parsetimbre, SNDI_patchtohdr, SNDDRV_initpacketbuffer,
SNDPLATFORM_init, SNDPLATFORM_outputcaps. SHAPE_type scores high, too, but wrongly: its numbers are pixel formats like 565 and 8888.

## 8. Third measurement of the game code, 8d6d8150 (sp3, 25 December)

150 new functions (seed 20261227, drawn before any was read, without the 300 of sections 1 and 5). Same question and trouble classes. By chance only
six of them have over 40 lines, too few to judge the long ones, so I drew 18 more of those alone (seed 20261228). They are counted apart. "Weighted"
puts both together by how many functions and lines of each length the whole game code has (5,030 functions, 92,777 lines, 46% of the lines in functions over 40).

"Not in yet" are the folders whose work was not on main at 8d6d8150: src/ai, src/fe, src/animation, src/replay, src/visualfx, ui/overlayman, ui/replayoverlay.

| | all | without those not in yet | only those |
|---|---|---|---|
| **the 150: natural** | **130 (87%)** | **91 of 103 (88%)** | 39 of 47 (83%) |
| lines in natural functions | 1,392 of 1,799 (77%) | 1,018 of 1,257 (81%) | 374 of 542 (69%) |
| up to 6 lines | 55 of 62 | 39 of 42 | 16 of 20 |
| 7 to 15 | 51 of 56 | 34 of 38 | 17 of 18 |
| 16 to 40 | 21 of 26 | 15 of 18 | 6 of 8 |
| over 40, of the 150 | 3 of 6 | 3 of 5 | 0 of 1 |
| over 40, with the 18 more | 14 of 24 (58%), 1,021 of 1,635 lines | 11 of 16 (69%), 704 of 979 | 3 of 8, 317 of 656 |
| every edge case against us, the 150 | 119 (79%), 1,197 lines | 83 (81%), 884 lines | 36 (77%), 313 lines |
| every edge case against us, over 40 | 8 of 24 | 8 of 16 | 0 of 8 |
| **weighted: functions / lines** | **85% / 74%** | **88% / 80%** | 78% / 64% |
| second measurement (new sample), weighted the same way | 80% / 59% | 85% / 59% | |

- By functions the step from 80 to 85% is no more than chance can make (150 functions are good for about 6 points). By lines, 59 to 74%, it comes from the
  long functions: 7 of 17 before, 14 of 24 now. That is still a small count, but it points where the work was done.
- Raw, the 150 look better than they are (87% against 79% in section 5), because this sample has shorter functions. Use the weighted row.
- Of the 18, 11 are natural. The three over 100 lines (cWipeOutMotion::resolve, cGame::Init, RunBoardProgram) are all natural, the first two through the lines of comment between
  their steps: length alone is no longer the trouble.
- "Does not match yet, see ..." and "Hand-written in retail, see ..." are status lines and no fault, as in the first two measurements. In section 7 I
  counted one of these as M (SNDDRV_vu0setmacflags): by this rule the new library sample has 72 of 80, not 71.

### The reasons, by how often they come (the 150 and the 18)

| class | functions | lines they stand in | what it is |
|---|---|---|---|
| U a name missing or wrong | 7 | 66 | always short; members that are only cleared, empty func_ methods, one name that says the wrong thing |
| N a number that has a meaning | 7 | 256 | draw layers, buckets, DMA control words, 5 km/h, cases without a name |
| R the same block again | 6 | 399 | most lines of all |
| X code no human writes | 6 | 149 | calls whose result nobody uses, a value stored twice, `(array + i)->` |
| C a cast around the type | 2 | 109 | |
| M a comment about the match only | 1 | 4 | |
| D a comment that repeats | 0 | 0 | |

### Each function

"Tried" as in section 7: compiled on a copy, code of all functions of the object compared.

| function | class | reason | what a human would have written |
|---|---|---|---|
| ai/ai.cpp:183 cAI::shutdown * | U | UnknownB4; the header says "only cleared" | the same said here, or a name marked descriptive (UnusedB4) |
| ai/computer.cpp:178 getPrewindCmd * | N | 138.88889f | 5 km/h: cmpturn.cpp has it as SpeedTolerance. `5.0f * (100.0f / 3.6f)` tried: **same code**; kph2cps(5.0f) not tried |
| ai/control/cruisecontrol.cpp:453 setLandCrouch * | X | LandCrouch is set and set again in the next line | one line, `LandCrouch = bracket(0.25f, speed * factor, 1.0f)`: tried, other code. One line of comment |
| ai/motion/wipeoutmotion.cpp:325 resolveBody * | R | push and impact, 14 lines, stand twice | a function for "push the body out and let it bounce". Twice is under the limit of three: comment stays |
| animation/boardermodel.cpp:284 skipPadded6 * | X | rounds up to 16 with a test and two sums; the name doesn't say what is skipped | `(count * 6 + 15) & ~15`: tried, other code. A line: "past count entries of 6 bytes, padded to 16" |
| animation/skelsequence.cpp:536 clear * | U | Unknown28, Unknown1C | say at the members that nothing reads them, if so |
| bx/bxobjnode.cpp:66 cBxSortObjNode | U | SectionId gets the tick of the game. limitBucket uses it to delete the oldest node | it is the time the node was made; SectionId is a name that misleads. A comment at the member at least |
| fe/fe3danim.cpp:272 drawWorld * | N | `/ 10000 + 1` | object/objnodes.cpp:143 has the same line with "counts groups as 100 m wide": the same comment, or one named constant for both |
| fe/fe3dstate.cpp:597 getPad * | M | the comment only tells what retail does before the call | "The pad of a player" |
| main/loadmodules.cpp:476 cFlakeSpinnerLoad::render | N | layers 4, 9, 19; a colour as Y, Z, W | names for the layers; the fade colours as tARGB (or a line that Y, Z, W are red, green, blue) |
| main/loadscreens.cpp:162 cStartScreen::drawText | X | getNumLines() for nothing | nothing: getNumLines only counts. One line that the original has the call; the same in overlayman.cpp:5087 and :5163 |
| render/bxps2intc.cpp:39 init | U | Unknown04, Unknown08 | members that only ever get -1: say so in ps2intc.h |
| render/dmautil.cpp:170 sendGifChain | N | 0x144, 0x104 | the bits by name (start, chain mode, tag transfer), as DMA_BUSY is |
| sound/bxaudio.cpp:3213 Unknown_2 | U | an empty virtual without a name | cannot be known; stays |
| sound/crowdsys.cpp:586 CROWD_ReadSection | R | sprintf, compare, assign, break: six times | a macro or a helper for "is this the key X for intensity i". 5 lines, 6 times: over the limit for folding |
| sound/fespeech.cpp:50 SayFrontEndLine | X | `(kFrontEndLines + line)->` twice | `kFrontEndLines[line].`: tried, other code. A comment, as ai/boarderanim.cpp:1191 has |
| sound/speechsys.cpp:277 FindBank | R | PlayPositional with seven arguments written out three times, PLAY_LATER three times, six ways out | first work out whether and when, then one call. The code is fixed, so names for 30, 40 and 300 (ms) and a second line of comment for the case under 40 |
| ui/mockupeditor.cpp:387, :394 func_001D41C8/D0 | U | empty, called for every item | cannot be known; stays |
| util/courseresolve.cpp:178 setTextures | C | gCourseData and resolve cast to cCourseRefMan | `&gCourseData.Resolver.RefMan` and `&resolve->RefMan`: tried, **same code** |
| *over 40, the 18 more* | | | |
| fe/fe3dscene.cpp:1049 cFE3D::render * | N | renderBucket(3), renderBucket(4) | kBucket_Objects, kBucket_Emitters |
| fe/fe3dstates_character.cpp:217 onGainFocus * | X | getChosenCharacter for nothing; `(PlayerChoices + player)->` | one line that the original asks and doesn't use it |
| object/railmannode.cpp:1627 cTexFlipNode::update | R | the random pick twice, "next texture, back to 0" three times | two small members, pickRandom() and next(). 4 lines each, so under the limit of ten |
| sound/asyncsys.cpp:203 ASYNCSYS_Update | R | the end of a load (8 lines) and the switch over the status in both branches; 0, 1, -1 | one finishLoad(), names for ASYNCFILE_getstatus's answers (the comment on top explains them) |
| sound/ssxSpeech.cpp:463 SayLessonLine | N | cases 3, 6, 7 and the event bits 1, 2, 4 ... 0x40 | no caller passes 3, 6 or 7: say so at the cases. The bits: names after the lines |
| ui/overlayman.cpp:1068 drawChangeBar * | N R | layers 0x10, 0x11; 70 and 13 again and again; the word drawn in four branches | constants for the bar's size, and colour and text chosen first, then drawn once (if the code allows) |
| ui/overlayman.cpp:2623 cPopFinishOverlay::renderFront * | C X | Boarder cast to cBoarder twice; getRecords for nothing | the member of the right type; a line for the call |

\* in a folder that was not in yet.

Edge cases counted as natural: cRiderMetrix::evFlip (0.24998979f), cFE3DStateTrickBook::onBack (`Left` for leaving),
getGroupIndex (the course is called `table`), cGame::createViews (0 and 1 written out in the loop), getPage (a chain for trick / 5; the short form is
other code), SettingsWriteStart (0x41 three times), cCollideEmitterNode (passes frame twice, the first is unused), cScriptNode::makeEffect (`new (new ...)`),
findSlotFor (MaxHighlights[0]), MUSIC_LoopBankFreeCallback (`& 3`), cRGBTitleMenuItem::render (33, 4, 23); long: cVisualAnger::update, getBoostForce and
cWipeOutMotion::resolve (tuned numbers), c1PTrackLoad::setupTexts (columns of addRecord), AddUploadPacket (27 slots without a comment).

### What a script finds in the whole game code

`python3 ~/tw/sp3/.scratch/rd/scan.py` in any worktree counts them, with a class name behind it it lists the places. It only finds
candidates: read each one.

| class | places / functions | where | remark |
|---|---|---|---|
| layer: SetDrawLayer with a number | 99 / 63 | overlayman 45, loadmodules 22, replayoverlay 12, lessonman 7 | the largest group. One enum per screen, by what lies on the layer; descriptive names |
| unknown: a member UnknownNN used in code | 104 / 60 | ai 23, main 21, intersect 12 | 65 of the 104 have no comment at the declaration: "only cleared", "nothing reads it" is enough where true |
| half-named-switch: `case 7:` beside named cases | 116 / 9 | TriggerToPatch alone has 92; cBxCamera::updateScript 9, cFE3DSound::playSound 6 | |
| func-own: functions still called func_ | 67 | sound 22, main 11, ai 7, camera 7 | |
| unused-result: a get, is, find or count call for nothing | 43 / 38 | sound 14, fe 10, main 10, ui 6 | about a third are right as they are (GetName and GetChar move a parser on, find... fills an argument). The rest needs one line of comment each |
| matchcom: a comment that speaks of the match | 30 | camera 12 | most say something useful first and end in "The match needs it": cut the end, or give the reason a reader has |
| block8-twice: the same 8 lines or more twice in a function | 19 | ai 6, render 5 | three are EA's Huffman text |
| plusindex: `(array + i)->` | 13 / 10 | object 4, ai 3 | [i] first; where it changes the code, a comment |
| named-float: a float that has a name in another file | 12 / 11 | | 3 x 0.01667f = kFlashStep. Same value is not yet same meaning: 0.7071 = `limit` is chance |
| dma: CHCR = 0x... without a comment | 11 / 9 | dmautil 10 | one enum of the bits settles all |
| bucket: a bucket by number | 10 / 8 | fe 7, ai 2, lessonman 1 | the names exist. init(14) is the number of buckets |
| dead-store: a value set twice in two lines | 3 | setLandCrouch, cLessonMan, callbackWriteStart | the last one is right: the checksum has to be 0 while it is computed. cLessonMan sets 0 right before a new: one line of comment |
| cast-refman | 2 / 1 | setTextures | tried, same code |

Not to be found by a script: a wrong name (SectionId), blocks that are alike but not equal, casts that only a better member type removes.

### For the free workers, in this order

1. Draw layers (99 places), with buckets (10) and the DMA bits (11): one worker, constants in place of numbers, so the code stays the same, seen in the longest functions.
2. Lines for the calls without a use and for the Unknown members without a word at their declaration: short, a comment only.
3. The long functions with repeated blocks: most lines, but most of them stand under the folding limits, so the gain is comments and names, and only a few helpers.
4. The nine functions with half-named switches. In TriggerToPatch the triggers have names in part, the patches none.

## 9. Fourth measurement of the game code, ea1480ac (sp3, 25 December)

150 new functions (seed 20261230) and 25 more with over 40 lines (seed 20261231), drawn before any was read and without the 467 of the earlier
sections. Same question, same trouble classes, same weighting as section 8 (5,030 functions, 92,952 lines). All folders are in.

| | natural | lines in natural functions | every edge case against us |
|---|---|---|---|
| **the 150** | **134 (89%)** | 2,330 of 2,628 (89%) | 123 (82%), 1,781 lines |
| up to 6 lines | 47 of 53 | 206 of 238 | 46 |
| 7 to 15 | 48 of 49 | 482 of 497 | 45 |
| 16 to 40 | 27 of 35 | 674 of 875 | 23 |
| over 40, of the 150 | 12 of 13 | 968 of 1,018 | 9 |
| the 25 long ones drawn apart | 18 (72%) | 1,358 of 1,987 (68%) | 9, 474 lines |
| over 40, both together | 30 of 38 (79%) | 2,326 of 3,005 (77%) | 18 (47%), 1,041 lines |
| **weighted: functions / lines** | **89%** | **82%** | |
| third measurement, weighted | 85% | 74% | |
| second measurement, weighted | 80% | 59% | |

The step in functions is inside what chance can make (150 functions are good for about 5 points either way). Long functions went 7 of 17, 14 of 24,
30 of 38 over the last three measurements; that is what carries the lines.

### How much of the rest is fixed by the match

Of the 23 functions that don't read naturally, weighted by the real lengths:

| | functions here | share of all functions | share of all lines |
|---|---|---|---|
| **fixed by the match**: the human version was tried and gives other code, or can only be had with a macro of 45 lines and more | 10 | **3.5%** | **12%** |
| can be changed with the same code (tried) | 6 | 3.4% | 3.5% |
| only a name is missing | 7 | 4.3% | 2.7% |

- So two thirds of the lines that are left stand in functions whose code can't be changed. If everything that can be changed is changed, the measurement ends
  near 92% of the functions and 85% of the lines. The counts are small (10, 6 and 7), so read them as "about", not to the point.
- Of the 7 with a missing name, 5 can't be known: empty, constant or uncalled functions that nothing in retail describes. Two can get a word (below).
- "Fixed" doesn't mean a reader has to stay puzzled: 7 of the 10 have no line that says the original does this. That line is all that is left to do there.
- **Reading whole folders again isn't worth it any more.** What is left to win is a list of places, found by script or named here.

### Each function

Tried: compiled on a copy, the code of all functions of the object compared.

| function | class | reason | the human version | tried |
|---|---|---|---|---|
| ai/boarder.cpp:261, ai/boarderrender.cpp:1324 getZAxis | R | a static copy in each file, though t4Matrix::getZAxis is there and is used elsewhere, in boarder.cpp too | leave the copies out, `BoardMatrix.getZAxis()` | **same code**, both files |
| bx/math3d.cpp:350 fATan | R | c0 to c3 loaded in three places | a static inline asinSeries(t) for the polynomial | **same code** (as well as without c0 to c3). fASin above it has the same block three times: tried with the same inline, **same code** |
| fe/fe3dstates_options.cpp:176 showSoundOptions | C | two casts around each getByID, eight times | getItem(items, id), as the function above it does | **same code** |
| main/application.cpp:300 AlsoInitLocale_ | N | cases 1 and 0 | kLanguageBritish, kLanguageAmerican | **same code** |
| sound/bankmonitor.cpp:256 VolUpdate (long) | R | scale, compare, keep: 5 lines, three times | once in front of the switch: other code. A macro TAKE_VOLUME next to SCALE_VOLUME | macro **same code** |
| fe/fe3dstate.cpp:180 createButtons | X | getSize(&size) for nothing | without it | other code. No comment yet |
| path/basepath.cpp:235 getProximity | X | MinBound gets the second name `lo` halfway through | no alias, or min and max for both from the start | both other code. No comment yet |
| render/bxps2tex.cpp:124 cPS2TexMan::Purge | X | `if (Slots) { Slots = 0; }` | Slots = 0 | other code. No comment yet |
| sound/icepick/worldtrigger.cpp:146 GetAudioVolumeTriggers | X | four cases that do the same | one assignment, or the first three cases joined | both other code. A comment tells of the first volume's type, not of the equal cases |
| ai/boardercollide.cpp:38 checkOpponentCollisions (long) | X | `_AIrand();` for nothing | without it | not tried: it moves the random numbers on, so it has to stay. No comment yet |
| ai/control/railslidecontrol.cpp:213 turnOnRail (long) | R | both sides written out, 45 lines each | one version with a sign | both blocks are in retail. A comment tells how they differ |
| object/railmannode.cpp:248 cRollerNode::collide (long) | R | push out, damp, bounce: twice | one member | an inline for the first four lines, both halves as blocks, and without `offset`: all other code. No comment yet |
| render/ps2bezierman.cpp:324 drawQueued (long) | R | the second half is the first again with the levels of detail in front | one loop over all lists | both blocks are in retail. Commented |
| ui/overlayman.cpp:3923 setupNextShowoff (long) | X | `roster2`, the same roster fetched again | roster | without the call, and with roster set again: both other code. No comment yet |
| ui/replayoverlay.cpp:716 drawStateText (long) | X | setColour(white) overwritten at once, textExtent for nothing, x and y the same in both branches | without them | the first two: other code, no comment yet. x and y written into the calls: **same code**; set once in front: other code |
| main/application.cpp:133 cApplication::Init | U | func_0017BDF0, Unknown738 | func_0017BDF0 is empty and commented. Unknown738: "only cleared; nothing calls its getter func_0017C2A8" at the member | |
| sound/ssxSpeech.cpp:2942 SayHurt | N | line = 0x40 | a name for the one line a hurt rider has. kSpeechBump_Any has the same value, but it belongs to another event | |
| sound/speechevents.cpp:620, :641, util/courseresolve.cpp:153, util/debugmenu.cpp:266 (calls func_00187AD0), world/coursedata.cpp:939 | U | func_ names | cannot be known | |

Not at fault but free to change, tried with the same code: 242.25f in DrawString3D is 0.95f * 255.0f; addHit's -1.3888888f and 1.6666666f are
-1.0f / 0.72f and 1.0f / 0.6f.

Edge cases counted as natural: cPadRumble::addHit, cPlayer::getControlCmd (the ShoveSide block three times), scaleVerticesAfter8And6, IsPatchInt, UpdateSaveProgress
(asks DidErrorOccur twice), cFlagNode::render (its indentation is off), AddClearPacket (0x5510), setTrickPagePictures (30), DrawString3D, RenderParticleEmitter
(D_0 >> 3), StopJukeboxSong (stops the stream called AMBIENCE); long: startGrabSpin, CamPath::update, cFE3DStateCharacterModify::createNextState (-2, ~pad),
cFE3DWNameEntry::onInput (3 lines of sound, six times; a helper was tried: other code), onCreateScreen, resetOptions (Unknown1694, 1698, both only cleared),
cPS2GraphicsMan::Init, Fade, cHUDOverlay::updateOverlay (54, 19, 36).

### What the script of section 8 still finds

unknown 104 places (unchanged), func_ 67 (unchanged), half-named switch 56 (was 116), result unused 42, comment about the match 29, 8 lines twice 19,
`(array + i)->` 13, float with a name elsewhere 12, layer by number 7 (was 99); casts, buckets and DMA bits 0.

### Worth doing, in this order

1. The six changes above with the same code (w08, sp2, w15, n1, n2), and the x and y of drawStateText.
2. One line at each fixed oddity without a comment: the 7 above, and the "result unused" list (42 places, about a third are right as they are).
3. The 104 UnknownNN: where nothing reads the member, say so at its declaration.
4. The eight layers that are still a number: ui/overlayman.cpp:1291, 5011, 5101, 5819, 6088, ui/hudoverlay.cpp:914, main/lessonman.cpp:544,
   main/loadmodules.cpp:1037 (the 7 in case 0, beside two LOAD_LAYER_PANEL).
