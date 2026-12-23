#include "common.h"
#ifdef SKIP_ASM
#include "fe/fe3dstate.h"
#include "bx/appman.h"
#include "render/ps2graphicsman.h"
#include "ui/overlayman_callees.h"
#include "ui/overlaydefaults.h"
#include "ui/overlaycolours.h"

// descriptive name
struct tDialogData {
    /* 0x00 */ char Unknown00[16];
};

// The type information at 0x268DE8 identifies the widget group base.
class cFE3DDialog : public cFE3DWGroup {
public:
    virtual ~cFE3DDialog();
    virtual void unknownSlot10(int value);
    virtual void unknownSlot11();
    virtual void unknownSlot12();
    void func_00268308();
    virtual int unknownSlot16();
    void func_00268D00(float value);
    float func_00268D08();
    void func_00268D10(const tDialogData& value);
    tDialogData func_00268D38();
    void func_00268D60(int index, int value);
    int func_00268D70(int index);
    void func_00268D80(int value);
    int func_00268D88();
    bool func_00268D90();
    bool func_00268DB0();

    /* 0x140 */ int Unknown140[5];
    /* 0x154 */ float Unknown154;
    /* 0x158 */ tDialogData Unknown158;
};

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

INCLUDE_ASM("_Unknown/tu_00268940", unknownSlot36__11cFE3DWGroupP8t3VectorT1);
#ifdef SKIP_ASM
void cFE3DWGroup::unknownSlot36(t3Vector* min, t3Vector* max)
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
