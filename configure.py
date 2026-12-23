#!/usr/bin/env python3
import argparse
import fcntl
import hashlib
import os
import shlex
import shutil
import subprocess
import sys
import json
import re
from pathlib import Path
from typing import Dict, List, Optional, Set, Tuple, Union

import ninja_syntax
import splat
import splat.scripts.split as split
from splat.segtypes.linker_entry import LinkerEntry

ROOT = Path(__file__).parent.resolve()
TOOLS_DIR = ROOT / "tools"
OUTDIR = "out"

# Relative on purpose: splat derives base_path from it, and an absolute one
# writes the checkout location into generated src/*.c. main() chdirs to ROOT.
YAML_FILE = Path("config/us/ssxdvd.yaml")
BASENAME = "SLUS_203.26"
LD_PATH = f"{BASENAME}.ld"
ELF_PATH = f"{OUTDIR}/{BASENAME}"
MAP_PATH = f"{OUTDIR}/{BASENAME}.map"
PRE_ELF_PATH = f"{OUTDIR}/{BASENAME}.elf"

COMMON_INCLUDES = "-Iinclude -Isrc -isystem include/sdk/ee -isystem include/gcc"


CC_DIR = f"{TOOLS_DIR}/cc/ee-991111-01"
DRIVER_PATH_FLAG = f"-B{CC_DIR}/lib/gcc-lib/ee/2.9-ee-991111-01/"

# See tools/cc/README.md for how these were gathered
COMMON_CFLAGS = "-O2 -G0 -fomit-frame-pointer"
# Library units, by path plus the units of the library range (0x2BAC78 on) that have no name yet. The matching build
# compiles them with this flag; the decompiled code of EA's own ones follows LIBRARY_GROUPS below instead.
LIBRARY_CFLAGS = "-fno-edge-lcm"
LIBRARY_PREFIXES = ("lib/", "realcore/", "mem/", "shape/", "snd/", "sce/", "libgcc/")
LIBRARY_UNKNOWN_UNITS = {
    "_Unknown/tu_002BECA0",
    "_Unknown/tu_002C2088",
    "_Unknown/tu_002C34D8",
    "_Unknown/tu_002C3730",
    "_Unknown/tu_002CD798",
    "_Unknown/tu_002D0A80",
    "_Unknown/tu_002D2DB0",
    "_Unknown/tu_002D65F0",
    "_Unknown/tu_002DECAC",
    "_Unknown/tu_002E12A0",
    "_Unknown/tu_002E13F8",
    "_Unknown/tu_002E1D80",
    "_Unknown/tu_002E39D0",
    "_Unknown/tu_002E3A5C",
    "_Unknown/tu_002E3FE0",
    "_Unknown/tu_002E4510",
    "_Unknown/tu_002E4CA0",
    "_Unknown/tu_002E5650",
    "_Unknown/tu_002E62B0",
    "_Unknown/tu_002E82F0",
    "_Unknown/tu_002E9B98",
    "_Unknown/tu_002E9C48",
    "_Unknown/tu_002E9E70",
    "_Unknown/tu_002EA570",
    "_Unknown/tu_002EB630",
    "_Unknown/tu_002F44E0",
    "_Unknown/tu_002F67B0",
    "_Unknown/tu_002F81E0",
    "_Unknown/tu_002F8D68",
    "_Unknown/tu_002F9AF0",
    "_Unknown/unk_002FB528",
}
COMMON_CXXFLAGS = "-fno-exceptions -fno-rtti"
# Retail's game code was built with RTTI: its vtables point at the type-info functions the compiler writes. Only the
# decompiled code (the -DSKIP_ASM objects) turns it on, so that the matching build, which still takes those functions
# from asm, gets no second copy of them. EA's library groups have no type info.
RTTI_CXXFLAGS = "-frtti"

# How the decompiled code (the -DSKIP_ASM objects) of EA's libraries is built, by unit path: the first group with a
# prefix of the unit's path wins. compiler "sn" is SN Systems' ee-gcc 2.95.3 (Wine), "ee990721" ee-gcc 2.9-ee-990721
# with its own `as`, which needs no EE_AS_HAZARDS. The flags replace LIBRARY_CFLAGS. Everything else is built like the
# game. Measured per group: doc/decomp_workflow.md.
LIBRARY_GROUPS = [
    {   # speech: the evidence for this compiler is in doc/evidence/spch_990721.md
        "units": ("lib/spch/",),
        "compiler": "ee990721", "cflags": "",
    },
    {   # files, memory, system and shapes
        "units": ("realcore/", "mem/", "shape/", "_Unknown/tu_002C2088", "_Unknown/tu_002C34D8", "_Unknown/tu_002C3730",
                  "_Unknown/tu_002CD798"),
        "compiler": "sn", "cflags": "-G8 -fno-strength-reduce -funsigned-char", "asflags": "-G8", "loop_padding": True,
    },
    {   # sound
        "units": ("snd/", "lib/path/", "_Unknown/tu_002BECA0", "_Unknown/tu_002D", "_Unknown/tu_002E0",
                  "_Unknown/tu_002E1", "_Unknown/tu_002E3", "_Unknown/tu_002E4"),
        "compiler": "sn", "cflags": "", "loop_padding": False,
    },
]

