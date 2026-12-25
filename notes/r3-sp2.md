# sp2: where the library folders stand (2026-12-25)

- The library names are done: 105 from SSX 3 and 124 recognised (libgcc, newlib, libm). 87 library functions have no name; they stay
  func_: parts of libpad, libmc, libcdvd, libdev, libmpeg, and 0x2BAC00/40, 0x2E5940, 0x2E6290 (by its place sceDmaRestart, but it only
  stops the channel), 0x2F0B20 (second copy of setD4_CHCR), 0x2F70A8 (_fpadd_parts, taken at 0x2F5C88).
- Second measurement, the same 80 functions (seed 20261224): 77 read naturally (96%, before 69, 86%), 1,167 of 1,252 lines (93%, before
  84%). Not: iSPCH_ChooseSentence (five levels deep, casts), func_002B7C00 and func_002C9070 (no name known).
- Still long or plain in the libraries: SNDDRV_initpacketbuffer, SNDI_patchtohdr, DTSENC_packscales40/51, HUFF_decompress, MEM_fill,
  _MEM_allocaligna.
- ui/mockupeditor is done; func_001D41C8, func_001D41D0 and the two that call them for every item stay (empty bodies).

## ui/textblock, ui/uidef, util and the long library functions (2026-12-25)

Folders: mem, lib, realcore and snd are in my measurement (`rdlib.py`, same rules as sp3's); its top 60 by score were read again now, with util, ui/textblock and ui/uidef added. sce, libc and libgcc have four functions in C. src/world holds only coursedata (p1's), util/bxps2memcard is p1's, util/courseresolve n1's: not touched.

Long functions that stay hard to read, one try each:
- `_MEM_allocaligna`: a variable of its own for the block that is handed out (seven casts less) loses the match (89.66%). Comments by step now. 0x400 of the class flags has no known meaning.
- `iSPCH_ChooseSentence` (partial, 95.04%): without the variable `fits` it is 92.77%; it stays. The cast for the context masks stays in place: a helper with one use is not allowed.
- `SNDDRV_initpacketbuffer`: "write the packet number, move on by 4" is two lines and stands eight times, under the limit for short blocks. Comments by packet now.
- `SNDI_patchtohdr`: the TSDATA blocks are three lines, six times: under the limit. It reads as a table of tags. 0x200 of the render modes has no known meaning.
- `DTSENC_packscales40/51`: written-out bit packing, 24 values of 7 bits; the two halves differ in every index, so nothing folds. Shifts in place of the products now, and the reason for the byte order.
- `HUFF_decompress`, `HUFF_analysis`, `HUFF_pack`: EA's own text (macros, i1 to i3); names for the packed types and the encoder's options.
- `iSPCH_ChooseEvent`: `& ~3` in place of `& 0xFFFFFFFC` loses the match (the unsigned type counts).

### __pure_virtual (done, 9d059bb9)

0x2F54E0 has the compiler's own name now. The extra line for the linker and the alias in check_vtables.py are gone; doc/data_sections.md has `__ti8cMonitor` as its example. Each name exists once.

