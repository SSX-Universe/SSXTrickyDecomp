#ifndef FE_FE3DWIDGET_H
#define FE_FE3DWIDGET_H

#include "ui/uidef.h"

class tFE3DUnknown74;

// cFE3DWidget. Descriptive file name. The files that use a widget outside the front end (ui/overlayman has a progress bar)
// include it without the list operators of ui/uilistops.h and fe/fe3dwgroup.h: retail has no names of those in their .rodata.
// Inline functions have out-of-line copies in _Unknown/tu_002AD250 (#pragma implementation in the .cpp).
#pragma interface

class cFE3DState;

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
    virtual int unknownSlot28(const tFE3DUnknown74* message);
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

#endif /* FE_FE3DWIDGET_H */