# The decompiled code of the game (the -DSKIP_ASM objects of every .cpp unit outside LIBRARY_GROUPS). Only cc1plus is
# 991111b, a Windows program. The preprocessor and `as` are the native ones of 991111: the preprocessed text is the same,
# and so are the objects its `as` makes. The matching build keeps the compiler above. Why: doc/evidence/game_compiler.md.
GAME_DIR = f"{TOOLS_DIR}/cc/ee-991111"
GAME_CC1PLUS = f"{TOOLS_DIR}/cc/ee-991111b/lib/gcc-lib/ee/2.9-ee-991111/cc1plus.exe"
GAME_MISSING = "ee-gcc 2.9-991111b / 991111 / wine not found: needed to compile game code, see tools/cc/README.md"
GAME_CHECKSUMS = "tools/cc/ee-991111b.sha256"
GAME_PATH_FLAG = f"-B{GAME_DIR}/lib/gcc-lib/ee/2.9-ee-991111/"
# 991111b accepts `#pragma implementation` only after it has seen a `#pragma interface`, else it stops with "can only appear
# at top-level". This header holds just that line, which changes nothing in the code it generates.
GAME_PRAGMA_FIX = "include/pragma_interface.h"
GAME_AS = f"{GAME_DIR}/ee/bin/as -G0 -O2 -mabi=eabi"

# SN's compiler and the game's cc1plus are Windows programs, and only they run under Wine, not the assembler. Each checkout
# has a Wine prefix of its own, because one wineserver would serialize the compiles of every worktree.
SN_DIR = f"{TOOLS_DIR}/cc/eegcc-2.95.3-V1.14"
SN_MISSING = "SN ee-gcc 1.14 / wine not found: needed only for EA library units, see tools/cc/README.md"
SN_CHECKSUMS = "tools/cc/eegcc-2.95.3-V1.14.sha256"
RUN_WINE = "tools/run_wine.py"
WINE_POOL = os.path.expanduser("~/.wine-pool")
WINE_PREFIX = os.environ.get("WINEPREFIX") or f"{WINE_POOL}/{ROOT.name}"
WINE_ENV = {"WINEPREFIX": WINE_PREFIX, "WINEDEBUG": "-all", "WINEDLLOVERRIDES": "mscoree,mshtml=", "DISPLAY": ""}
# Where packages put wineserver, or all of Wine, without a link in /usr/bin.
WINE_DIRS = ["/usr/lib/wine", "/usr/lib/x86_64-linux-gnu/wine", "/usr/lib/i386-linux-gnu/wine", "/usr/lib64/wine",
             "/usr/local/bin", "/opt/wine-stable/bin", "/opt/wine-staging/bin", "/opt/wine-devel/bin"]
SN_FLAGS = f"-c {COMMON_INCLUDES} -B{SN_DIR}/lib/gcc-lib/ee/2.95.3/ {COMMON_CFLAGS}"

# The speech library's compiler, a native Linux package that needs no Wine. See tools/cc/README.md for how to install it.
EE_990721_DIR = f"{TOOLS_DIR}/cc/ee-990721"
EE_990721_MISSING = "ee-gcc 2.9-ee-990721 not found: needed only for lib/spch, see tools/cc/README.md"
EE_990721_FLAGS = f"-c {COMMON_INCLUDES} -B{EE_990721_DIR}/lib/gcc-lib/ee/2.9-ee-990721/ {COMMON_CFLAGS}"

COMPILE_C_RULE = f"{CC_DIR}/bin/ee-gcc -c {COMMON_INCLUDES} {DRIVER_PATH_FLAG} {COMMON_CFLAGS} $in"
COMPILE_CXX_RULE = f"{CC_DIR}/bin/ee-gcc -xc++ -c {COMMON_INCLUDES} {DRIVER_PATH_FLAG} {COMMON_CFLAGS} {COMMON_CXXFLAGS} $in"

# The assembler of 991111-01, with the options its driver passes, for the units that GAME_AS doesn't assemble (LIBRARY_GROUPS
# and .c units). Their code goes through EE_AS_HAZARDS first, which puts back the coprocessor nops this one leaves out.
EE_AS = f"{CC_DIR}/ee/bin/as -G0 $asflags -O2 -mabi=eabi"
EE_AS_HAZARDS = "tools/ee_as_hazards.py"

# Path to decompals binutils.
DECOMPALS_BINUTILS = "tools/binutils/"

