# Set 4: fixes to make while landing (from review; line numbers at the batch tips)

Order: w15 second batch (0806d7b..dda45a4; 496851f is on main), w09 (621cca4..5bfebf1), then w03, w04 (review pending).

## w15: no must-fix
snd2.h declares FILE_size(int) and FILESYS_opensync(int, ...), which clash with the `const char*` versions in
file_stubs.h/filesys_internal.h: correct snd2.h.

## w09: calls to renamed functions
On main already: func_002D4440 SNDMIDI_play (snd2.h:48, midisys.cpp:274); func_002D1570 SNDBANK_patchinfo (snd2.h:47,
musicsys.cpp:312); func_002CC1B0 BIG_count (snd2.h:58, speechsys.cpp:137); func_002CBDC0 BIG_locateentryz (snd2.h:59,
speechsys.cpp:140; main's signature (const void*, const char*, int, int*, int*)).
With w15's batch: func_002C7EC8/8D98/8E08/8E48 FILE_size, FILESYS_opensync/readsync/closesync (snd2.h:32-35,
musicsys.cpp:65-70); func_002C8068 FILE_loadz (snd2.h:55, speechsys.cpp:113,151); func_002C82F0 FILE_loadat (snd2.h:56,
musicsys.cpp:501); func_002CC0D8 BIG_locatez (snd2.h:57, speechsys.cpp:128); func_002C7E38 FILE_exists (speechsys.cpp:21,
streamsys.cpp:62); func_002C8668 FILE_loadbigheader (streamsys.cpp:64); func_002CC010 BIG_locateentry (streamsys.cpp:280,295).

Expected conflicts with main: w09 in bxaudio, crowdsys, musicsys, streamsys; w15 in hlafile, lessonman and several headers;
both in symbol_addrs.txt (symmerge.py) and configure.py. sndplayopts.h: w09's side wins over w10's.
Afterwards: tools/check_callees.py must report 0 unknown symbols, then the gate.

## w03 (621cca4..3683e34, then cherry-pick its review fixes 9fecffb and ab98244)
Names: libc__unoptimized_memset -> memset (string.h:17); LoadAnim -> func_00159738 (tu_00157DA0.cpp:542,556,559,
animbank.h:127); func_002CFD90 -> SORT_shell (ssort.h:11, gamedata.cpp:1208,1232).
Conflicts with set 3: string.h, ai.h, animbank.h, gamedata.h (set 3's const char* name fields plus w03's Unknown80),
tu_00157DA0, tu_0015F060, tu_00168720; keep w03's func_0016B650 body. boarderhandler.h:275 cBoarderUnknown7F0 can take its
RTTI name cWipeOutRecoverControl. After landing: split tu_0016BCB0 (SPLITS.md).

## w04 (land branch land/w04-review = eb8fba0: eb29e8e plus its three review fixes; not gated)
Names: func_002C8F50/8FC0 -> FILESYS_addbigsync/delbigsync (bigfile.h:11,13, appman.cpp:152-189); func_001DB9F0 ->
cLightMan::construct (appman.cpp:29,119); memset.
Conflicts with set 3: tu_0019C910, tu_001CAEF8, input.cpp, ps2pad.cpp (cPadCache::init against a constructor), bxps2tex.h,
ps2graphicsman.cpp/.h, courseresolve.cpp, menu.cpp. Between w03 and w04: tu_00157DA0, animbank.h, gamedata.h.
Also run check_jumptables.py on the merged tree.

## Before set 4: the library compiler series (tricky-flags, 292f0a1..e6d3089, plus the easy_targets  rule)
Lands by itself right after set 3, rebased and gated again. It has its own versions of SNDI_midigetseqindex, SNDBANKI_getppatch,
SNDI_cheapsqrt (af2aa94) and the filesys declarations D_00349D44/D_0034EEE4 as arrays (f0a5bbd): keep those when w15 and
w16 are merged. tSndU64 and iSNDdivu64 are in include/smath64.h now: w16's snd_internal.h will conflict. w16's
func_002DEFE8 body goes into snd/cmn/smath64.c, where it matches.

## w13 (68e165b..7a34047, then efbe577 jump table fixes; review running): after w14's next batch, which it depends on
0179b6e is w14's 74572a6 without the other bodies: keep w14's fe3dwidgets.cpp and tu_002B51D8.cpp. 6c86c05 is a trimmed
702f5cc: keep w12's fe3danim.cpp and fe3dstate.cpp. fe3dstatemcoverlay.h overlaps main's edits: int at 0x4A0 as on main;
w13 types 0x2C78-0x2C80 as widget pointers.

## With the library compiler series: the jump table checker and main's three wrong tables
914a4c9 (tools/check_jumptables.py), then fix main: func_00178330 (02033e8, w04), func_0029B5D0 and func_002763B0 (efbe577,
w13), case 27 of func_001C3BA8 (6a219c3, w07). func_001E91E8 should be right already with set 3 (b0b6403). Add the checker to tools/verify_change.sh, next to check_callees. It must report 0 wrong tables.

## w01 (5c0023d..050d023, reviewed): early in the set, before w03, because many units include ai/ai.h
func_001147F8 is a cPostAI method on main after set 3: keep w01's body. cAsyncBdrLoad comes from w08's _Unknown/tu_00201B50.h
(423658f holds that part of 9a6f30f). floatToInt (a0fa975) comes in with this batch: the other batches' picks drop out.

## w13, from the review (lines at 7a34047; file names in src/fe)
1. efbe577 with it (already with the checker series: it will drop out).
2. fe3dstates_options.h:17 has a stub cFEStateMCOverlay: drop it, keep main's #include "fe/fe3dstatemcoverlay.h".
3. func_00274EC0 (fe3dstates_title.cpp:112): keep main's body.
4. func_002763A8/func_002763A0 take (cFE3DWidget*), as w13 has them (func_0026E150 passes the menu's 0x140 in a1): use w13's
   in fe3dstatebase.h, character.h/.cpp, title.h and symbol_addrs; drop set 3's free functions (fe3dstate.cpp:609, :613).
5. cFE3DProgressBar 0x188/0x18C and getters (fe3dwidgets.h): set 3's cFE3DWidget* is right (slot 37 is called through 0x188).
6. getOptions (fe3dstates_options.h:130) duplicates set 3's member: use D_0032B390.getOptions().
Conflicts in 13 files. Keep set 3's tFE3DFont : cFont, extra bodies and cFE3DUnknown2759F0. Keep w13's header versions of
cFE3DWList and cFE3DStateVideo, the widget pointers at overlay 0x2C78-0x2C80, cFE3DStateOptionsItem 0x110 and
tFE3DStateOptionsEntry 0x8. The C-style cast at fe3dstatemcoverlay.cpp:233 is fixed in set 3.

## w14 (e23f847..c29a25c, reviewed), then w13: set 5
Not w14's own: 83cf51c d7bea27 93aaa30 d2dc491 d0f6e8c 8706439 170d203 ec60b21 cf3351c 9639d73 741abd3 718d607 33f8293 60e5e08
1b2462c. Style guide: add lines for math/matrix.h and the new vector.h operators.

## w01, from the review (lines at 050d023)
1. SILENT BREAK: w01's slot layout (boarderstate.h:16) is right, but main's tu_002307F0.cpp:1612, 1613, 1618, 1690 use the old
   members and merge without a conflict: Slots[..].Unknown00 -> Unknown10, Unknown0C -> Unknown1C (retail reads rider+0x50, +0x5C).
   Afterwards grep the whole tree for other users of Slots.
2. boarder.cpp:17, 517: func_0014D928(cLessonMan*, int) -> method func_0014D928__10cLessonMani, unless w01 has sent a commit.
3. Main's names: cPostAI::func_001147F8 (aistate.cpp:745-747, ai.h:751); cPathSys (ai.h:426-440; boarder.cpp:301-302
   TrackPaths/AIPaths); getPathPos (boarder.cpp:328, 468); func_0023D4C8(unsigned int) (ai.cpp:153); cUnknown1C8C38 (0x1C8C38).
4. bxaudio.h:213-217: main has these five as free functions taking cBXAudio*. Methods or free functions, one form: go by
   w09's batch, which owns the class. 0x234610 takes w01's extra int (retail sets $a2 to 0).
Conflicts in 21 files, among them ai.h, ai.cpp, aistate.cpp, boarder.cpp, boarderstate.h.

## w14, from the review (lines at c29a25c): SET 5, w14 then w13
1. SILENT: fe/fe3dwidgets.h:217, 219, 239-240 make the progress bar's Unknown188/18C and getters cFE3DThing*; main's cFE3DWidget*
   is right (func_002AE3C0 calls slot 37). No conflict shows: restore by hand, also fe3dwidgets.cpp:1697, 1713.
2. Text constructors take cFE3DWidget* parent: main's fe3dstates_character.cpp:171, 294, 518, 630 pass
   reinterpret_cast<int>(menu); pass menu. Drop the casts at 76 and 88.
3. Main's side: cUnknown337FE8::func_0014EEE8 (drop render/bxps2tex.h:14), tFE3DFont : cFont and the cFont text and
   func_0019D3F0 calls, func_00269C70(const char*), kPi, the in-place level check (drop iSPCH_BelowBankLevel, spchevnt.cpp:18).
4. w14's side: the SSX 3 speech names, func_002BBD68(UnkIdList*), func_001957D8 as a method, D_003D36F0/D_003D3700 as static tVec4F.
5. symbol_addrs.txt gets duplicate addresses (0x14EEE8, 0x1957D8, 0x19CF70, 0x19D0C0, 0x19D3F0 and others): one each, by 3 and 4.
6. tu_002B51D8.cpp:344: `int kind` is steering; use main's `switch (Unknown190)` (97.5%).
7. + and - lose the "memory" clobber: build from clean and check main's users for lost matches.
Style guide: lines for matrix.h and the new vector.h operators.

## SET 5 also: w15 third batch (dda45a4..e5fbadd, review running). eeasm.h: take w16's version (1a8278c), it has both sets.
Style guide: include/eeasm.h's macros ("EE instructions GCC never generates, SSX 3's rule").

## SET 5 also: w10 second batch, 1cd9b73..8badab1 exactly (gate PASS 3739 -> 3767, reviewed, fixes included). Nothing above 8badab1. sndplayopts.h: w09 side.

## SET 5 or 6: w02 first batch (0ab5967..16279fd on the old base, review running). w02 is rebasing onto 1cd9b73 itself: wait for its new range.
Style guide: EA::Math::fAbs next to floatToInt and fSqrt.

## w15 third batch, from the review (lines at e5fbadd): SET 5. w15 is sending one commit with its own fixes: take it too.
1. func_002CC938 is now MEM_clear, but main declares it at src/_Unknown/tu_002307F0.h:163 and calls it at tu_002307F0.cpp:172:
   include memfill.h, call MEM_clear, drop the old declaration.
2. MEM_move: one declaration (main's include/memmove.h:8, unsigned int size); check main's caller in ps2graphicsman.cpp.
3. Not looked at by the reviewer beyond the diff: cdvd.cpp, filesys.cpp, filedev.cpp, stream.cpp.

## w14: set 5 ends at c29a25c plus the fixes. 64ba083 (fe/fe3dwentry.h) and later commits come with w14 next batch.
w15's follow-up commits, in this order: 7aaa60b (volatile off SYNC_TRANSFER_OP's priority and handle), ddd7dd1 (MEM_fill, REAL__MEM_free and
func_002CE2C0 signatures; 3218 -> 3220, none lost), eb0475b (review fixes). Leave out d5ee775 (src/shape, not reviewed) and the picks of w16's
commits, except eeasm.h from 1a8278c. MEM_move takes `int size` (retail needs it): change main's include/memmove.h, check ps2graphicsman.

## w10 second batch, from the review
Add rows to doc/problematic_functions.md for the new partials (notes/w10.md: HUFF_pack, HUFF_decompress and the rest); line 234
still calls cWorldTriggerInstance::Update "not attempted". gamedata.h: keep w10's tAIUnknown3264/3294, w03's is less complete.
The code fixes are in (8badab1).

## CORRECTION, w15 third batch: land 7aaa60b, ddd7dd1, eb0475b, 06f7eb7 (volatile and EA names on SYNC_TRANSFER_OP, from the PSP debug info).

## w02 first batch: reviewed, no behaviour errors. Wait for w02's rebased range (fixes included).

## SET 6: w16 first batch (d6f5d75..1a3ee26, review running; b12b9d5 with 2ef2703). Needs the library compiler push first.

## SET 6 also: w09 second batch, 5bfebf1..12e0ed2 exactly (memset +48; last seven commits in a short review). Rebase after set 4 lands.
w16 is rebasing its batch onto 9059f13 with the review's fixes: wait for its new range. The "Hand-written asm" report status must NOT
land (w16's 345eff9 and the later changes to matching_report.py and progress.py): EA's asm functions become C with inline asm (bulletin 47).

## SET 6 also: w06 first batch, 1cd9b73..1d48e23 plus 0c5f917 (gate PASS 3739 -> 3808 at 1d48e23; reviewed, fixes in). tAIUnknown3264: w10's form wins (set 5).
w01's boarder.cpp `Unknown44C = 0`: the member is a float now (a2194d1); check that function.

## SET 7: w05 second batch (on 1cd9b73, 3739 -> 3766 by its own build; gate and range to come; take the whole branch). After w14 and w06 are on
main, tell w05: it then commits the cFont conversion (notes/w05_font.patch, +11 matches).

## SET 6 also: w10, 8badab1..d0d1d05 (tu_00149B00; gate PASS 3739 -> 3787 on 1cd9b73; small review to do)
func_0014A9F8 (tu_00149B00.cpp:280) repeats operator+='s asm: try  with vector.h's inline first; keep the asm out of the .cpp.

## SET 7 also: w07, 1cd9b73..162668c plus one fix commit to come (gate PASS 3739 -> 3802; reviewed). include/sort.h: w15 file wins.
Tell w07 when set 4 is on main (cAIUnknown730).

## w02 first batch: 9059f13..c16d630 exactly (gate PASS 3832 -> 3967; reviewed): FIRST in set 5.

## SET 7 also: w04 second batch, eb29e8e..74dd7bc (reviewed, no bugs; w04 rebases onto 1507af2 with five merge fixes, then lands; 3300298 and 3f75d46 together). Rebase after set 4 lands.

## SET 7 also: w01 second batch, 050d023..8753672 (nine own commits: ae664b2 5e1a265 6542dfe 512fa17 69b8070 1dacdbc 0bbcb07 5276c51
8753672; the rest are picks; review running). w01 rebases it after set 4 lands.

## SET 6 also: w11 second round, 9059f13..44f68ec (gate PASS 3832 -> 3882; review running). a2da0a6 is a pick of w14's b615552. w11 rebases onto 1507af2.

## Reviews finished 17:05: w01's second batch and w09's last seven commits

No behaviour errors in either. Both owners have their fix lists and include them in the rebase onto 1507af2; land the rebased ranges.
469c1ed (w09) is also in w01's batch, which needs it; the second to land drops it.

## RTTI (branch tricky-rtti, w10): approved by the Tricky manager with conditions (sent to w10). Own push, three gated commits.
Before pushing check: no ordinary function changed status or score; configure.py comment; flags table line; commit message says
"generated type info, not decomp progress"; self-check for two units claiming one address; MATCHING.md shows the count from the rule.

## w13: own batch up to 7a3f4fac (86ef51e..7a3f4fac not reviewed yet; efbe577..7a3f4fac not gated). Waits for w14's rebased range, then rebases.

## 17:15: ready or nearly ready, in this order after w02's stack

1. w07: 1507af2..48e9f4a2 (gate PASS on 1507af2, 4148 -> 4212). The matrix and vector operators overlap w14's: keep one copy.
2. w16: gate PASS 3832 -> 4021 on 9059f13 (..4b838eb); rebasing onto 1507af2; three new commits in review.
3. w11: reviewed, two fixes to come, rebasing. w04, w01, w09, w06: rebasing with their review fixes.
ui/hudoverlay moved from w05 to w13.
4. w01: 1507af2..8e6d7c47 (gate PASS, 4148 -> 4169, reviewed). Land AFTER w14: it carries w14's maths picks and vector.h fix f7ad7c7b, which
   then drop out. Expect conflicts with w03 in ai.h (cAIUnknown5820, cAIUnknown79C). Has w09's 469c1ed as bfaa87bf.

17:15: w07's range is fully reviewed. w16's three commits are reviewed: two small fixes (hi/lo clobbers, one partial comment) go into its rebased range.

## 17:20: main is 927d4855. Stack next, in this order, on land/batch-6

1. Wine fix: 9c7909ba (one commit, tools only, gated on 130216e9 with and without Wine).
2. w07: 1507af2..48e9f4a2 (+64).
3. w09: 130216e9..43791ea0 (+35, gated, reviewed). Has 469c1ed; w01's bfaa87bf is the same and drops out.
4. w06: 1507af2..0ee65e87 plus 21c5d7de (two member types) (+68, gated, reviewed; the last commit adapts to main, I read it: fine).
4b. w15: the whole range 1507af2..224f9904 (+133, gated at d7f58da1, reviewed, fixes in).
   handwritten_asm.tsv: add/add conflict with w16; keep w16's header and both sets of rows.
2b. w16: 130216e9..7ec8209d (+189, gated, reviewed, no conflicts): right after w07 if possible.
4c. w11: 1507af2..71401ff5 (+49, gated, reviewed). Has main's tu_00201B50 plus two declarations.
5. w14: 1507af2..b0dcae18 (+62, gated at 6350a7b6, reviewed, fixes in), then w01: 1507af2..8e6d7c47 (+21), then w16, w11, w04, w05, w10 as they come.
6. w08: b6e309e9..e1ebb66e (+32, reviewed twice, object build clean on e1ebb66e).
7. w05: 130216e9..92d7fbe0 (+38, gated, reviewed: notes/w05-review.md). Rebases itself after the sets above; main's w02 layouts win.

### Notes for stacking w14 (from its review)
- The maths headers only add; no existing signature or meaning differs. Keep main's EA::Math::fAbs (w14's branch lacks it).
- Drop main's local operator+= in fe3danim.cpp:89: ambiguous with the new member.
- spch.h renames six functions: speechsys.cpp and lib/spch move together. func_0019D6E0 becomes a cFont method: drop overlayman_callees.h:35.
- Conflicts: symbol_addrs, fe3danim.cpp, fe3dwidgets.cpp/.h, matrix.h, vector.h, font.cpp.

### After w06 and w14 are on main: two font commits, in this order
1. w11: cFont::text, centertext, righttext take the scale last (x, y, str, scale), all callers, compared over the whole project.
2. w05: int fonts become cFont* (notes/w05_font.patch), including cApplication 0x5C/0x60 and cScreenOverlay 0x4/0x8.

- LANDED 89d2fb52 (2026-12-23): 9c7909ba Wine fix, w07 up to 48e9f4a2, w16 up to 7ec8209d. 4,531 matching.

8. w12: 927d4855..70fa03b0 (+57, gated PASS on 927d4855; reviewed, fixes in). After w14 and w13 (its 68e165b should complete two func_002764A0). Land the
   whole range: only the tip compiles. Merges into 89d2fb52 without text conflicts; w13 picked w12's old tUnknown1F9E50, main has tOverlayRecord.
   Afterwards, w12 changes slot 28's message (func_0026CE30, func_0026CE58) to const tFE3DUnknown74* in its own commit, across w12, w13 and w14.

### Shared signature changes after w06 and w14 are on main (replaces the two-commit list above)
1. w11: cFont::text, centertext, righttext: scale last. 2. w05: flags after the size in func_001FC178 (__FPvffffi) and func_001FC728
(__FPvffffiff); unknownSlot11__9cFE3DIcon then matches. 3. w05: int fonts become cFont*. Each its own commit, all callers compared.
Text order confirmed by w06 over all units: 4221 -> 4223, nothing worse (unknownSlot11__20cFE3DWSingleLineText and cMenuItem::textRender match).
Ready diff for w11: /home/glitcher/tw/w06/.scratch/fontorder.diff, on a0aea21e; main/loadmodules's calls are not in it.

9. w03: 927d4855..45b7bb54 (+31, gated PASS on 927d4855; reviewed, fixes in). Contains first-batch picks and five of w14's maths commits: land after w14 and w01
   (ai.h conflicts). Changes overlayman, railmannode, aistate, tu_002307F0 for cAIUnknown5820's struct at 0x74.

10. w04: 89d2fb52..8f325572 (+64, 4531 -> 4595, gated PASS on 89d2fb52, reviewed before its rebase). First after the second push. Land the whole
   range: not every commit builds alone. Its 732bd880 is w03's commit. func_00183AE8 (95.0) comes back with the text order commit.

