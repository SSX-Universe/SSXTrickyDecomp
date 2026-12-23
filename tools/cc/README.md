# Compiler tools

## Where the compiler comes from

`ee-991111-01/` is **not** in the repository. `download.sh` fetches it from the
compiler store decomp.me builds its scratch images from, pinned by sha256.

### Licensing

The five files are GNU programs: the gcc driver, `cpp`, `cc1`, `cc1plus`, and
GNU `as`. Sony's EE work is a derivative of gcc and therefore GPL as well, which
is why the source can be published at all. None of the proprietary half of the
PS2 SDK -- the headers, `libsce`, the documentation -- is here or needed.

Source for the GPL parts, patched to build on a modern gcc:
<https://github.com/SSXModding/ps2-ee-toolchain>

Fetching rather than committing keeps this repository from redistributing GPL
binaries with no source and no notice, which is what it did before.

This compiler builds the matching build: every C and C++ unit, whose functions are still retail asm there
(`INCLUDE_ASM`), assembled with binutils. The decompiled code of the game and of EA's
libraries has compilers of its own:

## The compiler of the game's code

The decompiled code of the game's C++ units (the `--objects` build) goes through two packages. Why these:
`doc/evidence/game_compiler.md`.

| Folder | What | Used from it |
|---|---|---|
| `ee-991111b/` | ee-gcc 2.9-ee-991111b/r4, SN Systems' build for Windows | `cc1plus.exe`, under Wine |
| `ee-991111/` | ee-gcc 2.9-ee-991111, a native Linux build | `ee-gcc` and `cpp` to preprocess, `as` to assemble; `cc1plus` for the permuter only |

Neither is in the repository, and they must not be committed; `download.sh` doesn't fetch them. Both come from decomp.me's
compiler store. The two archives have the same name but for the ending:

| Archive | Size in bytes | Unpack in |
|---|---|---|
| `ee-gcc2.9-991111.tar.gz` (Windows) | 3,494,403 | `tools/cc/ee-991111b/` |
| `ee-gcc2.9-991111.tar.xz` (Linux) | 2,170,168 | `tools/cc/ee-991111/` |

From the repository root:

```bash
store=https://github.com/decompme/compilers/releases/download/compilers
curl -fL -o /tmp/991111b.tar.gz $store/ee-gcc2.9-991111.tar.gz
curl -fL -o /tmp/991111.tar.xz $store/ee-gcc2.9-991111.tar.xz
sha256sum -c <<'END'
9ebbb042eb1e5d33d772293c5e9286a54dbec29865a3d7fbb398c97436f33583  /tmp/991111b.tar.gz
99cb5db603cd985b50fc6851157020ad69489f2227309ccf825bd43ac7bc19dd  /tmp/991111.tar.xz
END
mkdir -p tools/cc/ee-991111b tools/cc/ee-991111
tar -C tools/cc/ee-991111b -xf /tmp/991111b.tar.gz
tar -C tools/cc/ee-991111 -xf /tmp/991111.tar.xz
(cd tools/cc && sha256sum -c ee-991111b.sha256)     # four times OK
```

`ee-991111b.sha256` lists the checksums of the four files the build uses; `./configure.py --objects` warns about one that
differs. `tools/worker_setup.sh` links both folders from the main checkout into a worktree. `cc1plus.exe` is the same file as
the one in SN's ProDG for PS2.

`cc1plus.exe` is a 32-bit Windows program, so Wine needs its 32-bit part (on Debian and Ubuntu: `apt install wine wine32:i386`,
after `dpkg --add-architecture i386`). Wine 9.0 is what the match counts were measured with. `configure.py` looks for `wine` on
`PATH` and in `WINE_DIRS`, and for `wineserver` also next to the `wine` binary, and it makes the Wine prefix itself; the
section on EA's libraries below says where. The Linux programs are 32-bit too, like those of `ee-991111-01`.

Without them or a working Wine, `./configure.py --objects` warns and says why, and game objects fail with "ee-gcc
2.9-991111b / 991111 / wine not found". The matching build and its link need neither:

```bash
./configure.py -c && ninja      # ends with "out/SLUS_203.26: OK"
```

## The compiler of EA's speech library

`ee-990721/` is ee-gcc 2.9-ee-990721, a native Linux package that needs no Wine. It fits `lib/spch`; the
evidence is in `doc/evidence/spch_990721.md`. Only the decompiled code of those units uses it (the `--objects` build),
with the `as` of the same package and without `tools/ee_as_hazards.py`. The matching build and its link never do.

It isn't in the repository and must not be committed; the licence is the game compiler's. Nothing downloads it for you.
It comes from the same compiler store of decomp.me:

- <https://github.com/decompme/compilers/releases/download/compilers/ee-gcc2.9-990721.tar.xz>, 2,171,180 bytes
- sha256 `ad2ea68afff2be25d21a1d51a75e8a0eea8f259018e6580622355cd01b95676b`

Check the sum, then unpack it in the main checkout with
`mkdir tools/cc/ee-990721 && tar -C tools/cc/ee-990721 -xf ee-gcc2.9-990721.tar.xz`, so that
`tools/cc/ee-990721/bin/ee-gcc` exists, and link that folder into each worktree
(`tools/worker_setup.sh` does it). The files the match counts were measured
with:

