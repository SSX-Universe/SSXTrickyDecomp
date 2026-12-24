// Descriptive file name (the real one isn't known).
#ifdef SKIP_ASM
#include "gamedelete.h"
#endif
#include "fe/fe3dmenu.h"
#include "fe/fe3dsound.h"
#include "fe/fe3dstates_character.h"
#ifdef SKIP_ASM
// This order: the file's static initialiser builds the record first.
#include "ui/overlaydefaults.h"
#include "ui/overlaycolours.h"
#include "ui/uilistops.h"
#include "realmem.h"

// An operator the menu runs over its entries: lays out the entries of a menu from the menu's own members. Size 0x40.
class cListFE3DWMenuFormatOp : public cListOperator {
public:
    cListFE3DWMenuFormatOp(const t4Vector& position, int vertical, int alignment, float gap, const t4Vector& cell)
        : Unknown10(position),
          Unknown20(vertical),
          Unknown24(alignment),
          Unknown28(gap),
          Unknown30(cell)
    {
    }
    virtual void* onListNode(cListNode* pNode)
    {
        cFE3DWidget* widget = static_cast<cFE3DWidget*>(pNode);
        if (widget->Unknown14) {
            t4Vector position = Unknown10;
            t4Vector size;
            widget->unknownSlot37(&size);
            if (Unknown20 == 0) {
                if (Unknown30.Vector.X == 0.0f) {
                    Unknown10.Vector.X += size.Vector.X + Unknown28;
                } else {
                    Unknown10.Vector.X += Unknown30.Vector.X + Unknown28;
                }
            } else {
                if (Unknown30.Vector.Y == 0.0f) {
                    Unknown10.Vector.Y += size.Vector.Y + Unknown28;
                } else {
                    Unknown10.Vector.Y += Unknown30.Vector.Y + Unknown28;
                }
            }
            if (Unknown24 & 1) {
                position.Vector.X += Unknown30.Vector.X - size.Vector.X;
            } else if (!(Unknown24 & 2)) {
                position.Vector.X += (Unknown30.Vector.X - size.Vector.X) * 0.5f;
            }
            if (Unknown24 & 8) {
                position.Vector.Y += Unknown30.Vector.Y - size.Vector.Y;
            } else if (!(Unknown24 & 4)) {
                position.Vector.Y += (Unknown30.Vector.Y - size.Vector.Y) * 0.5f;
            }
            widget->setPosition(position);
        }
        return 0;
    }

    /* 0x10 */ t4Vector Unknown10;
    /* 0x20 */ int Unknown20;
    /* 0x24 */ int Unknown24;
    /* 0x28 */ float Unknown28;
    /* 0x30 */ t4Vector Unknown30;
};
#endif

INCLUDE_ASM("fe/fe3dmenu", __9cFE3DMenuP10cFE3DStateP11cFE3DWidgetiii);
#ifdef SKIP_ASM
cFE3DMenu::cFE3DMenu(cFE3DState* state, cFE3DWidget* parent, int unknown150, int unknown154, int unknown158)
    : cFE3DWidget(state, parent),
      Unknown13C(0),
      Unknown140(0),
      Unknown144(0),
      Unknown148(0),
      Unknown14C(0),
      Unknown150(unknown150),
      Unknown154(unknown154),
      Unknown158(unknown158),
      Unknown15C(0.0f),
      Unknown160(1),
      Unknown170(0.0f, 0.0f, 0.0f, 1.0f),
      Unknown180(0)
{
    for (int i = 0; i < 7; i++) {
        Unknown110[i] = -1;
    }
    Unknown110[0] = 7;
    Unknown110[1] = 4;
    Unknown110[2] = 5;
    Unknown110[3] = 6;
    Unknown110[4] = 5;
    Unknown110[5] = 5;
    Unknown110[6] = 7;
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
    if (Unknown140 == 0 || Unknown140->Unknown0A4 || Unknown140->Unknown14 == 0) {
        cFE3DWidget* first = static_cast<cFE3DWidget*>(List.first());
        if (first->Unknown0A4 || first->Unknown14 == 0) {
            first = static_cast<cFE3DWidget*>(getNext(first));
        }
        Unknown140 = first;
    }
    if (Unknown0A0) {
        Unknown140->setFocus(1);
    }
    if (Unknown180) {
        cListFE3DFormatOp op;
        List.traverseFlat(&op);
        placeArrows();
        return;
    }
    if (Unknown160) {
        cListNode* node = List.first();
        Unknown170 = t4Vector(0.0f, 0.0f, 0.0f, 1.0f);
        while (node && !node->isSentinel()) {
            cFE3DWidget* widget = static_cast<cFE3DWidget*>(node);
            widget->format();
            t4Vector size;
            widget->unknownSlot37(&size);
            Unknown170.Vector.X = Unknown170.Vector.X < size.Vector.X ? size.Vector.X : Unknown170.Vector.X;
            Unknown170.Vector.Y = Unknown170.Vector.Y < size.Vector.Y ? size.Vector.Y : Unknown170.Vector.Y;
            Unknown170.Vector.Z = Unknown170.Vector.Z < size.Vector.Z ? size.Vector.Z : Unknown170.Vector.Z;
            node = node->Next;
        }
    } else {
        cListFE3DFormatOp op;
        List.traverseFlat(&op);
    }
    cListFE3DWMenuFormatOp op(Unknown80, Unknown150, Unknown154, Unknown15C, Unknown170);
    List.traverseFlat(&op);
    placeArrows();
}
#endif

