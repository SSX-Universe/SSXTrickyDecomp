#include "common.h"
#ifdef SKIP_ASM
#include "gamedelete.h"
#include "ai/motionstates.h"
#include "bx/appman.h"
#include "fe/fe3dwgroup.h"
#include "fe/fe3dsound.h"
#include "fe/fe3dtextentry.h"
#include "fe/fe3ddialog.h"
#include "fe/fe3dstate.h"
#include "render/graphicsman.h"
#include "ui/overlayman_callees.h"
#include "render/bxps2tex.h"
#include "render/2drender.h"
#include "ui/overlayrecord.h"
#include "ui/overlaydefaults.h"
#include "ui/overlaycolours.h"
#include "realmem.h"
#endif

INCLUDE_RODATA("fe/fe3ddialog", D_003A9D00);

INCLUDE_ASM("fe/fe3ddialog", __11cFE3DDialogP10cFE3DStateP11cFE3DWidget);
#ifdef SKIP_ASM
cFE3DDialog::cFE3DDialog(cFE3DState* state, cFE3DWidget* parent) : cFE3DWGroup(state, parent)
{
    for (int i = 0; i < kDialogPicture_Count; i++) {
        Pictures[i] = -1;
    }
    setSize(100.0f, 30.0f, 0.0f, 0.0f);
    FocusedColour = tARGB(0.88f, 0.1f, 0.1f, 0.1f);
    UnfocusedColour = tARGB(0.88f, 0.1f, 0.1f, 0.1f);
    DisabledColour = tARGB(0.88f, 0.1f, 0.1f, 0.1f);
    DisabledFocusedColour = tARGB(0.88f, 0.1f, 0.1f, 0.1f);
    Pictures[kDialogPicture_BottomLeft] = kFEPicture_TopDialogBottomLeft;
    Pictures[kDialogPicture_BottomRight] = kFEPicture_TopDialogBottomRight;
    EdgeHeight = static_cast<tOverlayPicture*>(getOverlayPicture(this, kFEPicture_TopDialogBottomLeft))->Height;
    EdgeColour = tARGB(1.0f, 1.0f, 1.0f, 1.0f);
    Colour = tARGB(0.88f, 0.1f, 0.1f, 0.1f);
}
#endif

INCLUDE_ASM("fe/fe3ddialog", drawBox__11cFE3DDialog);
#ifdef SKIP_ASM
// Draws the box: its middle and the inner strips along the edges in the dialog's colour, then the edges over them.
void cFE3DDialog::drawBox()
{
    cGraphicsMan* graphics = cAppMan::TheAppMan->GraphicsMan;
    int saved = graphics->GetDrawLayer();
    gShapeRenderer.setColour(Colour);
    float half = EdgeHeight * 0.5f;
    float overlap = EdgeHeight * 0.16667f;
    float inset = Size.Vector.X * 0.5f * 0.35938f;
    float x = Position.Vector.X;
    float y = Position.Vector.Y;
    float width = Size.Vector.X;
    float height = Size.Vector.Y;
    if (hasTopEdge()) {
        y += EdgeHeight - overlap;
        height -= EdgeHeight - overlap;
    }
    if (hasBottomEdge()) {
        height -= EdgeHeight - overlap;
    }
    drawPictureSized(getOverlayPicture(this, Pictures[kDialogPicture_Middle]), x, y, width, height, 0);
    if (EdgeHeight != 0.0f) {
        x = Position.Vector.X + inset;
        y = Position.Vector.Y + EdgeHeight - half;
        width = Size.Vector.X - (inset + inset);
        height = half - overlap;
        if (hasTopEdge()) {
            drawPictureSized(getOverlayPicture(this, Pictures[kDialogPicture_Middle]), x, y, width, height, 0);
        }
        if (hasBottomEdge()) {
            y = Position.Vector.Y + Size.Vector.Y - EdgeHeight + overlap;
            drawPictureSized(getOverlayPicture(this, Pictures[kDialogPicture_Middle]), x, y, width, height, 0);
        }
        graphics->SetDrawLayer(saved + 1);
        gShapeRenderer.setColour(EdgeColour);
        width = Size.Vector.X * 0.5f;
        height = EdgeHeight;
        if (hasTopEdge()) {
            x = Position.Vector.X;
            y = Position.Vector.Y;
            drawPictureSized(getOverlayPicture(this, Pictures[kDialogPicture_TopLeft]), x, y, width, height, 0);
            x = Position.Vector.X + Size.Vector.X;
            y = Position.Vector.Y;
            drawPictureSized(getOverlayPicture(this, Pictures[kDialogPicture_TopRight]), x, y, width, height,
                PICTURE_FROM_RIGHT);
        }
        if (hasBottomEdge()) {
            x = Position.Vector.X + Size.Vector.X;
            y = Position.Vector.Y + Size.Vector.Y;
            drawPictureSized(getOverlayPicture(this, Pictures[kDialogPicture_BottomRight]), x, y, width, height,
                PICTURE_FROM_BOTTOM | PICTURE_FROM_RIGHT);
            x = Position.Vector.X;
            y = Position.Vector.Y + Size.Vector.Y;
            drawPictureSized(getOverlayPicture(this, Pictures[kDialogPicture_BottomLeft]), x, y, width, height,
                PICTURE_FROM_BOTTOM);
        }
        graphics->SetDrawLayer(saved);
    }
}
#endif

