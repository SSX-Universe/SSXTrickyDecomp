#include "common.h"

// The compiler's runtime, not EA's code: exit. It stays assembly.
INCLUDE_ASM("libgcc/_exit", libc__exit);