INCLUDE_ASM("fe/fe3dmenu", placeArrows__9cFE3DMenu);
#ifdef SKIP_ASM
void cFE3DMenu::placeArrows()
{
    if (Unknown148 == 0 && Unknown14C == 0) {
        return;
    }
    t4Vector min;
    t4Vector max;
    Unknown140->getExtent(&min, &max);
    float middle = (min.Vector.Y + max.Vector.Y) * 0.5f;
    float left = min.Vector.X;
    if (Unknown150 == 0) {
        if (Unknown148) {
            if (Unknown158 == 0 && getSelected() == getPrev(getSelected())) {
                Unknown148->setVisible(0);
            } else {
                Unknown148->setVisible(1);
                if (Unknown144 == 0) {
                    t4Vector size;
                    static_cast<cFE3DWidget*>(Unknown148)->unknownSlot37(&size);
                    t4Vector position = Unknown80;
                    position.Vector.X = min.Vector.X - size.Vector.X - 5.0f;
                    position.Vector.Y = middle - size.Vector.Y * 0.5f;
                    Unknown148->setPosition(position);
                }
            }
        }
        if (Unknown14C) {
            if (Unknown158 == 0 && getSelected() == getNext(getSelected())) {
                Unknown14C->setVisible(0);
            } else {
                Unknown14C->setVisible(1);
                if (Unknown144 == 0) {
                    t4Vector size;
                    static_cast<cFE3DWidget*>(Unknown14C)->unknownSlot37(&size);
                    t4Vector position = Unknown80;
                    position.Vector.X = max.Vector.X + 5.0f;
                    position.Vector.Y = middle - size.Vector.Y * 0.5f;
                    Unknown14C->setPosition(position);
                }
            }
        }
    } else {
        float x = left;
        if (Unknown148) {
            if (Unknown158 == 0 && getSelected() == getPrev(getSelected())) {
                Unknown148->setVisible(0);
            } else {
                Unknown148->setVisible(1);
                t4Vector size;
                static_cast<cFE3DWidget*>(Unknown148)->unknownSlot37(&size);
                x = left - size.Vector.X;
                t4Vector position = Unknown80;
                position.Vector.X = x - 5.0f;
                position.Vector.Y = middle - size.Vector.Y * 0.5f;
                Unknown148->setPosition(position);
            }
        }
        if (Unknown14C) {
            if (Unknown158 == 0 && getSelected() == getNext(getSelected())) {
                Unknown14C->setVisible(0);
            } else {
                Unknown14C->setVisible(1);
                t4Vector size;
                static_cast<cFE3DWidget*>(Unknown14C)->unknownSlot37(&size);
                x -= size.Vector.X;
                t4Vector position = Unknown80;
                position.Vector.X = x - 5.0f;
                position.Vector.Y = middle - size.Vector.Y * 0.5f;
                Unknown14C->setPosition(position);
            }
        }
    }
}
#endif

