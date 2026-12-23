#ifndef INPUT_INPUT_H
#define INPUT_INPUT_H

#include "common.h"
#include "input/padcache.h"

// Reads one pad through tables of button masks, set up from a text file. The vtable pointer sits at the end
// (0x270, GCC 2.x layout; the object is 0x274 bytes). Only the members used by decompiled code are declared.
class cInput {
public:
    // One of the 16 entries at 0x14C (descriptive name).
    struct tAxis {
        int Flags;
        int Inverted;
    };

    // Virtual slots in the order of the retail vtable; each takes an index into the tables.
    virtual int func_00179860(int index);
    virtual int func_00179890(int index);
    virtual int func_001798C8(int index);
    virtual int func_00179900(int index);

    void func_00179238(cPadDevice* pad);
    // Calls of the four virtuals above and of func_00179940. The ones of func_00179860 (0x179758) and func_001798C8
    // (0x1797A8) are declared in cLessonRiderLink in main/lessonman.h, which is this class too.
    int func_00179780(int index);
    int func_001797D0(int index);
    float func_001797F8(int index);
    float func_00179940(int index);
    void func_00179818(int index, unsigned int value, int others);
    void func_00179838(int index, int flags, int inverted);
    void func_00179850(int index, int value);
    void func_0017A290(unsigned int* values, int* masks, tAxis* axes);
    int func_0017A358(int index);
    unsigned int func_0017A368(int index);
    cPadDevice* func_0017A378();
    void func_0017A380();
    int func_0017A390();

    /* 0x000 */ cPadDevice* Pad;
    /* 0x004 */ unsigned int Values[41]; // -1: unused
    /* 0x0A8 */ int Masks[41];
    /* 0x14C */ tAxis Axes[16];
    /* 0x1CC */ int Unknown1CC[41];
    /* 0x270 */ // vtable pointer
};

// A pair of values read from a config text file.
struct tInputPair {
    int First;
    int Second;
};

// Reads the pad config text: entries of button names turned into masks (unnamed). Only the members used by
// decompiled code are declared.
class cInputParserUnknown {
public:
    cInputParserUnknown() : NumA(0), NumB(0), NumC(0) {}
    ~cInputParserUnknown() {}

    int func_00179A88(int index); // reads a button map file
    int func_00179E60(const char* names);
    void func_00179FB0(const char* first, const char* second);
    int func_0017A018(int index);
    int func_0017A028(int index);
    void func_0017A038(const char* first, const char* second);
    void func_0017A0A0(const char* first, const char* second);
    int func_0017A108(int index);
    int func_0017A118(int index);
    int func_0017A128(int index);
    int func_0017A138(int index);
    int func_0017A148();
    int func_00179D98(const char* name);
    int func_0017A1A8();
    int func_0017A208();
    void func_00179B18(); // parses its text

    /* 0x00 */ const char* Text;
    /* 0x04 */ int Remaining; // characters left in Text
    /* 0x08 */ int NumA;
    /* 0x0C */ int NumB;
    /* 0x10 */ int NumC;
    /* 0x14 */ tInputPair A[14];
    /* 0x84 */ tInputPair B[15];
    /* 0xFC */ tInputPair C[16];
};

#endif /* INPUT_INPUT_H */
