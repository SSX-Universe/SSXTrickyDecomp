#include "common.h"

// The compiler's runtime, not EA's code: operator new. It stays assembly.
INCLUDE_ASM("libgcc/opnew", __builtin_new);