INCLUDE_ASM("fe/fe3ddialog", placeInMiddle__11cFE3DDialogf);
#ifdef SKIP_ASM
void cFE3DDialog::placeInMiddle(float height)
{
    Pictures[kDialogPicture_TopLeft] = kFEPicture_DialogTopLeft;
    Pictures[kDialogPicture_TopRight] = kFEPicture_DialogTopRight;
    Pictures[kDialogPicture_BottomLeft] = kFEPicture_DialogBottomLeft;
    Pictures[kDialogPicture_BottomRight] = kFEPicture_DialogBottomRight;
    setColour(tARGB(0.88f, 0.1f, 0.1f, 0.1f));
    EdgeColour = tARGB(1.0f, 1.0f, 1.0f, 1.0f);
    setSize(t4Vector(640.0f, height, 0.0f, 0.0f));
    setPosition(0.0f, (480.0f - height) * 0.5f, 0.0f, 1.0f);
    EdgeHeight = static_cast<tOverlayPicture*>(getOverlayPicture(this, Pictures[kDialogPicture_BottomLeft]))->Height;
}
#endif

INCLUDE_ASM("fe/fe3ddialog", placeAtTop__11cFE3DDialogf);
#ifdef SKIP_ASM
void cFE3DDialog::placeAtTop(float height)
{
    Pictures[kDialogPicture_TopLeft] = -1;
    Pictures[kDialogPicture_TopRight] = -1;
    Pictures[kDialogPicture_BottomLeft] = kFEPicture_TopDialogBottomLeft;
    Pictures[kDialogPicture_BottomRight] = kFEPicture_TopDialogBottomRight;
    EdgeHeight = static_cast<tOverlayPicture*>(getOverlayPicture(this, kFEPicture_TopDialogBottomLeft))->Height;
    setColour(tARGB(0.88f, 0.1f, 0.1f, 0.1f));
    EdgeColour = tARGB(1.0f, 1.0f, 1.0f, 1.0f);
    setSize(t4Vector(640.0f, height, 0.0f, 0.0f));
    setPosition(0.0f, 0.0f, 0.0f, 1.0f);
    EdgeHeight = static_cast<tOverlayPicture*>(getOverlayPicture(this, kFEPicture_TopDialogBottomLeft))->Height;
}
#endif

INCLUDE_ASM("fe/fe3ddialog", render__11cFE3DDialogi);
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

INCLUDE_ASM("fe/fe3ddialog", renderText__11cFE3DDialog);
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

INCLUDE_ASM("fe/fe3ddialog", update__11cFE3DDialog);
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

INCLUDE_ASM("fe/fe3ddialog", _GLOBAL_$I$__11cFE3DDialogP10cFE3DStateP11cFE3DWidget);

INCLUDE_ASM("fe/fe3ddialog", func_00268CE0__9c2DRenderRC5tARGB);

