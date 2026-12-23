#include "common.h"
#ifdef SKIP_ASM
#pragma implementation "tu_00268940.h"
#include "_Unknown/tu_00268940.h"
#include "fe/fe3dstate.h"
#include "bx/appman.h"
#include "render/ps2graphicsman.h"
#include "ui/overlayman_callees.h"
#include "render/bxps2tex.h"
#include "render/unknown337fe8.h"
#include "ui/overlayrecord.h"
#include "ui/overlaydefaults.h"
#include "ui/overlaycolours.h"
#include "realmem.h"
void* func_002AC4B0(void* object, int index); // the overlay record of an icon
#endif

INCLUDE_ASM("_Unknown/tu_00268940", __11cFE3DDialogP10cFE3DStateP11cFE3DWidget);
#ifdef SKIP_ASM
cFE3DDialog::cFE3DDialog(cFE3DState* state, cFE3DWidget* parent) : cFE3DWGroup(state, parent)
{
    for (int i = 0; i < 5; i++) {
        Unknown140[i] = -1;
    }
    func_002AD7E8(100.0f, 30.0f, 0.0f, 0.0f);
    Unknown0AC = tVec4F(0.88f, 0.1f, 0.1f, 0.1f);
    Unknown0BC = tVec4F(0.88f, 0.1f, 0.1f, 0.1f);
    Unknown0CC = tVec4F(0.88f, 0.1f, 0.1f, 0.1f);
    Unknown0DC = tVec4F(0.88f, 0.1f, 0.1f, 0.1f);
    Unknown140[4] = 0x11;
    Unknown140[3] = 0x12;
    Unknown154 = static_cast<tOverlayRecord*>(func_002AC4B0(this, 0x11))->ScaleY;
    Unknown158 = tVec4F(1.0f, 1.0f, 1.0f, 1.0f);
    Unknown60 = tVec4F(0.88f, 0.1f, 0.1f, 0.1f);
}
#endif

