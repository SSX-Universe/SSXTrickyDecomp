# File borders and names from 0x220000 up

All 63 placeholder units in this range have a target path; none has to stay in src/_Unknown.
The rows with addresses, proofs and objections are in split-proposals-2c.tsv. Nothing was built or changed for this.
SSX 3 names are candidates from the same functions. "Descriptive" names are ours. Type-name list and static initialiser count as one proof.

## Proven (two independent signs in retail)

- **tu_002BAB58 is two files.**
  - 0x2BAB58-0x2BAC00 is the end of the video player (tu_002B9FD8 -> video/ps2videoplayer): one type-name run, and the file's only operator delete copy.
  - 0x2BAC00-0x2BAC78 is toolchain code (libgcc/ctors). It reads a table of the 7 exception-frame tables directly before the start-up list, and it is unoptimised with a frame pointer.
  - How the others are filed: crt0 is an asm row (lib/sdk/sce/crt0), the libgcc parts are units with only INCLUDE_ASM. tools/not_counted.py then needs 0x2BAC00-0x2BAC78 as runtime and the table 0x348678-0x348698 as linker data. 2 functions leave the count.
  - file_ends.md calls the pair a static initialiser. That is wrong: no object is built.
- **The C++ runtime (0x2F44E0-0x2FA1B8) has exact borders.** Each object file has its own exception-frame table that lists its functions. That gives _eh, exception, new, opnew, opvnew, tinfo and tinfo2; fp-bit, frame and _exit lie between them. Three asm rows (bx/text_002F6EB0, 002F8BC8, 002F9438) cut these files now.
- **sound/speechsys** starts with tu_00227B00 (its variables lie among speechsys's own) and ends with tu_00228F88 (a bxLogPrint copy).
- **intersect/worldline and worldsphere** start with tu_0025D7F0 and tu_00261120: each vtable stands directly before the class name.
- **gamesock is three files**: commdriver, deci2copydatacommdriver, deci2packetlink. Two cBoolStack functions have a copy at the end of the first and of the second.
- **bx/random** and **intersect/spheretreebufcache** stay whole and get a name.

## Likely

- **fe/fe3dinput** = tu_0026CDC8 + tu_0026CF60. One kind of proof plus SSX 3. The .bss/.data order and inline copies were checked and add nothing. Test: build the joined file, compare all .rodata to the end of the list, 0 lost.
- **snd/mix/smixer ends at 0x2E0C10**: the buffers of the rest are one block that smixer never uses.
- **supxaf and supxalf** are two files: the same small getter exists twice.
- **snd/cmn/satospkr** is all of tu_002D65F0, and **mem/meminit** all of tu_002CD798. The earlier split ideas (sgparse, memfind) are wrong.
- 0x2E3A5C-0x2E3BB0 is hand-written, between two compiled sound files.
- The other rows are whole units that only get a name. They can start now.

## Open

| Border | What there is | What would settle it |
|---|---|---|
| 0x2307F0 (speechevents, ssxSpeech) | nothing against the present border, nothing for it | a variable or inline copy shared by both sides |
| 0x22E550 (front-end speech) | only one caller | the same |
| 0x2575B8 (surfprop, vu0patch) and 0x259030 (worldconf, intersect) | SSX 3 or shape only | ask the user; the tsv names the whole unit too |
| 0x2714C0 (getFlagIndex) | not fe3dsound's | a caller; until then fe/flagindex |
| 0x222F88 (monitor or musicsys) | bxLogPrint copy behind monitor's delete copy, no caller | the call in monitor, perhaps in a debug-only branch |
| 0x240370 (random or dmautil) | subject only | nothing found; stays |
| 0x2B71D0 (checksum) | the start is sure, the end is not | nothing found; stays |
| Sound library, 6 units | SSX 3 only | nothing in these units would move between files, so a wrong border costs no match; needs the user's yes to use SSX 3 as model |

tu_0022A3C8 and tu_00235F48 hold only a static initialiser. Their names are stopgaps.
