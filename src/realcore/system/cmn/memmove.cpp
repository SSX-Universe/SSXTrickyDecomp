#include "common.h"

#ifdef SKIP_ASM
#include "realmem.h"
#endif

INCLUDE_ASM("realcore/system/cmn/memmove", MEM_move);

INCLUDE_ASM("realcore/system/cmn/memmove", func_002CE298);

INCLUDE_ASM("realcore/system/cmn/memmove", func_002CE2C0);
#ifdef SKIP_ASM
int func_002CE2C0(const void* data)
{
    return data != 0;
}
#endif
