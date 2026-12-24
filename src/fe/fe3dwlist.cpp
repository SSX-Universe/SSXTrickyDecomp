#include "common.h"
#ifdef SKIP_ASM
#include "gamedelete.h"
#include "ai/motionstates.h"
#include "bx/appman.h"
#include "fe/fe3dwgroup.h"
#include "fe/fe3dsound.h"
#include "fe/fe3dwlist.h"
#include "fe/fe3dtextentry.h"
#include "fe/fe3dscene.h"
#include "fe/fe3dwidgets.h"
#include "realmem.h"
#include "render/graphicsman.h"
// These two add the static initialiser retail has.
#include "ui/overlaydefaults.h"
#include "ui/overlaycolours.h"
#include "ui/uilistops.h"
#endif

INCLUDE_RODATA("fe/fe3dwlist", D_003B7F88);

INCLUDE_ASM("fe/fe3dwlist", showSingleEntry__10cFE3DWList);
#ifdef SKIP_ASM
void cFE3DWList::showSingleEntry()
{
    Style = kListStyle_Single;
    FlipInput = 0;
    Spacing = 15.0f;
    cFE3DIcon* icon = new ("f3icon", 0) cFE3DIcon(State, this);
    icon->showPreviousArrow();
    icon->DrawLayer = 1;
    PreviousArrow = icon;
    icon = new ("f3icon", 0) cFE3DIcon(State, this);
    icon->showNextArrow();
    icon->DrawLayer = 1;
    NextArrow = icon;
    Alignment = kAlignCentre;
}
#endif

INCLUDE_ASM("fe/fe3dwlist", moveToSelection__10cFE3DWListP11cFE3DWidgetT1i);
#ifdef SKIP_ASM
// Descriptive name: whether the list runs down. Only an inline matches where the list tests this.
static inline bool isColumn(const cFE3DWList& list) { return list.Orientation == kMenu_Vertical; }

// Brings the new entry into view: a single one to its place in the cell, the cursor to the entry, or a scrolling list on by
// one line.
void cFE3DWList::moveToSelection(cFE3DWidget* previous, cFE3DWidget* current, int direction)
{
    switch (Style) {
    case kListStyle_Single: {
        t4Vector position = Position;
        t4Vector size;
        current->getSize(&size);
        if (CellSize.Vector.X != 0) {
            if (Orientation == kMenu_Horizontal) {
                if (Alignment & kAlignRight) {
                    position.Vector.X += CellSize.Vector.X - size.Vector.X;
                } else if (!(Alignment & (kAlignLeft | kAlignRight))) {
                    position.Vector.X += (CellSize.Vector.X - size.Vector.X) * 0.5f;
                }
            } else {
                position.Vector.X += (CellSize.Vector.X - size.Vector.X) * 0.5f;
            }
        }
        if (CellSize.Vector.Y != 0) {
            if (isColumn(*this)) {
                if ((Alignment >> 3) & 1) {
                    position.Vector.Y += CellSize.Vector.Y - size.Vector.Y;
                } else if (!(Alignment & (kAlignTop | kAlignBottom))) {
                    position.Vector.Y += (CellSize.Vector.Y - size.Vector.Y) * 0.5f;
                }
            } else {
                position.Vector.Y += (CellSize.Vector.Y - size.Vector.Y) * 0.5f;
            }
        }
        t4Vector offset = position - current->Position;
        offset.Vector.W = 1.0f;
        current->moveBy(offset);
        break;
    }
    case kListStyle_Plain:
        break;
    case kListStyle_Cursor: {
        t4Vector offset = getCursorOffset();
        Cursor->moveBy(offset);
        break;
    }
    case kListStyle_Scroll: {
        cListNode* first;
        cListNode* last;
        if ((direction == 1 && !FlipInput) || (direction == -1 && FlipInput)) {
            first = getNext(FirstShown);
            last = getNext(LastShown);
            if (last != LastShown) {
                placeAfter(static_cast<cFE3DWidget*>(LastShown), static_cast<cFE3DWidget*>(last));
            }
        } else {
            first = getPrev(FirstShown);
            last = getPrev(LastShown);
            if (first != FirstShown) {
                placeBefore(static_cast<cFE3DWidget*>(FirstShown), static_cast<cFE3DWidget*>(first));
            }
        }
        FirstShown = first;
        LastShown = last;
        t4Vector offset = -1.0f * getCursorOffset();
        cListFE3DOffsetOp op;
        op.Offset = offset;
        List.traverseFlat(&op);
        break;
    }
    default:
        return;
    }
    placeArrows();
}
#endif

