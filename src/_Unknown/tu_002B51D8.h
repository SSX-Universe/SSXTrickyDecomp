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
          ListKind(kind),
          Unknown194(0),
          FirstShown(0),
          LastShown(0),
          NumShown(0)
    {
    }
    cFE3DWList()
        : cFE3DMenu(0, 0, 1, 2, 0)
    {
    }
    virtual ~cFE3DWList();
    virtual void destroyListNode();
    virtual void setActiveDefaultStartData();
    virtual void render(int value);
    virtual void renderText();
    virtual void update();
    virtual void unknownSlot13(const t4Vector& value);
    // Descriptive name: Whether this is a list; only cFE3DWList returns 1.
    virtual int isList();
    virtual void getExtent(t4Vector* min, t4Vector* max);
    virtual void unknownSlot37(t4Vector* out);
    virtual void format();
    // Descriptive name: Selects the next entry (cFE3DMenu and cFE3DWList only).
    virtual void selectNext();
    // Descriptive name: Selects the previous entry (cFE3DMenu and cFE3DWList only).
    virtual void selectPrevious();
    // Descriptive name: Takes the focus from the selected entry and selects the one with the index.
    virtual void setSelectedByIndex(int index);
    virtual void unknownSlot44(); // func_002B51D8: builds the two arrow icons
    void func_002B5668(cFE3DWidget* previous, cFE3DWidget* current, int direction);
    t4Vector func_002B5958();
    int func_002B67F8();
    void func_002B6800(int value);
    void func_002B6808(cFE3DWidget* value);
    cFE3DWidget* func_002B6810();
    // Descriptive name: Stores the list's style.
    void setStyle(int value)
    {
        ListKind = value;
        Unknown13C = value == 4;
    }
    // Descriptive name: Returns the list's style.
    int getStyle();

    // Descriptive name: The kind of list, 1 to 4.
    /* 0x190 */ int ListKind; // the kind of list, 1 to 4
    /* 0x194 */ cFE3DWidget* Unknown194;
    // Descriptive name: The first entry shown.
    /* 0x198 */ cListNode* FirstShown; // the first entry shown
    // Descriptive name: The last entry shown.
    /* 0x19C */ cListNode* LastShown; // the last entry shown
    // Descriptive name: How many entries are shown.
    /* 0x1A0 */ int NumShown; // how many entries are shown
};

#endif /* TU_002B51D8_H */
