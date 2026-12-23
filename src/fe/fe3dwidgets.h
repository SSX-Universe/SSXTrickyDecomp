#ifndef FE_FE3DWIDGETS_H
#define FE_FE3DWIDGETS_H

#include "fe/fe3dwidget.h"
#include "_Unknown/tu_00196128.h"
#include "render/font.h"
#include "render/bxps2tex.h"

// Inline functions have out-of-line copies in fe/fe3dwidgets (#pragma implementation in the .cpp).
#pragma interface

// The front end's widget classes. The class names, bases and 40-slot vtables come from the RTTI; none of the
// widgets' own members is named anywhere, so the members and the accessors are placeholders named after their
// offsets or addresses. Every virtual a widget overrides takes the base slot's name (cFE3DWidget's).

// A widget that scrolls a line of text (what the list shows). A list of slot numbers sits at 0x110 and the
// number of slots in use at 0x1B0. Size at least 0x1BC.
class cFE3DScrollingText : public cFE3DWidget {
public:
    cFE3DScrollingText(cFE3DState* state, cFE3DWidget* parent, cFont* font);
    cFE3DScrollingText() {}
    virtual ~cFE3DScrollingText();
    virtual void unknownSlot11();
    virtual void unknownSlot12();
    virtual int unknownSlot28(const int* message);
    virtual void unknownSlot37(t4Vector* out);
    virtual void unknownSlot38(const t4Vector& value);
    virtual void unknownSlot39();

    void func_002B1DA0(int value);
    void func_002B1DE8();
    void func_002B1E58();
    int func_002B1EA0();
    void func_002B1EE8();
    void func_002B1FA8();
    void func_002B1FF0(float value);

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
    cFont* func_002B2748() { return Unknown188; }

    /* 0x110 */ int Unknown110[30];
    /* 0x188 */ cFont* Unknown188;
    /* 0x18C */ float Unknown18C;
    /* 0x190 */ int Unknown190;
    /* 0x194 */ int Unknown194;
    /* 0x198 */ int Unknown198;
    /* 0x19C */ int Unknown19C;
    /* 0x1A0 */ int Unknown1A0;
    /* 0x1A4 */ float Unknown1A4;
    /* 0x1A8 */ float Unknown1A8;
    /* 0x1AC */ float Unknown1AC;
    /* 0x1B0 */ int Unknown1B0;
    /* 0x1B4 */ int Unknown1B4;
    /* 0x1B8 */ int Unknown1B8;
};

// A widget that holds one child widget at 0x110 and a list at 0x114 (the list is destroyed with it). Size 0x138.
class cFE3DWListBox : public cFE3DWidget {
public:
    cFE3DWListBox(cFE3DState* state, cFE3DWidget* parent)
        : cFE3DWidget(state, parent),
          Unknown110(0)
    {
    }
    cFE3DWListBox() {}
    virtual ~cFE3DWListBox();
    virtual void destroyListNode();
    virtual void unknownSlot11();
    virtual int unknownSlot28(const int* message);
    virtual void unknownSlot37(t4Vector* out);

    void func_002AFF90(cListNode* node);
    int func_002AFFD0();
    cFE3DWidget* func_002B2CA8() { return Unknown110; }

    /* 0x110 */ cFE3DWidget* Unknown110;
    /* 0x114 */ cList Unknown114;
};

// A widget with an owned child widget at 0x11C and a name buffer at 0x120. Size at least 0x123.
class cFE3DWNameEntry : public cFE3DWidget {
public:
    cFE3DWNameEntry();
    cFE3DWNameEntry(cFE3DState* state, cFE3DWidget* parent, int b)
        : cFE3DWidget(state, parent),
          Unknown110(0),
          Unknown114(b),
          Unknown118(1.0f),
          Unknown11C(0)
    {
    }
    virtual ~cFE3DWNameEntry();
    virtual void destroyListNode();
    virtual void unknownSlot11();
    virtual void unknownSlot12();
    virtual int unknownSlot26() { return 1; }
    virtual int unknownSlot28(const int* message);
    virtual void unknownSlot37(t4Vector* out);