INCLUDE_ASM("fe/fe3dmenu", func_0026DD60__9cFE3DMenuP11cFE3DWidgetT1);
#ifdef SKIP_ASM
void cFE3DMenu::func_0026DD60(cFE3DWidget* entry, cFE3DWidget* other)
{
    t4Vector position = entry->Unknown80;
    t4Vector otherSize;
    other->unknownSlot37(&otherSize);
    t4Vector size;
    entry->unknownSlot37(&size);
    if (Unknown150 == 0) {
        if (Unknown170.Vector.X != 0.0f) {
            position.Vector.X -= Unknown170.Vector.X + (otherSize.Vector.X - size.Vector.X) * 0.5f + Unknown15C;
        } else {
            position.Vector.X -= size.Vector.X + Unknown15C;
        }
        if (Unknown170.Vector.Y != 0.0f) {
            position.Vector.Y += (size.Vector.Y - otherSize.Vector.Y) * 0.5f;
        }
    } else {
        if (Unknown170.Vector.X != 0.0f) {
            position.Vector.X += (size.Vector.X - otherSize.Vector.X) * 0.5f;
        }
        if (Unknown170.Vector.Y != 0.0f) {
            position.Vector.Y -= Unknown170.Vector.Y + (otherSize.Vector.Y - size.Vector.Y) * 0.5f + Unknown15C;
        } else {
            position.Vector.Y -= size.Vector.Y + Unknown15C;
        }
    }
    other->setPosition(position);
}
#endif

INCLUDE_ASM("fe/fe3dmenu", func_0026DF58__9cFE3DMenuP11cFE3DWidgetT1);
#ifdef SKIP_ASM
void cFE3DMenu::func_0026DF58(cFE3DWidget* entry, cFE3DWidget* other)
{
    t4Vector position = entry->Unknown80;
    t4Vector otherSize;
    other->unknownSlot37(&otherSize);
    t4Vector size;
    entry->unknownSlot37(&size);
    if (Unknown150 == 0) {
        if (Unknown170.Vector.X != 0.0f) {
            position.Vector.X += Unknown170.Vector.X + (size.Vector.X - otherSize.Vector.X) * 0.5f + Unknown15C;
        } else {
            position.Vector.X += size.Vector.X + Unknown15C;
        }
        if (Unknown170.Vector.Y != 0.0f) {
            position.Vector.Y += (size.Vector.Y - otherSize.Vector.Y) * 0.5f;
        }
    } else {
        if (Unknown170.Vector.X != 0.0f) {
            position.Vector.X += (size.Vector.X - otherSize.Vector.X) * 0.5f;
        }
        if (Unknown170.Vector.Y != 0.0f) {
            position.Vector.Y += Unknown170.Vector.Y + (size.Vector.Y - otherSize.Vector.Y) * 0.5f + Unknown15C;
        } else {
            position.Vector.Y += size.Vector.Y + Unknown15C;
        }
    }
    other->setPosition(position);
}
#endif

