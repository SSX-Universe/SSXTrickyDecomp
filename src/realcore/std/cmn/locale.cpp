#include "common.h"

#ifdef SKIP_ASM
#include "reallocale.h"
#endif

INCLUDE_ASM("realcore/std/cmn/locale", func_002C4ED8);

INCLUDE_ASM("realcore/std/cmn/locale", func_002C5038);
#ifdef SKIP_ASM
// 50.0%, see doc/problematic_functions.md
void func_002C5038(unsigned short* dest, int flag, unsigned int value)
{
    if (!flag) {
        dest[7] = value;
        unsigned char* bytes = reinterpret_cast<unsigned char*>(&dest[7]);
        for (int i = 2; i != 0; i--) {
            *bytes++ = value;
            value >>= 8;
        }
    }
}
#endif

INCLUDE_ASM("realcore/std/cmn/locale", func_002C5070);
#ifdef SKIP_ASM
// 83.8%, see doc/problematic_functions.md
int func_002C5070(const unsigned short* key, const unsigned char* bytes)
{
    int shift = 0;
    unsigned int value = 0;
    for (int i = 1; i != -1; i--) {
        value += *bytes++ << shift;
        shift += 8;
    }
    return *key - static_cast<unsigned short>(value);
}
#endif

INCLUDE_ASM("realcore/std/cmn/locale", func_002C50B0);

INCLUDE_ASM("realcore/std/cmn/locale", func_002C5160__FP17cUnknownTextTablei);