    char func_002B0410();
    void func_002B0428(char value);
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
    /* 0x120 */ char Unknown120[3];
};

// A widget that draws a bar; four colours sit at 0x110-0x14F and the rest is a run of placeholder settings. Size at
// least 0x190.
class cFE3DProgressBar : public cFE3DWidget {
public:
    cFE3DProgressBar(cFE3DState* state, cFE3DWidget* parent)
        : cFE3DWidget(state, parent),
          Unknown110(1.0f, 1.0f, 1.0f, 0.0f),
          Unknown120(1.0f, 1.0f, 1.0f, 0.0f),
          Unknown130(1.0f, 0.2f, 0.2f, 0.2f),
          Unknown140(1.0f, 1.0f, 0.0f, 0.0f),
          Unknown150(100.0f),
          Unknown154(0.0f),
          Unknown158(-9999.0f),
          Unknown15C(-9999.0f),
          Unknown160(0.0f),
          Unknown164(1.0f),
          Unknown168(0),
          Unknown16C(-1),
          Unknown170(-1),
          Unknown174(-1),
          Unknown178(1.0f),
          Unknown17C(1.0f),
          Unknown180(1.0f),
          Unknown184(1.0f),
          Unknown188(0),
          Unknown18C(0)
    {
        func_002AD7E8(100.0f, 30.0f, 0.0f, 0.0f);
    }
    cFE3DProgressBar() {}
    virtual ~cFE3DProgressBar();
    virtual void destroyListNode();
    virtual void unknownSlot11();
    virtual int unknownSlot23();
    virtual int unknownSlot28(const int* message);
    virtual void unknownSlot39();

    void func_002AE3C0();
    float func_002AE760();
    float func_002AE7F0();
    void func_002B37E8(float x, float y)
    {
        Unknown180 = x;
        Unknown184 = y;
    }
    void func_002B37F8(float x, float y)
    {
        Unknown178 = x;
        Unknown17C = y;
    }
    void func_002B3808(int value) { Unknown174 = value; }
    void func_002B3810(int value) { Unknown170 = value; }
    void func_002B3818(int value) { Unknown16C = value; }
    void func_002B3820(float y) { func_002AD7E8(Unknown100.Vector.X, y, 0.0f, 0.0f); }
    void func_002B3860(float x) { func_002AD7E8(x, Unknown100.Vector.Y, 0.0f, 0.0f); }
    void func_002B38A0(int value) { Unknown168 = value; }
    void func_002B38A8(const tVec4F& value) { Unknown140 = value; }
    void func_002B38D0(const tVec4F& value) { Unknown130 = value; }
    void func_002B38F8(const tVec4F& value) { Unknown120 = value; }
    void func_002B3920(const tVec4F& value) { Unknown110 = value; }
    void func_002B3948(float value) { Unknown164 = value; }
    void func_002B3950(float value)
    {
        Unknown160 = value;
        func_002AE3C0();
    }
    void func_002B3958(float value) { Unknown15C = value; }
    void func_002B3960(float value) { Unknown158 = value; }
    void func_002B3968(float value) { Unknown154 = value; }
    void func_002B3970(float value) { Unknown150 = value; }
    int func_002B3978() { return Unknown174; }
    int func_002B3980() { return Unknown170; }
    int func_002B3988() { return Unknown16C; }
    float func_002B3990() { return Unknown100.Vector.Y; }
    float func_002B3998() { return Unknown100.Vector.X; }
    int func_002B39A0() { return Unknown168; }
    float func_002B39A8() { return Unknown164; }
    float func_002B39B0() { return Unknown160; }
    void func_002B3EC8(cFE3DWidget* value);
    cFE3DWidget* func_002B3ED0();
    void func_002B3ED8(cFE3DWidget* value);
    cFE3DWidget* func_002B3EE0();

