#ifndef UNKNOWN_TU_00196128_H
#define UNKNOWN_TU_00196128_H

#include "ui/uidef.h"
#include "render/font.h"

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
    // Descriptive name: sets the two flags setAlign sets. Every caller passes true. Written in place, or through
    // setLineFlags, cStartScreenSingle::unknownSlot7 is 94.4%: retail stores Unknown24 first.
    void setCentred(bool centred)
    {
        Unknown24 = !centred;
        Unknown20 = centred;
    }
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
    void setUnknown6C(bool value) { Unknown6C = value; }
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
    /* 0x28 */ float Unknown28; // how far every line but the first starts to the right
    /* 0x2C */ int Unknown2C; // where the first line was drawn
    /* 0x30 */ int Unknown30;
    /* 0x34 */ float Unknown34; // how far to the right func_00195DE0 draws the text
    /* 0x38 */ float Unknown38; // multiplies the alpha
    /* 0x3C */ tVec4F Unknown3C; // the colour (cFE3DWText slot 9 sets it)
    /* 0x4C */ tARGB Unknown4C; // the colour of a line that starts with a tilde
    /* 0x5C */ tARGB Unknown5C; // the shadow's colour
    /* 0x6C */ bool Unknown6C; // whether the text has a shadow
    /* 0x70 */ unsigned short* Lines[0x80]; // descriptive name: the start of each line in Unknown270
    /* 0x270 */ unsigned short Unknown270[0x400]; // the string, split into lines
    /* 0xA70 */ unsigned short UnknownA70[0x400]; // the string
    // Size 0x1470: func_001957D8 reads a word per line here, and in func_001D3A88__12cSaveOverlay the next local
    // after an object at sp+0 is at sp+0x1470.
    /* 0x1270 */ int Unknown1270[0x80]; // the width of each line
};

#endif
