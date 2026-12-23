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
     `D_00337FE8.Unknown10`);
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
   (`D_00346010 = 0x00346010; // size:0x3C4`), so that splat writes them as `object + offset`. Add only the sizes
   that are needed, and relink: `D_00325FA8`, which needed none, made another unit's `.rodata` come out 0x18
   bytes short.
6. **Check.** `./configure.py -c && ninja` must end with `out/SLUS_203.26: OK`. If it doesn't, compare where
   each piece lands in `out/SLUS_203.26.map` with its yaml address. Then build the objects
   (`./configure.py -c --objects && ninja`) and run `tools/check_bytes.py <unit>`.

`tools/undefined_data.py --data` (SSX 3's) lists the variables the C++ uses but nothing defines yet. SSX 3's
`data_reloc_check.py` isn't ported: `tools/check_bytes.py` and `tools/check_addresses.py` already resolve every
relocation of the compiled objects against retail.

Things the second round (2026-12-24) added to the steps:
- **Includes at the end.** The types a definition needs are included right above the definitions, without a guard:
  the headers have their own, and the matching build otherwise doesn't include them. A type declared in the `.cpp`
  inside `SKIP_ASM` moves out of it.
- **A variable that the C++ build already defines above the functions** keeps that definition (the static
  initialiser may be named after it), and the definition at the end is inside `#ifndef SKIP_ASM`
  (`main/memcard`, `_Unknown/tu_001722E8`).
- **Alignment.** Some pieces need `__attribute__((aligned(N)))` (`snd/ps2/snddrv`'s state and buffers). It raises
  the alignment of the whole section, so the piece's start must be aligned as much; where it isn't, define the gap
  instead. A gap that is an array is itself aligned to 8, so use scalars up to the next 8-byte boundary.
- **Split points** can move past the first or last constant the splitting tool saw: the tables right after a
  unit's piece that only that unit uses are its own (`tu_00154688`'s trick keys, `tu_00157DA0`'s name table).
- **The checks pair `%hi`/`%lo` wrongly** (`tools/check_bytes.py`, `check_addresses.py`) when a function takes the
  addresses of two of its own file's variables with both `lui`s first: once both are defined in the unit, the
  relocations are against `.data`, and a match is reported as lost or an address as wrong. The link is right. Two
  pieces stop short for this until the tools are fixed: `snd/ps2/snddrv`'s before its effect settings (0x358B80),
  and `render/font`'s starts at `D_00338000`, leaving `D_00337FFC` (also font's) in asm.
- **A variable that another unit's C++ names** must stay a symbol: `lib/spch/spchinit`'s piece stops before
  `D_00348DF8`, whose third element `lib/spch/spchsamp` calls as `D_00348E00`.

Not moved yet, and why:

- `.sdata`: the matching build compiles with `-G0`, so a definition lands in `.data`.
- **Built at startup.** `render/fogman` (the 100 sprites), `camera/camcontrol`, `bx/bxutil`, `intersect/worldline`
  hold objects with constructors, and `_Unknown/tu_00109858` a float computed from another. Retail's bytes are
  zero and a `_GLOBAL_$I$` function fills them. The C++ build defines them already; a definition in the matching
  build would add a second copy of that function to the code. They can move when the unit links its compiled
  object (stage B).
- `snd/cmn/smemman`: its piece is the middle of `D_00350FB8`, the sound library's state.
- `_Unknown/tu_002BAB58`, `_Unknown/tu_002E4CA0`: no decompiled code uses the piece, so its type isn't known.
- The Sony SDK's and the C++ runtime's units, whose code stays asm.
- The unnamed pieces that more than one unit could own.

## .rodata in C++ (stage A, 2026-12-24)

**What can't move in stage A.** The matching build compiles a unit's `INCLUDE_ASM` lines, not the C++ under
`SKIP_ASM`, so the constants the compiler makes itself (string literals, float constants, jump tables, the initial
values of local arrays and structs, vtables) only exist in `obj/current`. SSX 3 is the same: `INCLUDE_RODATA` supplies
them until the unit links its compiled object (stage B, `config/linked_cxx.txt`). So a unit whose functions all match
still keeps them in asm. Several of the biggest `INCLUDE_RODATA` symbols are of this kind: the local arrays of
`cPrewindControl::func_001055F0` (`D_0035FED0`), `cAirMotion::resolve` (`D_003625C8`) and `cAIUnknown32ECF0`'s
constructor (`D_0037AB50`).

**What can.** A named `const` table, one the C++ declares `extern` and reads. Define it outside `SKIP_ASM`, in place
of its `INCLUDE_RODATA` line (GCC emits variables and file-scope asm in source order), with `extern const`, below the
functions that read it where possible so that GCC doesn't fold its values into them. A table that `.data` or
`.rodata` disagree on is the sign of a missing `const` (`const char* const x[]` for a pointer table).

- **The symbol often holds more than the table**: strings nothing labels follow it. Add a label at the table's end
  (rounded to 8) in `config/us/rodata_labels.txt` and `INCLUDE_RODATA` the rest.
- **A table used by one function** is moved by splat into that function's asm file. To define it in C++, give it
  `force_not_migration:True` in `symbol_addrs.txt` (tu_00168720's eight tables).
- `INCLUDE_ASM` and `INCLUDE_RODATA` now use `.pushsection`/`.popsection`. GCC writes no section directive between
  two variables, so a definition after an asm block that left `.text` current landed in `.text`.

`_Unknown/tu_00168720` took 10,624 bytes of an unnamed piece this way (the race opening tables, in
`tu_00168720_data.inc`), which is what moved the Data bar. The other tables defined were already in owned pieces.

## Next

- **The remaining pieces** above.
- **`.sbss`/`.bss`** stay unsplit. Every variable is defined in C++ in the end.
- **More tables in unnamed `.rodata` pieces** (`D_0037ED20`-`D_0037ED28`, `D_0039E468`): find the owner first.
- **Stage B**: a unit whose functions all match links its compiled object instead of the asm. This is SSX 3's
  `config/linked_cxx.txt` and `place_linked_cxx_sections()`. It's where compiler-made strings, floats and jump
  tables, the vtables and the type info are checked in the real link.
- **Data bar.** `tools/matching_report.py` counts the bytes of owned `.data`/`.rodata`/`.sdata` entries.
