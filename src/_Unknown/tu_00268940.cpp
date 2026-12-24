#include "common.h"
#ifdef SKIP_ASM
#include "gamedelete.h"
#include "ai/motionstates.h"
#include "bx/appman.h"
#include "fe/fe3dwgroup.h"
#include "fe/fe3dsound.h"
#include "fe/fe3dtextentry.h"
#include "_Unknown/tu_00268940.h"
#include "fe/fe3dstate.h"
#include "render/graphicsman.h"
#include "ui/overlayman_callees.h"
#include "render/bxps2tex.h"
#include "render/unknown337fe8.h"
#include "ui/overlayrecord.h"
#include "ui/overlaydefaults.h"
#include "ui/overlaycolours.h"
#include "realmem.h"
void* getOverlay(void* object, int index); // the overlay record of an icon
#endif

INCLUDE_RODATA("_Unknown/tu_00268940", D_003A9D00);

INCLUDE_ASM("_Unknown/tu_00268940", __11cFE3DDialogP10cFE3DStateP11cFE3DWidget);
#ifdef SKIP_ASM
cFE3DDialog::cFE3DDialog(cFE3DState* state, cFE3DWidget* parent) : cFE3DWGroup(state, parent)
{
    for (int i = 0; i < 5; i++) {
        EdgeRecords[i] = -1;
    }
    setSize(100.0f, 30.0f, 0.0f, 0.0f);
    FocusedColour = tVec4F(0.88f, 0.1f, 0.1f, 0.1f);
    UnfocusedColour = tVec4F(0.88f, 0.1f, 0.1f, 0.1f);
    DisabledColour = tVec4F(0.88f, 0.1f, 0.1f, 0.1f);
    DisabledFocusedColour = tVec4F(0.88f, 0.1f, 0.1f, 0.1f);
    EdgeRecords[4] = 0x11;
    EdgeRecords[3] = 0x12;
    EdgeHeight = static_cast<tOverlayRecord*>(getOverlay(this, 0x11))->ScaleY;
    EdgeColour = tVec4F(1.0f, 1.0f, 1.0f, 1.0f);
    Colour = tVec4F(0.88f, 0.1f, 0.1f, 0.1f);
}
#endif

