#include "common.h"
#include "realmem.h"

INCLUDE_ASM("_Unknown/tu_00186AB0", __tf12cVideoModule);

INCLUDE_ASM("_Unknown/tu_00186AB0", func_00186B00);

INCLUDE_ASM("_Unknown/tu_00186AB0", func_00186B28);

INCLUDE_ASM("_Unknown/tu_00186AB0", func_00186B68__FPv);
#ifdef SKIP_ASM
// The same code as operator delete, once more.
void func_00186B68(void* block)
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
