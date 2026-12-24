// Descriptive file name (the real one isn't known).
#ifdef SKIP_ASM
#include "gamedelete.h"
#include "ai/motionstates.h"
#include "bx/appman.h"
#include "fe/fe3dscene.h"
#include "fe/fe3dwgroup.h"
#include "fe/fe3dsound.h"
#include "fe/fe3dmenu.h"
#endif
#include "fe/fe3dstates_character.h"
#ifdef SKIP_ASM
// This order: the file's static initialiser builds the record first.
#include "ui/overlaydefaults.h"
#include "ui/overlaycolours.h"
#include "ui/uilistops.h"
#include "realmem.h"

// Lays out the entries of a menu, one after the other. The member names are descriptive. Size 0x40.
class cListFE3DWMenuFormatOp : public cListOperator {
public:
    cListFE3DWMenuFormatOp(const t4Vector& position, int orientation, int alignment, float spacing, const t4Vector& cellSize)
        : Position(position),
          Orientation(orientation),
          Alignment(alignment),
          Spacing(spacing),
          CellSize(cellSize)
    {
    }
    virtual void* onListNode(cListNode* pNode)
    {
        cFE3DWidget* widget = static_cast<cFE3DWidget*>(pNode);
        if (widget->Visible) {
            t4Vector position = Position;
            t4Vector size;
            widget->getSize(&size);
            if (Orientation == kMenu_Horizontal) {
                if (CellSize.Vector.X == 0.0f) {
                    Position.Vector.X += size.Vector.X + Spacing;
                } else {
                    Position.Vector.X += CellSize.Vector.X + Spacing;
                }
            } else {
                if (CellSize.Vector.Y == 0.0f) {
                    Position.Vector.Y += size.Vector.Y + Spacing;
                } else {
                    Position.Vector.Y += CellSize.Vector.Y + Spacing;
                }
            }
            if (Alignment & kAlignRight) {
                position.Vector.X += CellSize.Vector.X - size.Vector.X;
            } else if (!(Alignment & kAlignLeft)) {
                position.Vector.X += (CellSize.Vector.X - size.Vector.X) * 0.5f;
            }
            if (Alignment & kAlignBottom) {
                position.Vector.Y += CellSize.Vector.Y - size.Vector.Y;
            } else if (!(Alignment & kAlignTop)) {
                position.Vector.Y += (CellSize.Vector.Y - size.Vector.Y) * 0.5f;
            }
            widget->setPosition(position);
        }
        return 0;
    }

    /* 0x10 */ t4Vector Position;
    /* 0x20 */ int Orientation;
    /* 0x24 */ int Alignment;
    /* 0x28 */ float Spacing;
    /* 0x30 */ t4Vector CellSize;
};
#endif

INCLUDE_RODATA("fe/fe3dmenu", D_003ACD08);

INCLUDE_ASM("fe/fe3dmenu", __9cFE3DMenuP10cFE3DStateP11cFE3DWidgetiii);
#ifdef SKIP_ASM
cFE3DMenu::cFE3DMenu(cFE3DState* state, cFE3DWidget* parent, int orientation, int alignment, int wrap)
    : cFE3DWidget(state, parent),
      FlipInput(0),
      Selected(0),
      ArrowsFixed(0),
      PreviousArrow(0),
      NextArrow(0),
      Orientation(orientation),
      Alignment(alignment),
      Wrap(wrap),
      Spacing(0.0f),
      CellSizeMeasured(1),
      CellSize(0.0f, 0.0f, 0.0f, 1.0f),
      ManualLayout(0)
{
    for (int i = 0; i < 7; i++) {
        Sounds[i] = kFESound_None;
    }
    Sounds[kMenuSound_Refused] = kFESound_Refused;
    Sounds[kMenuSound_Move] = kFESound_Move;
    Sounds[kMenuSound_Select] = kFESound_Select;
    Sounds[kMenuSound_Back] = kFESound_Back;
    Sounds[kMenuSound_Circle] = kFESound_Select;
    Sounds[kMenuSound_Square] = kFESound_Select;
    Sounds[kMenuSound_CircleRefused] = kFESound_Refused;
}
#endif

INCLUDE_ASM("fe/fe3dmenu", addEntry__9cFE3DMenuP9cListNode);
#ifdef SKIP_ASM
void cFE3DMenu::addEntry(cListNode* pNode)
{
    List.addToEnd(pNode);
}
#endif