11. w13: 6350a7b6..5fcfb66d (+71, gated PASS on w14's 6350a7b6; review running). Directly after w14 (b0dcae18), before w12.
   Order of the third push: w04, w14, w13, w12, w01, w03.

- LANDED b6e309e9 (2026-12-23): w09 43791ea0, w06 0ee65e87 + 21c5d7de, w15 224f9904, w11 71401ff5, appText. 4,761 matching.

### Notes for stacking w13 and w12 (from w13's review)
w13 is reviewed: 6350a7b6..5fcfb66d plus one commit to come (vtable overrides, doc rows). Then w12: 927d4855..70fa03b0.
- w13 on main: main/lessonman.cpp calls func_001957D8 as a free function; it's a method of cUnknown195FF0 (w04 has the same). One symbol.
  func_0019D6E0 is a cFont method: drop overlayman_callees.h:35.
- w12 on w13: text conflicts in symbol_addrs, tu_00268940.h, tu_002AB860.cpp, tu_002B51D8.cpp, fe3danim.cpp, fe3dmenu.*, fe3dscene.h, fe3dstate.*,
  fe3dstatebase.h, fe3dstates_character.cpp, fe3dstates_options.cpp, fe3dwentry.h, fe3dwidgets.*, matrix.h, vector.h, font.cpp, uidef.h.
  - uidef.h: w13's inline bodies. fe3dmenu.h: w12's inline bodies (they raise three options partials and complete func_0029FB70).
  - fe3dwentry.h: both have unknownSlot36 now; keep one. cFE3DStateVideo: w12's two overrides.
  - func_0026DD60 and func_0026DF58: cListNode* in w13, cFE3DWidget* in w12. w12 owns the unit: take w12's unless w13's callers lose a match.
  - Drop w12's old symbols func_002AE098 and func_001957D8__FP...; a merge keeps both.
- tools/check_vtables.py (w10) finds overrides that got lost in a merge: run it on the finished stack.

12. w16 batch 2: bd4379e3..0a7ef998 (+58, gated PASS on bd4379e3, reviewed, fixes in). Last in the third push.
- 13. w14 batch 3: b0dcae18..a6f5154c (+7, needs a rebase onto the third push, then review and gate).

### Order from 18:10 on
Push A (gate 15): w04, w14, w13 up to 5fcfb66d.
Push B: w10's checkers bd4379e3..b7696c46, w12, w01, w03, w16 batch 2, w02's 30e23e45, w10's f838a41c (after w16's rows), w13's last commit, w08.
Then: w11's text order, w05's range and its two shared changes, w06's next range, RTTI (own push), the compiler switch to 991111b (own push; confirmed by the user on 2026-12-23).
- w06: 5fa07ac5..c08f4425 (+7, gated PASS on 5fa07ac5; replaces 3b26448e). Push B2.
- w05: 5fa07ac5..5c20ac07 (its range rebased, plus abe659c5 and the argument-order commit; +27, gated PASS on 5fa07ac5). Push B2.
- w12 batch 2: 70fa03b0..5154442c (+3, gated on 70fa03b0, not reviewed, rebase first). After push B.
- w08's tip changes: func_0013B758 takes w05's signature (const t4Vector&, const t3Vector&), because cAnimObjectNode overrides it.
- LANDED 5fa07ac5 (2026-12-23): w04 8f325572, w14 b0dcae18, w13 5fcfb66d. 4,950 matching. w16's 0a7ef998..f6e64c96 (huffman, gated on bd4379e3, not reviewed) joins push B; include/huff.h: keep both sets of declarations, w05's name for 0x00241E28.
- w15 batch 3: bd4379e3..5b8aa2eb (+51, gated PASS on bd4379e3, under review). After push B; shares snd headers with w16.
- Push B1 (being stacked on 5fa07ac5): w10's checkers, w12, tricky-stack, w01, w03, w16 up to f6e64c96, w13's 2c8a3020 if gated in time. Push B2: w02 30e23e45, w10 f838a41c, w08 e1ebb66e, w06 3b26448e, w05 afdbcaaf.
- w07: rebasing 20 commits (from 89d2fb52) onto 5fa07ac5, then review. w15 takes render/bxps2tex's rest from w07.
- w16: 3ac2649a on top of f6e64c96 (comment and dead code; gate running).
- render/font: w05 has all bodies (notes/w05_font.patch); lands with the cFont* conversion after w11's text order (66cf5e46) and w05's func_001FC178 commit (after afdbcaaf).
- Push B2 also: w03 b29feb16 (cPlayer into a header, on 45b7bb54), w09 a1e5f479 (cComputer into a header, on 5fa07ac5).
- _Unknown/tu_0016BCB0 and the single-function units 16DF00 to 177D98: w03 -> w04.
- w15 batch 3 (5b8aa2eb): NOT ready; SNDSYS_vectortoreal stores into the wrong slot, volatile on 1DA/2B2 comes off. New range on 5fa07ac5 to come.
- w13 2c8a3020: gated PASS on 5fa07ac5 (4,950 -> 4,950). Into push B1.
- w02: bd4379e3..462fd996 (two commits, gated PASS). Push B2.
- tools/check_addresses.py asked of the toolchain agent: resolved data addresses of matching functions against retail.
- w14 batch 3: 5fa07ac5..ace5ab89 (+7, gated PASS on 5fa07ac5). Push B2; w11 needs cFE3DProgressBar from it.
- w11 text order: 66cf5e46 (one commit on 5fa07ac5, gated PASS, 4,950 -> 4,953). LAST in push B2: every batch with the old argument order must have its callers changed then (they no longer compile).
- w06 takes intersect/worldline (from w11) and tu_00168720 (from w03).
- w04: 5fa07ac5..11342901 (+3, gated PASS on 5fa07ac5, read by the manager). Push B2. Push B1 waits for two tool fixes (match_rules.py from the toolchain agent, check_vtables.py from w10).
- w06's tip for push B2 is 5fa07ac5..893265a5 (names render/bxps2ds, gated PASS).
- Split pass: 1,819 functions (109,318 instructions) below 0x2C6000 are in bx/text_* asm gaps and not in the 6,893. An agent prepares units for them (~/tw/split, branch tricky-split, notes/split-pass.md). Own push, after the manager has seen the plan. New work for workers who are through.
- w15 batch 3: 5fa07ac5..c3333e8d (+51, gated PASS, review fixes in). Replaces 5b8aa2eb. Push B2.
- w13: 5fa07ac5..6d26a158 (2c8a3020 is in B1; two more commits, gated PASS, +0). Push B2.
- w02: 5fa07ac5..dd09edb5 (+25, gated PASS; the first two commits are the accepted vtable ones; the other three under review). Push B2, replaces bd4379e3..462fd996.
- w12-ai: 5fa07ac5..9e8c864d (one partial; contains w09's a1e5f479). After B2.
- w07: 5fa07ac5..77e93f45 (+15; gate fails on D_0 only, being fixed; under review; new tip to come). After push B2.
- w14-snow: a41c51b8 (headers; drop it, w01 and w07 bring the same lines) + 32eb81a6; lands after w01 and w07. func_0017DF00: 'float size' must go (partial 99.1%) unless a natural form matches.
- w02: dd09edb5 reviewed, code correct; one more commit coming (six rows, comments). Take w02's new tip for push B2.
- w09b: 5fa07ac5..3a4f13f0 (+12, gated PASS; contains a1e5f479; Unknown424 is an enum: casts needed where ints are assigned; Unknown108 float vs int in boarderstate.h with w01-w03).
- math/matrix.h getOffset(): w07's body wins over w14's (ace5ab89) where they meet (RenderModel matches only with w07's).
- w14-snow: 32eb81a6 is being amended (13/14, func_0017DF00 partial); wait for the new hash.
- w13-hud on 5c20ac07: func_001A4F70 (1,596 instructions) matches with func_0017CE38/0017CE70 returning void (own commit, agreed).
- w12: rider arrays, then one header commit for cAirMotion::resolve (95.3%), after B2. Front-end range being rebased onto 1cff606a.
- w06: func_00151250 at 99.4% on w06-player (on b29feb16), hash to come; after B2 cLessonRiderLink becomes cInput (own commit, w06).
- CORRECTION getOffset(): the form that stays is w08's (`t4Vector offset(Rows[3]); return offset;`), not w14's (`return Rows[3]`, loses RenderModel). After stacking w14, w07 or w08: check that RenderModel (0x1E1F70) and func_001C7E90 match.
- w07: 5fa07ac5..77e93f45 reviewed, can land once its follow-up commit is in (D_0, rows, getOffset). Overlaps: eight bxobjnode names with w02; operator*=(float) and transpose with w14 and w08.
- w14-snow: ace5ab89..11187d3e (a41c51b8 to drop + 11187d3e; gated PASS). After w01 and w07.
- w13-hud: 8e95d4de..0e6c2da9 (three commits: getValue(), void formatters, HUD; +2 incl. func_001A4F70; gated PASS on w05's 5c20ac07). After w05 in push B2.
- w07: 5fa07ac5..3ae34e86 (+17, reviewed, follow-up in, gated PASS). Push B2, before w14 and w08 (its getOffset stays); w14-snow 11187d3e can follow it.
- w02: FINAL 5fa07ac5..bd25be59 (+27, gated PASS). getMatrixPosition: keep w05s copy in tu_00198810.h if both. Then bd25be59..(tip to come): w16s roller 9d323cad + w02s 13E140, 13E8A8.
- w05: 5fa07ac5..b69a3588 (5c20ac07, then c855540a = w11's 66cf5e46 resolved, 40de8b42 cFont*, b69a3588 font 30/30; gated PASS, 4,992). Replaces w11's 66cf5e46 as a pick of its own. Conflicts with w13, w04, w02, w08: see w05's report (take w13's constructors with cFont*; w04's ai.h structure with cFont*).
- w11: 66cf5e46..b2b9d7ef (+20, gated PASS; under review; drop 276eca71 = w14s 142fe107). After w05s b69a3588.
- w14: boarderrender (update, func_001331A8 match) waits for w07, w08 (incl. render2), w01's f7ba0bf7.
- LANDED 101ec03f (2026-12-23 evening): push B1. 5,104 matching, 435 partial, 1,351 not started. Next: push B2 (possibly in two).
- w09: scriptnode (3021f01d, 6dd0f4cd, d7034c24) after w02 bd25be59 and w08 e1ebb66e are on main; title screen being rebased onto 101ec03f. Placement new: two versions (with and without throw()), util/courseresolve needs its own.
- w15: bxps2tex 77423c97, a5dc1aeb (+1; func_001C1F50 99.8%) being rebased onto w07s 3ae34e86; right behind w07. Then snd/cmn/sst, smidi, tu_002F44E0.
- w11: b2b9d7ef reviewed, correct; one fix commit coming (cFE3DState* types), then rebase onto main with w05s b69a3588. Merge notes: keep mains tu_0026CF60.cpp and __tf names; func_00246700 matches on main.
- Split pass, planned owners of notes/split-pass.md's ranges once the split is on main (each finishes the open batch first; 1,056 real functions, 103,504 instructions):
  1 w12 (has cAirMotion::resolve); 2 w09 (computer rider); 3 w01; 4 w14 (boarderrender); 5 w02; 6 w03; 7 w04 (views, cameras); 8 w05 (replay);
  9 w08 (particles, static emitter); 10 w10 (one unrolled pattern); 11 w07 (textures); 12 w11 (loading); 13 w15 (sound); 14 w16; 15 w06 (worldline); 16 w13 (front end).
- w13: 4831e2eb..b7cee476 (ui/uidef +2, gated PASS), behind the HUD. w13 now studies second copies of inline functions (not-started ones that our objects already contain).
- w08-render2: e1ebb66e..68037efb (+13, gated PASS on e1ebb66e, under review); after e1ebb66e is on main; drop 2fab17a5, getOffset() and picks aba79592 10d8fcaa 6d819670 10565253 353c0093. Then w14s boarderrender.
- w04: 11342901..46dbe16f (5 commits: push/pop fix, transpose, t3Matrix, func_0017F390; gated PASS). Second push, after w05 (keep w04's structure in tu_0017E0F8.cpp and ai.h, with cFont* and purge()).
- w14: 1b39e0e3 (vector.h, no memory clobber in operator*(float)), 1d61a642 (fe3dwidgets +3, 235 of 244), not gated yet.
- w06: b29feb16..915fece0 (func_00151250 99.8%, cInput declarations, func_0014B8A8 argument; gated PASS). After w03s b29feb16; keep w03s func_00153130 declaration.
- w07: 86ea0f06 on 3ae34e86 (LockFrameToTexture without bool; gated PASS, +0); behind 3ae34e86, needed by w14s boarderrender. Then w15s bxps2tex commits.
- w12 front end: 101ec03f..2e0f483b (+3, three new partials, gated PASS). Can go into the first or second push.
- w08-render2: 68037efb reviewed, correct; small fixes, then rebase onto the main with e1ebb66e and w07s 3ae34e86. Integrator: on merging w02s D_00346488 class, tu_00175450.cpp:917,938 on main need .Resolver.
- w05: 0f47b265 on b69a3588 (six list operators inline in ui/uilistops.h, +6, gated PASS). Range 8 started; w12 on range 1, w15 on range 13.
- w02: bd25be59..ef759b0f (4 commits, +2, gated PASS; holds w16's roller and w09's 3021f01d). bracket: keep w04's in math/eamath.h. Second push. Range 5 started.
- w06: w06-player 06446043 being rebased onto w03s cf00fd0e; w06-worldline (IntersectSubPatch 802 instr. matches, unit complete) in its gate. Then range 15. w03: b29feb16 is now c5f7d79d (on 101ec03f), tip cf00fd0e.
- w14: 11187d3e..141cfacd (3 commits, +4, gated PASS), second push. 1b39e0e3 is on w14-noclobber and lands with boarderrender. Slot 36 as t4Vector*: after the next two pushes.
- toolchain: tricky-addresses 101ec03f..e380ca88 (check_addresses.py in the gate, GP and tee fixes; gated PASS). Merge into the first push before its gate.
- w07: 86ea0f06..eb58415b (877fe368 fAbs, eb58415b light manager slots; +1, gated PASS). Take cLightMan and cPS2LightMan off vtables_known.tsv (check_vtables.py --write); render/lightman.h: keep both sets with w08. Range 11 started.
- ORDER CHANGED: first large push, second large push, then w10 (cAIUnknown730 -> cGame rename by script, __ti11cGameModule address, -frtti, count), then 991111b, then the split.
- w09: title screen 101ec03f..03340bd9 plus a rows commit to come (five partials 98.9-99.8%, gated PASS), second push, as a whole. func_002510F8 becomes EA::Math::fATan: other ranges that call the old name need the change.
- w13: w13-decl (honest inline declarations + five unit folds) lands AFTER the split, built on tricky-split 7e84d2f0. w05s range conflicts at e0d5e012 in render/font on 101ec03f: integrator settles it in the second push (cFont* wins).
- w09: title range is now 101ec03f..8487d183 (rows added), READY for the second push.
- w11: b2b9d7ef..5d52a0b7 (7 commits, +6, gated PASS); after the second push, rebased by w11. Range 12 started.
- w10: 5,104 -> 5,263 with type info and copies rule on 101ec03f (all 159 type info, no other function changed); rename_cgame.sh ready; rerun on the tip after the second push. Range 10 started.
- w08-render2: tip a96cd1a8 (68037efb.. five more commits, +45 on e1ebb66e, gated PASS, read). Rebased by w08 after the second push; lightman.h keep both sets with w07; func_0017D1C8__FR15cControllerNode: w04s version changes with it (splinepathnode.cpp:13, :245). Range 9 started.
- w16: db08043a on w02s ef759b0f (lesson ctor 99.7%, func_0014C2D0 99.9%, seven OnLoseState declarations gone: shrink vtables_known.tsv), b5473403 on 101ec03f (Unknown0C comment). Second push, after w02. Range 14 started.
- w06-player: a980ec5c..99f4961b (4 commits, 99.8% partial, gated PASS), needs w03's a980ec5c (101ec03f + 2, final). Replaces b29feb16..915fece0.
- w06-worldline: 5fa07ac5..9b9e5668 (2 commits, IntersectSubPatch matches). math/matrix3.h: t3Matrix gets constructors, and operator*(const t3Vector&) is also in w04's 26a18ad7: keep one. Watch functions using t3Matrix by value (w02's cRollerNode::updateMOI, w04's func_0017F390); if one drops, leave worldline out and tell me.
- w12: 8dba2ec5 (98 state callbacks as methods, ai/boardercmd.h with tControlCmd). Lands after w01s range with its fix for cGetupFromSitControls destructor AND the split; w09 builds on it. Its one lost match comes from w01s fae5e442.
- split: tricky-split-101e c844a4e8 (ed8ee65f gaps, c844a4e8 folds) gated PASS on 101ec03f: 5,104 -> 5,108 of 8,716 (74.08 -> 58.60%). Third commit: bx/appman first half becomes _Unknown/tu_0017B748, needs w04s 27b4d22b. Send the tip when its turn comes (rerun about 13 min).
- w03: 101ec03f..406dedc0 (10 commits, +7, gated PASS on 101ec03f) replaces b29feb16; second push, before w06-player (a980ec5c is inside). Holds the roster array w12 and w09 need.
- compiler switch: 859817062b75d83aa09d4bd81ae8b2ed17a8bce4 (branch tricky-cc991111b, on 101ec03f): 5,104 -> 5,133, 0 lost; with -frtti 5,284, type info unchanged (151/54). In the last rebase -frtti must go into unitflags of the cpp_991111b rule (the merge loses it silently). Before the push: tools/cc/ee-991111 and ee-991111b linked in all worktrees (worker_setup.sh); tell the manager that every other checkout needs both packages. Afterwards retry func_001601D0 and func_00160B20 (rest = 0 before the tests), all fAbs uses, w03s enums, w16s gn.py constant.
- w10: cgame-test (rename f9739806, flag faaf1f6a, copies 8e2aa5c6) dry run 5,104 -> 5,263. w10-range10 (tu_001F1520, 4 of 4, 7,642 instr.) in its gate; lands after the split. w10 also takes func_0015AEC0 and func_00167208 from range 6.
- split: scripts ~/tricky-workers/split_land.sh <tip> <branch>, split_third.sh. Third commit (bx/appman) fails the gate with DROP 51 7 (44 moved): NOT to land until the manager agrees to a rule by address in funcs_lost.py. Check the fold step if landed bodies are in folded units.
- manager AGREED: funcs_lost.py excuses matches moved to another unit, by address, printed as moved:, with a self-test (toolchain agent does it). Then the bx/appman cut may land. Tell the manager when the 991111b push is next.
- w01: 101ec03f..b610ee16 (14 commits, +9, gated PASS on 101ec03f): last in the second push if it merges without trouble, else right after it. w12s 8dba2ec5, w14s boarderrender and w09s range 2 need it. _$_20cGetupFromSitControl in ai/boarder: as adds 4 nops in its copy loop at some offsets, so it can drop without a code change (put earlier partials in a different size).
- w14: 141cfacd..5183bd6e (range 4 first part: tu_0012C0E8 19 match, 5 partial; +19, gated PASS); lands after w01s b610ee16 AND the split, dropping 569e1e7e af71eb2d b151e6f5 77c987fa. 7cc8b4ea and aa4a4428 could go earlier.
- w12: callbacks commit is now 0d40f957 (on w01s b610ee16 + interim split 8e393fb9), gated PASS; replaces 8dba2ec5. After w01 and the split.
- w10: range 10 is 7e2cafb5 (parent 28940219 drops), +4, gated PASS, after the split. fd65bc87 (check_vtables.py finds a table through a constructor in another unit) for the first push.
- w13: five folds proved on a test stack (5,359 -> 5,437, 0 lost, 154 copies with the rule). Order: split, w10s two commits, w05/w12/w09 ranges, then w13s. The copies rule needs the managers yes (asked). operator delete later, with two more folds.
- copies rule: manager AGREED with terms (own object writes it, inline by class, exact, one to one, proven border with evidence row per fold, none of a units copies count if the number differs from retails, own sentence and mark in MATCHING.md). w13 builds it.
- toolchain: 0ece33f8 (tricky-moved, on e380ca88): funcs_lost.py recognises moved matches by address; gated PASS, bx/appman cut passes. Lands with the split, before its third commit; add _vtcAppMan = 0x00386168 there.
- w08: be8dabfd on a96cd1a8: edcab052 (24 VU1 labels, w07s D_0 row goes), 495058b9 split files (drop), tu_001D50B0 23 of 23 with the vector.h scale commit (own commit, lands early, replaces w14s 1b39e0e3). 4830 on e1ebb66e.
- w15: 101ec03f..a7aeaecf (7 commits, drop 16e2f341): range 13 done, 316 matches, 3 partials, gated PASS. After the split.
- w16: collision trees 53c2eb27 on branch worktree-agent-w16-tree (range 14), uses w08s vector.h commit instead of 3b466212.
- w08: vector.h commit is 0a886cee (gated PASS on w08s line): FIRST in the second push. Later w08 hashes change (495058b9 c84ece4e be8dabfd rewritten).
- w04: 7131b7ff (worktree-agent-w04, on 46dbe16f, +4) and 13a5ead4 (w04-bcb0-land, one commit on w03s 406dedc0, tu_0016BCB0 13 of 13; a rows commit to come), both gated PASS. Second push if easy, else right after. tu_00167208.h: add/add conflict with w10-tables. Range 7 started.
- w07: eb58415b..29e4ae8a (range 11, 28 of 33 match, gated PASS, drop 3712297f); after the split. cAIUnknown72C now in tu_001FECC8.h (take w07s against w11). Then helps w01 with range 3.
- LANDED 94cdb561 (2026-12-23, 19:5x): first large push. 5,223 matching, 434 partial, 1,234 not started. handoff docs refresh (.scratch/handoff.patch) to go with the second push.
- try_991111b.sh is ready (bulletin 90); ~/tricky-cc991111b must stay until the switch has landed.
- w07: range 11 tip is now 5b79047e (load flags as one-bit fields, gated PASS). w02 makes a common base for w01, w07, w09: 94cdb561 + c0be0082 + one tquat in math/quat.h.
- w10: 50dc8ec4 (w10-tables, on w04s 13a5ead4; drop 492ddb4a): func_00167208 matches, func_0015AEC0 99.2% (991111b gives the same), gated PASS. After the split. Next asm-row check, then old batch, then part of range 6 with w03.
- w13: order = folds (five + tu_00293388 if proved) with declarations after the split; copies rule (counts 0 at first); then operator delete inline with tu_00114C00/tu_00149B00 folds once w01 and w02 finished their headers (then about 176 minus fe3dstate 35 copies). fe3dstate not counted until its start is proved.
- 94cdb561 APPROVED by the Tricky manager (own gate PASS). w10s asm-row check 646da8ad goes into the second push.
- split rerun order: 0ece33f8, (a), (b), (c) appman, then w13s folds on top of (c).
- w09: 949f86a2 (vector.h: +=, -=, *= without the clobber; +1, 0 lost, gated PASS): second push, only that commit.
- w03: 406dedc0..c55a4d8c (range 6, +79, 4 new partials, gated PASS, drop 50d028d3); after the split. Overlaps: w04-bcb0-land (tCourseOrder in _Unknown/tu_0016B9A0.h, func_001703B8/func_001730D8 methods), w10-tables (tu_0015ADA8.h/.cpp). w03 shares range 7 with w04.
- w02: f7a86a2c = common base (94cdb561 + w01s c0be0082 + one tquat). w12 rebases w12-states (range 1, old tip 4cf44008) onto it. w06: types commit c0bdee4b on db08043a (tIntersectInfo).
- w16: 8d468fdd goes into the SECOND push with db08043a (func_0013EDA8 clash with the new vector.h). Range 14 = db08043a..8d468fdd (drop 77f16ba3 3923dd63 7b0be301 62271268) after the split, NOT YET ACCEPTED: 3 inline asm in tu_00250428 without evidence rows, 35 gone names to compare by address, 3 checkers to run. w16 next: joined pieces of loadmodules, tu_0023B520, bxmemcard, bxps2memcard.
- w15: a7aeaecf..64dd7c9c ACCEPTED (range 16: +100, 4 partials, gated PASS; drop 97e61e12); after the split, on top of 101ec03f..a7aeaecf (drop 16e2f341). Overlaps: w14 func_002B7550/Deci2 class (tu_002B71D0.h), cFE3DWList constructor kind first. w15 now shares range 5 with w02.
- w12 range 1: 79 match, 12 partials (10 of them match with 991111b); link fails only through the interim splits boarderrender gap, fixed by w02s 9ba1207d; regate after the rebase. Later fold tu_00106548 into tu_00106500 (w12, on top of the split). w11: two lines for reloc_addrs.txt (func_00202B00) after its rebase; w16 branches from 5d52a0b7 for loadmodules.
- COMMON BASE (new plan): w02 rebuilds it on the second pushs tip = w01 range + one tquat + 87103af9 0e049ce4 91213d5e + w06 c0bdee4b; gate; then w12, then w09 on top; w01, w07, w15 use it too. Send the tip to w02 FIRST.
- w02: 9ba1207d (94cdb561 + w01 37bec63a + one tquat) gated PASS, 5,260, 0 lost, ACCEPTED; to be carried over to the second pushs tip with the floats commit (see COMMON BASE).
- w05: f1b3ae39 (GetDrawLayer int) accepted; range 8 total 5,123 -> 5,187, 0 lost; gate running, range to follow.
- w14: range 4 written (28 of 39 match, gated PASS to 095276f3), two improvements + gate to come. w12 now helps w01 (range 3 / ai/boarder).
- w16: range 14 ACCEPTED at e0972c82 (db08043a.., drop 77f16ba3 3923dd63 7b0be301 62271268, 8d468fdd already in the second push), real gain +90, 3 asm rows (fSin, fCos, fSinCos; mention to the user/manager); rerun check_vtables after the rebase.
- w09: range 2 on w12s 4cf44008 (worktree-agent-w09g, 4cf44008..c808aabc, WIP). With the second pushs tip w09 also needs: scriptnode 5c6cff36, cComputer ctor/dtor d7034c24, view accessors 242457bb. Drop list in notes/w09.md.
- w14: 5183bd6e..454f62ac (range 4: tu_0012C0E8 28/39, gated PASS; drop c3089956 97487655 993ae8f7 + four older copy commits, see its notes); after the split. func_002B5958 row to refresh (99.9).
- RIGHT AFTER THE SPLIT, before the ranges: w06s class merge cAIUnknownRefMan -> cCourseResolve_Common (81 symbols, scripts notes/w06_merge_refman.py then w06_ctor346488.py, +4 functions, trial 0 lost); bulletin for everyone to run the merge script.
- w13: folds + rule ACCEPTED, branch w13-fold (w13-stack-base..02b619f0, 14 commits, 5359->5443 on its stack; 1 copy counts now, 135 with operator delete later). After the split. SPLIT RERUN: stubs func_00200680, func_00262548, func_00262588, func_002625C8, fATan__Q22EA4Mathf must follow symbol_addrs.txt.
- w08: a96cd1a8..6279ce70 (w08-render2; drop 8e0a3229 8f97e528 a1db0a59; 0a886cee already in push 2), gated PASS, range 9 complete + fogman/lightman/tu_001CBDB8 pieces; after the split. tBoundBox to math/vector.h at its rebase.
- w05: 0f47b265..07f05293 (drop 1a2c08ae a42c4694; land only up to the tip, f1b3ae39 alone does not link), range 8, 4950->5190 on its base, gated PASS; after the split. restoreObject waits for w02 + w08.
- w11: 5d52a0b7..a6b5407d (range 12, gated PASS at c9b555e3; drop 85d3c6ff 43b6b384 bb853cf1 and yaml lines of a6cd26f0 if on main); after b2b9d7ef..5d52a0b7, after the split. Waiting list: reloc lines, func_00207F18 patch (needs 45a170de), rotation copies, cFont types, slot 10, cFE3DSound, tu_0025EDF0, func_00260278.
- w10: w10-camlook e7f62cd2 (one commit on w04s d1e25d01; tu_001722E8, 4 match, func_001722E8 matches with 991111b), gated PASS; after w04s range 7. Copied lines to drop: notes/w10.md.
- w14: 454f62ac..b5eae71d (fe3dwidgets, +2, gated PASS) after its range 4. WATCH: cFE3DIcon::func_002ADDB0 takes the icon LAST now; w13s call in fe/fe3dtextentry.h:30 must swap its arguments (compiles silently otherwise). fe3dwidgets.cpp conflicts with w05: keep w05s calls and w14s += form. w14 next: overlayman partials on a branch at 94cdb561.
- w07: range 3 part c0be0082..cc2b0875 (drop 9f7165c9 fb890ca3): 15 match, 4 partials (2 match with 991111b); needs w02s COMMON BASE, then rebase + func_00125088 + cAirPredictor rename + gate. Meanwhile ps2graphicsman partials on a branch at 94cdb561.
- w16: w16-load ff4371a9 on 5d52a0b7 (+3, drop 7ce7a664), after w11. w16-card e9025802 on 9f289b45 (+6, drop b755a5cd), could land right after the second push. Border: cBlockMan's constructor 0x23D148 -> bx/blockman, w16's own commit on top of the split with proof.
- w03: 53e1111e 0f4d50b8 6c9983bb (cameras tu_0016E8F0, on c55a4d8c; drop 53fa2482 77a3d138 63c5b5c2 5a1df8be b012e4a7), gated PASS; func_0016E900 (1154), func_001779B8, func_001777D0 match with 991111b. After range 6.
- w10: 29fe46fe replaces the earlier w10-camlook hash (being resolved against w04s final tip); 4bf97e7f (w10-trick, on 9f289b45, gated PASS) after the second push. w10 rehearses the type-info chain on 81699a27.
- w15: 53c2952e..402aa645 inclusive on 64dd7c9c (range 5 share, +23, drop 5ae1e319), gated PASS; after its range 16. cFE3DWList callers: w12 fe3dstate, w13 its files, w09 title, w14 options/title copies; old ctor goes last.
- FINAL CLEAN-UP, ask the user: notes/steering/ = matches that need a local only for order (w11 func_0024BBD0, func_0024A188; w12 cGateLaunch), together with notes/goto and floatToInt. w16: short-loop rule for lib/spch (6 matches) waits for a test with real compiler builds.
- w06: be8647e0..9f746237 (range 15, 5,033 on its base, gated PASS; drop be8647e0 58d681db; also a7: commits e7a1466a 56550943 a079ba2e are partly in push 2). After the split. RECHECK check_addresses (171 gp_rel with one offset on its branch) after the rebase.
- LANDED 517451c3 (2026-12-23, 20:5x): second large push. 5,382 matching, 440 partial, 1,069 not started. Follow-up: stale 95.4% comment above cRollerNode::update (98.8).
- w08: 12da7c66 090d39d9 (on 6279ce70; replayoverlay +5, gated PASS), after the split with its range.
- w16-ealib (worktree-agent-w16-ealib): spch source forms, not gated. 990721 for lib/spch: ASKED THE USER whether to download ee-gcc2.9-990721.tar.xz (2.2 MB, github.com/decompme/compilers).
- NOW: w10 type info on 517451c3; w02 common base on 517451c3.
- w13: 09027351..a26e7df5 on w13-fold (+10) + a correction commit to come (func_002A7FD8 back to a partial, setLevel void if possible). notes/steering also gets func_002764A0 and func_002A7FD8. w05 takes hudoverlay from w13-hud.
- w04: 13a5ead4..780ba3af (range 7 share, +90 with 5,104 as base, gated PASS; drop a4cf09c6 f3b053a1 3c4a5757 b6fb1baf b6a2f634); after the split, before w10-camlook and w03s camera commits.
- w12: w12-states tip 51e8cd1d (range 1 + aistate 39/39, aiworld 15/17, ai/boarder 156/171, aimanager.h); waits for w02s base; check the small-data message at its gate.
- w05: 07f05293..bc09ed0d (+9: 4 hand-written, HUD), gated PASS, after its range 8.
- 517451c3 APPROVED by the Tricky manager (own gate PASS). 990721: manager has no objection to a scratch test if the user allows the download; whole lib/spch only, 0 lost, extra evidence, check SSX 3s compiler.
- w16: SSX 3 lib/spch = SN 2.95.3 v1.14 (sq for ra, no tail calls; Tricky: sd, 5 tail calls), same 10 loops filled there too. Test traits for 990721: iSPCHBank_GetSampleTimeInQueue and iSPCH_ChooseSentence keep a second 0<n test; SPCH_AddEventV stores float arg registers. w16-ealib: 847e538b 6d0502e0 = 7 new matches, not gated; 4 more only with goto.
- 990721: USER SAID YES to the download (2026-12-23). In ~/tricky-cc-test/ee-990721 (sha256 of the archive ad2ea68a...5676b). w16 tests it over lib/spch; no switch without the user and the manager.
- REVIEW OF ALL WORKERS 21:05: no banned forms, authors and private text clean in all unreviewed commits. w11: a6b5407d..f895ade9 accepted (+3, gated PASS), now tu_001EA408 on 517451c3. w06 9e96040b: func_002576A8 matches (C with inline asm). Early-landing branches on main: w03-partials, w04-main, w05-title, w07-gfx, w08-objnode, w09h (follow-ups, gating), w12-partials, w14-overlayman, w16-ealib.
- 990721 TEST (w16, not re-run by me): lib/spch 81->92 of 103, 0 lost, own as + no tool; 10/10 loops; other groups lose heavily, so spch only. w16 prepares branch w16-spch-990721 on 517451c3 + gate. NOT APPROVED: needs the user AND the manager before any push. Ask w06 for func_002576A8s asm row before landing 9e96040b.
- 990721: MANAGER AGREES (spch only, own as, one commit, evidence doc, README + workflow table, gate 0 lost). USER STILL OPEN.
- w13: acb4fe38 3120f858 accepted (5,458, FAIL only for the two known type-info errors); a setLevel() correction commit to come (0029EE30, 0029F5F0 back to partials unless retail shows the return). Now fe3dstatemcoverlay, tu_0023B520, lightman on 517451c3.
- w01: b610ee16..43c420fd (range 3 share + ai/boarder below 0x11C000; drop 0ecd7a50 a6812820); waits for w02s base; 0 lost, link fails only for the old splits gap.
- w15: 402aa645..14427075 accepted (+16, gated PASS; drop 3769ea06; conflicts with w10s 4bf97e7f in tu_002307F0/bxaudio.h: w10s versions win). Now 0x13A758-0x13D680 on a local stack with ddf2970d + 5c6cff36 (DROP).
- w09: worktree-agent-w09h 517451c3..619f9e04 (+11) accepted for EARLY landing after w10s type info; a commit with the known-vtable row removed + doc rows + PASS gate to come.
- COMMON BASE READY: w02-base 8be37411 (18 commits on 517451c3, gated PASS per w02, 5,382->5,416; split-pass files 95519601 65969830 drop at the rebase). w01, w07, w09, w12, w15 told by w02. Order on it: w12 range 1, then w09 range 2; w01s 8 later commits.
- LANDED 46e1206c (2026-12-23 21:13): type info + cGame. 5,566 matching (184 type info), 478 partial (38 type info), 847 not started. NEXT: 991111b switch (tell the manager).
- w06: 9e96040b..3c68706a accepted (+2, gated PASS, both asm rows added), after range 15; reloc lines for func_00259330 to come. Compiler switch agent told to rebase onto 46e1206c.
- w04: w04-main 62c0c5b0 (+1, gated PASS on 517451c3) accepted for EARLY landing after the 991111b switch; func_00176F38 -> notes/steering. Now the type-info bases of the object node classes.
- w03: w03-partials 94cdb561..46af544c (+14, gated PASS on 94cdb561) accepted for EARLY landing once on main's tip; e8faafb1 func_001668A0 (range 6 complete, not gated).
- w09: worktree-agent-w09h 517451c3..e23af13a (8 commits) gated PASS, EARLY. At w15s landing: WorldSound, TurboUseCheck, cWorldTriggerInstance::Update take w15s version, func_0022C648 keeps func_00181D40. Integrator prepares land/early-1 on 46e1206c: w09 e23af13a, w04 62c0c5b0, then w03; gate after the 991111b switch.
- w10: camera commit 48ab46d0 (w10-camlook3) on w04s 780ba3af, gated PASS; replaces 29fe46fe; w03s tCamShotValue on top. w10-bases: all 38 type-info bases (private ...State bases etc.) in one commit, for after the switch; w04 takes the partials it opens.
- 990721 for lib/spch: USER SAID YES (2026-12-23, "Switch it"); manager agreed too. Push of its own after w16s full gate on main.
- land/early-1 prepared: 2ffc518a on 46e1206c in ~/tricky-land (w09 + w04, +12, 0 lost, object build only, NOT gated). Integrator (idle) needs: w03s rebased hash, and the switchs hash once on main; then rebase, reports, full gate.
- 46e1206c APPROVED by the manager. w10: check_addresses must place type-info symbols (820 -> ~4 not resolved), one section for the 38 partials. Switch push needs README install steps for ee-991111 and ee-991111b.
- w12: range 1 REBASED on the common base: 572dbb82 (12 commits on 8be37411), gated PASS, 5,517. EARLY: 7ed46237 on 517451c3 (+2, not gated). 0x102F50 operator*(t4Vector, float) is an inline copy now, no body in tu_001029D0.
- w08: w08-objnode 517451c3..a81d5eb1 (3 commits, +6, gated PASS) EARLY; bools 0x0C/0x54/0x3708 land together; conflict with a96cd1a8 later. func_00180B58 depends on D_00343050s name.
- w06: volatile allowed for SNDSTREAMREQUEST 08/20/24 (two threads, unfilled slot); SNDPACKETCHAN 0x23 refused -> notes/steering (3 functions). w06-partials on 46e1206c, hash to come.
- w09: e23af13a..55f35912 (+4, gated PASS) EARLY; take out 5 rows. Range 2 rebase onto 572dbb82 started.
- w05: w05-title 517451c3..67f69e6a (+3, gated PASS) EARLY; then func_001FF648 tRGB + mode enum on 46e1206c, hash to come (replaces it).
- w10-bases: +38 type info (35 of 38 partials + 3 copies), not resolved 906 -> 0, in its gate against 46e1206c; lands after the switch.
- Census: 79 real not-started functions on main (46 on queued branches, 11 drafts, 22 open: handed out in bulletin 99); partials 440: 47 with 991111b, 123 match on queued branches, 134 open changed, 136 open untouched.
- LANDED 2f177eb1 (2026-12-23): the 991111b switch. 5,601 matching, 0 lost. Packages copied to ~/SSXTrickyDecomp/tools/cc and linked in the worktrees. NEXT: w16 990721, land/early-1, split.
- w15: w15-counternode 517451c3..06168037: 06168037 (+12, gated PASS) after the split; DROP 98ae168d b723acb6 a62b2e03.
- RIDER STACK (one line): 8be37411 (w02) > 13c30d32 (w12, gated) > w01 (08f5c927 gated on 8be37411, being rebased onto 13c30d32; replaces b610ee16..43c420fd) > w02 cRigidBody commit > w09 range 2 > w12 cInput/cPadDevice merge + rider arrays (w12 has the merge now, not w06).
- land/early-1 cff3eb3a: 17 commits, +24, object build only; integrator told to rebase onto 2f177eb1 and gate.
- w13: w13-early 517451c3..3d66ea84 (+6, gated PASS) EARLY; w13-fold tip 4666f7ce.
- w10-bases f6abcc53 (883969c7 + 3f050a77; reports dropped), +38 type info, gated PASS on 46e1206c: into land/early-2 with w13 3d66ea84, w03, w05. Next w10: names commit bc335bcd on 2f177eb1.
- w06: w06-partials 46e1206c..d3637dec (+2, gated PASS): land/early-2. w06 now on untouched partials in _Unknown/object/bx/camera.
- 2f177eb1 APPROVED by the manager (own gate PASS, download steps tested).
- SPLIT first version 894bb7f4 on 2f177eb1 (link identical, gate running); owners rebase their ranges onto it now (bulletin 101).
- w02: cRigidBody commit 6b89e118 on 13c30d32 (gated PASS), w09 has it. Range 5 at 5fc4d2dc on 8be37411 (gated PASS, 5,416->5,492; drop 95519601 65969830 4eec37ba and its top cRigidBody commit at the rebase onto the rider stack).
- w07: gfx2 517451c3..6bb6a6a2 (+3, gated PASS): land/early-2 (1ca70cfe stays; drop w05s f1b3ae39 copy later). Range 3b 8be37411..50c04599 (13 commits, +13, gated PASS; replaces c0be0082..cc2b0875; drop b79a10d1 once w14s 85f4daab is in): on the rider stack after w01/w09. cAIUnknown57B0 = cAirPredictor.
- RIDER STACK gate note: MATCHING.md at 8be37411 still says 5,382, so compare by address, not by count.
- w05: w05-title2 46e1206c..ee36f808 (+5, gated PASS; replaces 67f69e6a): land/early-2. w05 rebases range 8 onto the split now.
- SPLIT coverage (agents script, on (a)): no gap; all game/EA code in units; 1,826 functions come in, 8,286 without SDK after; 5,597 match = 67.5% by arithmetic until measured. SDK 481 plain asm stays.
- w10: 9ad13f5d (names, known vtables 10 -> 3, gated PASS on 2f177eb1): land/early-2. w10 rebases range 10 + 4bf97e7f onto the split.
- w09: range 2 on the rider stack (13c30d32 > w01 e0cfb625 > 6b89e118 > 690b5180), gate running. With w06s range: 5 lines in tu_00259030.cpp take the enum values, diff ~/tw/w09/.scratch/hittype_w06.diff. Its matrix3.h/rigidbody.h lines are w02 range 5s, same text.
- w01: e0cfb625 on 13c30d32 (12 commits, gated PASS, 5,527). w01 moves the whole rider stack onto the split (first 517451c3..e0cfb625 onto 894bb7f4).
- ON THE SPLIT, order: w07-onsplit (c22fd8ba so far) > w11-onsplit (66cf5e46..f895ade9 as one range; the older 66cf5e46..b2b9d7ef was missing in this queue) > w16-load. w11 188b3216 (lens effects, no new match, gated PASS): early-3. land/early-1 = 23d408b6, gate running since 21:51 (5,601 -> 5,632 in the object build).
- SPLIT (a) cb65625f gated PASS on 2f177eb1: 5,687 matching / 448 / 2,582, 8,717 counted, 65.24%; (b), (c) running.
- LANDED 169f8ce0 (2026-12-23): lib/spch on 990721, 5,619 matching, 0 lost. NEXT: land/early-1 rebased onto it.
- FOLLOW-UP on 169f8ce0: iSPCH_GetPhraseBank has a one-use local (short invalid = -1), against the users rule; w16 fixes it or makes it a partial, pushed first.
- w06: w06-open 2f177eb1..1a1989b1 (+4 incl. ResolveDataHeader; gate running): early-3. FOR THE USER AT THE END: unread locals that retail stores (func_001783E8, cVideoStream::Update); goto: PATH_destroy, CString::func_002B99F8; steering func_00145E08, func_00240C78.
- w12: aa8aae2c (cInput/cPadDevice merge, gated PASS on 13c30d32) accepted; to be rebased onto w09s tip (after w07s 3b if ready), arrays on top.
- w09: range 2 tip 690b5180 on ecdd08dd (= 6b89e118) on e0cfb625, gated PASS, 5,527 -> 5,557. DROP dc1d9146 (split) and c11aa82c once w02 range 5 is in. 9 partials rows in notes/w09.md.
- w03: dd9bb4cf (46e1206c..dd9bb4cf, 4 commits, gated PASS, +15): land/early-2. e8faafb1 gated PASS, + 56efc0e9 (row, doc only): range 6 on the split. e6430cab (tCamShotValue on w10s 48ab46d0, gated PASS): after the camera; take camera.h tCamShot from it, tu_0016E8F0.cpp:183 then needs a tCamShotKind cast.
- w13: w13-next 0b169d63 (1 commit on 2f177eb1, gated PASS, +6): early-3, overlaps with w06-open (func_002B5958, cFE3DWList::unknownSlot44, PATH_event).
- w06: w06-open final 414a392c (gated PASS at 1a1989b1, +4; the last commit is doc only): early-3.
- ON THE SPLIT, ready: w10-onsplit 894bb7f4..75b93d02 (3 commits: range 10, tables, trick type; 5,696 -> 5,701, 0 lost, link OK, not fully gated). w15-speech goes on top of it. cBoarder belongs in a header that ai/boarder implements (type info order): w01 applies it on w01-onsplit.
- ON THE SPLIT, ready: w07-onsplit 894bb7f4..f7519d9c (range 11, 9 commits, 5,696 -> 5,731, 0 lost, link OK, checks run singly). w11-onsplit stands on it. w07s 3b goes onto w09s split version.
- land/early-1 1be058d4 (gated PASS, 5,650) NOT pushed: two steering forms in partials (cApplication::Init's dma pointer, cGame::func_00181638's do loop) go back; + w16 b3a7ebee (GetPhraseBank fix, gated PASS). Wait for the new hash. The rest of the diff is read and fine.
- SPLIT final form b8406d35 gated PASS on 2f177eb1 (same trees as 894bb7f4): 5,696 / 451 / 2,570 of 8,717 = 65.34%; without SDK 5,692 / 451 / 2,143 of 8,286 = 68.69%; not counted 485 (481 SDK, 4 crt0). Rebased by script (about 20 min) when early-1 and early-2 are on main.
- FOR THE USER AT THE END: iSPCH_PickPhraseSample matches with one variable used for index and sample (kept).
- w14: overlayman 38c8170e..4f5fc57f on 94cdb561 (244 of 277, +15), gate FAIL only on func_001AC678's unreferenced string at 0x38E338: gets a listed exception (doc/evidence/unreferenced_data.tsv, own commit, manager to review). Roster pointer to recheck. Then onto w10-onsplit 75b93d02 with 5183bd6e..454f62ac + b5eae71d.
- w07: range 3b = w07-range3c 690b5180..9c704ec3 (2 commits; drop 2fcd59be once w14s 85f4daab is in; object build 5,570, not gated): goes onto w09s split version.
- w12: merge rebased onto w09s 690b5180 = e12cd517, rider arrays on top, gate running. It also makes cAppMan's 0x58 (the language) an enum, own commit on main, for early-3.
- w06-onsplit 894bb7f4..f4a2f518 (range 15, 12 commits), object build running. On the final split: its caller of func_0017D1C8 passes *node (early-1 made it a reference); w09s HitType lines go to _Unknown/tu_00257DC0.h's users.
- w02: range 5 final = w02-range5 8be37411..fe99a928 (gated PASS, 5,416 -> 5,493). DROP 95519601 65969830 4eec37ba, 5fc4d2dc (keep its tu_0013D6C0 comment + the doc rows of cRollerNode's constructors). RIDER ORDER ON THE SPLIT: w01 > w09 > w02 range 5 > w07 3b > w12.
- w15: w15-partials 2f177eb1..bb637a6e (gated PASS, +6): early-3. w15-onsplit (speech, counternode, its other ranges) goes on w10-onsplit.
- w10: cBoarder into its own header, 04592961 on 75b93d02 (+3 __tf, __tf8cAIState falls 100 -> 47.9 on purpose): on w01-onsplit. 55 classes with type info in the wrong unit: notes/tf_units.txt, one pass after the ranges have landed.
- w07: w07-filter 169f8ce0..41a44aa3 (gated PASS, +1): early-3. Range 3b tip is now cc0e205c.
- land/early-1 corrected = eb2d480f on 169f8ce0, gate 23 running (5,650 expected).
- land/early-2: 7 steering forms go out (three matches less: func_0029BAA0 VenueSel, func_0015A330, func_00159D88). FOR THE USER AT THE END, own group: "matches with a named value that is used once" (those three and iSPCH_SentenceLength).
- ON THE SPLIT, ready: w11-onsplit f7519d9c..75b6eb80 (37 commits on w07-onsplit; 5,821 / 450; 0 lost, link OK; the gate's only FAIL is a vtable row that w10s 9ad13f5d removes). Options.Unknown1684 is an array now: check uses without an index in the other ranges. func_00207F18 waits for w08s 45a170de.
- w10: cBoarder commit is a1607c07 (replaces 04592961).
- ON THE SPLIT, ready: w08-onsplit 894bb7f4..1d02da4a (render, 26 commits incl. 15 older reviewed ones; 5,696 -> 5,774, 0 lost, link OK; land whole, single commits don't build). Drop d8e5a877 once early-1 is under it. Later: w08-globals (12 names), notes/rename_globals.py for D_00337C58.
- ON THE SPLIT: w03-onsplit 894bb7f4..cbf28f8c (range 6 without camera part and func_001668A0; 5,696 -> 5,771, 0 lost, link OK), full gate running.
- ON THE SPLIT, ready: w05-onsplit 894bb7f4..59dbfc5d (range 8, full gate PASS, 5,601 -> 5,895 against 2f177eb1, 0 lost). restoreObject waits for w08+w05 together.
- STACK of the ranges: w05 builds it on 894bb7f4, branch split-stack: w05, w08, w07, w11, w10, w03, then w06, w04, w15, w14 as they come; later moved onto the final split.
- LANDED eb2d480f (2026-12-23): land/early-1, 5,650 matching, 0 lost. NEXT: land/early-2, then the split.
- ON THE SPLIT, ready: w04-onsplit 894bb7f4..b869e601 (camera, menus; 5,778 matching, 0 lost, link OK). check_data still lists func_00105D80 (cSoundManager's type name): w04 tests pure virtuals in sound/soundsys.h. func_0017A290/179758/1797A8/17A2F8 wait for w12's merge. w10 48ab46d0, w03 e6430cab + 0f4d50b8 go on it.
- w03-onsplit cbf28f8c: full gate PASS.
- Pushing: use -c gc.auto=0 -c maintenance.auto=false with git.exe; its auto gc took over a minute on 2026-12-23.
- w16: w16-spch-rest 377ad7cf on 169f8ce0 (3 speech, 4 $gp, DTSENC_filterblock), gate running: early-3. w16-onsplit (tree, load, card) goes on w11-onsplit 75b6eb80.
- ON THE SPLIT: w01-onsplit 894bb7f4..a31a0f06 (bottom of the rider stack: w02 base, w12, w01, + w10's cBoarder header; 5,860 matching, link OK, lost only __tf8cAIState as decided; comparison against b8406d35's list asked). Next on it: w09, w02 range 5, w07 3b, w12 merge + arrays; w01 checks the final tip. The rider line goes on split-stack at the end.
- ON THE SPLIT, ready: w13-onsplit 894bb7f4..881c14bb (front end, 20 commits, 5,696 -> 5,780, 0 lost, link OK). split-stack order: w05 w08 w07 w11 w10 w03 w13 w04, then w10/w03 camera, w06, w15, w14, w16.
- w12: e1c0f3b2 (tLanguage, one commit on 169f8ce0, gated PASS, +2): early-3. Merge e12cd517 + arrays 2d6f1629 on 690b5180, gated PASS (5,563): last part of the rider line on the split, after w07s 3b; enum picked there as ea761023 (drop once early-3 is under it).
- SPLIT tested on land/early-2 (de38e48b): full gate PASS, 0 lost, 0 not resolved; test tip 5247c540. w10 does 8 missing base classes on top. land/early-2 is 703d2561 now, on eb2d480f. NOBODY runs git gc/prune in the shared repository.
- land/early-2: w03's cc7e71cc is in; SIX matches fewer by the one-use rule (func_0029BAA0 VenueSel, func_00159D88, func_0015A330, func_00159E80, func_00164398, func_001644E8), all in the user's group at the end. early-3 also takes `spacing` out of func_00297FA0 (partial, main). The split runs on early-2's hash while its gate runs (branch tricky-split-final).
- w07: w07-parts 169f8ce0..c95d02ce (gated PASS, +2); a commit follows that makes func_001C0DA8 a partial again (`bias`, user's group): early-3 with the new hash. It also makes notes/left.tsv (what's left after all ranges).
- ASKED THE USER 2026-12-23 22:35: allow named values used once when the match depends on them? Until answered: strict.
- RIDER LINE on the split: w01 a31a0f06 > w09 4aa39754 (5,860 -> 5,895, 0 lost, link OK) > w02 range 5 next. w09 also has the memory card overlay, 857220e3 on 169f8ce0 (+5): rebased onto eb2d480f and gated, then early-3.
- land/early-2 = 65297728 (20 commits on eb2d480f, 5,650 -> 5,710, gate 24 running). My source review: no steering forms found. The integrator rewords 228e880e's "DROP" title as branch land/early-2r with the same tree; push THAT hash once gate 24 passes and the trees are equal. early-3 also: w07-parts 169f8ce0..45174719, w09's memory card overlay.
- w16-spch-rest: b3a7ebee..b4c87815 (gated PASS, 5,627; NOT 377ad7cf), source read, OK: early-3. w16-onsplit is being built on w11's 793cd103.
- split-stack, new: w10-camsplit 403d39ce on w04's b869e601 (+5, link OK); w10-ctors 2a637ec4 on 75b93d02 (+3; still to be linked, cBlockMan border commit to come); w11 793cd103 (five more on 75b6eb80).
- split-stack: w14-onsplit 75b93d02..2ebe983b (18 commits, 5,701 -> 5,719, 0 lost, link OK, no full gate; build the tip only). 989f13a4 = exception list for check_data, own commit, manager reviews. LATER: w14's range 4 (914dad88 3d912a09 5183bd6e 1bebb1ec) once the stack has w08 and w01.
- notes/left.md (w07): after all ranges 141 functions of real code (29 KB), 357 partials, 604 compiler-made, 421 SDK. Ten older branches still to move, see there. w07 takes sound 0x2085E8-0x2278D0 (branch w07-sound).
- LANDED 819a350c (2026-12-23): land/early-2, 5,710 matching, 0 lost. NEXT: the final split on it, then split-stack and the rider line.
- split-stack: w08 1d02da4a..920fdcd3 (four more; 5,776, then 5,770). 920fdcd3 = six matches -> partials (named values used once), OWN commit, revert it if the user allows them. Group so far: 7 functions + w08's 6.
- early-3 goes on top of the final split (split_gate runs on 819a350c, branch tricky-split-final). w07 renames resetCurrent -> OPTS_Reset (allowed).
- left.md corrected: 86 functions of real code left (not 141), 1,113 not started in all. w07-sound goes on w11's 793cd103.
- early-3: w09's memory card overlay eb2d480f..c7883c24 (2 commits, gated PASS, 5,650 -> 5,655).
- split-stack: w10-ctors 75b93d02..71b7dad4 (+3, 0 lost, link OK, border of bx/blockman 0x23D148). Eight bases to come, on the final split.
- RIDER LINE, last part: w01-render-onsplit a31a0f06..33324248 (5,860 -> 5,865, 0 lost, link OK), goes on top after w09, w02, w07 3b, w12. update__14cBoarderRender waits for w08's range.
- split-stack: w15-onsplit 75b93d02..94a465cb (19 commits, 5,701 -> 6,167, 0 lost, link OK, no full gate; whole range at once).
- SPLIT-STACK a49cff6a (w05 + w08 + restoreObject, on 894bb7f4): full gate PASS, 5,974 (split alone: 5,696). Next in it: w08's last four, w07+w11, w10 (+ctors), w15, w14, w03 (2fba0878), w13, w04 + w10's camera, w06, w03's camera. It moves once, onto land/early-3's tip. w02's 70676cb0 is being gated.
- Named-value group: 7 + w08's 6 + w16's 3 (checkTriCollision, tAIUnknownRef80::func_00251390, cUnknown2514C0::func_002516A8) + w15's 2 (func_0022E5A8, func_00157268).
- USER DECIDED 2026-12-23: named values used once are ALLOWED if they pass the two-part test (bulletin 111). Owners bring theirs back on top of their ranges; early-2's six (func_0029BAA0, func_00159D88, func_0015A330, func_00159E80, func_00164398, func_001644E8) and w07's func_001C0DA8 come with early-3.
- RIDER LINE: w02 70676cb0 on 4aa39754 (5,895 -> 5,978, 0 lost, link OK). Drop ff6cddb1 once w16's sphere tree is under it, 68f63e82 once w14's 85f4daab is. Next w07's 3b, w12, w01's 33324248.
- split-stack: w04 is 54107d63 now (b869e601 + 968b04fa cSoundManager pure virtuals + 54107d63), 5,776, link OK; a check_data.py commit (type-name strings) and a restore commit follow.
- RIDER LINE: w01 joins it on branch w01-riders: 4aa39754, w02 70676cb0, w12, w07 3b, then w01's 33324248 + 8cbaf60b (func_00115100 99.5%). w09 tries two math/vector.h changes on 4aa39754 (constructor order, t4vect copy constructor), hashes to w01. Constant in a local, kept: `top` in func_00133940 (user's list).
- split-stack: w06-onsplit 894bb7f4..6a43cf50 (14 commits, 5,696 -> 5,750, 0 lost, link OK). Waiting: cWorldSphTree constructor (notes/w06-waiting/, needs w16's tree.h).
- split-stack: w08 920fdcd3..7d493e21 (named values back: 3 matches, +2 new; full check running).
- early-3: w07-parts is ff465d4c now (`bias` back, func_001C0DA8 matches). notes/left.md rerun: 43 functions of real code left, 356 partials, 1,057 not started in all (read from sources, not built; doubtful copies in left_inline.tsv). w07 takes tu_0025EDF0 after 3b.
- w10-bases8 e571b46b (one commit on 5247c540, 5,783 -> 5,788, 0 lost, link OK): goes directly on the final split, with early-3.
- LANDED 6151a407 (2026-12-23): THE SPLIT, 5,805 of 8,717, 0 lost. NEXT: land/early-3 (+ w10's bases e571b46b) on it, then split-stack and w01-riders.
- split-stack: w11 is b2ac30ba now (75b6eb80.., 8 commits, 5,828; drop 30129d0a and 8ba3f9f5 where w08's are in); one more commit to come (DoCancel, vtable row).
- split-stack, last range: w16-onsplit 793cd103..77b09e0f (5,829 -> 5,927, 0 lost, link OK; gate FAIL only for _vt$10cFirstLoad's row, already out on main); 0672812e on top (three named values back), wait for w16's word.
- early-3: w16-spch-rest's tip is 6d528f82 (UnpackStreamingShape, func_002C3540 match; object check only).
- split-stack: w15 94a465cb..c5c482ad (+1: func_0022E5A8 through sayLine; rows).
- w08-onsplit has c7237478 + one more on 7d493e21 (three partials match through inline getters, bulletin 114); full check to come.
- early-3: w03 04cb4849 (on 819a350c, gated PASS, 5,710 -> 5,715: five of six named-value matches back; func_00159D88 stays 97.0%).
- Manager APPROVED the split (819a350c..6151a407). Suggestion for later: count the 129 __builtin_delete copies and the static initialisers per unit like type info, and name the initialisers _GLOBAL_$I$... where the keyed function is known. Fits w13's planned commit on operator delete copies and w10's tf_units pass, after the ranges have landed.
- RIDER LINE: w12 70676cb0..4d675610 (4 commits, 5,978 -> 5,986, 0 lost, link OK). Missing now only w07's 3b. w01 has matched 0x11CAE8 and 0x119220 (hash to come).
- split-stack: w16-onsplit's final tip is 0672812e (793cd103.., 14 commits, 5,930, 0 lost, link OK).
- split-stack: w14 2ebe983b..4afc8273 (7 commits, 5,701 -> 5,724, 0 lost, link OK). Kept constant in a local: x in func_001AD628 (user's list). When the stack is on main's early-1: cPauseMenuOverlay's constructor and func_001A88F8 should match, rows out.
- RIDER LINE COMPLETE: w07 3b 70676cb0..f06eb5d4 (5,978 -> 5,994, 0 lost, link OK). w01 joins all on w01-riders. w07-coursedata stands on w06's 5a7a60d2 (6a43cf50.., not reported to me yet).
- RIDER LINE joined: w01-riders df7d53db (w09, w02, w12, w07, w01's three: 33324248, 8cbaf60b, 86b8999a = 0x119220 and 0x11CAE8 match); being built. w09's later commits (vector.h) go on top after it has passed.
- split-stack: w06 27e73284 (on a49cff6a, cOverlayMan's constructor, +1, link OK) and 5a7a60d2 (on 6a43cf50, func_00259030). w06 does overlayman's partials below 95% on w14's 4afc8273.
- split-stack: w15's tip is 8d58757e now (94a465cb.., 6,167 -> 6,174, 0 lost; link OK at 2e0764fb).
- FOR THE USER LIST AT THE END (kept): w15 one-line inline wrappers that only pass a call on: sayLine, sayEvent4C, sayTrickEvent, sayEvent2C (tu_0022E5A8, tu_002307F0). Retail does not end these functions with a tail call, which the wrapper explains; 60 to 96 percent without them.
- RIDER LINE: do NOT use df7d53db (double declaration, does not build); fix 01bf7a5c, func_00119220 is a 98.4 percent partial again; w01 sends the new tip with its result. 0x108378 = cAirMotion::resolve, done by w12 (99.8).
- split-stack: w10-math 30386d2e (on w16's 0672812e; fASin + fATan, 5,930 -> 5,932, 0 lost, link OK before a blank-line removal).
- split-stack: w03 range 6 = 37183539 (5 commits on 894bb7f4, full gate PASS, 5,696 -> 5,771, 0 lost); camera = 55a0d60d 191be9ac 013c7c4d on 403d39ce, after w06-onsplit, no passing gate of its own. Then e8faafb1 (func_001668A0). w03's list for after the ranges is in notes/w03.md.
- split-stack: w08's tip is 2e238b02 (920fdcd3.., 7 commits, 5,696 -> 5,778, 0 lost, six checks rc 0, link OK). Replaces 7d493e21/c7237478.
- After early-3: w12 128bb4cd (w12-partials-e3, on 56c3d3cb; PATHI_servicetask 99.92, PATH_event 99.27).
- Agreed: func_001FF648 takes its int last (FP13cAIUnknown72CRC4tRGBfffi); w12 commits it once w11's body and w09's caller are on one tip.
- w08: `character` in tu_00201B50 goes out, one commit on 2e238b02 to come.
- RIDER LINE: w09 4aa39754..1c3f0668 (4 commits, 5,895 -> 5,900, 0 lost, link OK) goes on top of w01-riders after its new tip has passed.
- split-stack later: w16-partials 0672812e..146756b6 (5 matches, check_func only; packetalloc in SNDDRV_initpacketbuffer under question: its result is never used). Wait for w16's final hash.
- early-3's final hash is cbd2823e (31 commits on 6151a407, 5,805 -> 5,848 in the object build), gate 25 running since 23:21; source diff read.
- RIDER LINE: w02 70676cb0..13c44482 (5 commits, 5,978 -> 5,981, 0 lost) goes on top of w01-riders with w09's 1c3f0668.
- After early-3: w13 tries cFE3DWidget::unknownSlot36 without `pos` (pointer to a member, was on main already).
- split-stack: w10-bxaudio b71d616e (on w15's 2e0764fb; func_00231C50 with `medal`), goes with w15's 8d58757e.
- WIND-DOWN started 23:25 (bulletin 115). early-3's gate 25 runs to its end and is pushed if PASS; split-stack and w01-riders stop at a clean, written-down point.
- RIDER LINE PASSED (objects, six checks, link; no full gate): w01-riders 93eaa7a3, 6,008 matching, 431 partial, only cAIState's type_info gone (accepted). To go on top at the restart: w09 1c3f0668, w02 13c44482, func_0011F3B8's parameters as (int, float) (w12). Return point: 93eaa7a3.
- STOPPED: w01 (93eaa7a3), w12 (4d675610 + 128bb4cd; agreed but not made: func_001FF648 int last, func_0011F3B8 (int, float)), w03 (37183539 + NEW fb941d23: 2 matches, 5,771 -> 5,773, no link/gate, w05 does not know it; camera 013c7c4d).
- STOPPED: w09 (1c3f0668; one conflict line in math/quat.h, resolution in notes/w09.md).
- STOPPED: w14 (w14-onsplit cf137625, comment only above 4afc8273; NEW w14-hud 74d69f65 on a49cff6a, object-checked in seven units only). BEFORE LANDING w14-hud: cHUDOverlay::func_001A88F8 matches with `run`, a reference to a member (99.55 without): banned form, so a partial with a row unless a plain form is found. Changes `bracket` in math/eamath.h (30be11ef): whole tree to compare.
- LANDED cbd2823e (2026-12-23, 23:28): land/early-3, 5,848 matching, 0 lost, gate 25 PASS. NEXT: split-stack complete + moved onto it, rider line on top, w12 128bb4cd, one full gate, push (user: "once all winded down push all work you have").
- STOPPED: w10. NEW w10-partials 2fab7961 (on 403d39ce): cCamControl's constructor goes in; func_001783E8 does NOT (array filled and never read, on the user's list): partial 92.3 with its row. w10-numplayers d23f58c5 (on w08's cce2e352), b71d616e after w15's tip, 30386d2e. __builtin_delete copies and tf_units: open, nobody has them.
- STOPPED: w04 (w04-onsplit 25f191d3, replaces 54107d63, 5,601 -> 5,780, 0 lost; take 852a8aa2 and 25f191d3 together; `roster`/`followed` = named addresses, see my ruling). WIP 400ffb3a (w04-screens-onsplit) is not for landing.
- STOPPED: w11 (37ad88ae, three commits on b2ac30ba, full gate PASS, 5,831).
- STOPPED: w16 (w16-partials 330df4ca, 3 commits on 0672812e, 5,930 -> 5,935, 0 lost, no link; accepted). FOR THE USER LIST AT THE END (kept): packetalloc in snd/ps2/snddrv: two of its four calls drop the returned pointer (98.3 without).
- w04 makes one commit more (three names out). fsck after w04's automatic repack: connectivity clean, nothing missing.
- STOPPED: w08 (w08-onsplit 32caaf70, 3 commits on 2e238b02, 5,778, 0 lost, link OK; accepted, replaces 2e238b02; w10's d23f58c5 stands on its cce2e352).
- STOPPED for good: w04 (w04-onsplit 6c39626a, three names out, 5,777 by count; w05 has it).
- STOPPED: w15 (w15-onsplit f8200ea5, 6,174 -> 6,178, 0 lost, link OK at f7058392). w10's b71d616e right after it.
- STOPPED: w13 (w13-onsplit 881c14bb + w13-open 34b16b9d, three commits, 5,783, 0 lost, link OK; w13-after-e3 c234f125 on cbd2823e: unknownSlot36 without `pos`, still matches). Don't land w13-open-full, w13-opdel-wip.
- ON cbd2823e first: w12 128bb4cd, w13 c234f125.
- STOPPED: w07 (w07-coursedata eb262f46 on 5a7a60d2; take only the top commit; no full build or link yet). func_0025F598: first loop without the pointer `packed`, 99.9 partial, version to notes/steering/. FOR THE USER LIST: the mesh cursor in two statements there (96.2 with one).
- STOPPED: w06 (w06-overlaypartials 5b204e42, one commit on w14's 4afc8273, 5,724 -> 5,726, link OK; plus 5a7a60d2 and 27e73284). All have reported but w02 (checked 23:32).
- STOPPED: w02 (77bf64f1, one commit on 13c44482, 5,981 -> 5,984, 0 lost, link OK). At landing: _vt$9cComputer$8cBoarder 9:00122E50 out of vtables_known.tsv; func_001383B0 take w09's lines and its row out. EVERY WORKER HAS REPORTED NOW; w05 and the integrator do the landing.
- RIDER LINE COMPLETE but for w02's 77bf64f1: land/riders 1ffe5a44 (11 commits on 93eaa7a3, 6,008 -> 6,016, 0 lost, link OK, cAirMotion::resolve matches). Then onto split-stack.
- Rider line: 3d17968a (6,019, replaces 1ffe5a44, w02 complete). Manager APPROVED cbd2823e. Clean-up list: floatBits in tu_001EA408 -> one shared definition in a header, in SSX 3s union form with its source (also in ps2graphicsman).
- SPLIT-STACK COMPLETE on 894bb7f4: d41e9d2e (branch split-stack-894), 7,043 matching, 409 partial, link OK, no gate. w05 moves it onto cbd2823e + c234f125; then the integrator: 128bb4cd + rider line 3d17968a, one full gate.
- STACK ON MAIN'S CODE: bc46a141 (on cbd2823e + c234f125), 7,189 matching, 282 partial, 0 lost, link OK, no gate. Integrator: 128bb4cd + rider line, trial join 7,507, then the full gate. w05 STOPPED. func_001FF648 is done.
- FINAL TIP 39b0d77c (land/final, 380 commits on cbd2823e, 7,508 in the object build), gate 26 running. My checks alongside; push only after PASS.
- My checks on 39b0d77c: ancestor, authors, no merges, no private data, no binary files, no goto/extern C/volatile tricks/register pins: clean. Only the gate is missing.
- CLEAN-UP LIST after the landing (not blocking): `animation = &Unknown46C0` used once or twice for the match in tu_00109308, tu_001000B8, tu_00102FB0 (second name for a member's address, bulletin 111): try a method of cAIUnknown46C0 (setHeading with the flag), otherwise partials. Same look at `data = D_0032B390` in tu_00106668.
- GATE 26 FAIL on 39b0d77c: (1) __tf8cAIState lost (rider line), (2) check_data.py false alarm in cAirMotion::resolve (type name behind a float table). Integrator fixes both, new tip + gate 27. NOT PUSHED.
- NEW FINAL TIP 2cbf5964 (d3c2bc19 = check_data.py fix, proved), gate 27 running; expected FAIL only for __tf8cAIState (main's match rested on cBoarder standing in the wrong unit). Asked the user whether to push with that one line.
- USER DECISION 2026-12-24: do NOT push with __tf8cAIState lost, fix it first. w10 called back for it (branch from 2cbf5964). Nothing goes to main until the gate is clean.
- Gate 27 on 2cbf5964: only __tf8cAIState (LOST) and its DROP; all else clean. w10 interim: the four odd type-info functions match when a function in the unit names ANOTHER state class in an expression without code (if (0) dynamic_cast<...>), so probably a compiled-out check; not committed (dead code). Looking for the real source in the state save/restore functions.
- USER 2026-12-24: keep going until cAIState is fixed then push. = go-ahead for the push once the gate is clean with cAIState matching. w10 has cTimerNodeState solved by correcting headers (commit to come) and stays on cAIState; dead code stays out.
- w10 cb97c361 (w10-tfaistate, on 2cbf5964): 7,508 -> 7,537, railmannode's 25 classes in one unit (yaml merge), missing bases, link OK; cAIState still open, w10 goes on (user: until fixed).
- w10 3f09533d (on cb97c361): cAIState + 3 others + cBoarderRender match, 7,542, 0 lost; cause: boarderhandler.h had a #pragma interface retail doesn't have. Goes on land/final, reports, gate 28, then push (user go-ahead given).
- FINAL HASH 52e02209 (7,542), gate 28 running; push after PASS.
- LANDED 52e02209 (2026-12-24): everything finished, 7,542 matching, 0 lost, gate 28 PASS. Nothing else is to be landed.
- Tricky manager APPROVED cbd2823e..52e02209 (own gate PASS). CLEAN-UP LIST: D_003BB900 -> kASinCoeff (SSX 3 name, bx/math3d.cpp); one eamath.h helper for the three equal asm statements in tu_00250428 (fSinCos, fSin, fCos) if it still matches, next to floatBits and unknownSlot36.
- 2026-12-24: the Tricky manager says the user asked it to run data + further functions and push itself. I do NOT push Tricky until it hands back. Told it: nothing finished is waiting; w08-globals 4ee52400 and WIPs exist here.
- 2026-12-24: the manager's worker does operator delete as an inline (include/gamedelete.h); w13-opdel-wip is superseded, keep the branch, don't land. notes/opdel_copies.py/.txt = retail's 129 copies by unit.
- 2026-12-24: the manager announced its push 52e02209..3f22144 (data split, inline operator delete in five fe units, four partials; 7,714 by its gate, not checked here). Rules from it: never move or delete an INCLUDE_RODATA line; each function C++ directly below its INCLUDE_ASM. Our worktrees and tricky-base are still on 52e02209: move them before any new work here.
- 2026-12-24: manager announces handoff of Tricky data+decomp back to me (user's wish by its account); full handoff message to come, no push before it. origin/main 02cbeaba. Workers start only on the user's own word.
- USER 2026-12-24: 'Yes, start 16' (after the manager's handoff arrives).
- Round 3 prepared: brief + open.py in round3/, w01-w16 on wNN-r3 at 02cbeaba (old branches kept), gate 29 on main running in ~/tricky-land (land/round3). Waiting for the manager handoff, then: fast-forward the worktrees, divide with open.py, start 16.
- Gate 29 on main 02cbeaba against 52e02209: 7,802, link OK; FAIL only for the manager's recorded losses (cBXAudio::func_00231398, five DTSENC functions by the stricter padding rule) and tu_002391D0 -> bxtree. ~/tricky-land has a full object build of it to copy from.
- HANDOFF received 2026-12-24: main 51c5796a, Tricky data+decomp and pushing are mine again; the manager reviews only when the owner asks.
- ROUND 3 STARTED 2026-12-24 on 51c5796a: 16 workers, tasks and ids in ~/tricky-workers/round3/. I merge in ~/tricky-land (land/round3), gate, push.
- 2026-12-24: the manager pushes once more (113 EA library units linked, approved by the owner by its account). I hold my pushes until it confirms with the hash; then tell w12, w13, w15, w16 and move the base.
- main 14b0829f (113 EA units linked). Pushing is mine again. tricky-base and land/round3 moved.
- USER 2026-12-24: naming passes are worth it. 4 naming workers n1-n4 write lists; I apply them with names/apply.py between two landings, high confidence and sourced only; DESC lists wait for the user.
- USER 2026-12-24: 'Yes, marked as ours' = descriptive names allowed in Tricky for functions (and data), marked descriptive in symbol_addrs.txt and with a comment.
- ROUND 3 BATCH 1 (2026-12-24): all branches with commits at 08:53 plus c37057ca. Taken out: 4162f010 and 3cd51f0f (copies of members / a pointer for the match only; patches in notes/steering/round3-batch1). NEAR THE LINE, for the user at the end: getPrizes + the guard around its loop (func_0024F520), getSphereTreeList/getPolyModelList, ZBufferRange asked twice, declarations split from their values in cFE3DStateDVDContent::func_00297178, the doubled palette test in SetNewTextureData, roll in splinepathnode, inferred enums (tRailSurface, tBoardNumber, tUnknown9C, tRecordList).
- getPrizes settled (w09): a second function, cUnlockedOverlay::func_001C0050, has the same shape; the guard is retail (0x24F62C). Off the near-the-line list.
- NEAR THE LINE, for the user at the end: tAIUnknownEntry::getRider (a4bfc88a): func_00168028 and func_00168180 (the same loop twice) match only with it, 96.6 without; func_00167EA0 in the same file reads the member directly (48.7 to 85.4 with the getter).
- NEXT BATCH so far: w10 fcc04645 (tVec4F, verified by w10), w04 a4bfc88a 9d13cac4, w01 35a35165 59ea4af2, w09 1c0d56f4 + the getPrizes move. Check DVDContent func_00297178 with fcc04645.
- Big lever (w10): a getter that returns a WHOLE RECORD BY VALUE (not pointer/reference) can change where the member offset is added. Settled RiderProfile::func_00285230 (26,424 bytes, 99.80 to match). Try it on other table/record reads.
- DVDContent func_00297178 (fc9bb8f9): stays NEAR THE LINE. No plain form matches, with fcc04645 too: 6 orders give 99.6-99.9 (y, x, scale 99.88). For the user at the end.
- w04 tip 9cb15fc7 ready for batch 2 (its own check: 7,811 alone, 0 lost, link OK). Ruled: func_00174238 1.0f as the divisor allowed (retail divides at run time); func_00176F38 roster pointer NOT allowed, to the steering list, with func_00173C18 and func_001783E8.
- NAMES (2026-12-24): n3 (141 high, 514 DESC) and n4 (111 high globals, 66 members, 187+169 DESC) done as lists. Open: UI class lineage cFE3D* = cUI* (118 rows; DESC if not proved), apply_members.py from n4. Apply after batch 2, with the workers told to --follow.
- w09 tip d43752e5 ready for batch 2 (getPrizes in main/loadmodules.h; its own full check PASS, 7,804 alone, 0 lost).
- NAMES: UI lineage cFE3D* = cUI* NOT proved (n3, vtables compared): those rows are DESC. n3 final: 24 high, 639 DESC, 164 slots. n3 is finished. n1 must drop C library names. w11 merges seven double declarations in src/fe.
- LANDED 86e134f6 (2026-12-24): round 3 batch 1, 7,848 matching, 0 lost, gate 31a+b PASS.
- NAMES 09:20: n1 188 SSX3 + 598 DESC so far, still going; apply.py has --desc/--record/--follow. DON'T APPLY before n1 reports its build of a renamed tree OK. Two traps found by the build: naming copies of inline functions loses matches in the count; naming a virtual whose body is written as func_X__Fv breaks check_vtables. n1 writes names/follow.sh for the workers. n2 61 SSX3 + 62 DESC (SSX 3 descriptive) + 348 DESC, told to firm up memory card and small graphics names.
- D_00343050 -> gpBXAudio (descriptive; w04: fits func_00180B58 and func_00180A10, PSP has gSSXAudio, gBXAudio breaks one). Goes in with the names, not before.
- gpBXAudio is a CANDIDATE only: n4 tests it with all globals renamed, TheAppMan too (see global_names.md).
- w07 tip 2a4cf628 read and accepted for batch 2 (7 commits after batch 1). NEAR THE LINE: vu0CalcSortZ without the m input. func_001CC190 screenFront and func_001CD040 unused matrix: partial, user list. w07 next: func_001C5C88, then half of ui/overlayman with w06.
- n2 finished: 62 SSX3, 79 SSX 3 (descriptive), 461 ours. I took out the 91 AddSpeechEvent<number> rows (names/n2-speech-numbers.txt): they only repeat the event number. If someone maps the event numbers to their lines later, that list is the start.
- Double declarations to merge: 1C90D0, 1C91C0 (tu_0017E0F8.cpp, snowfall.cpp); 1FC178 (overlayrecord.h, loadmodules.h, hudoverlay.cpp); 1FC728 (overlayman_callees.h, loadmodules.h, fe3dwidgets.cpp); 2408C8 (dmautil.h, bxps2tex.h); 240A98, 240C78 (dmautil.h, courseresolve_ps2.h).
- BATCH 2, WATCH: getPrizes can end up twice (loadmodules.h from w09 d43752e5, and loadmodules.cpp from batch 1); keep the header only (w07 fixed it in 0db4c207). After the join, compile everything once before the gate. w07 func_001C5C88 91.2 -> 93.1 (95c42a36).
- w05 tip cc604591 read and accepted for batch 2 (its gate against 51c5796a PASS, 7,809 alone). func_001A88F8 run stays out (user list). w05 next: snd/cmn/sst + spktplay, shared with w13.
- NAMES: n1 has follow.sh and refused.tsv (66). getPicture -> getOverlayPicture (1C0020), getID -> getTrickID (2ACF48) fixed in the lists. NOT adopting n1s check_vtables change: names like gainFocus are shared by many addresses, so comparing by name could hide a wrong slot; the 22 rows wait.
- w12 tip ecdee586 read and accepted for batch 2 (renames checked by address: 50 entries, none moved; one is only older than main, boardspray 00130960, keep mains b). w12 idle; after batch 2 it could merge the 44 double declarations in names/refused.tsv. ASKED THE USER about goto (19 versions in notes/goto).
- BATCH 2 joined 2026-12-24: ~/tricky-land 800e977d, all of w01-w16 (tips in round3/batch2.txt plus w16 b220526c, w13 1180d1da, w14 92bb6d1a). Gate 32 a/b running. w03's type change is not in it.
- NEAR THE LINE, new: cSaveOverlay::func_001D3AA0 (`step`, `x`, `y` reused for two meanings; w06 is testing separate names); func_00207198's four one-use setters (setChild, setTargets, setJoints, setPose); setShadowModel in func_00201138 (99.96 without).
- volatile list for the user: SNDSYSI_timerservice (two members), CDeci2CopyDataDriver__DeciHandler (Unknown08; its five neighbours are volatile already).
- w11 finished (226d51af), idle. fe/fe3dstate.cpp:37 still declares func_0026CE08 itself (w09).
- w08 final (f1aee372, own gate PASS): in batch 2. Helpers of 5b96eacc, 5ad4d8e1, 4698b7b6 stay under item 57 (folding costs the match, retail's address order shows a method or reference); all on the near-the-line list. `model` set again in func_00207C30 is fine: first the model at 0, then the one at index. After batch 2: Rows[3].Quad -> setOffset.
- w10 LEAD: realmem.h, operator new/new[] written out instead of through gameAlloc: func_002719C0 93.5 -> 99.2, a match in scratch with func_002ACB70. Whole-tree measurement running; w10 owns the header (bulletin 125c). Commit only if no match is lost.
- GATE 32a on 800e977d: FAIL, one lost (cGame::func_00181DD0, int parameter against the new bool member). Fixed (3b8f33fd; w04 has the same fix in e8534fcf, 0 lost by address). Gate 33 next. keyframeanim's __tf15cAnimFrameState has no row (19.6%, compiler type info): w14.
- w04 final (e8534fcf). NEAR THE LINE: runOneModule in RunModule (26% without; SSX 3 has it as mainLoop), open() in cApplication::Init (93% without). cGame::Init's sub-struct at 0x1650 stays out.
- BATCH 3 opens with w03 2d8e98d1 (types 47db2f17 + 8 matches; its own numbers 7848 -> 7856, 0 lost). WATCH func_0012FEF0: matched by w02 in batch 2, 93.3 with w03 types. Unread.
- w03 2d8e98d1 read and accepted (types, 9edaecad, 83711187, 2d8e98d1). New one-use getters with numbers: getNumSkeletons (93.9 without), getUnknown420 (97.8 without). tUnknown1DC joins the inferred enums on the user list. Waiting for its merge with batch 2.
- NAMES: test build of all eight lists on 14b0829f PASSES (2,392 rows, 2,091 names, nothing gained or lost, link OK). 137 rows newer than that. Order now: batch 2 -> base-class bodies (n1, patch) -> final lists -> full check -> push; then follow.sh on the worker branches.
- w09 final (fbe77dc3, own gate PASS 7853 on 86e134f6): tip after 509ce4fe goes to batch 3. 509ce4fe stays. w09 idle.
- w06 final (79a01451, own gate PASS at 16c49df3): batch 3. func_001D3AA0 stays, near the line (one variable per value: step 99.5, y 99.6, x 96.8; retail shares f26/f24/f25). Local `roster` in PopFinish and NextRace func_001C0058: near the line too (used throughout). STEERING, kept out: func_001B1278, func_001B0BB8, func_001B16F0 (pointer used once or twice). w06 idle.
- w10 5bfed66a (realmem.h alone, 0 lost, 0 down, only func_002719C0 93.5 -> 99.2): batch 3; the match follows on batch 2.
- w03: func_0012FEF0 and the types both hold once Part1C20::Unknown0000 is a bool (in its merge for batch 3). STEERING, kept out: func_001601D0, func_00160B20 (angle minus a variable that is 0).
- w05: SNDPACKETCHAN::Unknown23 volatile APPROVED (shared by game and sound thread, shown by call chains; neighbours volatile in the PSP info; 3 matches, batch 3). OPEN: SNDSTREAMREQUEST Unknown08/20/24 are volatile for a reason that is wrong (SNDSTRMI_service is on the game thread); w05 checks each. List all of these for the user with the other volatile ones. n1: members commit before the names; 16 onShow/gainFocus rows held back.
- CDeci2 Unknown08 volatile: NOT allowed (only the handler uses it, so it is not shared); on the user list with its version in notes/steering. Test for volatile in the library: both sides shown by call chains. w11 idle. w10 next: cFE3DWSingleLineText::Unknown114 to bool, on batch 2 (w11 agrees).
- n4 done: apply_members.py works (231 of 235 members, 147 of 164 slots; the renamed copy must compile the same). Globals: 0 lost, two partials 0.2 lower. gpBXAudio only together with the 25 refused global rows, or func_00180A10 is lost. Final names build = n1: three commits. 21 comments still say old member names (clean-up).
- LANDED b3d1fed0 (2026-12-24): round 3 batch 2, 7,913 matching, 169 partial, 635 not started, 0 lost, gate 33a+b PASS.
- BATCH 3: w07 fbcfd12f (8029756f three bools in cFE3DThing + five parameters, fbcfd12f PointDistribution, 9f2e2598 func_001B81B8 to 96.5); 7,914 on batch 2, 0 lost by address; own link still to run.
- BATCH 3: w03 FINAL d4bb3d87 (7,919 on batch 2, 0 lost, link OK; six new, the other two of its eight were in batch 2). w03 idle. Later: D_003352C0 as tRiderId (tu_0016BCB0, fe3dstates_character.h), tHiScoreRecord::Unknown04 as the record-list enum, a row for __tf15cAnimFrameState (w14).
- w15 eab24287 accepted for batch 3 (170 units linked: 57 game, 113 library; tools/asm_keep.py with config/linked_asm_funcs.txt). Pilot: tu_00105A60, tu_00168720, tu_001864F8 of the 75 units whose functions after the static initialiser were inline (notes/r3-w15-inline-order.txt); then spread over idle workers. USER LIST: 12 hand-written copies in ai/player and ai/boarderrender (removing costs 12 counted matches).
- BATCH 3: w10 0ce443fc (5bfed66a, 14bd4cd2, 0ce443fc; 7,914 on batch 2, PASS, link OK). One earlier run of it was killed (137): watch memory.
- BATCH 3: w01 1ca73e13 (7,914 on batch 2, PASS). func_0012AE18 STEERING, kept out (always-true test; user list, SSX 3 has a tuning constant there). func_00118F10: getters allowed under item 57, w01 tidies the second call. w01: enum for Unknown428 after the names. Two compiles killed with 137 (w01, w10), cause unknown, memory is fine.
- NAMES: names-r3 e4ad4ca3 (7254e278 bodies, b59cf77b 2,234 names, e4ad4ca3 231 members + 141 slots) reviewed, gate 34 running on it. Then push as its own step, workers run names/follow.sh 7254e278..e4ad4ca3. 57 + 27 rows held back. After it: wrap lines over 130 characters (210, 168 before).
- BATCH 3: w02 ac926349 (cBoarderRender::update, cLessonMan constructor; func_0012C4D0 reverted), w04 ffc8312d (func_00177078; one-use hasFinished 98.2, isReplayIdle 99.0: near the line; five bools). w02, w04, n1, n4 idle.
- USER 2026-12-24: goto KEEP BANNED ("we know it shouldnt have used those"). Bulletin 127. Closed, don't ask again.
- BATCH 3: w07 268e3969 (7,914 on batch 2, PASS; `format` allowed). func_001C0050 of cSelectNextVenueOverlay (walking pointer) stays out, user list. w14 (tip 2ca9c519, 14 folds by its count, on the old base), w16 0153da87 (76360bf9, c80eb1ed, 0153da87). Conflicts w14/w16: w16's addresses, w14's unit names. Folds: 238AF0+238DD0 yes, 26FE50+270038 yes, 1864F8+186AB0 and 260B18+260FE0+261030 no (no evidence). USER LIST: camera merges, tu_0017E0F8+tu_00181AD0 = main/game, ai/player's start.
- BATCH 3: w01 tip is 8410d5c8 now (func_00118F10 matches, 7,915 on batch 2, PASS): retail makes both lookup calls itself, so the double call is right; getGame/getVelocity SSX 3 names, getCount/getPlace ours. Fakie is matched by w03 already. w01 next: Unknown428 enum after the names.
- LANDED d43dd8e8 (2026-12-24): the names, 7,914 matching, 0 lost, gate 34a+b PASS. Batch 3 next.
- LANDED d43dd8e8: names, 7,914. BATCH 3 = land/batch3 (joined on b3d1fed0, names carried over once, 7 comments put back), gate 35 running. Tips in round3/batch3.txt. w14 goes to batch 4 (conflicts with w16). Not in it: w15 a292f7a2.
- w05: Unknown20 becomes plain (two threads not shown, only a partial's score); Unknown08/24 stay because plain costs a match on main, USER LIST. w11's volatile question: stays out (steering).
- BATCH 4: w08 fb7d4853 (after c4d5c855, one more commit), w15 a292f7a2, w14, w05 Unknown20 (wake after batch 3), n1 held-back names (apply.py fix), w01 Unknown428 enum.
- w10 3f378242 (names carried over) = same work as 8b7b5108, which is in batch 3; w10 idle. USAGE 59% at 10:35.
- LANDED a999f75f (2026-12-24): batch 3, 7,930 matching, 152 partial, 0 lost, gate 35a+b PASS. Batch 4 next.
- BATCH 4: land/batch4 83ce3385 = w14 4099f96f (folds) + w15 a292f7a2 + w08 fb7d4853; n1 puts the 41 held-back names on it, then gate 36. Later: w14 aistate/270038/238DD0/186AB0, w15 tu_0017B748, w05 Unknown20, w01 enum, w16 check_addresses.
- w13 33f35137 (SNDPLATFORM_outputcaps, func_002E45A0 99.7) came after the batch 3 join: batch 5. transferactive volatile ALLOWED (interrupt writes, game thread reads; w13 does it); lasttransferid NOT (steering list). tDtsHistory (one-float struct, only the compiler's behaviour backs it; on main): USER LIST. goto three stay out.
- BATCH 5: w05 429a30e5 (Unknown20 plain) + a comment commit; USER LIST: SNDSTREAMREQUEST Unknown08, 0C, 24 are volatile without a second thread shown; plain costs SNDSTRMI_queue.
- LANDED db1eec3f (2026-12-24): batch 4, 7,938 matching, 0 lost, gate 36a+b PASS. Batch 5 next.
- LANDED db1eec3f noted. w16 32537271 HELD: e2c05f51 weakens the exit code of check_addresses.py (17 of 107 planted errors fail, old 46); w16 makes every listed entry of a matching function fail unless in a known-exceptions file. 35be9f02 (snddrv data) waits with it. BATCH 5 so far: w13 33f35137+, w05 429a30e5+comment, w14 folds, w15 tu_0017B748, w01 enum + 8410d5c8, n1 name correction.
- BATCH 5: w01 d50d6322 read and accepted (eControlState from the control classes, initAlways matches, 7,931 on batch 3). resetToPath comes back by reverting ab61a6f6 after w15's row. Names for later (n1): Unknown428 = control state, Unknown424 = motion state, Unknown118 = angry.
- BATCH 5: w05 bb7e68b8 final; w15 1b959bfb (cApplication's 24 members inline, nothing lost) accepted; w01 merges it and brings resetToPath back. Inline members spread by bulletin 132: w10 fe, w06 overlayman/main, w14 hud/replayoverlay, w08 sound, w12 object; ai/* later. Batch 5 closes without them if they take longer.
- BATCH 5: n1 names-copies cb80c1a6 (11 copies back to func_) + 66923bf5 (3 originals named), on db1eec3f, PASS 7,938. MERGE, don't rebase (hash used by follow.sh 66923bf5). After the push, once: cd round3/names && cat applied-third.tsv >> applied.tsv. The 11 copies still have hand-written bodies: for w15 with the inline_copy_units rows.
- Join order for batch 5: land/batch5 at a999f75f + w05 bb7e68b8 + w01 + w15 1b959bfb, follow.sh ab8bb850, merge tricky-base, then w13, w14, n1 66923bf5.
- BATCH 5: w14 9209061a (four folds, 7,938 -> 7,956, PASS, on db1eec3f).
- BATCH 5 = land/batch5 8f6b46e7 (w05 bb7e68b8, w15 1b959bfb, w14 9209061a, n1 66923bf5, w01 19a75c67, w13 2693abcd), gate 37 running. w13 idle, no ideas left.
- LANDED 316fd3a1 (2026-12-24): batch 5, 7,960 matching, 0 lost, gate 37a+b PASS. Batch 6: bulletin 132 + w16.
- 609 not started = 410 SDK files + 199 in 79 game units; w03 sorts them by kind (notes/r3-w03-notstarted.tsv), then writes the real code.
- USER 2026-12-24: "ensure that the sony own files arent included in the counts and push when ready". land/counts: tools/not_counted.py, gate 38 running. Out: 288 Sony + 145 runtime/libc in 35 files, and the gaps as before. Push it on its own.
- BATCH 6: w01 34110f2c (func_00122C38, resetToPath; helpers for gravity and drag are descriptive one-use, 57.8% in place: near the line, USER LIST), w15 b2e8dda6 (inline copy rows, +7). tu_00168720's row: start not proved.
- w03: the ~209 not started outside the SDK: 137 inline copies nobody calls, 23 library, 19 type info, 11 size-0 labels, 10 first inline copies, 6 initialisers, 3 destructors, 0 ordinary functions. w03 does 23 of them.
- w15 takes the ai/* row of bulletin 132 on top of w01 34110f2c.
- USER LIST, file merges: _Unknown/tu_0018E850 + replay/replay = one file (w08: one set of inline copies in retail, 0x195690-0x195730, none in tu_0018E850; scratch build of both as one: 175 of 176 match, the other is already a partial). Header change ready: notes/r3-w08-replay-inline.patch, only lands with the join.
- w03: 6 initialisers done (gate running). gBlockMan moves out of realmem.h to bx/blockman.h (own commit, users include it directly; ok up to ~40 files).
- ME, batch 6: collect() in tools/matching_report.py skips symbols of size 0 (11 alabel labels, listed in notes/r3-w03-notstarted.tsv); look at tu_002BAB58's two crtstuff functions for tools/not_counted.py.
- w03, gBlockMan: way A (EA functions to a header of their own, ~7 files; realmem.h keeps the game new and includes bx/blockman.h). END OF ROUND, way B: game new to include/gamenew.h, ~85 files, mechanical.
- BATCH 6: w12 822cb190 (+3: object/*, bxobjnode, tu_00198810, 17E0F8, 186BB0; 14 members renamed, read and accepted). Then the two clearUVScroll functions as statics of cUVScrollNode.
- BATCH 6: w03 78131dc3 (5 initialisers, +5; blockman follows with way A, 7,960 -> 7,966 together). FILE MERGES: new evidence in notes/r3-w03-file-chains.txt, 17 places (a unit calls an inline function without a copy, a later one has the copy without a call). Blocks 5 functions of w03 and w08 replay patch: ask the owner with the push report.
- BATCH 6: w08 3642095c (+0, sound/* and ps2bezierman offsets; gate PASS on 316fd3a1). w15 owes rows for banksys, bxaudio, speechsys, streamsys, worldtriggermanager.
- LANDED 47631688 (2026-12-24): Sony's SDK, runtime and libc out of the counts, 7,956 of 8,286 (96.02%), gate 39a+b PASS.
- BATCH 6: w14 66730b3b (+0, hudoverlay, replayoverlay). ASKED THE OWNER after the push of 47631688: join files where the code shows they were one? w14 prepares the 17 places, nothing committed until the answer.
- BATCH 6: w12 is 04cf9abc now (clearUVScroll statics, accepted; aiworld gets the string 8cTexFlip, retail has it).
- Batch 6 merged on land/batch6 (98ea20a6: + labels of size 0 not counted), gate 40 running; push with am_push40.sh <tip>.
- BATCH 7: w16 5e359502 (check_addresses.py fails on every finding without a checked row, better than before in every group; snddrv data 35be9f02 included). New matches that use a listed variable need a row in doc/evidence/addresses_known.tsv. Also read that file when landing.
- BATCH 7: w03 2ac896fd (blockman, realmemlib.h; +1). w03 has math/vector.h, matrix.h, quat.h for the inline functions.
- LANDED d4b62ed3 (2026-12-24): batch 6, 7972 of 8,281, 0 lost, gate 40a+b PASS. Batch 7: w06, w10, w15 (ai/*), w16, w03 (blockman, inline functions).
- BATCH 7: w06 c9f8dc71 (+0), merging d4b62ed3 now. setColumnText (w06-r3-columntext 02ff9cf6) waits for w16: is check_data.py or our string wrong (CircFIFOBuff)?
- FILE JOINS, w14 checked the 17: 10 strong, 2 medium (leave), 5 no. Five trial-built (tu_001000B8, tu_00102FB0, tu_00108378, tu_001CBDB8, tu_00202520): 0 lost, +2. Others strong: ai/ai (w15), replay (w08 patch), tu_0016E6B0, tu_001731F8, main/game. Waits for the owner.
- BATCH 7: w10 1feca39b (+0, on d4b62ed3; fe/* headers merged; three calls in main/loadmodules.cpp, w06 told). Open: clearJointAngles needs ai/ai.h without #pragma interface (w15), func_0026D348 a row (w15), three copies in tu_00268940 (w14).
- BATCH 7: w06 is 73cc60b6. Merging w16 5e359502, w03 2ac896fd, w06, w10 on land/batch7.
- Batch 7 merged on land/batch7 (70eedde5), read; gate 41 runs as a trial. HELD for w10: func_002B4CC8 uses a local reference to a member only for the match; w10 replaces it, then merge and gate again.
- Gate 41a: 7,977, only stop was the renamed initialiser in addresses_known.tsv (0x1BD898, w06 rename); fixed on land/batch7.
- w10 4e0b2ae3 accepted (getLineHeight next to setLineHeight, descriptive; near the line, USER LIST). land/batch7 complete, gate 42 runs; push with am_push42.sh <tip>.
- BATCH 8: w03 2d066269 (+10: inline operators of t3vect, tquat::set, transposeInverse, setBounds, 3 type infos). May conflict with w06 in ai/aistatehandler.h: keep both. Not run against w16s address check.
- LANDED 4eb755b0 (2026-12-24): batch 7, 7973 of 8,281, 0 lost, gate 42a+b PASS. Batch 8: w03 (inline functions), w15 (ai/*), w16 (check_data), w06 columntext.
- LANDED 62736462 (2026-12-24): batch 8, 7982 of 8,281, 0 lost, gate 43a+b PASS. Batch 9: w15 (ai/*), w16 (check_data), w06 columntext, joins if the owner agrees.
- BATCH 9: w16 f6338ee8 (check_data.py, no planted error passes that failed before), w06 brings the four setColumnText in on top of it.
- BATCH 9: w15 215aeb14 (+5, ai/* members inline). w15 goes on with rows and link trials.
- Batch 9 on land/batch9 (c7272ce9: w16 + w15; conflict in broadphasebox.h: func_00123098 inline, calls setBounds). Gate 44 runs. w06 columntext not in it.
- OWNER 2026-12-24: "Join the 10" (the 10 strong groups, nothing else). w14: eight, w08: replay, w15: ai/ai; all on c7272ce9 (land/batch9). BATCH 10.
- LANDED 66e5efd4 (2026-12-24): batch 9, 7987 of 8,281, 0 lost, gate 44a+b PASS. Batch 10: w06 columntext, the ten joins, w15 rows and links.
- BATCH 10: w06 436a86c1 (+0, four setColumnText and the four strings; gate PASS on 62736462). Goes with the first joins.
- OWNER 2026-12-24: "it might be worth starting some worker on partials". Eight workers (w01 w02 w03 w06 w09 w10 w12 w13), list notes/r3-partials.tsv, bulletin 140. w04 w05 w07 w11 free.
- OWNER 2026-12-24: "push the joins once they pass and get workers start on the final data matches". Data: w16 w04 w07 w05 w11, bulletin 141, notes/r3-data-left.txt. Joins: push after the gate, no further question.
- BATCH 10: w08 78267b3a (join replay, +0; unit off linked_cxx for now, w08 links it again), w06 436a86c1. Gate 45.
- w05: new data-only units lib/spch/spchdata (FIFA 2005 map, SSX 3) and snd/cmn/sdata (PSP debug info) ALLOWED. 612 bytes of linker-made ctor/dtor lists (0x348698-0x3488FC) come out of the data total (tell the owner).
- ASKED THE OWNER: w05s two borders: spchpick starts at 0x2BC750 (3 functions from spchevnt), snd/mix/smixer ends at 0x2E0C10 (effect functions to a new file, sfxrevc, descriptive). w05 fb78b008: data total 620,273 -> 619,661.
- w11: rodata of pathsys, bxps2ds, tu_002401A0 proved. NEXT OWNER QUESTION, joins: tu_00203E98 + tu_002057A0 (one type-name tail for both), tu_00126FC0 + tu_00127298, tu_0012C0E8 + ai/boarderrender; also tu_00178FA0 + camcontrol, split in tu_00150670.
- w13: func_0021B828 and cUnknown2B7A08::open match; getUnknown44 must be justified (used at every outside read) or go to steering. Bulletin 143.
- w04: tu_00166840 owns 0x32B390-0x32ECF0. JOINS wanted: A tu_00157DA0 + tu_0015A760, B tu_00168360 + tu_00168720 (w16 too). w04 makes the ai types header for itself and w11, on w15s tip. ASKED THE OWNER for a general rule: fix file borders on strong evidence without asking each time, with a list afterwards.
- LANDED 5f67e96c (2026-12-24): batch 10, 7987 of 8,281, 0 lost, gate 45a+b PASS. Batch 11: w14's joins, w15's ai/ai.
- w13: getUnknown44 at all 5 outside reads, no unit worse, class has other inline getters: ALLOWED (near the line, USER LIST). open(int) of cUnknown2B7A08: no direct caller, look at the vtable.
- w11: tu_00203E98 + tu_002057A0 STRONG (delete[] copy at 0x208698 with no user in tu_002057A0; joined .rodata/.data/.text sizes equal retail). Waits for the owner. w11 changes util/menu.h to include render/graphicsman.h if no object gets worse.
- w07: render/fogman linked (99e0c4fd, for batch 11). JOIN wanted, STRONG: tu_0025EC60 + tu_0025EDF0 + tu_00260B18 + tu_00260FE0 + tu_00261030 (one type-name list, strings, gCourseData order). Waits for the owner. Settles the medium group and the 260FE0/261030 fold.
- BATCH 11: w14 d898375c (5 joins, +2), w07 99e0c4fd (fogman linked). Gate 46.
- BATCH 11 also: w08 ed89fb75 (replay row, delete copies out). w08 owns the shared headers that keep 30-40 units from linking (type names), on w15s fold and w04s header split.
- OWNER 2026-12-24: "Yes, go ahead" to: fix file borders with strong evidence without asking each time (0 lost, list afterwards, uncertain ones still asked). Bulletin 145, list notes/borders-done.tsv.
- w02: 21 SND partials: SNDI_validrendermode REJECTED again (same-value store in another layout; USER LIST), 20 stay. .align for DTSENC and lasttransferid volatile: no. w02 now proves or disproves the 5 open borders (evidence only).
- w11: tu_0012C0E8 + ai/boarderrender PROVED (copy of operator*(t4Vector,float) only at 0x1370D8, 14 callers in tu_0012C0E8; no type names left), w11 joins. tu_00126FC0 + tu_00127298 not provable, stays. w02 has 3 borders left.
- BATCH 12: w15 15326767 (ai/ai fold, +1; seven of ten joins). Also waiting: w11 44b5abf1 71b615ed 1d27ea57, w05, w13 (check open).
- w10: matches loadBank (b786a564, goes through w04s join) and func_00123B10 (e7d9f7f7, predictFlights time first; needs a line in the joined tu_00108378 after batch 11). Particles 01edd02b go through w11s join.
- w06 b597c8bf: 2 matches in fe3dstates_character/options-title (types), gate PASS on 66e5efd4, for batch 12. Unknown3260 as an enum: no (flags that are or-ed would need casts). w10: loadBank back to partial (steering), putAtPath roster copy steering, getSize() of the particles ALLOWED (replaces maxFloat). Bulletin 146.
- w06 268cffb0 (TrickBook): the two reinterpret_casts of tVec4F to t4Vector are ACCEPTED: tween kind 5 is a colour and 15 places on main pass it so. CLEAN-UP LATER: one place for that cast (an inline setTween/setTweenStart overload for tVec4F, if nothing is lost).
- w02 2b89e94d (rows only, batch 12). PROVED: tu_002307F0 + tu_002356A0 + tu_00235D58 (w02 joins), tu_00178FA0 + camera/camcontrol (w07 joins). NOT PROVABLE: split at 0x150A70 in tu_00150670 (USER LIST).
- LANDED deece875 (2026-12-24): batch 11, 7989 of 8,281, 0 lost, gate 46a+b PASS. 6 of the 10 joins are on main. Left: camera (tu_0016E6B0 group, tu_001731F8+tu_00175450), main/game, ai/ai.
- BATCH 12: w15 15326767, w06 b597c8bf, w02 2b89e94d, w11 1d27ea57. Gate 47.
- Batch 12 also w13 d333df08 (func_0021B828, getUnknown44). w13 partials done. USER LIST: receivePacket (a local used only for sizeof; retail reserves its stack space), func_00211098 (int* handles = member array), SayLessonLine (argument of unknown meaning), SNDI_validrendermode. w13 free.
- w05 WITHDREW spchpick 0x2BC750 (0x348DC0 and 0x348DC4 are two variables). USER LIST: smixer end at 0x2E0C10 (SSX 3 supports, no second retail proof). w05 commits the libraries data unit by unit.
- w03 8aff62fe (cSelectNextVenueOverlay::renderFront, drawMenu parameter order), lead in bulletin 148. Next batch.
- w06: func_00148350 matches with the offset/pointer union in tCameraAnimation; w01 commits it. Bulletin 149. w11: multiplyQuats and scaled inline (vector.h, quat.h), commits of their own.
- w03: HiScoreRecord ctor with the dead local array ALLOWED (retail fills it; USER LIST as near the line); renderFront int to = member copy NOT allowed (steering, USER LIST).
- BATCH 13 so far: w03 a322454b (renderFront of SelectNextVenue, HiScoreRecord ctor).
- BATCH 13 also: w07 611f1715 (util/courseresolve linked, 0x337CE8). w07 course join nearly ready on w15s 15326767. Script literal = cScriptNode::startScript inline (w08/w12).
- BATCH 13 also: w10 78aaadec (t3Matrix union, resolveBody, func_00123B10; +2; no link run yet, gate 48 covers it). Announce: M[i][j] -> Matrix.M[i][j].
- w11: 5f232d3d (multiplyQuats inline + tu_00250428 linked), be23ca30 (scaled inline), a245b7ab (tu_0012C0E8 into ai/boarderrender, six hand copies gone): waiting for its gate on newest main. tu_0026CF60 + tu_0026D1C0 ALLOWED (3 proofs), w11.
- LANDED 9776acd6 (2026-12-24): batch 12, 7993 of 8,281, 0 lost, gate 47a+b PASS. 7 of the 10 joins on main; left: two camera groups, main/game (w14). Usage 63% weekly at 12:40.
- BATCH 13: w03 a322454b, w10 78aaadec, w07 611f1715, w05 fb78b008 (linker lists out of the data total). Gate 48.
- BATCH 14: w12 13a6f022 (RenderThreadEntry, drawPictureTiled; +2). loadTextures helper stays steering (does not fit func_002609D0).
- BATCH 14 also: w14 a2ec4c86 (two camera groups joined, +12; 9 of the 10 joins). Check: guards of blendCameras under #ifndef SKIP_ASM.
- BATCH 14 also: w03 c525d1fe (rows). In the merge: take the #ifndef SKIP_ASM round D_00336648/D_0033664C out (owner rule), plain definitions as on main. USER LIST: func_001B0BB8 local results pointer, updateOverlay, func_001B16F0 steering cases.
- w07: course join compiles, +4, 0 lost; may merge w08 5f916ef6 (~cMemCard inline) for the gCourseData link; w08s commit then lands through w07.
- BATCH 14 also: w16 b15f5212 (overlayman+hudoverlay .data, ~18,900 bytes). w16 takes w14s cUnknown337FE8 setters and func_0014EED0 as header inlines.
- BATCH 14 also: w01 2dbdcab2 (getText, ManagerLoadSaveUpdate, drawBox, runCommands, func_00148350; +5).
- w01 goes through notes/goto for honest forms (ManagerLoadSaveUpdate had one). USER LIST: skipQuote in cStartScreen::getText (one-use helper, folding costs the match).
- LANDED 2e6a392b (2026-12-24): batch 13, 7997 of 8,281, 0 lost, gate 48a+b PASS. Merging: am_j.sh <branch> <hashes> with rowmerge.py for problematic_functions.md.
- BATCH 15: w10 94dcdda5 (row 94c41d2b). w10 now works on the six particle functions on top of w11 a245b7ab, then getSegmentValue after w04. w10 steering, for the USER LIST: loadBank, putAtPath, func_0012AE18, addToHistory.
- BATCH 15 also: w02 0294769b (join tu_002307F0+2356A0+235D58, 227def1c, with w13 d333df08). Inline-copy row refused: start at 0x2307F0 not proved, the hand-written copies stay.
- w02 now: rodata 3A1FC8 + 3A38F8, data 3439A0, 343708, 341FC0, 343118 (asks w11 first). USER LIST borders not provable: start of tu_002307F0 (0x2307F0).
- BATCH 15 also: w07 613aa63c (course join: tu_0025EC60 + EDF0 + 260B18 + 260FE0 + 261030; +4).
- USER LIST: markLoadStep in loadCourse (empty calls that hold the unused InitMap strings).
- BATCH 15 also: w11 82bdcb12 (+6; particle join 3434e3ba, multiplyQuats 5f232d3d, scaled 72ebabe9, gPS2IntC, gPaths, fe values). 0x341FC0 stays with w11.
- In batch 15s merge: isLoaded (tAnimBankEntry) must stay out (checked with merge-tree: it does). After the merge, check 0x178150 and 0x172050 (scaling copies of tu_001731F8/tu_001714C0).
- Batch 14 gate FAILED: my plain guards moved three own variables of tu_001731F8 (update) by 8 in the C++ build; three rows in addresses_known.tsv (as for DrawSphere). Batch 15 (0294769b, 613aa63c, 82bdcb12, 94dcdda5) merged on top, one gate for both, logs gate49.
- BATCH 16 (not yet, gate running): w11 da362407 (tu_002057A0 into tu_00203E98, linked, 0x341FC0 3,200 bytes), 1d9e23bf (tu_0026D1C0 into tu_0026CF60), with w04 1a0eb4d3. USER LIST borders not provable: tu_0026CDC8 + tu_0026CF60 (one proof).
- BATCH 16: w09 (BIG_locateentryz, PATH_addmapfile; NOT d74acbf0: powerOfTwo in func_002C2088 refused as steering, w09 reverts it). w09 then on realcore data with w05. USER LIST steering: func_002C2088 powerOfTwo.
- BATCH 16: w03 8166fbdd (rows only).
- BATCH 16: w14 0ada7925 (main/game joined, last of the ten; 16 names). tu_0013D6C0 + object/railmannode: w14 checks for two proofs.
- w15 ba5f4f46 not landable as is: merges tricky-base (14+15) first, then comes back (rows ai/boarder, tu_0010B068, tu_001722E8, tu_001C7E90; tu_001FF6F0 link). w14 checks railmannode join with w15s evidence.
- w02 may merge w04 1a0eb4d3 and join tu_0022E550 + tu_0022E5A8 (two proofs); then one gate, for batch 16.
- LANDED 75ad25da (2026-12-24): batches 14+15, 8041 of 8,281, 0 lost, gate 49a+b PASS.
- w08 may join tu_00270328 + tu_00271238 (three proofs). w11: joins gate failed on func_0026D348 (body back), next gate running; it does cAIState out of ai/ai.h. For batch 16 so far: w14 0ada7925, w03 8166fbdd; waiting: w11, w02, w09, w07, w15, w08.
- BATCH 16: w01 686e5472 (rows of the goto list; no honest form for the rest, list closed). w01 now on unstarted copies in gameplay units. skipQuote (getText) stays, on the USER LIST.
- BATCH 16: w10 80c54b79 (rows only). Ten partials closed until a new lead: getSegmentValue, shapeFan, three renders, addParticle, update of Part4B60, cRollerNode ctor, stepMotion, func_00115100. w10 idle, free. w04s join is 95a903cc, expect conflicts with batch 11.
- BATCH 16: w09 59b3a466 (+2; powerOfTwo out). w09 links the realcore/mem units with .sdata (config edits allowed, one unit per commit).
- w03 may join unk_00265ED0 -> fe3dscene, unk_00186BA8 -> tu_001864F8, unk_00250420 -> loadmodules (if slot 0x3877A4 fits), on w14 0ada7925. w14 joins railmannode (w10 agrees).
- BATCH 16 in gate 50 (land/batch16, f39a019d): w14 f8f7cf13, w11 f019f00a, w07 0ec61972, w08 d43a02d0, w02 68c25d72, w09 59b3a466, w03 8166fbdd, w01 686e5472, w10 80c54b79, w04 9b0ec78b (last; land/batch16-without-w04 is the state before it). w04 next: fogman data and small pieces.
- BATCH 17: w11 (ai/aistate.h, bx/bxobjnode linked; row only if the unit before has .rodata of its own), w02 join tu_0022E550 + tu_0022E5A8.
- w01 may join tu_00123FC8+124DD0+125088, tu_0014F608+14FA00, tu_002010C8+201B50; three name-list pairs only with a second proof. USER LIST not provable: start of tu_00154578 at 0x154580.
- w11 takes util/menu (0x337E08) on w16 9f969bd6 (colour setters inline); bxobjnode: bodies of 0x17DF70/0x17DFB0 back, 0 lost, else no link. USER LIST not provable: start of bx/bxobjnode.
- w04 takes 0x335730 (tu_001731F8 linked; then the plain guards and three addresses_known rows go). r3-data-left.txt is out of date: remake after batch 16.
- BATCH 17 also: w15 (8aa1d424 + five links, then merges f39a019d, main/game copies).
- Batch 16 gate a: only FAIL was an obsolete row in vtables_known.tsv (cLessonStateHandler, solved by 431c3034). Row out, full run again on the final commit (gate50b).
- NAMES round 2 started 2026-12-24 (user asked how naming goes): n1 func_ (~1,600), n2 D_ (~1,500), n4 members/classes/files; lists only, base 4d852ecc, apply between landings with apply.py.  USER: push batch 17 when ready.
- BATCH 17 also: w07 aac1c8ae (gCourseData linked, 2,776 bytes; configure.py lists linked objects in code order).
- BATCH 17 also: w03 (unk_00265ED0, unk_00186BA8, tu_00261B38 -> fe/fe3dscene); w16 takes unk_00250420. USER LIST not provable: start of fe/fe3danim (tu_00269A70 likely belongs to it), start of util/menu.
- BATCH 17 also: w08 b0774a82 (list operators in retail order, 27 units; gamedata.h, tu_00169E38.h), then its join tu_00270328+271238.
- BATCH 17 also: w02 1ff0c11b (join tu_0022E550 + 22E5A8, gate PASS). w02 next: 0x3A38F8, then tu_0020D928 into sound/bxaudio (two proofs; nothing may stop counting).
- ASKED THE USER 2026-12-24: may a row in inline_copy_units.tsv have an unproved START if the end is proved and the unit before has no copies/type info/initialiser in retail and in our object? Until then rule 4 as written. Affected: ui/hudoverlay, tu_00154688, util/menu, bx/bxobjnode, tu_002307F0, tu_0026CF60. BATCH 17: w11 ce846599 (ai/aistate.h).
- LANDED 4d852ecc (2026-12-24): batch 16, 8049 of 8,281, 0 lost, gate 50b PASS (50a: only an obsolete vtables_known row).
- USER 2026-12-24: "Yes, with those checks": rows with an unproved start allowed under bulletin 156. Rule 4 in tools/inline_copies.py gets the text in batch 17.
- NAMES round 2: n2 list (239 rows) read and accepted; n2 prepares commits in ~/tw/n2 (n2-names) on land/batch17, gate only after batch 17 is pushed. gGameData/gShapeRenderer as a last commit.
- w09: all realcore/mem .sdata units link together, commits + gate coming (filesys, memclass, threads wait for w05). USER LIST: data-only EA files 0x3BB978 (memvars), 0x3BBA50 (filevars), 0x3BBA6C (graphvars, systemvars): names fit, one sign only, stay in asm.
- BATCH 17: w03 058aedae (gate running; four joins incl. tu_00269A70 -> fe/fe3danim, second sign found: take it OFF the USER LIST). Then w03 does ui/uidef, tu_00268940, fe3dwidgets, tu_002B51D8, ui/replayoverlay, main/lessonman on w08 f72f56b6 + w16 tip.
- w12 done (15f78a06, only rows + notes; no new match). w05 done (7c4ef851, in batch 17). USER LIST: smixer end 0x2E0C10 (alignment one sign). w16 b686f87b merged (+20 matches).
- NAMES: n4 round 2 lists ready (464 high members, 90 classes, 62 files): check the "check first" ones, apply after n2 names. BATCH 17 also w07 7b4b7f1e (gate PASS, +3), w08 4f38445f, w03 058aedae, w02 92124340, w14 cb81ddf8. USER LIST: 0x337798 (camera shake table) owner not provable.
- REFUSED (w16 asked): an uncalled inline in camera.h only to get the 16 zero bytes 0x38E220: invented content = a trick; units keep that .rodata in asm until the real function is found. USER asked 2026-12-24 'From actually cpp and no tricks?'. w16 done, idle.
- BATCH 17: w15 e99f97e3, w16 13cd0c3e merged. w01 (2e1fa08b) and w03 (058aedae) asked to merge land/batch17 themselves; then gate.
- w02 done, idle: 92124340 gate PASS (in batch 17). 0x2307F0 border not provable.
- NAMES round 2: n1 (381 rows, 335 names) and n4 (464 members, 90 classes) read and accepted, high rows only. n2 combines all in ~/tw/n2 n2-names, gate after batch 17 is pushed = batch 18 (names). n1 goes on with round3 list.
- w04: tu_001731F8 links but for 6 words (inline copies order); told to merge land/batch17; camera.h split -> camera/bxcamera.h; w07 camcontrol waits for it. Batch 18.
- BATCH 17: w11 d4ecff45 (0x3693B0, bxobjnode, util/menu; its gate running) + w04 d30ef5a7. w11 next 0x347E10 on w08 776af00c.
- BATCH 17: DON'T PUSH until 12 copies in main/game (6) and main/loadscreens (6) count again (w01 found it; order in our object). Suspect: my merge of main/loadscreens.h. gate51 (bu89gnl01) runs on 2b099018 for the full list of losses.
- BATCH 17 needs also: w11 rename commit on top of d4ecff45 (util/menu static initialisers, 2 matches by name), hash follows after its gate.
- w14 done (2969eefe; content already in batch 17), idle. n4 corrected its lists (cCourseData = cObjUnknown346488, cAIUnknownRefTable = cPatchGroupTable), idle.
- BATCH 17 also: w06 340d22e5 (1d098037 callbackReadEnd, +1, gate PASS). w06 done, idle.
- gate51a on 2b099018 FAIL: (1) drops main/game, main/loadscreens (w01), util/menu names (w11 2fefa8c7); (2) check_callees D_003464B0 + D_00346F58 (w07: use gCourseData members); (3) check_data fe3dstatemcoverlay onCreateScreen literal (w08: include order). Link OK, 8053 -> 8078. w15 does cGame getters inline for batch 18.
- w15 176f55a1: cGame getters inline (all 10 copies count): into batch 17, no revert of e99f97e3. LESSON: merge only hashes a worker REPORTED as passed, never a branch tip I find myself.
- BATCH 17: merged w11 2fefa8c7 (gate PASS) + w06 340d22e5. Open: w01 loadscreens, w07 gCourseData members, w08 fe3dstatemcoverlay literal, w15 176f55a1 after its gate.
- w07: its earlier "full gates" (fogman, courseresolve, 613aa63c, 0ec61972, aac1c8ae, 4a6c9404, 7b4b7f1e) ran only funcs_lost + image. Pushed ones are covered by my batch gates (13-16), the rest by gate51. Bulletin 157: gate = verify_change.sh. Batch 18: replay gReplayPointerBase (0x34649C) = gCourseData.Scripts.
- BATCH 17: merged w01 43d3fe6b (main/loadscreens 23 of 25). Left: w07, w08, w15. In my gate check util/menu back to 205.
- BATCH 17: merged w08 43ea8cdd (gate PASS on 4d852ecc). Left: w07 (gCourseData members), w15 (176f55a1 on 2b099018). Then gate51 again.
- inline_copies.py --selftest: gap (missing copy <=5 instructions apart from the others, util/menu 0x18DF70); real count right; w14 fixes it for batch 18, selftest into verify_change.sh. BATCH 18: w01 cf534dfe (7 rows, +10), lightman split 0x1CE0F0 if proof 2 holds; w11 0x347E10.
- BATCH 18: w04 cb6834af (tu_001731F8 linked, 3,776 bytes; camera/bxcamera.h; guards + 3 addresses_known rows out): merges 08a297d4 and gates again.
- BATCH 17: merged w07 01bd1f6d (its verify_change.sh still running). Left: w15.
- BATCH 18: w09 may fix tools/check_jumptables.py Object (gp of .reginfo for section symbols, same as check_addresses.py; I read it) with a planted-error test, then its 16 realcore/mem links; first gate of fb5bb46f FAILED for that + PRINTinitialized (fixed).
- BATCH 18: w03 c00e59b5 (main/lessonman, tu_002B51D8; gate: only the known batch-17 findings). w03 idle. w08 takes ui/uidef.
- BATCH 17: merged w15 52d8eb62; complete. gate51 again.
- gate51 (b8lrw77d6) runs on 63cd0a87 = complete batch 17. PASS a+b -> am_p51.sh. BATCH 18 also: w11 cfd3eecc/044ca175 (0x347E10).
- NAMES: n1 round 3 (154 rows) accepted without MEM_name and addHalo; n2 adds it; n1 does round 4 (last).
- gate51a on 63cd0a87 PASS: 8053 -> 8098, link OK; b running. BATCH 18: w04 ab12cd40 (gate: only the two allowed points). w04 idle.
- LANDED 2f5cc5d3 (2026-12-24): batch 17, 8094 of 8,281, 0 lost, gate 51a+b PASS.
- LANDED 2f5cc5d3 (2026-12-24): batch 17, 8094 of 8,281, 0 lost, gate 51a+b PASS. Batch 18: names (n2), w03 c00e59b5, w04 ab12cd40, then w01 w07 w08 w09 w11 w14.
- land/batch18 started on 2f5cc5d3: merged c00e59b5, ab12cd40.
- w07: camcontrol linked (0x3366A0); merges e42f2703 and gates against 2f5cc5d3. Not merged until it reports a hash.
- BATCH 18: merged w11 a899049a. w11 idle; asks volatile for tDeci2State::Unknown08.
- USER LIST (volatile): tDeci2State::Unknown08 (BytesReceived). Only DeciHandler uses it, the driver never does; 5 neighbours are volatile because both sides use them. Matches CDeci2CopyDataDriver__DeciHandler. Kept OUT by the two-threads rule; stays partial (90.3).
- BATCH 18: merged w14 374643a7 (inline_copies tail rule, selftest in the gate). w14: ai/boarder func_00122C38 -> cAirMotion member?
- BATCH 18: merged w01 c2dd519a (7 rows, +10; render/lightman split into object/lensfx, +2).
- USER LIST: ai/player row (+2, ~/tw/w01/.scratch/player_copies.patch): the unit before (tu_00150670) has a copy itself at 0x150A60, so bulletin 156 doesn't allow it. NOT allowed by me.
- BATCH 18: w08 e8ffc872 PASS (bxaudio.h + ui/uidef row); merge after its combination gate with ab12cd40+c00e59b5.
- BATCH 18: merged w07 06202e02 (camcontrol link, replay). w07 idle. USER LIST already has 0x337798.
- NAMES: n1 round 4 (57 rows + n1-one-declaration.patch) accepted; n1 finished. Still func_: 1,890, of them ~961 could get a name, ~290 only 1-2 instructions, ~377 never called.
- BATCH 18 closed at 92fa3e72 (w03 w04 w11 w14 w01 w07 w08); gate 52. w09, names, func_00122C38 -> batch 19.
- LANDED 9f058e99 (2026-12-24): batch 18, 8127 of 8,281, 0 lost, gate 52a+b PASS.
- land/batch19 started on 9f058e99: waiting for n2 (names), w09 (links), w08 (headers), w14 (func_00122C38).
- w15 again: tu_0010C198 row, objnodes, tu_00186BB0, keyframeanim, aifwddiff on 9f058e99 (batch 19). w14 also changes main/game.h/.cpp (pragmas out, restoreViews/useOneView inline): read closely.
- BATCH 19: merged w09 819718dc (17 links, check_jumptables gp fix). w09 idle.
- ORDER: batch 19 = w09 + names (n2) + w14 + w15 if ready; batch 20 = w08 headers (b8148fa6, b7927136, ps2graphicsman.h, 67 files) after follow2.sh.
- BATCH 19: merged w14 74c01487 (getFlightChange, tail rule, main/game.h pragmas out), w12 15f78a06 (doc notes).
- DISK 2026-12-24: C: was full; the user asked to clear the unused worktrees. Removed w01-w07 w09-w14 w16 names split tricky-cc3/cc991111b/cctest/flag/jt; branches kept (cc3 = keep/tricky-cc3), .scratch notes in notes/scratch-keep/*.tar.gz. Left: n2 w08 w15 tricky-land, .work-pass (Codex's).
- DISK: .work-pass (Codex) removed too at the user's word, branch codex/function-pass kept. No SSX 3 worktrees in WSL.
- PLAN (user: yes, after batch 19): push 19, stop workers, wsl --shutdown, compact ext4.vhdx (needs admin), restart; then batch 20.
- w08 stopped for the shutdown: b84606d4 (6 commits on 92fa3e72, NOT gated) -> batch 20 after follow2.sh + gate. Look at tu_001C7290 (casts to cPS2GraphicsMan without the type name).
- LANDED 263e1cfb (2026-12-24): batch 19 (names, 17 library links), 8127 of 8,281, 0 lost, gate 53a+b PASS.
- BATCH 20 to merge: w15 81c390cb (gate PASS on 9f058e99, +3), w08 b84606d4 (not gated); both follow2.sh first. ai/ai.h: w08 changed it, w15 asks to.
- DISK: done 2026-12-24 14:35: vhdx 122 -> 38.7 GB, C: 106.8 GB free. WSL up again. Backup G:\Visual Studio Projects\decompAgent\wsl-backup-2026-12-24.
- tu_001C7290 cast read, OK. w15 81c390cb diff read, OK. w15 + w08 resumed 14:4x on 263e1cfb.
- BATCH 20: merged w15 aa32ed40 (+3, 2 links). Waiting for w08, then w15 again (objnodes, tu_00186BB0).
- BATCH 20: merged w08 67adccf5 (headers). Wine crashes with TMPDIR set since the restart: run gates without it.
- BATCH 20: merged w08 3bc59104. w15 moves 2 rodata borders (objnodes, tu_00186BB0), then gate 54. BATCH 21: w08 21 more rodata borders, two proofs each, linked ones last.
- LANDED 7ef57978 (2026-12-24): batch 20 (headers, 4 links), 8130 of 8,281, 0 lost, gate 54a+b PASS.
- AUTHORS: two of n2s commits (5cd143f8, 888e24c2) were signed n2@localhost; rewritten for batch 20. Never merge a branch that still holds them: rebase --onto tricky-base first. follow2.sh would bring them back too (refs/names/r2-*); a restarted worker branches from tricky-base instead.
- LANDED 74e027e7 (2026-12-24): licence text, 8130 of 8,281, 0 lost, gate 55 PASS.
- BATCH 21: merged w08 d48e9ec4 (13 borders, 11 links). Waiting: w15 (10 borders 0x2a0000+), w08 lightman/memcard etc.
- BATCH 21: merged w08 036149da (13+1 borders, 23 links). Waiting: w15 (10 borders 0x2a0000+), w08 lightman/memcard etc.
- USER 2026-12-24 evening: do not hold back for usage (extra credits stay off); all _Unknown units into proper files, real names where sourced, descriptive ones marked.
- BATCH 21: merged w15 67bbd085 (10 borders, 1 link). Gate 56 next; rest of w15 to batch 22.
- BATCH 21: merged w15 67bbd085 (10 borders, 1 link). Gate 56 next; rest of w15 to batch 22.
- SPLITS: sp done (split-proposals-2a.tsv, 39 rows for 54 units). w08 carries out: renames by tools/rename_unit.py, proven 1-8, likely 9-14 only if the joined .rodata test passes. sp2, sp3 running.
- USER LIST (joins with one proof only): ai/control/gatecontrol = tu_00105BC0+tu_00105DC0; camera/offlineobject = tu_0016DF80+tu_0016E4C0+tu_0016E518; ai/trickinfo = tu_00154580+tu_00154688. They get separate names for now.
- The older open cases 0x150A70, 0x154580, tu_0014F608+tu_0014FA00 are now PROVEN (2a rows 1-3, 8); tu_00126FC0+tu_00127298 likely, needs the test.
- LANDED 4eddb882 (2026-12-24): batch 21 (borders, 24 links), 8130 of 8,281, 0 lost, gate 56a+b PASS.
- FROM THE PORT (SSX Universe, step 1 builds with clang): bxStringHash is defined u32 but declared int in tu_00157DA0, tu_001731F8, fe3danim, fe3dscene: one declaration in a header. TODO after the renames: check ALL free declarations against their definition (return type is not mangled by GCC). Free operator-(t3Vector) in tu_001722E8/tu_001C7E90 and operator*(t3Matrix,t3Vector) in tu_00202520: can they be the class operators, 0 lost?
- SPLITS: sp2 done (split-proposals-2b.tsv, 52 units), carries it out itself in ~/tw/sp2. sp3 still reviewing 0x22+.
- PORT list of wrong declarations: notes/port-declarations.md (after the renames).
- SPLITS: sp3 done (split-proposals-2c.tsv, 63 units), carries it out itself in ~/tw/sp3. All three lists are in. tu_002BAB58: 2 functions leave the count (toolchain start-up code, proven).
- USER QUESTION OPEN (2026-12-24): EA library borders with SSX 3 as the only sign: 2c rows 36, 39, 40, 41, 66-71. Later question, game borders: 2c rows 62, 63, 65; 2a rows 15-17; sp2/w08 likely joins without a test.
- USER 2026-12-24 on EA library borders (2c rows 36, 39-41, 66-71): "Same way ssx 3 if they are basically the same" -> sp3 compares each row with SSX 3 first, splits only where it holds; library only, not game rows.
- LANDED 9b8b70c2 (2026-12-24): batch 22 (28 file names), 8130 of 8,281, 0 lost, gate 57a+b PASS.
- BATCH 23: w15 5bc0d71f, p2 87982f7d (addToHistory: words compared, lastGrabs/lastMoves are named values used once, show the user at the end; PadReadImpl: MotorsChanged volatile, 2 threads). p2's QUESTION, put to the user 2026-12-24: "= 0" at a declaration before the real value (createStartScreen, cFE3DStateCharacterAccept::createNextState, func_00160B20, updateAirTurn).
- USER 2026-12-24: = 0 at a declaration allowed (BULLETIN 166).
- LANDED 9adaa06a (2026-12-24): batch 23 (3 matches, 2 links), 8133 of 8,281, 0 lost, gate 58a+b PASS.
- LANDED 89fbf4e0 (2026-12-24): batch 24 (5 matches, overlapman, broadphasebox, boarderanim), 8139 of 8,281, 0 lost, gate 59a+b PASS.
- Row 5 (main/gamedata + tu_00166840): NOT one file, tu_00166840 has its own list at 0x37A748. Names main/gamedatactor, main/gamedata, main/gamedatarecords. No question for the user needed. BULLETIN 169 = the test for all joins.
- BATCH 25: p2 a2eab764 (rows for 6 units, 11 copies + blockman's; inline_copies.py change read and accepted).
- p1 func_002E45A0: match with one of four pairs read through a name: STAYS OUT (steering). cFE3DMenu::getExtent only with an unused local: out.
- USER QUESTION OPEN (2026-12-24, from p2): (1a) unused local whose store retail shows: loadCameraFiles, cVideoStream::Update; (1b) unused local, retail shows only the stack room: showMessage, placeSun, receivePacket, + cFE3DMenu::getExtent; (2) constants in named variables, stored early in retail: SayLessonLine, SayTrick; (3) empty do/while(0) as in the SSX 3 repo: MEM_totalunused, func_002CD6B0, func_002CD620.
- Question update: PATHI_calcwaitbeat joins group 1a (matches; retail shows the division). Group 3: MEM_totalunused and func_002CD6B0 are SSX 3's two functions, func_002CD620 the same code. Group 2: no meaning found for most values, names would only say the place.
- Question update 2: cFE3DMenu::getExtent solved WITHOUT an unused local (tBoundBox, p1 9e6461b0). 1b (showMessage, placeSun, receivePacket) withdrawn from the question for now, p1/p2 look for a real object first. Asked: 1a (loadCameraFiles, cVideoStream::Update, PATHI_calcwaitbeat), 2, 3.
- p1 cGame::Init: options struct inside tGameOptions, ~150 lines: own commit, land at a quiet moment after the renames.
- sp2 077c5f6f: joins courseresolve, debugmenu (bxLogPrint inline in bx/core/logprint.h), bankmonitor, hudoverlay accepted; comes again with the renames.
- USER LIST (join, one proof for, one sign against): render/font + tu_0019C788. For: its delete copies are missing where a file end would put them. Against: an ownerless list of four type names (0x38C958/0x38C998) that it writes when compiled alone. Kept apart.
- BATCH 26 queue: p1 cd1e33ff (cFE3DMenu::getExtent, tBoundBox). receivePacket: p1 tried 5 real-object forms, none works; back on the list for the user (1b).
- USER QUESTION, FINAL FORM (2026-12-24): recommend ALLOW: 1a loadCameraFiles, cVideoStream::Update, PATHI_calcwaitbeat; 3 MEM_totalunused, func_002CD6B0, func_002CD620; roster pointer before a loop: stopScene, putAtPath. Recommend KEEP OUT: 2 SayLessonLine, SayTrick; 1b showMessage, placeSun, receivePacket; roster pointer in setupTexts x2.
- LANDED a7793d10 (2026-12-24): batch 25 (copies, getExtent, 4 links), 8154 of 8,281, 0 lost, gate 60a+b PASS.
- p1 LEAD (big if true): cFE3DStateCustomBoard::onCreateScreen matches with native 991111 but not with 991111b under Wine: C library difference (qsort ties)? p1 tests with the real msvcrt in a scratch prefix, local only. No build change without the user.
- QUEUE after the renames: p1 258a4965 (tGameSettings, cGame::Init), script notes/r3-p1-settings.py.
- BATCH 26: p1 cd1e33ff, n2 6ce39bc6 (57 variables defined). smixer border 0x2E0C10: PSP map + SSX 3; sp3 does it (2c row 36), n2 waits.
- BATCH 26 also: sp2 245c99fd (44 names, 4 joins).
- USER LIST, joins that cannot be tested (kept apart, own names): input/input + tu_00179238; animation/mdfmembank + animation/boardermodel; camera/camstub + camera/camempty1; render/fontload + render/font (evidence now weak); ai/control/sitcontrol + gatecontrol; camera/offlineobject pieces; ai/trickdefs + trickinfo.
- LANDED 47c61beb (2026-12-24): batch 26 (44 names, 4 joins, 57 variables, getExtent), 8155 of 8,281, 0 lost, gate 61a+b PASS.
- QUEUE batch 28: p2 5193fd93 (BuildPacket 91.89%). placeHalos: allowed by me under "named values used once" (neighbours have names); tell the user.
- USER QUESTION now: ALLOW 9 = the 8 + BuildPacket (1a). KEEP OUT 9 = the 7 + cFE3DStateUserName::onGainFocus, sendPacket. Patches: notes/steering/p2-question/*.diff.
- LANDED 80147985 (2026-12-24): batch 27 (sp3: names, joins and splits from 0x220000 up), 8157 of 8,279, 0 lost, gate 62a+b PASS.
- BATCH 27 pushed: 80147985 (8,157 of 8,279). BATCH 28 in gate63: p2 5193fd93, w08 736cf7c3, p1 settings (b48fd1a9 = 258a4965 by script), w15 6e58a20b. 282 linked, 13 _Unknown.
- USER QUESTION: markLoadStep (inline void markLoadStep(const char*) {} in world/coursedata, linked). Same retail strings in fe3dscene Init, loadCourse (InitMap0-15), InGameLoad (InGameLoadA-G). Allowed? If no, coursedata must be unlinked.
- LANDED 9705cb2e (2026-12-24): batch 28 (w08 joins and links, p2 BuildPacket, p1 cGame::Init), 8161 of 8,279, 0 lost, gate 63a+b PASS.
- USER ANSWER 2026-12-24 "Yes allow it for the 9": 9 allowed, 9 out (BULLETIN 174), p2 puts them in. STILL OPEN: markLoadStep.
- BATCH 28 pushed: 9705cb2e (8,161 of 8,279, 0 not started, 282 linked). BATCH 29: sp3 b8303023 merged (rows 62, 63 split on proof; 65 closed).
- USER LIST: 62, 63, 65 and sitcontrol+gatecontrol are settled, take them off. New: fe/flagindex (getFlagIndex 0x2714C0) own file or start of fe/fe3dstate, retail can't decide; three files of only includes at 0x3A5D60/0x3A5E38/0x3A6498 could be made like camera/camempty1.
- BATCH 29: p1 cd78eab2 merged (cFE3D::Init). USER LIST: inferred enum tUnknown3260; getFE3D() used only in cFE3D::Init while other places read FE3D directly.
- USER QUESTION (when p1 has the facts): cHUDOverlay::updateOverlay, const tRiderStats& totals at the top of the block, used 3 times; patch notes/steering/p1-question/. Older form was filed as steering. Not allowed by me.
- QUEUE batch 30 (read by me): sp2 6c547754 (only doc/name_sources.md conflicts: keep both), sp3 b2583e41 (declarations). To come: w08, w15, n2.
- LANDED 24457233 (2026-12-24): batch 29 (p2 11 matches, p1 cFE3D::Init, sp3 two splits), 8173 of 8,279, 0 lost, gate 64a+b PASS.
- BATCH 29 pushed 24457233 (8,173). BATCH 30 in gate65: sp3 b2583e41, sp2 6c547754, n2 efafc540. QUEUE 31: w08 f4e5c15b (last _Unknown units), w15 31277ae7 (when handed in), sp3 ad8d7cd2.
- USER LIST: ai/motion/motionempty (only a static initialiser) + staticmotion, one proof. ai/trickdefs + trickinfo undecidable. camera/camfile stays apart (no list of its own). offlineobject settled.
- QUEUE 31: sp3 5deec726 (48 declarations moved, declarations.py in verify_change.sh); prefer its merge with batch 30 if handed in first.
- QUEUE 31: p1 36543f5c (rows only).
- USER QUESTIONS open: (1) markLoadStep; (2) cHUDOverlay::updateOverlay ALLOW (only retail and the version with the reference form addiu s3,0x5894 at 0x1A26D8; same reference in func_00115100); renderFront KEEP OUT (two names used once each, only in one order).
- LANDED 23338939 (2026-12-24): batch 30 (sp2 joins, sp3 declarations, n2 variables), 8173 of 8,279, 0 lost, gate 65a+b PASS.
- QUEUE 32: sp3 5e05452d (instead of 5deec726), base 23338939, read by me.
- LANDED a122c781 (2026-12-24): batch 31 (w08: the last unknown units have files), 8173 of 8,279, 0 lost, gate 66a+b PASS.
- BATCH 30 pushed 23338939, BATCH 31 pushed a122c781 (_Unknown gone). BATCH 32: sp3 5e05452d merged; waiting for w15 5be8de70 and sp3 9b328898 (reported hash).
- USER ANSWER 2026-12-24: "Allow empty debug helper where original has switched off [ones]" -> BULLETIN 178. STILL OPEN: updateOverlay (allow), renderFront stays out. RunBoardProgram: steering, stays out (sp3 checked).
- BATCH 32 in gate67 (sp3 9b328898, w15 d47eac29, camlook). QUEUE 33: sp3 b1beb777; p1 1f407ad6 (RunBoardProgram, other form; READ IT) takes the row out. sp3 now checks the behaviour of the 106 partials (doc/partials_behaviour.md). n2: port-7-variables.md.
- USER ANSWER 2026-12-24 "Yes" (updateOverlay): BULLETIN 180, p1 puts it in. No rule question open now. RunBoardProgram form of p1 (1f407ad6): asked for its grounds, READ before merging.
- QUEUE 33: n2 406d52bc (190 names), sp3 b1beb777, p1 (RunBoardProgram 53ed0c0a ok + updateOverlay, hash to come).
- QUEUE 33: + sp2 6b6d9805 (22 linked; check_vtables.py change read and ok). sp2 now EA libraries from 0x2BAC78, w15 game 0x220000-0x2BAC00, w08 below 0x170000 + the 16 zeros.
- LANDED 4b34c6f8 (2026-12-24): batch 32 (sp3 declarations, w15 13 linked units, camlook), 8173 of 8,279, 0 lost, gate 67a+b PASS.
- BATCH 32 pushed 4b34c6f8 (303 linked). BATCH 33 in gate68: sp3 b1beb777, sp2 6b6d9805, n2 406d52bc. Coming: p1 eec833ba, p2, w08, w15 7d72ecd0.
- USER 2026-12-24: "move them to naming and making it all human readable, a large part of some of it isnt how a human would write it" -> BULLETIN 182. n2 fe/ui/sound, p2 render/camera/object/animation/visualfx/video/bx/math, w08 ai/main/path/replay/input/world/intersect/util. Samples first, show the user.
- QUEUE 34: w08 83de337a (14 linked), p2 ef6d1a70 (rows), p1 (updateOverlay, RunBoardProgram; hash to come), w15 (loadstep.h, fe3dscene; to come). 16 zeros: w08 closed it, no source; units stay unlinked.
- USER QUESTION open: ALLOW 4: func_001B16F0, func_001B1278, func_001B0BB8 (results overlay, pointers to roster/results), getSharedShot__9cBxCamera (pointer to the replay camera). OUT: func_002A7FD8, func_002C2088. Patches notes/steering/p2-list2/.
- USER example for 182: ai/aggressionmanager initRelations (576 lines) = w08 sample. Long runs also: boarderanim 2021, surfprop 425, worldconf 352, bxps2tex 346, riderstats 252, speechevents 246, 2drender 132, ps2graphicsman 106, overlayman 68. My ruling: fold helper/macro allowed.
- QUEUE 34: + p1 67b2f71c (RunBoardProgram, updateOverlay: 8175 expected). ai/boarderrender three renders: dead store int i = count, OUT by the user rule on dead stores, not asked.
- LANDED f5364c8a (2026-12-24): batch 33 (sp2 22 linked units, n2 190 names, sp3 check tool), 8173 of 8,279, 0 lost, gate 68a+b PASS.
- BATCH 33 pushed f5364c8a (325 linked). BATCH 34 in gate69: p1 67b2f71c, p2 ef6d1a70, w08 83de337a (boardercollide by hand as in w08 8a9e5789). Next bulletin 184.
- USER 2026-12-24 on the 4 pointer functions: "ill allow it if there is enough evidence" -> per function, evidence needed (address kept in a register in retail + one independent sign + natural forms tried). p1 does it, I verify the instructions before merging. Conditional, NOT a blanket yes. func_002A7FD8 and func_002C2088 stay out.
- USER 2026-12-24: "enums and literal numbers seem to be an issue get someone working on them" -> n1 (a7d889fa3cb7da211, ~/tw/n1, branch n1-enums), notes/enums.tsv. Baseline f5364c8a: 3526 case <number>, 68 enums. Sample first, goes on meanwhile.
- QUEUE 35: n2 19cc787d (88 names + game modes at 406 places). USER QUESTION: data/lang/american.loc from their own disc for the text ids.
- 4 pointer functions decided by evidence: IN getSharedShot (lui of the camera before the flag), func_001B16F0 (32DB6C formed by itself twice, offset 0; same pointer in matching 0188). OUT func_001B1278, func_001B0BB8 (retail reads the results from gGameData elsewhere). Settled, do not ask again. p1 gates both for batch 35 -> 8177 expected.
- LANDED d1e99ff2 (2026-12-24): batch 34 (p1 2 matches, w08 14 linked units, p2 rows), 8175 of 8,279, 0 lost, gate 69a+b PASS.
- BATCH 34 pushed d1e99ff2 (8175, 339 linked). BATCH 35 in gate70: n2 19cc787d (merge a5062a31). Next bulletin 185. w08 sample 2522a27a read, good; riders are not all he.
- sp2 a1df6138 (7 EA lib units) SENT BACK: no new top-level asm (user rule EA code stays C), no invented smixto16 -> try sfft16 (SSX 3), functions from asm via linked_asm_funcs. DTSENC padding as top-level asm: no, on USER LIST. sp2 then links below 0x170000.
- QUEUE 36: p2 ace0a9c4 (render/2drender sample, 649->262, class c2DRender; read, ok; gated on f5364c8a). To come: w08 aggressionmanager (2522a27a + fixes), p1 (getSharedShot, 001B16F0), w15 loadstep, sp2 fix. p2 now: tVec4F/tARGB. Wide pass WAITS for the user on the style.
- USER 2026-12-24 "Yes, go ahead": style of aggressionmanager + 2drender approved, wide pass open for n2, p2, w08.
- USER gave the ISO for the loc files (Z:/Roms/.../SSX Tricky (NTSC).iso, read only): AMERICAN/CONSTANT/LETTER.LOC in decompAgent/disc and ~/tricky-disc-lang. constant.loc = EA names of all 3774 text ids. n1 does the enum. Next bulletin 186.
- QUEUE 36: + n1 6a675642 (courses, animation ids, trick names; 1,180 numbers). Rail BS/FS open question noted.
- LANDED 7ff20851 (2026-12-24): batch 35 (n2 88 names, game modes), 8175 of 8,279, 0 lost, gate 70a+b PASS.
- QUEUE 36: + p1 bfa8b77e (getSharedShot, func_001B16F0 -> 8177). createFrame + func_00204638 closed.
- BATCH 35 pushed 7ff20851. BATCH 36 in gate71 (6e2219ef): p1 bfa8b77e, p2 ace0a9c4, n1 6a675642, sp2 53764406; 345 linked, 8177 expected. sp2 next: 7 units below 0x170000. Next bulletin 187.
- QUEUE 37: w08 1d2dc3d3 (aggressionmanager sample, friend/rival proved).
- USER: pull from the ISO, CONFIG folder was an example -> ~/tricky-disc (config, camera, tutorial, archive_file_names.tsv), bulletin 187 (now used; push script 186). Next 188.
- QUEUE 37: + n2 2eaad281 (overlayman sample, 36 member names).
- LANDED b790d822 (2026-12-24): batch 36 (n1 enums, p1 2 matches, p2 2drender, sp2 7 linked units), 8177 of 8,279, 0 lost, gate 71a+b PASS.
- BATCH 36 pushed b790d822 (8177, 345 linked). BATCH 37 open on land/batch37 at 794fe6d9 (n2 2eaad281); waits for w08 90ebd325 (sample), then w15 0865e07c, sp2, p1. Port session told about b790d822.
- BATCH 37 in gate72 (ba34339f): n2 2eaad281, w08 d1664869, n1 cb0f3ea0 (word merge). Next bulletin 189. EA leftover bug: lessonman picks Unclassified/Unknown/None at random.
- QUEUE 38: p2 f031ce6d (tVec4F -> tARGB everywhere, gated on b790d822).
- LANDED 7fad53f0 (2026-12-24): batch 37 (n1 text ids, w08 aggressionmanager, n2 overlayman), 8177 of 8,279, 0 lost, gate 72a+b PASS.
- BATCH 37 pushed 7fad53f0 (8177). BATCH 38 open on land/batch38 at 7c135da5 (p2 f031ce6d); waits for sp2, w15, p1, n2 hand-ins. Next bulletin 189, gate 73.
- BATCH 38 in gate73 (c0891066): p2 f031ce6d, n2 8c18db08. Coming: sp2 ee477831, w15 e9a8b270, p1 85602ce2. Next bulletin 190.
- QUEUE 39: sp2 ee477831 (5 linked -> 350; conflicts linked_cxx.txt, sound/bxaudio.cpp). Decided: NO gap bytes from a config file, scriptnode/lessonman stay unlinked. sp2 next: EA libraries readable. Next bulletin 191.
- Port session asked for C-style pointer/int casts -> sp2 (first job), list of what stays in notes/pointer-int-casts.tsv; tell the port session (local_1ab0e37c) the commit + list.
- QUEUE 39: + p1 85602ce2 (rows only). p1 out of ideas on partials -> readable main/util/input/world, partials along the way.
- QUEUE 39: + n1 d78125e9 (pads, overlays, prizes, boards, surfaces, motion states); NOT c1e8b147 alone (rider names wrong in fe3danim, fix follows). sp3 draft: 102 partials same, 0 different (report to come).
- QUEUE 39: + sp3 8c2ef34a (partials_behaviour.md, tools/partials_check.py: 102 same). When pushed: tell the port session. sp3 on the 35 declarations.
- QUEUE 39: + w15 e9a8b270 (13 linked, icepick_init back to asm: 357; with sp2 362). markLoadStep in util/loadstep.h.
- LANDED 99fffdc9 (2026-12-24): batch 38 (n2 sound, p2 tARGB), 8177 of 8,279, 0 lost, gate 73a+b PASS.
- BATCH 39 in gate74 (aeae61e3): 85602ce2 8c2ef34a d78125e9 e9a8b270 ee477831 fa70694a. After the push: tell port session (partials_behaviour.md), p2 (loadstep.h). Next bulletin 192.
- gate74 of aeae61e3 stopped (intersect.cpp lacked util/surfprop.h, found by n2); restarted on a18c8ec7. Lesson: after merging several hand-ins run am_b39.sh-style build (-k 0) before the gate. C-style pointer casts: user asked, not allowed in .cpp; sp2 does all (~220).
- QUEUE 40: sp2 b332304a (pointer/int casts). List for the port: notes/pointer-int-casts.tsv (289, PC: = cuts). After batch 40: tell the port session.
- QUEUE 40: + n1 530db2db (conflict fe3dstates_options.cpp). EA bug: km/h and mph swapped while choosing (options screen), checked.
- LANDED 1df954b1 (2026-12-24): batch 39 (n1 enums, w08 boarderanim, sp2 and w15 linking, sp3 partials check), 8177 of 8,279, 0 lost, gate 74a+b PASS.
- QUEUE 41: p1 45ab6dbd (src/input named; 10 libpad names). Common ancestors with main: contains d78125e9.
- BATCH 40 in gate75: sp2 b332304a+6f984b59, n1 530db2db. Next bulletin 193.
- QUEUE 41: + sp3 06f0f5a3 (35 declarations, 0 repeated left; partials list: 8 rows with the pointer assumption, not 7). sp3 now audits names (name_check.tsv). Next bulletin 194 (gate75 writes 192).
- QUEUE 41: + n1 8113aab0 (memcard, announcer menu, DVD menu, difficulty). Finding: three save icons all ssx1.ico.
- Port boots to the front end (5e0b129). Findings in notes/port_findings.md, dealt out in 194. Next bulletin 195.
- QUEUE 41: + p2 69bc517d (render/ps2graphicsman, bxps2tex, bezierman, ds; gsregs.h own text; conflicts bxps2ds.cpp with sp2 casts, input/padcache + game.cpp between sp2/p1). After the merge build: tools/partials_check.py over all 102, compare with doc/partials_behaviour.md.
- LANDED 246feef7 (2026-12-24): batch 40 (sp2 pointer casts, n1 options and camera enums), 8177 of 8,279, 0 lost, gate 75a+b PASS.
- BATCH 41 in gate76 (ea9e3e12): sp3 06f0f5a3, n1 8113aab0, p2 69bc517d, p1 45ab6dbd. partials_check: 73 same as before; six hand rows stop elsewhere -> sp3. QUEUE 42: sp2 661fa2e5 (snd/mix), w08 c352f21a (w08 merges batch 41 itself first), n2 ui coming. Next bulletin 196.
- gate76 of ea9e3e12 FAILED at the link: sp3 put bxaudio.h into sound/musicsys (linked since 39), type infos. Fixed dbeb87f8 (gMusicScaling in musicsys.h), gate76 restarted. am_m40.sh now links too. QUEUE 42: + n2 02af3336, n1 702c58fd.
- 197: how to find false names (n1) + agent ids. Next bulletin 198.
- QUEUE 42: sp2 6986241e (contains 661fa2e5: snd/mix, snd/ps2/snddrv, snd/cmn). w08 has the pathempty -> pathedit* question (user).
- pathempty1-6 -> path/patheditor1-6 (descriptive; w08 found no proof for single files; user asked, told). For the USER LIST: best fit 6=patheditstart, 1=patheditcursor, 2=event, 4=node, 5=record, 3=menu; other fit 2=menu,3=node,4=record,5=shape.
- QUEUE 42: w15 8f306d1e (fe part 1) or a newer tip on 78d73de4. New split needed after merges that change ssxdvd.yaml (my scripts rm asm, ok).
- LANDED 78d73de4 (2026-12-24): batch 41 (p1 input, p2 graphics manager, n1 memory card, sp3 declarations), 8177 of 8,279, 0 lost, gate 76a+b PASS.
- QUEUE 43: p1 4a46c0af (util); w08 course records + patheditor + path + replay; shiftJISToAscii partial now DIFFER in partials_check (shift), sp3 to check.
- BATCH 41 pushed 78d73de4. BATCH 42 in gate77: n2 02af3336, sp2 6986241e, w15 8f306d1e, n1 d8fbca12. Next bulletin 199.
- QUEUE 43: + sp2 d8dfa7d1 (dts, coda, mem, shape, codecs). After the merge: partials_check --list (sp3) incl. SNDSTRMI_create, SNDPKTPLAY_create, SNDPLATFORM_init, memalloc. Port on 246feef7 (batch 40), 180 -> 58 patched files.
- QUEUE 43: + w15 2dcc32ea (contains 8f306d1e; new: ePadKey).
- QUEUE 43: + p2 ac8c1582 (rest of render, InGameLoad debug texts, DMA_TAG cast fixed).
- QUEUE 43: + n1 47acfaaa (sound presets, debug menus, animbank modes).
- QUEUE 43: + sp3 7f810db6 (partials_check --list, docs). NAMES: 1 of 150 false (0.7%); 25 false rows of ~4100, owners have them. For SSX 3 manager (when next in touch): startBlack/ScreenFade/SetScreenBrightness in ps2graphicsman.h are a blend of the new picture over the last one, name probably false there too.
- LANDED b76e8818 (2026-12-24): batch 42 (n2 ui, sp2 EA SND, w15 fe, n1 enums and speech), 8177 of 8,279, 0 lost, gate 77a+b PASS.
- BATCH 42 pushed b76e8818. Merging 43 on land/batch43: 7f810db6 d8dfa7d1 47acfaaa 2dcc32ea ac8c1582. Weekly limit 85% (user told).
- BATCH 43 in gate78 (71b4f3ba). QUEUE 44: p1 util (merging n1 enums), w08 records+patheditor+path+replay, n2 main, w15 fe states. Next bulletin 200.
- QUEUE 44: w08 796ca574 (records, intersect, path, patheditor1-6). When pushed: tell port session which record names stayed (meshrecord.h, animrecord.h, instancerecord.h).
- w15 does the tree-wide fe renames (cFE3DThing/cFE3DWidget): src/fe, ui/uidef.h, ui/uilistops.h, ui/fe3dgroup.h closed to others until on main.
- LANDED 59dec582 (2026-12-24): batch 43 (p2 render, sp2 mem and shape, n1 sound presets, sp3 name check), 8177 of 8,279, 0 lost, gate 78a+b PASS.
- BATCH 43 pushed 59dec582. land/batch44 open.
- QUEUE 44: + n1 66f32195 (texture formats, hit types, finish/rail/spin steps).
- QUEUE 44: + sp2 ab661967 (realcore). Merging n1 66f32195 + sp2 on land/batch44.
- QUEUE 44: + n2 (dd578323 or newer: SWAP_PLACES to be written out, 5 uses < 10; merge with land/batch44).
- land/batch44 = 6770c0ba (n1 66f32195 + sp2 ab661967), built + linked OK. Waiting for the gated merges of w08 (205fb3f7), p1 (838961b2), n2 (on 2698389b); no gate79 before they are in.
- Merging w08 205fb3f7 on land/batch44 (6770c0ba).
- Bulletin 200 written (claim enums). Hit types: n1's names kept. Next bulletin 201.
- QUEUE 44: + p2 919953c8 (camera, sp3 false names).
- n1/w08/p2 settled: replay commands = w08, camera cues = p2. sp3 checks all no-callers claims (j as well).
- land/batch44 = 4c690546 (+ w08 205fb3f7) built + linked OK; merging p2 919953c8. Left: p1 838961b2 (overlap boarderrender.cpp), n2 4503ed87, both in their gates.
- QUEUE 44: p1 838961b2 gated (replaces 4a46c0af).
- + p2 919953c8 built + linked. Merging p1 838961b2.
- QUEUE 44: + w15 1b3ff02f (tree-wide fe renames), after p1 and n2.
- land/batch44 = 2274ed8a (+ p2 919953c8, p1 838961b2) built + linked OK. Merging w15 1b3ff02f; then n2 (d64504e1, in its gate).
- n2 d64504e1 gated, last part of 44. gate79/push79 prepared (bulletin 201).
- + w15 1b3ff02f. Merging n2 d64504e1, then gate79 by itself if it links.
- QUEUE 45: n1 00b1a620 (tHeat, tStartPrompt, speech bits).
- QUEUE 45: + sp2 17ea4228 (lib/path, spch, huff, gamesock; restores SNDDRV_queuetransfer 84.76 -> 87.86, fell in batch 42). sp2 next: libc__strlen/strstr/atof after 44, then video, bx, math, visualfx (from p2). p2 keeps object, animation.
- LANDED c88c3ff7 (2026-12-24): batch 44 (w15 fe, n2 game data, w08 course records, p2 camera, p1 util, sp2 realcore, n1 enums), 8177 of 8,279, 0 lost, gate 79a+b PASS.
- BATCH 44 pushed c88c3ff7. Merging 45: sp2 17ea4228, n1 00b1a620.
- 45: sp2 17ea4228 merged; n1 merges c88c3ff7 into 00b1a620 itself (tHeat against n2's tRivalRace).
- land/batch45 = 2f73a00b with sp2 17ea4228.
- QUEUE 45: + w08 e9b3de08 (replay, ai 1, ridermetrix).
- tCollideInfo: p2 (intersect/intersectinfo.h) stays, p1 drops ai/collideinfo.h. Merging w08 e9b3de08 on land/batch45.
- QUEUE 45: + n2 b2f91483 (main: game, application, load*, module slots, buckets).
- QUEUE 45: n1 8a7e6135 gated on c88c3ff7; n1 merges n2 b2f91483 next, use that tip.
- + w08 e9b3de08 on land/batch45; merging n2 b2f91483.
- land/batch45 = 9f704d0e, n2 b2f91483 in. Waiting: n1 (merge with n2), w15, p2, p1, sp2 libc names.
- QUEUE 45: sp3 1e1de782 (verify_change.sh side by side; includes 7f810db6 in 43). Run gate a with the OLD script, b with the new one.
- QUEUE 45: + p2 4e591628 (object, ps2lensfx, tCollideInfo). drawSun 68.32 -> 77.58.
- + sp3 1e1de782 on land/batch45; merging p2 4e591628.
- BATCH 45 in gate80 (5934bb6d: sp2, w08, n2, sp3). p2 4e591628 merges it itself, for 46 with n1 8de7ba94, w15, p1, sp2 fbf14800. Next bulletin 203.
- QUEUE 46: n1 8de7ba94 (gated on c88c3ff7, has n2 b2f91483).
- QUEUE 46: n2 7496b1a0 first (on 5934bb6d), then n1 8de7ba94.
- QUEUE 46: p1 e02b5d43 after p2 (p1 merges p2s new tip).
- LANDED 1f1212a7 (2026-12-24): batch 45 (w08 replay and ai, n2 main, sp2 EA libraries, sp3 faster gate), 8177 of 8,279, 0 lost, gate 80a+b PASS.
- BATCH 45 pushed 1f1212a7. Merging 46: n2 7496b1a0, n1 8de7ba94.
- n1 done with enums (a15b9df1). BULLETIN 203 (no stash). Next bulletin 204.
- land/batch46: n2 7496b1a0 + n1 8de7ba94 built + linked; merging n1 a15b9df1.
- QUEUE 46: p2 fe769d00 (gated on 5934bb6d), p1 follows with a merge of it.
- Merging p2 fe769d00, then w15 272550a4 on land/batch46.
- BATCH 46 in gate81 (468f3725: n2 7496b1a0, n1 a15b9df1, p2 fe769d00, w15 272550a4). QUEUE 47: p1, w08, sp2, sp3. Next bulletin 205.
- QUEUE 47: p1 a4eea77a (contains p2 fe769d00), gated on 1f1212a7.
- QUEUE 47: n2 293cfb96. n2 keeps speechevents/ssxSpeech; p1 has the small sound files + icepick.
- QUEUE 47: sp3 efc9ec67 (partials docs, tool error).
- QUEUE 47: sp2 722df38c (video, bx, math, visualfx half, libc names, FXTEX_*).
- LANDED e687a02f (2026-12-24): batch 46 (p2 object, w15 fe, n1 race steps, n2 sound names), 8177 of 8,279, 0 lost, gate 81a+b PASS.
- BATCH 46 pushed e687a02f. Merging 47: sp3 efc9ec67, n2 293cfb96, sp2 722df38c; then w08 (has p1 a4eea77a).
- land/batch47 = 418fdd5f (sp3, n2 293cfb96, sp2 722df38c).
- BATCH 47 in gate82 (418fdd5f). QUEUE 48: w08 (with p1 a4eea77a), n1, p2, w15, n2 598750a2, p1 sound, sp2. Next bulletin 206.
- QUEUE 48: w08 121c64b9 gated on 1f1212a7; w08 merges 418fdd5f and gates again.
- PORT findings 2 (character select reached): 0x00163B10 -> n2; sizeof in sinit16/ut/xa, spktplay -> sp2; tARGB alignment stays with the port unless retail proves it.
- QUEUE 48: p1 9fd21e34 (sound). p1: deg2rad/kph2cps approved, notes/degrees.tsv.
- n2: 16 of 31 uncalled speech events named from the disc's speech.big, PlayFinishLine was false (PlayReset); 15 stay func_. Path events 19-22 passed to w08.
- QUEUE 48: p2 ba9c5a33 (animation).
- LANDED c392709e (2026-12-24): batch 47 (sp2 video, bx and math, n2 sound numbers, sp3 docs), 8177 of 8,279, 0 lost, gate 82a+b PASS.
- BATCH 47 pushed c392709e. Merging 48: p1 9fd21e34, p2 ba9c5a33; then w08, n1, n2, w15, sp2 as they come. Next bulletin 206.
- land/batch48 = b400d151 (p1 9fd21e34, p2 ba9c5a33).
- READABILITY (sp3, e687a02f): 99/150 read naturally (66%); >40 lines 2/17. notes/readability.md, patches per owner in notes/readability/.
- BULLETIN 206 = readability work order; next 207. USER LIST: blocks repeated fewer than ten times (rankRiders 9, RenderLineStrip 3) stay written out; ask at the end whether to fold them.
- BULLETIN 207 = degrees; next 208. Merging p1 1843b93e into 48.
- Merging w08 2bced867 into 48.
- Merging n1 265475b4 into 48.
- n1 265475b4 in 48 (cmpturn by hand), then n2 dced0603.
- BATCH 48 in gate83 (41ed31c3). QUEUE 49: n1 flags of new FIRST, then w15, sp2, w08 path, p1 motion/control degrees, p2 markers, n2. Next bulletin 209.
- BULLETIN 209 = flags of new (n1, gating on 41ed31c3); next 210.
- QUEUE 49: p1 94f31dd0 (motion/control degrees, lessonman) after n1's flags.
- QUEUE 49: sp2 58e150cb.
- LANDED dc23fb2d (2026-12-24): batch 48 (w08 and n1 riders, n2 speech, p1 sound and degrees, p2 animation), 8177 of 8,279, 0 lost, gate 83a+b PASS.
- QUEUE 49: p2 332a4bf3 (render, camera).
- BATCH 48 pushed dc23fb2d. USER QUESTION: macros for fewer than ten large equal blocks (WriteVu1ProgramSetup 5/4/4/2, rankRiders 9, RenderLineStrip 3). ANSWERED: yes, from three (BULLETIN 210).
- BULLETIN 210 = folding from three, five lines or more (user); next 211.
- Merging 49: n1 07fb51b9, p1 94f31dd0, sp2 58e150cb.
- 49 = 37954712 (n1, p1, sp2) built OK; adding w08 0ac43cae.
- BULLETIN 211 = func_left.tsv; next 212. FUNC_ LEFT: 1,074 (60 nameable, 309 library, 612 compiler, 93 unknown). sp3 waits for 49 (second measurement).
- BATCH 49 in gate84 (4f8b3498). QUEUE 50: p2 (332a4bf3 and markers), w15, n2, p1 surfprop, n1 loops, sp2 libs. Next bulletin 213. After the push wake sp3 (second measurement).
- BULLETIN 213 = w15's names; next 214. w15 merges 4f8b3498 and gates; then 50.
- QUEUE 50: n1 6765a7d1 (rankRiders, 12 loops).
- QUEUE 50: n2 dd16d0c6 (SayTrick lines, spinner slots).
- BULLETIN 214 = weekly limit 95% at 21:35, resets 2026-12-30T03:00Z. ORDER: push 49, then 50 = p2, n1 6765a7d1, n2 dd16d0c6, w15 (merge of 49), p1. sp3's second measurement after the reset. AFTER RESET: read this, BULLETIN 206, 210, 211, notes/r3-*.md.
- LANDED 4fd19636 (2026-12-24): batch 49 (n1 memory flags, p1 and w08 degrees, w08 path and replay, sp2 textures), 8177 of 8,279, 0 lost, gate 84a+b PASS.
- BATCH 49 pushed 4fd19636. Merging 50: n2 dd16d0c6, n1 6765a7d1; then w15, p2, p1. Next bulletin 215.
- p1 f5f7ce42 (surfaces, util, world) into 50.
- USER (2026-12-24): once all have stopped, tell SSX Universe Manager (local_1ab0e37c-e45f-46d6-b740-b4835804a435) that it can take the latest commits: hash of main, what is new since its pin (b40/48), what renames touch the port. LAST STEP after batch 50 is pushed.
- p2 7b901e41 gated on dc23fb2d; its merge with 4fd19636 is in gate, hash comes.
- into 50: 5dca0d95
- into 50: 5959f798
- into 50: acead0c4 47bb8ade
- into 50: 47bb8ade
- into 50: b73ab284
- into 50: 021433a1
- BATCH 50 in gate85 (28f53cf5), all workers stopped. After the push: tell SSX Universe Manager. Next bulletin 216.
- LANDED ce563e75 (2026-12-24): batch 50 (w15 front end, p2 state markers and VU1 setup, w08 rider code, sp2 libraries, n1 comments, n2 sound, p1 surfaces), 8177 of 8,279, 0 lost, gate 85a+b PASS.
- BATCH 50 pushed ce563e75 (8,177, 0 lost). Unknown 707, func_ 1,142. ALL STOPPED 2026-12-24 ~21:50. SSX Universe Manager told to take ce563e75. AFTER RESET (2026-12-30T03:00Z): wake n1 n2 p1 p2 sp2 w08 w15 with BULLETIN 215, sp3 with the second measurement; land/batch51 is ready.
- USER 2026-12-24: n2 stays stopped until the user says so (not automatically after the reset). Ask before waking the others too.
- Notes and documents sent to the Tricky manager: Z:/Handoff/agent-control/tricky-2026-12-24/notes-ce563e75 (387 files).
- Tricky manager can't reach Z:. User OK'd: notes pushed to branch notes (2e9be94a, orphan). DELETE that branch before the repo goes public.
- 2026-12-25 09:35: USER: go on with naming and readable code (this is the go-ahead for all, n2 too). Weekly limit 6%. Woken with BULLETIN 216: n1 n2 p1 p2 sp2 sp3 w08 w15. Next bulletin 217, next gate 86, batch 51 on land/batch51.
- 2026-12-25: second measurement ce563e75: 77% of the old 150, 79% of 150 new (lines 51/59%), long ones 12 of 34. Next bulletin 218.
- sp3 finished 2026-12-25 (396 names of batches 49/50 read, 1 false group: trail Left/Right, w08 fixes; 6 rows for n2, w15). sp3 idle, next: third measurement with a NEW sample after batches 51/52, and doc/partials_behaviour.md names c88c3ff7 as its state.
- into 50: 8b3c016a
- into 50: 8c7c850a
- into 50: 6fe584f2
- into 50: abc04062
- into 50: c45627bf
- into 50: c8c274e4
- into 50: 00e24a06
- into 50: 3968ebc1
- into 50: fd24cfdd cb670ed2
- p1 fd24cfdd, n2 cb670ed2 handed in, into batch 51. Both idle until 51 is on tricky-base: next p1 = animation + bxps2tex, n2 = ps2graphicsman/render rest with p2, or overlayman with w15.
- into 50: fd24cfdd cb670ed2
- into 50: 1b688493
- sp2 71be4e33 held for batch 52 (contextMasks out, __pure_virtual in).
- into 50: 0ba9a93b
- BATCH 51 in gate86 (42e1268e). Next bulletin 220, next gate 87, batch 52 on land/batch52.
- LANDED 96f48393 (2026-12-24): batch 51 (sp2 library names, n2 sound and lessons, n1 main, p1 objects and input, w15 menus, w08 riders, p2 render and camera), 8177 of 8,279, 0 lost, gate 86a+b PASS.
- LANDED 96f48393 batch 51, percentages: fell 0, rose 0. BULLETIN 220: variables round. Next bulletin 221, gate 87, land/batch52. Universe: tell about padding members removed (p1), new small headers.
- into 52: 9e6aa579
- into 52: 3cf3de84
- into 52: dc982604
- into 52: 97d13cc9
- into 52: 927da1b2
- into 52: 5829d13c
- into 52: 4ff9acf3
- into 52: ea7dc76e
- into 52: 3cf60980
- into 52: 128d4e46
- into 52: 35e651b7
- into 52: 229bac9d
- into 52: df1f14a0
- BATCH 52 in gate87 (c916ba14). Next bulletin 222, next gate 88, batch 53 on land/batch53.
- LANDED 8d6d8150 (2026-12-25): batch 52 (variables of all owners, full reads of main, sound, util, world and the libraries), 8177 of 8,279, 0 lost, gate 87a+b PASS.
- into 53: a0857515
- into 53: e769a700
- into 53: 7f876898
- MEASURE 3 (2026-12-25): 85% functions / 74% lines weighted (before 80/59); long 14 of 24. BULLETIN 222 hands out the rest. Next bulletin 223, gate 88, batch 53.
- into 53: 00bf65bb
- into 53: a928aa13
- into 53: 80a52d22
- into 53: f6cd0638
- into 53: 5d17bf30
- into 53: ae1dbe69
- into 53: c1d522aa
- NEVER publish notes/triggers_by_object.tsv (EA's object names from the disc): leave it out of the branch notes and of Z:.
- into 53: 9b7a1a89
- into 53: 5bbb47f1
- into 53: 0fdf8507
- into 53: 8bd54479
- into 53: d5f2c783
- into 53: 3dfab444
- BATCH 53 in gate88 (f0c902a9). Next bulletin 224, next gate 89, batch 54 on land/batch54.
- FOR BATCH 54: p1 719ef9d3, n1 b0ff71b5 (gated on 8d6d8150); sp2 9dd43c77 comes joined with batch 53 by sp2.
- USER LIST: tLightMats::getMatrices() (p2 9dd64b49), accessor of our own with 6 uses, hands over the pair of matrices.
- FOR BATCH 54 also: p2 9dd64b49 (through sp2, which joins it with 9dd43c77 and batch 53).
- LANDED ea1480ac (2026-12-25): batch 53 (full reads of all folders, draw layers, sound triggers named from the course files), 8177 of 8,279, 0 lost, gate 88a+b PASS.
- into 54: 719ef9d3
- into 54: b0ff71b5
- into 54: b31effd3
- into 54: ea66110c
- into 54: cf1acc10
- MEASURE 4 (2026-12-25, batch 53): weighted 89% functions / 82% lines (before 85/74, 80/59); long 30 of 38; ceiling about 92% / 85% because of the match. sp3: no further full pass is worth it, only the list in readability.md section 9. n1 does that list in one commit; then batch 54 closes the readability pass, then the USER LIST goes to the user.
- In batch 54: p1 719ef9d3, n1 b0ff71b5, n2 b31effd3, w08 ea66110c, w15 cf1acc10, sp3 4d169adf. Coming: sp2 (with p2 9dd64b49), w15 comments in headers, n1 list of section 9.
- Next bulletin 224, gate 89, batch 54.
- into 54: 4d169adf
- into 54: 8a1b8c99
- into 54: 00363a27
- n1 e63b9a39 accepted without its macro SCALE_VOLUME_OR_RETURN (hides a return and members, against BULLETIN 210); my commit f82981da42a55f478aa617ecc43798aa222372ae on top puts bankmonitor.cpp back. Only w15's header comments are missing for batch 54.
- into 54: f82981da42a5
- USER LIST written: notes/user_list.md (sp3, 11 questions). Asked the user 2026-12-25 whether to follow all recommendations; NO answer yet, change nothing from section A before it. Small clean-ups for a worker afterwards: math3d asm helper, checkLanding sequences, floatBits twice, comment on numrequests.
- into 54: eb58d67d
- into 54: eb58d67d
- BATCH 54 in gate89 (b6297bea). Next bulletin 225, next gate 90, batch 55 on land/batch55.
- LANDED 74cfed23 (2026-12-25): batch 54 (double types, light and colour names, match comments, closing list of the readability pass), 8177 of 8,279, 0 lost, gate 89a+b PASS.
- USER 2026-12-25 on user_list.md: yes to all 11 'if you believe it's all accurate' (BULLETIN 225). sp3 does it on 74cfed23, w08 checks the evidence of points 1, 2, 4 on its own. Batch 55, next bulletin 226, gate 90.
- RULING after w08 check (r3-w08.md): poseBoard and SNDSYSI_timerservice out, expected gain 8 (5 DTSENC, queuetransfer, DeciHandler, onShow). Tell the user with batch 55.
- USER 2026-12-25: 'do the variable names, but check that everything is actually being counted' (BULLETIN 226). n1 = tool, n2 + p1 = names. SSX 3's graph may have the same fault (its scripts/matching_report.py is the model): tell its manager when next in touch.
- into 55: 843e2030
- BATCH 55: p1 843e2030 (4 members named, 14 padding out, 121 stay), sp3 68bae385 (+7: 4 DTSENC, queuetransfer, DeciHandler, onShow; 8181 -> 8188). Read by me and ACCEPTED: match rule f1570dae (more than one filler nop counts only if the compiled object has exactly the same before its next function, checked by two tools) and ALIGN_TO_16 in eeasm.h (dtsencoder only). quantize10bit doesn't fit (retail 2 nops, the line gives 1). Tell the user both.
- Missing for batch 55: n1 (count of variables), n2 (133 variables, members). Expected gate line 8181 -> 8188.
- into 55: 68bae385
- n1 d80564af: variables 878/1,795 (48.91%) -> 1,896/1,941 (97.68%); without vtables/type info 1,093/1,138 (96.05%); each name once 675 named, 45 not (about 94%); members 5,647/5,910 (95.55%). Accepted for batch 55. Tell the user that 97.68% isn't hand-naming. n1 follow-up: 7 functions counted as named by mistake, blockPools' mark.
- into 55: d80564af
- into 55: d439e25d
- into 55: 6c7ff159
- BATCH 55 in gate90 (bd0bb6ef). Next bulletin 228, next gate 91, batch 56 on land/batch56.
- LANDED 32a9e58f (2026-12-25): batch 55 (seven matches, count of names, last variables and members), 8184 of 8,279, 0 lost, gate 90a+b PASS.
- BATCH 55 LANDED 12:51: main 32a9e58f, 8,184 of 8,279 (98.85%), 95 partials, gate 90 a+b PASS, 0 lost. Variables 98.09%, 96.75% without the compiler names; members 96.21%. All workers paused; nothing open with the user. Later: D_00338228 and D_0033F0AC are compiler flags, no variables (n2).
