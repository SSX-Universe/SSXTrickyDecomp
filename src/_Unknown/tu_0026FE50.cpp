#include "common.h"
#ifdef SKIP_ASM
#include "_Unknown/tu_00270038.h"
#include "fe/fe3dscene.h"
// This one adds the static initialiser retail has.
#include "ui/overlaydefaults.h"
#include "ui/uilistops.h"
#endif

INCLUDE_ASM("_Unknown/tu_0026FE50", func_0026FE50__FP5cListUi);
#ifdef SKIP_ASM
// Finds a thing by the hash of its name.
cListNode* func_0026FE50(cList* list, unsigned int hash)
{
    cListFE3DFindHashNameOp op;
    op.Hash = hash;
    return static_cast<cListNode*>(list->traverseFlat(&op));
}
#endif

INCLUDE_ASM("_Unknown/tu_0026FE50", func_0026FEB0__10cFE3DScene);
#ifdef SKIP_ASM
void cFE3DScene::func_0026FEB0()
{
    destroyList();
}
#endif

INCLUDE_ASM("_Unknown/tu_0026FE50", func_0026FEB8__10cFE3DScene);
#ifdef SKIP_ASM
void cFE3DScene::func_0026FEB8()
{
    cUnknown270218 matrix;
    static_cast<t4Matrix&>(matrix) = t4Matrix::Identity;
    cListFE3DRenderOp op;
    op.Unknown4 = reinterpret_cast<int>(&matrix);
    traverseFlat(&op);
}
#endif

INCLUDE_ASM("_Unknown/tu_0026FE50", func_0026FF40__10cFE3DScene);
#ifdef SKIP_ASM
void cFE3DScene::func_0026FF40()
{
    cListFE3DRenderTextOp op;
    traverseFlat(&op);
}
#endif

INCLUDE_ASM("_Unknown/tu_0026FE50", func_0026FF88__10cFE3DScene);
#ifdef SKIP_ASM
void cFE3DScene::func_0026FF88()
{
    cListFE3DUpdateOp op;
    traverseFlat(&op);
}
#endif

INCLUDE_ASM("_Unknown/tu_0026FE50", _GLOBAL_$I$func_0026FE50__FP5cListUi);

INCLUDE_ASM("_Unknown/tu_0026FE50", func_00270008);

INCLUDE_RODATA("_Unknown/tu_0026FE50", _vt$23cListFE3DFindHashNameOp);