    /* 0x110 */ tVec4F Unknown110;
    /* 0x120 */ tVec4F Unknown120;
    /* 0x130 */ tVec4F Unknown130;
    /* 0x140 */ tVec4F Unknown140;
    /* 0x150 */ float Unknown150;
    /* 0x154 */ float Unknown154;
    /* 0x158 */ float Unknown158;
    /* 0x15C */ float Unknown15C;
    /* 0x160 */ float Unknown160;
    /* 0x164 */ float Unknown164;
    /* 0x168 */ int Unknown168;
    /* 0x16C */ int Unknown16C;
    /* 0x170 */ int Unknown170;
    /* 0x174 */ int Unknown174;
    /* 0x178 */ float Unknown178;
    /* 0x17C */ float Unknown17C;
    /* 0x180 */ float Unknown180;
    /* 0x184 */ float Unknown184;
    /* 0x188 */ cFE3DWidget* Unknown188;
    /* 0x18C */ cFE3DWidget* Unknown18C;
};

// A widget that draws one icon. Size 0x118, padded to 0x120 by the 16-byte alignment of the base.
class cFE3DIcon : public cFE3DWidget {
public:
    cFE3DIcon(cFE3DState* state, cFE3DWidget* parent)
        : cFE3DWidget(state, parent),
          Unknown110(-1),
          Unknown114(0)
    {
        func_002AD7E8(10.0f, 10.0f, 0.0f, 0.0f);
    }
    cFE3DIcon() {}
    virtual ~cFE3DIcon();
    virtual void unknownSlot11();
    virtual int unknownSlot19() { return 1; }

    void func_002ADDB0(float x, float y, int value);
    void func_002ADE40(int a, int b, float x, float y);
    void func_002ADF18();
    void func_002ADF30();
    void func_002ADF48();
    void func_002ADF88();
    void func_002B43F0(int value) { Unknown114 = value; }
    void func_002B43F8(int value) { Unknown110 = value; }
    int func_002B4400() { return Unknown110; }

    /* 0x110 */ int Unknown110;
    /* 0x114 */ int Unknown114;
};

// An icon repeated over an area; the two floats at 0x120 are the tile size. Size at least 0x128.
class cFE3DTiledIcon : public cFE3DIcon {
public:
    cFE3DTiledIcon(cFE3DState* state, cFE3DWidget* parent)
        : cFE3DIcon(state, parent),
          Unknown120(1.0f),
          Unknown124(1.0f)
    {
    }
    cFE3DTiledIcon()
        : cFE3DIcon(0, 0)
    {
    }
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

// A widget that draws one line of text through the font code. The text is either 8-bit or 16-bit characters (the flag
// at 0x11C), and can be set by pointer or by a string id. Slots 40-43 are its own. Size 0x130 (padded for the
// 16-byte alignment of the base).
class cFE3DWSingleLineText : public cFE3DWidget {
public:
    cFE3DWSingleLineText(cFE3DState* state, cFE3DWidget* parent, cFont* font);
    cFE3DWSingleLineText() {}
    virtual ~cFE3DWSingleLineText();
    virtual void unknownSlot11();
    virtual void unknownSlot12();
    virtual void unknownSlot37(t4Vector* out);
    virtual void unknownSlot39();
    virtual void func_002B15D0(const unsigned short* text);
    virtual void func_002B15E8(int id);
    virtual void func_002B1638(const char* text);
    virtual int func_002B4A28() { return 1; }

    const void* func_002B4A30() { return Unknown124; }
    const void* func_002B4A38() { return Unknown124; }
    int func_002B4A40() { return Unknown120; }
    int func_002B4A48() { return Unknown11C; }
    int func_002B4A50()
    {
        if (Unknown124 == 0) {
            return 1;
        }
        if (Unknown11C) {
            return *static_cast<const unsigned short*>(Unknown124) == 0;
        }
        return *static_cast<const char*>(Unknown124) == 0;
    }
    void func_002B4A80(float value) { Unknown118 = value; }
    float func_002B4A88() { return Unknown118; }
    void func_002B4A90(int value) { Unknown114 = value; }
    int func_002B4A98() { return Unknown114; }
    void func_002B4AA0(cFont* value) { Unknown110 = value; }
    cFont* func_002B4AA8() { return Unknown110; }

