#ifndef FE_FE3DWIDGETS_H
#define FE_FE3DWIDGETS_H

#include "fe/fe3dwidget.h"
#include "_Unknown/tu_00196128.h"
#include "render/font.h"
#include "render/bxps2tex.h"

// The front end's widget classes. The class names, bases and 40-slot vtables come from the RTTI; none of the
// widgets' own members is named anywhere, so the members and the accessors are placeholders named after their
// offsets or addresses. Every virtual a widget overrides takes the base slot's name (cFE3DWidget's).

// A widget that draws text through an embedded layout object at 0x12C. Slots 9, 13, 24, 38 and 39 are its own.
// Size at least 0x159C.
class cFE3DWText : public cFE3DWidget {
public:
    cFE3DWText() {}
    cFE3DWText(cFE3DState* state, cFE3DWidget* parent, cFont* font);
    virtual ~cFE3DWText() {}
    // Descriptive name: Returns the text's font.
    cFont* getFont() { return Font; }
    virtual void renderText();
    virtual void update();
    // Descriptive name: Stores the text's font.
    void setFont(cFont* value) { Font = value; }
    // Descriptive name: Returns the shadow flag.
    int hasShadow() { return Shadow; }
    virtual void unknownSlot37(t4Vector* out);
    // Descriptive name: Stores the flag that makes render draw a black copy 2 pixels off first (cFont 0x19D3F0,
    // 0x19D568).
    void setShadow(bool value)
    {
        Shadow = value;
        TextLayout.HasShadow = value;
    }
    // Descriptive name: returns how the lines are aligned.
    int getAlign() { return Unknown118; }

    // Descriptive name: Clears the text box, sets the text, marks it as Unicode and clears the string ID.
    void setUnicodeString(const unsigned short* text);
    // Descriptive name: Fills the text box with a Unicode text.
    void setUnicodeStringPrivate(const unsigned short* text);
    // Descriptive name: Looks the string up by its ID, sets it, keeps the ID and marks it as Unicode.
    void setUnicodeStringByID(int id);
    // Descriptive name: Sets the 8-bit text, clears the Unicode flag and the string ID.
    void setAsciiString(const char* text);
    // Descriptive name: sets how the lines are aligned.
    void setAlign(int value)
    {
        if (value == 0) {
            TextLayout.setLineFlags(1, 0);
        } else if (value == 1) {
            TextLayout.setLineFlags(0, 0);
        } else {
            TextLayout.setLineFlags(0, 1);
        }
        Unknown118 = value;
    }
    virtual void unknownSlot9(const tVec4F& value)
    {
        Colour = value;
        TextLayout.TextColour = tVec4F(Colour);
    }
    int func_002B4DE8() { return Unknown11C; }
    void func_002B4DE0(bool value) { Unknown11C = value; }
    virtual void format()
    {
        TextLayout.setRect(Position.Vector.X, Position.Vector.Y, Size.Vector.X, Size.Vector.Y);
        TextLayout.wrapText(Unknown11C);
    }
    virtual void unknownSlot38(const t4Vector& value)
    {
        Size = value;
        TextLayout.setRect(Position.Vector.X, Position.Vector.Y, Size.Vector.X, Size.Vector.Y);
        TextLayout.wrapText(Unknown11C);
    }
    virtual void unknownSlot13(const t4Vector& value)
    {
        t4Vector offset = value;
        offset.Vector.W = 0;
        Position += offset;
        TextLayout.setRect(Position.Vector.X, Position.Vector.Y, Size.Vector.X, Size.Vector.Y);
    }
    // Descriptive name: whether there is no text.
    int isEmpty() { return TextLayout.Text[0] == 0; }
    void func_002B4CC8(float value) { TextLayout.setScale(value, TextLayout.getLineHeight()); }
    // Descriptive name: sets the height of the text's lines.
    void setLineHeight(float value) { TextLayout.setLineHeight(value); }
    // Descriptive name: Whether this is a text box; only cFE3DWText returns 1.
    virtual int isText() { return 1; }