INCLUDE_ASM("fe/fe3dmenu", format__9cFE3DMenu);
#ifdef SKIP_ASM
void cFE3DMenu::format()
{
    // The selection has to be on an entry that can be chosen.
    if (!Selected || Selected->Static || !Selected->Visible) {
        cFE3DWidget* first = static_cast<cFE3DWidget*>(List.first());
        if (first->Static || !first->Visible) {
            first = static_cast<cFE3DWidget*>(getNext(first));
        }
        Selected = first;
    }
    if (Focused) {
        Selected->setFocus(1);
    }
    if (ManualLayout) {
        cListFE3DFormatOp op;
        List.traverseFlat(&op);
        placeArrows();
        return;
    }
    // Cells as large as the largest entry.
    if (CellSizeMeasured) {
        cListNode* node = List.first();
        CellSize = t4Vector(0.0f, 0.0f, 0.0f, 1.0f);
        while (node && !node->isSentinel()) {
            cFE3DWidget* widget = static_cast<cFE3DWidget*>(node);
            widget->format();
            t4Vector size;
            widget->getSize(&size);
            CellSize.Vector.X = CellSize.Vector.X < size.Vector.X ? size.Vector.X : CellSize.Vector.X;
            CellSize.Vector.Y = CellSize.Vector.Y < size.Vector.Y ? size.Vector.Y : CellSize.Vector.Y;
            CellSize.Vector.Z = CellSize.Vector.Z < size.Vector.Z ? size.Vector.Z : CellSize.Vector.Z;
            node = node->Next;
        }
    } else {
        cListFE3DFormatOp op;
        List.traverseFlat(&op);
    }
    cListFE3DWMenuFormatOp op(Position, Orientation, Alignment, Spacing, CellSize);
    List.traverseFlat(&op);
    placeArrows();
}
#endif

INCLUDE_ASM("fe/fe3dmenu", placeArrows__9cFE3DMenu);
#ifdef SKIP_ASM
// Puts the arrows beside the selected entry: one at each side of a row, both on the left of a column. An arrow is hidden at
// the end of the list, unless the list goes round.
void cFE3DMenu::placeArrows()
{
    if (!PreviousArrow && !NextArrow) {
        return;
    }
    t4Vector min;
    t4Vector max;
    Selected->getExtent(&min, &max);
    float middle = (min.Vector.Y + max.Vector.Y) * 0.5f;
    float left = min.Vector.X;
    if (Orientation == kMenu_Horizontal) {
        if (PreviousArrow) {
            if (!Wrap && getSelected() == getPrev(getSelected())) {
                PreviousArrow->setVisible(0);
            } else {
                PreviousArrow->setVisible(1);
                if (ArrowsFixed == 0) {
                    t4Vector size;
                    static_cast<cFE3DWidget*>(PreviousArrow)->getSize(&size);
                    t4Vector position = Position;
                    position.Vector.X = min.Vector.X - size.Vector.X - 5.0f;
                    position.Vector.Y = middle - size.Vector.Y * 0.5f;
                    PreviousArrow->setPosition(position);
                }
            }
        }
        if (NextArrow) {
            if (!Wrap && getSelected() == getNext(getSelected())) {
                NextArrow->setVisible(0);
            } else {
                NextArrow->setVisible(1);
                if (ArrowsFixed == 0) {
                    t4Vector size;
                    static_cast<cFE3DWidget*>(NextArrow)->getSize(&size);
                    t4Vector position = Position;
                    position.Vector.X = max.Vector.X + 5.0f;
                    position.Vector.Y = middle - size.Vector.Y * 0.5f;
                    NextArrow->setPosition(position);
                }
            }
        }
    } else {
        float x = left;
        if (PreviousArrow) {
            if (!Wrap && getSelected() == getPrev(getSelected())) {
                PreviousArrow->setVisible(0);
            } else {
                PreviousArrow->setVisible(1);
                t4Vector size;
                static_cast<cFE3DWidget*>(PreviousArrow)->getSize(&size);
                x = left - size.Vector.X;
                t4Vector position = Position;
                position.Vector.X = x - 5.0f;
                position.Vector.Y = middle - size.Vector.Y * 0.5f;
                PreviousArrow->setPosition(position);
            }
        }
        if (NextArrow) {
            if (!Wrap && getSelected() == getNext(getSelected())) {
                NextArrow->setVisible(0);
            } else {
                NextArrow->setVisible(1);
                t4Vector size;
                static_cast<cFE3DWidget*>(NextArrow)->getSize(&size);
                x -= size.Vector.X;
                t4Vector position = Position;
                position.Vector.X = x - 5.0f;
                position.Vector.Y = middle - size.Vector.Y * 0.5f;
                NextArrow->setPosition(position);
            }
        }
    }
}
#endif

