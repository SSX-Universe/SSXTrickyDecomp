#include "common.h"
#ifdef SKIP_ASM
#include "bx/bxutil.h"
#include "realmem.h"
#endif

INCLUDE_ASM("_Unknown/tu_0016DF40", func_0016DF40__FPv);
#ifdef SKIP_ASM
// Gives a block back to the game's pool when it came from there, otherwise to REAL.
void func_0016DF40(void* block)
{
    int offset = reinterpret_cast<int>(block) - D_00345E48.Start;
    int inPool = 0;
    if (offset > 0) {
        inPool = offset < D_00345E48.Size;
    }
    if (inPool) {
        func_0023D420(&D_00345E48, block);
    } else {
        REAL__MEM_free(block);
    }
}
#endif