    // Descriptive name: The font of the text.
    /* 0x110 */ cFont* Font;
    // Descriptive name: Whether the text has a shadow.
    /* 0x114 */ int Shadow;
    /* 0x118 */ int Unknown118;
    /* 0x11C */ bool Unknown11C;
    /* 0x120 */ int Unknown120;
    /* 0x124 */ int Unknown124;
    /* 0x128 */ int Unknown128;
    // Descriptive name: The text broken into lines for its box.
    /* 0x12C */ cUnknown195FF0 TextLayout;
};

// A widget that draws one line of text through the font code. The text is either 8-bit or 16-bit characters (the flag
// at 0x11C), and can be set by pointer or by a string id. Slots 40-43 are its own. Size 0x130 (padded for the
// 16-byte alignment of the base).
class cFE3DWSingleLineText : public cFE3DWidget {
public:
    cFE3DWSingleLineText(cFE3DState* state, cFE3DWidget* parent, cFont* font);
    cFE3DWSingleLineText() {}
    virtual ~cFE3DWSingleLineText();
    virtual void renderText();
    virtual void update();
    virtual void unknownSlot37(t4Vector* out);
    virtual void format();
    // Descriptive name: Stores the text, marks it as Unicode and clears the string ID.
    virtual void setUnicodeString(const unsigned short* text);
    // Descriptive name: Looks the string up by its ID, stores it with the ID and marks it as Unicode.
    virtual void setUnicodeStringByID(int id);
    // Descriptive name: Stores the text, marks it as not Unicode and clears the string ID.
    virtual void setAsciiString(const char* text);
    // Descriptive name: Returns the text's font.
    cFont* getFont() { return Font; }
    // Descriptive name: Stores the text's font.
    void setFont(cFont* value) { Font = value; }
    // Descriptive name: Returns the shadow flag.
    bool hasShadow() { return Shadow; }
    // Descriptive name: Stores the flag that makes render draw a black copy 2 pixels off first (cFont 0x19D3F0,
    // 0x19D568).
    void setShadow(bool value) { Shadow = value; }
    // Descriptive name: Returns the scale of the text.
    float getTextScale() { return TextScale; }
    // Descriptive name: Stores the scale of the text.
    void setTextScale(float value) { TextScale = value; }
    // Descriptive name: Whether there is no text to draw.
    int isEmpty()
    {
        if (Text == 0) {
            return 1;
        }
        if (IsWideText) {
            return *static_cast<const unsigned short*>(Text) == 0;
        }
        return *static_cast<const char*>(Text) == 0;
    }
    // Descriptive name: Returns the flag that the string setters store; render picks the text call with it.
    int isUnicode() { return IsWideText; }
    // Descriptive name: Returns the ID of the string, -1 if the text was given directly.
    int getStringID() { return TextID; }
    const void* func_002B4A38() { return Text; }

    const void* func_002B4A30() { return Text; }
    virtual int func_002B4A28() { return 1; }

    // Descriptive name: The font of the text.
    /* 0x110 */ cFont* Font;
    // Descriptive name: Whether the text has a shadow.
    /* 0x114 */ bool Shadow;
    // Descriptive name: The scale of the text.
    /* 0x118 */ float TextScale;
    // Descriptive name: Whether the text has 16-bit characters.
    /* 0x11C */ int IsWideText; // the text is 16-bit characters
    // Descriptive name: The string id, or -1.
    /* 0x120 */ int TextID; // the string id, or -1
    // Descriptive name: The text.
    /* 0x124 */ const void* Text; // the text
};

