#include "common.h"

#ifdef SKIP_ASM
#include "realmem.h"
#endif

INCLUDE_ASM("mem/memclass", func_002CD250);

INCLUDE_ASM("mem/memclass", func_002CD278);

INCLUDE_ASM("mem/memclass", MEMCLASS_remove);

INCLUDE_ASM("mem/memclass", func_002CD570);

INCLUDE_ASM("mem/memclass", func_002CD5D8);

INCLUDE_ASM("mem/memclass", func_002CD620);

INCLUDE_ASM("mem/memclass", func_002CD6B0);

INCLUDE_ASM("mem/memclass", MEM_totalunused);

INCLUDE_ASM("mem/memclass", func_002CD790);
#ifdef SKIP_ASM
int func_002CD790(void)
{
    return 0;
}
#endif
