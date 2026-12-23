#include "common.h"
#ifdef SKIP_ASM
#pragma implementation "tu_002B51D8.h"
#include "_Unknown/tu_002B51D8.h"
#include "bx/appman.h"
#include "fe/fe3dwidgets.h"
#include "realmem.h"
#include "render/ps2graphicsman.h"
// These two add the static initialiser retail has.
#include "ui/overlaydefaults.h"
#include "ui/overlaycolours.h"
#include "ui/uilistops.h"
#endif

INCLUDE_ASM("_Unknown/tu_002B51D8", unknownSlot44__10cFE3DWList);
#ifdef SKIP_ASM
// Makes the two arrow icons.
void cFE3DWList::unknownSlot44()
{
    Unknown190 = 2;
    Unknown13C = 0;
    Unknown15C = 15.0f;
    cFE3DIcon* icon = new ("f3icon", 0) cFE3DIcon(Unknown0EC, this);
    icon->func_002ADF18();
    icon->Unknown70 = 1;
    Unknown148 = icon;
    icon = new ("f3icon", 0) cFE3DIcon(Unknown0EC, this);
    icon->func_002ADF30();
    icon->Unknown70 = 1;
    Unknown14C = icon;
    Unknown154 = 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_002B51D8", func_002B5668__10cFE3DWListP11cFE3DWidgetT1i);
#ifdef SKIP_ASM
// Descriptive name: whether Unknown150 is 1. In line: retail's code has the form of cFE3DMenu's method at 0x0026F790 (the
// same test of its own member at 0x150) where that one is in line in func_0026E150.
static inline bool isColumn(const cFE3DWList& list) { return list.Unknown150 == 1; }

// Moves the list to a new selection.
void cFE3DWList::func_002B5668(cFE3DWidget* previous, cFE3DWidget* current, int direction)
{
    switch (Unknown190) {
    case 2: {
        t4Vector position = Unknown80;
        t4Vector size;
        current->unknownSlot37(&size);
        if (Unknown170.Vector.X != 0) {
            if (Unknown150 == 0) {
                if (Unknown154 & 1) {
                    position.Vector.X += Unknown170.Vector.X - size.Vector.X;
                } else if (!(Unknown154 & 3)) {
                    position.Vector.X += (Unknown170.Vector.X - size.Vector.X) * 0.5f;
                }
            } else {
                position.Vector.X += (Unknown170.Vector.X - size.Vector.X) * 0.5f;
            }
        }
        if (Unknown170.Vector.Y != 0) {
            if (isColumn(*this)) {
                if ((Unknown154 >> 3) & 1) {
                    position.Vector.Y += Unknown170.Vector.Y - size.Vector.Y;
                } else if (!(Unknown154 & 0xC)) {
                    position.Vector.Y += (Unknown170.Vector.Y - size.Vector.Y) * 0.5f;
                }
            } else {
                position.Vector.Y += (Unknown170.Vector.Y - size.Vector.Y) * 0.5f;
            }
        }
        t4Vector offset = position - current->Unknown80;
        offset.Vector.W = 1.0f;
        current->unknownSlot13(offset);
        break;
    }
    case 1:
        break;
    case 3: {
        t4Vector offset = func_002B5958();
        Unknown194->unknownSlot13(offset);
        break;
    }
    case 4: {
        cListNode* first;
        cListNode* last;
        if ((direction == 1 && !Unknown13C) || (direction == -1 && Unknown13C)) {
            first = func_0026E538(Unknown198);
            last = func_0026E538(Unknown19C);
            if (last != Unknown19C) {
                func_0026DF58(static_cast<cFE3DWidget*>(Unknown19C), static_cast<cFE3DWidget*>(last));
            }
        } else {
            first = func_0026E5C8(Unknown198);
            last = func_0026E5C8(Unknown19C);
            if (first != Unknown198) {
                func_0026DD60(static_cast<cFE3DWidget*>(Unknown198), static_cast<cFE3DWidget*>(first));
            }
        }
        Unknown198 = first;
        Unknown19C = last;
        t4Vector offset = -1.0f * func_002B5958();
        cListFE3DOffsetOp op;
        op.Offset = offset;
        List.traverseFlat(&op);
        break;
    }
    default:
        return;
    }
    func_0026D8C8();
}
#endif

INCLUDE_ASM("_Unknown/tu_002B51D8", func_002B5958__10cFE3DWList);
#ifdef SKIP_ASM
// How far the widget at Unknown194 is from being centred on the selected entry.
t4Vector cFE3DWList::func_002B5958()
{
    cFE3DWidget* widget = Unknown140;
    t4Vector size;
    t4Vector other;
    Unknown194->unknownSlot37(&size);
    widget->unknownSlot37(&other);
    size -= other;
    size *= 0.5f;
    t4Vector result = widget->Unknown80 - Unknown194->Unknown80 - size;
    return result;
}
#endif

INCLUDE_ASM("_Unknown/tu_002B51D8", unknownSlot12__10cFE3DWList);
#ifdef SKIP_ASM
void cFE3DWList::unknownSlot12()
{
    cFE3DMenu::unknownSlot12();
    if (Unknown194) {
        Unknown194->unknownSlot12();
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_002B51D8", unknownSlot10__10cFE3DWListi);
#ifdef SKIP_ASM
void cFE3DWList::unknownSlot10(int value)
{
    if (Unknown14) {
        return;
    }
    cPS2GraphicsMan* graphics = D_00337C58->Unknown724;
    int saved = graphics->func_001E9448();
    graphics->func_001E9458(saved + Unknown70);
    switch (Unknown190) {
    case 1:
        break;
    case 2:
        if (Unknown140) {
            Unknown140->unknownSlot10(value);
        }
        if (Unknown0A0) {
            if (Unknown148) {
                Unknown148->unknownSlot10(value);
            }
            if (Unknown14C) {
                Unknown14C->unknownSlot10(value);
            }
        }
        break;
    case 4: {
        cListNode* node = Unknown198;
        for (int i = 0; i < Unknown1A0; i++) {
            static_cast<cFE3DThing*>(node)->unknownSlot10(value);
            node = func_0026E538(node);
        }
        if (Unknown0A0) {
            if (Unknown148) {
                Unknown148->unknownSlot10(value);
            }
            if (Unknown14C) {
                Unknown14C->unknownSlot10(value);
            }
        }
        break;
    }
    default:
        graphics->func_001E9458(saved);
        graphics->func_001E9458(saved + Unknown70);
        break;
    }
    if (Unknown0A0) {
        if (Unknown194) {
            Unknown194->unknownSlot10(value);
        }
    }
    graphics->func_001E9458(saved);
}
#endif

INCLUDE_ASM("_Unknown/tu_002B51D8", unknownSlot11__10cFE3DWList);
#ifdef SKIP_ASM
void cFE3DWList::unknownSlot11()
{
    if (!Unknown14) {
        return;
    }
    cPS2GraphicsMan* graphics = D_00337C58->Unknown724;
    int saved = graphics->func_001E9448();
    graphics->func_001E9458(saved + Unknown70);
    if (Unknown190 == 2) {
        if (Unknown140) {
            Unknown140->unknownSlot11();
        }
        if (Unknown0A0) {
            if (Unknown148) {
                Unknown148->unknownSlot11();
            }
            if (Unknown14C) {
                Unknown14C->unknownSlot11();
            }
        }
    } else if (Unknown190 == 4) {
        cListNode* node = Unknown198;
        for (int i = 0; i < Unknown1A0; i++) {
            static_cast<cFE3DThing*>(node)->unknownSlot11();
            node = func_0026E538(node);
        }
        if (Unknown0A0) {
            if (Unknown148) {
                Unknown148->unknownSlot11();
            }
            if (Unknown14C) {
                Unknown14C->unknownSlot11();
            }
        }
    } else {
        graphics->func_001E9458(saved);
        cFE3DMenu::unknownSlot11();
    }
    if (Unknown0A0) {
        if (Unknown194) {
            Unknown194->unknownSlot11();
        }
    }
    graphics->func_001E9458(saved);
}
#endif

INCLUDE_ASM("_Unknown/tu_002B51D8", unknownSlot41__10cFE3DWList);
#ifdef SKIP_ASM
void cFE3DWList::unknownSlot41()
{
    cFE3DWidget* previous = Unknown140;
    cFE3DMenu::unknownSlot41();
    if (previous != Unknown140) {
        func_002B5668(previous, Unknown140, 1);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_002B51D8", unknownSlot42__10cFE3DWList);
#ifdef SKIP_ASM
void cFE3DWList::unknownSlot42()
{
    cFE3DWidget* previous = Unknown140;
    cFE3DMenu::unknownSlot42();
    if (previous != Unknown140) {
        func_002B5668(previous, Unknown140, -1);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_002B51D8", unknownSlot39__10cFE3DWList);
#ifdef SKIP_ASM
// Lays the entries out; a type 4 list first turns so that its selection sits in the middle.
void cFE3DWList::unknownSlot39()
{
    switch (Unknown190) {
    case 4: {
        if (Unknown1A0 <= 0) {
            Unknown1A0 = List.size();
        }
        if (Unknown1A0 > List.size()) {
            Unknown1A0 = List.size();
        }
        int half = Unknown1A0 / 2;
        int last = half - 1;
        Unknown140 = static_cast<cFE3DWidget*>(List.first());
        for (int i = 0; i <= last; i++) {
            cListNode* node = List.last();
            node->removeFromList();
            List.addToFront(node);
        }
        Unknown198 = List.first();
        Unknown19C = List.getByIndex(Unknown1A0 - 1);
        cFE3DMenu::unknownSlot39();
        for (int i = 0; i <= last; i++) {
            cListNode* node = List.first();
            node->removeFromList();
            List.addToEnd(node);
        }
        func_0026D8C8();
        break;
    }
    case 2: {
        cFE3DWidget* widget = Unknown140;
        cFE3DMenu::unknownSlot39();
        if (widget) {
            unknownSlot43(widget->func_002ABEC0());
        }
        break;
    }
    default:
        cFE3DMenu::unknownSlot39();
        break;
    }
    if (Unknown194 && Unknown140) {
        Unknown194->unknownSlot13(func_002B5958());
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_002B51D8", unknownSlot36__10cFE3DWListP8t4VectorT1);
#ifdef SKIP_ASM
void cFE3DWList::unknownSlot36(t4Vector* min, t4Vector* max)
{
    cFE3DMenu::unknownSlot36(min, max);
    if (Unknown194) {
        t4Vector otherMin;
        t4Vector otherMax;
        Unknown194->unknownSlot36(&otherMin, &otherMax);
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
    switch (Unknown190) {
    case 2: {
        cFE3DWidget* widget = Unknown140;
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
        if (Unknown150 == 0) {
            out->y() = Unknown170.Vector.Y;
        } else {
            out->x() = Unknown170.Vector.X;
        }
        cListNode* node = Unknown198;
        for (int i = 0; i < Unknown1A0; i++) {
            cFE3DWidget* widget = static_cast<cFE3DWidget*>(node);
            if (widget->Unknown14) {
                t4Vector size;
                widget->unknownSlot37(&size);
                if (Unknown150 == 0) {
                    if (Unknown170.Vector.X != 0) {
                        out->x() += Unknown170.Vector.X + Unknown15C;
                    } else {
                        out->x() += size.Vector.X + Unknown15C;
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
                        out->y() += limit.Vector.Y + Unknown15C;
                    } else {
                        out->y() += size.Vector.Y + Unknown15C;
                    }
                }
            } else {
                i--;
            }
            node = func_0026E538(node);
            if (node == Unknown198) {
                break;
            }
        }
        if (Unknown150 == 0) {
            out->x() -= Unknown15C;
        } else {
            out->y() -= Unknown15C;
        }
        break;
    }
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_002B51D8", _GLOBAL_$I$unknownSlot44__10cFE3DWList);

INCLUDE_ASM("_Unknown/tu_002B51D8", unknownSlot17__10cFE3DWList);
#ifdef SKIP_ASM
int cFE3DWList::unknownSlot17()
{
    return 1;
}
#endif

INCLUDE_ASM("_Unknown/tu_002B51D8", unknownSlot43__10cFE3DWListi);
#ifdef SKIP_ASM
void cFE3DWList::unknownSlot43(int index)
{
    cList& entries = List;
    cFE3DWidget* previous = Unknown140;
    cFE3DWidget* widget = static_cast<cFE3DWidget*>(entries.getByIndex(index));
    if (widget) {
        if (Unknown140) {
            Unknown140->unknownSlot29(0);
        }
        if (Unknown0A0) {
            widget->unknownSlot29(1);
        }
        Unknown140 = widget;
    }
    if (Unknown190 == 2) {
        func_002B5668(static_cast<cFE3DWidget*>(entries.first()), Unknown140, 1);
    } else if (Unknown190 != 1 && Unknown140 != previous) {
        func_002B5668(previous, Unknown140, 1);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_002B51D8", destroyListNode__10cFE3DWList);
#ifdef SKIP_ASM
void cFE3DWList::destroyListNode()
{
    if (Unknown194) {
        delete Unknown194;
    }
    Unknown194 = 0;
    cFE3DMenu::destroyListNode();
    Unknown1A0 = 0;
    Unknown198 = 0;
    Unknown19C = 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_002B51D8", unknownSlot5__10cFE3DWList);
#ifdef SKIP_ASM
void cFE3DWList::unknownSlot5()
{
    cFE3DMenu::unknownSlot5();
    if (Unknown194) {
        Unknown194->unknownSlot5();
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_002B51D8", unknownSlot13__10cFE3DWListRC8t4Vector);
#ifdef SKIP_ASM
// Moves the list and everything in it.
void cFE3DWList::unknownSlot13(const t4Vector& value)
{
    {
        cListFE3DOffsetOp op;
        op.Offset = value;
        List.traverseFlat(&op);
        t4Vector offset = value;
        offset.Vector.W = 0;
        Unknown80 += offset;
        if (Unknown148) {
            Unknown148->unknownSlot13(value);
        }
        if (Unknown14C) {
            Unknown14C->unknownSlot13(value);
        }
    }
    if (Unknown194) {
        Unknown194->unknownSlot13(value);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_002B51D8", func_002B67F8__10cFE3DWList);
#ifdef SKIP_ASM
int cFE3DWList::func_002B67F8()
{
    return Unknown1A0;
}
#endif

INCLUDE_ASM("_Unknown/tu_002B51D8", func_002B6800__10cFE3DWListi);
#ifdef SKIP_ASM
void cFE3DWList::func_002B6800(int value)
{
    Unknown1A0 = value;
}
#endif

INCLUDE_ASM("_Unknown/tu_002B51D8", func_002B6808__10cFE3DWListP11cFE3DWidget);
#ifdef SKIP_ASM
void cFE3DWList::func_002B6808(cFE3DWidget* value)
{
    Unknown194 = value;
}
#endif

INCLUDE_ASM("_Unknown/tu_002B51D8", func_002B6810__10cFE3DWList);
#ifdef SKIP_ASM
cFE3DWidget* cFE3DWList::func_002B6810()
{
    return Unknown194;
}
#endif

INCLUDE_ASM("_Unknown/tu_002B51D8", func_002B6818__10cFE3DWListi);

INCLUDE_ASM("_Unknown/tu_002B51D8", func_002B6830__10cFE3DWList);
#ifdef SKIP_ASM
int cFE3DWList::func_002B6830()
{
    return Unknown190;
}
#endif

INCLUDE_ASM("_Unknown/tu_002B51D8", _$_10cFE3DWList);
#ifdef SKIP_ASM
cFE3DWList::~cFE3DWList()
{
    destroyListNode();
}
#endif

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
