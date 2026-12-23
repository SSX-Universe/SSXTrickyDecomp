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

## The compiler of EA's libraries

`eegcc-2.95.3-V1.14/` is SN Systems' ee-gcc 2.95.3, build 1.14 (ProDG), a Windows program. EA's `realcore`, `mem`, `shape`
and `snd` libraries were built with it: their functions save `$31` with `sq`, which no native compiler here does. Only the
decompiled code of those units uses it (the `--objects` build); game code and the matching build never do.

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

Without the compiler or a working Wine, `./configure.py --objects` warns and says why, and the matching build and its
link still work. In the `--objects` build the library units fail with "SN ee-gcc 1.14 / wine not found"; game units don't
(`tools/check_func.py` on one works, and `ninja -k 0` builds them all). `tools/matching_report.py` needs every object, so
it stops; `tools/verify_change.sh` leaves the library units out and says so.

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

These are SSX OG's flags. `-fno-edge-lcm` doesn't fit Tricky's game code (measured: +119/-2 matches without it). Of the
decompiled code only EA's speech library (`lib/spch`) is compiled with that flag, by the same compiler as the game. See "Compiler flags" in `doc/decomp_workflow.md`.

`-fno-exceptions` is no longer a guess: without it, gcc 2.9 emits a
`_GLOBAL_$F$<translation unit>` frame-registration entry into `.data` for every
C++ translation unit -- 0x18 bytes apiece -- and a build carrying those cannot
match. Passing it takes the object's `.data` to zero.

`-fno-rtti` is still an assumption. On a trivial translation unit it changes
nothing observable (it does *not* suppress the frame entry on its own), so it can
only be confirmed or refuted against real classes with virtual functions.

`-fno-edge-lcm` does not exist in ee-990721, which is how it has been figured out that ee-991111 was used for the final builds.