INCLUDE_ASM("fe/fe3ddialog", isDialog__11cFE3DDialog);

INCLUDE_ASM("fe/fe3ddialog", setEdgeHeight__11cFE3DDialogf);

INCLUDE_ASM("fe/fe3ddialog", getEdgeHeight__11cFE3DDialog);

INCLUDE_ASM("fe/fe3ddialog", setEdgeColour__11cFE3DDialogRC5tARGB);

INCLUDE_ASM("fe/fe3ddialog", getEdgeColour__11cFE3DDialog);

INCLUDE_ASM("fe/fe3ddialog", setPicture__11cFE3DDialogii);

INCLUDE_ASM("fe/fe3ddialog", getPicture__11cFE3DDialogi);

INCLUDE_ASM("fe/fe3ddialog", setMiddlePicture__11cFE3DDialogi);

INCLUDE_ASM("fe/fe3ddialog", getMiddlePicture__11cFE3DDialog);

INCLUDE_ASM("fe/fe3ddialog", hasBottomEdge__11cFE3DDialog);

INCLUDE_ASM("fe/fe3ddialog", hasTopEdge__11cFE3DDialog);

INCLUDE_ASM("fe/fe3ddialog", _$_11cFE3DDialog);

INCLUDE_RODATA("fe/fe3ddialog", _vt$11cFE3DDialog);

INCLUDE_RODATA("fe/fe3ddialog", _vt$11cFE3DWGroup);

INCLUDE_RODATA("fe/fe3ddialog", _vt$17cListFE3DUpdateOp);

INCLUDE_RODATA("fe/fe3ddialog", _vt$21cListFE3DRenderTextOp);

INCLUDE_RODATA("fe/fe3ddialog", _vt$17cListFE3DRenderOp);

INCLUDE_ASM("fe/fe3ddialog", __tf11cFE3DDialog);

INCLUDE_ASM("fe/fe3ddialog", isGroup__11cFE3DWGroup);

INCLUDE_ASM("fe/fe3ddialog", updateActivity__11cFE3DWGroup);

INCLUDE_ASM("fe/fe3ddialog", resetActivity__11cFE3DWGroup);

INCLUDE_ASM("fe/fe3ddialog", skipActivity__11cFE3DWGroup);

INCLUDE_ASM("fe/fe3ddialog", onInput__11cFE3DWGroupPC10cFE3DInput);

INCLUDE_ASM("fe/fe3ddialog", update__11cFE3DWGroup);

INCLUDE_ASM("fe/fe3ddialog", renderText__11cFE3DWGroup);

INCLUDE_ASM("fe/fe3ddialog", render__11cFE3DWGroupi);

INCLUDE_ASM("fe/fe3ddialog", format__11cFE3DWGroup);

INCLUDE_ASM("fe/fe3ddialog", destroyListNode__11cFE3DWGroup);

INCLUDE_ASM("fe/fe3ddialog", getExtent__11cFE3DWGroupP8t4VectorT1);

INCLUDE_ASM("fe/fe3ddialog", moveBy__11cFE3DWGroupRC8t4Vector);

INCLUDE_ASM("fe/fe3ddialog", _$_11cFE3DWGroup);

INCLUDE_ASM("fe/fe3ddialog", __tf11cFE3DWGroup);

INCLUDE_ASM("fe/fe3ddialog", _$_20cListFE3DGetExtentOp);

INCLUDE_ASM("fe/fe3ddialog", _$_18cListFE3DOnInputOp);

INCLUDE_ASM("fe/fe3ddialog", _$_17cListFE3DFormatOp);

INCLUDE_ASM("fe/fe3ddialog", _$_25cListFE3DUpdateActivityOp);

INCLUDE_ASM("fe/fe3ddialog", _$_24cListFE3DResetActivityOp);

INCLUDE_ASM("fe/fe3ddialog", _$_23cListFE3DSkipActivityOp);

INCLUDE_ASM("fe/fe3ddialog", _$_17cListFE3DOffsetOp);

INCLUDE_ASM("fe/fe3ddialog", onListNode__17cListFE3DUpdateOpP9cListNode);

