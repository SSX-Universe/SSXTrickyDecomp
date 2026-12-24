# SSX Tricky (2001) decompilation

![Decompilation progress](doc/progress.svg)

A work-in-progress **matching decompilation** of SSX Tricky for the PlayStation 2: C++ source that compiles,
with the original compiler, into a byte-identical copy of the game's executable. The target is the NTSC-U
release (`SLUS_203.26`, SHA-1 `45e9fd5fa4c0b30ffbd4155a9e256d5eabc65d23`). Other regions and platforms may
follow once NTSC-U is done.

The game was written in C++, so the decompiled code is C++ too: classes, member functions, constructors and
destructors, with the original names wherever they can be recovered. This repository contains no game assets
and no original code; you need your own copy of the game to build it.

- Per-function status: [MATCHING.md](MATCHING.md)

It is the sister project of the [SSX 3 decompilation](https://github.com/GlitcherOG/SSX3Decomp). SSX 3 was
built on Tricky's codebase, so the two share an engine, a file layout and many class names, and this project
follows the SSX 3 decomp's process and style.

## Status

The toolchain is in place and the build matches. Per-function status (matching, partial, not started, with
code bytes and a breakdown per file) is in [MATCHING.md](MATCHING.md), and the graphic above shows the same
totals. They leave out the code EA didn't write (Sony's SDK, the compiler's runtime and the C library), which stays
assembly. The `.text` split follows source-file bounds recovered from the RTTI markers; the bounded files that no
evidence has named yet are placeholders in `src/_Unknown/`, and the code between bounded files is still
unsplit assembly. The game's own RTTI has given 343 class names, their vtables and the base classes of 213 of
them (`doc/name_sources.md`).

## How it is developed

This project is developed with AI agents (Claude) working under review, in the same way as the SSX 3
decompilation. An agent takes one function at a time and writes C++ for it; the work counts only when the
compiled result matches the retail instructions, and nothing lands on `main` until it has been checked
against the byte-identical build and read by a reviewer. Hand-written contributions are welcome under the same
rules. See `doc/manager_brief.md` for the process.

## Where the names come from

Names and file layout are taken only from evidence. Nothing is invented: a function, variable or field with no
known name keeps a placeholder (`func_XXXXXXXX`, `D_XXXXXXXX`, `UnknownXX`).

| Source | What it gives |
|---|---|
| **The game's own RTTI** | The original class names, the class hierarchy, every vtable and its virtual functions, and markers for where each source file's data begins and ends |
| **The SSX 3 decompilation** | Method, member and source-file names for code both games share. A candidate, never proof: the Tricky assembly decides |
| **The other Tricky builds** (PAL, Korea, the Jampack demo, GameCube, Xbox) | Cross-checks, platform class names and a few EA library names |

The details and the rules for carrying a name back from SSX 3 are in `doc/name_sources.md`.

## Setup

You will need:

- a Linux system that can run 32 bit applications. WSL2 works. The compiler in `tools/cc` is a 32 bit i386
  binary.
- Python 3.13 or newer, and `ninja`
- to compile decompiled code and compare it with retail: Wine with 32-bit support, and the compilers that
  `tools/cc/README.md` lists. The matching build needs neither
- an NTSC-U disc image (obtained legally)

Arch Linux: `# pacman -S lib32-gcc-libs`. Debian/Ubuntu: `# apt install -y ninja-build python3-venv`.
Fedora: `# dnf install -y ninja-build glibc.i686`.

Make a `disc` directory in the root of this repository, and copy the files from the NTSC-U game disc. Only
`disc/SLUS_203.26` is needed to build; the rest of the disc is for asset work later.

If what you have is a disc image rather than loose files, pull just the executable out of it:

```bash
$ mkdir -p disc
$ isoinfo -i /path/to/ssx.iso -x '/SLUS_203.26;1' > disc/SLUS_203.26
$ sha1sum disc/SLUS_203.26
45e9fd5fa4c0b30ffbd4155a9e256d5eabc65d23  disc/SLUS_203.26
```

Keep the image itself outside the working tree; `disc/`, `disc_*/` and the usual disc-image extensions are
ignored. Executables of other builds, kept for reference, go in `disc_*/` folders (`doc/name_sources.md` lists
them).

Download the toolchain, the decompals binutils and ee-gcc 2.9, both pinned and checked against a sha256:

```bash
$ ./download.sh
```

Neither lives in the repository. Re-running is a no-op once the versions on disk match the pins; delete
`tools/binutils` or `tools/cc/ee-991111-01` to force a re-download. See `tools/cc/README.md` for where the
compiler comes from and under what terms.

Set up Python for splat, either with pipenv (`pipenv install`, then prefix commands with `pipenv run`) or
with a plain virtual environment:

```bash
$ python3 -m venv .venv && . .venv/bin/activate
$ pip install splat64==0.50.1 spimdisasm rabbitizer ninja ninja-syntax n64img pygfxd crunch64 mapfile-parser
```

## Building

```bash
$ ./configure.py && ninja
```

The build is correct when the rebuilt image is byte-identical to the disc's executable, which `ninja` checks
for you against `config/checksum.sha1` (`out/SLUS_203.26: OK`). Pass `--skip-checksum` to `configure.py` while
you are deliberately mid-change, and `-c` to re-split from scratch after changing `config/us/symbol_addrs.txt`.

## Tools

| | |
| --- | --- |
| `python -m mapfile_parser first_diff out/SLUS_203.26.map disc/SLUS_203.26` | report the first byte that diverges from the disc's executable, and which symbol it is in |
| `tools/compdb` | write `compile_commands.json` for clangd |
| `./configure.py --objects` | build objects twice, into `obj/target` and `obj/current`, and write `objdiff.json` |
| `tools/rtti_extract.py`, `tools/rtti_verify.py`, `tools/rtti_symbols.py` | recover classes, vtables and file markers from the game's RTTI, check them, and write the names into the symbol list |
| `tools/check_func.py`, `tools/rename_symbol.py`, `tools/worker_setup.sh` | diff a decompiled function against retail with objdiff, give a function its mangled name, prepare a worktree (`doc/decomp_workflow.md`) |
| `tools/matching_report.py`, `tools/progress.py` | write `MATCHING.md` and `doc/progress.svg` / print the headline numbers (see Progress report) |
| `tools/not_counted.py` | which code the progress figures leave out: Sony's SDK, the compiler's runtime and the C library, all kept as assembly |
| `tools/tu_bounds.py` | find source-file bounds in `.text` from the RTTI markers and name them; writes `doc/evidence/tu_bounds_ntsc.tsv` |

## Progress report

`MATCHING.md` and `doc/progress.svg` are generated by `tools/matching_report.py` from the per-function objects
(`./configure.py -c --objects && ninja -j3`), using the same match rules as `tools/check_func.py`. Restore the
matching build afterwards with `./configure.py -c && ninja -j3`. See `doc/decomp_workflow.md`.

Enable the pre-commit hook once per clone, so `MATCHING.md` and the progress graphic stay current:

```bash
$ git config core.hooksPath tools/hooks
```

It regenerates both for commits that touch `src/`, `include/` or `config/` (not on `worktree-agent-*` branches),
then rebuilds the matching build. It takes a few minutes; where the build environment is missing it prints a
note and lets the commit through.

## Documentation

- `doc/styleguide.md`: naming and formatting, adapted from the SSX 3 decomp's guide.
- `doc/manager_brief.md`: for whoever runs the project: state, open decisions, process and tooling.
- `doc/name_sources.md`: where names come from and how far to trust each source.

## Credits and licence

This project was started from [ssxdecomp/ssxtricky](https://github.com/ssxdecomp/ssxtricky), which set up the
build, the compiler and the first names. That project is separate and has its own rules for contributions;
work from this repository is not offered to it.

The project's own source code, tools and documentation are licensed under the GNU General Public License
v3.0; see `LICENSE`. The files inherited from the upstream project were published there without a licence
file. The licence covers this repository's contents only. SSX Tricky itself, its code, assets
and trademarks belong to Electronic Arts, and nothing here grants any right to them.
