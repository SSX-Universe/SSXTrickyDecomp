#include "common.h"
#include "realmem.h"

INCLUDE_ASM("_Unknown/tu_00261030", func_00261030);

INCLUDE_ASM("_Unknown/tu_00261030", func_00261038);

INCLUDE_ASM("_Unknown/tu_00261030", __tf18SphereTreeBufCache);

INCLUDE_ASM("_Unknown/tu_00261030", func_002610A0__FPv);
#ifdef SKIP_ASM
// Frees a block: back to the game's pool if it came from there, otherwise to REAL.
void func_002610A0(void* block)
{
    if (isInPool(&D_00345E48, block)) {
        func_0023D420(&D_00345E48, block);
    } else {
        REAL__MEM_free(block);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00261030", func_002610E0__FPv);
#ifdef SKIP_ASM
// Frees a block: back to the game's pool if it came from there, otherwise to REAL.
void func_002610E0(void* block)
{
    if (isInPool(&D_00345E48, block)) {
        func_0023D420(&D_00345E48, block);
    } else {
        REAL__MEM_free(block);
    }
}
#endif
