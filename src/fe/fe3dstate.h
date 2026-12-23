#ifndef FE_FE3DSTATE_H
#define FE_FE3DSTATE_H

#include "ui/uidef.h"
#include "ui/uilistops.h"

// Inline functions have out-of-line copies in _Unknown/tu_002AD250 (#pragma implementation in the .cpp).
#pragma interface

class cFont;
class cFE3DState;
class cFE3DMenu;
class cAIUnknown72C;
struct tRGB;

// Starts a fade of the screen to a colour (0x001FF648; the three floats are its times).
void func_001FF648(cAIUnknown72C* obj, const tRGB& colour, int value, float a, float b, float c);

// The message record the front end builds and hands to slot 28 of a widget (word 0 is the type, 0x3C a flag, 0x40 a value).
extern int D_00347E10[];

// The front end's 3D classes: the state base class every menu screen derives from, and the widget classes the
// screens build. There is no counterpart in SSX 3 (its front end is the 2D cUIState/cFEState set), so the member
// and virtual names are placeholders; the class names, bases and slot counts come from the RTTI.

// Base of the widgets. The slot numbers follow doc/evidence/vtables_ntsc.tsv: slots 0-27 are cFE3DThing's,
// 28-39 are the widget's. Only the signatures the decompiled code shows are known; the rest are guesses.
// Size is 0x110 or less (cFE3DWGroup's list sits at 0x110).
class cFE3DWidget : public cFE3DThing {
public:
    // Always inlined in retail. The widgets with a default constructor of their own pass no state.
    cFE3DWidget(cFE3DState* state = 0, cFE3DWidget* parent = 0)
        : Unknown0A0(0),
          Unknown0A4(0),
          Unknown0A8(1),
          Unknown0AC(1.0f, 0.953f, 0.729f, 0.106f),
          Unknown0BC(1.0f, 1.0f, 1.0f, 1.0f),
          Unknown0CC(1.0f, 0.5f, 0.5f, 0.5f),
          Unknown0DC(1.0f, 0.5f, 0.5f, 0.5f),
          Unknown0EC(state),
          Unknown0F0(parent),
          Unknown100(0.0f, 0.0f, 0.0f, 1.0f)
    {
        func_002AD988();
    }
    virtual ~cFE3DWidget();
    virtual void unknownSlot5();
    virtual void unknownSlot7();
    virtual void unknownSlot8();
    virtual int unknownSlot15();
    virtual int unknownSlot28(const int* message);
    virtual void unknownSlot29(int value)
    {
        Unknown0A0 = value;
        func_002AD988();
    }
    virtual void unknownSlot30(int value)
    {
        Unknown0A4 = value;
        func_002AD988();
    }
    virtual void unknownSlot31(int value)
    {
        Unknown0A8 = value;
        func_002AD988();
    }
    virtual void unknownSlot32(const tVec4F& value);
    virtual void unknownSlot33(const tVec4F& value);
    virtual void unknownSlot34(const tVec4F& value);
    virtual void unknownSlot35(const tVec4F& value);
    virtual void unknownSlot36(t4Vector* min, t4Vector* max);
    virtual void unknownSlot37(t4Vector* out);
    virtual void unknownSlot38(const t4Vector& value);
    virtual void unknownSlot39();

    // Sets the widget's colour from its active and selected flags (unless it is running its 5th transition).
    void func_002AD988()
    {
        if (Unknown10 && Unknown20 == 5) {
            return;
        }
        if (Unknown0A0) {
            if (Unknown0A8) {
                unknownSlot9(Unknown0AC);
            } else {
                unknownSlot9(Unknown0DC);
            }
        } else if (Unknown0A8) {
            unknownSlot9(Unknown0BC);
        } else {
            unknownSlot9(Unknown0CC);
        }
    }
    cFE3DState* func_002AD7E0();
    // Descriptive name: no symbol or out-of-line copy is known for it. c2PTrackLoad's slot 7 reads the bar's height
    // through the address of the size, which retail keeps on the stack from the constructor on: with this getter the
    // function matches, with the member or func_002B3990 it is at 95.9%.
    const t4Vector& getSize() const { return Unknown100; }
    void func_002AD7E8(float x, float y, float z, float w) { unknownSlot38(t4Vector(x, y, z, w)); }
    int func_002ADA38();
    int func_002ADA40();
    int func_002ADA48();
    cFE3DWidget* func_002ADA50();
    void func_002ADA58(int type, int value);