INCLUDE_ASM("fe/fe3dmenu", onInput__9cFE3DMenuPC14tFE3DUnknown74);
#ifdef SKIP_ASM
int cFE3DMenu::onInput(const tFE3DUnknown74* message)
{
    if (message->Unknown00 == 0) {
        return 0;
    }
    if (Unknown10 && Unknown0EC) {
        Unknown0EC->skipTransition();
        if (!Unknown0EC->isOpen()) {
            return 0;
        }
    }
    if (Unknown0A4) {
        return 0;
    }
    if (Unknown140->Unknown0A8 && Unknown140->Unknown0A4 == 0 && Unknown140->onInput(message)) {
        return 1;
    }
    if ((isLeftKey(&message->Unknown00) && isHorizontal()) || (isUpKey(&message->Unknown00) && isVertical())) {
        selectPrevious();
        return 1;
    }
    if ((isRightKey(&message->Unknown00) && isHorizontal()) || (isDownKey(&message->Unknown00) && isVertical())) {
        selectNext();
        return 1;
    }
    if (isSelectKey(message)) {
        cFE3D* scene = cAppMan::TheAppMan->Unknown734;
        if (scene) {
            if (Unknown140->Unknown0A8 && Unknown140->Unknown0A4 == 0) {
                scene->UnknownA4->func_00271478(Unknown110[2]);
            } else {
                scene->UnknownA4->func_00271478(Unknown110[0]);
            }
        }
        if (Unknown0EC && Unknown140->Unknown0A8 && Unknown140->Unknown0A4 == 0) {
            Unknown0EC->onSelect(Unknown140);
        }
        return 1;
    }
    if (isBackKey(message)) {
        cFE3D* scene = cAppMan::TheAppMan->Unknown734;
        if (scene) {
            if (Unknown0EC == 0) {
                return 1;
            }
            if (Unknown0EC->Unknown1C) {
                scene->UnknownA4->func_00271478(Unknown110[3]);
            }
        }
        if (Unknown0EC) {
            Unknown0EC->onBack(Unknown140);
        }
        return 1;
    }
    if (isKeyC(&message->Unknown00)) {
        cFE3D* scene = cAppMan::TheAppMan->Unknown734;
        if (scene) {
            if (Unknown140->Unknown0A8 && Unknown140->Unknown0A4 == 0) {
                scene->UnknownA4->func_00271478(Unknown110[4]);
            } else {
                scene->UnknownA4->func_00271478(Unknown110[6]);
            }
        }
        if (Unknown0EC && Unknown140->Unknown0A4 == 0) {
            Unknown0EC->onKeyC(Unknown140);
        }
    } else if (isKeyA(message)) {
        cFE3D* scene = cAppMan::TheAppMan->Unknown734;
        if (scene) {
            if (Unknown140->Unknown0A8 && Unknown140->Unknown0A4 == 0) {
                scene->UnknownA4->func_00271478(Unknown110[5]);
            } else {
                scene->UnknownA4->func_00271478(Unknown110[0]);
            }
        }
        if (Unknown0EC && Unknown140->Unknown0A4 == 0) {
            Unknown0EC->onKeyA(Unknown140);
        }
    }
    return 0;
}
#endif

