#ifndef FE_FE3DMENU_H
#define FE_FE3DMENU_H

#include "fe/fe3dinput.h"
#include "fe/fe3dstate.h"
#include "math/vector.h"
#include "ui/uilistops.h"

// Descriptive name: which way a menu runs.
enum tMenuOrientation {
    kMenu_Horizontal = 0,
    kMenu_Vertical = 1
};

// Descriptive name: the actions a menu has a sound for.
enum tMenuSound {
    kMenuSound_Refused = 0, // a disabled entry, or no entry to move to
    kMenuSound_Move = 1,
    kMenuSound_Select = 2,
    kMenuSound_Back = 3,
    kMenuSound_Circle = 4, // the button, on an entry
    kMenuSound_Square = 5,
    kMenuSound_CircleRefused = 6
};

// A widget that holds a list of entries, one of them selected (RTTI name).
class cFE3DMenu : public cFE3DWidget {
public:
    cFE3DMenu(cFE3DState* state, cFE3DWidget* parent, int orientation, int alignment, int wrap);
    virtual ~cFE3DMenu() { destroyListNode(); }
    virtual void destroyListNode();
    virtual void setActiveDefaultStartData();
    virtual void resetActivity();
    virtual void renderText();
    virtual void update();
    // Descriptive name: Returns the sound of an action, a tMenuSound.
    char getSound(int action) { return Sounds[action]; }
    // Descriptive name: Stores the sound of an action, a tMenuSound.
    void setSound(int action, char sound) { Sounds[action] = sound; }
    virtual int onInput(const cFE3DInput* message);
    // Descriptive name: Returns the entry with the ID.
    cListNode* getEntryByID(int id) { return List.getByID(id); }
    virtual void getExtent(t4Vector* min, t4Vector* max);
    virtual void getSize(t4Vector* out);
    virtual void format();
    // Descriptive name: Adds an entry to the end of the menu's list.
    virtual void addEntry(cListNode* pNode);
    // Descriptive name: Selects the next entry.
    virtual void selectNext();
    // Descriptive name: Selects the previous entry.
    virtual void selectPrevious();
    // Descriptive name: Returns the entry with the index from the menu's list.
    cListNode* getByIndex(int index) { return List.getByIndex(index); }

