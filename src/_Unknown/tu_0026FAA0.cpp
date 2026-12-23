#include "common.h"
#include "_Unknown/tu_0026FAA0.h"
#include "realmem.h"

INCLUDE_ASM("_Unknown/tu_0026FAA0", func_0026FAA0);

INCLUDE_ASM("_Unknown/tu_0026FAA0", func_0026FAF0);

INCLUDE_ASM("_Unknown/tu_0026FAA0", onListNode__36cListFE3DSetActiveDefaultStartDataOpP9cListNode);
#ifdef SKIP_ASM
void* cListFE3DSetActiveDefaultStartDataOp::onListNode(cListNode* pNode)
{
    static_cast<cFE3DThing*>(pNode)->unknownSlot5();
    return 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_0026FAA0", __tf36cListFE3DSetActiveDefaultStartDataOp);

INCLUDE_ASM("_Unknown/tu_0026FAA0", _$_36cListFE3DSetActiveDefaultStartDataOp);

INCLUDE_ASM("_Unknown/tu_0026FAA0", func_0026FB80);

INCLUDE_ASM("_Unknown/tu_0026FAA0", func_0026FBB0);

INCLUDE_ASM("_Unknown/tu_0026FAA0", func_0026FC00);

INCLUDE_ASM("_Unknown/tu_0026FAA0", func_0026FC08);

INCLUDE_ASM("_Unknown/tu_0026FAA0", func_0026FC10);

INCLUDE_ASM("_Unknown/tu_0026FAA0", func_0026FC40);

INCLUDE_ASM("_Unknown/tu_0026FAA0", func_0026FC90);

INCLUDE_ASM("_Unknown/tu_0026FAA0", func_0026FC98);

INCLUDE_ASM("_Unknown/tu_0026FAA0", func_0026FCC8);

INCLUDE_ASM("_Unknown/tu_0026FAA0", func_0026FD18);

INCLUDE_ASM("_Unknown/tu_0026FAA0", func_0026FD20);

INCLUDE_ASM("_Unknown/tu_0026FAA0", func_0026FD48);

INCLUDE_ASM("_Unknown/tu_0026FAA0", func_0026FD88__FPv);
#ifdef SKIP_ASM
// Gives a block back to the game's pool when it lies inside it, otherwise to REAL (a copy of operator delete).
void func_0026FD88(void* block)
{
    int offset = (int)block - D_00345E48.Start;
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

INCLUDE_ASM("_Unknown/tu_0026FAA0", func_0026FDC8);

INCLUDE_ASM("_Unknown/tu_0026FAA0", func_0026FE00);
