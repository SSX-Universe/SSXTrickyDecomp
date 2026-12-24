#ifndef FE_FE3DLISTWIDGETS_H
#define FE_FE3DLISTWIDGETS_H

#include "fe/fe3dwidgets.h"

// Descriptive file name. The widgets with lists, whose code is in fe/fe3dwidgets.cpp too. In retail their type names stand behind those of
// the text entries (fe/fe3dtextentry.h), so they are declared after them.

// A widget that holds one child widget at 0x110 and a list at 0x114 (the list is destroyed with it). Size 0x138.
class cFE3DWListBox : public cFE3DWidget {
public:
    cFE3DWListBox() {}
    cFE3DWListBox(cFE3DState* state, cFE3DWidget* parent)
        : cFE3DWidget(state, parent),
          Selected(0)
    {
    }
    virtual ~cFE3DWListBox() { destroyListNode(); }
    virtual void destroyListNode();
    virtual void renderText();
    virtual int onInput(const tFE3DUnknown74* message);
    virtual void unknownSlot37(t4Vector* out);

    // Descriptive name: Adds an entry to the list box and selects the first one.
    void addEntry(cListNode* node);
    // Descriptive name: Returns the selected entry's index, -1 without one.
    int getSelectedIndex();
    // Descriptive name: Returns the selected entry.
    cFE3DWidget* getSelected() { return Selected; }

    // Descriptive name: The widget of the list that is chosen.
    /* 0x110 */ cFE3DWidget* Selected;
    /* 0x114 */ cList Unknown114;
};

// A widget with an owned child widget at 0x11C and a name buffer at 0x120. Size at least 0x123.
class cFE3DWNameEntry : public cFE3DWidget {
public:
    cFE3DWNameEntry();
    cFE3DWNameEntry(cFE3DState* state, cFE3DWidget* parent, int b)
        : cFE3DWidget(state, parent),
          CurrentCell(0),
          NumColumns(b),
          TextScale(1.0f),
          Unknown11C(0)
    {
    }
    virtual ~cFE3DWNameEntry() { destroyListNode(); }
    virtual void destroyListNode();
    virtual void renderText();
    // Descriptive name: Returns the number of columns of characters.
    int getNumColumns() { return NumColumns; }
    // Descriptive name: Stores the number of columns of characters.
    void setNumColumns(int value) { NumColumns = value; }
    virtual int onInput(const tFE3DUnknown74* message);
    virtual void unknownSlot37(t4Vector* out);

    // Descriptive name: Returns the selected character.
    char getSelectedChar();
    // Descriptive name: Selects a character.
    void selectChar(char value);
    // Descriptive name: Returns the scale of the characters.
    float getTextScale() { return TextScale; }
    // Descriptive name: Stores the scale of the characters.
    void setTextScale(float value) { TextScale = value; }
    void func_002B2A08(cFE3DWidget* value) { Unknown11C = value; }
    virtual void update()
    {
        if (Active) {
            updateActivity();
        }
        if (Focused) {
            if (Unknown11C) {
                Unknown11C->update();
            }
        }
    }
    // Descriptive name: Whether this is the name entry; only cFE3DWNameEntry returns 1.
    virtual int isNameEntry() { return 1; }
    char func_002B2980(int index) { return Unknown120[index]; }
    void func_002B2970(int index, char value) { Unknown120[index] = value; }

    // Descriptive name: The cell of the letter table that is chosen.
    /* 0x110 */ int CurrentCell;
    // Descriptive name: The number of columns of the letter table.
    /* 0x114 */ int NumColumns;
    // Descriptive name: The scale of the letters.
    /* 0x118 */ float TextScale;
    /* 0x11C */ cFE3DWidget* Unknown11C;
    /* 0x120 */ char Unknown120[3];
};

// A widget that scrolls a line of text (what the list shows). A list of slot numbers sits at 0x110 and the
// number of slots in use at 0x1B0. Size at least 0x1BC.
class cFE3DScrollingText : public cFE3DWidget {
public:
    cFE3DScrollingText(cFE3DState* state, cFE3DWidget* parent, cFont* font);
    cFE3DScrollingText() {}
    virtual ~cFE3DScrollingText() {}
    virtual void renderText();
    virtual void update();
    virtual int onInput(const tFE3DUnknown74* message);
    // Descriptive name: Returns the text's font.
    cFont* getFont() { return Font; }
    virtual void unknownSlot38(const t4Vector& value);
    virtual void format();

    void func_002B1DA0(int value);
    // Descriptive name: Moves every line up by one and empties the last.
    void scrollUp();
    // Descriptive name: Moves every line down by one and empties the first.
    void scrollDown();
    // Descriptive name: Returns the number of lines in use.
    int countLines();
    // Descriptive name: Adds the next line of text if there is room, and starts again when all are gone.
    void addNextLine();
    // Descriptive name: Empties every line.
    void clearLines();
    // Descriptive name: Stores the scrolling speed, kept in a range.
    void setSpeed(float value);
    // Descriptive name: Returns the scale of the text.
    float getTextScale() { return TextScale; }
    // Descriptive name: Stores the scale of the text.
    void setTextScale(float value) { TextScale = value; }
    int func_002B2730() { return Unknown190; }
    void func_002B2728(int value) { Unknown190 = value; }
    // Descriptive name: Returns the string ID to show next.
    int getNextString() { return NextString; }
    // Descriptive name: Returns the first string ID to show.
    int getFirstString() { return FirstString; }
    // Descriptive name: Stores the first string ID to show.
    void setFirstString(int value) { FirstString = value; }
    // Descriptive name: Returns the last string ID to show.
    int getLastString() { return LastString; }
    // Descriptive name: Stores the last string ID to show.
    void setLastString(int value) { LastString = value; }
    // Descriptive name: Returns the scrolling direction, 0 for up.
    int getDirection() { return Direction; }
    // Descriptive name: Stores the scrolling direction, 0 for up.
    void setDirection(int value) { Direction = value; }
    // Descriptive name: Returns the scrolling speed.
    float getSpeed() { return Speed; }
    // Descriptive name: Returns the space between the lines.
    float getLineSpacing() { return LineSpacing; }
    // Descriptive name: Stores the space between the lines.
    void setLineSpacing(float value) { LineSpacing = value; }
    virtual void unknownSlot37(t4Vector* out) { *out = Size; }
    int func_002B26C0() { return Unknown1B4; }
    void func_002B26B8(int value) { Unknown1B4 = value; }

    void func_002B26B0(int value) { Unknown1B8 = value; }

    /* 0x110 */ int Unknown110[30];
    // Descriptive name: The font of the text.
    /* 0x188 */ cFont* Font;
    // Descriptive name: The scale of the text.
    /* 0x18C */ float TextScale;
    /* 0x190 */ int Unknown190;
    // Descriptive name: The number of the string that comes in next.
    /* 0x194 */ int NextString;
    // Descriptive name: The number of the first string.
    /* 0x198 */ int FirstString;
    // Descriptive name: The number of the last string.
    /* 0x19C */ int LastString;
    // Descriptive name: The way the text scrolls.
    /* 0x1A0 */ int Direction;
    /* 0x1A4 */ float Unknown1A4;
    // Descriptive name: How far the text scrolls each frame.
    /* 0x1A8 */ float Speed;
    // Descriptive name: The space between the lines.
    /* 0x1AC */ float LineSpacing;
    /* 0x1B0 */ int Unknown1B0;
    /* 0x1B4 */ int Unknown1B4;
    /* 0x1B8 */ int Unknown1B8;
};

#endif /* FE_FE3DLISTWIDGETS_H */