    // Descriptive name: Puts the menu's two arrows beside the selected entry and hides one at the end of the list.
    void placeArrows();
    // Descriptive name: puts a widget before an entry, above or left of it.
    void placeBefore(cFE3DWidget* entry, cFE3DWidget* other);
    // Descriptive name: puts a widget after an entry, below or right of it.
    void placeAfter(cFE3DWidget* entry, cFE3DWidget* other);
    // Descriptive name: Walks forward over the sentinel and entries that are hidden or static, and stays put at the end
    // without wrapping.
    cListNode* getNext(cListNode* pNode);
    // Descriptive name: Walks backward over the sentinel and entries that are hidden or static, and stays put at the
    // start without wrapping.
    cListNode* getPrev(cListNode* pNode);
    // Descriptive name: Returns the flag that swaps next and previous.
    int isFlipInput() { return FlipInput; }
    // Descriptive name: Stores the flag that swaps next and previous.
    void setFlipInput(int value) { FlipInput = value; }
    // Descriptive name: Returns the selected widget.
    cFE3DWidget* getSelected() { return Selected; }
    // Descriptive name: Takes the focus from the selected entry and selects the one with the index.
    virtual void setSelectedByIndex(int index)
    {
        cFE3DWidget* widget = static_cast<cFE3DWidget*>(List.getByIndex(index));
        if (widget) {
            if (Selected) {
                Selected->setFocus(0);
            }
            if (Focused) {
                widget->setFocus(1);
            }
            Selected = widget;
        }
    }
    // Descriptive names: whether the arrows stay in their place instead of standing beside the selected entry.
    int areArrowsFixed() { return ArrowsFixed; }
    void setArrowsFixed(int value) { ArrowsFixed = value; }
    // Descriptive name: Returns the arrow that shows there is a previous entry.
    cFE3DThing* getPreviousArrow() { return PreviousArrow; }
    // Descriptive name: Stores the arrow that shows there is a previous entry.
    void setPreviousArrow(cFE3DThing* value) { PreviousArrow = value; }
    // Descriptive name: Returns the arrow that shows there is a next entry.
    cFE3DThing* getNextArrow() { return NextArrow; }
    // Descriptive name: Stores the arrow that shows there is a next entry.
    void setNextArrow(cFE3DThing* value) { NextArrow = value; }
    // Descriptive name: Draws the arrows while the menu has the focus.
    void renderArrows(int matrix)
    {
        if (Focused) {
            if (PreviousArrow) {
                PreviousArrow->render(matrix);
            }
            if (NextArrow) {
                NextArrow->render(matrix);
            }
        }
    }
    // Descriptive name: Calls the arrows' text drawing while the menu has the focus.
    void renderArrowText()
    {
        if (Focused) {
            if (PreviousArrow) {
                PreviousArrow->renderText();
            }
            if (NextArrow) {
                NextArrow->renderText();
            }
        }
    }
    // Descriptive name: Returns which way the menu runs, a tMenuOrientation.
    int getOrientation() { return Orientation; }
    // Descriptive name: Stores which way the menu runs, a tMenuOrientation.
    void setOrientation(int value) { Orientation = value; }
    // Descriptive name: Whether the menu runs across, so that left and right move in it.
    int isHorizontal() { return Orientation == kMenu_Horizontal; }
    // Descriptive name: Whether the menu runs down, so that up and down move in it.
    int isVertical() { return Orientation == kMenu_Vertical; }
    // Descriptive name: Returns the alignment flags of the entries.
    int getAlignment() { return Alignment; }
    // Descriptive name: Stores the alignment flags of the entries.
    void setAlignment(int value) { Alignment = value; }
    // Descriptive name: Whether the entries are aligned at the right.
    int isAlignedRight() { return Alignment & 1; }
    // Descriptive name: Whether the entries are aligned at the left.
    int isAlignedLeft() { return (Alignment >> 1) & 1; }
    // Descriptive name: Whether the entries are centred between left and right.
    int isCentredHorizontally() { return (Alignment & 3) == 0; }
    // Descriptive name: Whether the entries are centred in both directions.
    int isCentred() { return Alignment == kAlignCentre; }
    // Descriptive name: Whether the entries are aligned at the top.
    int isAlignedTop() { return (Alignment >> 2) & 1; }
    // Descriptive name: Whether the entries are aligned at the bottom.
    int isAlignedBottom() { return (Alignment >> 3) & 1; }
    // Descriptive name: Whether the entries are centred between top and bottom.
    int isCentredVertically() { return (Alignment & 0xC) == 0; }
    // Descriptive name: Returns the wrap flag.
    int isWrap() { return Wrap; }
    // Descriptive name: Stores the flag that lets getNext and getPrev go past the ends.
    void setWrap(int value) { Wrap = value; }
    // Descriptive name: Returns the space between the entries.
    float getSpacing() { return Spacing; }
    // Descriptive name: Stores the space between the entries.
    void setSpacing(float value) { Spacing = value; }
    // Descriptive names: whether format takes the size of a cell from the largest entry.
    int isCellSizeMeasured() { return CellSizeMeasured; }
    void setCellSizeMeasured(int value) { CellSizeMeasured = value; }
    // Descriptive names: the space that each entry gets.
    t4Vector* getCellSizePtr() { return &CellSize; }
    void getCellSize(t4Vector* out) { *out = CellSize; }
    void setCellSize(float x, float y) { setCellSize(t4Vector(x, y, 0.0f, 0.0f)); }
    void setCellSize(const t4Vector& value) { CellSize = value; }
    // Descriptive names: whether the entries stay where the screen has put them.
    int isManualLayout() { return ManualLayout; }
    void setManualLayout(int value) { ManualLayout = value; }
    virtual void moveBy(const t4Vector& value)
    {
        cListFE3DOffsetOp op;
        op.Offset = value;
        List.traverseFlat(&op);
        t4Vector offset = value;
        offset.Vector.W = 0.0f;
        Position += offset;
        if (PreviousArrow) {
            PreviousArrow->moveBy(value);
        }
        if (NextArrow) {
            NextArrow->moveBy(value);
        }
    }
    // Descriptive name: Stores the focus flag and updates the colour.
    virtual void setFocus(int value)
    {
        cFE3DWidget::setFocus(value);
        if (Selected) {
            Selected->setFocus(value);
            if (value) {
                State->onSelectionChange(0, Selected);
            }
        }
        updateColour();
    }
    // Descriptive name: Whether this is a menu; 1 from cFE3DMenu down.
    virtual int isMenu() { return 1; }

    // Descriptive name: The sounds of the menu's actions, by tMenuSound; -1 for none.
    /* 0x110 */ char Sounds[8];
    /* 0x118 */ cList List;
    // Descriptive name: Whether the directions of the pad are swapped.
    /* 0x13C */ int FlipInput;
    // Descriptive name: The widget of the menu that is chosen.
    /* 0x140 */ cFE3DWidget* Selected;
    // Descriptive name: Whether the arrows stay in their place.
    /* 0x144 */ int ArrowsFixed;
    // Descriptive name: The arrow that shows there is a previous entry.
    /* 0x148 */ cFE3DThing* PreviousArrow;
    // Descriptive name: The arrow that shows there is a next entry.
    /* 0x14C */ cFE3DThing* NextArrow;
    // Descriptive name: Which way the menu runs, a tMenuOrientation.
    /* 0x150 */ int Orientation;
    // Descriptive name: How the widgets are placed across the menu, one bit for each side.
    /* 0x154 */ int Alignment;
    // Descriptive name: Whether the choice goes round from the last widget to the first.
    /* 0x158 */ int Wrap;
    // Descriptive name: The space between the widgets.
    /* 0x15C */ float Spacing;
    // Descriptive name: Whether format takes the size of a cell from the largest entry.
    /* 0x160 */ int CellSizeMeasured;
    /* 0x164 */ char Unknown164[0xC];
    // Descriptive name: The space that each entry gets.
    /* 0x170 */ t4Vector CellSize;
    // Descriptive name: Whether the entries stay where the screen has put them.
    /* 0x180 */ int ManualLayout;
};

#endif /* FE_FE3DMENU_H */