    /* 0xA0 */ int Unknown0A0;
    /* 0xA4 */ int Unknown0A4;
    /* 0xA8 */ int Unknown0A8;
    /* 0xAC */ tVec4F Unknown0AC;
    /* 0xBC */ tVec4F Unknown0BC;
    /* 0xCC */ tVec4F Unknown0CC;
    /* 0xDC */ tVec4F Unknown0DC;
    /* 0xEC */ cFE3DState* Unknown0EC;
    /* 0xF0 */ cFE3DWidget* Unknown0F0; // the widget it belongs to
    /* 0xF4 */ char Unknown0F4[0xC];
    /* 0x100 */ t4Vector Unknown100; // size of the widget (slot 37 returns it, slot 38 sets it)
};

// Operators the front end runs over its widgets. Each calls one virtual slot of the widget on every node.
class cListFE3DGetExtentOp : public cListOperator {
public:
    virtual void* onListNode(cListNode* pNode);

    /* 0x4 */ t4Vector* Unknown4; // lower corner of the extent so far
    /* 0x8 */ t4Vector* Unknown8; // upper corner
};

class cListFE3DOnInputOp : public cListOperator {
public:
    virtual void* onListNode(cListNode* pNode);

    /* 0x4 */ const int* Unknown4; // the message handed to slot 28
};

class cListFE3DFormatOp : public cListOperator {
public:
    virtual void* onListNode(cListNode* pNode);
};

class cListFE3DUpdateActivityOp : public cListOperator {
public:
    virtual void* onListNode(cListNode* pNode);
};

// A widget that holds a list of widgets (the retail class has 40 slots; the overrides below are the retail vtable's,
// at slots 0, 1, 6-8, 10-13, 21, 28, 36 and 39, out-of-line in _Unknown/tu_00268940 and copied in every unit that
// uses the class). Members end at 0x134, rounded to 0x140 for alignment.
class cFE3DWGroup : public cFE3DWidget {
public:
    // Always inlined in retail, like the base's.
    cFE3DWGroup(cFE3DState* state = 0, cFE3DWidget* parent = 0) : cFE3DWidget(state, parent) {}
    virtual ~cFE3DWGroup();
    virtual void destroyListNode();
    virtual void unknownSlot6();
    virtual void unknownSlot7();
    virtual void unknownSlot8();
    virtual void unknownSlot10(int value);
    virtual void unknownSlot11();
    virtual void unknownSlot12();
    virtual void unknownSlot13(const t4Vector& value);
    virtual int unknownSlot21();
    virtual int unknownSlot28(const int* message);
    virtual void unknownSlot36(t4Vector* min, t4Vector* max);
    virtual void unknownSlot39();

    void func_002762E0(cListNode* node) { List.addToEnd(node); }

    /* 0x110 */ cList List;
};

#include "fe/fe3dwentry.h"

// An entry with text (42 slots).
class cFE3DWTextEntry : public cFE3DWEntry {
public:
    cFE3DWTextEntry(cFE3DState* state, cFE3DWidget* parent, cFont* font);
    virtual ~cFE3DWTextEntry();
    virtual int func_00275DC0();
    virtual int func_00275DB8();
    void setText(const unsigned short* text);
    void setText(const char* text);
};

// A text entry with an icon (43 slots).
class cFE3DTextIcon : public cFE3DWTextEntry {
public:
    cFE3DTextIcon(cFE3DState* state, cFE3DWidget* parent, cFont* font);
    virtual ~cFE3DTextIcon();
    virtual int unknownSlot19();
    virtual int unknownSlot22();
    virtual int func_00275DC0();
    virtual int func_00275D38();
    void func_0028E020(int icon, float x, float y);
};

#include "fe/fe3dstatebase.h"

#endif /* FE_FE3DSTATE_H */