CATEGORY_MAP = {
    "ai": "AI",
    "bx": "BX engine",
    "input": "Input",
    "intersect": "Intersection",
    "main": "Main",
    "object": "Objects",
    "path": "Paths",
    "render": "Rendering",
    "sound": "Sound",
    "ui": "UI",
    "util": "Utilities",
    "lib": "Libs",
    "data": "Data",
    "_Unknown": "Unknown location",
}

def clean():
    files_to_clean = [
        ".splache",
        ".ninja_log",
        ".ninja_deps",
        "build.ninja",
        "permuter_settings.toml",
        LD_PATH
    ]
    for filename in files_to_clean:
        if os.path.exists(filename):
            os.remove(filename)

    shutil.rmtree("asm", ignore_errors=True)
    shutil.rmtree("assets", ignore_errors=True)
    shutil.rmtree("obj", ignore_errors=True)
    shutil.rmtree("out", ignore_errors=True)


def write_permuter_settings():
    with open("permuter_settings.toml", "w", encoding="utf-8") as f:
        # The permuter runs one native program per try: 991111, whose code differs from 991111b's only in a few functions
        # (doc/evidence/game_compiler.md). tools/check_func.py decides whether a find matches.
        f.write(f"""compiler_command = "{GAME_DIR}/bin/ee-gcc -xc++ -c {COMMON_INCLUDES} {GAME_PATH_FLAG} {COMMON_CFLAGS} {COMMON_CXXFLAGS} -D__GNUC__"
assembler_command = "{DECOMPALS_BINUTILS}/mips-ps2-decompals-as -march=r5900 -mabi=eabi -Iinclude"
compiler_type = "gcc"

[preserve_macros]

[decompme.compilers]
"tools/cc/ee-991111/bin/ee-gcc" = "ee-gcc2.9-991111"
""")

def unit_cflags(entry: LinkerEntry, extra_flags: str = "") -> str:
    """The flags a C/C++ unit adds to the common ones."""
    unit = str(Path(entry.src_paths[0]).with_suffix("")).removeprefix("src/")
    library = unit.startswith(LIBRARY_PREFIXES) or unit in LIBRARY_UNKNOWN_UNITS
    return " ".join(([LIBRARY_CFLAGS] if library else []) + ([extra_flags] if extra_flags else []))


def static_init_step(unit: str) -> str:
    """The last step of a unit's -DSKIP_ASM compile, run with the object as its last argument: for a unit listed in
    config/static_inits.txt, tools/rename_static_init.py, which gives its static initialiser retail's name; else `true`."""
    for line in (ROOT / "config" / "static_inits.txt").read_text().splitlines():
        fields = line.split("#", 1)[0].split()
        if fields and fields[0] == unit:
            names = " ".join(shlex.quote(f"{kind}={name}") for kind, name in zip("ID", fields[1:]))
            step = f"python3 tools/rename_static_init.py {DECOMPALS_BINUTILS}/mips-ps2-decompals- {names}"
            return ninja_syntax.escape(step)
    return "true"


def current_build(entry: LinkerEntry, language: str) -> dict:
    """The rule, flags and variables that compile a C/C++ unit's decompiled code (language: "cc" or "cpp")."""
    unit = str(Path(entry.src_paths[0]).with_suffix("")).removeprefix("src/")
    group = next((g for g in LIBRARY_GROUPS if unit.startswith(g["units"])), None)
    if group is None and language == "cpp":
        library = unit.startswith(LIBRARY_PREFIXES) or unit in LIBRARY_UNKNOWN_UNITS
        return {"task": "cpp_991111b", "extra_flags": "-DSKIP_ASM",
                "variables": {"unitflags": unit_cflags(entry, "" if library else RTTI_CXXFLAGS),
                              "sti_step": static_init_step(unit)}}
    if group is None:
        return {"task": f"{language}_ee_as", "extra_flags": unit_cflags(entry, "-DSKIP_ASM")}
    if group["compiler"] == "ee990721":
        return {"task": f"{language}_990721", "extra_flags": f"{group['cflags']} -DSKIP_ASM".strip()}
    variables = {} if group["loop_padding"] else {"hazardflags": "--no-loop-padding"}
    if "asflags" in group:
        variables["asflags"] = group["asflags"]
    return {
        "task": f"{language}_sn_ee_as",
        "extra_flags": f"{group['cflags']} -DSKIP_ASM".strip(),
        "variables": variables,
    }


def find_wine() -> Tuple[str, str]:
    """The paths of wine and wineserver. Some packages leave wineserver off PATH, so this also looks next to the wine
    binary and in WINE_DIRS. Raises FileNotFoundError when one is nowhere."""
    def find(name, folders):
        return shutil.which(name) or shutil.which(name, path=os.pathsep.join(folders))

    wine = find("wine", WINE_DIRS)
    if not wine:
        raise FileNotFoundError("wine not found")
    server = find("wineserver", [os.path.dirname(os.path.realpath(wine)), *WINE_DIRS])
    if not server:
        raise FileNotFoundError(f"wineserver not found (wine is {wine})")
    return wine, server