INCLUDE_ASM("fe/fe3dmenu", placeBefore__9cFE3DMenuP11cFE3DWidgetT1);
#ifdef SKIP_ASM
void cFE3DMenu::placeBefore(cFE3DWidget* entry, cFE3DWidget* other)
{
    t4Vector position = entry->Position;
    t4Vector otherSize;
    other->getSize(&otherSize);
    t4Vector size;
    entry->getSize(&size);
    if (Orientation == kMenu_Horizontal) {
        if (CellSize.Vector.X != 0.0f) {
            position.Vector.X -= CellSize.Vector.X + (otherSize.Vector.X - size.Vector.X) * 0.5f + Spacing;
        } else {
            position.Vector.X -= size.Vector.X + Spacing;
        }
        if (CellSize.Vector.Y != 0.0f) {
            position.Vector.Y += (size.Vector.Y - otherSize.Vector.Y) * 0.5f;
        }
    } else {
        if (CellSize.Vector.X != 0.0f) {
            position.Vector.X += (size.Vector.X - otherSize.Vector.X) * 0.5f;
        }
        if (CellSize.Vector.Y != 0.0f) {
            position.Vector.Y -= CellSize.Vector.Y + (otherSize.Vector.Y - size.Vector.Y) * 0.5f + Spacing;
        } else {
            position.Vector.Y -= size.Vector.Y + Spacing;
        }
    }
    other->setPosition(position);
}
#endif

INCLUDE_ASM("fe/fe3dmenu", placeAfter__9cFE3DMenuP11cFE3DWidgetT1);
#ifdef SKIP_ASM
void cFE3DMenu::placeAfter(cFE3DWidget* entry, cFE3DWidget* other)
{
    t4Vector position = entry->Position;
    t4Vector otherSize;
    other->getSize(&otherSize);
    t4Vector size;
    entry->getSize(&size);
    if (Orientation == kMenu_Horizontal) {
        if (CellSize.Vector.X != 0.0f) {
            position.Vector.X += CellSize.Vector.X + (size.Vector.X - otherSize.Vector.X) * 0.5f + Spacing;
        } else {
            position.Vector.X += size.Vector.X + Spacing;
        }
        if (CellSize.Vector.Y != 0.0f) {
            position.Vector.Y += (size.Vector.Y - otherSize.Vector.Y) * 0.5f;
        }
    } else {
        if (CellSize.Vector.X != 0.0f) {
            position.Vector.X += (size.Vector.X - otherSize.Vector.X) * 0.5f;
        }
        if (CellSize.Vector.Y != 0.0f) {
            position.Vector.Y += CellSize.Vector.Y + (size.Vector.Y - otherSize.Vector.Y) * 0.5f + Spacing;
        } else {
            position.Vector.Y += size.Vector.Y + Spacing;
        }
    }
    other->setPosition(position);
}
#endif

INCLUDE_ASM("fe/fe3dmenu", onInput__9cFE3DMenuPC10cFE3DInput);
#ifdef SKIP_ASM
// Descriptive name: plays one of the menu's sounds, or the other when the entry can't be used.
#define PLAY_ENTRY_SOUND(scene, entry, sound, refusedSound) \
    if (entry->Enabled && !entry->Static) {                 \
        scene->Sound->playSound(Sounds[sound]);             \
    } else {                                                \
        scene->Sound->playSound(Sounds[refusedSound]);      \
    }