INCLUDE_ASM("fe/fe3dmenu", getNext__9cFE3DMenuP9cListNode);
#ifdef SKIP_ASM
cListNode* cFE3DMenu::getNext(cListNode* pNode)
{
    cListNode* node = pNode->Next;
    while (node->isSentinel() || static_cast<cFE3DWidget*>(node)->Unknown14 == 0 ||
           static_cast<cFE3DWidget*>(node)->Unknown0A4 != 0) {
        if (node->isSentinel()) {
            if (Unknown158 == 0) {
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
    while (node->isSentinel() || static_cast<cFE3DWidget*>(node)->Unknown14 == 0 ||
           static_cast<cFE3DWidget*>(node)->Unknown0A4 != 0) {
        if (node->isSentinel()) {
            if (Unknown158 == 0) {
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
    if (Unknown13C) {
        node = getPrev(Unknown140);
    } else {
        node = getNext(Unknown140);
    }
    if (node == Unknown140) {
        if (cAppMan::TheAppMan->Unknown734) {
            cAppMan::TheAppMan->Unknown734->UnknownA4->func_00271478(Unknown110[0]);
        }
        return;
    }
    if (cAppMan::TheAppMan->Unknown734) {
        cAppMan::TheAppMan->Unknown734->UnknownA4->func_00271478(Unknown110[1]);
    }
    Unknown140->setFocus(0);
    if (Unknown0EC) {
        Unknown0EC->onSelectionChange(Unknown140, static_cast<cFE3DWidget*>(node));
    }
    cFE3DThing* thing = Unknown14C;
    Unknown140 = static_cast<cFE3DWidget*>(node);
    if (thing) {
        thing->resetActivity();
        thing->setActive(1);
    }
    placeArrows();
    Unknown140->setFocus(1);
}
#endif

INCLUDE_ASM("fe/fe3dmenu", selectPrevious__9cFE3DMenu);
#ifdef SKIP_ASM
void cFE3DMenu::selectPrevious()
{
    cListNode* node;
    if (Unknown13C) {
        node = getNext(Unknown140);
    } else {
        node = getPrev(Unknown140);
    }
    if (node == Unknown140) {
        if (cAppMan::TheAppMan->Unknown734) {
            cAppMan::TheAppMan->Unknown734->UnknownA4->func_00271478(Unknown110[0]);
        }
        return;
    }
    if (cAppMan::TheAppMan->Unknown734) {
        cAppMan::TheAppMan->Unknown734->UnknownA4->func_00271478(Unknown110[1]);
    }
    Unknown140->setFocus(0);
    if (Unknown0EC) {
        Unknown0EC->onSelectionChange(Unknown140, static_cast<cFE3DWidget*>(node));
    }
    cFE3DThing* thing = Unknown148;
    Unknown140 = static_cast<cFE3DWidget*>(node);
    if (thing) {
        thing->resetActivity();
        thing->setActive(1);
    }
    placeArrows();
    Unknown140->setFocus(1);
}
#endif

INCLUDE_ASM("fe/fe3dmenu", setActiveDefaultStartData__9cFE3DMenu);
#ifdef SKIP_ASM
void cFE3DMenu::setActiveDefaultStartData()
{
    cListFE3DSetActiveDefaultStartDataOp op;
    List.traverseFlat(&op);
    cFE3DWidget::setActiveDefaultStartData();
    if (Unknown148) {
        Unknown148->setActiveDefaultStartData();
    }
    if (Unknown14C) {
        Unknown14C->setActiveDefaultStartData();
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
    Unknown140 = 0;
    if (Unknown148) {
        delete Unknown148;
    }
    if (Unknown14C) {
        delete Unknown14C;
    }
    Unknown148 = 0;
    Unknown14C = 0;
    Unknown158 = 0;
    Unknown15C = 0.0f;
    Unknown170 = t4Vector(0.0f, 0.0f, 0.0f, 0.0f);
}
#endif

INCLUDE_ASM("fe/fe3dmenu", renderText__9cFE3DMenu);
#ifdef SKIP_ASM
void cFE3DMenu::renderText()
{
    if (Unknown14) {
        cPS2GraphicsMan* graphics = cAppMan::TheAppMan->Unknown724;
        int layer = graphics->GetDrawLayer();
        graphics->SetDrawLayer(layer + Unknown70);
        cListFE3DRenderTextOp op;
        List.traverseFlat(&op);
        if (Unknown0A0) {
            if (Unknown148) {
                Unknown148->renderText();
            }
            if (Unknown14C) {
                Unknown14C->renderText();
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
    if (Unknown10) {
        updateActivity();
    }
    if (Unknown148) {
        Unknown148->update();
    }
    if (Unknown14C) {
        Unknown14C->update();
    }
}
#endif

INCLUDE_ASM("fe/fe3dmenu", getExtent__9cFE3DMenuP8t4VectorT1);
#ifdef SKIP_ASM
// 99.6%, see doc/problematic_functions.md
void cFE3DMenu::getExtent(t4Vector* min, t4Vector* max)
{
    cListNode* node = List.first();
    *min = t4Vector(99999.0f, 99999.0f, 99999.0f, 99999.0f);
    *max = t4Vector(-99999.0f, -99999.0f, -99999.0f, -99999.0f);
    while (!node->isSentinel()) {
        cFE3DWidget* widget = static_cast<cFE3DWidget*>(node);
        if (widget->Unknown14) {
            t4Vector low;
            t4Vector high;
            widget->getExtent(&low, &high);
            min->Vector.X = low.Vector.X < min->Vector.X ? low.Vector.X : min->Vector.X;
            min->Vector.Y = low.Vector.Y < min->Vector.Y ? low.Vector.Y : min->Vector.Y;
            min->Vector.Z = low.Vector.Z < min->Vector.Z ? low.Vector.Z : min->Vector.Z;
            min->Vector.W = low.Vector.W < min->Vector.W ? low.Vector.W : min->Vector.W;
            max->Vector.X = max->Vector.X < high.Vector.X ? high.Vector.X : max->Vector.X;
            max->Vector.Y = max->Vector.Y < high.Vector.Y ? high.Vector.Y : max->Vector.Y;
            max->Vector.Z = max->Vector.Z < high.Vector.Z ? high.Vector.Z : max->Vector.Z;
            max->Vector.W = max->Vector.W < high.Vector.W ? high.Vector.W : max->Vector.W;
        }
        node = node->Next;
    }
    if (Unknown148) {
        t4Vector low;
        t4Vector high;
        static_cast<cFE3DWidget*>(Unknown148)->getExtent(&low, &high);
        min->Vector.X = low.Vector.X < min->Vector.X ? low.Vector.X : min->Vector.X;
        min->Vector.Y = low.Vector.Y < min->Vector.Y ? low.Vector.Y : min->Vector.Y;
        min->Vector.Z = low.Vector.Z < min->Vector.Z ? low.Vector.Z : min->Vector.Z;
        max->Vector.X = max->Vector.X < high.Vector.X ? high.Vector.X : max->Vector.X;
        max->Vector.Y = max->Vector.Y < high.Vector.Y ? high.Vector.Y : max->Vector.Y;
        max->Vector.Z = max->Vector.Z < high.Vector.Z ? high.Vector.Z : max->Vector.Z;
    }
    if (Unknown14C) {
        t4Vector low;
        t4Vector high;
        static_cast<cFE3DWidget*>(Unknown14C)->getExtent(&low, &high);
        min->Vector.X = low.Vector.X < min->Vector.X ? low.Vector.X : min->Vector.X;
        min->Vector.Y = low.Vector.Y < min->Vector.Y ? low.Vector.Y : min->Vector.Y;
        min->Vector.Z = low.Vector.Z < min->Vector.Z ? low.Vector.Z : min->Vector.Z;
        max->Vector.X = max->Vector.X < high.Vector.X ? high.Vector.X : max->Vector.X;
        max->Vector.Y = max->Vector.Y < high.Vector.Y ? high.Vector.Y : max->Vector.Y;
        max->Vector.Z = max->Vector.Z < high.Vector.Z ? high.Vector.Z : max->Vector.Z;
    }
}
#endif

INCLUDE_ASM("fe/fe3dmenu", unknownSlot37__9cFE3DMenuP8t4Vector);
#ifdef SKIP_ASM
void cFE3DMenu::unknownSlot37(t4Vector* out)
{
    if (Unknown180) {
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
        if (widget->Unknown14) {
            t4Vector size;
            widget->unknownSlot37(&size);
            if (Unknown150 == 0) {
                if (Unknown170.Vector.X != 0.0f) {
                    out->Vector.X += Unknown170.Vector.X + Unknown15C;
                } else {
                    out->Vector.X += size.Vector.X + Unknown15C;
                }
                if (out->Vector.Y < size.Vector.Y) {
                    out->Vector.Y = size.Vector.Y;
                }
            } else {
                if (Unknown170.Vector.Y != 0.0f) {
                    out->Vector.Y += Unknown170.Vector.Y + Unknown15C;
                } else {
                    out->Vector.Y += size.Vector.Y + Unknown15C;
                }
                if (out->Vector.X < size.Vector.X) {
                    out->Vector.X = size.Vector.X;
                }
            }
        }
        node = node->Next;
    }
    if (Unknown150 == 0) {
        if (out->Vector.X > 0.0f) {
            out->Vector.X -= Unknown15C;
        }
        if (Unknown170.Vector.Y != 0.0f) {
            out->Vector.Y = Unknown170.Vector.Y;
        }
    } else {
        if (out->Vector.Y > 0.0f) {
            out->Vector.Y -= Unknown15C;
        }
        if (Unknown170.Vector.X != 0.0f) {
            out->Vector.X = Unknown170.Vector.X;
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

INCLUDE_ASM("fe/fe3dmenu", unknownSlot13__9cFE3DMenuRC8t4Vector);

INCLUDE_ASM("fe/fe3dmenu", func_0026F678__9cFE3DMenui);

INCLUDE_ASM("fe/fe3dmenu", func_0026F680__9cFE3DMenu);

INCLUDE_ASM("fe/fe3dmenu", func_0026F688__9cFE3DMenuRC8t4Vector);

INCLUDE_ASM("fe/fe3dmenu", func_0026F698__9cFE3DMenuff);

INCLUDE_ASM("fe/fe3dmenu", func_0026F6C8__9cFE3DMenuP8t4Vector);

INCLUDE_ASM("fe/fe3dmenu", func_0026F6D8__9cFE3DMenu);

INCLUDE_ASM("fe/fe3dmenu", func_0026F6E0__9cFE3DMenui);

INCLUDE_ASM("fe/fe3dmenu", func_0026F6E8__9cFE3DMenu);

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

INCLUDE_ASM("fe/fe3dmenu", func_0026F8C8__9cFE3DMenui);

INCLUDE_ASM("fe/fe3dmenu", func_0026F8D0__9cFE3DMenu);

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
