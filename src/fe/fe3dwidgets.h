#ifndef FE_FE3DWIDGETS_H
#define FE_FE3DWIDGETS_H

#include "fe/fe3dstate.h"

// Inline functions have out-of-line copies in _Unknown/tu_002ADCE8 (#pragma implementation in the .cpp).
#pragma interface

// The front end's widget classes. The class names, bases and 40-slot vtables come from the RTTI; none of the
// widgets' own members is named anywhere, so the members and the accessors are placeholders named after their
// offsets or addresses. Every virtual a widget overrides takes the base slot's name (cFE3DWidget's).

// A widget that scrolls a line of text (what the list shows). A list of slot numbers sits at 0x110 and the
// number of slots in use at 0x1B0. Size at least 0x1BC.
class cFE3DScrollingText : public cFE3DWidget {
public:
    virtual ~cFE3DScrollingText();
    virtual void unknownSlot11();
    virtual void unknownSlot12();
    virtual int unknownSlot28(const int* message);
    virtual void unknownSlot37(t4Vector* out);
    virtual void unknownSlot38(const t4Vector& value);
    virtual void unknownSlot39();

    void func_002B26B0(int value) { Unknown1B8 = value; }
    void func_002B26B8(int value) { Unknown1B4 = value; }
    int func_002B26C0() { return Unknown1B4; }
    void func_002B26D8(float value) { Unknown1AC = value; }
    float func_002B26E0() { return Unknown1AC; }
    float func_002B26E8() { return Unknown1A8; }
    void func_002B26F0(int value) { Unknown1A0 = value; }
    int func_002B26F8() { return Unknown1A0; }
    void func_002B2700(int value) { Unknown19C = value; }
    int func_002B2708() { return Unknown19C; }
    void func_002B2710(int value) { Unknown198 = value; }
    int func_002B2718() { return Unknown198; }
    int func_002B2720() { return Unknown194; }
    void func_002B2728(int value) { Unknown190 = value; }
    int func_002B2730() { return Unknown190; }
    void func_002B2738(float value) { Unknown18C = value; }
    float func_002B2740() { return Unknown18C; }
    void* func_002B2748() { return Unknown188; }

    /* 0x110 */ int Unknown110[30];
    /* 0x188 */ void* Unknown188;
    /* 0x18C */ float Unknown18C;
    /* 0x190 */ int Unknown190;
    /* 0x194 */ int Unknown194;
    /* 0x198 */ int Unknown198;
    /* 0x19C */ int Unknown19C;
    /* 0x1A0 */ int Unknown1A0;
    /* 0x1A4 */ int Unknown1A4;
    /* 0x1A8 */ float Unknown1A8;
    /* 0x1AC */ float Unknown1AC;
    /* 0x1B0 */ int Unknown1B0;
    /* 0x1B4 */ int Unknown1B4;
    /* 0x1B8 */ int Unknown1B8;
};

// A widget that holds one child widget at 0x110 and a list at 0x114 (the list is destroyed with it). Size 0x138.
class cFE3DWListBox : public cFE3DWidget {
public:
    virtual ~cFE3DWListBox();
    virtual void destroyListNode();
    virtual void unknownSlot11();
    virtual int unknownSlot28(const int* message);
    virtual void unknownSlot37(t4Vector* out);

    cFE3DWidget* func_002B2CA8() { return Unknown110; }

    /* 0x110 */ cFE3DWidget* Unknown110;
    /* 0x114 */ cList Unknown114;
};

// A widget with an owned child widget at 0x11C and a name buffer at 0x120. Size at least 0x121.
class cFE3DWNameEntry : public cFE3DWidget {
public:
    virtual ~cFE3DWNameEntry();
    virtual void destroyListNode();
    virtual void unknownSlot11();
    virtual void unknownSlot12();
    virtual int unknownSlot26() { return 1; }
    virtual int unknownSlot28(const int* message);
    virtual void unknownSlot37(t4Vector* out);

    void func_002B2970(int index, char value) { Unknown120[index] = value; }
    char func_002B2980(int index) { return Unknown120[index]; }
    void func_002B2A08(cFE3DWidget* value) { Unknown11C = value; }
    void func_002B2A10(float value) { Unknown118 = value; }
    float func_002B2A18() { return Unknown118; }
    void func_002B2A20(int value) { Unknown114 = value; }
    int func_002B2A28() { return Unknown114; }

    /* 0x110 */ int Unknown110;
    /* 0x114 */ int Unknown114;
    /* 0x118 */ float Unknown118;
    /* 0x11C */ cFE3DWidget* Unknown11C;
    /* 0x120 */ char Unknown120[1];
};

// A widget that draws one icon. Size 0x118, padded to 0x120 by the 16-byte alignment of the base.
class cFE3DIcon : public cFE3DWidget {
public:
    virtual ~cFE3DIcon();
    virtual void unknownSlot11();
    virtual int unknownSlot19() { return 1; }

    void func_002B43F0(int value) { Unknown114 = value; }
    void func_002B43F8(int value) { Unknown110 = value; }
    int func_002B4400() { return Unknown110; }

    /* 0x110 */ int Unknown110;
    /* 0x114 */ int Unknown114;
};

// An icon repeated over an area; the two floats at 0x120 are the tile size. Size at least 0x128.
class cFE3DTiledIcon : public cFE3DIcon {
public:
    virtual ~cFE3DTiledIcon();
    virtual void unknownSlot11();
    virtual int unknownSlot20() { return 1; }

    void func_002B3F40(float x, float y)
    {
        Unknown120 = x;
        Unknown124 = y;
    }
    float func_002B3F50() { return Unknown124; }
    float func_002B3F58() { return Unknown120; }

    /* 0x120 */ float Unknown120;
    /* 0x124 */ float Unknown124;
};

#endif /* FE_FE3DWIDGETS_H */
