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
void* getOverlay(void* object, int index); // the overlay record of an icon
#endif

INCLUDE_ASM("_Unknown/tu_00268940", __11cFE3DDialogP10cFE3DStateP11cFE3DWidget);
#ifdef SKIP_ASM
cFE3DDialog::cFE3DDialog(cFE3DState* state, cFE3DWidget* parent) : cFE3DWGroup(state, parent)
{
    for (int i = 0; i < 5; i++) {
        EdgeRecords[i] = -1;
    }
    setSize(100.0f, 30.0f, 0.0f, 0.0f);
    Unknown0AC = tVec4F(0.88f, 0.1f, 0.1f, 0.1f);
    Unknown0BC = tVec4F(0.88f, 0.1f, 0.1f, 0.1f);
    Unknown0CC = tVec4F(0.88f, 0.1f, 0.1f, 0.1f);
    Unknown0DC = tVec4F(0.88f, 0.1f, 0.1f, 0.1f);
    EdgeRecords[4] = 0x11;
    EdgeRecords[3] = 0x12;
    EdgeHeight = static_cast<tOverlayRecord*>(getOverlay(this, 0x11))->ScaleY;
    EdgeColour = tVec4F(1.0f, 1.0f, 1.0f, 1.0f);
    Unknown60 = tVec4F(0.88f, 0.1f, 0.1f, 0.1f);
}
#endif

