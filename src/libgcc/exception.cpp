#include "common.h"

// The compiler's runtime, not EA's code: the C++ runtime's support for exceptions. It stays assembly.
INCLUDE_ASM("libgcc/exception", terminate__Fv);

INCLUDE_ASM("libgcc/exception", set_unexpected__FPFv_v);

INCLUDE_ASM("libgcc/exception", unexpected__Fv);

INCLUDE_ASM("libgcc/exception", __cp_eh_info);

INCLUDE_ASM("libgcc/exception", __start_cp_handler);

INCLUDE_ASM("libgcc/exception", __eh_alloc);

INCLUDE_ASM("libgcc/exception", __eh_free);

INCLUDE_ASM("libgcc/exception", __cplus_type_matcher);

INCLUDE_ASM("libgcc/exception", __cp_push_exception);

INCLUDE_ASM("libgcc/exception", __cp_pop_exception);

INCLUDE_ASM("libgcc/exception", __uncatch_exception);

INCLUDE_ASM("libgcc/exception", __check_eh_spec);

INCLUDE_ASM("libgcc/exception", __throw_bad_cast);

INCLUDE_ASM("libgcc/exception", __throw_bad_typeid);

INCLUDE_ASM("libgcc/exception", uncaught_exception);

INCLUDE_ASM("libgcc/exception", what__C9exception);

INCLUDE_ASM("libgcc/exception", _$_13bad_exception);

INCLUDE_ASM("libgcc/exception", __13bad_exception);

INCLUDE_RODATA("libgcc/exception", _vt$13bad_exception);

INCLUDE_RODATA("libgcc/exception", _vt$9exception);

INCLUDE_ASM("libgcc/exception", __tf13bad_exception);

INCLUDE_ASM("libgcc/exception", _$_9exception);

INCLUDE_ASM("libgcc/exception", __9exception);

INCLUDE_ASM("libgcc/exception", __tf9exception);