def make_wine_prefix(wine: str, server: str, environment: Dict[str, str]):
    """A Wine prefix is 580 MB, nearly all of it Wine's own DLLs. So one template is made per user, and each checkout's
    prefix hard-links the template's drive_c (3 MB) with a registry of its own."""
    template = os.path.join(WINE_POOL, "tricky-template")
    os.makedirs(WINE_POOL, exist_ok=True)
    with open(os.path.join(WINE_POOL, "tricky.lock"), "w", encoding="utf-8") as lock:
        fcntl.flock(lock, fcntl.LOCK_EX)            # another worktree may be doing the same
        if not os.path.isdir(template):
            new = template + ".new"
            shutil.rmtree(new, ignore_errors=True)
            env = {**os.environ, **environment, "WINEPREFIX": new}
            # not the wineboot script: Ubuntu's needs other commands on PATH
            subprocess.run([wine, "wineboot", "-i"], env=env, check=True, capture_output=True, text=True)
            subprocess.run([server, "-w"], env=env, check=True)       # it writes the registry when it exits
            os.rename(new, template)
        if not os.path.isdir(WINE_PREFIX):
            new = WINE_PREFIX + ".new"
            shutil.rmtree(new, ignore_errors=True)
            shutil.copytree(template, new, symlinks=True, copy_function=os.link)
            for name in os.listdir(new):
                if os.path.isfile(os.path.join(new, name)):
                    os.remove(os.path.join(new, name))
                    shutil.copy2(os.path.join(template, name), new)
            os.rename(new, WINE_PREFIX)


def prepare_wine_compiler(program: str, files: List[str], checksums: str, test: List[str], missing: str, used_for: str) -> Optional[str]:
    """Get a Windows compiler ready and return the command that runs it. Returns None, with a warning that says why, when
    one of its files or Wine is missing or doesn't work: the objects that need it then fail to build, everything else is
    unaffected. test: arguments that make it do something harmless."""
    try:
        for path in [program, *files]:
            if not os.path.isfile(path):
                raise FileNotFoundError(f"{path} not found")
        wine, server = find_wine()
        environment = dict(WINE_ENV)
        if not shutil.which("wineserver"):
            environment["WINESERVER"] = server
        for line in (ROOT / checksums).read_text(encoding="utf-8").splitlines():
            digest, name = line.split()
            path = TOOLS_DIR / "cc" / name
            if not path.is_file() or hashlib.sha256(path.read_bytes()).hexdigest() != digest:
                print(f"warning: tools/cc/{name} is missing or isn't the file listed in {checksums}: "
                      f"{used_for} may not compile, or compile differently")
        if not os.path.isdir(WINE_PREFIX):
            make_wine_prefix(wine, server, environment)
        command = ["python3", RUN_WINE, wine, server, program]
        # A Wine without 32-bit support makes a prefix but can't run the compiler.
        subprocess.run([*command, *test], env={**os.environ, **environment}, check=True, capture_output=True,
                       text=True, timeout=300)
    except (OSError, subprocess.SubprocessError) as error:
        detail = [line for name in ("stdout", "stderr") for line in (getattr(error, name, None) or "").strip().splitlines()[-3:]]
        print(f"warning: {missing}\n  reason: " + "\n  ".join([str(error), *detail]))
        return None
    return " ".join([*(f"{k}='{v}'" for k, v in environment.items()), *command])


def prepare_sn_compiler() -> Optional[str]:
    return prepare_wine_compiler(f"{SN_DIR}/bin/ee-gcc.exe", [], SN_CHECKSUMS, ["-dumpversion"], SN_MISSING, "library code")


def prepare_game_compiler() -> Optional[str]:
    native = [f"{GAME_DIR}/bin/ee-gcc", f"{GAME_DIR}/lib/gcc-lib/ee/2.9-ee-991111/cpp", f"{GAME_DIR}/ee/bin/as"]
    return prepare_wine_compiler(GAME_CC1PLUS, native, GAME_CHECKSUMS, ["/dev/null", "-quiet", "-o", "/dev/null"],
                                 GAME_MISSING, "game code")


