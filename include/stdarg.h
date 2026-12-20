#ifndef STDARG_H
#define STDARG_H

// Minimal stand-in for the EE compiler's <stdarg.h>. With -mabi=eabi on the R5900 (single-float), the
// argument registers are spilled next to each other on entry and va_list is a plain pointer to them.

typedef char* va_list;

// As GCC 2.95's va-mips.h does for EABI: the unused integer argument registers are saved just below the
// caller's stack arguments, so the variadic arguments start that many 8-byte slots before __builtin_next_arg.
#define va_start(ap, last) \
    ((ap) = (va_list)__builtin_next_arg(last) - \
            (__builtin_args_info(2) < 8 ? (8 - __builtin_args_info(2)) * 8 : 0))
// Every argument takes one 8-byte slot (GCC 2.95 va-mips.h for EABI with 64-bit registers).
#define va_arg(ap, type) (*(type*)((ap += 8) - 8))
#define va_end(ap) ((void)0)

#endif /* STDARG_H */
