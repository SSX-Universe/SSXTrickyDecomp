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
| `.data` | 151 | 99 | those with the dot, see below (`data` without it is still splat asm) |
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

Not moved yet, and why:

- `.sdata`: the matching build compiles with `-G0`, so a definition lands in `.data`.
- `render/font`, `_Unknown/tu_0016B9A0` and `tu_00168720`, `tu_0016E8F0`: the piece cuts through an object or
  holds another unit's variable. The split point has to move first.
- `render/fogman`, `bx/bxutil`, `camera/camcontrol`: types with constructors.
- Pieces with bytes of unknown type: `snd/cmn/smemman`, `snd/cmn/srandom`, `realcore/system/ps2/inittmr`,
  `_Unknown/tu_002E00E0`.

## Next

- **The other named `.data` pieces**, the same way.
- **`.sbss`/`.bss`** stay unsplit. Every variable is defined in C++ in the end.
- **Stage B**: a unit whose functions all match links its compiled object instead of the asm. This is SSX 3's
  `config/linked_cxx.txt` and `place_linked_cxx_sections()`. It's where compiler-made strings, floats and jump
  tables, the vtables and the type info are checked in the real link.
- **Data bar.** `tools/matching_report.py` counts the bytes of owned `.data`/`.rodata`/`.sdata` entries.
