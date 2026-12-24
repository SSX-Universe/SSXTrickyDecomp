#ifndef FE_FE3DMENU_H
#define FE_FE3DMENU_H

#include "fe/fe3dinput.h"
#include "fe/fe3dstate.h"
#include "math/vector.h"
#include "ui/uilistops.h"

// The menu widget: a cFE3DWidget that holds a list of entries (cFE3DWidget-derived) and the selection among them.
// The class has 44 slots (the widget's 40 and four new ones); its only retail derived class is cFE3DWList. There is no
// counterpart in SSX 3, so member and virtual names are placeholders; the class name, base and slot count come from
// the RTTI. Size 0x184 or more.
class cFE3DMenu : public cFE3DWidget {
public:
    cFE3DMenu(cFE3DState* state, cFE3DWidget* parent, int unknown150, int unknown154, int unknown158);
    virtual ~cFE3DMenu() { destroyListNode(); }
    virtual void destroyListNode();
    virtual void setActiveDefaultStartData();
    virtual void resetActivity();
    virtual void renderText();
    virtual void update();
    // Descriptive name: Returns the sound number of an event.
    char getSound(int index) { return Sounds[index]; }
    // Descriptive name: Stores a sound number in the table of sounds by event.
    void setSound(int index, char value) { Sounds[index] = value; }
    virtual int onInput(const tFE3DUnknown74* message);
    // Descriptive name: Returns the entry with the ID.
    cListNode* getEntryByID(int id) { return List.getByID(id); }
    virtual void getExtent(t4Vector* min, t4Vector* max);
    virtual void unknownSlot37(t4Vector* out);
    virtual void format();
    // Descriptive name: Adds an entry to the end of the menu's list (cFE3DMenu and cFE3DWList only).
    virtual void addEntry(cListNode* pNode);
    // Descriptive name: Selects the next entry (cFE3DMenu and cFE3DWList only).
    virtual void selectNext();
    // Descriptive name: Selects the previous entry (cFE3DMenu and cFE3DWList only).
    virtual void selectPrevious();
    // Descriptive name: Returns the entry with the index from the menu's list.
    cListNode* getByIndex(int index) { return List.getByIndex(index); }

    // Descriptive name: Puts the menu's two arrows beside the selected entry and hides one at the end of the list.
    void placeArrows(); // places the two arrows beside the selected entry
    // Descriptive name: puts a widget before an entry, above or left of it.
    void placeBefore(cFE3DWidget* entry, cFE3DWidget* other); // puts other before entry (above or left of it)
    // Descriptive name: puts a widget after an entry, below or right of it.
    void placeAfter(cFE3DWidget* entry, cFE3DWidget* other); // puts other after entry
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
    int func_0026F8D0() { return Unknown144; }
    void func_0026F8C8(int value) { Unknown144 = value; }
    // Descriptive name: Returns the arrow that shows there is a previous entry.
    cFE3DThing* getPreviousArrow() { return PreviousArrow; }
    // Descriptive name: Stores the arrow that shows there is a previous entry.
    void setPreviousArrow(cFE3DThing* value) { PreviousArrow = value; }
    // Descriptive name: Returns the arrow that shows there is a next entry.
    cFE3DThing* getNextArrow() { return NextArrow; }
    // Descriptive name: Stores the arrow that shows there is a next entry.
    void setNextArrow(cFE3DThing* value) { NextArrow = value; }
    // Descriptive name: Draws the arrows while the menu has the focus.
    void renderArrows(int value)
    {
        if (Focused) {
            if (PreviousArrow) {
                PreviousArrow->render(value);
            }
            if (NextArrow) {
                NextArrow->render(value);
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
    // Descriptive name: Returns the menu's orientation, 0 horizontal and 1 vertical.
    int getOrientation() { return Orientation; }
    // Descriptive name: Stores the orientation that isVertical and isHorizontal test.
    void setOrientation(int value) { Orientation = value; }
    // Descriptive name: Tests the orientation, 0 for horizontal; the menu picks left and right with it.
    int isHorizontal() { return Orientation == 0; }
    // Descriptive name: Tests the orientation, 1 for vertical; the menu picks up and down with it.
    int isVertical() { return Orientation == 1; }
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
    int func_0026F6E8() { return Unknown160; }
    void func_0026F6E0(int value) { Unknown160 = value; }
    t4Vector* func_0026F6D8() { return &Unknown170; }
    void func_0026F6C8(t4Vector* out) { *out = Unknown170; }
    void func_0026F698(float x, float y) { func_0026F688(t4Vector(x, y, 0.0f, 0.0f)); }
    void func_0026F688(const t4Vector& value) { Unknown170 = value; }
    int func_0026F680() { return Unknown180; }
    void func_0026F678(int value) { Unknown180 = value; }
    virtual void unknownSlot13(const t4Vector& value)
    {
        cListFE3DOffsetOp op;
        op.Offset = value;
        List.traverseFlat(&op);
        t4Vector offset = value;
        offset.Vector.W = 0.0f;
        Position += offset;
        if (PreviousArrow) {
            PreviousArrow->unknownSlot13(value);
        }
        if (NextArrow) {
            NextArrow->unknownSlot13(value);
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

    // Descriptive name: The sounds of the menu's actions.
    /* 0x110 */ char Sounds[8];
    /* 0x118 */ cList List;
    // Descriptive name: Whether the directions of the pad are swapped.
    /* 0x13C */ int FlipInput;
    // Descriptive name: The widget of the menu that is chosen.
    /* 0x140 */ cFE3DWidget* Selected;
    /* 0x144 */ int Unknown144;
    // Descriptive name: The arrow drawn at the front end of the menu.
    /* 0x148 */ cFE3DThing* PreviousArrow;
    // Descriptive name: The arrow drawn at the far end of the menu.
    /* 0x14C */ cFE3DThing* NextArrow;
    // Descriptive name: Whether the menu runs across (0) or down (1).
    /* 0x150 */ int Orientation;
    // Descriptive name: How the widgets are placed across the menu, one bit for each side.
    /* 0x154 */ int Alignment;
    // Descriptive name: Whether the choice goes round from the last widget to the first.
    /* 0x158 */ int Wrap;
    // Descriptive name: The space between the widgets.
    /* 0x15C */ float Spacing;
    /* 0x160 */ int Unknown160;
    /* 0x164 */ char Unknown164[0xC];
    /* 0x170 */ t4Vector Unknown170;
    /* 0x180 */ int Unknown180;
};

#endif /* FE_FE3DMENU_H */
