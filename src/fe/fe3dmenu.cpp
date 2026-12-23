// Descriptive file name (the real one isn't known).
#ifdef SKIP_ASM
// The out-of-line copies of the inline functions of fe/fe3dmenu.h are emitted here.
#pragma implementation "fe3dmenu.h"
#endif
#include "fe/fe3dmenu.h"
#include "fe/fe3dstates_character.h"
#ifdef SKIP_ASM
// This order: the file's static initialiser builds the record first.
#include "ui/overlaydefaults.h"
#include "ui/overlaycolours.h"
#include "ui/uilistops.h"
#include "realmem.h"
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

INCLUDE_ASM("fe/fe3dmenu", unknownSlot40__9cFE3DMenuP9cListNode);
#ifdef SKIP_ASM
void cFE3DMenu::unknownSlot40(cListNode* pNode)
{
    List.addToEnd(pNode);
}
#endif

INCLUDE_ASM("fe/fe3dmenu", unknownSlot39__9cFE3DMenu);
#ifdef SKIP_ASM
void cFE3DMenu::unknownSlot39()
{
    if (Unknown140 == 0 || Unknown140->Unknown0A4 || Unknown140->Unknown14 == 0) {
        cFE3DWidget* first = static_cast<cFE3DWidget*>(List.first());
        if (first->Unknown0A4 || first->Unknown14 == 0) {
            first = static_cast<cFE3DWidget*>(func_0026E538(first));
        }
        Unknown140 = first;
    }
    if (Unknown0A0) {
        Unknown140->unknownSlot29(1);
    }
    if (Unknown180) {
        cListFE3DFormatOp op;
        List.traverseFlat(&op);
        func_0026D8C8();
        return;
    }
    if (Unknown160) {
        cListNode* node = List.first();
        Unknown170 = t4Vector(0.0f, 0.0f, 0.0f, 1.0f);
        while (node && !node->isSentinel()) {
            cFE3DWidget* widget = static_cast<cFE3DWidget*>(node);
            widget->unknownSlot39();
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
    func_0026D8C8();
}
#endif

INCLUDE_ASM("fe/fe3dmenu", func_0026D8C8__9cFE3DMenu);
#ifdef SKIP_ASM
void cFE3DMenu::func_0026D8C8()
{
    if (Unknown148 == 0 && Unknown14C == 0) {
        return;
    }
    t4Vector min;
    t4Vector max;
    Unknown140->unknownSlot36(&min, &max);
    float middle = (min.Vector.Y + max.Vector.Y) * 0.5f;
    float left = min.Vector.X;
    if (Unknown150 == 0) {
        if (Unknown148) {
            if (Unknown158 == 0 && func_0026F958() == func_0026E5C8(func_0026F958())) {
                Unknown148->unknownSlot4(0);
            } else {
                Unknown148->unknownSlot4(1);
                if (Unknown144 == 0) {
                    t4Vector size;
                    static_cast<cFE3DWidget*>(Unknown148)->unknownSlot37(&size);
                    t4Vector position = Unknown80;
                    position.Vector.X = min.Vector.X - size.Vector.X - 5.0f;
                    position.Vector.Y = middle - size.Vector.Y * 0.5f;
                    placeThing(Unknown148, position);
                }
            }
        }
        if (Unknown14C) {
            if (Unknown158 == 0 && func_0026F958() == func_0026E538(func_0026F958())) {
                Unknown14C->unknownSlot4(0);
            } else {
                Unknown14C->unknownSlot4(1);
                if (Unknown144 == 0) {
                    t4Vector size;
                    static_cast<cFE3DWidget*>(Unknown14C)->unknownSlot37(&size);
                    t4Vector position = Unknown80;
                    position.Vector.X = max.Vector.X + 5.0f;
                    position.Vector.Y = middle - size.Vector.Y * 0.5f;
                    placeThing(Unknown14C, position);
                }
            }
        }
    } else {
        float x = left;
        if (Unknown148) {
            if (Unknown158 == 0 && func_0026F958() == func_0026E5C8(func_0026F958())) {
                Unknown148->unknownSlot4(0);
            } else {
                Unknown148->unknownSlot4(1);
                t4Vector size;
                static_cast<cFE3DWidget*>(Unknown148)->unknownSlot37(&size);
                x = left - size.Vector.X;
                t4Vector position = Unknown80;
                position.Vector.X = x - 5.0f;
                position.Vector.Y = middle - size.Vector.Y * 0.5f;
                placeThing(Unknown148, position);
            }
        }
        if (Unknown14C) {
            if (Unknown158 == 0 && func_0026F958() == func_0026E538(func_0026F958())) {
                Unknown14C->unknownSlot4(0);
            } else {
                Unknown14C->unknownSlot4(1);
                t4Vector size;
                static_cast<cFE3DWidget*>(Unknown14C)->unknownSlot37(&size);
                x -= size.Vector.X;
                t4Vector position = Unknown80;
                position.Vector.X = x - 5.0f;
                position.Vector.Y = middle - size.Vector.Y * 0.5f;
                placeThing(Unknown14C, position);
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
    placeThing(other, position);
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
    placeThing(other, position);
}
#endif

INCLUDE_ASM("fe/fe3dmenu", unknownSlot28__9cFE3DMenuPC14tFE3DUnknown74);
#ifdef SKIP_ASM
int cFE3DMenu::unknownSlot28(const tFE3DUnknown74* message)
{
    if (message->Unknown00 == 0) {
        return 0;
    }
    if (Unknown10 && Unknown0EC) {
        Unknown0EC->func_00274BE0();
        if (!Unknown0EC->isUnknown10(2)) {
            return 0;
        }
    }
    if (Unknown0A4) {
        return 0;
    }
    if (Unknown140->Unknown0A8 && Unknown140->Unknown0A4 == 0 && Unknown140->unknownSlot28(message)) {
        return 1;
    }
    if ((func_0026CE98(&message->Unknown00) && func_0026F7A0()) || (func_0026CE78(&message->Unknown00) && func_0026F790())) {
        unknownSlot42();
        return 1;
    }
    if ((func_0026CEA8(&message->Unknown00) && func_0026F7A0()) || (func_0026CE88(&message->Unknown00) && func_0026F790())) {
        unknownSlot41();
        return 1;
    }
    if (func_0026CE08(message)) {
        cFE3D* scene = D_00337C58->Unknown734;
        if (scene) {
            if (Unknown140->Unknown0A8 && Unknown140->Unknown0A4 == 0) {
                scene->UnknownA4->func_00271478(Unknown110[2]);
            } else {
                scene->UnknownA4->func_00271478(Unknown110[0]);
            }
        }
        if (Unknown0EC && Unknown140->Unknown0A8 && Unknown140->Unknown0A4 == 0) {
            Unknown0EC->func_002759A0(Unknown140);
        }
        return 1;
    }
    if (func_0026CE30(message)) {
        cFE3D* scene = D_00337C58->Unknown734;
        if (scene) {
            if (Unknown0EC == 0) {
                return 1;
            }
            if (Unknown0EC->Unknown1C) {
                scene->UnknownA4->func_00271478(Unknown110[3]);
            }
        }
        if (Unknown0EC) {
            Unknown0EC->func_00275888(Unknown140);
        }
        return 1;
    }
    if (func_0026CE68(&message->Unknown00)) {
        cFE3D* scene = D_00337C58->Unknown734;
        if (scene) {
            if (Unknown140->Unknown0A8 && Unknown140->Unknown0A4 == 0) {
                scene->UnknownA4->func_00271478(Unknown110[4]);
            } else {
                scene->UnknownA4->func_00271478(Unknown110[6]);
            }
        }
        if (Unknown0EC && Unknown140->Unknown0A4 == 0) {
            Unknown0EC->func_002763A8(Unknown140);
        }
    } else if (func_0026CE58(message)) {
        cFE3D* scene = D_00337C58->Unknown734;
        if (scene) {
            if (Unknown140->Unknown0A8 && Unknown140->Unknown0A4 == 0) {
                scene->UnknownA4->func_00271478(Unknown110[5]);
            } else {
                scene->UnknownA4->func_00271478(Unknown110[0]);
            }
        }
        if (Unknown0EC && Unknown140->Unknown0A4 == 0) {
            Unknown0EC->func_002763A0(Unknown140);
        }
    }
    return 0;
}
#endif

INCLUDE_ASM("fe/fe3dmenu", func_0026E538__9cFE3DMenuP9cListNode);
#ifdef SKIP_ASM
cListNode* cFE3DMenu::func_0026E538(cListNode* pNode)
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

INCLUDE_ASM("fe/fe3dmenu", func_0026E5C8__9cFE3DMenuP9cListNode);
#ifdef SKIP_ASM
cListNode* cFE3DMenu::func_0026E5C8(cListNode* pNode)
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

INCLUDE_ASM("fe/fe3dmenu", unknownSlot41__9cFE3DMenu);
#ifdef SKIP_ASM
void cFE3DMenu::unknownSlot41()
{
    cListNode* node;
    if (Unknown13C) {
        node = func_0026E5C8(Unknown140);
    } else {
        node = func_0026E538(Unknown140);
    }
    if (node == Unknown140) {
        if (D_00337C58->Unknown734) {
            D_00337C58->Unknown734->UnknownA4->func_00271478(Unknown110[0]);
        }
        return;
    }
    if (D_00337C58->Unknown734) {
        D_00337C58->Unknown734->UnknownA4->func_00271478(Unknown110[1]);
    }
    Unknown140->unknownSlot29(0);
    if (Unknown0EC) {
        Unknown0EC->func_002758C0(Unknown140, static_cast<cFE3DWidget*>(node));
    }
    cFE3DThing* thing = Unknown14C;
    Unknown140 = static_cast<cFE3DWidget*>(node);
    if (thing) {
        thing->unknownSlot7();
        thing->unknownSlot3(1);
    }
    func_0026D8C8();
    Unknown140->unknownSlot29(1);
}
#endif

INCLUDE_ASM("fe/fe3dmenu", unknownSlot42__9cFE3DMenu);
#ifdef SKIP_ASM
void cFE3DMenu::unknownSlot42()
{
    cListNode* node;
    if (Unknown13C) {
        node = func_0026E538(Unknown140);
    } else {
        node = func_0026E5C8(Unknown140);
    }
    if (node == Unknown140) {
        if (D_00337C58->Unknown734) {
            D_00337C58->Unknown734->UnknownA4->func_00271478(Unknown110[0]);
        }
        return;
    }
    if (D_00337C58->Unknown734) {
        D_00337C58->Unknown734->UnknownA4->func_00271478(Unknown110[1]);
    }
    Unknown140->unknownSlot29(0);
    if (Unknown0EC) {
        Unknown0EC->func_002758C0(Unknown140, static_cast<cFE3DWidget*>(node));
    }
    cFE3DThing* thing = Unknown148;
    Unknown140 = static_cast<cFE3DWidget*>(node);
    if (thing) {
        thing->unknownSlot7();
        thing->unknownSlot3(1);
    }
    func_0026D8C8();
    Unknown140->unknownSlot29(1);
}
#endif

INCLUDE_ASM("fe/fe3dmenu", unknownSlot5__9cFE3DMenu);
#ifdef SKIP_ASM
void cFE3DMenu::unknownSlot5()
{
    cListFE3DSetActiveDefaultStartDataOp op;
    List.traverseFlat(&op);
    cFE3DWidget::unknownSlot5();
    if (Unknown148) {
        Unknown148->unknownSlot5();
    }
    if (Unknown14C) {
        Unknown14C->unknownSlot5();
    }
}
#endif

INCLUDE_ASM("fe/fe3dmenu", unknownSlot7__9cFE3DMenu);
#ifdef SKIP_ASM
void cFE3DMenu::unknownSlot7()
{
    cListFE3DResetActivityOp op;
    List.traverseFlat(&op);
    cFE3DWidget::unknownSlot7();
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

INCLUDE_ASM("fe/fe3dmenu", unknownSlot11__9cFE3DMenu);
#ifdef SKIP_ASM
void cFE3DMenu::unknownSlot11()
{
    if (Unknown14) {
        cPS2GraphicsMan* graphics = D_00337C58->Unknown724;
        int layer = graphics->func_001E9448();
        graphics->func_001E9458(layer + Unknown70);
        cListFE3DRenderTextOp op;
        List.traverseFlat(&op);
        if (Unknown0A0) {
            if (Unknown148) {
                Unknown148->unknownSlot11();
            }
            if (Unknown14C) {
                Unknown14C->unknownSlot11();
            }
        }
        graphics->func_001E9458(layer);
    }
}
#endif

INCLUDE_ASM("fe/fe3dmenu", unknownSlot12__9cFE3DMenu);
#ifdef SKIP_ASM
void cFE3DMenu::unknownSlot12()
{
    cListFE3DUpdateOp op;
    List.traverseFlat(&op);
    if (Unknown10) {
        unknownSlot8();
    }
    if (Unknown148) {
        Unknown148->unknownSlot12();
    }
    if (Unknown14C) {
        Unknown14C->unknownSlot12();
    }
}
#endif

INCLUDE_ASM("fe/fe3dmenu", unknownSlot36__9cFE3DMenuP8t4VectorT1);
#ifdef SKIP_ASM
// 99.6%, see doc/problematic_functions.md
void cFE3DMenu::unknownSlot36(t4Vector* min, t4Vector* max)
{
    cListNode* node = List.first();
    *min = t4Vector(99999.0f, 99999.0f, 99999.0f, 99999.0f);
    *max = t4Vector(-99999.0f, -99999.0f, -99999.0f, -99999.0f);
    while (!node->isSentinel()) {
        cFE3DWidget* widget = static_cast<cFE3DWidget*>(node);
        if (widget->Unknown14) {
            t4Vector low;
            t4Vector high;
            widget->unknownSlot36(&low, &high);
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
        static_cast<cFE3DWidget*>(Unknown148)->unknownSlot36(&low, &high);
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
        static_cast<cFE3DWidget*>(Unknown14C)->unknownSlot36(&low, &high);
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
        unknownSlot36(&min, &max);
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

INCLUDE_ASM("fe/fe3dmenu", _GLOBAL_$I$_$_9cFE3DMenu);

INCLUDE_ASM("fe/fe3dmenu", onListNode__22cListFE3DWMenuFormatOpP9cListNode);

INCLUDE_RODATA("fe/fe3dmenu", _vt$22cListFE3DWMenuFormatOp);

INCLUDE_RODATA("fe/fe3dmenu", _vt$9cFE3DMenu);

INCLUDE_RODATA("fe/fe3dmenu", _vt$36cListFE3DSetActiveDefaultStartDataOp);

INCLUDE_ASM("fe/fe3dmenu", __tf22cListFE3DWMenuFormatOp);

INCLUDE_ASM("fe/fe3dmenu", _$_22cListFE3DWMenuFormatOp);

INCLUDE_ASM("fe/fe3dmenu", unknownSlot18__9cFE3DMenu);

INCLUDE_ASM("fe/fe3dmenu", unknownSlot29__9cFE3DMenui);

INCLUDE_ASM("fe/fe3dmenu", unknownSlot13__9cFE3DMenuRC8t4Vector);

INCLUDE_ASM("fe/fe3dmenu", func_0026F678__9cFE3DMenui);

INCLUDE_ASM("fe/fe3dmenu", func_0026F680__9cFE3DMenu);

INCLUDE_ASM("fe/fe3dmenu", func_0026F688__9cFE3DMenuRC8t4Vector);
#ifdef SKIP_ASM
void cFE3DMenu::func_0026F688(const t4Vector& value)
{
    Unknown170 = value;
}
#endif

INCLUDE_ASM("fe/fe3dmenu", func_0026F698__9cFE3DMenuff);
#ifdef SKIP_ASM
void cFE3DMenu::func_0026F698(float x, float y)
{
    func_0026F688(t4Vector(x, y, 0.0f, 0.0f));
}
#endif

INCLUDE_ASM("fe/fe3dmenu", func_0026F6C8__9cFE3DMenuP8t4Vector);

INCLUDE_ASM("fe/fe3dmenu", func_0026F6D8__9cFE3DMenu);

INCLUDE_ASM("fe/fe3dmenu", func_0026F6E0__9cFE3DMenui);

INCLUDE_ASM("fe/fe3dmenu", func_0026F6E8__9cFE3DMenu);

INCLUDE_ASM("fe/fe3dmenu", func_0026F6F0__9cFE3DMenuf);

INCLUDE_ASM("fe/fe3dmenu", func_0026F6F8__9cFE3DMenu);

INCLUDE_ASM("fe/fe3dmenu", func_0026F700__9cFE3DMenui);

INCLUDE_ASM("fe/fe3dmenu", func_0026F708__9cFE3DMenu);

INCLUDE_ASM("fe/fe3dmenu", func_0026F710__9cFE3DMenu);

INCLUDE_ASM("fe/fe3dmenu", func_0026F720__9cFE3DMenu);

INCLUDE_ASM("fe/fe3dmenu", func_0026F730__9cFE3DMenu);

INCLUDE_ASM("fe/fe3dmenu", func_0026F740__9cFE3DMenu);

INCLUDE_ASM("fe/fe3dmenu", func_0026F750__9cFE3DMenu);

INCLUDE_ASM("fe/fe3dmenu", func_0026F760__9cFE3DMenu);

INCLUDE_ASM("fe/fe3dmenu", func_0026F770__9cFE3DMenu);

INCLUDE_ASM("fe/fe3dmenu", func_0026F780__9cFE3DMenui);

INCLUDE_ASM("fe/fe3dmenu", func_0026F788__9cFE3DMenu);

INCLUDE_ASM("fe/fe3dmenu", func_0026F790__9cFE3DMenu);

INCLUDE_ASM("fe/fe3dmenu", func_0026F7A0__9cFE3DMenu);

INCLUDE_ASM("fe/fe3dmenu", func_0026F7B0__9cFE3DMenui);

INCLUDE_ASM("fe/fe3dmenu", func_0026F7B8__9cFE3DMenu);

INCLUDE_ASM("fe/fe3dmenu", func_0026F7C0__9cFE3DMenu);

INCLUDE_ASM("fe/fe3dmenu", func_0026F830__9cFE3DMenui);

INCLUDE_ASM("fe/fe3dmenu", func_0026F8A8__9cFE3DMenuP10cFE3DThing);

INCLUDE_ASM("fe/fe3dmenu", func_0026F8B0__9cFE3DMenu);

INCLUDE_ASM("fe/fe3dmenu", func_0026F8B8__9cFE3DMenuP10cFE3DThing);

INCLUDE_ASM("fe/fe3dmenu", func_0026F8C0__9cFE3DMenu);

INCLUDE_ASM("fe/fe3dmenu", func_0026F8C8__9cFE3DMenui);

INCLUDE_ASM("fe/fe3dmenu", func_0026F8D0__9cFE3DMenu);

INCLUDE_ASM("fe/fe3dmenu", unknownSlot43__9cFE3DMenui);

INCLUDE_ASM("fe/fe3dmenu", func_0026F958__9cFE3DMenu);

INCLUDE_ASM("fe/fe3dmenu", func_0026F960__9cFE3DMenui);

INCLUDE_ASM("fe/fe3dmenu", func_0026F968__9cFE3DMenu);

INCLUDE_ASM("fe/fe3dmenu", func_0026F970__9cFE3DMenui);

INCLUDE_ASM("fe/fe3dmenu", func_0026F990__9cFE3DMenui);

INCLUDE_ASM("fe/fe3dmenu", func_0026F9B0__9cFE3DMenuic);

INCLUDE_ASM("fe/fe3dmenu", func_0026F9C0__9cFE3DMenui);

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
#ifdef SKIP_ASM
// Gives a block back to the game's pool when it lies inside it, otherwise to REAL (a copy of operator delete).
void func_0026FD88(void* block)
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

INCLUDE_ASM("fe/fe3dmenu", func_0026FDC8);

INCLUDE_ASM("fe/fe3dmenu", func_0026FE00);