// A line of text that keeps its own copy of the string, at 0x130. Slots 40-42 copy the text before setting it. Size at
// least 0x132.
class cFE3DWBufferedSingleLineText : public cFE3DWSingleLineText {
public:
    cFE3DWBufferedSingleLineText()
        : cFE3DWSingleLineText(0, 0, 0)
    {
    }
    cFE3DWBufferedSingleLineText(cFE3DState* state, cFE3DWidget* parent, cFont* font)
        : cFE3DWSingleLineText(state, parent, font)
    {
        Unknown130[0] = 0;
    }
    virtual ~cFE3DWBufferedSingleLineText() {}
    // Descriptive name: Stores the text, marks it as Unicode and clears the string ID.
    virtual void setUnicodeString(const unsigned short* text);
    // Descriptive name: Looks the string up by its ID, stores it with the ID and marks it as Unicode.
    virtual void setUnicodeStringByID(int id);
    // Descriptive name: Stores the text, marks it as not Unicode and clears the string ID.
    virtual void setAsciiString(const char* text);
    virtual int func_002B4940() { return 1; }

    /* 0x130 */ unsigned short Unknown130[0x100];
};

// A line of text with a colour at 0x130 and a length limit at 0x140. Size at least 0x144.
class cFE3DWColouredText : public cFE3DWSingleLineText {
public:
    cFE3DWColouredText(cFE3DState* state, cFE3DWidget* parent, cFont* font);
    cFE3DWColouredText()
        : cFE3DWSingleLineText(0, 0, 0)
    {
    }
    virtual ~cFE3DWColouredText();
    virtual void renderText();
    virtual void update();
    tVec4F* func_002B48A8() { return &Unknown130; }
    virtual void unknownSlot37(t4Vector* out);
    void func_002B4858(tVec4F value) { Unknown130 = value; }

    // Descriptive name: finds the first space in the text.
    void findFirstSpace();
    virtual void format()
    {
        cFE3DWSingleLineText::format();
        findFirstSpace();
    }
    // Descriptive name: Whether this is a coloured text; only cFE3DWColouredText returns 1.
    virtual int isColouredText() { return 1; }

    /* 0x130 */ tVec4F Unknown130;
    /* 0x140 */ int Unknown140;
};

// A widget that draws one icon. Size 0x118, padded to 0x120 by the 16-byte alignment of the base.
class cFE3DIcon : public cFE3DWidget {
public:
    cFE3DIcon() {}
    cFE3DIcon(cFE3DState* state, cFE3DWidget* parent)
        : cFE3DWidget(state, parent),
          Texture(-1),
          Unknown114(0)
    {
        setSize(10.0f, 10.0f, 0.0f, 0.0f);
    }
    virtual ~cFE3DIcon() {}
    virtual void renderText();
    // Descriptive name: Returns the number of the picture.
    int getTexture() { return Texture; }

    // Descriptive name: Sets the icon's picture and size and makes it static.
    void setIcon(float x, float y, int value);
    // Descriptive name: shows an icon at a size and starts its colour pulsing.
    void showPulsing(int a, int b, float x, float y);
    void func_002ADF18();
    void func_002ADF30();
    void func_002ADF48();
    void func_002ADF88();
    // Descriptive name: Stores the number of the picture that render draws.
    void setTexture(int value) { Texture = value; }
    void func_002B43F0(int value) { Unknown114 = value; }
    // Descriptive name: Whether this is an icon; 1 from cFE3DIcon down.
    virtual int isIcon() { return 1; }

    // Descriptive name: The number of the picture the icon shows, -1 for none.
    /* 0x110 */ int Texture;
    /* 0x114 */ int Unknown114;
};

// An icon repeated over an area; the two floats at 0x120 are the tile size. Size at least 0x128.
class cFE3DTiledIcon : public cFE3DIcon {
public:
    cFE3DTiledIcon()
        : cFE3DIcon(0, 0)
    {
    }
    cFE3DTiledIcon(cFE3DState* state, cFE3DWidget* parent)
        : cFE3DIcon(state, parent),
          TileU(1.0f),
          TileV(1.0f)
    {
    }
    virtual ~cFE3DTiledIcon() {}
    virtual void renderText();
    // Descriptive name: Returns how often the picture repeats sideways.
    float getTileU() { return TileU; }
    // Descriptive name: Returns how often the picture repeats downwards.
    float getTileV() { return TileV; }