// Gives the key to the selected entry first. What the entry leaves moves the selection or goes to the screen.
int cFE3DMenu::onInput(const cFE3DInput* message)
{
    if (!message->Key) {
        return 0;
    }
    if (Active && State) {
        State->skipTransition();
        if (!State->isOpen()) {
            return 0;
        }
    }
    if (Static) {
        return 0;
    }
    if (Selected->Enabled && !Selected->Static && Selected->onInput(message)) {
        return 1;
    }
    if ((isLeftKey(&message->Key) && isHorizontal()) || (isUpKey(&message->Key) && isVertical())) {
        selectPrevious();
        return 1;
    }
    if ((isRightKey(&message->Key) && isHorizontal()) || (isDownKey(&message->Key) && isVertical())) {
        selectNext();
        return 1;
    }
    if (isSelectKey(message)) {
        cFE3D* scene = cAppMan::TheAppMan->FE3D;
        if (scene) {
            PLAY_ENTRY_SOUND(scene, Selected, kMenuSound_Select, kMenuSound_Refused);
        }
        if (State && Selected->Enabled && !Selected->Static) {
            State->onSelect(Selected);
        }
        return 1;
    }
    if (isBackKey(message)) {
        cFE3D* scene = cAppMan::TheAppMan->FE3D;
        if (scene) {
            if (!State) {
                return 1;
            }
            if (State->BackAllowed) {
                scene->Sound->playSound(Sounds[kMenuSound_Back]);
            }
        }
        if (State) {
            State->onBack(Selected);
        }
        return 1;
    }
    if (isCircleKey(&message->Key)) {
        cFE3D* scene = cAppMan::TheAppMan->FE3D;
        if (scene) {
            PLAY_ENTRY_SOUND(scene, Selected, kMenuSound_Circle, kMenuSound_CircleRefused);
        }
        if (State && !Selected->Static) {
            State->onCircle(Selected);
        }
    } else if (isSquareKey(message)) {
        cFE3D* scene = cAppMan::TheAppMan->FE3D;
        if (scene) {
            PLAY_ENTRY_SOUND(scene, Selected, kMenuSound_Square, kMenuSound_Refused);
        }
        if (State && !Selected->Static) {
            State->onSquare(Selected);
        }
    }
    return 0;
}
#undef PLAY_ENTRY_SOUND
#endif

INCLUDE_ASM("fe/fe3dmenu", getNext__9cFE3DMenuP9cListNode);
#ifdef SKIP_ASM
cListNode* cFE3DMenu::getNext(cListNode* pNode)
{
    cListNode* node = pNode->Next;
    while (node->isSentinel() || !static_cast<cFE3DWidget*>(node)->Visible ||
           static_cast<cFE3DWidget*>(node)->Static) {
        if (node->isSentinel()) {
            if (!Wrap) {
                return pNode;
            }
            node = List.first();
        } else {
            node = node->Next;
        }
    }
    return node;
}
#endif

INCLUDE_ASM("fe/fe3dmenu", getPrev__9cFE3DMenuP9cListNode);
#ifdef SKIP_ASM
cListNode* cFE3DMenu::getPrev(cListNode* pNode)
{
    cListNode* node = pNode->Prev;
    while (node->isSentinel() || !static_cast<cFE3DWidget*>(node)->Visible ||
           static_cast<cFE3DWidget*>(node)->Static) {
        if (node->isSentinel()) {
            if (!Wrap) {
                return pNode;
            }
            node = List.last();
        } else {
            node = node->Prev;
        }
    }
    return node;
}
#endif

INCLUDE_ASM("fe/fe3dmenu", selectNext__9cFE3DMenu);
#ifdef SKIP_ASM
void cFE3DMenu::selectNext()
{
    cListNode* node;
    if (FlipInput) {
        node = getPrev(Selected);
    } else {
        node = getNext(Selected);
    }
    if (node == Selected) {
        if (cAppMan::TheAppMan->FE3D) {
            cAppMan::TheAppMan->FE3D->Sound->playSound(Sounds[kMenuSound_Refused]);
        }
        return;
    }
    if (cAppMan::TheAppMan->FE3D) {
        cAppMan::TheAppMan->FE3D->Sound->playSound(Sounds[kMenuSound_Move]);
    }
    Selected->setFocus(0);
    if (State) {
        State->onSelectionChange(Selected, static_cast<cFE3DWidget*>(node));
    }
    cFE3DThing* arrow = NextArrow;
    Selected = static_cast<cFE3DWidget*>(node);
    if (arrow) {
        arrow->resetActivity();
        arrow->setActive(1);
    }
    placeArrows();
    Selected->setFocus(1);
}
#endif

