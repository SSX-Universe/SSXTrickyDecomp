# Shared headers that keep units from linking (w08, 2026-12-24, on main 5f67e96c)

A file's .rodata holds, in this order: the strings of header inlines, its own constants and strings, and the type names of the
classes it saw, in the REVERSE order of their declarations. A class writes its name only if it has no out-of-line virtual
function (a pure one doesn't count) and no `#pragma interface`. So retail's names show which headers a file included, and
in what order. Compared by script (~/tw/w08/.scratch/hdr.py, seq.py, grp.py, score.py): 196 game and library units with
a .rodata row; 51 have the same names in the same order.

## Per header

"Missing" and "extra": units of ours that lack the names, or have them where retail doesn't. A unit usually needs several rows.

| Header | Names | Retail | Missing | Extra | What is wrong | Fix |
|---|---|---|---|---|---|---|
| ai/aistatehandler.h | cSelectLessonHandler, cReplayEndRaceHandler | 45 | 43 | 0 | their first virtual is out of line, so only ai/aistate writes the names | wait for w15's and w04's work in ai/* |
| ai/aistatehandler.h + _Unknown/tu_00201B50.h | cBdrLoad, cAIStateHandler | 48 | 6 | 36 | ai/ai.h brings them into every unit, before ai/boarder.h's classes | w04's split. Retail has the four (cBdrLoad, cAIStateHandler, cSelectLessonHandler, cReplayEndRaceHandler) together nearly everywhere: one header |
| ai/boarderhandler.h | states, motions and controls | 74 | 20 | 27 | comes with ai/ai.h; retail includes it alone, before or after bx/appman.h | w04's split |
| object/objunknown346488.h, ai/boarder.h | cCourseResolve, cErrorMenu, SphereTreeBufCache; cBoarderCache | 111; 94 | 41; 34 | 17; 16 | always in this order in retail, the first three also without ai/boarder.h | mostly includes per unit; no fault in objunknown346488.h |
| main/memcard.h | cMemCard | 40 | 39 | 0 | done (5f916ef6): destructor in the class; main/loadscreens.h and fe/fe3dstates_options.h no longer include it | units that still lack it need the include |
| main/lessonman.h | cLessonStateHandler | 21 | 19 | 0 | done (431c3034): abstract, no `#pragma interface`. Retail has no vtable for the class: state 11 selects ExitHandler | units that still lack it need the include |
| bx/appman.h | cExecutionMan, cGameModule, cLoadModule, cAppMan | 104 | 10 | 22 | the classes are right; retail has them before OR after the riders' classes, so no rider header includes it | w04's split; ui/overlayman_callees.h includes it too |
| render/ps2graphicsman.h | cBezierMan, cLightMan_Generic, cPS2LightMan, tPS2DrawState | 22 to 24 | 17 to 23 | 0 | always these four together. render/ps2graphicsman has them between cGridMesh and cPS2GraphicsMan, so this header includes theirs. cLightMan_Generic is in render/lightman.h since 785ff818 (w07) | many units of ours include ps2graphicsman.h where retail's don't (ui/overlaycolours.h, ui/basiccolours.h, util/menu.h, ai/boarderhandler.h, fe/fe3dwgroup.h) |
| ui/uidef.h | cListOperator | 25 | 3 | 26 | done (0c1f5535, 42ab761c, 527fab9b): it came through _Unknown/tu_00196128.h and the 3D things' headers | fe/fe3dscene.h brings it with the operators |
| ui/uilistops.h, fe/fe3dstatebase.h | all cListFE3D* operators | 25 | 25 | 0 | done (b0774a82): the eleven stand in one fixed order everywhere, cFE3DScene behind them; Format, OnInput, GetExtent belong to cFE3DWGroup | include fe/fe3dscene.h |
| object/railmannode.h | cTexFlip | 19 | 8 | 25 | done (527fab9b): it came through fe/fe3danim.h | |
| fe/fe3dsound.h | cFE3DSoundBase | 18 | 18 | 0 | done (f72f56b6 join, 776af00c): its functions are in the class; fe/fe3dscene.h doesn't include it | include it where retail has the name |
| sound/bxaudio.h | cSoundManager, then the riders' group | - | - | - | done (9c905ba1): includes ai/boarderhandler.h behind the sound managers; 10 units closer to retail, none further away, the copies of every unit unchanged | order for the camera units: ai/motionstates.h, camera/camera.h, ai/boarder.h, sound/bxaudio.h. Don't add bxaudio.h to main/game.h, ai/boarder.h, main/gamedata.h, replay/replay.h or ui/overlaycolours.h (w04: tu_00157DA0, tu_00166840, tu_00168360 have none of these names) |
| sound/soundsys.h | cSoundManager | 77 | 25 | 3 | the class is right | includes |
| camera/camera.h | the CamScene group | 34 | 15 | 1 | the classes are right | includes |

## Strings

| String | Retail | Missing | From |
|---|---|---|---|
| "%d", "%d%s", "%f", "%f%s" | 21 | 18 | ui/resultsoverlay.h's setColumnText (w06, 436a86c1). Header is right now; the units need the include |
| "CircFIFOBuff" | 69 | 31, extra 12 | sound/asyncsys.h's cCircBuffer. Header is right; includes |
| "Script" | 21 | 15 | cScriptNode::startScript in object/scriptnode.h: retail has it behind scriptnode's initialiser (0x13D538). w07 makes the edit |

Not done here: what each unit's own include list must be. Several units' rows hold more than one file's names (a list that starts
again), so some of the "missing" ones are borders of .rodata, not headers: tu_00196990, tu_00178FA0, tu_0016E7F0, tu_00108378,
tu_00105BC0, main/loadmodules, ui/replayoverlay, ai/aiworld, ai/boarder, ai/boarderrender, ai/player, object/splinepathnode.

From w16 (ui/overlayman, ui/hudoverlay; b15f5212): the operators' order in retail is cListOperator, FindHashNameOp, DestroyOp, RenderOp,
RenderTextOp, UpdateOp, VisibleOp, OffsetOp. ui/uidef.h comes too early through _Unknown/tu_00196128.h.

## What is left at e8ffc872 (full gate passed)

Of 188 units with .rodata and an object, 64 have retail's exact list of type names.
- Missing: cCourseResolve 27, cErrorMenu 26, cMemCard 23, SphereTreeBufCache 22, cBoarderCache 21, "CircFIFOBuff" 20, "%d%s" and "%f%s" 19,
  cPS2LightMan 17, tPS2DrawState and cLightMan_Generic 16, cBezierMan 14, Cam* 10 to 13, cSoundManager 12, cLessonStateHandler and Script 11.
- Too many: cSelectLessonHandler, cAIStateHandler, cReplayEndRaceHandler 27, cBdrLoad 24, the motions and controls 16,
  cReplayRecordHeader 15, the app classes of bx/appman.h 13.
Next by use: which header brings the three state handlers and cBdrLoad into 24 to 27 units, then render/ps2graphicsman.h (the light and
Bezier managers). The others are mostly includes missing in the .cpp files.


## Where it stands at b84606d4 (w08-r3, on 92fa3e72; object checks only, NO full gate)

97 of 189 units have retail's exact list (64 at e8ffc872). Commits: b8148fa6, b7927136, d81f99eb, 7ea2bec1, 47ea51a8, b84606d4.
11 more have the right names in another order: ai/computer, object/railmannode, _Unknown/tu_0016E4C0, ui/hudoverlay, ui/overlayman, object/keyframeanim, _Unknown/tu_002307F0, util/bxps2memcard, _Unknown/tu_0025EC60, _Unknown/tu_00270328, _Unknown/tu_002AD250.
Units may hold more than one file's names; there a missing name can be a border of .rodata, not a header.

Names missing (in two or more units):

| Name | Units | Which |
|---|---|---|
| CircFIFOBuff | 16 | _Unknown/tu_001000B8, _Unknown/tu_00126FC0, _Unknown/tu_0016D990, _Unknown/tu_0017AD10, _Unknown/tu_00186268, _Unknown/tu_00196990, _Unknown/tu_00198810, render/bxps2tex, ui/mockupeditor, _Unknown/tu_001EA408, util/huffread, intersect/worldsphtree, fe/fe3dcharacter, fe/fe3danim, _Unknown/tu_0026FE50, ui/uidef |
| cMemCard | 16 | _Unknown/tu_00102FB0, _Unknown/tu_00108378, _Unknown/tu_00115100, ai/aiworld, ai/boarder, _Unknown/tu_00123FC8, ai/boarderrender, ai/player, _Unknown/tu_00154688, main/gamedata, replay/replay, _Unknown/tu_00198810, object/objnodes, object/splinepathnode, sound/bxaudio, main/loadmodules |
| %d%s, %f%s | 14 | _Unknown/tu_00106668, _Unknown/tu_00108378, ai/boarder, main/lessonman, _Unknown/tu_0014F608, _Unknown/tu_00154688, _Unknown/tu_001864F8, replay/replay, render/bxps2tex, render/lightman, main/memcard, _Unknown/tu_001EA408, main/loadmodules, _Unknown/tu_002AB860 |
| cLessonStateHandler | 10 | _Unknown/tu_001000B8, _Unknown/tu_00102FB0, _Unknown/tu_00105BC0, _Unknown/tu_00108378, _Unknown/tu_00123FC8, _Unknown/tu_00126FC0, object/scriptnode, main/gamedata, object/objnodes, sound/bxaudio |
| Script | 10 | _Unknown/tu_00108378, ai/aiworld, ai/player, bx/appman, render/bxps2tex, _Unknown/tu_001F8C98, _Unknown/tu_002008F8, sound/bxaudio, intersect/worldsphtree, fe/fe3danim |
| cTexFlip | 7 | _Unknown/tu_00108378, ai/ai, object/counternode, ai/player, main/game, object/objnodes, _Unknown/tu_002008F8 |
| cVideoPlayer | 7 | _Unknown/tu_001864F8, fe/fe3dscene, fe/fe3dstate, fe/fe3dstates_character, fe/fe3dstates_title, fe/fe3dstates_options, _Unknown/tu_002AB860 |
| cSoundManager | 6 | _Unknown/tu_001000B8, _Unknown/tu_00126FC0, _Unknown/tu_0016D990, _Unknown/tu_00196990, object/objnodes, fe/fe3danim |
| CamCamera, CamPath, CamAnimation, cOfflineObject and 1 more | 6 | main/gamedata, _Unknown/tu_00186BB0, _Unknown/tu_00196990, object/objnodes, sound/bxaudio, main/loadmodules |
| cSelectLessonHandler, cBdrLoad, cReplayEndRaceHandler, cAIStateHandler and 1 more | 3 | object/counternode, _Unknown/tu_00196990, _Unknown/tu_00198810 |
| cGameModule, cExecutionMan, cLoadModule, cAppMan | 3 | object/counternode, _Unknown/tu_0014F608, _Unknown/tu_00196990 |
| cFE3DIconEntry, cFE3DWTextEntry, cFE3DIconText, cFE3DTextIcon | 3 | main/loadmodules, fe/fe3dscene, fe/fe3dwidgets |
| cVideoLoadModule | 2 | _Unknown/tu_0017B748, _Unknown/tu_001864F8 |
| cFE3DSoundBase | 2 | main/loadmodules, fe/fe3danim |

Names too many (in two or more units):

| Name | Units | Which |
|---|---|---|
| CircFIFOBuff | 11 | ai/ai, _Unknown/tu_0017B748, main/game, _Unknown/tu_00186BB0, render/font, ui/replayoverlay, fe/fe3dscene, _Unknown/tu_00268940, fe/fe3dmenu, fe/fe3dstate, _Unknown/tu_002B51D8 |
| cExecutionMan, cGameModule, cLoadModule, cAppMan | 6 | _Unknown/tu_0016BCB0, _Unknown/tu_00186268, _Unknown/tu_001D50B0, sound/asyncsys, bx/asyncbigfile, _Unknown/tu_0026FE50 |
| cGroundMotionState, cLessonWaitControlState, cRailSlideControlState, cCruiseControl and 41 more | 4 | _Unknown/tu_00169E38, _Unknown/tu_0016BCB0, _Unknown/tu_002008F8, _Unknown/tu_00257DC0 |
| SphereTreeBufCache | 3 | _Unknown/tu_0016BCB0, _Unknown/tu_001D50B0, main/courseresolve_common |
| CamScene, CamPath, CamCamera | 3 | _Unknown/tu_0017B748, _Unknown/tu_001CAEF8, sound/streamsys |
| Script | 2 | ai/ai, fe/fe3dscene |
| cErrorMenu | 2 | _Unknown/tu_0016BCB0, main/courseresolve_common |
| cCourseResolve | 2 | _Unknown/tu_0016BCB0, _Unknown/tu_001859C0 |
| cBoarderCache | 2 | _Unknown/tu_0016BCB0, _Unknown/tu_00257DC0 |
| cTexFlip | 2 | _Unknown/tu_001D50B0, render/particleman |
| cFE3DStateOptionsItem | 2 | fe/fe3dstate, fe/fe3dstates_options |

## Correction and new finding, 2026-12-24 (after the names, base 263e1cfb)

1. The earlier check compared only WHICH names a unit has. .scratch/ord.py compares their order too; a linked unit (tu_0025EC60) had been swapped.
2. Most of the "missing" and "too many" strings above are not header errors but BORDERS of .rodata in config/us/ssxdvd.yaml. In one
   file the type names stand last, so what follows them is the next file's start. The border lies too late there by 0x8 to 0x60 bytes.
   Not changed: ssxdvd.yaml isn't mine. Rows whose tail has header strings of the next file (border now -> start of the next file):
   - _Unknown/tu_00108378 -> ai/ai: 0x265488 -> 0x265440 or a little later, tail ['%d', '%d%s', '%f', '%f%s', 'Script']
   - _Unknown/tu_0014F608 -> ai/player: 0x2700c0 -> 0x270098 or a little later, tail ['%d', '%d%s', '%f', '%f%s']
   - _Unknown/tu_0016DD68 -> _Unknown/tu_0016E4C0: 0x280ba8 -> 0x280b88 or a little later, tail ['CircFIFOBuff']
   - _Unknown/tu_0016E4C0 -> _Unknown/tu_0016E6B0: 0x281200 -> 0x2811e0 or a little later, tail ['CircFIFOBuff']
   - _Unknown/tu_0017AD10 -> _Unknown/tu_0017B748: 0x286998 -> 0x286978 or a little later, tail ['CircFIFOBuff']
   - bx/appman -> bx/bxobjnode: 0x287458 -> 0x287450 or a little later, tail ['Script'] LINKED:bx/bxobjnode
   - bx/bxobjnode -> main/game: 0x287748 -> 0x287700 or a little later, tail ['%d', '%d%s', '%f', '%f%s', 'Script'] LINKED:bx/bxobjnode
   - _Unknown/tu_00186268 -> _Unknown/tu_001864F8: 0x289558 -> 0x289548 or a little later, tail ['CircFIFOBuff']
   - _Unknown/tu_001864F8 -> _Unknown/tu_00186BB0: 0x289c60 -> 0x289c20 or a little later, tail ['CircFIFOBuff', '%d', '%d%s', '%f', '%f%s']
   - _Unknown/tu_00198810 -> render/font: 0x28d9e8 -> 0x28d9d8 or a little later, tail ['CircFIFOBuff']
   - render/bxps2tex -> object/objnodes: 0x291bf0 -> 0x291ba8 or a little later, tail ['CircFIFOBuff', 'Script', '%d', '%d%s', '%f']
   - render/lightman -> main/memcard: 0x292ef0 -> 0x292ec8 or a little later, tail ['%d', '%d%s', '%f', '%f%s']
   - main/memcard -> ui/mockupeditor: 0x2934e8 -> 0x2934b8 or a little later, tail ['%d', '%d%s', '%f', '%f%s']
   - _Unknown/tu_001EA408 -> ui/replayoverlay: 0x295010 -> 0x294fd0 or a little later, tail ['%d', '%d%s', '%f', '%f%s', 'CircFIFOBuff']
   - intersect/worldsphtree -> fe/fe3dscene: 0x2a9708 -> 0x2a96a8 or a little later, tail ['Script', 'CircFIFOBuff', 'f3txtNTRY', 'f3icnNTRY', 'f3icnTXTntry']
   - fe/fe3dcharacter -> _Unknown/tu_00268940: 0x2aad50 -> 0x2aad00 or a little later, tail ['CircFIFOBuff', 'f3txtNTRY', 'f3icnNTRY', 'f3icnTXTntry', 'f3txtICNntr']
   - _Unknown/tu_0026CF60 -> fe/fe3dmenu: 0x2add18 -> 0x2add08 or a little later, tail ['CircFIFOBuff'] LINKED:_Unknown/tu_0026CF60
   - _Unknown/tu_0026FE50 -> _Unknown/tu_00270328: 0x2ae910 -> 0x2ae8e8 or a little later, tail ['T/', 'CircFIFOBuff']
   - _Unknown/tu_00270328 -> fe/fe3dstate: 0x2af4e0 -> 0x2af4d0 or a little later, tail ['CircFIFOBuff']
   - _Unknown/tu_002AB860 -> ui/uidef: 0x2b68b0 -> 0x2b6888 or a little later, tail ['%d', '%d%s', '%f', '%f%s']
   - ui/uidef -> _Unknown/tu_002AD250: 0x2b6e00 -> 0x2b6d50 or a little later, tail ['T/', 'CircFIFOBuff', 'f3txtNTRY', 'f3icnNTRY', 'f3icnTXTntry']
   - _Unknown/tu_002AD250 -> fe/fe3dwidgets: 0x2b77d0 -> 0x2b7780 or a little later, tail ['CircFIFOBuff', 'f3txtNTRY', 'f3icnNTRY', 'f3icnTXTntry', 'f3txtICNntr']
   - fe/fe3dwidgets -> _Unknown/tu_002B51D8: 0x2b8fd8 -> 0x2b8f58 or a little later, tail ['ABCDEFGHIJKLMNOPQRSTUVWXYZ1234567890 !()de', 'CircFIFOBuff', 'f3txtNTRY', 'f3icnNTRY', 'f3icnTXTntry']
   "Names end" is where the last type name ends; a jump table or a constant of the next file can stand there too. Check each border
   with the references of the code before moving it.
3. ai/ai.h is out of ai/computer.h, ai/player.h, ai/aiworld.h, ai/boardspray.h, camera/camcontrol.h. object/objnodes.h still has it (w15).
