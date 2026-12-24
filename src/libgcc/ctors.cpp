#include "common.h"

// Register and deregister the exception-frame tables of the C++ runtime at startup and at exit. Not EA's code: the toolchain
// adds it when it links, so it stays assembly like the rest of libgcc.
INCLUDE_ASM("libgcc/ctors", func_002BAC00);

INCLUDE_ASM("libgcc/ctors", func_002BAC40);