INCLUDE_ASM("_Unknown/tu_00268940", drawBox__11cFE3DDialog);
#ifdef SKIP_ASM
// Draws the box: its middle and the inner strips along the edges in the dialog's colour, then the edges over them.
void cFE3DDialog::drawBox()
{
    cGraphicsMan* graphics = cAppMan::TheAppMan->GraphicsMan;
    int saved = graphics->GetDrawLayer();
    gShapeRenderer.setColour(reinterpret_cast<const tARGB&>(Colour));
    float half = EdgeHeight * 0.5f;
    float overlap = EdgeHeight * 0.16667f;
    float inset = Size.Vector.X * 0.5f * 0.35938f;
    float x = Position.Vector.X;
    float y = Position.Vector.Y;
    float width = Size.Vector.X;
    float height = Size.Vector.Y;
    if (func_00268DB0()) {
        y += EdgeHeight - overlap;
        height -= EdgeHeight - overlap;
    }
    if (func_00268D90()) {
        height -= EdgeHeight - overlap;
    }
    drawPictureSized(getOverlay(this, EdgeRecords[0]), x, y, width, height, 0);
    if (EdgeHeight != 0.0f) {
        x = Position.Vector.X + inset;
        y = Position.Vector.Y + EdgeHeight - half;
        width = Size.Vector.X - (inset + inset);
        height = half - overlap;
        if (func_00268DB0()) {
            drawPictureSized(getOverlay(this, EdgeRecords[0]), x, y, width, height, 0);
        }
        if (func_00268D90()) {
            y = Position.Vector.Y + Size.Vector.Y - EdgeHeight + overlap;
            drawPictureSized(getOverlay(this, EdgeRecords[0]), x, y, width, height, 0);
        }
        graphics->SetDrawLayer(saved + 1);
        gShapeRenderer.setColour(reinterpret_cast<const tARGB&>(EdgeColour));
        width = Size.Vector.X * 0.5f;
        height = EdgeHeight;
        if (func_00268DB0()) {
            x = Position.Vector.X;
            y = Position.Vector.Y;
            drawPictureSized(getOverlay(this, EdgeRecords[1]), x, y, width, height, 0);
            x = Position.Vector.X + Size.Vector.X;
            y = Position.Vector.Y;
            drawPictureSized(getOverlay(this, EdgeRecords[2]), x, y, width, height, 8);
        }
        if (func_00268D90()) {
            x = Position.Vector.X + Size.Vector.X;
            y = Position.Vector.Y + Size.Vector.Y;
            drawPictureSized(getOverlay(this, EdgeRecords[3]), x, y, width, height, 0xC);
            x = Position.Vector.X;
            y = Position.Vector.Y + Size.Vector.Y;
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
    setPosition(0.0f, (480.0f - y) * 0.5f, 0.0f, 1.0f);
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
    setPosition(0.0f, 0.0f, 0.0f, 1.0f);
    EdgeHeight = static_cast<tOverlayRecord*>(getOverlay(this, 0x11))->ScaleY;
}
#endif

INCLUDE_ASM("_Unknown/tu_00268940", render__11cFE3DDialogi);
#ifdef SKIP_ASM
void cFE3DDialog::render(int value)
{
    if (Visible) {
        cGraphicsMan* graphics = cAppMan::TheAppMan->GraphicsMan;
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
    if (Visible) {
        cGraphicsMan* graphics = cAppMan::TheAppMan->GraphicsMan;
        int saved = graphics->GetDrawLayer();
        graphics->SetDrawLayer(saved + DrawLayer);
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
    if (Active) {
        updateActivity();
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00268940", _GLOBAL_$I$__11cFE3DDialogP10cFE3DStateP11cFE3DWidget);

INCLUDE_ASM("_Unknown/tu_00268940", func_00268CE0__14cUnknown337FE8RC5tARGB);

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

INCLUDE_ASM("_Unknown/tu_00268940", onListNode__17cListFE3DUpdateOpP9cListNode);

INCLUDE_RODATA("_Unknown/tu_00268940", D_003AA490);

INCLUDE_RODATA("_Unknown/tu_00268940", D_003AA4A8);

INCLUDE_RODATA("_Unknown/tu_00268940", D_003AA4C0);

INCLUDE_RODATA("_Unknown/tu_00268940", D_003AA500);

INCLUDE_RODATA("_Unknown/tu_00268940", D_003AA520);

INCLUDE_RODATA("_Unknown/tu_00268940", D_003AA540);

INCLUDE_RODATA("_Unknown/tu_00268940", D_003AA560);

INCLUDE_ASM("_Unknown/tu_00268940", __tf17cListFE3DUpdateOp);

INCLUDE_ASM("_Unknown/tu_00268940", _$_17cListFE3DUpdateOp);

INCLUDE_ASM("_Unknown/tu_00268940", onListNode__21cListFE3DRenderTextOpP9cListNode);

INCLUDE_ASM("_Unknown/tu_00268940", __tf21cListFE3DRenderTextOp);

INCLUDE_ASM("_Unknown/tu_00268940", _$_21cListFE3DRenderTextOp);

INCLUDE_ASM("_Unknown/tu_00268940", onListNode__17cListFE3DRenderOpP9cListNode);

INCLUDE_ASM("_Unknown/tu_00268940", __tf17cListFE3DRenderOp);

INCLUDE_ASM("_Unknown/tu_00268940", _$_17cListFE3DRenderOp);

INCLUDE_ASM("_Unknown/tu_00268940", _$_13cListOperator);

INCLUDE_ASM("_Unknown/tu_00268940", __tf13cListOperator);

INCLUDE_ASM("_Unknown/tu_00268940", func_002695C8__FPv);

INCLUDE_ASM("_Unknown/tu_00268940", func_00269608__FP8t4Vectorffff);

INCLUDE_ASM("_Unknown/tu_00268940", onListNode__20cListFE3DGetExtentOpP9cListNode);

INCLUDE_ASM("_Unknown/tu_00268940", __tf20cListFE3DGetExtentOp);

INCLUDE_ASM("_Unknown/tu_00268940", onListNode__18cListFE3DOnInputOpP9cListNode);

INCLUDE_ASM("_Unknown/tu_00268940", __tf18cListFE3DOnInputOp);

INCLUDE_ASM("_Unknown/tu_00268940", onListNode__17cListFE3DFormatOpP9cListNode);

INCLUDE_ASM("_Unknown/tu_00268940", __tf17cListFE3DFormatOp);

INCLUDE_ASM("_Unknown/tu_00268940", onListNode__25cListFE3DUpdateActivityOpP9cListNode);

INCLUDE_ASM("_Unknown/tu_00268940", __tf25cListFE3DUpdateActivityOp);

INCLUDE_ASM("_Unknown/tu_00268940", onListNode__24cListFE3DResetActivityOpP9cListNode);

INCLUDE_ASM("_Unknown/tu_00268940", __tf24cListFE3DResetActivityOp);

INCLUDE_ASM("_Unknown/tu_00268940", onListNode__23cListFE3DSkipActivityOpP9cListNode);

INCLUDE_ASM("_Unknown/tu_00268940", __tf23cListFE3DSkipActivityOp);

INCLUDE_ASM("_Unknown/tu_00268940", onListNode__17cListFE3DOffsetOpP9cListNode);

INCLUDE_ASM("_Unknown/tu_00268940", __tf17cListFE3DOffsetOp);

INCLUDE_RODATA("_Unknown/tu_00268940", D_003AA660);

INCLUDE_RODATA("_Unknown/tu_00268940", D_003AA678);

INCLUDE_RODATA("_Unknown/tu_00268940", D_003AA690);

INCLUDE_RODATA("_Unknown/tu_00268940", D_003AA6A8);

INCLUDE_RODATA("_Unknown/tu_00268940", D_003AA6C0);

INCLUDE_RODATA("_Unknown/tu_00268940", _vt$23cListFE3DSkipActivityOp);

INCLUDE_RODATA("_Unknown/tu_00268940", _vt$17cListFE3DOffsetOp);

INCLUDE_RODATA("_Unknown/tu_00268940", _vt$13cListOperator);

