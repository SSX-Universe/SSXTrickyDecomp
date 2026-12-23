#ifndef UNKNOWN_TU_00268940_H
#define UNKNOWN_TU_00268940_H

#include "fe/fe3dstate.h"

// descriptive name
struct tDialogData {
    /* 0x00 */ char Unknown00[16];
};

// A dialog box (RTTI name; the type information at 0x268DE8 gives the widget group as its base). Its first functions,
// the constructor among them, are in bx/text_00267F08. Size 0x170.
class cFE3DDialog : public cFE3DWGroup {
public:
    cFE3DDialog(cFE3DState* state, cFE3DWidget* parent);
    virtual ~cFE3DDialog();
    virtual void unknownSlot10(int value);
    virtual void unknownSlot11();
    virtual void unknownSlot12();
    void func_00268308();
    void func_002686C0(float y);
    void func_00268808(float y);
    virtual int unknownSlot16();
    void func_00268D00(float value);
    float func_00268D08();
    void func_00268D10(const tDialogData& value);
    tDialogData func_00268D38();
    void func_00268D60(int index, int value);
    int func_00268D70(int index);
    void func_00268D80(int value);
    int func_00268D88();
    bool func_00268D90();
    bool func_00268DB0();

    /* 0x140 */ int Unknown140[5];
    /* 0x154 */ float Unknown154;
    /* 0x158 */ tDialogData Unknown158;
};

#endif // UNKNOWN_TU_00268940_H
