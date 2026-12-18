#ifndef UI_BACKDROPOVERLAY_H
#define UI_BACKDROPOVERLAY_H

// The lesson overlays of the unit `ui/overlayman`, and their base (RTTI name cBackdropOverlay: the string
// "16cBackdropOverlay" in the type-info function at 0x1BFFC8, the one the vtable at 0x38FB78 points to; the
// type-info functions of the two lesson overlays call it). Split from ui/overlayman.h because the base embeds an
// object of the loading screens' header. As there, the inline functions have out-of-line copies in the unit.
#pragma interface

#include "ui/overlayman.h"
#include "_Unknown/tu_00241BB8.h"

class cLessonMan;
void func_0014C098(cLessonMan* lessons, cScreenOverlay* overlay); // a cLessonMan member (the object the game keeps at 0x34)

// An overlay that slides and fades a picture in and out: the floats step by their speed each frame while the
// flags of the matching bit are set. Size 0x32C.
class cBackdropOverlay : public cScreenOverlay {
public:
    cBackdropOverlay();
    virtual ~cBackdropOverlay() {}
    virtual void func_001A88F8();
    virtual void func_001C0050(int arg);
    bool func_001BFF68() const { return Unknown328 != 0; }

    void func_001A9BB8(float value, int bits);
    void func_001A89B0(float value, int bits);
    void func_001A8AD8(float value, int bits);
    void func_001A8B70(int bits);
    void func_001A8C50();
    void func_001A8E10();
    void func_001A8F28();

    /* 0x2C */ float Unknown2C;
    /* 0x30 */ float Unknown30;
    /* 0x34 */ float Unknown34;
    /* 0x38 */ float Unknown38;
    /* 0x3C */ float Unknown3C;
    /* 0x40 */ float Unknown40;
    /* 0x44 */ float Unknown44;
    /* 0x48 */ float Unknown48;
    /* 0x4C */ float Unknown4C;
    /* 0x50 */ float Unknown50;
    /* 0x54 */ float Unknown54;
    /* 0x58 */ float Unknown58;
    /* 0x5C */ float Unknown5C;
    /* 0x60 */ int Unknown60;
    /* 0x64 */ float Unknown64;
    /* 0x68 */ float Unknown68;
    /* 0x6C */ float Unknown6C;
    /* 0x70 */ float Unknown70;
    /* 0x74 */ float Unknown74;
    /* 0x78 */ float Unknown78;
    /* 0x7C */ int Unknown7C;
    /* 0x80 */ float Unknown80;
    /* 0x84 */ float Unknown84;
    /* 0x88 */ float Unknown88;
    /* 0x8C */ float Unknown8C;
    /* 0x90 */ int Unknown90;
    /* 0x94 */ cUnknown1F10C0 Unknown94;
    /* 0x328 */ int Unknown328;
    /* 0x32C */ // (size)
};

// Size 0x32C.
class cLessonOverlay : public cBackdropOverlay {
public:
    cLessonOverlay() {}
    virtual ~cLessonOverlay() {}
    virtual void func_001C0060();
};

// Size 0x32C.
class cLessonControllerOverlay : public cBackdropOverlay {
public:
    cLessonControllerOverlay() {}
    virtual ~cLessonControllerOverlay() {}
    virtual void func_001C0060();
};

#endif /* UI_BACKDROPOVERLAY_H */