    // Descriptive name: Stores how often the picture repeats in both directions.
    void setTileUV(float x, float y)
    {
        TileU = x;
        TileV = y;
    }
    // Descriptive name: Whether this is a tiled icon; only cFE3DTiledIcon returns 1.
    virtual int isTiledIcon() { return 1; }

    // Descriptive name: How often the picture repeats across.
    /* 0x120 */ float TileU;
    // Descriptive name: How often the picture repeats down.
    /* 0x124 */ float TileV;
};

// A widget that draws a bar; four colours sit at 0x110-0x14F and the rest is a run of placeholder settings. Size at
// least 0x190.
class cFE3DProgressBar : public cFE3DWidget {
public:
    // Descriptive name: Returns the arrow that is activated when the value goes down.
    cFE3DWidget* getDecreaseArrow() { return DecreaseArrow; }
    // Descriptive name: Stores the arrow that is activated when the value goes down.
    void setDecreaseArrow(cFE3DWidget* value) { DecreaseArrow = value; }
    // Descriptive name: Returns the arrow that is activated when the value goes up.
    cFE3DWidget* getIncreaseArrow() { return IncreaseArrow; }
    // Descriptive name: Stores the arrow that is activated when the value goes up.
    void setIncreaseArrow(cFE3DWidget* value) { IncreaseArrow = value; }
    virtual void renderText();
    cFE3DProgressBar() {}
    virtual int onInput(const tFE3DUnknown74* message);
    cFE3DProgressBar(cFE3DState* state, cFE3DWidget* parent)
        : cFE3DWidget(state, parent),
          StartColour(1.0f, 1.0f, 1.0f, 0.0f),
          EndColour(1.0f, 1.0f, 1.0f, 0.0f),
          Unknown130(1.0f, 0.2f, 0.2f, 0.2f),
          Unknown140(1.0f, 1.0f, 0.0f, 0.0f),
          Maximum(100.0f),
          Minimum(0.0f),
          UpperLimit(-9999.0f),
          LowerLimit(-9999.0f),
          Value(0.0f),
          Step(1.0f),
          Direction(0),
          Unknown16C(-1),
          Unknown170(-1),
          Unknown174(-1),
          Unknown178(1.0f),
          Unknown17C(1.0f),
          Unknown180(1.0f),
          Unknown184(1.0f),
          DecreaseArrow(0),
          IncreaseArrow(0)
    {
        setSize(100.0f, 30.0f, 0.0f, 0.0f);
    }

