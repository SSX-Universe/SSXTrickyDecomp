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

// A menu that can show its entries in other ways (RTTI name).
class cFE3DWList : public cFE3DMenu {
public:
    cFE3DWList()
        : cFE3DMenu(0, 0, kMenu_Vertical, kAlignLeft, 0)
    {
    }
    cFE3DWList(cFE3DState* state, cFE3DWidget* parent, int style, int orientation, int alignment, int wrap)
        : cFE3DMenu(state, parent, orientation, alignment, wrap),
          Style(style),
          Cursor(0),
          FirstShown(0),
          LastShown(0),
          NumShown(0)
    {
    }
    virtual ~cFE3DWList() { destroyListNode(); }
    // Descriptive name: Returns the list's style, a tListStyle.
    int getStyle() { return Style; }
    // Descriptive name: Stores the list's style, a tListStyle.
    void setStyle(int style)
    {
        Style = style;
        FlipInput = style == kListStyle_Scroll;
    }
    virtual void render(int matrix);
    virtual void renderText();
    virtual void update();
    // Descriptive name: returns the widget that is moved to the selected entry.
    cFE3DWidget* getCursor() { return Cursor; }
    // Descriptive name: sets the widget that is moved to the selected entry.
    void setCursor(cFE3DWidget* value) { Cursor = value; }
    virtual void getExtent(t4Vector* min, t4Vector* max);
    virtual void getSize(t4Vector* out);
    virtual void format();
    // Descriptive name: Selects the next entry.
    virtual void selectNext();
    // Descriptive name: Selects the previous entry.
    virtual void selectPrevious();
    // Descriptive name: sets how many entries are shown.
    void setNumShown(int value) { NumShown = value; }
    // Descriptive name: makes it a list that shows a single entry between two arrows.
    virtual void showSingleEntry();
    // Descriptive name: moves the list, or its cursor, to a new selection.
    void moveToSelection(cFE3DWidget* previous, cFE3DWidget* current, int direction);
    // Descriptive name: returns how far the cursor is from the middle of the selected entry.
    t4Vector getCursorOffset();
    // Descriptive name: returns how many entries are shown.
    int getNumShown() { return NumShown; }
    // Moves the list and everything in it.
    virtual void moveBy(const t4Vector& value)
    {
        {
            cListFE3DOffsetOp op;
            op.Offset = value;
            List.traverseFlat(&op);
            t4Vector offset = value;
            offset.Vector.W = 0;
            Position += offset;
            if (PreviousArrow) {
                PreviousArrow->moveBy(value);
            }
            if (NextArrow) {
                NextArrow->moveBy(value);
            }
        }
        if (Cursor) {
            Cursor->moveBy(value);
        }
    }
    virtual void setActiveDefaultStartData()
    {
        cFE3DMenu::setActiveDefaultStartData();
        if (Cursor) {
            Cursor->setActiveDefaultStartData();
        }
    }
    virtual void destroyListNode()
    {
        if (Cursor) {
            delete Cursor;
        }
        Cursor = 0;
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
        if (Style == kListStyle_Single) {
            moveToSelection(static_cast<cFE3DWidget*>(entries.first()), Selected, 1);
        } else if (Style != kListStyle_Plain && Selected != previous) {
            moveToSelection(previous, Selected, 1);
        }
    }
    // Descriptive name: Whether this is a list; only cFE3DWList returns 1.
    virtual int isList() { return 1; }

    // Descriptive name: The list's style, a tListStyle.
    /* 0x190 */ int Style;
    // Descriptive name: The widget that is moved to the selected entry, 0 for none.
    /* 0x194 */ cFE3DWidget* Cursor;
    // Descriptive name: The first entry shown.
    /* 0x198 */ cListNode* FirstShown;
    // Descriptive name: The last entry shown.
    /* 0x19C */ cListNode* LastShown;
    // Descriptive name: How many entries are shown.
    /* 0x1A0 */ int NumShown;
};

#endif /* FE_FE3DWLIST_H */
