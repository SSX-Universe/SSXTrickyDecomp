#ifndef FE_FE3DLISTWIDGETS_H
#define FE_FE3DLISTWIDGETS_H

#include "fe/fe3dwidgets.h"

// Descriptive file name. The widgets with lists; their code is in fe/fe3dwidgets.cpp too. In retail their type names stand
// behind those of the text entries (fe/fe3dtextentry.h), so they are declared after them.

// A box that shows the one entry of its list that is chosen. Size 0x138.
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
    virtual int onInput(const cFE3DInput* message);
    virtual void getSize(t4Vector* out);

    // Descriptive name: Adds an entry to the list box and selects the first one.
    void addEntry(cListNode* node);
    // Descriptive name: Returns the selected entry's index, -1 without one.
    int getSelectedIndex();
    // Descriptive name: Returns the selected entry.
    cFE3DWidget* getSelected() { return Selected; }

    // Descriptive name: The widget of the list that is chosen.
    /* 0x110 */ cFE3DWidget* Selected;
    // Descriptive name: The entries.
    /* 0x114 */ cList List;
};

// Descriptive names: the actions that cFE3DWNameEntry has a sound for.
enum tNameEntrySound {
    kNameEntrySound_Move = 0,
    kNameEntrySound_Select = 1,
    kNameEntrySound_Back = 2
};

// The table of letters a name is entered with. Size at least 0x123.
class cFE3DWNameEntry : public cFE3DWidget {
public:
    cFE3DWNameEntry();
    cFE3DWNameEntry(cFE3DState* state, cFE3DWidget* parent, int numColumns)
        : cFE3DWidget(state, parent),
          CurrentCell(0),
          NumColumns(numColumns),
          TextScale(1.0f),
          Cursor(0)
    {
    }
    virtual ~cFE3DWNameEntry() { destroyListNode(); }
    virtual void destroyListNode();
    virtual void renderText();
    // Descriptive name: Returns the number of columns of characters.
    int getNumColumns() { return NumColumns; }
    // Descriptive name: Stores the number of columns of characters.
    void setNumColumns(int value) { NumColumns = value; }
    virtual int onInput(const cFE3DInput* message);
    virtual void getSize(t4Vector* out);

    // Descriptive name: Returns the selected character.
    char getSelectedChar();
    // Descriptive name: Selects a character.
    void selectChar(char character);
    // Descriptive name: Returns the scale of the characters.
    float getTextScale() { return TextScale; }
    // Descriptive name: Stores the scale of the characters.
    void setTextScale(float value) { TextScale = value; }
    // Descriptive name: sets the widget that stands on the chosen letter.
    void setCursor(cFE3DWidget* value) { Cursor = value; }
    virtual void update()
    {
        if (Active) {
            updateActivity();
        }
        if (Focused) {
            if (Cursor) {
                Cursor->update();
            }
        }
    }
    // Descriptive name: Whether this is the name entry; only cFE3DWNameEntry returns 1.
    virtual int isNameEntry() { return 1; }
    // Descriptive names: the sounds of moving, choosing and going back.
    char getSound(int index) { return Sounds[index]; }
    void setSound(int action, char sound) { Sounds[action] = sound; }

    // Descriptive name: The cell of the letter table that is chosen.
    /* 0x110 */ int CurrentCell;
    // Descriptive name: The number of columns of the letter table.
    /* 0x114 */ int NumColumns;
    // Descriptive name: The scale of the letters.
    /* 0x118 */ float TextScale;
    // Descriptive name: What is drawn at the chosen cell.
    /* 0x11C */ cFE3DWidget* Cursor;
    // Descriptive name: The sounds of moving, of the button that selects and of the one that goes back, -1 for none.
    /* 0x120 */ char Sounds[3];
};

// Descriptive name: the way a scrolling text moves.
enum tScrollDirection {
    kScroll_Up = 0,
    kScroll_Down = 1
};

// A text of many strings, one to a line, that scrolls through its box. Size at least 0x1BC.
class cFE3DScrollingText : public cFE3DWidget {
public:
    cFE3DScrollingText(cFE3DState* state, cFE3DWidget* parent, cFont* font);
    cFE3DScrollingText() {}
    virtual ~cFE3DScrollingText() {}
    virtual void renderText();
    virtual void update();
    virtual int onInput(const cFE3DInput* message);
    // Descriptive name: Returns the text's font.
    cFont* getFont() { return Font; }
    virtual void setSize(const t4Vector& value);
    virtual void format();

    // Descriptive name: puts a string into the bottom line, if that is empty.
    void addLine(int textId);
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
    void setSpeed(float speed);
    // Descriptive name: Returns the scale of the text.
    float getTextScale() { return TextScale; }
    // Descriptive name: Stores the scale of the text.
    void setTextScale(float value) { TextScale = value; }
    // Descriptive names: how the lines are placed, 0 left, 1 right, 2 in the middle.
    int getAlign() { return Alignment; }
    void setAlign(int value) { Alignment = value; }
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
    // Descriptive name: Returns the way the text scrolls, a tScrollDirection.
    int getDirection() { return Direction; }
    // Descriptive name: Stores the way the text scrolls, a tScrollDirection.
    void setDirection(int value) { Direction = value; }
    // Descriptive name: Returns the scrolling speed.
    float getSpeed() { return Speed; }
    // Descriptive name: Returns the space between the lines.
    float getLineSpacing() { return LineSpacing; }
    // Descriptive name: Stores the space between the lines.
    void setLineSpacing(float value) { LineSpacing = value; }
    virtual void getSize(t4Vector* out) { *out = Size; }
    // Descriptive names: whether the lines, or the headings, have a shadow.
    int getTextShadow() { return TextShadow; }
    void setTextShadow(int value) { TextShadow = value; }

    void setHeadingShadow(int value) { HeadingShadow = value; }

    // Descriptive name: The ID of the string in each line, -1 for none.
    /* 0x110 */ int Lines[30];
    // Descriptive name: The font of the text.
    /* 0x188 */ cFont* Font;
    // Descriptive name: The scale of the text.
    /* 0x18C */ float TextScale;
    /* 0x190 */ int Alignment; // how the lines are placed: 0 left, 1 right, 2 in the middle
    // Descriptive name: The number of the string that comes in next.
    /* 0x194 */ int NextString;
    // Descriptive name: The number of the first string.
    /* 0x198 */ int FirstString;
    // Descriptive name: The number of the last string.
    /* 0x19C */ int LastString;
    // Descriptive name: The way the text scrolls, a tScrollDirection.
    /* 0x1A0 */ int Direction;
    // Descriptive name: How far the lines are off their places.
    /* 0x1A4 */ float Offset;
    // Descriptive name: How far the text scrolls each frame.
    /* 0x1A8 */ float Speed;
    // Descriptive name: The space between the lines.
    /* 0x1AC */ float LineSpacing;
    // Descriptive name: How many lines fit in the box.
    /* 0x1B0 */ int NumLines;
    // Descriptive name: Whether the text has a shadow.
    /* 0x1B4 */ int TextShadow;
    // Descriptive name: Whether the headings have a shadow.
    /* 0x1B8 */ int HeadingShadow;
};

#endif /* FE_FE3DLISTWIDGETS_H */