def build_stuff(linker_entries: List[LinkerEntry], skip_checksum=False, objects_only=False, dual_objects=False, sn_gcc: Optional[str] = None,
                game_cc1plus: Optional[str] = None):
    """
    Build the objects and the final ELF file.
    If objects_only is True, only build objects and skip linking/checksum.
    If dual_objects is True, build objects twice: once normally, once with -DSKIP_ASM.
    sn_gcc and game_cc1plus are the commands that run SN's compiler and the game's; without one, the objects that need it
    fail to build.
    """
    built_objects: Set[Path] = set()
    objdiff_units = []  # For objdiff.json
    implicit_inputs = {task: [EE_AS_HAZARDS] for task in ("cc_ee_as", "cpp_ee_as")}
    implicit_inputs.update({task: [EE_AS_HAZARDS, RUN_WINE] for task in ("cc_sn_ee_as", "cpp_sn_ee_as")})
    implicit_inputs["cpp_991111b"] = [RUN_WINE, GAME_PRAGMA_FIX]
    unbuildable = set()
    if not sn_gcc:
        unbuildable |= {"cc_sn_ee_as", "cpp_sn_ee_as"}
    if not game_cc1plus:
        unbuildable.add("cpp_991111b")
    has_990721 = os.path.isfile(f"{EE_990721_DIR}/bin/ee-gcc")
    if not has_990721:
        unbuildable |= {"cc_990721", "cpp_990721"}
        if dual_objects:
            print(f"warning: {EE_990721_MISSING}")

    def build(
        object_paths: Union[Path, List[Path]],
        src_paths: List[Path],
        task: str,
        variables: Dict[str, str] = None,
        implicit_outputs: List[str] = None,
        out_dir: str = None,
        extra_flags: str = "",
        collect_objdiff: bool = False,
        orig_entry=None,
    ):
        """
        Helper function to build objects.
        """
        # Handle none parameters
        if variables is None:
            variables = {}

        if implicit_outputs is None:
            implicit_outputs = []

        # Convert object_paths to list if it is not already
        if not isinstance(object_paths, list):
            object_paths = [object_paths]

        # Only rewrite output path to .o if out_dir is set (i.e. --objects mode)
        if out_dir:
            new_object_paths = []
            for obj in object_paths:
                obj = Path(obj)
                stem = obj.stem
                if obj.suffix in [".s", ".c" , ".cpp"]:
                    stem = obj.stem
                else:
                    if obj.suffix == ".o" and obj.with_suffix("").suffix in [".cpp",".s", ".c"]:
                        stem = obj.with_suffix("").stem
                target_dir = out_dir if out_dir else obj.parent
                new_obj = Path(target_dir) / (stem + ".o")
                new_object_paths.append(new_obj)
            object_paths = new_object_paths

        # Otherwise, use the original object_paths (with .s.o, .c.o, etc.)

        # Convert paths to strings
        object_strs = [str(obj) for obj in object_paths]

        # Add object paths to built_objects
        for idx, object_path in enumerate(object_paths):
            if object_path.suffix == ".o":
                built_objects.add(object_path)
            # Add extra_flags to variables if present
            build_vars = variables.copy()
            if extra_flags:
                build_vars["cflags"] = extra_flags
            ninja.build(
                outputs=[str(object_path)],
                rule=task,
                inputs=[str(s) for s in src_paths],
                variables=build_vars,
                implicit=implicit_inputs.get(task),
                implicit_outputs=implicit_outputs,
            )
            # Collect for objdiff.json if requested
            if collect_objdiff and orig_entry is not None:
                src = src_paths[0] if src_paths else None
                if src:
                    src = Path(src)
                    # Always use the final "matched" name, i.e. as if it will be in src/ with no asm/ prefix
                    try:
                        # If the file is in asm/, replace asm/ with nothing (just drop asm/)
                        if src.parts[0] == "asm":
                            rel = Path(*src.parts[1:])
                        elif src.parts[0] == "src":
                            rel = Path(*src.parts[1:])
                        else:
                            rel = src
                        # Remove extension for the name
                        name = str(rel.with_suffix(""))
                    except Exception:
                        name = str(src.with_suffix(""))
                else:
                    name = object_path.stem
                if "target" in str(object_path):
                    target_path = str(object_path)
                    # Determine if a .c or .cpp file exists in src/ for this unit (recursively)
                    src_base = rel.with_suffix("")
                    src_c_files = list(Path("src").rglob(src_base.name + ".c"))
                    src_cpp_files = list(Path("src").rglob(src_base.name + ".cpp"))
                    has_src = bool(src_c_files or src_cpp_files)
                    # Determine the category based on the name
                    categories = [name.split("/")[0]]
                    unit = {
                        "name": name,
                        "target_path": target_path,
                        "metadata": {
                            "progress_categories": categories,
                        }
                    }
                    if has_src:
                        base_path = str(object_path).replace("target", "current")
                        unit["base_path"] = base_path
                        if current_build(orig_entry, task)["task"] in unbuildable:
                            unit["metadata"]["not_built"] = True        # for the tools that go through every unit
                    objdiff_units.append(unit)

    ninja = ninja_syntax.Writer(open(str(ROOT / "build.ninja"), "w", encoding="utf-8"), width=9999)

    ld_args = "-EL -T config/undefined_syms_auto.txt -T config/undefined_funcs_auto.txt -Map $mapfile -T $in -o $out"

    ninja.rule(
        "as",
        description="as $in",
        command=f"cpp {COMMON_INCLUDES} $in -o  - | {DECOMPALS_BINUTILS}/mips-ps2-decompals-as -no-pad-sections -EL -march=5900 -mabi=eabi -Iinclude -o $out",
    )

    # Units that still hold INCLUDE_ASM are assembled with binutils: EE GCC's own assembler pads short loops
    # (its R5900 short-loop workaround) in retail asm that already has them laid out, and the unit grows.
    binutils_as = f"{DECOMPALS_BINUTILS}/mips-ps2-decompals-as -no-pad-sections -EL -march=5900 -mabi=eabi -Iinclude"
    strip = f"{DECOMPALS_BINUTILS}/mips-ps2-decompals-strip $out -N dummy-symbol-name"
    # Both preprocessors write the headers a unit includes to $out.d. ninja keeps them in .ninja_deps and deletes the file.
    write_headers = "-Wp,-MD,$out.d"
    headers = {"depfile": "$out.d", "deps": "gcc"}
    ninja.rule(
        "cc",
        description="cc $in",
        command=f"{COMPILE_C_RULE} $cflags {write_headers} -S -o $out.s && {binutils_as} $out.s -o $out && {strip}",
        **headers,
    )

    ninja.rule(
        "cpp",
        description="cpp $in",
        command=f"{COMPILE_CXX_RULE} $cflags {write_headers} -S -o $out.s && {binutils_as} $out.s -o $out && {strip}",
        **headers,
    )

    # Fully compiled code (the -DSKIP_ASM objects) needs EE GCC's own assembler: binutils doesn't reproduce its short-loop
    # padding and `move` encoding. The game's goes through 991111's, which writes retail's nops itself.
    no_game = f"echo '{GAME_MISSING}' && false"
    ninja.rule(
        "cpp_991111b",
        description="cpp (991111b) $in",
        command=no_game if not game_cc1plus else
                f"{GAME_DIR}/bin/ee-gcc -xc++ -E -include {GAME_PRAGMA_FIX} {COMMON_INCLUDES} {GAME_PATH_FLAG} {COMMON_CFLAGS} "
                f"{COMMON_CXXFLAGS} $in $cflags {write_headers} -o $out.ii && "
                f"{game_cc1plus} $out.ii -quiet -dumpbase $in {COMMON_CFLAGS} {COMMON_CXXFLAGS} $unitflags -o $out.s && "
                f"{GAME_AS} -o $out $out.s && {strip} && $sti_step $out",
        **headers,
    )

    # The units that are compiled another way: 991111-01's assembler, with its missing nops put back.
    ee_as = f"python3 {EE_AS_HAZARDS} $hazardflags $out.s $out.hazards.s && {EE_AS} -o $out $out.hazards.s"
    ninja.rule(
        "cc_ee_as",
        description="cc $in",
        command=f"{COMPILE_C_RULE} $cflags {write_headers} -S -o $out.s && {ee_as} && {strip}",
        **headers,
    )

    ninja.rule(
        "cpp_ee_as",
        description="cpp $in",
        command=f"{COMPILE_CXX_RULE} $cflags {write_headers} -S -o $out.s && {ee_as} && {strip}",
        **headers,
    )

    # The same with SN's compiler, for EA's libraries.
    no_sn = f"echo '{SN_MISSING}' && false"
    ninja.rule(
        "cc_sn_ee_as",
        description="cc (sn) $in",
        command=no_sn if not sn_gcc else f"{sn_gcc} {SN_FLAGS} $in $cflags {write_headers} -S -o $out.s && {ee_as} && {strip}",
        **headers,
    )

    ninja.rule(
        "cpp_sn_ee_as",
        description="cpp (sn) $in",
        command=no_sn if not sn_gcc else f"{sn_gcc} -xc++ {SN_FLAGS} {COMMON_CXXFLAGS} $in $cflags {write_headers} -S -o $out.s && {ee_as} && {strip}",
        **headers,
    )

    # And with ee-gcc 2.9-ee-990721 and the assembler of the same package, for the speech library.
    no_990721 = f"echo '{EE_990721_MISSING}' && false"
    as_990721 = f"{EE_990721_DIR}/ee/bin/as -G0 -O2 -mabi=eabi -o $out $out.s"
    for language, flags in (("cc", ""), ("cpp", f"-xc++ {COMMON_CXXFLAGS} ")):
        ninja.rule(
            f"{language}_990721",
            description=f"{language} (990721) $in",
            command=no_990721 if not has_990721 else
                    f"{EE_990721_DIR}/bin/ee-gcc {flags}{EE_990721_FLAGS} $in $cflags {write_headers} -S -o $out.s && "
                    f"{as_990721} && {strip}",
            **headers,
        )

    ninja.rule(
        "ld",
        description="link $out",
        command=f"{DECOMPALS_BINUTILS}/mips-ps2-decompals-ld {ld_args}",
    )

    if not skip_checksum:
        ninja.rule(
            "sha1sum",
            description="sha1sum $in",
            command="sha1sum -c $in && touch $out",
        )

    ninja.rule(
        "elf",
        description="elf $out",
        command=f"{DECOMPALS_BINUTILS}/mips-ps2-decompals-objcopy $in $out -O binary",
    )

    # Add recipes for everything
    for entry in linker_entries:
        seg = entry.segment

        if seg.type[0] == ".":
            continue

        if entry.object_path is None:
            continue

        if isinstance(seg, splat.segtypes.common.asm.CommonSegAsm) or isinstance(
            seg, splat.segtypes.common.data.CommonSegData
        ):
            if dual_objects:
                build(entry.object_path, entry.src_paths, "as", out_dir="obj/target", collect_objdiff=True, orig_entry=entry)
                build(entry.object_path, entry.src_paths, "as", out_dir="obj/current", extra_flags="-DSKIP_ASM")
            else:
                build(entry.object_path, entry.src_paths, "as")
        # CommonSegCpp subclasses CommonSegC, so it must be tested first or every
        # cpp segment is built with the `cc` rule and loses COMMON_CXXFLAGS.
        elif isinstance(seg, splat.segtypes.common.cpp.CommonSegCpp):
            if dual_objects:
                build(entry.object_path, entry.src_paths, "cpp", out_dir="obj/target", extra_flags=unit_cflags(entry), collect_objdiff=True, orig_entry=entry)
                build(entry.object_path, entry.src_paths, out_dir="obj/current", **current_build(entry, "cpp"))
            else:
                build(entry.object_path, entry.src_paths, "cpp", extra_flags=unit_cflags(entry))
        elif isinstance(seg, splat.segtypes.common.c.CommonSegC):
            if dual_objects:
                build(entry.object_path, entry.src_paths, "cc", out_dir="obj/target", extra_flags=unit_cflags(entry), collect_objdiff=True, orig_entry=entry)
                build(entry.object_path, entry.src_paths, out_dir="obj/current", **current_build(entry, "cc"))
            else:
                build(entry.object_path, entry.src_paths, "cc", extra_flags=unit_cflags(entry))
        elif isinstance(seg, splat.segtypes.common.databin.CommonSegDatabin):
            if dual_objects:
                build(entry.object_path, entry.src_paths, "as", out_dir="obj/target", collect_objdiff=True, orig_entry=entry)
                build(entry.object_path, entry.src_paths, "as", out_dir="obj/current", extra_flags="-DSKIP_ASM")
            else:
                build(entry.object_path, entry.src_paths, "as")
        elif isinstance(seg, splat.segtypes.common.rodatabin.CommonSegRodatabin):
            if dual_objects:
                build(entry.object_path, entry.src_paths, "as", out_dir="obj/target", collect_objdiff=True, orig_entry=entry)
                build(entry.object_path, entry.src_paths, "as", out_dir="obj/current", extra_flags="-DSKIP_ASM")
            else:
                build(entry.object_path, entry.src_paths, "as")
        elif isinstance(seg, splat.segtypes.common.textbin.CommonSegTextbin):
            if dual_objects:
                build(entry.object_path, entry.src_paths, "as", out_dir="obj/target", collect_objdiff=True, orig_entry=entry)
                build(entry.object_path, entry.src_paths, "as", out_dir="obj/current", extra_flags="-DSKIP_ASM")
            else:
                build(entry.object_path, entry.src_paths, "as")
        elif isinstance(seg, splat.segtypes.common.bin.CommonSegBin):
            if dual_objects:
                build(entry.object_path, entry.src_paths, "as", out_dir="obj/target", collect_objdiff=True, orig_entry=entry)
                build(entry.object_path, entry.src_paths, "as", out_dir="obj/current", extra_flags="-DSKIP_ASM")
            else:
                build(entry.object_path, entry.src_paths, "as")
        else:
            print(f"ERROR: Unsupported build segment type {seg.type}")
            sys.exit(1)

    if objects_only:
        # Write objdiff.json if dual_objects (i.e. --objects)
        if dual_objects:
            objdiff = {
                "$schema": "https://raw.githubusercontent.com/encounter/objdiff/main/config.schema.json",
                "custom_make": "ninja",
                "custom_args": [],
                "build_target": False,
                "build_base": True,
                "watch_patterns": [
                    "src/**/*.c",
                    "src/**/*.cp",
                    "src/**/*.cpp",
                    "src/**/*.cxx",
                    "src/**/*.h",
                    "src/**/*.hp",
                    "src/**/*.hpp",
                    "src/**/*.hxx",
                    "src/**/*.s",
                    "src/**/*.S",
                    "src/**/*.asm",
                    "src/**/*.inc",
                    "src/**/*.py",
                    "src/**/*.yml",
                    "src/**/*.txt",
                    "src/**/*.json"
                ],
                "units": objdiff_units,
                "progress_categories": [ {"id": id, "name": name} for id, name in CATEGORY_MAP.items() ],
            }
            with open("objdiff.json", "w", encoding="utf-8") as f:
                json.dump(objdiff, f, indent=2)
        return

    ninja.build(
        PRE_ELF_PATH,
        "ld",
        LD_PATH,
        implicit=[str(obj) for obj in built_objects],
        variables={"mapfile": MAP_PATH},
    )

    ninja.build(
        ELF_PATH,
        "elf",
        PRE_ELF_PATH,
    )

    # FIXME: Do this in a more elegant way;
    # probably a python script which reads the splat yaml to get the SHA1,
    # rather than needing a seperate sha1 file.
    # My obession with DRY will never stop >:3
    if not skip_checksum:
        ninja.build(
            ELF_PATH + ".ok",
            "sha1sum",
            "config/checksum.sha1",
            implicit=[ELF_PATH],
        )
    else:
        print("Not adding sha1 rule")

