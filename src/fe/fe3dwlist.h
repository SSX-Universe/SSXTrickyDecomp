#ifndef FE_FE3DWLIST_H
#define FE_FE3DWLIST_H

#include "fe/fe3dmenu.h"

// Descriptive name: how a list shows its entries.
enum tListStyle {
    kListStyle_Plain = 1,  // all of them, like a menu
    kListStyle_Single = 2, // only the selected one
    kListStyle_Cursor = 3, // all of them, with a widget that moves to the selected one
    kListStyle_Scroll = 4  // a few of them, which move past the selected one in the middle
};

// A menu that can show its entries in other ways (RTTI name). Size 0x1A4 or more.
class cFE3DWList : public cFE3DMenu {
public:
    cFE3DWList()
        : cFE3DMenu(0, 0, kMenu_Vertical, kAlignLeft, 0)
    {
    }
    cFE3DWList(cFE3DState* state, cFE3DWidget* parent, int style, int orientation, int alignment, int wrap)
        : cFE3DMenu(state, parent, orientation, alignment, wrap),
          ListKind(style),
          Unknown194(0),
          FirstShown(0),
          LastShown(0),
          NumShown(0)
    {
    }
    virtual ~cFE3DWList() { destroyListNode(); }
    // Descriptive name: Returns the list's style, a tListStyle.
    int getStyle() { return ListKind; }
    // Descriptive name: Stores the list's style, a tListStyle.
    void setStyle(int style)
    {
        ListKind = style;
        FlipInput = style == kListStyle_Scroll;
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
    // Makes it a list that shows a single entry between two arrows.
    virtual void unknownSlot44();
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
            Position += offset;
            if (PreviousArrow) {
                PreviousArrow->unknownSlot13(value);
            }
            if (NextArrow) {
                NextArrow->unknownSlot13(value);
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
        cFE3DWidget* previous = Selected;
        cFE3DWidget* widget = static_cast<cFE3DWidget*>(entries.getByIndex(index));
        if (widget) {
            if (Selected) {
                Selected->setFocus(0);
            }
            if (Focused) {
                widget->setFocus(1);
            }
            Selected = widget;
        }
        if (ListKind == kListStyle_Single) {
            moveToSelection(static_cast<cFE3DWidget*>(entries.first()), Selected, 1);
        } else if (ListKind != kListStyle_Plain && Selected != previous) {
            moveToSelection(previous, Selected, 1);
        }
    }
    // Descriptive name: Whether this is a list; only cFE3DWList returns 1.
    virtual int isList() { return 1; }

    // Descriptive name: The list's style, a tListStyle.
    /* 0x190 */ int ListKind;
    /* 0x194 */ cFE3DWidget* Unknown194; // the cursor, or 0
    // Descriptive name: The first entry shown.
    /* 0x198 */ cListNode* FirstShown;
    // Descriptive name: The last entry shown.
    /* 0x19C */ cListNode* LastShown;
    // Descriptive name: How many entries are shown.
    /* 0x1A0 */ int NumShown;
};

#endif /* FE_FE3DWLIST_H */
