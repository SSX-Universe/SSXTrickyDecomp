#ifndef FE_FE3DSTATE_H
#define FE_FE3DSTATE_H

#include "ui/uidef.h"

// Inline functions have out-of-line copies in _Unknown/tu_002AD250 (#pragma implementation in the .cpp).
#pragma interface

class cFE3DState;
class cFE3DMenu;
class cAIUnknown72C;

// Starts a fade of the screen to a colour (0x001FF648; the three floats are its times).
void func_001FF648(cAIUnknown72C* obj, const t3Vector& colour, int value, float a, float b, float c);

// A record of the front end's texture table, 0x1C bytes (func_002759C8 returns one). The two floats are used as the
// size of the picture.
struct tFE3DTextureRecord {
    /* 0x00 */ int Unknown00;
    /* 0x04 */ float Width;
    /* 0x08 */ float Height;
    /* 0x0C */ char Unknown0C[0x10];
};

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
    virtual void unknownSlot36(t3Vector* min, t3Vector* max);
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
    void func_002AD7E8(float x, float y, float z, float w);
    int func_002ADA38();
    int func_002ADA40();
    int func_002ADA48();
    int func_002ADA50();
    void func_002ADA58(int type, int value);

    /* 0xA0 */ int Unknown0A0;
    /* 0xA4 */ int Unknown0A4;
    /* 0xA8 */ int Unknown0A8;
    /* 0xAC */ tVec4F Unknown0AC;
    /* 0xBC */ tVec4F Unknown0BC;
    /* 0xCC */ tVec4F Unknown0CC;
    /* 0xDC */ tVec4F Unknown0DC;
    /* 0xEC */ cFE3DState* Unknown0EC;
    /* 0xF0 */ int Unknown0F0;
    /* 0xF4 */ char Unknown0F4[0xC];
    /* 0x100 */ t4Vector Unknown100; // size of the widget (slot 37 returns it, slot 38 sets it)
};

// Operators the front end runs over its widgets. Each calls one virtual slot of the widget on every node.
class cListFE3DGetExtentOp : public cListOperator {
public:
    virtual void* onListNode(cListNode* pNode);

    /* 0x4 */ t3Vector* Unknown4; // lower corner of the extent so far
    /* 0x8 */ t3Vector* Unknown8; // upper corner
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
    virtual void unknownSlot36(t3Vector* min, t3Vector* max);
    virtual void unknownSlot39();

    /* 0x110 */ cList List;
};

// A widget that holds one entry of a menu (40 slots). The members and the accessors (defined in
// fe/fe3dwidgets) are placeholders: two flag words, at 0x11C and 0x130, are tested bit by bit.
class cFE3DWEntry : public cFE3DWidget {
public:
    virtual ~cFE3DWEntry();
    virtual void unknownSlot12();
    virtual int unknownSlot22();

    int func_002B3158();
    int func_002B3168();
    int func_002B3178();
    int func_002B3188();
    int func_002B3198();
    int func_002B31A8();
    int func_002B31B8();
    void func_002B31C8(int value);
    int func_002B31D0();
    void func_002B31D8(const t4Vector& value);
    t4Vector func_002B31E8();
    int func_002B31F8();
    int func_002B3208();
    int func_002B3218();
    int func_002B3228();
    int func_002B3238();
    int func_002B3248();
    int func_002B3258();
    void func_002B3268(int value);
    int func_002B3270();
    void func_002B3278(const t4Vector& value);
    t4Vector func_002B3288();
    void func_002B3298(float value);
    float func_002B32A0();
    void func_002B32A8(cFE3DWidget* value);
    cFE3DWidget* func_002B32F8();
    cFE3DWidget* func_002B3350();
    void func_002B3300(cFE3DWidget* value);

    /* 0x110 */ cFE3DWidget* Unknown110;
    /* 0x114 */ cFE3DWidget* Unknown114;
    /* 0x118 */ float Unknown118;
    /* 0x11C */ int Unknown11C;
    /* 0x120 */ t4Vector Unknown120;
    /* 0x130 */ int Unknown130;
    /* 0x140 */ t4Vector Unknown140;
};

// An entry with text (42 slots).
class cFE3DWTextEntry : public cFE3DWEntry {
public:
    virtual ~cFE3DWTextEntry();
    virtual void destroyListNode();
    virtual void unknownSlot3(int value);
    virtual void unknownSlot4(int value);
    virtual void unknownSlot9(const tVec4F& value);
    virtual int unknownSlot28(const int* message);
    virtual void unknownSlot29(int value);
    virtual void unknownSlot31(int value);
    virtual void unknownSlot32(const tVec4F& value);
    virtual void unknownSlot33(const tVec4F& value);
    virtual void unknownSlot34(const tVec4F& value);
    virtual void unknownSlot35(const tVec4F& value);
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
    virtual void func_00275888(cFE3DWidget* widget); // slots 21 and 26 take the widget that caused the event
    virtual void func_002758C0(cFE3DWidget* previous, cFE3DWidget* next);
    virtual void func_002763B0(const int* message);
    virtual void func_002763A8();
    virtual void func_002763A0();
    virtual void func_002759A0(cFE3DWidget* widget);

    void func_002718F0(int mask); // enables the menu entries whose ID bits are in the mask
    void func_00275468(cFE3DWidget* widget);
    int func_002754D8();
    void func_00275760(int id);
    void* func_002759C8(int index);
    cListNode* func_00271848(int id);
    int func_00271868(char bit);
    void func_00271888(char bit);
    void func_002718C0(char bit);
    void func_002763B8(int value);
    cFE3DWidget* func_002763C0();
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

    bool isUnknown10(int value) { return Unknown10 == value; }

    /* 0x10 */ int Unknown10; // what the screen is doing: 0 opening, 1 and 3 closing, 2 open, 4 waiting for the camera, 5 done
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
    /* 0x48 */ cFE3DMenu* Unknown48;
    /* 0x4C */ cFE3DWidget* Unknown4C;
    /* 0x50 */ int Unknown50;
};

// The stack of open screens (unnamed; cFE3D keeps it at 0xA8). A closed screen waits in the second list until the next
// update destroys it. Size 0x48.
class cFE3DUnknown2759F0 {
public:
    ~cFE3DUnknown2759F0();
    void func_00275A70();
    void func_00275AC8();
    void func_00275B10(cFE3DState* state); // opens a screen on top
    cFE3DState* func_00275B90(); // takes the top screen off
    void func_00275C10(); // closes the top screen
    void func_00275C60();

    /* 0x00 */ cList Unknown00;
    /* 0x24 */ cList Unknown24;
};

#endif /* FE_FE3DSTATE_H */