    /* 0x110 */ cFont* Unknown110;
    /* 0x114 */ int Unknown114;
    /* 0x118 */ float Unknown118;
    /* 0x11C */ int Unknown11C; // the text is 16-bit characters
    /* 0x120 */ int Unknown120; // the string id, or -1
    /* 0x124 */ const void* Unknown124; // the text
};

// A line of text with a colour at 0x130 and a length limit at 0x140. Size at least 0x144.
class cFE3DWColouredText : public cFE3DWSingleLineText {
public:
    cFE3DWColouredText(cFE3DState* state, cFE3DWidget* parent, cFont* font);
    cFE3DWColouredText()
        : cFE3DWSingleLineText(0, 0, 0)
    {
    }
    virtual ~cFE3DWColouredText();
    virtual void unknownSlot11();
    virtual void unknownSlot12();
    virtual int unknownSlot25() { return 1; }
    virtual void unknownSlot37(t4Vector* out);
    virtual void unknownSlot39()
    {
        cFE3DWSingleLineText::unknownSlot39();
        func_002B1A68();
    }

    void func_002B1A68();
    void func_002B4858(tVec4F value) { Unknown130 = value; }
    tVec4F* func_002B48A8() { return &Unknown130; }

    /* 0x130 */ tVec4F Unknown130;
    /* 0x140 */ int Unknown140;
};

// A line of text that keeps its own copy of the string, at 0x130. Slots 40-42 copy the text before setting it. Size at
// least 0x132.
class cFE3DWBufferedSingleLineText : public cFE3DWSingleLineText {
public:
    virtual ~cFE3DWBufferedSingleLineText() {}
    cFE3DWBufferedSingleLineText(cFE3DState* state, cFE3DWidget* parent, cFont* font)
        : cFE3DWSingleLineText(state, parent, font)
    {
        Unknown130[0] = 0;
    }
    cFE3DWBufferedSingleLineText()
        : cFE3DWSingleLineText(0, 0, 0)
    {
    }
    virtual void func_002B15D0(const unsigned short* text);
    virtual void func_002B15E8(int id);
    virtual void func_002B1638(const char* text);
    virtual int func_002B4940() { return 1; }

    /* 0x130 */ unsigned short Unknown130[0x100];
};

// A laid-out line of text: a font, the box it is drawn in and a 16-bit string, 0x1470 bytes. The class is named after
// its first function; no name for it is known. Its functions are out of line in the asm of bx/.
class cUnknown195FF0 {
public:
    cUnknown195FF0();
    // Descriptive name: no symbol is known for it. cFE3DWText::func_002B4E60 has it inlined three times: retail stores
    // both members through this+0x12C, the embedded object's address, instead of offsets from the widget.
    void setLineFlags(int first, int second)
    {
        Unknown20 = first;
        Unknown24 = second;
    }
    ~cUnknown195FF0() {}
    // Descriptive name. func_001957D8 centres each line if Unknown20 is set and aligns it right if Unknown24 is.
    // Retail stores 0 and then 1 to Unknown20 (0x001B778C, 0x001B7794 and 0x001BB5C4, 0x001BB5D8): it's inlined.
    void setAlign(int align)
    {
        Unknown20 = 0;
        Unknown24 = 0;
        if (align == 1) {
            Unknown20 = 1;
        } else if (align == 2) {
            Unknown24 = 1;
        }
    }
    // Descriptive name. Inlined where the overlays set it (func_001C0058 of cHiScoreRecordOverlay and of
    // cPointDistributionOverlay): retail stores through the address of the object.
    void setUnknown6C(int value) { Unknown6C = value; }
    void func_00195EE8(); // sets every member to its default
    int func_001964A0(); // how many lines the text has
    void func_001957D8(int count, int cursor); // draws up to count characters (-1: all of them)
    void func_00195A48();
    void func_00195C88(int count, int cursor);
    void func_00195DE0(int count, int cursor);
    void func_001965B8();
    void func_00195FF0();
    void func_00196028(cFont* font);
    void func_00196070(float x, float y, float width, float height);
    int func_00196088(const unsigned short* text);
    int func_00196128(const char* text); // widens the string first
    void func_001961E8(float value);
    void func_001961F0(float scale, float height);
    int func_00196218(int value);
    int func_001964D8();
    int func_00196530();

