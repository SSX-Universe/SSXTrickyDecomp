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
    virtual void render(int value);
    virtual void renderText();
    virtual void update();
    // Descriptive name: Draws the dialog's box from its overlay pieces.
    void drawBox();
    void func_002686C0(float y);
    void func_00268808(float y);
    bool func_00268DB0() { return EdgeRecords[1] >= 0 && EdgeRecords[2] >= 0; }
    bool func_00268D90() { return EdgeRecords[4] >= 0 && EdgeRecords[3] >= 0; }
    int func_00268D88() { return EdgeRecords[0]; }
    void func_00268D80(int value) { EdgeRecords[0] = value; }
    int func_00268D70(int index) { return EdgeRecords[index]; }
    void func_00268D60(int index, int value) { EdgeRecords[index] = value; }
    tVec4F func_00268D38() { return EdgeColour; }
    void func_00268D10(const tVec4F& value) { EdgeColour = value; }
    float func_00268D08() { return EdgeHeight; }
    void func_00268D00(float value) { EdgeHeight = value; }
    // Descriptive name: Whether this is a dialog; only cFE3DDialog returns 1.
    virtual int isDialog() { return 1; }

    // Descriptive name: The overlay records of the middle and of the halves of the edges.
    /* 0x140 */ int EdgeRecords[5];  // overlay records: the middle, the two halves of the top and of the bottom; -1 is none
    // Descriptive name: The height of an edge.
    /* 0x154 */ float EdgeHeight;   // the height of an edge
    // Descriptive name: The colour of the edges.
    /* 0x158 */ tVec4F EdgeColour;  // the colour of the edges
};

#endif // UNKNOWN_TU_00268940_H