INCLUDE_ASM("fe/fe3dwlist", getCursorOffset__10cFE3DWList);
#ifdef SKIP_ASM
t4Vector cFE3DWList::getCursorOffset()
{
    cFE3DWidget* widget = Selected;
    t4Vector size;
    t4Vector widgetSize;
    Cursor->getSize(&size);
    widget->getSize(&widgetSize);
    size -= widgetSize;
    size *= 0.5f;
    t4Vector offset = widget->Position - Cursor->Position - size;
    return offset;
}
#endif

INCLUDE_ASM("fe/fe3dwlist", update__10cFE3DWList);
#ifdef SKIP_ASM
void cFE3DWList::update()
{
    cFE3DMenu::update();
    if (Cursor) {
        Cursor->update();
    }
}
#endif

INCLUDE_ASM("fe/fe3dwlist", render__10cFE3DWListi);
#ifdef SKIP_ASM
void cFE3DWList::render(int matrix)
{
    if (Visible) { // as in retail: a visible list draws only in renderText
        return;
    }
    cGraphicsMan* graphics = cAppMan::TheAppMan->GraphicsMan;
    int saved = graphics->GetDrawLayer();
    graphics->SetDrawLayer(saved + DrawLayer);
    switch (Style) {
    case kListStyle_Plain:
        break;
    case kListStyle_Single:
        if (Selected) {
            Selected->render(matrix);
        }
        if (Focused) {
            if (PreviousArrow) {
                PreviousArrow->render(matrix);
            }
            if (NextArrow) {
                NextArrow->render(matrix);
            }
        }
        break;
    case kListStyle_Scroll: {
        cListNode* node = FirstShown;
        for (int i = 0; i < NumShown; i++) {
            static_cast<cFE3DThing*>(node)->render(matrix);
            node = getNext(node);
        }
        if (Focused) {
            if (PreviousArrow) {
                PreviousArrow->render(matrix);
            }
            if (NextArrow) {
                NextArrow->render(matrix);
            }
        }
        break;
    }
    default:
        graphics->SetDrawLayer(saved);
        graphics->SetDrawLayer(saved + DrawLayer);
        break;
    }
    if (Focused) {
        if (Cursor) {
            Cursor->render(matrix);
        }
    }
    graphics->SetDrawLayer(saved);
}
#endif

INCLUDE_ASM("fe/fe3dwlist", renderText__10cFE3DWList);
#ifdef SKIP_ASM
// Draws the selected entry, or the part of a scrolling list that is shown, then the arrows and the cursor.
void cFE3DWList::renderText()
{
    if (!Visible) {
        return;
    }
    cGraphicsMan* graphics = cAppMan::TheAppMan->GraphicsMan;
    int saved = graphics->GetDrawLayer();
    graphics->SetDrawLayer(saved + DrawLayer);
    if (Style == kListStyle_Single) {
        if (Selected) {
            Selected->renderText();
        }
        if (Focused) {
            if (PreviousArrow) {
                PreviousArrow->renderText();
            }
            if (NextArrow) {
                NextArrow->renderText();
            }
        }
    } else if (Style == kListStyle_Scroll) {
        cListNode* node = FirstShown;
        for (int i = 0; i < NumShown; i++) {
            static_cast<cFE3DThing*>(node)->renderText();
            node = getNext(node);
        }
        if (Focused) {
            if (PreviousArrow) {
                PreviousArrow->renderText();
            }
            if (NextArrow) {
                NextArrow->renderText();
            }
        }
    } else {
        graphics->SetDrawLayer(saved);
        cFE3DMenu::renderText();
    }
    if (Focused) {
        if (Cursor) {
            Cursor->renderText();
        }
    }
    graphics->SetDrawLayer(saved);
}
#endif

