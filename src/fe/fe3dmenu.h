#ifndef FE_FE3DMENU_H
#define FE_FE3DMENU_H

#pragma interface

#include "fe/fe3dstate.h"
#include "math/vector.h"
#include "ui/uilistops.h"

// Tests of a message's type (word 0).
int func_0026CE30(const int* message);
int func_0026CE58(const int* message);
int func_0026CE68(const int* message);
int func_0026CE78(const int* message);
int func_0026CE88(const int* message);
int func_0026CE98(const int* message);
int func_0026CEA8(const int* message);

// Descriptive name: places a thing at pos. A cFE3DThing method in all but name: it would sit beside func_002ACB20 in ui/uidef.h.
inline void placeThing(cFE3DThing* thing, const t4Vector& pos)
{
    t4Vector offset = pos - thing->Unknown80;
    offset[3] = 1.0f;
    thing->unknownSlot13(offset);
}

// An operator the menu runs over its entries.
class cListFE3DSetActiveDefaultStartDataOp : public cListOperator {
public:
    virtual void* onListNode(cListNode* pNode)
    {
        static_cast<cFE3DThing*>(pNode)->unknownSlot5();
        return 0;
    }
};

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
            placeThing(widget, position);
        }
        return 0;
    }

    /* 0x10 */ t4Vector Unknown10;
    /* 0x20 */ int Unknown20;
    /* 0x24 */ int Unknown24;
    /* 0x28 */ float Unknown28;
    /* 0x30 */ t4Vector Unknown30;
};

// The menu widget: a cFE3DWidget that holds a list of entries (cFE3DWidget-derived) and the selection among them.
// The class has 44 slots (the widget's 40 and four new ones); its only retail derived class is cFE3DWList. There is no
// counterpart in SSX 3, so member and virtual names are placeholders; the class name, base and slot count come from
// the RTTI. Size 0x184 or more.
class cFE3DMenu : public cFE3DWidget {
public:
    cFE3DMenu(cFE3DState* state, cFE3DWidget* parent, int unknown150, int unknown154, int unknown158);
    virtual ~cFE3DMenu() { destroyListNode(); }
    virtual void destroyListNode();
    virtual void unknownSlot5();
    virtual void unknownSlot7();
    virtual void unknownSlot11();
    virtual void unknownSlot12();
    virtual void unknownSlot13(const t4Vector& value)
    {
        cListFE3DOffsetOp op;
        op.Offset = value;
        List.traverseFlat(&op);
        t4Vector offset = value;
        offset.Vector.W = 0.0f;
        Unknown80 += offset;
        if (Unknown148) {
            Unknown148->unknownSlot13(value);
        }
        if (Unknown14C) {
            Unknown14C->unknownSlot13(value);
        }
    }
    virtual int unknownSlot18() { return 1; }
    virtual int unknownSlot28(const int* message);
    virtual void unknownSlot29(int value)
    {
        cFE3DWidget::unknownSlot29(value);
        if (Unknown140) {
            Unknown140->unknownSlot29(value);
            if (value) {
                Unknown0EC->func_002758C0(0, Unknown140);
            }
        }
        func_002AD988();
    }
    virtual void unknownSlot36(t4Vector* min, t4Vector* max);
    virtual void unknownSlot37(t4Vector* out);
    virtual void unknownSlot39();
    virtual void unknownSlot40(cListNode* pNode);
    virtual void unknownSlot41();
    virtual void unknownSlot42();
    virtual void unknownSlot43(int index)
    {
        cFE3DWidget* widget = static_cast<cFE3DWidget*>(List.getByIndex(index));
        if (widget) {
            if (Unknown140) {
                Unknown140->unknownSlot29(0);
            }
            if (Unknown0A0) {
                widget->unknownSlot29(1);
            }
            Unknown140 = widget;
        }
    }

