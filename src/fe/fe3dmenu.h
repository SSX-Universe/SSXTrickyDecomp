#ifndef FE_FE3DMENU_H
#define FE_FE3DMENU_H

#include "_Unknown/tu_0026CDC8.h"
#include "fe/fe3dstate.h"
#include "math/vector.h"
#include "ui/uilistops.h"

// Descriptive name: places a thing at pos. A cFE3DThing method in all but name: it would sit beside setPosition in ui/uidef.h.
inline void placeThing(cFE3DThing* thing, const t4Vector& pos)
{
    t4Vector offset = pos - thing->Unknown80;
    offset[3] = 1.0f;
    thing->unknownSlot13(offset);
}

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
    char getSound(int index) { return Unknown110[index]; }
    // Descriptive name: Stores a sound number in the table of sounds by event.
    void setSound(int index, char value) { Unknown110[index] = value; }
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
    void func_0026DD60(cFE3DWidget* entry, cFE3DWidget* other); // puts other before entry (above or left of it)
    void func_0026DF58(cFE3DWidget* entry, cFE3DWidget* other); // puts other after entry
    // Descriptive name: Walks forward over the sentinel and entries that are hidden or static, and stays put at the end
    // without wrapping.
    cListNode* getNext(cListNode* pNode);
    // Descriptive name: Walks backward over the sentinel and entries that are hidden or static, and stays put at the
    // start without wrapping.
    cListNode* getPrev(cListNode* pNode);
    // Descriptive name: Returns the flag that swaps next and previous.
    int isFlipInput() { return Unknown13C; }
    // Descriptive name: Stores the flag that swaps next and previous.
    void setFlipInput(int value) { Unknown13C = value; }
    // Descriptive name: Returns the selected widget.
    cFE3DWidget* getSelected() { return Unknown140; }
    // Descriptive name: Takes the focus from the selected entry and selects the one with the index.
    virtual void setSelectedByIndex(int index)
    {
        cFE3DWidget* widget = static_cast<cFE3DWidget*>(List.getByIndex(index));
        if (widget) {
            if (Unknown140) {
                Unknown140->setFocus(0);
            }
            if (Unknown0A0) {
                widget->setFocus(1);
            }
            Unknown140 = widget;
        }
    }
    int func_0026F8D0() { return Unknown144; }
    void func_0026F8C8(int value) { Unknown144 = value; }
    // Descriptive name: Returns the arrow that shows there is a previous entry.
    cFE3DThing* getPreviousArrow() { return Unknown148; }
    // Descriptive name: Stores the arrow that shows there is a previous entry.
    void setPreviousArrow(cFE3DThing* value) { Unknown148 = value; }
    // Descriptive name: Returns the arrow that shows there is a next entry.
    cFE3DThing* getNextArrow() { return Unknown14C; }
    // Descriptive name: Stores the arrow that shows there is a next entry.
    void setNextArrow(cFE3DThing* value) { Unknown14C = value; }
    // Descriptive name: Draws the arrows while the menu has the focus.
    void renderArrows(int value)
    {
        if (Unknown0A0) {
            if (Unknown148) {
                Unknown148->render(value);
            }
            if (Unknown14C) {
                Unknown14C->render(value);
            }
        }
    }
    // Descriptive name: Calls the arrows' text drawing while the menu has the focus.
    void renderArrowText()
    {
        if (Unknown0A0) {
            if (Unknown148) {
                Unknown148->renderText();
            }
            if (Unknown14C) {
                Unknown14C->renderText();
            }
        }
    }
    // Descriptive name: Returns the menu's orientation, 0 horizontal and 1 vertical.
    int getOrientation() { return Unknown150; }
    // Descriptive name: Stores the orientation that isVertical and isHorizontal test.
    void setOrientation(int value) { Unknown150 = value; }
    // Descriptive name: Tests the orientation, 0 for horizontal; the menu picks left and right with it.
    int isHorizontal() { return Unknown150 == 0; }
    // Descriptive name: Tests the orientation, 1 for vertical; the menu picks up and down with it.
    int isVertical() { return Unknown150 == 1; }
    // Descriptive name: Returns the alignment flags of the entries.
    int getAlignment() { return Unknown154; }
    // Descriptive name: Stores the alignment flags of the entries.
    void setAlignment(int value) { Unknown154 = value; }
    // Descriptive name: Whether the entries are aligned at the right.
    int isAlignedRight() { return Unknown154 & 1; }
    // Descriptive name: Whether the entries are aligned at the left.
    int isAlignedLeft() { return (Unknown154 >> 1) & 1; }
    // Descriptive name: Whether the entries are centred between left and right.
    int isCentredHorizontally() { return (Unknown154 & 3) == 0; }
    // Descriptive name: Whether the entries are centred in both directions.
    int isCentred() { return Unknown154 == 0; }
    // Descriptive name: Whether the entries are aligned at the top.
    int isAlignedTop() { return (Unknown154 >> 2) & 1; }
    // Descriptive name: Whether the entries are aligned at the bottom.
    int isAlignedBottom() { return (Unknown154 >> 3) & 1; }
    // Descriptive name: Whether the entries are centred between top and bottom.
    int isCentredVertically() { return (Unknown154 & 0xC) == 0; }
    // Descriptive name: Returns the wrap flag.
    int isWrap() { return Unknown158; }
    // Descriptive name: Stores the flag that lets getNext and getPrev go past the ends.
    void setWrap(int value) { Unknown158 = value; }
    // Descriptive name: Returns the space between the entries.
    float getSpacing() { return Unknown15C; }
    // Descriptive name: Stores the space between the entries.
    void setSpacing(float value) { Unknown15C = value; }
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
        Unknown80 += offset;
        if (Unknown148) {
            Unknown148->unknownSlot13(value);
        }
        if (Unknown14C) {
            Unknown14C->unknownSlot13(value);
        }
    }
    // Descriptive name: Stores the focus flag and updates the colour.
    virtual void setFocus(int value)
    {
        cFE3DWidget::setFocus(value);
        if (Unknown140) {
            Unknown140->setFocus(value);
            if (value) {
                Unknown0EC->onSelectionChange(0, Unknown140);
            }
        }
        updateColour();
    }
    // Descriptive name: Whether this is a menu; 1 from cFE3DMenu down.
    virtual int isMenu() { return 1; }

    /* 0x110 */ char Unknown110[8];
    /* 0x118 */ cList List;
    /* 0x13C */ int Unknown13C;
    /* 0x140 */ cFE3DWidget* Unknown140;
    /* 0x144 */ int Unknown144;
    /* 0x148 */ cFE3DThing* Unknown148;
    /* 0x14C */ cFE3DThing* Unknown14C;
    /* 0x150 */ int Unknown150;
    /* 0x154 */ int Unknown154;
    /* 0x158 */ int Unknown158;
    /* 0x15C */ float Unknown15C;
    /* 0x160 */ int Unknown160;
    /* 0x164 */ char Unknown164[0xC];
    /* 0x170 */ t4Vector Unknown170;
    /* 0x180 */ int Unknown180;
};

#endif /* FE_FE3DMENU_H */
