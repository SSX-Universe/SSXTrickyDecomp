#include "common.h"
#ifdef SKIP_ASM
#include "_Unknown/tu_00270038.h"
#include "ui/uidef.h"

// Size 0x8. The implicit destructor matches the tail call to the base destructor.
class cListFE3DFindHashNameOp : public cListOperator {
public:
    virtual void* onListNode(cListNode* pNode);

    /* 0x04 */ int Hash;
};
#endif

INCLUDE_ASM("_Unknown/tu_00270038", func_00270038);

INCLUDE_ASM("_Unknown/tu_00270038", func_00270088);

INCLUDE_ASM("_Unknown/tu_00270038", func_00270090);

INCLUDE_ASM("_Unknown/tu_00270038", func_002700C0);

INCLUDE_ASM("_Unknown/tu_00270038", func_00270110);

INCLUDE_ASM("_Unknown/tu_00270038", func_00270118);

INCLUDE_ASM("_Unknown/tu_00270038", func_00270150);

INCLUDE_ASM("_Unknown/tu_00270038", func_002701A0);

INCLUDE_ASM("_Unknown/tu_00270038", onListNode__23cListFE3DFindHashNameOpP9cListNode);
#ifdef SKIP_ASM
void* cListFE3DFindHashNameOp::onListNode(cListNode* pNode)
{
    return static_cast<cFE3DThing*>(pNode)->Unknown74 == Hash ? pNode : 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_00270038", __tf23cListFE3DFindHashNameOp);

INCLUDE_ASM("_Unknown/tu_00270038", _$_23cListFE3DFindHashNameOp);

INCLUDE_ASM("_Unknown/tu_00270038", _$_14cUnknown270218);
#ifdef SKIP_ASM
cUnknown270218::~cUnknown270218()
{
}
#endif

INCLUDE_ASM("_Unknown/tu_00270038", func_00270238);

INCLUDE_ASM("_Unknown/tu_00270038", func_00270260);

INCLUDE_ASM("_Unknown/tu_00270038", func_002702A0);