INCLUDE_ASM("fe/fe3dmenu", selectPrevious__9cFE3DMenu);
#ifdef SKIP_ASM
void cFE3DMenu::selectPrevious()
{
    cListNode* node;
    if (FlipInput) {
        node = getNext(Selected);
    } else {
        node = getPrev(Selected);
    }
    if (node == Selected) {
        if (cAppMan::TheAppMan->FE3D) {
            cAppMan::TheAppMan->FE3D->Sound->playSound(Sounds[kMenuSound_Refused]);
        }
        return;
    }
    if (cAppMan::TheAppMan->FE3D) {
        cAppMan::TheAppMan->FE3D->Sound->playSound(Sounds[kMenuSound_Move]);
    }
    Selected->setFocus(0);
    if (State) {
        State->onSelectionChange(Selected, static_cast<cFE3DWidget*>(node));
    }
    cFE3DThing* arrow = PreviousArrow;
    Selected = static_cast<cFE3DWidget*>(node);
    if (arrow) {
        arrow->resetActivity();
        arrow->setActive(1);
    }
    placeArrows();
    Selected->setFocus(1);
}
#endif

INCLUDE_ASM("fe/fe3dmenu", setActiveDefaultStartData__9cFE3DMenu);
#ifdef SKIP_ASM
void cFE3DMenu::setActiveDefaultStartData()
{
    cListFE3DSetActiveDefaultStartDataOp op;
    List.traverseFlat(&op);
    cFE3DWidget::setActiveDefaultStartData();
    if (PreviousArrow) {
        PreviousArrow->setActiveDefaultStartData();
    }
    if (NextArrow) {
        NextArrow->setActiveDefaultStartData();
    }
}
#endif

INCLUDE_ASM("fe/fe3dmenu", resetActivity__9cFE3DMenu);
#ifdef SKIP_ASM
void cFE3DMenu::resetActivity()
{
    cListFE3DResetActivityOp op;
    List.traverseFlat(&op);
    cFE3DWidget::resetActivity();
}
#endif

INCLUDE_ASM("fe/fe3dmenu", destroyListNode__9cFE3DMenu);
#ifdef SKIP_ASM
void cFE3DMenu::destroyListNode()
{
    List.destroyList();
    cListNode::destroyListNode();
    Selected = 0;
    if (PreviousArrow) {
        delete PreviousArrow;
    }
    if (NextArrow) {
        delete NextArrow;
    }
    PreviousArrow = 0;
    NextArrow = 0;
    Wrap = 0;
    Spacing = 0.0f;
    CellSize = t4Vector(0.0f, 0.0f, 0.0f, 0.0f);
}
#endif

INCLUDE_ASM("fe/fe3dmenu", renderText__9cFE3DMenu);
#ifdef SKIP_ASM
void cFE3DMenu::renderText()
{
    if (Visible) {
        cGraphicsMan* graphics = cAppMan::TheAppMan->GraphicsMan;
        int layer = graphics->GetDrawLayer();
        graphics->SetDrawLayer(layer + DrawLayer);
        cListFE3DRenderTextOp op;
        List.traverseFlat(&op);
        if (Focused) {
            if (PreviousArrow) {
                PreviousArrow->renderText();
            }
            if (NextArrow) {
                NextArrow->renderText();
            }
        }
        graphics->SetDrawLayer(layer);
    }
}
#endif

INCLUDE_ASM("fe/fe3dmenu", update__9cFE3DMenu);
#ifdef SKIP_ASM
void cFE3DMenu::update()
{
    cListFE3DUpdateOp op;
    List.traverseFlat(&op);
    if (Active) {
        updateActivity();
    }
    if (PreviousArrow) {
        PreviousArrow->update();
    }
    if (NextArrow) {
        NextArrow->update();
    }
}
#endif