    // Descriptive name: Puts the bar's two arrows beside it.
    void placeArrows();
    // Descriptive name: Adds a step to the value, up to the limit, and returns it.
    float increase();
    // Descriptive name: Takes a step off the value, down to the limit, and returns it.
    float decrease();
    virtual ~cFE3DProgressBar() { destroyListNode(); }
    virtual void destroyListNode()
    {
        if (DecreaseArrow) {
            delete DecreaseArrow;
        }
        if (IncreaseArrow) {
            delete IncreaseArrow;
        }
        DecreaseArrow = 0;
        IncreaseArrow = 0;
    }
    // Descriptive name: Returns the bar's value.
    float getValue() { return Value; }
    // Descriptive name: Returns how much a key press changes the value.
    float getStep() { return Step; }
    // Descriptive name: Returns the direction the bar grows in: right, left, up or down.
    int getDirection() { return Direction; }
    // Descriptive name: Returns the bar's width.
    float getWidth() { return Size.Vector.X; }
    // Descriptive name: Returns the bar's height.
    float getHeight() { return Size.Vector.Y; }
    int func_002B3988() { return Unknown16C; }
    int func_002B3980() { return Unknown170; }
    int func_002B3978() { return Unknown174; }
    // Descriptive name: Stores the value of a full bar.
    void setMaximum(float value) { Maximum = value; }
    // Descriptive name: Stores the value of an empty bar.
    void setMinimum(float value) { Minimum = value; }
    // Descriptive name: Stores the value that increase stops at.
    void setUpperLimit(float value) { UpperLimit = value; }
    // Descriptive name: Stores the value that decrease stops at.
    void setLowerLimit(float value) { LowerLimit = value; }
    // Descriptive name: Stores the bar's value and moves what follows it.
    void setValue(float value)
    {
        Value = value;
        placeArrows();
    }
    // Descriptive name: Stores how much a key press changes the value.
    void setStep(float value) { Step = value; }
    // Descriptive name: Stores the colour that the bar has at its minimum.
    void setStartColour(const tVec4F& value) { StartColour = value; }
    // Descriptive name: Stores the colour that the bar has at its maximum.
    void setEndColour(const tVec4F& value) { EndColour = value; }
    void func_002B38D0(const tVec4F& value) { Unknown130 = value; }
    void func_002B38A8(const tVec4F& value) { Unknown140 = value; }
    // Descriptive name: Stores the direction the bar grows in: right, left, up or down.
    void setDirection(int value) { Direction = value; }
    // Descriptive name: Sets the bar's width.
    void setWidth(float x) { setSize(x, Size.Vector.Y, 0.0f, 0.0f); }
    // Descriptive name: Sets the bar's height.
    void setHeight(float y) { setSize(Size.Vector.X, y, 0.0f, 0.0f); }
    void func_002B3818(int value) { Unknown16C = value; }
    void func_002B3810(int value) { Unknown170 = value; }
    void func_002B3808(int value) { Unknown174 = value; }
    void func_002B37F8(float x, float y)
    {
        Unknown178 = x;
        Unknown17C = y;
    }
    void func_002B37E8(float x, float y)
    {
        Unknown180 = x;
        Unknown184 = y;
    }
    virtual void format() { placeArrows(); }
    // Descriptive name: Whether this is a progress bar; only cFE3DProgressBar returns 1.
    virtual int isProgressBar() { return 1; }

    // Descriptive name: The colour of the bar's start.
    /* 0x110 */ tVec4F StartColour;
    // Descriptive name: The colour of the bar's end.
    /* 0x120 */ tVec4F EndColour;
    /* 0x130 */ tVec4F Unknown130;
    /* 0x140 */ tVec4F Unknown140;
    // Descriptive name: The largest value the bar shows.
    /* 0x150 */ float Maximum;
    // Descriptive name: The smallest value the bar shows.
    /* 0x154 */ float Minimum;
    // Descriptive name: The largest value the player can set.
    /* 0x158 */ float UpperLimit;
    // Descriptive name: The smallest value the player can set.
    /* 0x15C */ float LowerLimit;
    // Descriptive name: The value the bar shows.
    /* 0x160 */ float Value;
    // Descriptive name: How much one press changes the value.
    /* 0x164 */ float Step;
    // Descriptive name: The way the bar grows.
    /* 0x168 */ int Direction;
    /* 0x16C */ int Unknown16C;
    /* 0x170 */ int Unknown170;
    /* 0x174 */ int Unknown174;
    /* 0x178 */ float Unknown178;
    /* 0x17C */ float Unknown17C;
    /* 0x180 */ float Unknown180;
    /* 0x184 */ float Unknown184;
    // Descriptive name: The arrow at the end that lowers the value.
    /* 0x188 */ cFE3DWidget* DecreaseArrow;
    // Descriptive name: The arrow at the end that raises the value.
    /* 0x18C */ cFE3DWidget* IncreaseArrow;
};

