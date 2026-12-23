#ifndef UNKNOWN_TU_00268940_H
#define UNKNOWN_TU_00268940_H

#include "fe/fe3dstate.h"

// The out-of-line copies of the dialog's inline functions are in the .cpp, after its static initialiser.
#pragma interface

// A dialog box (RTTI name; the type information at 0x268DE8 gives the widget group as its base). Size 0x170.
// Its inline functions stand in the reverse of retail's order (0x00268CF8 on), which is how GCC writes them.
class cFE3DDialog : public cFE3DWGroup {
public:
    cFE3DDialog(cFE3DState* state, cFE3DWidget* parent);
    virtual ~cFE3DDialog() {}
    virtual void unknownSlot10(int value);
    virtual void unknownSlot11();
    virtual void unknownSlot12();
    // Descriptive name: Draws the dialog's box from its overlay pieces.
    void drawBox();
    void func_002686C0(float y);
    void func_00268808(float y);
    bool func_00268DB0() { return Unknown140[1] >= 0 && Unknown140[2] >= 0; }
    bool func_00268D90() { return Unknown140[4] >= 0 && Unknown140[3] >= 0; }
    int func_00268D88() { return Unknown140[0]; }
    void func_00268D80(int value) { Unknown140[0] = value; }
    int func_00268D70(int index) { return Unknown140[index]; }
    void func_00268D60(int index, int value) { Unknown140[index] = value; }
    tVec4F func_00268D38() { return Unknown158; }
    void func_00268D10(const tVec4F& value) { Unknown158 = value; }
    float func_00268D08() { return Unknown154; }
    void func_00268D00(float value) { Unknown154 = value; }
    virtual int unknownSlot16() { return 1; }

    /* 0x140 */ int Unknown140[5];  // overlay records: the middle, the two halves of the top and of the bottom; -1 is none
    /* 0x154 */ float Unknown154;   // the height of an edge
    /* 0x158 */ tVec4F Unknown158;  // the colour of the edges
};

#endif // UNKNOWN_TU_00268940_H
