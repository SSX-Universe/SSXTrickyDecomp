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
| `.data` | 151 | 99 | none yet (`[0x..., data, <unit>]`, still splat asm) |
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

## Next

- **`.data`/`.sdata` into C++.** A unit takes its piece by defining every variable of it in its `.cpp`, with its
  initialiser, in address order, above the first `INCLUDE_ASM` and outside `SKIP_ASM`. Its yaml entry then gets the
  dot. SSX 3's rules apply:
  - explicit `= 0` stays in `.data`;
  - arrays are 8-aligned;
  - `const` data goes to `.rodata`;
  - a piece moves only as a whole;
  - padding to 8 is added by `configure.py`. Not ported yet; it's needed before the first `.data`/`.sdata` piece
    moves.
- **`.sbss`/`.bss`** stay unsplit. Every variable is defined in C++ in the end, and a check fails on undefined data
  names (SSX 3's `undefined_data.py`, not ported yet).
- **Stage B**: a unit whose functions all match links its compiled object instead of the asm. This is SSX 3's
  `config/linked_cxx.txt` and `place_linked_cxx_sections()`. It's where compiler-made strings, floats and jump
  tables, the vtables and the type info are checked in the real link.
- **Data bar.** `tools/matching_report.py` counts the bytes of owned `.data`/`.rodata`/`.sdata` entries.