// A widget that holds one entry of a menu (40 slots). The members and the accessors (defined in
// fe/fe3dwidgets) are placeholders: two flag words, at 0x11C and 0x130, are tested bit by bit.
class cFE3DWEntry : public cFE3DWidget {
public:
    // Nothing in retail calls the copies of the two setters below: cFE3DState::createButtons has them in line.
    cFE3DWEntry() {}
    cFE3DWEntry(cFE3DState* state, cFE3DWidget* parent, int unknown11C, int unknown130)
        : cFE3DWidget(state, parent),
          Entry(0),
          Widget(0),
          Spacing(15.0f),
          EntryAlignment(unknown11C),
          EntryBox(0.0f, 0.0f, 0.0f, 1.0f),
          WidgetAlignment(unknown130),
          WidgetBox(0.0f, 0.0f, 0.0f, 1.0f)
    {
    }
    virtual ~cFE3DWEntry() { destroyListNode(); }
    virtual void destroyListNode();
    // Descriptive name: Stores the active flag that isActive returns; groups pass it on.
    virtual void setActive(int value);
    // Descriptive name: Stores the visible flag that isVisible returns.
    virtual void setVisible(bool value);
    virtual void unknownSlot9(const tVec4F& value);
    virtual void renderText();
    // Descriptive name: Returns the pair's first widget.
    cFE3DWidget* getEntry() { return Entry; }
    virtual void unknownSlot13(const t4Vector& value);
    // Descriptive name: Deletes the pair's old first widget and stores the new one.
    void setEntry(cFE3DWidget* value)
    {
        if (Entry) {
            delete Entry;
        }
        Entry = value;
    }
    virtual int onInput(const tFE3DUnknown74* message);
    // Descriptive name: Stores the focus flag and updates the colour.
    virtual void setFocus(int value);
    // Descriptive name: Stores the enabled flag and updates the colour.
    virtual void setEnabled(int value);
    // Descriptive name: Sets the colour used while the widget is focused and enabled.
    virtual void setFocusedColour(const tVec4F& value);
    // Descriptive name: Sets the colour used while the widget is enabled without the focus.
    virtual void setUnfocusedColour(const tVec4F& value);
    // Descriptive name: Sets the colour used while the widget is disabled without the focus.
    virtual void setDisabledColour(const tVec4F& value);
    // Descriptive name: Sets the colour used while the widget is disabled and focused.
    virtual void setDisabledFocusedColour(const tVec4F& value);
    virtual void getExtent(t4Vector* min, t4Vector* max);
    virtual void unknownSlot37(t4Vector* out);
    virtual void format();

