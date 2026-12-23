#ifndef TU_002B51D8_H
#define TU_002B51D8_H

// Inline functions have out-of-line copies in _Unknown/tu_002B51D8 (#pragma implementation in the .cpp).
#pragma interface

#include "fe/fe3dmenu.h"

class cFE3DWList : public cFE3DMenu {
public:
    // Retail's constructor; it takes the kind of list before the menu's three values.
    cFE3DWList(cFE3DState* state, cFE3DWidget* parent, int kind, int unknown150, int unknown154, int unknown158)
        : cFE3DMenu(state, parent, unknown150, unknown154, unknown158),
          Unknown190(kind),
          Unknown194(0),
          Unknown198(0),
          Unknown19C(0),
          Unknown1A0(0)
    {
    }
    // The same with kind 2, for the screens that don't pass it yet: they should pass 2 to the one above.
    cFE3DWList(cFE3DState* state, cFE3DWidget* parent, int unknown150, int unknown154, int unknown158)
        : cFE3DMenu(state, parent, unknown150, unknown154, unknown158),
          Unknown190(2),
          Unknown194(0),
          Unknown198(0),
          Unknown19C(0),
          Unknown1A0(0)
    {
    }
    cFE3DWList()
        : cFE3DMenu(0, 0, 1, 2, 0)
    {
    }
    virtual ~cFE3DWList();
    virtual void destroyListNode();
    virtual void unknownSlot5();
    virtual void unknownSlot10(int value);
    virtual void unknownSlot11();
    virtual void unknownSlot12();
    virtual void unknownSlot13(const t4Vector& value);
    virtual int unknownSlot17();
    virtual void unknownSlot36(t4Vector* min, t4Vector* max);
    virtual void unknownSlot37(t4Vector* out);
    virtual void unknownSlot39();
    virtual void unknownSlot41();
    virtual void unknownSlot42();
    virtual void unknownSlot43(int index);
    virtual void unknownSlot44(); // func_002B51D8: builds the two arrow icons
    void func_002B5668(cFE3DWidget* previous, cFE3DWidget* current, int direction);
    t4Vector func_002B5958();
    int func_002B67F8();
    void func_002B6800(int value);
    void func_002B6808(cFE3DWidget* value);
    cFE3DWidget* func_002B6810();
    void func_002B6818(int value)
    {
        Unknown190 = value;
        Unknown13C = value == 4;
    }
    int func_002B6830();

    /* 0x190 */ int Unknown190; // the kind of list, 1 to 4
    /* 0x194 */ cFE3DWidget* Unknown194;
    /* 0x198 */ cListNode* Unknown198; // the first entry shown
    /* 0x19C */ cListNode* Unknown19C; // the last entry shown
    /* 0x1A0 */ int Unknown1A0; // how many entries are shown
};

#endif /* TU_002B51D8_H */