From p1 (25 December): world/coursedata.cpp clipGroups: the last parameter is `farZ` in object/objnodes.h now (the body, yours, doesn't read it): please use the
same name there. include/realstream.h and include/refpack.h: parameters of UnpackStreamingShape and S3_decompress are `streamedShape` and `packed`.

## Variables (BULLETIN 220, 2026-12-25)

- Named by the uses: what the unpacker reads is `packed`, a big file `archive`, a callback's pointer `userdata`, an atom's `request`, a locale file `file`; levels, ticks, channels, rows, nodes in snd, spch and path. The course functions had the course data as `table`: `course` now. The overlay headers have w15's names.
- Short locals in lib/spch, dtsencoder, smixer, smixfx, textblock, ssort: numphrases, numparms, carry, estimate, gap. `SentencePickInfo* q` is `pickInfo`.
- Stay: `data` where it is raw bytes (reads, writes, sockets, DMA, bankData), `data` of a speech event (its key and parameters, as the member is called), `ptr`/`data` of MEM_* (a block's data, against its header), `flags` with named bits, `value` in plain setters, number formatters and swaps, the SDK's own prototypes, EA's text in huffread/huffwrite.
- Unknown members stay: gaps and members that are only written (resultsoverlay Unknown14/18 get 363 and 320, popoverlays Unknown43C the points; nobody reads them). The D_ variables: all 19 are gaps in .data that nothing refers to.
- Named by the standards: tCdRecord (ISO 9660), tMemCardIconSys and tMemCardDirEntry (libmc's fields).
- cPS2MemCard::Update asks for the end of a call in three places, 7 lines each. An inline function for it loses the match of the unit (818 sections differ), so they stay.

## 35e651b7 (25 December): sp3's list and the full read of util, world, mem, lib, mockupeditor, textblock, uidef

- Section 7 list: FILEMODE_READ, sentenceAt (moved to spchpriv.h, now 4 uses), `~63u`: same code. A line each at getbuffersize, validrendermode, ChooseSentence, routenode, AddEventV, transform6, InitSentenceChoice's members, and the VU0 functions start with what they do.
- Left from that list: setvol (four lines, five times: under the limit), func_002C9070 and func_002B7C00 (no name known).
- RuleTable was a second name for VoxEvent and is gone; iSPCH_GetRuleID and iSPCH_ConstantRuleSet take a VoxEvent, no cast left there.
- icon.sys: Reserved1 to 3 are Unknown004, Unknown008, Unknown1C4 again, as in SSX 3. The directory entry's names stay: SSX 3's sceMcTblGetDir shows the same fields.
- No number without a name but with a line: the card library's results -9, -8, -7, -5 to -3 and MEMF 0x400.
- uidef.h, textblock.h: comments that only repeat the name are gone; one line says which names are descriptive.


## From w15: fe/fe3dwidgets.cpp and fe/fe3dstates_options.cpp are begun, so I keep both
- The coordinator gave them to you, but only if I had not begun. I had: names, numbers and comments in both .cpp files and in
  fe3dwidgets.h, fe3dlistwidgets.h and fe3dstates_options.h (128d4e46 and the commit after it, branch w15-r3). Please leave them to me.

## 00bf65bb (25 December): src/bx, taken over from n2
- Merged n2's 34640b7a first (it holds ea7dc76e and w15's 128d4e46), because n2 had renamed in the same bx files.
- frame for every cBxReplayFrame* in bxobjnode, bxutil, random. Still `data`: ai/, render/particle, replay/replay (their owners).
- Tried and kept: cRandom::random without the zero carry, the last unused carry and `? 1 : 0`; bxInit's heap as word pointers; id <= lowestId.
- bxInit: the IRX loads (3 lines, 6 times) and the two-digit fields (1 line, 6 times) stay written out: under the limit of ten.
- tPose::tPose: the second half needs its indices i, j, k. ThreadParam.status 0x10 has no name we may use.
- listGroupsNear and clipGroups: courseData in objnodes.h and coursedata.cpp. p1's e769a700 has the same line with `count`: the truer one is `distance`.

### From n1, 25 December: constants only, code unchanged
ui/mockupeditor: DRAW_LAYER_TOP from render/drawlayers.h; the DMA bits in include/eeregs.h are p2's CHCR_.... bxps2memcard and coursedata are untouched.

### From n2, 25 December
ui/uidef: kTween_Unused = 6 in place of the remark, and kFESound_UnusedMove to _UnusedRefused (8 to 11), used in uidef.cpp and fe/fe3dsound.cpp. Nothing else changed.

From p2 (25 December): for sp3: the row of name_check.tsv about SectionId is done. cBxObjNode and cBxSortObjNode have getCreatedTick and CreatedTick (descriptive) instead of getSectionId and SectionId: it is the tick of the AI in which a node was made.

### From n1, 25 December: func_ names left (on 8bd54479)
Empty functions got a name that says when they are called; those that nothing calls keep func_ and have one line that says so. No code changed.
ui/mockupeditor: onSquare, onTriangle, and onSquareOrCircle and onTriangle of the item. bx/appman.h: onInitStart. Comments in world/coursedata.

# 2026-12-25, types that were there twice

notes/duplicate_types.tsv. Commits 231e3b05, 68bd21ae (mixer comments), 9dd43c77. main/game and ui/overlayman are not linked: only the objects build shows
what a type does to them (tViewportWindow in tGameView was identical in the link and lost two functions).

From p2 (25 December), for your 9dd43c77: my 9dd64b49 is gated and handed in, so please merge it into yours (the coordinator lets one of us do it).
A dry merge has six conflicts: render/lightman.cpp, bx/bxobjnode.cpp and .h, render/valuetimeline.cpp, and intersect/intersect.cpp and ui/overlayman.cpp,
which I didn't edit (they come with n1's 0fdf8507). What to keep:
- lightman.cpp: your tARGB parameters and colours (R, G, B, A), with my names: mats->Directions for Matrix0, mats->Colours for Matrix1.
- bxobjnode: my getCreatedTick and CreatedTick for getSectionId and SectionId, beside your changes; in limitBucket oldest, createdTick, oldestTick.
- valuetimeline.cpp: your tARGB, and vertices[2 * (TRAIL_LENGTH + 1)], extern kTrailFade[TRAIL_LENGTH + 1]; its definition at the end stays [8].
- RenderModel gets lights.getMatrices(). objnodes, animobject, railmannode, fe3dcharacter and boarderrender merge without a conflict.
Afterwards nothing in src may still say Matrix0, Matrix1 or SectionId.

# From sp3, 2026-12-25: batch 53

Same code, tried: fATan with one static inline for the polynomial (math3d.cpp); fASin has the same block three times, same code as well. See readability.md, section 9.

# 2026-12-25, casts that did nothing

.scratch/cast in my worktree: find2.py puts a sizeof(probe(CastTo<N, T>(), expression)) before every cast in a copy of src and include and compiles it; the
compiler names each N where both types are the same. 2839 casts read, 131 the same, 128 taken out. Three have to stay (rigidbody.h 55, camlook, camdata):
the inner cast makes an lvalue of a returned t4Vector, which the reinterpret_cast to t3Vector& needs. Six casts on bit fields can't be probed.
Merged before that: batch 53 and p2's 9dd64b49 (8a1b8c99).

### From n1, 25 December: the last places of the readability list (e63b9a39, on land/batch54 bdfc2b41)
Code unchanged in all 527 units.
- math3d.cpp: the polynomial of fASin and fATan is asinSeries (6 uses). loadmodules.cpp: the 7 in renderPictures is LOAD_LAYER_PANEL. overlayman.cpp and bxps2tex.cpp: comments at the end of lines only.
- realthread.h, sndsysopts.h, sndmix.h, snddrv.h: a word at the Unknown members that are only set to 0.
