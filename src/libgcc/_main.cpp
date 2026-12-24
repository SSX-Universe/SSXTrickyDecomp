#include "common.h"

INCLUDE_ASM("libgcc/_main", __do_global_dtors);

INCLUDE_ASM("libgcc/_main", __do_global_ctors);

INCLUDE_ASM("libgcc/_main", __main);
