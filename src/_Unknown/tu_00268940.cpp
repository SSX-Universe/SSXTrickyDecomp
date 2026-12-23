#include "common.h"
#ifdef SKIP_ASM
#include "_Unknown/tu_00268940.h"
#include "fe/fe3dstate.h"
#include "bx/appman.h"
#include "render/ps2graphicsman.h"
#include "ui/overlayman_callees.h"
#include "ui/overlaydefaults.h"
#include "ui/overlaycolours.h"
#include "realmem.h"
#include "ui/uilistops.h"

// What slots 10 and 11 of the widget group do; retail has them inside cFE3DDialog's as well.
// Descriptive name: renderGroup.
static inline void renderGroup(cFE3DWGroup* group, int value)
{
    if (group->Unknown14) {
        int saved = D_00337C58->Unknown724->func_001E9448();
        D_00337C58->Unknown724->func_001E9458(saved + group->Unknown70);
        cListFE3DRenderOp op;
        op.Unknown4 = value;
        group->List.traverseFlat(&op);
        D_00337C58->Unknown724->func_001E9458(saved);
    }
}

// The same for the text.
// Descriptive name: renderGroupText.
static inline void renderGroupText(cFE3DWGroup* group)
{
    if (group->Unknown14) {
        int saved = D_00337C58->Unknown724->func_001E9448();
        D_00337C58->Unknown724->func_001E9458(saved + group->Unknown70);
        cListFE3DRenderTextOp op;
        group->List.traverseFlat(&op);
        D_00337C58->Unknown724->func_001E9458(saved);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00268940", __11cFE3DDialogP10cFE3DStateP11cFE3DWidget);

INCLUDE_ASM("_Unknown/tu_00268940", func_00268308__11cFE3DDialog);

INCLUDE_ASM("_Unknown/tu_00268940", func_002686C0__11cFE3DDialogf);

INCLUDE_ASM("_Unknown/tu_00268940", func_00268808__11cFE3DDialogf);

INCLUDE_ASM("_Unknown/tu_00268940", unknownSlot10__11cFE3DDialogi);
#ifdef SKIP_ASM
void cFE3DDialog::unknownSlot10(int value)
{
    if (Unknown14) {
        cPS2GraphicsMan* graphics = D_00337C58->Unknown724;
        int saved = graphics->func_001E9448();
        graphics->func_001E9458(saved + 1);
        renderGroup(this, value);
        graphics->func_001E9458(saved);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00268940", unknownSlot11__11cFE3DDialog);
#ifdef SKIP_ASM
void cFE3DDialog::unknownSlot11()
{
    if (Unknown14) {
        cPS2GraphicsMan* graphics = D_00337C58->Unknown724;
        int saved = graphics->func_001E9448();
        graphics->func_001E9458(saved + Unknown70);
        func_00268308();
        graphics->func_001E9458(saved + 1);
        renderGroupText(this);
        graphics->func_001E9458(saved);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00268940", unknownSlot12__11cFE3DDialog);
#ifdef SKIP_ASM
void cFE3DDialog::unknownSlot12()
{
    cListFE3DUpdateOp op;
    List.traverseFlat(&op);
    if (Unknown10) {
        unknownSlot8();
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00268940", _GLOBAL_$I$unknownSlot10__11cFE3DDialogi);

INCLUDE_ASM("_Unknown/tu_00268940", func_00268CE0__14cUnknown337FE8RC5tARGB);
#ifdef SKIP_ASM
void cUnknown337FE8::func_00268CE0(const tARGB& colour)
{
    func_0014F5F0(colour.A, colour.R, colour.G, colour.B);
}
#endif

INCLUDE_ASM("_Unknown/tu_00268940", unknownSlot16__11cFE3DDialog);
#ifdef SKIP_ASM
int cFE3DDialog::unknownSlot16()
{
    return 1;
}
#endif

INCLUDE_ASM("_Unknown/tu_00268940", func_00268D00__11cFE3DDialogf);
#ifdef SKIP_ASM
void cFE3DDialog::func_00268D00(float value)
{
    Unknown154 = value;
}
#endif

INCLUDE_ASM("_Unknown/tu_00268940", func_00268D08__11cFE3DDialog);
#ifdef SKIP_ASM
float cFE3DDialog::func_00268D08()
{
    return Unknown154;
}
#endif

INCLUDE_ASM("_Unknown/tu_00268940", func_00268D10__11cFE3DDialogRC11tDialogData);
#ifdef SKIP_ASM
void cFE3DDialog::func_00268D10(const tDialogData& value)
{
    Unknown158 = value;
}
#endif

INCLUDE_ASM("_Unknown/tu_00268940", func_00268D38__11cFE3DDialog);
#ifdef SKIP_ASM
tDialogData cFE3DDialog::func_00268D38()
{
    return Unknown158;
}
#endif

INCLUDE_ASM("_Unknown/tu_00268940", func_00268D60__11cFE3DDialogii);
#ifdef SKIP_ASM
void cFE3DDialog::func_00268D60(int index, int value)
{
    Unknown140[index] = value;
}
#endif

INCLUDE_ASM("_Unknown/tu_00268940", func_00268D70__11cFE3DDialogi);
#ifdef SKIP_ASM
int cFE3DDialog::func_00268D70(int index)
{
    return Unknown140[index];
}
#endif

INCLUDE_ASM("_Unknown/tu_00268940", func_00268D80__11cFE3DDialogi);
#ifdef SKIP_ASM
void cFE3DDialog::func_00268D80(int value)
{
    Unknown140[0] = value;
}
#endif

INCLUDE_ASM("_Unknown/tu_00268940", func_00268D88__11cFE3DDialog);
#ifdef SKIP_ASM
int cFE3DDialog::func_00268D88()
{
    return Unknown140[0];
}
#endif

INCLUDE_ASM("_Unknown/tu_00268940", func_00268D90__11cFE3DDialog);
#ifdef SKIP_ASM
bool cFE3DDialog::func_00268D90()
{
    return Unknown140[4] >= 0 && Unknown140[3] >= 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_00268940", func_00268DB0__11cFE3DDialog);
#ifdef SKIP_ASM
bool cFE3DDialog::func_00268DB0()
{
    return Unknown140[1] >= 0 && Unknown140[2] >= 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_00268940", _$_11cFE3DDialog);
#ifdef SKIP_ASM
cFE3DDialog::~cFE3DDialog()
{
}
#endif

INCLUDE_ASM("_Unknown/tu_00268940", __tf11cFE3DDialog);

INCLUDE_ASM("_Unknown/tu_00268940", unknownSlot21__11cFE3DWGroup);
#ifdef SKIP_ASM
int cFE3DWGroup::unknownSlot21()
{
    return 1;
}
#endif

INCLUDE_ASM("_Unknown/tu_00268940", unknownSlot8__11cFE3DWGroup);
#ifdef SKIP_ASM
void cFE3DWGroup::unknownSlot8()
{
    cListFE3DUpdateActivityOp op;
    List.traverseFlat(&op);
    cFE3DWidget::unknownSlot8();
}
#endif

INCLUDE_ASM("_Unknown/tu_00268940", unknownSlot7__11cFE3DWGroup);
#ifdef SKIP_ASM
void cFE3DWGroup::unknownSlot7()
{
    cListFE3DResetActivityOp op;
    List.traverseFlat(&op);
    cFE3DWidget::unknownSlot7();
}
#endif

INCLUDE_ASM("_Unknown/tu_00268940", unknownSlot6__11cFE3DWGroup);
#ifdef SKIP_ASM
void cFE3DWGroup::unknownSlot6()
{
    cListFE3DSkipActivityOp op;
    List.traverseFlat(&op);
    cFE3DThing::unknownSlot6();
}
#endif

INCLUDE_ASM("_Unknown/tu_00268940", unknownSlot28__11cFE3DWGroupPCi);
#ifdef SKIP_ASM
int cFE3DWGroup::unknownSlot28(const int* message)
{
    if (Unknown0A4) {
        return 0;
    }
    cListFE3DOnInputOp op;
    op.Unknown4 = message;
    if (List.traverseFlat(&op)) {
        return 1;
    }
    return 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_00268940", unknownSlot12__11cFE3DWGroup);
#ifdef SKIP_ASM
void cFE3DWGroup::unknownSlot12()
{
    if (Unknown10) {
        cListFE3DUpdateOp op;
        List.traverseFlat(&op);
        unknownSlot8();
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00268940", unknownSlot11__11cFE3DWGroup);
#ifdef SKIP_ASM
void cFE3DWGroup::unknownSlot11()
{
    renderGroupText(this);
}
#endif

INCLUDE_ASM("_Unknown/tu_00268940", unknownSlot10__11cFE3DWGroupi);
#ifdef SKIP_ASM
void cFE3DWGroup::unknownSlot10(int value)
{
    renderGroup(this, value);
}
#endif

INCLUDE_ASM("_Unknown/tu_00268940", unknownSlot39__11cFE3DWGroup);
#ifdef SKIP_ASM
void cFE3DWGroup::unknownSlot39()
{
    cListFE3DFormatOp op;
    List.traverseFlat(&op);
}
#endif

INCLUDE_ASM("_Unknown/tu_00268940", destroyListNode__11cFE3DWGroup);
#ifdef SKIP_ASM
void cFE3DWGroup::destroyListNode()
{
    List.destroyList();
    cListNode::destroyListNode();
}
#endif

INCLUDE_ASM("_Unknown/tu_00268940", unknownSlot36__11cFE3DWGroupP8t4VectorT1);
#ifdef SKIP_ASM
void cFE3DWGroup::unknownSlot36(t4Vector* min, t4Vector* max)
{
    min->Vector.X = min->Vector.Y = min->Vector.Z = 9999.0f;
    max->Vector.X = max->Vector.Y = max->Vector.Z = -9999.0f;
    cListFE3DGetExtentOp op;
    op.Unknown4 = min;
    op.Unknown8 = max;
    List.traverseFlat(&op);
}
#endif

INCLUDE_ASM("_Unknown/tu_00268940", unknownSlot13__11cFE3DWGroupRC8t4Vector);
#ifdef SKIP_ASM
void cFE3DWGroup::unknownSlot13(const t4Vector& value)
{
    cListFE3DOffsetOp op;
    op.Offset = value;
    List.traverseFlat(&op);
    t4Vector offset = value;
    offset.Vector.W = 0.0f;
    Unknown80 += offset;
}
#endif

INCLUDE_ASM("_Unknown/tu_00268940", _$_11cFE3DWGroup);
#ifdef SKIP_ASM
cFE3DWGroup::~cFE3DWGroup()
{
    destroyListNode();
}
#endif

INCLUDE_ASM("_Unknown/tu_00268940", __tf11cFE3DWGroup);

INCLUDE_ASM("_Unknown/tu_00268940", _$_20cListFE3DGetExtentOp);

INCLUDE_ASM("_Unknown/tu_00268940", _$_18cListFE3DOnInputOp);

INCLUDE_ASM("_Unknown/tu_00268940", _$_17cListFE3DFormatOp);

INCLUDE_ASM("_Unknown/tu_00268940", _$_25cListFE3DUpdateActivityOp);

INCLUDE_ASM("_Unknown/tu_00268940", _$_24cListFE3DResetActivityOp);

INCLUDE_ASM("_Unknown/tu_00268940", _$_23cListFE3DSkipActivityOp);

INCLUDE_ASM("_Unknown/tu_00268940", _$_17cListFE3DOffsetOp);

INCLUDE_ASM("_Unknown/tu_00268940", func_002693C0);

INCLUDE_ASM("_Unknown/tu_00268940", __tf17cListFE3DUpdateOp);

INCLUDE_ASM("_Unknown/tu_00268940", _$_17cListFE3DUpdateOp);

INCLUDE_ASM("_Unknown/tu_00268940", func_00269448);

INCLUDE_ASM("_Unknown/tu_00268940", __tf21cListFE3DRenderTextOp);

INCLUDE_ASM("_Unknown/tu_00268940", _$_21cListFE3DRenderTextOp);

INCLUDE_ASM("_Unknown/tu_00268940", func_002694D0);

INCLUDE_ASM("_Unknown/tu_00268940", __tf17cListFE3DRenderOp);

INCLUDE_ASM("_Unknown/tu_00268940", _$_17cListFE3DRenderOp);

INCLUDE_ASM("_Unknown/tu_00268940", _$_13cListOperator);

INCLUDE_ASM("_Unknown/tu_00268940", __tf13cListOperator);

INCLUDE_ASM("_Unknown/tu_00268940", func_002695C8__FPv);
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

INCLUDE_ASM("_Unknown/tu_00268940", func_00269608__FP8t4Vectorffff);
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

INCLUDE_ASM("_Unknown/tu_00268940", onListNode__20cListFE3DGetExtentOpP9cListNode);

INCLUDE_ASM("_Unknown/tu_00268940", __tf20cListFE3DGetExtentOp);

INCLUDE_ASM("_Unknown/tu_00268940", onListNode__18cListFE3DOnInputOpP9cListNode);

INCLUDE_ASM("_Unknown/tu_00268940", __tf18cListFE3DOnInputOp);

INCLUDE_ASM("_Unknown/tu_00268940", onListNode__17cListFE3DFormatOpP9cListNode);

INCLUDE_ASM("_Unknown/tu_00268940", __tf17cListFE3DFormatOp);

INCLUDE_ASM("_Unknown/tu_00268940", onListNode__25cListFE3DUpdateActivityOpP9cListNode);

INCLUDE_ASM("_Unknown/tu_00268940", __tf25cListFE3DUpdateActivityOp);

INCLUDE_ASM("_Unknown/tu_00268940", func_002698E8);

INCLUDE_ASM("_Unknown/tu_00268940", __tf24cListFE3DResetActivityOp);

INCLUDE_ASM("_Unknown/tu_00268940", func_00269968);

INCLUDE_ASM("_Unknown/tu_00268940", __tf23cListFE3DSkipActivityOp);

INCLUDE_ASM("_Unknown/tu_00268940", func_002699E8);

INCLUDE_ASM("_Unknown/tu_00268940", __tf17cListFE3DOffsetOp);