    void func_0026D8C8(); // places the two arrows beside the selected entry
    void func_0026DD60(cFE3DWidget* entry, cFE3DWidget* other); // puts other before entry (above or left of it)
    void func_0026DF58(cFE3DWidget* entry, cFE3DWidget* other); // puts other after entry
    cListNode* func_0026E538(cListNode* pNode);
    cListNode* func_0026E5C8(cListNode* pNode);
    void func_0026F678(int value) { Unknown180 = value; }
    int func_0026F680() { return Unknown180; }
    void func_0026F688(const t4Vector& value);
    void func_0026F698(float x, float y);
    void func_0026F6C8(t4Vector* out) { *out = Unknown170; }
    t4Vector* func_0026F6D8() { return &Unknown170; }
    void func_0026F6E0(int value) { Unknown160 = value; }
    int func_0026F6E8() { return Unknown160; }
    void func_0026F6F0(float value) { Unknown15C = value; }
    float func_0026F6F8() { return Unknown15C; }
    void func_0026F700(int value) { Unknown158 = value; }
    int func_0026F708() { return Unknown158; }
    int func_0026F710() { return (Unknown154 & 0xC) == 0; }
    int func_0026F720() { return (Unknown154 >> 3) & 1; }
    int func_0026F730() { return (Unknown154 >> 2) & 1; }
    int func_0026F740() { return Unknown154 == 0; }
    int func_0026F750() { return (Unknown154 & 3) == 0; }
    int func_0026F760() { return (Unknown154 >> 1) & 1; }
    int func_0026F770() { return Unknown154 & 1; }
    void func_0026F780(int value) { Unknown154 = value; }
    int func_0026F788() { return Unknown154; }
    int func_0026F790() { return Unknown150 == 1; }
    int func_0026F7A0() { return Unknown150 == 0; }
    void func_0026F7B0(int value) { Unknown150 = value; }
    int func_0026F7B8() { return Unknown150; }
    void func_0026F7C0()
    {
        if (Unknown0A0) {
            if (Unknown148) {
                Unknown148->unknownSlot11();
            }
            if (Unknown14C) {
                Unknown14C->unknownSlot11();
            }
        }
    }
    void func_0026F830(int value)
    {
        if (Unknown0A0) {
            if (Unknown148) {
                Unknown148->unknownSlot10(value);
            }
            if (Unknown14C) {
                Unknown14C->unknownSlot10(value);
            }
        }
    }
    void func_0026F8A8(cFE3DThing* value) { Unknown14C = value; }
    cFE3DThing* func_0026F8B0() { return Unknown14C; }
    void func_0026F8B8(cFE3DThing* value) { Unknown148 = value; }
    cFE3DThing* func_0026F8C0() { return Unknown148; }
    void func_0026F8C8(int value) { Unknown144 = value; }
    int func_0026F8D0() { return Unknown144; }
    cFE3DWidget* func_0026F958() { return Unknown140; }
    void func_0026F960(int value) { Unknown13C = value; }
    int func_0026F968() { return Unknown13C; }
    cListNode* func_0026F970(int index) { return List.getByIndex(index); }
    cListNode* func_0026F990(int id) { return List.getByID(id); }
    void func_0026F9B0(int index, char value) { Unknown110[index] = value; }
    char func_0026F9C0(int index) { return Unknown110[index]; }

    /* 0x110 */ char Unknown110[8];
    /* 0x118 */ cList List;
    /* 0x13C */ int Unknown13C;
    /* 0x140 */ cFE3DWidget* Unknown140;
    /* 0x144 */ int Unknown144;
    /* 0x148 */ cFE3DThing* Unknown148;
    /* 0x14C */ cFE3DThing* Unknown14C;
    /* 0x150 */ int Unknown150;
    /* 0x154 */ int Unknown154;
    /* 0x158 */ int Unknown158;
    /* 0x15C */ float Unknown15C;
    /* 0x160 */ int Unknown160;
    /* 0x164 */ char Unknown164[0xC];
    /* 0x170 */ t4Vector Unknown170;
    /* 0x180 */ int Unknown180;
};

#endif /* FE_FE3DMENU_H */
