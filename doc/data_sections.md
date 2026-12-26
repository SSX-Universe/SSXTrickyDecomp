# Data sections

How the data sections are split per source file and how a unit takes its data into C++. This is the SSX 3 decomp's
method (`../ssx3/docs/data_sections.md`, `docs/notes/unit_link.md`, `docs/notes/data.md`); read those for the full
background. This page records what Tricky does and what differs.

## Stage A: per-unit pieces (2026-12-24)

`tools/split_data.py <rodata|data|sdata> --unknown` cuts each section's unnamed pieces by the constants each unit's
functions load. Each source file's constants are contiguous and in `.text` order, so it keeps the longest chain of
units whose ranges are in that order. `--unknown` matters here: Tricky's `_Unknown/tu_` units are real file bounds
(from the type-info markers), not one-function stubs as in SSX 3.

| Section | Pieces | Named after a unit | Owned by the unit |
|---|---|---|---|
| `.rodata` | 254 | 203 | all 203 (`[0x..., .rodata, <unit>]`) |
| `.data` | 147 | 101 | those with the dot, see below (`data` without it is still splat asm) |
| `.sdata` | 22 | 16 | none yet |
| `.sbss`, `.bss` | not split | | |

### Owned .rodata

A `.rodata` entry with the dot is the unit's own section. splat moves constants used by one function into that
function's asm file (a `.section .rodata` block before the code), and every other label of the piece needs an
`INCLUDE_RODATA("<unit>", D_XXXXXXXX);` line in the source, in address order. `tools/place_rodata.py` adds them from
a failed link (`--from-link <ninja log> --range 0xLO,0xHI`) or by name (`--syms`).

Rules for decompiling in these units:
- never move or delete an `INCLUDE_RODATA` line;
- keep each function's C++ directly below its `INCLUDE_ASM` line.

In the `-DSKIP_ASM` build `INCLUDE_RODATA` is empty, and the C++ makes its own literals.