    /* 0x00 */ cFont* Unknown00;
    /* 0x04 */ float Unknown04;
    /* 0x08 */ float Unknown08;
    /* 0x0C */ float Unknown0C;
    /* 0x10 */ float Unknown10;
    /* 0x14 */ float Unknown14;
    /* 0x18 */ float Unknown18;
    /* 0x1C */ int Unknown1C;
    /* 0x20 */ bool Unknown20;
    /* 0x24 */ bool Unknown24;
    /* 0x28 */ char Unknown28[0x10];
    /* 0x38 */ float Unknown38; // multiplies the alpha
    /* 0x3C */ tVec4F Unknown3C; // the colour (cFE3DWText slot 9 sets it)
    /* 0x4C */ tARGB Unknown4C; // the colour of a line that starts with a tilde
    /* 0x5C */ tARGB Unknown5C; // the shadow's colour
    /* 0x6C */ int Unknown6C; // whether the text has a shadow
    /* 0x70 */ unsigned short* Lines[0x80]; // descriptive name: the start of each line in Unknown270
    /* 0x270 */ unsigned short Unknown270[0x400]; // the string, split into lines
    /* 0xA70 */ unsigned short UnknownA70[0x400]; // the string
    // Size 0x1470: func_001957D8 reads a word per line here, and in func_001D3A88__12cSaveOverlay the next local
    // after an object at sp+0 is at sp+0x1470.
    /* 0x1270 */ int Unknown1270[0x80]; // the width of each line
};

// A widget that draws text through an embedded layout object at 0x12C. Slots 9, 13, 24, 38 and 39 are its own.
// Size at least 0x159C.
class cFE3DWText : public cFE3DWidget {
public:
    cFE3DWText() {}
    cFE3DWText(cFE3DState* state, cFE3DWidget* parent, cFont* font);
    virtual ~cFE3DWText();
    virtual void unknownSlot9(const tVec4F& value);
    virtual void unknownSlot11();
    virtual void unknownSlot12();
    virtual void unknownSlot13(const t4Vector& value);
    virtual int unknownSlot24() { return 1; }
    virtual void unknownSlot37(t4Vector* out);
    virtual void unknownSlot38(const t4Vector& value);
    virtual void unknownSlot39();

    void func_002B0F18(const unsigned short* text);
    void func_002B1008(const unsigned short* text);
    void func_002B1070(int id);
    void func_002B10C8(const char* text);
    void func_002B4CC0(float value) { Unknown12C.func_001961E8(value); }
    // Descriptive name. func_002B4CC8 needs it: retail reads the text's Unknown14 through the pointer it passes on.
    cUnknown195FF0* getText() { return &Unknown12C; }
    void func_002B4CC8(float value) { getText()->func_001961F0(value, getText()->Unknown14); }
    int func_002B4CD8() { return Unknown12C.UnknownA70[0] == 0; }
    void func_002B4DE0(bool value) { Unknown11C = value; }
    int func_002B4DE8() { return Unknown11C; }
    void func_002B4E60(int value)
    {
        if (value == 0) {
            Unknown12C.setLineFlags(1, 0);
        } else if (value == 1) {
            Unknown12C.setLineFlags(0, 0);
        } else {
            Unknown12C.setLineFlags(0, 1);
        }
        Unknown118 = value;
    }
    int func_002B4EA0() { return Unknown118; }
    void func_002B4EA8(int value)
    {
        Unknown114 = value;
        Unknown12C.Unknown6C = value;
    }
    int func_002B4EB8() { return Unknown114; }
    void func_002B4EC0(cFont* value) { Unknown110 = value; }
    cFont* func_002B4EC8() { return Unknown110; }

    /* 0x110 */ cFont* Unknown110;
    /* 0x114 */ int Unknown114;
    /* 0x118 */ int Unknown118;
    /* 0x11C */ bool Unknown11C;
    /* 0x120 */ int Unknown120;
    /* 0x124 */ int Unknown124;
    /* 0x128 */ int Unknown128;
    /* 0x12C */ cUnknown195FF0 Unknown12C;
};

#endif /* FE_FE3DWIDGETS_H */
