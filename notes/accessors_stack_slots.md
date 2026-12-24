# Partials where only stack slots of kept addresses differ (p1, 2026-12-24)

**Cause.** GCSE walks its hash table in bucket order, and the kept addresses get their stack slots in that order. The number of
buckets follows the number of instructions before gcse. An inlined pointer or int getter adds one instruction per use before gcse
and none after it, so the code stays the same but the slots move.

**Look.** Compile with `-da`; count the insns in the `.cse` dump and read "hash table (N buckets" in `.gcse`. Extra stores in a
scratch copy (or p2's `cnt.py`) tell how many instructions are missing.

**Try.** The real accessors. cApplication's have their own copies in retail at 0x17C2A0-0x17C3A0: getTextTable, getFE3D, getGame,
getGraphicsMan, getPictures, func_0017C2F0 (TitleFont), func_0017C2E8 (MenuFont). `tools/acc.py <unit> <symbol> [max]` tries the
uniform mixes of all accessors whose names are symbols of retail (needs v.py beside it; both have p1's paths in them).

**Limits (coordinator).** Only accessors that are symbols in retail, or that our headers already have with a source; only where the
neighbouring code of that class uses them too; no mix picked from thousands because it fits. No getter invented for the bytes.

**Results.** Solved: cFE3D::Init (getFE3D, and the enum tUnknown3260), cMockupEditor::func_001D4DE8 (both font getters, p2).
No help at 97% and above (p1) or below (p2) for the others. cLessonMan's drawTrickMenu: getTextTable and func_0014EF60 give 711
instructions, 712 are needed; a getter for the font or the rider would do, but retail has none.