INCLUDE_ASM("fe/fe3dwlist", selectNext__10cFE3DWList);
#ifdef SKIP_ASM
void cFE3DWList::selectNext()
{
    cFE3DWidget* previous = Selected;
    cFE3DMenu::selectNext();
    if (previous != Selected) {
        moveToSelection(previous, Selected, 1);
    }
}
#endif

INCLUDE_ASM("fe/fe3dwlist", selectPrevious__10cFE3DWList);
#ifdef SKIP_ASM
void cFE3DWList::selectPrevious()
{
    cFE3DWidget* previous = Selected;
    cFE3DMenu::selectPrevious();
    if (previous != Selected) {
        moveToSelection(previous, Selected, -1);
    }
}
#endif

INCLUDE_ASM("fe/fe3dwlist", format__10cFE3DWList);
#ifdef SKIP_ASM
// Lays the entries out. A scrolling list is turned for this, so that the selected entry gets to the middle.
void cFE3DWList::format()
{
    switch (Style) {
    case kListStyle_Scroll: {
        if (NumShown <= 0) {
            NumShown = List.size();
        }
        if (NumShown > List.size()) {
            NumShown = List.size();
        }
        int half = NumShown / 2;
        int last = half - 1;
        Selected = static_cast<cFE3DWidget*>(List.first());
        for (int i = 0; i <= last; i++) {
            cListNode* node = List.last();
            node->removeFromList();
            List.addToFront(node);
        }
        FirstShown = List.first();
        LastShown = List.getByIndex(NumShown - 1);
        cFE3DMenu::format();
        for (int i = 0; i <= last; i++) {
            cListNode* node = List.first();
            node->removeFromList();
            List.addToEnd(node);
        }
        placeArrows();
        break;
    }
    case kListStyle_Single: {
        cFE3DWidget* widget = Selected;
        cFE3DMenu::format();
        if (widget) {
            setSelectedByIndex(widget->getIndex());
        }
        break;
    }
    default:
        cFE3DMenu::format();
        break;
    }
    if (Cursor && Selected) {
        Cursor->moveBy(getCursorOffset());
    }
}
#endif

INCLUDE_ASM("fe/fe3dwlist", getExtent__10cFE3DWListP8t4VectorT1);
#ifdef SKIP_ASM
void cFE3DWList::getExtent(t4Vector* min, t4Vector* max)
{
    cFE3DMenu::getExtent(min, max);
    if (Cursor) {
        t4Vector cursorMin;
        t4Vector cursorMax;
        Cursor->getExtent(&cursorMin, &cursorMax);
        min->Vector.X = cursorMin.Vector.X < min->Vector.X ? cursorMin.Vector.X : min->Vector.X;
        min->Vector.Y = cursorMin.Vector.Y < min->Vector.Y ? cursorMin.Vector.Y : min->Vector.Y;
        min->Vector.Z = cursorMin.Vector.Z < min->Vector.Z ? cursorMin.Vector.Z : min->Vector.Z;
        max->Vector.X = max->Vector.X < cursorMax.Vector.X ? cursorMax.Vector.X : max->Vector.X;
        max->Vector.Y = max->Vector.Y < cursorMax.Vector.Y ? cursorMax.Vector.Y : max->Vector.Y;
        max->Vector.Z = max->Vector.Z < cursorMax.Vector.Z ? cursorMax.Vector.Z : max->Vector.Z;
    }
}
#endif