INCLUDE_ASM("_Unknown/tu_00268940", drawBox__11cFE3DDialog);
#ifdef SKIP_ASM
// Draws the box: its middle and the inner strips along the edges in the dialog's colour, then the edges over them.
void cFE3DDialog::drawBox()
{
    cPS2GraphicsMan* graphics = cAppMan::TheAppMan->Unknown724;
    int saved = graphics->GetDrawLayer();
    D_00337FE8.setColour(reinterpret_cast<const tARGB&>(Unknown60));
    float half = EdgeHeight * 0.5f;
    float overlap = EdgeHeight * 0.16667f;
    float inset = Unknown100.Vector.X * 0.5f * 0.35938f;
    float x = Unknown80.Vector.X;
    float y = Unknown80.Vector.Y;
    float width = Unknown100.Vector.X;
    float height = Unknown100.Vector.Y;
    if (func_00268DB0()) {
        y += EdgeHeight - overlap;
        height -= EdgeHeight - overlap;
    }
    if (func_00268D90()) {
        height -= EdgeHeight - overlap;
    }
    drawPictureSized(getOverlay(this, EdgeRecords[0]), x, y, width, height, 0);
    if (EdgeHeight != 0.0f) {
        x = Unknown80.Vector.X + inset;
        y = Unknown80.Vector.Y + EdgeHeight - half;
        width = Unknown100.Vector.X - (inset + inset);
        height = half - overlap;
        if (func_00268DB0()) {
            drawPictureSized(getOverlay(this, EdgeRecords[0]), x, y, width, height, 0);
        }
        if (func_00268D90()) {
            y = Unknown80.Vector.Y + Unknown100.Vector.Y - EdgeHeight + overlap;
            drawPictureSized(getOverlay(this, EdgeRecords[0]), x, y, width, height, 0);
        }
        graphics->SetDrawLayer(saved + 1);
        D_00337FE8.setColour(reinterpret_cast<const tARGB&>(EdgeColour));
        width = Unknown100.Vector.X * 0.5f;
        height = EdgeHeight;
        if (func_00268DB0()) {
            x = Unknown80.Vector.X;
            y = Unknown80.Vector.Y;
            drawPictureSized(getOverlay(this, EdgeRecords[1]), x, y, width, height, 0);
            x = Unknown80.Vector.X + Unknown100.Vector.X;
            y = Unknown80.Vector.Y;
            drawPictureSized(getOverlay(this, EdgeRecords[2]), x, y, width, height, 8);
        }
        if (func_00268D90()) {
            x = Unknown80.Vector.X + Unknown100.Vector.X;
            y = Unknown80.Vector.Y + Unknown100.Vector.Y;
            drawPictureSized(getOverlay(this, EdgeRecords[3]), x, y, width, height, 0xC);
            x = Unknown80.Vector.X;
            y = Unknown80.Vector.Y + Unknown100.Vector.Y;
            drawPictureSized(getOverlay(this, EdgeRecords[4]), x, y, width, height, 4);
        }
        graphics->SetDrawLayer(saved);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00268940", func_002686C0__11cFE3DDialogf);
#ifdef SKIP_ASM
// A box across the screen in the middle, y high, with edges above and below.
void cFE3DDialog::func_002686C0(float y)
{
    EdgeRecords[1] = 0x17;
    EdgeRecords[2] = 0x18;
    EdgeRecords[4] = 0x15;
    EdgeRecords[3] = 0x16;
    unknownSlot9(tVec4F(0.88f, 0.1f, 0.1f, 0.1f));
    EdgeColour = tVec4F(1.0f, 1.0f, 1.0f, 1.0f);
    unknownSlot38(t4Vector(640.0f, y, 0.0f, 0.0f));
    setPosition(t4Vector(0.0f, (480.0f - y) * 0.5f, 0.0f, 1.0f));
    EdgeHeight = static_cast<tOverlayRecord*>(getOverlay(this, EdgeRecords[4]))->ScaleY;
}
#endif

INCLUDE_ASM("_Unknown/tu_00268940", func_00268808__11cFE3DDialogf);
#ifdef SKIP_ASM
// A box across the screen from the top, y high, with an edge below only.
void cFE3DDialog::func_00268808(float y)
{
    EdgeRecords[1] = -1;
    EdgeRecords[2] = -1;
    EdgeRecords[4] = 0x11;
    EdgeRecords[3] = 0x12;
    EdgeHeight = static_cast<tOverlayRecord*>(getOverlay(this, 0x11))->ScaleY;
    unknownSlot9(tVec4F(0.88f, 0.1f, 0.1f, 0.1f));
    EdgeColour = tVec4F(1.0f, 1.0f, 1.0f, 1.0f);
    unknownSlot38(t4Vector(640.0f, y, 0.0f, 0.0f));
    setPosition(t4Vector(0.0f, 0.0f, 0.0f, 1.0f));
    EdgeHeight = static_cast<tOverlayRecord*>(getOverlay(this, 0x11))->ScaleY;
}
#endif

INCLUDE_ASM("_Unknown/tu_00268940", render__11cFE3DDialogi);
#ifdef SKIP_ASM
void cFE3DDialog::render(int value)
{
    if (Unknown14) {
        cPS2GraphicsMan* graphics = cAppMan::TheAppMan->Unknown724;
        int saved = graphics->GetDrawLayer();
        graphics->SetDrawLayer(saved + 1);
        cFE3DWGroup::render(value);
        graphics->SetDrawLayer(saved);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00268940", renderText__11cFE3DDialog);
#ifdef SKIP_ASM
void cFE3DDialog::renderText()
{
    if (Unknown14) {
        cPS2GraphicsMan* graphics = cAppMan::TheAppMan->Unknown724;
        int saved = graphics->GetDrawLayer();
        graphics->SetDrawLayer(saved + Unknown70);
        drawBox();
        graphics->SetDrawLayer(saved + 1);
        cFE3DWGroup::renderText();
        graphics->SetDrawLayer(saved);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00268940", update__11cFE3DDialog);
#ifdef SKIP_ASM
void cFE3DDialog::update()
{
    cListFE3DUpdateOp op;
    List.traverseFlat(&op);
    if (Unknown10) {
        updateActivity();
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

INCLUDE_ASM("_Unknown/tu_00268940", isDialog__11cFE3DDialog);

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

INCLUDE_ASM("_Unknown/tu_00268940", isGroup__11cFE3DWGroup);

INCLUDE_ASM("_Unknown/tu_00268940", updateActivity__11cFE3DWGroup);

INCLUDE_ASM("_Unknown/tu_00268940", resetActivity__11cFE3DWGroup);

INCLUDE_ASM("_Unknown/tu_00268940", skipActivity__11cFE3DWGroup);

INCLUDE_ASM("_Unknown/tu_00268940", onInput__11cFE3DWGroupPC14tFE3DUnknown74);

INCLUDE_ASM("_Unknown/tu_00268940", update__11cFE3DWGroup);

INCLUDE_ASM("_Unknown/tu_00268940", renderText__11cFE3DWGroup);

INCLUDE_ASM("_Unknown/tu_00268940", render__11cFE3DWGroupi);

INCLUDE_ASM("_Unknown/tu_00268940", format__11cFE3DWGroup);

INCLUDE_ASM("_Unknown/tu_00268940", destroyListNode__11cFE3DWGroup);

INCLUDE_ASM("_Unknown/tu_00268940", getExtent__11cFE3DWGroupP8t4VectorT1);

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
    int offset = (int)block - gBlockMan.Start;
    int inPool = 0;
    if (offset > 0) {
        inPool = offset < gBlockMan.Size;
    }
    if (inPool) {
        func_0023D420(&gBlockMan, block);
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

