#include "common.h"
#ifdef SKIP_ASM
#include "gamedelete.h"
#endif
#ifdef SKIP_ASM
#include "_Unknown/tu_00270038.h"
#include "fe/fe3dscene.h"
// This one adds the static initialiser retail has.
#include "ui/overlaydefaults.h"
#include "ui/uilistops.h"
#endif

INCLUDE_ASM("_Unknown/tu_0026FE50", findByHashName__FP5cListUi);
#ifdef SKIP_ASM
// Finds a thing by the hash of its name.
// Descriptive name: Finds a thing in a list by the hash of its name.
cListNode* findByHashName(cList* list, unsigned int hash)
{
    cListFE3DFindHashNameOp op;
    op.Hash = hash;
    return static_cast<cListNode*>(list->traverseFlat(&op));
}
#endif

INCLUDE_ASM("_Unknown/tu_0026FE50", destroyThings__10cFE3DScene);
#ifdef SKIP_ASM
void cFE3DScene::destroyThings()
{
    destroyList();
}
#endif

INCLUDE_ASM("_Unknown/tu_0026FE50", render__10cFE3DScene);
#ifdef SKIP_ASM
void cFE3DScene::render()
{
    cUnknown270218 matrix;
    static_cast<t4Matrix&>(matrix) = t4Matrix::Identity;
    cListFE3DRenderOp op;
    op.Unknown4 = reinterpret_cast<int>(&matrix);
    traverseFlat(&op);
}
#endif

INCLUDE_ASM("_Unknown/tu_0026FE50", renderText__10cFE3DScene);
#ifdef SKIP_ASM
void cFE3DScene::renderText()
{
    cListFE3DRenderTextOp op;
    traverseFlat(&op);
}
#endif

INCLUDE_ASM("_Unknown/tu_0026FE50", update__10cFE3DScene);
#ifdef SKIP_ASM
void cFE3DScene::update()
{
    cListFE3DUpdateOp op;
    traverseFlat(&op);
}
#endif

INCLUDE_ASM("_Unknown/tu_0026FE50", _GLOBAL_$I$findByHashName__FP5cListUi);

INCLUDE_ASM("_Unknown/tu_0026FE50", func_00270008);

INCLUDE_RODATA("_Unknown/tu_0026FE50", _vt$23cListFE3DFindHashNameOp);

INCLUDE_ASM("_Unknown/tu_0026FE50", func_00270038);

INCLUDE_ASM("_Unknown/tu_0026FE50", func_00270088);

INCLUDE_ASM("_Unknown/tu_0026FE50", func_00270090);

INCLUDE_ASM("_Unknown/tu_0026FE50", func_002700C0);

INCLUDE_ASM("_Unknown/tu_0026FE50", func_00270110);

INCLUDE_ASM("_Unknown/tu_0026FE50", func_00270118);

INCLUDE_ASM("_Unknown/tu_0026FE50", func_00270150);

INCLUDE_ASM("_Unknown/tu_0026FE50", func_002701A0);

INCLUDE_ASM("_Unknown/tu_0026FE50", onListNode__23cListFE3DFindHashNameOpP9cListNode);
#ifdef SKIP_ASM
void* cListFE3DFindHashNameOp::onListNode(cListNode* pNode)
{
    return static_cast<cFE3DThing*>(pNode)->Unknown74 == Hash ? pNode : 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_0026FE50", __tf23cListFE3DFindHashNameOp);

INCLUDE_ASM("_Unknown/tu_0026FE50", _$_23cListFE3DFindHashNameOp);

INCLUDE_ASM("_Unknown/tu_0026FE50", _$_14cUnknown270218);
#ifdef SKIP_ASM
cUnknown270218::~cUnknown270218()
{
}
#endif

INCLUDE_ASM("_Unknown/tu_0026FE50", func_00270238);

INCLUDE_ASM("_Unknown/tu_0026FE50", func_00270260);

INCLUDE_ASM("_Unknown/tu_0026FE50", func_002702A0);
