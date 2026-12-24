# Review of w05's second batch, 130216e9..92d7fbe0 (lines at 92d7fbe0), 2026-12-23. No behaviour errors found.

Fix in the rebase:
1. tu_00198810.cpp:275, 291: main's RenderModel takes const tModelRecord*, so the cast to tInstanceRecord* won't compile (no merge
   conflict shows it). Pass `model`.
2. object/counternode.h: keep w05's tModelMesh 0x10/0x14 types, tModelRecord 0x10/0x14, getPosition(), and int func_0013B7B0() (retail
   returns 0); main's version alone breaks tu_00198810.
3. broadphasebox.h, bxaudio.cpp, worldsound.h, worldtrigger.cpp, problematic_functions.md (REVISIT section): main's. Combine the symbols.
4. ai/ai.h:832: getNumBoarders() duplicates main's getNumRiders(). Use main's (hudoverlay.cpp:395, 567).
5. getType() (ai.h:288) and clamp() (hudoverlay.cpp:439) serve only the 97.6% partial: write them in place (bulletin 57).

Can follow:
- gamedata.h:306: getRoster() returns a reference; w10's (item 36) returns a pointer. One of them goes: w10's.
- util/huff.h:38: C prototypes belong in include/. HUFF_decode: give the source in doc/name_sources.md.
- hudoverlay.cpp:370, 469, 485: `(&...Views[i])->Unknown14`: use w04's accessor when it's there, else Views[i].Unknown14.
- tu_00198810.cpp:775, 793: C-style casts; :635: 0.0f. replay.cpp:692: a "100.0%" comment. hudoverlay.cpp:8: include twice.
- replay.h:191-208: four state tests that nothing in this range uses: cite where retail has them, or drop them.