`INCLUDE_ASM` no longer writes the function's label: the asm file's `glabel` does (SSX 3's form). A function with a
migrated jump table starts with its `.rodata` block, so a label written by the macro would land in the wrong place.

**Bytes nothing refers to.** An owned piece emits only labelled data, so unlabelled bytes are lost and everything
after them moves. `tools/rodata_gaps.py` finds them from the unit's asm files and the retail bytes. `--write` gives
each run a `D_` label in `config/us/rodata_labels.txt`, one of splat's symbol files. There were two:
- replay/replay's 1,736 bytes of type-name strings (`13cSoundManager`, `8CamScene`...);
- render/bxps2tex's `10cErrorMenu`.

These are the names GCC writes behind a unit's data for the classes of its headers. Nothing reads them: the type
info objects are in `.sbss`, and each class's `__tf` function fills its own.

After any change to the pieces: `./configure.py -c && ninja` must end with `out/SLUS_203.26: OK`. If it doesn't,
compare each piece's link address in `out/SLUS_203.26.map` with its yaml start: the first one that is off follows
the piece with the wrong size.

## Taking a unit's .data into C++ (stage A, 2026-12-24)

The unit defines every variable of its piece in its `.cpp`, with initialisers, in address order, outside
`SKIP_ASM` (so both builds compile them), and its yaml row changes from `data` to `.data`. `INCLUDE_ASM` functions
keep reaching them through their `D_XXXXXXXX` names. `configure.py` (`pad_owned_data`, SSX 3's) pads the unit's
section to 8 bytes, as retail's objects are, so no filler variable is needed for the end of a piece.

1. **Check the piece.** `asm/data/<unit>.data.s` has its labels and bytes; a label's address up to the next is its
   size. Compare with the types the `.cpp` and headers declare. A piece moves only as a whole, so give up on it if:
   - it starts or ends inside an object (a label of another unit's array, such as `D_00337FF8`, which is
     `gShapeRenderer.Unknown10`);
   - a type in it has a constructor (`t4Vector`, `cRandom`, `cBxCamera`: an initialiser would need code);
   - it holds function-local statics of a function that is still asm.
2. **Define it** at the end of the file, after the last function. GCC names a file's static initialiser
   (`_GLOBAL_$I$...`) after the first global it defines, and retail's are named after functions, so data defined
   above the functions loses those matches. The functions above keep their `extern` declarations, outside `SKIP_ASM`
   or inside it; a type the definitions need is outside it. Initialise everything: `int x = 0;` stays in `.data`,
   `int x;` goes to `.bss`. Drop a `const` that an `extern` guessed: `const` data is in `.rodata`.
3. **Gaps.** GCC aligns every array and struct to 8. Bytes that the declared objects don't cover and nothing refers
   to get their own `D_` object with a comment saying so.
4. **Pointers.** Strings that are in an `INCLUDE_RODATA` piece are referred to by name
   (`extern const char D_XXXXXXXX[];`), not written as literals. A large table can live in
   `src/<dir>/<name>_data.inc`, included where it would be. splat's asm shows small integers as `D_80`, `D_20000`
   and so on: write the number. Take float values from the retail bytes, not from splat's rounded text.
5. **Labels inside an object** that asm still uses need the object's size in `config/us/symbol_addrs.txt`
   (`gMemCardIconSys = 0x00346010; // size:0x3C4`), so that splat writes them as `object + offset`. Add only the sizes
   that are needed, and relink: `gRiderSequenceInfo`, which needed none, made another unit's `.rodata` come out 0x18
   bytes short. If C++ of other units names such labels too (`D_0032DE8C` in `gGameData`), list every label at its address
   in `symbol_addrs.txt` instead of the size: with the size the names exist nowhere (`tools/check_callees.py` fails), and
   with only some of them listed splat doesn't write the others as `object + offset` and the link fails.
6. **Check.** `./configure.py -c && ninja` must end with `out/SLUS_203.26: OK`. If it doesn't, compare where
   each piece lands in `out/SLUS_203.26.map` with its yaml address. Then build the objects
   (`./configure.py -c --objects && ninja`) and run `tools/check_bytes.py <unit>`.

**Tables of strings go above the functions, with literals** (2026-12-24). In retail the strings of a unit's tables
come first in its `.rodata`, in the tables' order, before the functions' constants. That is what GCC gives for tables
defined above the functions with string literals (`{ "Eddie", "Eddi", ... }`), so such a table owns its strings too and
needs no `INCLUDE_RODATA`. The static initialiser keeps its name if the table is `static`; asm functions of the same
unit still reach it by its `D_` label. A table that another unit reads must stay global, so it can only go in a unit
without a static initialiser. Examples: `render/pictureman`, `ai/ridermetrix` (static), `main/riderstats`, `animation/bdrload` (global).

`tools/undefined_data.py --data` (SSX 3's) lists the variables the C++ uses but nothing defines yet. SSX 3's
`data_reloc_check.py` isn't ported: `tools/check_bytes.py` and `tools/check_addresses.py` already resolve every
relocation of the compiled objects against retail.

Things the second round (2026-12-24) added to the steps:
- **Includes at the end.** The types a definition needs are included right above the definitions, without a guard:
  the headers have their own, and the matching build otherwise doesn't include them. A type declared in the `.cpp`
  inside `SKIP_ASM` moves out of it.
- **A variable that the C++ build already defines above the functions** keeps that definition (the static
  initialiser may be named after it), and the definition at the end is inside `#ifndef SKIP_ASM`
  (`main/memcard`, `camera/camlook`).
- **Alignment.** Some pieces need `__attribute__((aligned(N)))` (`snd/ps2/snddrv`'s state and buffers). It raises
  the alignment of the whole section, so the piece's start must be aligned as much; where it isn't, define the gap
  instead. A gap that is an array is itself aligned to 8, so use scalars up to the next 8-byte boundary.
- **Strings of a table.** Retail has a table's strings where the table stands in the source. Define the table there, with literals, in place
  of the strings' `INCLUDE_RODATA` lines: both builds then write them at the right address (`input/input`, `sound/bxaudio`,
  `fe/fe3dstates_title`). If the table stands before the first function, the static initialiser is named after its first variable.
  It fails where a function written before the table uses one of its strings, as in `fe/fe3danim`: its `.data` is an undotted row
  until the unit is linked.
- **Split points** can move past the first or last constant the splitting tool saw: the tables right after a
  unit's piece that only that unit uses are its own (`ai/trickinfo`'s trick keys, `ai/boardersequence`'s name table).
- **The checks pair `%hi`/`%lo`** of two of a file's own variables correctly since 2026-12-24, so `snd/ps2/snddrv`'s
  piece is whole. `gTextCursorVisible` (read by `render/font`) stays in asm for another reason: it isn't aligned to 8, so it
  can't start an object's `.data` and belongs to the piece of `gShapeRenderer`, which has a constructor.
- **A label inside an object** must not be a variable in another unit's C++ (`tools/check_callees.py` finds it): name the element.
  `lib/spch/spchsamp` calls `gExtVecs[2]`, which was `D_00348E00`. When the link reports such a label as undefined, the object
  needs its `size:` in `symbol_addrs.txt`.
- **Files that hold only data** (`lib/spch/spchdata`, `snd/cmn/sdata`) have a code row of size 0; their evidence is in
  `doc/evidence/data_only_units.md`.
- **A gap can show a border.** This compiler aligns a structure's variable to 4, so an unexplained step to 8 or more between two
  variables is the start of another object.

- **Placed by guess (2026-12-26), for the port:** `kCameraShakeOffsets` (0x337798) is in `camera/camstub`. It lies after all of
  `camera/camcontrol`'s data, its zeroed variables too, which this compiler writes last, so it isn't camcontrol's. `gSpchPostedParm` and
  `gSpchPostedMask` (0x348DC0) start `lib/spch/spchdata`. They begin on an 8-byte step after `spchpick`'s data, so they aren't its.
  Both match, and neither owner is proven.

Not moved yet, and why:

- `.sdata`: the matching build compiles with `-G0`, so a definition lands in `.data`.
- **Built at startup.** `render/fogman` (the 100 sprites), `camera/camcontrol`, `bx/bxutil` (linked in stage B), `intersect/worldline`
  hold objects with constructors, and `ai/motion/groundmotion` a float computed from another. Retail's bytes are
  zero and a `_GLOBAL_$I$` function fills them. The C++ build defines them already; a definition in the matching
  build would add a second copy of that function to the code. They can move when the unit links its compiled
  object (stage B).
- `libgcc/ctors`: the toolchain's table of the C++ runtime's 7 exception-frame tables (0x348678), which stays assembly.
- Bytes that nothing reads: 0x348904 (12), 0x34F038 (192) and 0x3505F8 (144, not all zero).
- The Sony SDK's and the C++ runtime's units, whose code stays asm.
- The unnamed pieces that more than one unit could own.

## .rodata in C++ (stage A, 2026-12-24)

**What can't move in stage A.** The matching build compiles a unit's `INCLUDE_ASM` lines, not the C++ under
`SKIP_ASM`, so the constants the compiler makes itself (string literals, float constants, jump tables, the initial
values of local arrays and structs, vtables) only exist in `obj/current`. SSX 3 is the same: `INCLUDE_RODATA` supplies
them until the unit links its compiled object (stage B, `config/linked_cxx.txt`). So a unit whose functions all match
still keeps them in asm. Several of the biggest `INCLUDE_RODATA` symbols are of this kind: the local arrays of
`cPrewindControl::playPrewindAnim` (`D_0035FED0`), `cAirMotion::resolve` (`D_003625C8`) and `cRaceOpening`'s
constructor (`D_0037AB50`).

**What can.** A named `const` table, one the C++ declares `extern` and reads. Define it outside `SKIP_ASM`, in place
of its `INCLUDE_RODATA` line (GCC emits variables and file-scope asm in source order), with `extern const`, below the
functions that read it where possible so that GCC doesn't fold its values into them. Without the `const` the table lands in
`.data` and every address after it moves (a pointer table is `const char* const x[]`).

- **The symbol often holds more than the table**: strings nothing labels follow it. Add a label at the table's end
  (rounded to 8) in `config/us/rodata_labels.txt` and `INCLUDE_RODATA` the rest.
- **A table used by one function** is moved by splat into that function's asm file. To define it in C++, give it
  `force_not_migration:True` in `symbol_addrs.txt` (main/raceopening's eight tables).
- `INCLUDE_ASM` and `INCLUDE_RODATA` now use `.pushsection`/`.popsection`. GCC writes no section directive between
  two variables, so a definition after an asm block that left `.text` current landed in `.text`.

`main/raceopening` took 10,624 bytes of an unnamed piece this way (the race opening tables, in
`main/raceopening_data.inc`), which is what moved the Data bar. The other tables defined were already in owned pieces.

## Stage B: units linked from their compiled C++ (2026-12-24)

A unit listed in `config/linked_cxx.txt` links its compiled object (the `-DSKIP_ASM` compile that `obj/current`
holds and objdiff compares) instead of the INCLUDE_ASM object. Its strings, floats, jump tables, vtables, local
array initialisers and startup-built data then come from the compiler, and the full link must still end with
`out/SLUS_203.26: OK`. This is SSX 3's mechanism (`../ssx3/docs/notes/unit_link.md`); what Tricky needs of it is
smaller, and listed here. With the list empty the build is the same as before.

**What configure.py does** for a listed unit (`linked_cxx_units`, `place_linked_cxx_sections`, `pad_owned_data`):
- the matching build compiles the unit with its obj/current rule (991111b under Wine for game code, SN's compiler for
  EA's library groups, 990721 for lib/spch, with the static initialiser rename of `config/static_inits.txt`) and
  links that object at splat's path. **The matching build of a listed unit needs that compiler**, as the per-function
  build does: without Wine and 991111b/SN, `./configure.py && ninja` can't build the listed units any more;
- an undotted `data`/`rodata`/`sdata` entry of the unit (a file splat extracts from retail) is replaced by the
  object's own section, at the same place in the script;
- `config/linked_cxx_sections.txt` places sections at fixed retail addresses as INFO output sections (`.bss`, which
  holds no bytes in the binary, only addresses) and assigns symbols outright (`<unit> =<symbol> <address>`, for
  COMMON symbols: the `__ti` type info objects). Only lines of listed units take effect;
- `PROVIDE` for every name with a known address: the 3 symbol files, `rodata_labels.txt`,
  `config/linked_cxx_symbols.txt` (C++ names only compiled code uses, such as `__ti8cMonitor`: the `__ti`
  objects of classes whose `__tf` is still asm), and the labels of the unit's asm files and the `D_`/`jtbl_` names in its source.
  Compiled code keeps literals, jump tables and static functions local, while asm still linked elsewhere uses those
  names. PROVIDE only defines a name nothing else defines, and the SHA-1 proves the address;
- `INPUT(...)` names the linked objects in the order of their code. Inline copies are weak symbols, and the linker keeps the first
  one it loads for every reference. Without the line a unit with a placed `.bss` loads first and its copies win: with
  `world/coursedata` cCourseResolve's vtable then pointed at that unit's copies, and retail has util/courseresolve's;
- the unit's `.text` and data are padded to 8 when the next yaml entry is 8-aligned, and its `.rodata` to 16 when the
  next entry is 16-aligned (retail's jump tables are 16-aligned in absolute address: input/padcache ends 8 bytes short
  of its entry without it).

**What Tricky doesn't need of SSX 3's.** This compiler writes no `.gnu.linkonce` sections: inline copies (the
operator delete copies of include/gamedelete.h, `__tf` type-info functions, header inlines) are weak symbols in the
unit's own `.text`, at the place retail has them, vtables are in its `.data`/`.rodata`, and type info objects are
COMMON. So there is no linkonce placement or `fix_linkonce_rel.py` (the assembler bug it corrects is in
linkonce sections only). There is no `.lit4` (the game is `-G0`) and no unity file. `_gp` was already set.
abs_align.py and split_sdata.py aren't ported: no linked unit needed them.

**Units with functions that don't match yet** (`tools/asm_keep.py`, SSX 3's without `.lit4` and `$gp`):
`config/linked_asm_funcs.txt` lists the functions, one `<unit> <function>` per line. In the matching build the unit's compiler
output has each of them cut out, retail's asm of its INCLUDE_ASM line is assembled apart, and `ld -r` joins the parts in the
old order. The function's literals stay the compiler's, and its jump tables get retail's words under their `jtbl_` names. Every
listed function needs C++ that compiles, with as many jump tables as retail's. `obj/current` isn't touched, so objdiff and the
report still see the partial. Take a line out when its function matches. The game's and EA's
library units can both use it.

**Switching a unit:**
1. Every function of the unit has C++. One that isn't Matching in MATCHING.md gets a line in
   `config/linked_asm_funcs.txt`. Not fe/fe3dstates_*, which a decomp worker is editing.
2. `./configure.py --objects && ninja` (delete `.splache` first, or use `-c`: a run that reuses splat's cache writes
   incomplete `undefined_syms_auto.txt`), then `python3 tools/unit_link_check.py <unit>` (or `--matching` for every
   fully matching unit): it compares the compiled sections with the unit's yaml ranges.
3. `python3 tools/unit_link_place.py --write <unit>`: learns from retail's code (through tools/check_bytes.py) the
   addresses of the object's COMMON symbols and `.bss`, and prints names for `config/linked_cxx_symbols.txt`.
   A type info object used only by the rows in the unit's `.rodata` is reported as "no reference from a compiled
   function"; its address is in retail's `.rodata` at the same place (17 of them in `world/coursedata`).
   `python3 tools/unit_link_carve.py <unit>` finds where retail holds the compiled `.rodata`/`.data`; `--write` gives
   the unit its own entry when that place is an unnamed piece. Make the new entry dotted (`.rodata`): splat refuses
   an undotted entry named after a unit with a source file (rodata migration). After any yaml change delete `asm/`
   (or use `-c`): stale extracted files break the link.
4. Add the unit to `config/linked_cxx.txt`, `./configure.py && ninja` must end with `out/SLUS_203.26: OK`, and
   `python3 tools/check_bytes.py <unit>` must be clean. If the SHA-1 differs, the first differing byte's object in
   `out/SLUS_203.26.map` names the unit: take it out again and note why below.

**Linked: 182 units**, every one verified by the link:
- 54 game units, among them `main/raceprogress`, `render/bxps2ds` (0x11C),
  `bx/bxutil` (startup-built data), `sound/ps2soundman` (its `__ti` objects assigned), `input/padcache` (the 16-byte
  `.rodata` padding) and `path/pathsys` (its `.bss` placed). 14 were waiting for the place of their `.bss` only;
- 128 EA library units, 13 of them with 24 functions kept as asm (realcore, snd, shape, mem, lib/spch, lib/path and unnamed library units), as their own commit: they
  need SN's compiler (Wine) or 990721 in the matching build.
The last pieces of game data with constructors (2026-12-24): `render/fogman` (0x33D810), `util/courseresolve` (0x337CE8),
`world/coursedata` (gCourseData, 0x346488) and `camera/camcontrol` (0x3366A0-0x337798). What they taught:
- The type names at the end of `.rodata` stand in the reverse order of the classes' declarations, and the inline copies at the end of
  `.text` in the reverse order of the functions' definitions. So both show the file's include order.
- A small function behind the static initialiser that other files have in line is an inline member of the class whose vtable the unit has.
- An object that comes from C++ must be named by its members elsewhere: `tools/check_callees.py` finds the `D_` names that are left.
- Many files start with 16 zero bytes in front of "CircFIFOBuff" (camera/camcontrol's are 0x3837F0), from a header that isn't known.
  They are plain `rodata` rows.
- **`main/gamedata`: linked, but its `.rodata` (0x379D20-0x37A748, 2,600 bytes) still comes from asm**, a plain `rodata` row. Its list of
  type names equals retail's; only the 16 zero bytes behind "CircFIFOBuff" (0x379D30) are missing, which an unknown inline of
  `camera/camera.h` writes. `config/linked_cxx_sections.txt` gives the object's `.rodata` the address 0x379D30, so the code
  finds everything behind the zeros at retail's place, and the binary holds retail's bytes. Once the inline is known: name the row
  `.rodata, main/gamedata` and take the unit's `.rodata` line out of the table.
- `ai/ai` is linked the same way (row 0x364440, the object's `.rodata` at 0x364450): nothing reads what stands in front of its
  zeros. That doesn't work for `object/scriptnode`, whose code reads the "Script" in front of them (0x36B600), nor for
  `main/lessonman`, whose `""` is the zeros themselves (0x36E3E0). Both have retail's `.text` and list of type names.
- A class whose first virtual function is defined in a unit has all its inline members written out there. An inline member of
  ours without a copy in retail therefore isn't one of that class (cAI::getNumRiders was cApplication::getGame).
- 0x337798 (the camera shake table, 756 bytes) stays a `data` row: only `camera/camdata` reads it, whose own `.data` is at
  0x335718, and five units can own it by its place (camera/camcontrol to `camera/camempty3`).
Taken out again until their yaml rows hold the type names at the end of their `.rodata`: tu_0026CDC8 (part of `fe/fe3dinput` since),
tu_0019E7A0 (the start of ui/hudoverlay now). video/videostreamman is linked, with `Update__12cVideoStream` as asm.

The Data bar counts the undotted data entries of linked units: 409,908 to 410,020 bytes (63.19% to 63.20%). It
moves little because stage A's owned pieces already count as C++, INCLUDE_RODATA lines included.

**Blockers** of the other units:
- **Type names of header classes.** GCC writes a class's type name and base table at the end of `.rodata` in every unit that
  sees the class, if the class has no out-of-line virtual function (a pure one doesn't count) and its header has no `#pragma
  interface`. They stand in the reverse order of the declarations, so retail's show which headers a unit included, and in what
  order. Done: cExecutionMan, cGameModule, cLoadModule, cAppMan, cBdrLoad, cBoarderCache, SphereTreeBufCache, cErrorMenu,
  cCourseResolve. Still missing in 30 to 40 units each: cAIStateHandler, cSelectLessonHandler, cReplayEndRaceHandler (all three in
  ai/aistatehandler.h), cLessonStateHandler, cMemCard, cSoundManager, cTexFlip. Other units include too much or too little:
  sound/banksys, controller, crowdsys, midisys and speechsys lack only the four names from cBoarderCache to cCourseResolve.
- **Header literals at the start.** A header inline's string literal ("CircFIFOBuff" of sound/asyncsys.h's cCircBuffer
  constructor, "Script") comes first in a unit's `.rodata`, in retail as in our compile. The yaml borders were 8 to
  0x18 bytes too late, so the literal looked like the end of the unit before. Moved on 2026-12-24. The compiled
  `.rodata` of sound/bankmanager, bankmonitor, streamsys and asyncsys, and of intersect/worldboarder and
  worldinttypes, is in retail as a whole at the new addresses.
- **16 zero bytes before "CircFIFOBuff".** 34 of retail's 84 copies of that string have them in front (0x38E220 in
  ui/overlayman, for one). All 34 are in files with the type names of the camera classes (CamScene, CamPath, CamCamera),
  against 3 of the other 50, so they come with the camera headers (camera/camera.h, or one included with it). They are
  probably two constants of 8 bytes: ui/overlayman, main/lessonman and sound/bxaudio use the first as their `""`,
  ui/mockupeditor the second. The function they belong to isn't known. These files keep that part of `.rodata` in asm
  until it is found: no inline is made up for it.
- **Function order.** In about 75 units retail has functions after the static initialiser that our compile writes before it, in
  source order. GCC writes the inline functions of a header there, when it has to write them at all, so they were inline in
  retail: intersect/aifwddiff's two 8-byte cBxCache members, most small members
  of cBXAudio, cMusicSys and the riders. A copy of a header's inline non-virtual function in one unit alone points to `#pragma
  implementation` there. A linked unit needs the right order; the match count doesn't see it.
- `.text` size differences (main/courseresolve_common, object/counternode, ai/ai, intersect/tree, ...): inline
  copies retail has elsewhere or functions of a neighbour, not looked at.

**Next steps:**
1. The functions after the static initialiser, unit by unit: inline in the header, then `tools/check_func.py --unit`.
2. The type names that are left, and the includes of the units that differ.
3. `tools/unit_link_check.py --matching` after each round. A unit with partials: a line per function in
   `config/linked_asm_funcs.txt`, then the steps above.

`tools/check_addresses.py` compares every relocated address of the matching functions with retail's, which is what SSX 3's
data_reloc_check.py does.

## Next

- **The remaining pieces** above.
- **`.sbss`/`.bss`** stay unsplit. Every variable is defined in C++ in the end.
- **Data bar.** `tools/matching_report.py` counts the bytes of owned `.data`/`.rodata`/`.sdata` entries.