INCLUDE_ASM("fe/fe3dwlist", getSize__10cFE3DWListP8t4Vector);
#ifdef SKIP_ASM
// The selected entry (no larger than the cell), all of them, or the shown part of a scrolling list.
void cFE3DWList::getSize(t4Vector* out)
{
    out->x() = 0;
    out->y() = 0;
    out->z() = 0;
    switch (Style) {
    case kListStyle_Single: {
        cFE3DWidget* widget = Selected;
        t4Vector size(0, 0, 0, 0);
        if (!widget) {
            widget = static_cast<cFE3DWidget*>(List.first());
        }
        if (!widget) {
            size = CellSize;
        } else {
            widget->getSize(&size);
            const t4Vector& limit = CellSize;
            if (limit.Vector.X < size.Vector.X) {
                size.Vector.X = limit.Vector.X;
            }
            if (limit.Vector.Y < size.Vector.Y) {
                size.Vector.Y = limit.Vector.Y;
            }
        }
        *out = size;
        break;
    }
    case kListStyle_Plain:
    case kListStyle_Cursor:
        cFE3DMenu::getSize(out);
        break;
    case kListStyle_Scroll: {
        if (Orientation == kMenu_Horizontal) {
            out->y() = CellSize.Vector.Y;
        } else {
            out->x() = CellSize.Vector.X;
        }
        cListNode* node = FirstShown;
        for (int i = 0; i < NumShown; i++) {
            cFE3DWidget* widget = static_cast<cFE3DWidget*>(node);
            if (widget->Visible) {
                t4Vector size;
                widget->getSize(&size);
                if (Orientation == kMenu_Horizontal) {
                    if (CellSize.Vector.X != 0) {
                        out->x() += CellSize.Vector.X + Spacing;
                    } else {
                        out->x() += size.Vector.X + Spacing;
                    }
                    if (size.Vector.Y > out->y()) {
                        out->y() = size.Vector.Y;
                    }
                } else {
                    if (size.Vector.X > out->x()) {
                        out->x() = size.Vector.X;
                    }
                    const t4Vector& limit = CellSize;
                    if (limit.Vector.Y != 0) {
                        out->y() += limit.Vector.Y + Spacing;
                    } else {
                        out->y() += size.Vector.Y + Spacing;
                    }
                }
            } else {
                i--;
            }
            node = getNext(node);
            if (node == FirstShown) {
                break;
            }
        }
        if (Orientation == kMenu_Horizontal) {
            out->x() -= Spacing;
        } else {
            out->y() -= Spacing;
        }
        break;
    }
    }
}
#endif

INCLUDE_ASM("fe/fe3dwlist", _GLOBAL_$I$showSingleEntry__10cFE3DWList);

INCLUDE_ASM("fe/fe3dwlist", isList__10cFE3DWList);

INCLUDE_ASM("fe/fe3dwlist", setSelectedByIndex__10cFE3DWListi);

INCLUDE_ASM("fe/fe3dwlist", destroyListNode__10cFE3DWList);

INCLUDE_ASM("fe/fe3dwlist", setActiveDefaultStartData__10cFE3DWList);

INCLUDE_ASM("fe/fe3dwlist", moveBy__10cFE3DWListRC8t4Vector);

INCLUDE_ASM("fe/fe3dwlist", getNumShown__10cFE3DWList);

INCLUDE_ASM("fe/fe3dwlist", setNumShown__10cFE3DWListi);

INCLUDE_ASM("fe/fe3dwlist", setCursor__10cFE3DWListP11cFE3DWidget);

INCLUDE_ASM("fe/fe3dwlist", getCursor__10cFE3DWList);

INCLUDE_ASM("fe/fe3dwlist", setStyle__10cFE3DWListi);

INCLUDE_ASM("fe/fe3dwlist", getStyle__10cFE3DWList);

INCLUDE_ASM("fe/fe3dwlist", _$_10cFE3DWList);

INCLUDE_ASM("fe/fe3dwlist", __10cFE3DWListP10cFE3DStateP11cFE3DWidgetiiii);

INCLUDE_ASM("fe/fe3dwlist", __10cFE3DWList);

INCLUDE_RODATA("fe/fe3dwlist", _vt$10cFE3DWList);

INCLUDE_ASM("fe/fe3dwlist", __tf10cFE3DWList);

INCLUDE_ASM("fe/fe3dwlist", func_002B6978);

INCLUDE_ASM("fe/fe3dwlist", func_002B69B0);

INCLUDE_ASM("fe/fe3dwlist", func_002B6A00);

INCLUDE_ASM("fe/fe3dwlist", func_002B6A08);

INCLUDE_ASM("fe/fe3dwlist", func_002B6A30);

INCLUDE_ASM("fe/fe3dwlist", func_002B6A70);

INCLUDE_ASM("fe/fe3dwlist", func_002B6AA0);
