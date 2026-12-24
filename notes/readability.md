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
