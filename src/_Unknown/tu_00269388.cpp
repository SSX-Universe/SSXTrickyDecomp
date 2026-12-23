#include "common.h"
#ifdef SKIP_ASM
#pragma implementation "fe3dstate.h"
#endif
#include "fe/fe3dstate.h"
#include "realmem.h"

INCLUDE_ASM("_Unknown/tu_00269388", _$_20cListFE3DGetExtentOp);

INCLUDE_ASM("_Unknown/tu_00269388", _$_18cListFE3DOnInputOp);

INCLUDE_ASM("_Unknown/tu_00269388", _$_17cListFE3DFormatOp);

INCLUDE_ASM("_Unknown/tu_00269388", _$_25cListFE3DUpdateActivityOp);

INCLUDE_ASM("_Unknown/tu_00269388", _$_24cListFE3DResetActivityOp);

INCLUDE_ASM("_Unknown/tu_00269388", _$_23cListFE3DSkipActivityOp);

INCLUDE_ASM("_Unknown/tu_00269388", _$_17cListFE3DOffsetOp);

INCLUDE_ASM("_Unknown/tu_00269388", func_002693C0);

INCLUDE_ASM("_Unknown/tu_00269388", __tf17cListFE3DUpdateOp);

INCLUDE_ASM("_Unknown/tu_00269388", _$_17cListFE3DUpdateOp);

INCLUDE_ASM("_Unknown/tu_00269388", func_00269448);

INCLUDE_ASM("_Unknown/tu_00269388", __tf21cListFE3DRenderTextOp);

INCLUDE_ASM("_Unknown/tu_00269388", _$_21cListFE3DRenderTextOp);

INCLUDE_ASM("_Unknown/tu_00269388", func_002694D0);

INCLUDE_ASM("_Unknown/tu_00269388", __tf17cListFE3DRenderOp);

INCLUDE_ASM("_Unknown/tu_00269388", _$_17cListFE3DRenderOp);

INCLUDE_ASM("_Unknown/tu_00269388", _$_13cListOperator);
#ifdef SKIP_ASM
cListOperator::~cListOperator()
{
}
#endif

INCLUDE_ASM("_Unknown/tu_00269388", __tf13cListOperator);

INCLUDE_ASM("_Unknown/tu_00269388", func_002695C8__FPv);
#ifdef SKIP_ASM
// Gives a block back to the game's pool when it lies inside it, otherwise to REAL (a copy of operator delete).
void func_002695C8(void* block)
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

INCLUDE_ASM("_Unknown/tu_00269388", func_00269608__FP8t4Vectorffff);
#ifdef SKIP_ASM
// Sets the four components.
void func_00269608(t4Vector* v, float x, float y, float z, float w)
{
    v->Vector.X = x;
    v->Vector.Y = y;
    v->Vector.Z = z;
    v->Vector.W = w;
}
#endif

INCLUDE_ASM("_Unknown/tu_00269388", onListNode__20cListFE3DGetExtentOpP9cListNode);
#ifdef SKIP_ASM
// Descriptive name: lowers a limit to a smaller value. Retail keeps the lower corner's address in two registers here
// ($2 for x and y, a copy in $3 for z), which GCC does for the reference arguments of inline functions; with the
// comparisons written in place it uses one register.
static inline void lowerTo(float& limit, float value)
{
    if (value < limit) {
        limit = value;
    }
}

// Descriptive name: raises a limit to a larger value.
static inline void raiseTo(float& limit, float value)
{
    if (value > limit) {
        limit = value;
    }
}

// Widens the extent so far by the widget's own.
void* cListFE3DGetExtentOp::onListNode(cListNode* pNode)
{
    cFE3DWidget* widget = static_cast<cFE3DWidget*>(pNode);
    if (widget->Unknown14) {
        t3Vector low;
        t3Vector high;
        widget->unknownSlot36(&low, &high);
        lowerTo(Unknown4->Vector.X, low.Vector.X);
        lowerTo(Unknown4->Vector.Y, low.Vector.Y);
        lowerTo(Unknown4->Vector.Z, low.Vector.Z);
        raiseTo(Unknown8->Vector.X, high.Vector.X);
        raiseTo(Unknown8->Vector.Y, high.Vector.Y);
        raiseTo(Unknown8->Vector.Z, high.Vector.Z);
    }
    return 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_00269388", __tf20cListFE3DGetExtentOp);

INCLUDE_ASM("_Unknown/tu_00269388", onListNode__18cListFE3DOnInputOpP9cListNode);
#ifdef SKIP_ASM
void* cListFE3DOnInputOp::onListNode(cListNode* pNode)
{
    cFE3DWidget* widget = static_cast<cFE3DWidget*>(pNode);
    if (widget->unknownSlot28(Unknown4)) {
        return widget;
    }
    return 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_00269388", __tf18cListFE3DOnInputOp);

INCLUDE_ASM("_Unknown/tu_00269388", onListNode__17cListFE3DFormatOpP9cListNode);
#ifdef SKIP_ASM
void* cListFE3DFormatOp::onListNode(cListNode* pNode)
{
    static_cast<cFE3DWidget*>(pNode)->unknownSlot39();
    return 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_00269388", __tf17cListFE3DFormatOp);

INCLUDE_ASM("_Unknown/tu_00269388", onListNode__25cListFE3DUpdateActivityOpP9cListNode);
#ifdef SKIP_ASM
void* cListFE3DUpdateActivityOp::onListNode(cListNode* pNode)
{
    static_cast<cFE3DWidget*>(pNode)->unknownSlot8();
    return 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_00269388", __tf25cListFE3DUpdateActivityOp);

INCLUDE_ASM("_Unknown/tu_00269388", func_002698E8);

INCLUDE_ASM("_Unknown/tu_00269388", __tf24cListFE3DResetActivityOp);

INCLUDE_ASM("_Unknown/tu_00269388", func_00269968);

INCLUDE_ASM("_Unknown/tu_00269388", __tf23cListFE3DSkipActivityOp);

INCLUDE_ASM("_Unknown/tu_00269388", func_002699E8);
