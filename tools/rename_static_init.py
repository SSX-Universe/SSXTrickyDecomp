#!/usr/bin/env python3
"""Give a compiled unit's static initialiser retail's name, so objdiff can pair it.

GCC names the initialiser `_GLOBAL_$I$<first public global>`. A unit that defines none gets the name of the object
file plus a random suffix instead (`_GLOBAL_$I$obj_current_tu_0010AFE8.o.iiGaaaaa`), which never pairs with retail's.
config/static_inits.txt lists those units with retail's names; configure.py adds this step to their -DSKIP_ASM compile.
Ported from the SSX 3 decompilation's scripts/rename_static_init.py.

Usage: rename_static_init.py <binutils prefix> I=<retail name> [D=<retail name>] <object>
Only the object's one `_GLOBAL_$I$` (I=) and one `_GLOBAL_$D$` (D=) symbol are renamed; it fails unless there is exactly
one of each kind asked for. The bytes are untouched: check_func.py and check_bytes.py still judge the function.
"""
import subprocess
import sys


def main():
    if len(sys.argv) < 4:
        sys.exit(__doc__)
    prefix, obj = sys.argv[1], sys.argv[-1]
    out = subprocess.run([prefix + "nm", "--defined-only", obj], capture_output=True, text=True, check=True).stdout
    names = [line.split()[-1] for line in out.splitlines() if line.split()]
    args = [prefix + "objcopy"]
    for wanted in sys.argv[2:-1]:
        kind, new = wanted.split("=", 1)
        found = [n for n in names if n.startswith(f"_GLOBAL_${kind}$")]
        if len(found) != 1:
            sys.exit(f"rename_static_init: {obj} has {len(found)} _GLOBAL_${kind}$ symbols, expected 1 "
                     "(see config/static_inits.txt)")
        args += ["--redefine-sym", f"{found[0]}={new}"]
    subprocess.run(args + [obj], check=True)


if __name__ == "__main__":
    main()