    // Set up an entry with an icon and a line of text: the icon on the left (AE098) or on the right (AE230).
    // Descriptive name: sets an entry up with a line of text and an icon on its left.
    void setLeftIcon(int icon, int text);
    // Descriptive name: sets an entry up with a line of text and an icon on its right.
    void setRightIcon(int icon, int text);
    // Descriptive name: Returns the pair's second widget.
    cFE3DWidget* getWidget() { return Widget; }
    // Descriptive name: Deletes the pair's old second widget and stores the new one.
    void setWidget(cFE3DWidget* value)
    {
        if (Widget) {
            delete Widget;
        }
        Widget = value;
    }
    // Descriptive name: Returns the space between the two widgets.
    float getSpacing() { return Spacing; }
    // Descriptive name: Stores the space between the two widgets.
    void setSpacing(float value) { Spacing = value; }
    // Descriptive name: Returns the size of the box that the first widget is aligned in.
    t4Vector getEntryBox() { return EntryBox; }
    // Descriptive name: Stores the size of the box that the first widget is aligned in.
    void setEntryBox(const t4Vector& value) { EntryBox = value; }
    // Descriptive name: Returns the first widget's alignment flags.
    int getEntryAlignment() { return EntryAlignment; }
    // Descriptive name: Stores the first widget's alignment flags.
    void setEntryAlignment(int value) { EntryAlignment = value; }
    // Descriptive name: Whether the first widget is aligned at the right.
    int isEntryAlignedRight() { return EntryAlignment & 1; }
    // Descriptive name: Whether the first widget is aligned at the left.
    int isEntryAlignedLeft() { return (EntryAlignment >> 1) & 1; }
    // Descriptive name: Whether the first widget is centred between left and right.
    int isEntryCentredHorizontally() { return (EntryAlignment & 3) == 0; }
    // Descriptive name: Whether the first widget is centred in both directions.
    int isEntryCentred() { return EntryAlignment == 0; }
    // Descriptive name: Whether the first widget is aligned at the top.
    int isEntryAlignedTop() { return (EntryAlignment >> 2) & 1; }
    // Descriptive name: Whether the first widget is aligned at the bottom.
    int isEntryAlignedBottom() { return (EntryAlignment >> 3) & 1; }
    // Descriptive name: Whether the first widget is centred between top and bottom.
    int isEntryCentredVertically() { return (EntryAlignment & 0xC) == 0; }
    // Descriptive name: Returns the size of the box that the second widget is aligned in.
    t4Vector getWidgetBox() { return WidgetBox; }
    // Descriptive name: Stores the size of the box that the second widget is aligned in.
    void setWidgetBox(const t4Vector& value) { WidgetBox = value; }
    // Descriptive name: Returns the second widget's alignment flags.
    int getWidgetAlignment() { return WidgetAlignment; }
    // Descriptive name: Stores the second widget's alignment flags.
    void setWidgetAlignment(int value) { WidgetAlignment = value; }
    // Descriptive name: Whether the second widget is aligned at the right.
    int isWidgetAlignedRight() { return WidgetAlignment & 1; }
    // Descriptive name: Whether the second widget is aligned at the left.
    int isWidgetAlignedLeft() { return (WidgetAlignment >> 1) & 1; }
    // Descriptive name: Whether the second widget is centred between left and right.
    int isWidgetCentredHorizontally() { return (WidgetAlignment & 3) == 0; }
    // Descriptive name: Whether the second widget is centred in both directions.
    int isWidgetCentred() { return WidgetAlignment == 0; }
    // Descriptive name: Whether the second widget is aligned at the top.
    int isWidgetAlignedTop() { return (WidgetAlignment >> 2) & 1; }
    // Descriptive name: Whether the second widget is aligned at the bottom.
    int isWidgetAlignedBottom() { return (WidgetAlignment >> 3) & 1; }
    // Descriptive name: Whether the second widget is centred between top and bottom.
    int isWidgetCentredVertically() { return (WidgetAlignment & 0xC) == 0; }
    virtual void update()
    {
        if (Active) {
            updateActivity();
        }
        if (Entry) {
            Entry->update();
        }
        if (Widget) {
            Widget->update();
        }
    }
    // Descriptive name: Whether this is an entry with a widget; 1 from cFE3DWEntry down.
    virtual int isEntry() { return 1; }

    // Descriptive name: The text or icon the entry shows.
    /* 0x110 */ cFE3DWidget* Entry;
    // Descriptive name: The second widget of the entry, shown beside the first.
    /* 0x114 */ cFE3DWidget* Widget;
    // Descriptive name: The space between the entry and its second widget.
    /* 0x118 */ float Spacing;
    // Descriptive name: How the entry is placed in its box, one bit for each side.
    /* 0x11C */ int EntryAlignment;
    // Descriptive name: The box the entry is placed in.
    /* 0x120 */ t4Vector EntryBox;
    // Descriptive name: How the second widget is placed in its box, one bit for each side.
    /* 0x130 */ int WidgetAlignment;
    // Descriptive name: The box the second widget is placed in.
    /* 0x140 */ t4Vector WidgetBox;
};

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

// Set the text of a text widget, from a string id and from a string (the empty string is a single zero word in .rodata).
// Descriptive name: Replaces a text box's text with the string that has the ID.
void setTextByID(cFE3DWidget* widget, int id);
// Descriptive name: Replaces a text box's text with an 8-bit string.
void setText(cFE3DWidget* widget, const char* string);

// The width and the height of a cell of the name entry. fe/fe3dstates_options defines it.
// Descriptive name: The size of a cell in the front end's name entry.
extern float kNameEntryCellSize;

#endif /* FE_FE3DWIDGETS_H */
