#ifndef FE_FE3DSTATE_H
#define FE_FE3DSTATE_H

#include "ui/uidef.h"

// The front end's 3D classes: the state base class every menu screen derives from, and the widget classes the
// screens build. There is no counterpart in SSX 3 (its front end is the 2D cUIState/cFEState set), so the member
// and virtual names are placeholders; the class names, bases and slot counts come from the RTTI.

// Base of the widgets. The slot numbers follow doc/evidence/vtables_ntsc.tsv: slots 0-27 are cFE3DThing's,
// 28-39 are the widget's. Only the signatures the decompiled code shows are known; the rest are guesses.
// Size is 0x110 or less (cFE3DWGroup's list sits at 0x110).
class cFE3DWidget : public cFE3DThing {
public:
    virtual ~cFE3DWidget();
    virtual void unknownSlot5();
    virtual void unknownSlot7();
    virtual void unknownSlot28();
    virtual void unknownSlot29(int value);
    virtual void unknownSlot30();
    virtual void unknownSlot31();
    virtual void unknownSlot32();
    virtual void unknownSlot33();
    virtual void unknownSlot34();
    virtual void unknownSlot35();
    virtual void unknownSlot36();
    virtual void unknownSlot37(t4Vector* out);
    virtual void unknownSlot38(const t4Vector& value);
    virtual void unknownSlot39();

    /* 0xA0 */ int Unknown0A0;
    /* 0xA4 */ int Unknown0A4;
    /* 0xA8 */ char Unknown0A8[0x58];
    /* 0x100 */ t4Vector Unknown100; // size of the widget (slot 37 returns it, slot 38 sets it)
};

// A widget that holds a list of widgets (the retail class has 40 slots). Size 0x134.
class cFE3DWGroup : public cFE3DWidget {
public:
    /* 0x110 */ cList List;
};

// A widget that holds one entry of a menu (40 slots, no members of its own known).
class cFE3DWEntry : public cFE3DWidget {
public:
    virtual ~cFE3DWEntry();
};

// An entry with text (42 slots).
class cFE3DWTextEntry : public cFE3DWEntry {
public:
    virtual ~cFE3DWTextEntry();
    virtual int func_00275DC0();
    virtual int func_00275DB8();
};

// A text entry with an icon (43 slots).
class cFE3DTextIcon : public cFE3DWTextEntry {
public:
    virtual ~cFE3DTextIcon();
    virtual int unknownSlot19();
    virtual int unknownSlot22();
    virtual int func_00275DC0();
    virtual int func_00275D38();
};

// Base of the menu screens (27 slots; cListNode's two are 1 and 2). Size 0x54. Allocated children are
// cFE3DWidget-derived and the group at 0x34 holds the 3D things the screen shows.
class cFE3DState : public cListNode {
public:
    cFE3DState();
    virtual ~cFE3DState();
    virtual void func_002747B0();
    virtual void func_00274878();
    virtual void func_002749F0();
    virtual void func_002764A8();
    virtual void func_00274B48();
    virtual void func_00274BE0();
    virtual void func_00274C78();
    virtual cFE3DState* func_002764A0();
    virtual void func_00276460();
    virtual void func_002717E8();
    virtual int func_00276430();
    virtual void func_00274DF0(cFE3DState* other);
    virtual void func_00274EC0(cFE3DState* other);
    virtual void func_00274F18();
    virtual void func_00275148();
    virtual void func_00276428();
    virtual void func_00276420();
    virtual void func_00276418();
    virtual void func_00275888(const int* message);
    virtual void func_002758C0(cFE3DWidget* previous, cFE3DWidget* next);
    virtual void func_002763B0();
    virtual void func_002763A8();
    virtual void func_002763A0();
    virtual void func_002759A0(const int* message);

    void func_00275468(cFE3DWidget* widget);
    cListNode* func_00271848(int id);
    int func_00271868(char bit);
    void func_00271888(char bit);
    void func_002718C0(char bit);
    void func_002763B8(int value);
    int func_002763C0();
    cFE3DWidget* func_002763C8();
    cFE3DWidget* func_002763D0();
    cFE3DWidget* func_002763D8();
    cFE3DWidget* func_002763E0();
    cFE3DGroup* func_002763E8();
    cFE3DWidget* func_00276400();
    char func_00276408();
    void func_00276410(char value);
    void func_00276438();
    char func_00276440();
    void func_00276448(char value);
    char func_00276450();
    void func_00276458(char value);
    int func_00276468();
    void func_00276470(int value);
    void func_00276478(int value);
    void func_00276480(int value);
    int func_00276488();
    void func_00276490(int value);
    void func_00276498(int value);

    /* 0x10 */ int Unknown10;
    /* 0x14 */ cFE3DState* Unknown14;
    /* 0x18 */ int Unknown18;
    /* 0x1C */ int Unknown1C;
    /* 0x20 */ int Unknown20;
    /* 0x24 */ int Unknown24;
    /* 0x28 */ int Unknown28;
    /* 0x2C */ char Unknown2C;
    /* 0x2D */ char Unknown2D;
    /* 0x2E */ char Unknown2E;
    /* 0x30 */ cFE3DWidget* Unknown30;
    /* 0x34 */ cFE3DGroup* Unknown34;
    /* 0x38 */ cFE3DWidget* Unknown38;
    /* 0x3C */ cFE3DWidget* Unknown3C;
    /* 0x40 */ cFE3DWidget* Unknown40;
    /* 0x44 */ cFE3DWidget* Unknown44;
    /* 0x48 */ cFE3DWidget* Unknown48; // holds a cList of children at 0x118 (a menu)
    /* 0x4C */ int Unknown4C;
    /* 0x50 */ int Unknown50;
};

#endif /* FE_FE3DSTATE_H */
