#include "common.h"

// The compiler's runtime, not EA's code: set_new_handler, placement new and bad_alloc. It stays assembly.
INCLUDE_ASM("libgcc/new", set_new_handler__FPFv_v);

INCLUDE_ASM("libgcc/new", __nw__FUiPv);

INCLUDE_ASM("libgcc/new", __vn__FUiPv);

INCLUDE_ASM("libgcc/new", what__C9bad_alloc);

INCLUDE_RODATA("libgcc/new", _vt$9bad_alloc);

INCLUDE_ASM("libgcc/new", __tf9bad_alloc);

INCLUDE_ASM("libgcc/new", _$_9bad_alloc);