| File | sha256 |
|---|---|
| `bin/ee-gcc` | `b0ab3ba80dfb799248a4eaa0f582ed113e826978a63fddc7648fb678ac7f59fc` |
| `ee/bin/as` | `5340c5a48e25d929bdad744d852832ced68055e7546bbe38eedc0e3c754ab0ce` |
| `lib/gcc-lib/ee/2.9-ee-990721/cc1` | `eb286f7b3d4e4baf214555e191d3a1d912e1005c6e84d3f3f8cdddb6907636c4` |
| `lib/gcc-lib/ee/2.9-ee-990721/cc1plus` | `eb695a2c6b5b0849e0512b050d9371da4c3644044ab8d3de5ccde4f062846c03` |
| `lib/gcc-lib/ee/2.9-ee-990721/cpp` | `6d7fd611a9d5eb1104559f7b5372b2f79b714a729bb8db3b0f433899ec6760de` |

Without it `./configure.py --objects` warns, and in that build the `lib/spch` units fail with "ee-gcc 2.9-ee-990721 not
found". `ninja -k 0` builds the rest, and the matching build still works. `tools/verify_change.sh` stops at once and
says what is missing.

## The compiler of EA's other libraries

`eegcc-2.95.3-V1.14/` is SN Systems' ee-gcc 2.95.3, build 1.14 (ProDG), a Windows program. EA's `realcore`, `mem`, `shape`
and `snd` libraries were built with it: their functions save `$31` with `sq`, which no native compiler here does. Only the
decompiled code of those units uses it (the `--objects` build); the matching build never does.

It isn't in the repository and must not be committed. To install it, copy `tools/cc/eegcc-2.95.3-V1.14/` from an SSX 3
decomp checkout. That project gets it from decomp.me's compiler store:
<https://github.com/decompme/compilers/releases/download/compilers/ee-gcc2.95.3-114.tar.gz>. Either way
`tools/cc/eegcc-2.95.3-V1.14/bin/ee-gcc.exe` must exist afterwards;
`tools/worker_setup.sh` links it into worktrees. Nothing downloads it for you. `eegcc-2.95.3-V1.14.sha256` lists the
checksums of the copy the match counts were measured with; `./configure.py --objects` warns about a file that differs.

It needs Wine, with 32-bit support. `configure.py` looks for `wine` and `wineserver` on `PATH`, next to the `wine`
binary and in the usual folders (`WINE_DIRS`). `./configure.py --objects` gives each checkout a Wine prefix of its
own, `~/.wine-pool/<directory name>`, so that builds in several worktrees don't wait for one wineserver (set `WINEPREFIX`
to use another one). The first run makes `~/.wine-pool/tricky-template` (580 MB); the prefixes hard-link its files and
take 3 MB each. After a Wine upgrade, or when a worktree is gone, they can simply be deleted.

Without this compiler, `./configure.py --objects` warns and says why, and the matching build and its link still work. In the
`--objects` build the library units fail with "SN ee-gcc 1.14 / wine not found"; game units don't (`tools/check_func.py` on
one works, and `ninja -k 0` builds them all). `tools/matching_report.py` needs every object, so it stops;
`tools/verify_change.sh` leaves the library units out and says so. Without Wine no game unit can be compiled either, and
`tools/verify_change.sh` fails.

## Which compiler the game used

The following compilers were known to be used for SSX OG:

| Compiler                | Description                                                                                                          |
| ----------------------- | -------------------------------------------------------------------------------------------------------------------- |
| ee-gcc 2.9-ee-990721    | From the Pre-release toolchain 0.5.0 (EB-S8220) for the EE. Used presumably from TC 0.5 release to TC 1.0 release    |
| ee-gcc 2.9-ee-991111    | Used from Toolchain 1.0(?) Release date (~November 11, 1999) to gold builds                                          |

We have been able to recover important compiler flags (for at least C) from a makefile fragment that was accidentally included as uninitalized memory in a US demo build. They are:

| Type                    | Flags                                    | Notes                                                              |
| ----------------------- | ---------------------------------------- | ------------------------------------------------------------------ |
| Debug                   | `-g -G0 -O0`                             | Interestingly also disables usage of gp register..                 |
| Test                    | `-g -O2 -fno-edge-lcm`                   | Close to release flags but with -g (debug info) and no fp-omission |
| Release (and ReleaseCD) | `-O2 -fno-edge-lcm -fomit-frame-pointer` | Adds fp-omission.                                                  |

These are SSX OG's flags. `-fno-edge-lcm` doesn't fit Tricky's game code (measured: +119/-2 matches without it), nor the
decompiled code of EA's libraries. See "Compiler flags" in `doc/decomp_workflow.md`.

`-fno-exceptions` is no longer a guess: without it, gcc 2.9 emits a
`_GLOBAL_$F$<translation unit>` frame-registration entry into `.data` for every
C++ translation unit -- 0x18 bytes apiece -- and a build carrying those cannot
match. Passing it takes the object's `.data` to zero.

`-fno-rtti` is wrong for the game's own code, which has type info: its decompiled
code is built with `-frtti`. The matching build keeps `-fno-rtti`. See "RTTI" in
`doc/decomp_workflow.md`.

`-fno-edge-lcm` does not exist in ee-990721, which is how it has been figured out that ee-991111 was used for the final builds.