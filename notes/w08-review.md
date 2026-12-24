# Review of w08's own commits (lines at 18b99a6b), 2026-12-23. No behaviour difference found.

Fix in the rebase:
1. tu_001EA408.h:43, 69, 97: second, different tLensHalo, tLensSun and cLensFXObjNode; object/lensfx.h has them. Merge into lensfx.h and
   include it. tViewInfo duplicates its tLensView.
2. tu_001EA408.h:10: loose `extern "C" sceGsSyncPath`: move it to include/libgraph.h. Line 11: include render/dmautil.h for sendGifDma.
3. replayoverlay.cpp:435: `int steps = 10;` steers: divide by 10 in place.
4. replayoverlay.cpp:1445: retail forms the table address, then adds 0x27DC: use D_0032B390.getRoster() (bulletin 36); it may match.
5. Partials without the percentage comment: splinepathnode.cpp:182; tu_00201B50.cpp:118; tu_001EA408.cpp:64, 206, 288.

Clashes with main (927d4855):
- gamedata.h roster: main has Unknown330 as int and Unknown334 as char[8]. Split it into int Unknown334; char Unknown338[4]; Modes stays at 0x33C.
- getRoster() and EA::Math::fATan (main: func_002510F8__Ff) come with w10's and w09's commits.
- RenderModel takes tModelRecord* on main: drop the cast at splinepathnode.cpp:257.
- tInstanceRecord: same offsets, but m_fvMin/Max are t3Vector now.
- tu_00201B50.{h,cpp}: main has its own versions of five bodies.
- Signatures differ: 178680, 190C40, 190C70, 19D568, 19D6E0, 1A9F80, 13B758.
- cReplayOverlay's names are cReplayControlOverlay on main: 1EC6E8, 1EC7D8, 1EDED0, 1EE660, 1EE6E8, 1F07D8 to 1F07F8. Also 1EAB88, 1F0598.
- Textual conflicts in ai.h and symbol_addrs.txt.

Can follow:
- splinepathnode.h:73: the comment gives wrong destinations (0x10 to 34, 0x14 to 38, 0x24 to 3C).
- splinepathnode.cpp:162, 164: kPi. :253: a matrix cast to tInstanceRecord*.
- replayoverlay.cpp:770, 886: 0.93333334f is 448/480.
- One-use locals: tu_001EA408.cpp:104, replayoverlay.cpp:459, 1200.