INCLUDE_ASM("fe/fe3dmenu", getExtent__9cFE3DMenuP8t4VectorT1);
#ifdef SKIP_ASM
// The corners of the box around the visible entries and the two arrows.
void cFE3DMenu::getExtent(t4Vector* min, t4Vector* max)
{
    cListNode* node = List.first();
    *min = t4Vector(99999.0f, 99999.0f, 99999.0f, 99999.0f);
    *max = t4Vector(-99999.0f, -99999.0f, -99999.0f, -99999.0f);
    while (!node->isSentinel()) {
        cFE3DWidget* widget = static_cast<cFE3DWidget*>(node);
        if (widget->Visible) {
            tBoundBox box;
            widget->getExtent(&box.MinPoint, &box.MaxPoint);
            min->Vector.X = box.MinPoint.Vector.X < min->Vector.X ? box.MinPoint.Vector.X : min->Vector.X;
            min->Vector.Y = box.MinPoint.Vector.Y < min->Vector.Y ? box.MinPoint.Vector.Y : min->Vector.Y;
            min->Vector.Z = box.MinPoint.Vector.Z < min->Vector.Z ? box.MinPoint.Vector.Z : min->Vector.Z;
            min->Vector.W = box.MinPoint.Vector.W < min->Vector.W ? box.MinPoint.Vector.W : min->Vector.W;
            max->Vector.X = max->Vector.X < box.MaxPoint.Vector.X ? box.MaxPoint.Vector.X : max->Vector.X;
            max->Vector.Y = max->Vector.Y < box.MaxPoint.Vector.Y ? box.MaxPoint.Vector.Y : max->Vector.Y;
            max->Vector.Z = max->Vector.Z < box.MaxPoint.Vector.Z ? box.MaxPoint.Vector.Z : max->Vector.Z;
            max->Vector.W = max->Vector.W < box.MaxPoint.Vector.W ? box.MaxPoint.Vector.W : max->Vector.W;
        }
        node = node->Next;
    }
    if (PreviousArrow) {
        tBoundBox box;
        static_cast<cFE3DWidget*>(PreviousArrow)->getExtent(&box.MinPoint, &box.MaxPoint);
        min->Vector.X = box.MinPoint.Vector.X < min->Vector.X ? box.MinPoint.Vector.X : min->Vector.X;
        min->Vector.Y = box.MinPoint.Vector.Y < min->Vector.Y ? box.MinPoint.Vector.Y : min->Vector.Y;
        min->Vector.Z = box.MinPoint.Vector.Z < min->Vector.Z ? box.MinPoint.Vector.Z : min->Vector.Z;
        max->Vector.X = max->Vector.X < box.MaxPoint.Vector.X ? box.MaxPoint.Vector.X : max->Vector.X;
        max->Vector.Y = max->Vector.Y < box.MaxPoint.Vector.Y ? box.MaxPoint.Vector.Y : max->Vector.Y;
        max->Vector.Z = max->Vector.Z < box.MaxPoint.Vector.Z ? box.MaxPoint.Vector.Z : max->Vector.Z;
    }
    if (NextArrow) {
        tBoundBox box;
        static_cast<cFE3DWidget*>(NextArrow)->getExtent(&box.MinPoint, &box.MaxPoint);
        min->Vector.X = box.MinPoint.Vector.X < min->Vector.X ? box.MinPoint.Vector.X : min->Vector.X;
        min->Vector.Y = box.MinPoint.Vector.Y < min->Vector.Y ? box.MinPoint.Vector.Y : min->Vector.Y;
        min->Vector.Z = box.MinPoint.Vector.Z < min->Vector.Z ? box.MinPoint.Vector.Z : min->Vector.Z;
        max->Vector.X = max->Vector.X < box.MaxPoint.Vector.X ? box.MaxPoint.Vector.X : max->Vector.X;
        max->Vector.Y = max->Vector.Y < box.MaxPoint.Vector.Y ? box.MaxPoint.Vector.Y : max->Vector.Y;
        max->Vector.Z = max->Vector.Z < box.MaxPoint.Vector.Z ? box.MaxPoint.Vector.Z : max->Vector.Z;
    }
}
#endif

