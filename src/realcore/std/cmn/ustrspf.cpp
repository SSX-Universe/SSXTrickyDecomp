#include "common.h"

#ifdef SKIP_ASM
#include "ustr.h"
#endif

INCLUDE_ASM("realcore/std/cmn/ustrspf", format_uint);
#ifdef SKIP_ASM
unsigned short* format_uint(unsigned short* end, unsigned int value, unsigned int base,
                              const unsigned short* digits)
{
    if (value == 0) {
        *--end = digits[0];
    } else {
        do {
            *--end = digits[value % base];
            value /= base;
        } while (value);
    }
    return end;
}
#endif

INCLUDE_ASM("realcore/std/cmn/ustrspf", func_002C44D8);

INCLUDE_ASM("realcore/std/cmn/ustrspf", format_double);

INCLUDE_ASM("realcore/std/cmn/ustrspf", output_number__FPPUsdiiiiPCUs);

INCLUDE_ASM("realcore/std/cmn/ustrspf", func_002C48E8);

INCLUDE_ASM("realcore/std/cmn/ustrspf", USTR_sprintf);
