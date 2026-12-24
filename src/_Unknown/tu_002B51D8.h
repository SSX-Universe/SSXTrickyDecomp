#ifndef TU_002B51D8_H
#define TU_002B51D8_H


#include "fe/fe3dmenu.h"

class cFE3DWList : public cFE3DMenu {
public:
    cFE3DWList()
        : cFE3DMenu(0, 0, 1, 2, 0)
    {
    }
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
    virtual ~cFE3DWList() { destroyListNode(); }
    // Descriptive name: Returns the list's style.
    int getStyle() { return ListKind; }
    // Descriptive name: Stores the list's style.
    void setStyle(int value)
    {
        ListKind = value;
        Unknown13C = value == 4;
    }
    virtual void render(int value);
    virtual void renderText();
    virtual void update();
    // Descriptive name: returns the widget that is moved to the selected entry.
    cFE3DWidget* getCursor() { return Unknown194; }
    // Descriptive name: sets the widget that is moved to the selected entry.
    void setCursor(cFE3DWidget* value) { Unknown194 = value; }
    virtual void getExtent(t4Vector* min, t4Vector* max);
    virtual void unknownSlot37(t4Vector* out);
    virtual void format();
    // Descriptive name: Selects the next entry (cFE3DMenu and cFE3DWList only).
    virtual void selectNext();
    // Descriptive name: Selects the previous entry (cFE3DMenu and cFE3DWList only).
    virtual void selectPrevious();
    // Descriptive name: sets how many entries are shown.
    void setNumShown(int value) { NumShown = value; }
    virtual void unknownSlot44(); // func_002B51D8: builds the two arrow icons
    // Descriptive name: moves the list, or its cursor, to a new selection.
    void moveToSelection(cFE3DWidget* previous, cFE3DWidget* current, int direction);
    // Descriptive name: returns how far the cursor is from the middle of the selected entry.
    t4Vector getCursorOffset();
    // Descriptive name: returns how many entries are shown.
    int getNumShown() { return NumShown; }
    // Moves the list and everything in it.
    virtual void unknownSlot13(const t4Vector& value)
    {
        {
            cListFE3DOffsetOp op;
            op.Offset = value;
            List.traverseFlat(&op);
            t4Vector offset = value;
            offset.Vector.W = 0;
            Unknown80 += offset;
            if (Unknown148) {
                Unknown148->unknownSlot13(value);
            }
            if (Unknown14C) {
                Unknown14C->unknownSlot13(value);
            }
        }
        if (Unknown194) {
            Unknown194->unknownSlot13(value);
        }
    }
    virtual void setActiveDefaultStartData()
    {
        cFE3DMenu::setActiveDefaultStartData();
        if (Unknown194) {
            Unknown194->setActiveDefaultStartData();
        }
    }
    virtual void destroyListNode()
    {
        if (Unknown194) {
            delete Unknown194;
        }
        Unknown194 = 0;
        cFE3DMenu::destroyListNode();
        NumShown = 0;
        FirstShown = 0;
        LastShown = 0;
    }
    // Descriptive name: Takes the focus from the selected entry and selects the one with the index.
    virtual void setSelectedByIndex(int index)
    {
        cList& entries = List;
        cFE3DWidget* previous = Unknown140;
        cFE3DWidget* widget = static_cast<cFE3DWidget*>(entries.getByIndex(index));
        if (widget) {
            if (Unknown140) {
                Unknown140->setFocus(0);
            }
            if (Unknown0A0) {
                widget->setFocus(1);
            }
            Unknown140 = widget;
        }
        if (ListKind == 2) {
            moveToSelection(static_cast<cFE3DWidget*>(entries.first()), Unknown140, 1);
        } else if (ListKind != 1 && Unknown140 != previous) {
            moveToSelection(previous, Unknown140, 1);
        }
    }
    // Descriptive name: Whether this is a list; only cFE3DWList returns 1.
    virtual int isList() { return 1; }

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