INCLUDE_ASM("fe/fe3dmenu", getSize__9cFE3DMenuP8t4Vector);
#ifdef SKIP_ASM
// The entries one behind the other, or a cell of CellSize for each if that is set; the widest entry gives the other side.
void cFE3DMenu::getSize(t4Vector* out)
{
    if (ManualLayout) {
        t4Vector min;
        t4Vector max;
        getExtent(&min, &max);
        *out = max - min;
        return;
    }
    cListNode* node = List.first();
    *out = t4Vector(0.0f, 0.0f, 0.0f, 0.0f);
    while (!node->isSentinel()) {
        cFE3DWidget* widget = static_cast<cFE3DWidget*>(node);
        if (widget->Visible) {
            t4Vector size;
            widget->getSize(&size);
            if (Orientation == kMenu_Horizontal) {
                if (CellSize.Vector.X != 0.0f) {
                    out->Vector.X += CellSize.Vector.X + Spacing;
                } else {
                    out->Vector.X += size.Vector.X + Spacing;
                }
                if (out->Vector.Y < size.Vector.Y) {
                    out->Vector.Y = size.Vector.Y;
                }
            } else {
                if (CellSize.Vector.Y != 0.0f) {
                    out->Vector.Y += CellSize.Vector.Y + Spacing;
                } else {
                    out->Vector.Y += size.Vector.Y + Spacing;
                }
                if (out->Vector.X < size.Vector.X) {
                    out->Vector.X = size.Vector.X;
                }
            }
        }
        node = node->Next;
    }
    if (Orientation == kMenu_Horizontal) {
        if (out->Vector.X > 0.0f) {
            out->Vector.X -= Spacing;
        }
        if (CellSize.Vector.Y != 0.0f) {
            out->Vector.Y = CellSize.Vector.Y;
        }
    } else {
        if (out->Vector.Y > 0.0f) {
            out->Vector.Y -= Spacing;
        }
        if (CellSize.Vector.X != 0.0f) {
            out->Vector.X = CellSize.Vector.X;
        }
    }
}
#endif

INCLUDE_ASM("fe/fe3dmenu", _GLOBAL_$I$__9cFE3DMenuP10cFE3DStateP11cFE3DWidgetiii);

INCLUDE_ASM("fe/fe3dmenu", onListNode__22cListFE3DWMenuFormatOpP9cListNode);

INCLUDE_RODATA("fe/fe3dmenu", _vt$22cListFE3DWMenuFormatOp);

INCLUDE_RODATA("fe/fe3dmenu", _vt$9cFE3DMenu);

INCLUDE_RODATA("fe/fe3dmenu", _vt$36cListFE3DSetActiveDefaultStartDataOp);

INCLUDE_ASM("fe/fe3dmenu", __tf22cListFE3DWMenuFormatOp);

INCLUDE_ASM("fe/fe3dmenu", _$_22cListFE3DWMenuFormatOp);

INCLUDE_ASM("fe/fe3dmenu", isMenu__9cFE3DMenu);

INCLUDE_ASM("fe/fe3dmenu", setFocus__9cFE3DMenui);

INCLUDE_ASM("fe/fe3dmenu", moveBy__9cFE3DMenuRC8t4Vector);

INCLUDE_ASM("fe/fe3dmenu", setManualLayout__9cFE3DMenui);

INCLUDE_ASM("fe/fe3dmenu", isManualLayout__9cFE3DMenu);

INCLUDE_ASM("fe/fe3dmenu", setCellSize__9cFE3DMenuRC8t4Vector);

INCLUDE_ASM("fe/fe3dmenu", setCellSize__9cFE3DMenuff);

INCLUDE_ASM("fe/fe3dmenu", getCellSize__9cFE3DMenuP8t4Vector);

INCLUDE_ASM("fe/fe3dmenu", getCellSizePtr__9cFE3DMenu);

INCLUDE_ASM("fe/fe3dmenu", setCellSizeMeasured__9cFE3DMenui);

INCLUDE_ASM("fe/fe3dmenu", isCellSizeMeasured__9cFE3DMenu);

INCLUDE_ASM("fe/fe3dmenu", setSpacing__9cFE3DMenuf);

INCLUDE_ASM("fe/fe3dmenu", getSpacing__9cFE3DMenu);

INCLUDE_ASM("fe/fe3dmenu", setWrap__9cFE3DMenui);

INCLUDE_ASM("fe/fe3dmenu", isWrap__9cFE3DMenu);

INCLUDE_ASM("fe/fe3dmenu", isCentredVertically__9cFE3DMenu);

INCLUDE_ASM("fe/fe3dmenu", isAlignedBottom__9cFE3DMenu);

INCLUDE_ASM("fe/fe3dmenu", isAlignedTop__9cFE3DMenu);

INCLUDE_ASM("fe/fe3dmenu", isCentred__9cFE3DMenu);

INCLUDE_ASM("fe/fe3dmenu", isCentredHorizontally__9cFE3DMenu);

INCLUDE_ASM("fe/fe3dmenu", isAlignedLeft__9cFE3DMenu);

INCLUDE_ASM("fe/fe3dmenu", isAlignedRight__9cFE3DMenu);

