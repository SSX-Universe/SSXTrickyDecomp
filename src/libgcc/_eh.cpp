#include "common.h"
#include "cruntime.h"

// The compiler's runtime, not EA's code: the core of the C++ runtime's exception handling. It stays assembly.
INCLUDE_ASM("libgcc/_eh", __default_terminate);

INCLUDE_ASM("libgcc/_eh", __terminate);

INCLUDE_ASM("libgcc/_eh", __throw_type_match);

void __empty()
{
}

INCLUDE_ASM("libgcc/_eh", new_eh_context);

INCLUDE_ASM("libgcc/_eh", __get_eh_context);

INCLUDE_ASM("libgcc/_eh", __get_eh_info);

INCLUDE_ASM("libgcc/_eh", eh_context_initialize);

INCLUDE_ASM("libgcc/_eh", eh_context_static);

INCLUDE_ASM("libgcc/_eh", __get_dynamic_handler_chain);

INCLUDE_ASM("libgcc/_eh", __sjthrow);

INCLUDE_ASM("libgcc/_eh", __get_eh_table_version);

INCLUDE_ASM("libgcc/_eh", __get_eh_table_language);

INCLUDE_ASM("libgcc/_eh", old_find_exception_handler);

INCLUDE_ASM("libgcc/_eh", find_exception_handler);

INCLUDE_ASM("libgcc/_eh", get_reg_addr);

INCLUDE_ASM("libgcc/_eh", copy_reg);

INCLUDE_ASM("libgcc/_eh", next_stack_level);

void __unwinding_cleanup()
{
}

INCLUDE_ASM("libgcc/_eh", throw_helper);

INCLUDE_ASM("libgcc/_eh", __throw);

INCLUDE_ASM("libgcc/_eh", __rethrow);