INCLUDE_ASM("_Unknown/tu_00268940", func_00268308__11cFE3DDialog);
#ifdef SKIP_ASM
// Draws the box: its middle and the inner strips along the edges in the dialog's colour, then the edges over them.
void cFE3DDialog::func_00268308()
{
    cPS2GraphicsMan* graphics = D_00337C58->Unknown724;
    int saved = graphics->func_001E9448();
    D_00337FE8.func_0014EEE8(reinterpret_cast<const tARGB&>(Unknown60));
    float half = Unknown154 * 0.5f;
    float overlap = Unknown154 * 0.16667f;
    float inset = Unknown100.Vector.X * 0.5f * 0.35938f;
    float x = Unknown80.Vector.X;
    float y = Unknown80.Vector.Y;
    float width = Unknown100.Vector.X;
    float height = Unknown100.Vector.Y;
    if (func_00268DB0()) {
        y += Unknown154 - overlap;
        height -= Unknown154 - overlap;
    }
    if (func_00268D90()) {
        height -= Unknown154 - overlap;
    }
    func_001FC178(func_002AC4B0(this, Unknown140[0]), x, y, width, height, 0);
    if (Unknown154 != 0.0f) {
        x = Unknown80.Vector.X + inset;
        y = Unknown80.Vector.Y + Unknown154 - half;
        width = Unknown100.Vector.X - (inset + inset);
        height = half - overlap;
        if (func_00268DB0()) {
            func_001FC178(func_002AC4B0(this, Unknown140[0]), x, y, width, height, 0);
        }
        if (func_00268D90()) {
            y = Unknown80.Vector.Y + Unknown100.Vector.Y - Unknown154 + overlap;
            func_001FC178(func_002AC4B0(this, Unknown140[0]), x, y, width, height, 0);
        }
        graphics->func_001E9458(saved + 1);
        D_00337FE8.func_0014EEE8(reinterpret_cast<const tARGB&>(Unknown158));
        width = Unknown100.Vector.X * 0.5f;
        height = Unknown154;
        if (func_00268DB0()) {
            x = Unknown80.Vector.X;
            y = Unknown80.Vector.Y;
            func_001FC178(func_002AC4B0(this, Unknown140[1]), x, y, width, height, 0);
            x = Unknown80.Vector.X + Unknown100.Vector.X;
            y = Unknown80.Vector.Y;
            func_001FC178(func_002AC4B0(this, Unknown140[2]), x, y, width, height, 8);
        }
        if (func_00268D90()) {
            x = Unknown80.Vector.X + Unknown100.Vector.X;
            y = Unknown80.Vector.Y + Unknown100.Vector.Y;
            func_001FC178(func_002AC4B0(this, Unknown140[3]), x, y, width, height, 0xC);
            x = Unknown80.Vector.X;
            y = Unknown80.Vector.Y + Unknown100.Vector.Y;
            func_001FC178(func_002AC4B0(this, Unknown140[4]), x, y, width, height, 4);
        }
        graphics->func_001E9458(saved);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00268940", func_002686C0__11cFE3DDialogf);
#ifdef SKIP_ASM
// A box across the screen in the middle, y high, with edges above and below.
void cFE3DDialog::func_002686C0(float y)
{
    Unknown140[1] = 0x17;
    Unknown140[2] = 0x18;
    Unknown140[4] = 0x15;
    Unknown140[3] = 0x16;
    unknownSlot9(tVec4F(0.88f, 0.1f, 0.1f, 0.1f));
    Unknown158 = tVec4F(1.0f, 1.0f, 1.0f, 1.0f);
    unknownSlot38(t4Vector(640.0f, y, 0.0f, 0.0f));
    func_002ACB20(t4Vector(0.0f, (480.0f - y) * 0.5f, 0.0f, 1.0f));
    Unknown154 = static_cast<tOverlayRecord*>(func_002AC4B0(this, Unknown140[4]))->ScaleY;
}
#endif

INCLUDE_ASM("_Unknown/tu_00268940", func_00268808__11cFE3DDialogf);
#ifdef SKIP_ASM
// A box across the screen from the top, y high, with an edge below only.
void cFE3DDialog::func_00268808(float y)
{
    Unknown140[1] = -1;
    Unknown140[2] = -1;
    Unknown140[4] = 0x11;
    Unknown140[3] = 0x12;
    Unknown154 = static_cast<tOverlayRecord*>(func_002AC4B0(this, 0x11))->ScaleY;
    unknownSlot9(tVec4F(0.88f, 0.1f, 0.1f, 0.1f));
    Unknown158 = tVec4F(1.0f, 1.0f, 1.0f, 1.0f);
    unknownSlot38(t4Vector(640.0f, y, 0.0f, 0.0f));
    func_002ACB20(t4Vector(0.0f, 0.0f, 0.0f, 1.0f));
    Unknown154 = static_cast<tOverlayRecord*>(func_002AC4B0(this, 0x11))->ScaleY;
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
        cFE3DWGroup::unknownSlot10(value);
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
        cFE3DWGroup::unknownSlot11();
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

INCLUDE_ASM("_Unknown/tu_00268940", _GLOBAL_$I$_$_11cFE3DDialog);

INCLUDE_ASM("_Unknown/tu_00268940", func_00268CE0__14cUnknown337FE8RC5tARGB);
#ifdef SKIP_ASM
void cUnknown337FE8::func_00268CE0(const tARGB& colour)
{
    func_0014F5F0(colour.A, colour.R, colour.G, colour.B);
}
#endif

INCLUDE_ASM("_Unknown/tu_00268940", unknownSlot16__11cFE3DDialog);

INCLUDE_ASM("_Unknown/tu_00268940", func_00268D00__11cFE3DDialogf);

INCLUDE_ASM("_Unknown/tu_00268940", func_00268D08__11cFE3DDialog);

INCLUDE_ASM("_Unknown/tu_00268940", func_00268D10__11cFE3DDialogRC6tVec4F);

INCLUDE_ASM("_Unknown/tu_00268940", func_00268D38__11cFE3DDialog);

INCLUDE_ASM("_Unknown/tu_00268940", func_00268D60__11cFE3DDialogii);

INCLUDE_ASM("_Unknown/tu_00268940", func_00268D70__11cFE3DDialogi);

INCLUDE_ASM("_Unknown/tu_00268940", func_00268D80__11cFE3DDialogi);

INCLUDE_ASM("_Unknown/tu_00268940", func_00268D88__11cFE3DDialog);

INCLUDE_ASM("_Unknown/tu_00268940", func_00268D90__11cFE3DDialog);

INCLUDE_ASM("_Unknown/tu_00268940", func_00268DB0__11cFE3DDialog);

INCLUDE_ASM("_Unknown/tu_00268940", _$_11cFE3DDialog);

INCLUDE_RODATA("_Unknown/tu_00268940", _vt$11cFE3DDialog);

INCLUDE_RODATA("_Unknown/tu_00268940", _vt$11cFE3DWGroup);

INCLUDE_RODATA("_Unknown/tu_00268940", _vt$17cListFE3DUpdateOp);

INCLUDE_RODATA("_Unknown/tu_00268940", _vt$21cListFE3DRenderTextOp);

INCLUDE_RODATA("_Unknown/tu_00268940", _vt$17cListFE3DRenderOp);

INCLUDE_ASM("_Unknown/tu_00268940", __tf11cFE3DDialog);

INCLUDE_ASM("_Unknown/tu_00268940", unknownSlot21__11cFE3DWGroup);

INCLUDE_ASM("_Unknown/tu_00268940", unknownSlot8__11cFE3DWGroup);

INCLUDE_ASM("_Unknown/tu_00268940", unknownSlot7__11cFE3DWGroup);

INCLUDE_ASM("_Unknown/tu_00268940", unknownSlot6__11cFE3DWGroup);

INCLUDE_ASM("_Unknown/tu_00268940", unknownSlot28__11cFE3DWGroupPC14tFE3DUnknown74);

INCLUDE_ASM("_Unknown/tu_00268940", unknownSlot12__11cFE3DWGroup);

INCLUDE_ASM("_Unknown/tu_00268940", unknownSlot11__11cFE3DWGroup);

INCLUDE_ASM("_Unknown/tu_00268940", unknownSlot10__11cFE3DWGroupi);

INCLUDE_ASM("_Unknown/tu_00268940", unknownSlot39__11cFE3DWGroup);

INCLUDE_ASM("_Unknown/tu_00268940", destroyListNode__11cFE3DWGroup);

INCLUDE_ASM("_Unknown/tu_00268940", unknownSlot36__11cFE3DWGroupP8t4VectorT1);

INCLUDE_ASM("_Unknown/tu_00268940", unknownSlot13__11cFE3DWGroupRC8t4Vector);

INCLUDE_ASM("_Unknown/tu_00268940", _$_11cFE3DWGroup);

INCLUDE_ASM("_Unknown/tu_00268940", __tf11cFE3DWGroup);

INCLUDE_ASM("_Unknown/tu_00268940", _$_20cListFE3DGetExtentOp);

INCLUDE_ASM("_Unknown/tu_00268940", _$_18cListFE3DOnInputOp);

INCLUDE_ASM("_Unknown/tu_00268940", _$_17cListFE3DFormatOp);

INCLUDE_ASM("_Unknown/tu_00268940", _$_25cListFE3DUpdateActivityOp);

INCLUDE_ASM("_Unknown/tu_00268940", _$_24cListFE3DResetActivityOp);

INCLUDE_ASM("_Unknown/tu_00268940", _$_23cListFE3DSkipActivityOp);

INCLUDE_ASM("_Unknown/tu_00268940", _$_17cListFE3DOffsetOp);

INCLUDE_ASM("_Unknown/tu_00268940", func_002693C0);

INCLUDE_RODATA("_Unknown/tu_00268940", D_003AA490);

INCLUDE_RODATA("_Unknown/tu_00268940", D_003AA4A8);

INCLUDE_RODATA("_Unknown/tu_00268940", D_003AA4C0);

INCLUDE_RODATA("_Unknown/tu_00268940", D_003AA500);

INCLUDE_RODATA("_Unknown/tu_00268940", D_003AA520);

INCLUDE_RODATA("_Unknown/tu_00268940", D_003AA540);

INCLUDE_RODATA("_Unknown/tu_00268940", D_003AA560);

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

INCLUDE_RODATA("_Unknown/tu_00268940", D_003AA660);

INCLUDE_RODATA("_Unknown/tu_00268940", D_003AA678);

INCLUDE_RODATA("_Unknown/tu_00268940", D_003AA690);

INCLUDE_RODATA("_Unknown/tu_00268940", D_003AA6A8);

INCLUDE_RODATA("_Unknown/tu_00268940", D_003AA6C0);

INCLUDE_RODATA("_Unknown/tu_00268940", _vt$23cListFE3DSkipActivityOp);

INCLUDE_RODATA("_Unknown/tu_00268940", _vt$17cListFE3DOffsetOp);

INCLUDE_RODATA("_Unknown/tu_00268940", _vt$13cListOperator);