INCLUDE_ASM("fe/fe3dmenu", setAlignment__9cFE3DMenui);

INCLUDE_ASM("fe/fe3dmenu", getAlignment__9cFE3DMenu);

INCLUDE_ASM("fe/fe3dmenu", isVertical__9cFE3DMenu);

INCLUDE_ASM("fe/fe3dmenu", isHorizontal__9cFE3DMenu);

INCLUDE_ASM("fe/fe3dmenu", setOrientation__9cFE3DMenui);

INCLUDE_ASM("fe/fe3dmenu", getOrientation__9cFE3DMenu);

INCLUDE_ASM("fe/fe3dmenu", renderArrowText__9cFE3DMenu);

INCLUDE_ASM("fe/fe3dmenu", renderArrows__9cFE3DMenui);

INCLUDE_ASM("fe/fe3dmenu", setNextArrow__9cFE3DMenuP10cFE3DThing);

INCLUDE_ASM("fe/fe3dmenu", getNextArrow__9cFE3DMenu);

INCLUDE_ASM("fe/fe3dmenu", setPreviousArrow__9cFE3DMenuP10cFE3DThing);

INCLUDE_ASM("fe/fe3dmenu", getPreviousArrow__9cFE3DMenu);

INCLUDE_ASM("fe/fe3dmenu", setArrowsFixed__9cFE3DMenui);

INCLUDE_ASM("fe/fe3dmenu", areArrowsFixed__9cFE3DMenu);

INCLUDE_ASM("fe/fe3dmenu", setSelectedByIndex__9cFE3DMenui);

INCLUDE_ASM("fe/fe3dmenu", getSelected__9cFE3DMenu);

INCLUDE_ASM("fe/fe3dmenu", setFlipInput__9cFE3DMenui);

INCLUDE_ASM("fe/fe3dmenu", isFlipInput__9cFE3DMenu);

INCLUDE_ASM("fe/fe3dmenu", getByIndex__9cFE3DMenui);

INCLUDE_ASM("fe/fe3dmenu", getEntryByID__9cFE3DMenui);

INCLUDE_ASM("fe/fe3dmenu", setSound__9cFE3DMenuic);

INCLUDE_ASM("fe/fe3dmenu", getSound__9cFE3DMenui);

INCLUDE_ASM("fe/fe3dmenu", _$_9cFE3DMenu);

INCLUDE_ASM("fe/fe3dmenu", __tf9cFE3DMenu);

INCLUDE_ASM("fe/fe3dmenu", func_0026FA70);

INCLUDE_ASM("fe/fe3dmenu", func_0026FAA0);

INCLUDE_ASM("fe/fe3dmenu", func_0026FAF0);

INCLUDE_ASM("fe/fe3dmenu", onListNode__36cListFE3DSetActiveDefaultStartDataOpP9cListNode);

INCLUDE_ASM("fe/fe3dmenu", __tf36cListFE3DSetActiveDefaultStartDataOp);

INCLUDE_ASM("fe/fe3dmenu", _$_36cListFE3DSetActiveDefaultStartDataOp);

INCLUDE_ASM("fe/fe3dmenu", func_0026FB80);

INCLUDE_ASM("fe/fe3dmenu", func_0026FBB0);

INCLUDE_ASM("fe/fe3dmenu", func_0026FC00);

INCLUDE_ASM("fe/fe3dmenu", func_0026FC08);

INCLUDE_ASM("fe/fe3dmenu", func_0026FC10);

INCLUDE_RODATA("fe/fe3dmenu", D_003AD428);

INCLUDE_ASM("fe/fe3dmenu", func_0026FC40);

INCLUDE_ASM("fe/fe3dmenu", func_0026FC90);

INCLUDE_ASM("fe/fe3dmenu", func_0026FC98);

INCLUDE_ASM("fe/fe3dmenu", func_0026FCC8);

INCLUDE_ASM("fe/fe3dmenu", func_0026FD18);

INCLUDE_ASM("fe/fe3dmenu", func_0026FD20);

INCLUDE_ASM("fe/fe3dmenu", func_0026FD48);

INCLUDE_ASM("fe/fe3dmenu", func_0026FD88__FPv);

INCLUDE_ASM("fe/fe3dmenu", func_0026FDC8);

INCLUDE_ASM("fe/fe3dmenu", func_0026FE00);