INCLUDE_RODATA("fe/fe3ddialog", D_003AA490);

INCLUDE_RODATA("fe/fe3ddialog", D_003AA4A8);

INCLUDE_RODATA("fe/fe3ddialog", D_003AA4C0);

INCLUDE_RODATA("fe/fe3ddialog", D_003AA500);

INCLUDE_RODATA("fe/fe3ddialog", D_003AA520);

INCLUDE_RODATA("fe/fe3ddialog", D_003AA540);

INCLUDE_RODATA("fe/fe3ddialog", D_003AA560);

INCLUDE_ASM("fe/fe3ddialog", __tf17cListFE3DUpdateOp);

INCLUDE_ASM("fe/fe3ddialog", _$_17cListFE3DUpdateOp);

INCLUDE_ASM("fe/fe3ddialog", onListNode__21cListFE3DRenderTextOpP9cListNode);

INCLUDE_ASM("fe/fe3ddialog", __tf21cListFE3DRenderTextOp);

INCLUDE_ASM("fe/fe3ddialog", _$_21cListFE3DRenderTextOp);

INCLUDE_ASM("fe/fe3ddialog", onListNode__17cListFE3DRenderOpP9cListNode);

INCLUDE_ASM("fe/fe3ddialog", __tf17cListFE3DRenderOp);

INCLUDE_ASM("fe/fe3ddialog", _$_17cListFE3DRenderOp);

INCLUDE_ASM("fe/fe3ddialog", _$_13cListOperator);

INCLUDE_ASM("fe/fe3ddialog", __tf13cListOperator);

INCLUDE_ASM("fe/fe3ddialog", func_002695C8__FPv);

INCLUDE_ASM("fe/fe3ddialog", func_00269608__FP8t4Vectorffff);

INCLUDE_ASM("fe/fe3ddialog", onListNode__20cListFE3DGetExtentOpP9cListNode);

INCLUDE_ASM("fe/fe3ddialog", __tf20cListFE3DGetExtentOp);

INCLUDE_ASM("fe/fe3ddialog", onListNode__18cListFE3DOnInputOpP9cListNode);

INCLUDE_ASM("fe/fe3ddialog", __tf18cListFE3DOnInputOp);

INCLUDE_ASM("fe/fe3ddialog", onListNode__17cListFE3DFormatOpP9cListNode);

INCLUDE_ASM("fe/fe3ddialog", __tf17cListFE3DFormatOp);

INCLUDE_ASM("fe/fe3ddialog", onListNode__25cListFE3DUpdateActivityOpP9cListNode);

INCLUDE_ASM("fe/fe3ddialog", __tf25cListFE3DUpdateActivityOp);

INCLUDE_ASM("fe/fe3ddialog", onListNode__24cListFE3DResetActivityOpP9cListNode);

INCLUDE_ASM("fe/fe3ddialog", __tf24cListFE3DResetActivityOp);

INCLUDE_ASM("fe/fe3ddialog", onListNode__23cListFE3DSkipActivityOpP9cListNode);

INCLUDE_ASM("fe/fe3ddialog", __tf23cListFE3DSkipActivityOp);

INCLUDE_ASM("fe/fe3ddialog", onListNode__17cListFE3DOffsetOpP9cListNode);

INCLUDE_ASM("fe/fe3ddialog", __tf17cListFE3DOffsetOp);

INCLUDE_RODATA("fe/fe3ddialog", D_003AA660);

INCLUDE_RODATA("fe/fe3ddialog", D_003AA678);

INCLUDE_RODATA("fe/fe3ddialog", D_003AA690);

INCLUDE_RODATA("fe/fe3ddialog", D_003AA6A8);

INCLUDE_RODATA("fe/fe3ddialog", D_003AA6C0);

INCLUDE_RODATA("fe/fe3ddialog", _vt$23cListFE3DSkipActivityOp);

INCLUDE_RODATA("fe/fe3ddialog", _vt$17cListFE3DOffsetOp);

INCLUDE_RODATA("fe/fe3ddialog", _vt$13cListOperator);

