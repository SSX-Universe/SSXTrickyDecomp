#include "common.h"
#ifdef SKIP_ASM
#include "gamedelete.h"
#include "ai/motionstates.h"
#include "bx/appman.h"
#include "fe/fe3dwgroup.h"
#include "fe/fe3dsound.h"
#include "_Unknown/tu_002B51D8.h"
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

INCLUDE_RODATA("_Unknown/tu_002B51D8", D_003B7F88);

INCLUDE_ASM("_Unknown/tu_002B51D8", unknownSlot44__10cFE3DWList);
#ifdef SKIP_ASM
// Makes the two arrow icons.
void cFE3DWList::unknownSlot44()
{
    ListKind = 2;
    FlipInput = 0;
    Spacing = 15.0f;
    cFE3DIcon* icon = new ("f3icon", 0) cFE3DIcon(State, this);
    icon->func_002ADF18();
    icon->DrawLayer = 1;
    PreviousArrow = icon;
    icon = new ("f3icon", 0) cFE3DIcon(State, this);
    icon->func_002ADF30();
    icon->DrawLayer = 1;
    NextArrow = icon;
    Alignment = 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_002B51D8", moveToSelection__10cFE3DWListP11cFE3DWidgetT1i);
#ifdef SKIP_ASM
// Descriptive name: whether Unknown150 is 1. In line: retail's code has the form of cFE3DMenu's method at 0x0026F790 (the
// same test of its own member at 0x150) where that one is in line in func_0026E150.
static inline bool isColumn(const cFE3DWList& list) { return list.Orientation == 1; }

// Moves the list to a new selection.
void cFE3DWList::moveToSelection(cFE3DWidget* previous, cFE3DWidget* current, int direction)
{
    switch (ListKind) {
    case 2: {
        t4Vector position = Position;
        t4Vector size;
        current->unknownSlot37(&size);
        if (Unknown170.Vector.X != 0) {
            if (Orientation == 0) {
                if (Alignment & 1) {
                    position.Vector.X += Unknown170.Vector.X - size.Vector.X;
                } else if (!(Alignment & 3)) {
                    position.Vector.X += (Unknown170.Vector.X - size.Vector.X) * 0.5f;
                }
            } else {
                position.Vector.X += (Unknown170.Vector.X - size.Vector.X) * 0.5f;
            }
        }
        if (Unknown170.Vector.Y != 0) {
            if (isColumn(*this)) {
                if ((Alignment >> 3) & 1) {
                    position.Vector.Y += Unknown170.Vector.Y - size.Vector.Y;
                } else if (!(Alignment & 0xC)) {
                    position.Vector.Y += (Unknown170.Vector.Y - size.Vector.Y) * 0.5f;
                }
            } else {
                position.Vector.Y += (Unknown170.Vector.Y - size.Vector.Y) * 0.5f;
            }
        }
        t4Vector offset = position - current->Position;
        offset.Vector.W = 1.0f;
        current->unknownSlot13(offset);
        break;
    }
    case 1:
        break;
    case 3: {
        t4Vector offset = getCursorOffset();
        Unknown194->unknownSlot13(offset);
        break;
    }
    case 4: {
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

INCLUDE_ASM("_Unknown/tu_002B51D8", getCursorOffset__10cFE3DWList);
#ifdef SKIP_ASM
// How far the widget at Unknown194 is from being centred on the selected entry.
t4Vector cFE3DWList::getCursorOffset()
{
    cFE3DWidget* widget = Selected;
    t4Vector size;
    t4Vector other;
    Unknown194->unknownSlot37(&size);
    widget->unknownSlot37(&other);
    size -= other;
    size *= 0.5f;
    t4Vector result = widget->Position - Unknown194->Position - size;
    return result;
}
#endif

INCLUDE_ASM("_Unknown/tu_002B51D8", update__10cFE3DWList);
#ifdef SKIP_ASM
void cFE3DWList::update()
{
    cFE3DMenu::update();
    if (Unknown194) {
        Unknown194->update();
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_002B51D8", render__10cFE3DWListi);
#ifdef SKIP_ASM
void cFE3DWList::render(int value)
{
    if (Visible) {
        return;
    }
    cGraphicsMan* graphics = cAppMan::TheAppMan->GraphicsMan;
    int saved = graphics->GetDrawLayer();
    graphics->SetDrawLayer(saved + DrawLayer);
    switch (ListKind) {
    case 1:
        break;
    case 2:
        if (Selected) {
            Selected->render(value);
        }
        if (Focused) {
            if (PreviousArrow) {
                PreviousArrow->render(value);
            }
            if (NextArrow) {
                NextArrow->render(value);
            }
        }
        break;
    case 4: {
        cListNode* node = FirstShown;
        for (int i = 0; i < NumShown; i++) {
            static_cast<cFE3DThing*>(node)->render(value);
            node = getNext(node);
        }
        if (Focused) {
            if (PreviousArrow) {
                PreviousArrow->render(value);
            }
            if (NextArrow) {
                NextArrow->render(value);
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
        if (Unknown194) {
            Unknown194->render(value);
        }
    }
    graphics->SetDrawLayer(saved);
}
#endif

INCLUDE_ASM("_Unknown/tu_002B51D8", renderText__10cFE3DWList);
#ifdef SKIP_ASM
void cFE3DWList::renderText()
{
    if (!Visible) {
        return;
    }
    cGraphicsMan* graphics = cAppMan::TheAppMan->GraphicsMan;
    int saved = graphics->GetDrawLayer();
    graphics->SetDrawLayer(saved + DrawLayer);
    if (ListKind == 2) {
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
    } else if (ListKind == 4) {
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
        if (Unknown194) {
            Unknown194->renderText();
        }
    }
    graphics->SetDrawLayer(saved);
}
#endif

INCLUDE_ASM("_Unknown/tu_002B51D8", selectNext__10cFE3DWList);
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

INCLUDE_ASM("_Unknown/tu_002B51D8", selectPrevious__10cFE3DWList);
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

INCLUDE_ASM("_Unknown/tu_002B51D8", format__10cFE3DWList);
#ifdef SKIP_ASM
// Lays the entries out; a type 4 list first turns so that its selection sits in the middle.
void cFE3DWList::format()
{
    switch (ListKind) {
    case 4: {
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
    case 2: {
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
    if (Unknown194 && Selected) {
        Unknown194->unknownSlot13(getCursorOffset());
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_002B51D8", getExtent__10cFE3DWListP8t4VectorT1);
#ifdef SKIP_ASM
void cFE3DWList::getExtent(t4Vector* min, t4Vector* max)
{
    cFE3DMenu::getExtent(min, max);
    if (Unknown194) {
        t4Vector otherMin;
        t4Vector otherMax;
        Unknown194->getExtent(&otherMin, &otherMax);
        min->Vector.X = otherMin.Vector.X < min->Vector.X ? otherMin.Vector.X : min->Vector.X;
        min->Vector.Y = otherMin.Vector.Y < min->Vector.Y ? otherMin.Vector.Y : min->Vector.Y;
        min->Vector.Z = otherMin.Vector.Z < min->Vector.Z ? otherMin.Vector.Z : min->Vector.Z;
        max->Vector.X = max->Vector.X < otherMax.Vector.X ? otherMax.Vector.X : max->Vector.X;
        max->Vector.Y = max->Vector.Y < otherMax.Vector.Y ? otherMax.Vector.Y : max->Vector.Y;
        max->Vector.Z = max->Vector.Z < otherMax.Vector.Z ? otherMax.Vector.Z : max->Vector.Z;
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_002B51D8", unknownSlot37__10cFE3DWListP8t4Vector);
#ifdef SKIP_ASM
void cFE3DWList::unknownSlot37(t4Vector* out)
{
    out->x() = 0;
    out->y() = 0;
    out->z() = 0;
    switch (ListKind) {
    case 2: {
        cFE3DWidget* widget = Selected;
        t4Vector size(0, 0, 0, 0);
        if (!widget) {
            widget = static_cast<cFE3DWidget*>(List.first());
        }
        if (!widget) {
            size = Unknown170;
        } else {
            widget->unknownSlot37(&size);
            const t4Vector& limit = Unknown170;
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
    case 1:
    case 3:
        cFE3DMenu::unknownSlot37(out);
        break;
    case 4: {
        if (Orientation == 0) {
            out->y() = Unknown170.Vector.Y;
        } else {
            out->x() = Unknown170.Vector.X;
        }
        cListNode* node = FirstShown;
        for (int i = 0; i < NumShown; i++) {
            cFE3DWidget* widget = static_cast<cFE3DWidget*>(node);
            if (widget->Visible) {
                t4Vector size;
                widget->unknownSlot37(&size);
                if (Orientation == 0) {
                    if (Unknown170.Vector.X != 0) {
                        out->x() += Unknown170.Vector.X + Spacing;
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
                    const t4Vector& limit = Unknown170;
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
        if (Orientation == 0) {
            out->x() -= Spacing;
        } else {
            out->y() -= Spacing;
        }
        break;
    }
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_002B51D8", _GLOBAL_$I$unknownSlot44__10cFE3DWList);

INCLUDE_ASM("_Unknown/tu_002B51D8", isList__10cFE3DWList);

INCLUDE_ASM("_Unknown/tu_002B51D8", setSelectedByIndex__10cFE3DWListi);

INCLUDE_ASM("_Unknown/tu_002B51D8", destroyListNode__10cFE3DWList);

INCLUDE_ASM("_Unknown/tu_002B51D8", setActiveDefaultStartData__10cFE3DWList);

INCLUDE_ASM("_Unknown/tu_002B51D8", unknownSlot13__10cFE3DWListRC8t4Vector);

INCLUDE_ASM("_Unknown/tu_002B51D8", getNumShown__10cFE3DWList);

INCLUDE_ASM("_Unknown/tu_002B51D8", setNumShown__10cFE3DWListi);

INCLUDE_ASM("_Unknown/tu_002B51D8", setCursor__10cFE3DWListP11cFE3DWidget);

INCLUDE_ASM("_Unknown/tu_002B51D8", getCursor__10cFE3DWList);

INCLUDE_ASM("_Unknown/tu_002B51D8", setStyle__10cFE3DWListi);

INCLUDE_ASM("_Unknown/tu_002B51D8", getStyle__10cFE3DWList);

INCLUDE_ASM("_Unknown/tu_002B51D8", _$_10cFE3DWList);

INCLUDE_ASM("_Unknown/tu_002B51D8", __10cFE3DWListP10cFE3DStateP11cFE3DWidgetiiii);

INCLUDE_ASM("_Unknown/tu_002B51D8", __10cFE3DWList);

INCLUDE_RODATA("_Unknown/tu_002B51D8", _vt$10cFE3DWList);

INCLUDE_ASM("_Unknown/tu_002B51D8", __tf10cFE3DWList);

INCLUDE_ASM("_Unknown/tu_002B51D8", func_002B6978);

INCLUDE_ASM("_Unknown/tu_002B51D8", func_002B69B0);

INCLUDE_ASM("_Unknown/tu_002B51D8", func_002B6A00);

INCLUDE_ASM("_Unknown/tu_002B51D8", func_002B6A08);

INCLUDE_ASM("_Unknown/tu_002B51D8", func_002B6A30);

INCLUDE_ASM("_Unknown/tu_002B51D8", func_002B6A70);

INCLUDE_ASM("_Unknown/tu_002B51D8", func_002B6AA0);