def fix_vu_acc_registers():
    """splat writes the VU0 special registers (ACC, Q, I, R) without a '$' in C/C++ segments, for EE GCC's
    old assembler, but the cpp rule assembles with binutils, which needs the '$'. Same fix as the SSX 3
    decomp's configure.py."""
    vu_line = re.compile(r"^(\s*(?:/\*.*?\*/\s*)?v\w*(?:\.\w+)?\s)(.*)$")
    reg = re.compile(r"(?<![\w$])(ACC|Q|I|R)\b")
    for path in (ROOT / "asm" / "nonmatchings").rglob("*.s"):
        lines = path.read_text(encoding="utf-8").split("\n")
        fixed = []
        for line in lines:
            m = vu_line.match(line)
            fixed.append(m.group(1) + reg.sub(r"$\1", m.group(2)) if m else line)
        if fixed != lines:
            path.write_text("\n".join(fixed), encoding="utf-8")


def pad_owned_data():
    """The retail objects' .data, .sdata and .rodata sections are padded to 8 bytes (every unit's piece starts on an
    8-byte boundary). The linker script packs input sections at 4, so a unit that defines its own data in C++
    gets the padding back here (SSX 3's pad_owned_data). A unit whose next yaml entry starts off an 8-byte boundary
    gets none."""
    path = ROOT / LD_PATH
    entries = []        # (start, line) of every yaml entry, both forms
    for line in (ROOT / YAML_FILE).read_text(encoding="utf-8").split("\n"):
        m = re.match(r"\s*- (?:\[|\{.*?start: *)(0x[0-9A-Fa-f]+)", line)
        if m:
            entries.append((int(m.group(1), 16), line))
    owned = set()       # (unit, section) of every `[0x..., .data|.sdata|.rodata, <unit>]` entry to pad
    for i, (start, line) in enumerate(entries):
        m = re.match(r"\s*- \[0x[0-9A-Fa-f]+, (\.(?:data|sdata|rodata)), ([^\]]+)\]", line)
        if m and i + 1 < len(entries) and entries[i + 1][0] % 8 == 0:
            owned.add((m.group(2).strip(), m.group(1)))
    lines = path.read_text(encoding="utf-8").split("\n")
    out = []
    for line in lines:
        out.append(line)
        m = re.match(r"(\s*)\S*?src/(\S+)\.(?:c|cpp)\.o\((\.data|\.sdata|\.rodata)\);", line)
        if m and (m.group(2), m.group(3)) in owned:
            out.append(m.group(1) + ". = ALIGN(., 8);")
    if out != lines:
        path.write_text("\n".join(out), encoding="utf-8")


