#include "common.h"

#ifdef SKIP_ASM
#include "memfill.h"
#include "realmem.h"
#include "string.h"

extern int D_003BB978;         // the default memory flags
extern const char* D_003BB98C; // the default block name
#endif

INCLUDE_ASM("realcore/system/cmn/memfill", MEM_fill);

INCLUDE_ASM("realcore/system/cmn/memfill", MEM_clear);
#ifdef SKIP_ASM
void MEM_clear(void* dest, int count)
{
    MEM_fill(dest, 0, count);
}
#endif

INCLUDE_ASM("realcore/system/cmn/memfill", func_002CC958);
#ifdef SKIP_ASM
void* func_002CC958(int size)
{
    return REAL__MEM_alloc(D_003BB98C, size, D_003BB978);
}
#endif

INCLUDE_ASM("realcore/system/cmn/memfill", func_002CC980);
#ifdef SKIP_ASM
void func_002CC980(void* block)
{
    REAL__MEM_free(block);
}
#endif