def main():
    parser = argparse.ArgumentParser(description="Configure the project")
    parser.add_argument(
        "-c",
        "--clean",
        help="Clean artifacts and build",
        action="store_true",
    )
    parser.add_argument(
        "-C",
        "--only-clean",
        help="Only clean artifacts",
        action="store_true",
    )
    parser.add_argument(
        "-s",
        "--skip-checksum",
        help="Skip the checksum step",
        action="store_true",
    )
    parser.add_argument(
        "-o",
        "--objects",
        help="Build objects to obj/target and obj/current (with -DSKIP_ASM), skip linking and checksum",
        action="store_true",
    )
    args = parser.parse_args()

    os.chdir(ROOT)

    do_clean = (args.clean or args.only_clean) or False

    do_skip_checksum = args.skip_checksum
    do_objects = args.objects or False

    if do_clean:
        clean()
        if args.only_clean:
            return

    split.main([YAML_FILE], modes="all", verbose=False)
    fix_vu_acc_registers()
    pad_owned_data()

    linker_entries = split.linker_writer.entries

    if do_objects:
        build_stuff(linker_entries, skip_checksum=True, objects_only=True, dual_objects=True, sn_gcc=prepare_sn_compiler(),
                    game_cc1plus=prepare_game_compiler())
    else:
        build_stuff(linker_entries, do_skip_checksum)

    write_permuter_settings()

if __name__ == "__main__":
    main()
