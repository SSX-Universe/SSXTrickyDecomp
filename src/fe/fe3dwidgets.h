#ifndef FE_FE3DWIDGETS_H
#define FE_FE3DWIDGETS_H

#include "fe/fe3dwidget.h"
#include "ui/textblock.h"
#include "render/font.h"
#include "render/bxps2tex.h"

// The front end's widgets. The class names come from the RTTI, the other names are descriptive.

// Descriptive names, after what each is drawn for: the front end's pictures (cFE3DIcon::Texture). The others stay numbers.
enum tFrontEndPicture {
    kFEPicture_Plain = -5, // an area of one colour
    // The two panels of a screen are drawn in halves: an edge, and the area next to it.
    kFEPicture_TopPanelEdgeLeft = 0x05,
    kFEPicture_TopPanelEdgeRight = 0x06,
    kFEPicture_BottomPanelEdgeLeft = 0x07,
    kFEPicture_BottomPanelEdgeRight = 0x08,
    kFEPicture_BottomPanelLeft = 0x0B,
    kFEPicture_BottomPanelRight = 0x0C,
    kFEPicture_TopPanelLeft = 0x0D,
    kFEPicture_TopPanelRight = 0x0E,
    // The edges of a dialog at the top of the screen, and of one in its middle.
    kFEPicture_TopDialogBottomLeft = 0x11,
    kFEPicture_TopDialogBottomRight = 0x12,
    kFEPicture_DialogBottomLeft = 0x15,
    kFEPicture_DialogBottomRight = 0x16,
    kFEPicture_DialogTopLeft = 0x17,
    kFEPicture_DialogTopRight = 0x18,
    kFEPicture_OptionBarEmpty = 0x19,
    kFEPicture_OptionBarFilled = 0x1A,
    kFEPicture_RankReached = 0x1B,
    kFEPicture_Rank = 0x1C, // one the rider still has to reach
    kFEPicture_BarFilled = 0x1D,
    kFEPicture_BarEnd = 0x1E,
    kFEPicture_BarEmpty = 0x1F,
    kFEPicture_TitleEnd = 0x20, // the right end of the bar behind a screen's title
    kFEPicture_TitleBar = 0x21,
    kFEPicture_ProfileEdge = 0x28,
    kFEPicture_TrickBookFrame = 0x29,
    kFEPicture_LetterCursor = 0x2A,
    kFEPicture_TrickNameBack = 0x2B,
    kFEPicture_NameEdge = 0x2C, // an end of the bar behind the name that is typed
    kFEPicture_TrickCursor = 0x2E,
    kFEPicture_DVDBackground = 0x2F,
    kFEPicture_DVDLogo = 0x30,
    kFEPicture_DVDPulsing0 = 0x31, // the four pictures at the bottom that grow and shrink
    kFEPicture_DVDPulsing1 = 0x32,
    kFEPicture_DVDPulsing2 = 0x33,
    kFEPicture_DVDPulsing3 = 0x34,
    kFEPicture_DVDArrow = 0x35,
    kFEPicture_DVDPlaying = 0x37,
    kFEPicture_MedalBronze = 0x38,
    kFEPicture_MedalSilver = 0x39,
    kFEPicture_MedalGold = 0x3A,
    kFEPicture_DeleteKey = 0x3B, // of the name entry
    kFEPicture_TrickBookTile = 0x3C,
    kFEPicture_Controller = 0x3D,
    kFEPicture_Circle = 79,
    kFEPicture_Triangle = 80,
    kFEPicture_Cross = 81,
    kFEPicture_Square = 82,
    // The DVD screen's: one for each entry of its menu, then one for each rider whose voice is known.
    kFEPicture_DVDSSX = 0x68,
    kFEPicture_DVDTracks = 0x69,
    kFEPicture_DVDTricks = 0x6A,
    kFEPicture_DVDCharacters = 0x6B,
    kFEPicture_DVDVoices = 0x6C,
    kFEPicture_DVDMusic = 0x6D,
    kFEPicture_DVDAudio = 0x6E,
    kFEPicture_DVDJukebox = 0x6F,
    kFEPicture_DVDDemos = 0x70,
    kFEPicture_DVDEddie = 0x71,
    kFEPicture_DVDLuther = 0x72,
    kFEPicture_DVDMac = 0x73,
    kFEPicture_DVDMoby = 0x74,
    kFEPicture_DVDZoe = 0x75,
    kFEPicture_DVDElise = 0x76,
    kFEPicture_DVDPsymon = 0x77,
    kFEPicture_DVDSeeiah = 0x78,
    kFEPicture_DVDBrodi = 0x79,
    kFEPicture_DVDMarisol = 0x7A,
    kFEPicture_TrickVideo = 0x7B, // the picture that the trick book's movies are drawn into
    // These are loaded again for each rider: the pictures of the profile's pages, and those of the trick book in the same places.
    kFEPicture_ProfileBiography = 0x7C,
    kFEPicture_ProfileStatus = 0x7D, // the backstory's too
    kFEPicture_ProfileBests = 0x7E,
    kFEPicture_ProfileInterview = 0x7F,
    kFEPicture_FirstTrick = 0x7C,
    kFEPicture_TrickBookPortrait = 0x86,
};

// A widget that draws a text that is broken into lines. Size at least 0x159C.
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
    virtual void getSize(t4Vector* out);
    // Descriptive name: Stores the flag that makes render draw a black copy 2 pixels off first.
    void setShadow(bool value)
    {
        Shadow = value;
        TextLayout.HasShadow = value;
    }
    // Descriptive name: returns how the lines are aligned.
    int getAlign() { return Alignment; }

    // Descriptive name: Clears the text box, sets the text, marks it as Unicode and clears the string ID.
    void setUnicodeString(const unsigned short* text);
    // Descriptive name: Fills the text box with a Unicode text.
    void setUnicodeStringPrivate(const unsigned short* text);
    // Descriptive name: Looks the string up by its ID, sets it, keeps the ID and marks it as Unicode.
    void setUnicodeStringByID(int id);
    // Descriptive name: Sets the 8-bit text, clears the Unicode flag and the string ID.
    void setAsciiString(const char* text);
    // Descriptive name: sets how the lines are aligned: 0 in the middle, 1 left, 2 right.
    void setAlign(int value)
    {
        if (value == 0) {
            TextLayout.setLineFlags(1, 0);
        } else if (value == 1) {
            TextLayout.setLineFlags(0, 0);
        } else {
            TextLayout.setLineFlags(0, 1);
        }
        Alignment = value;
    }
    virtual void setColour(const tARGB& value)
    {
        Colour = value;
        TextLayout.TextColour = tARGB(Colour);
    }
    // Descriptive names: whether format measures a word again that goes to a new line (wrapText).
    int getRemeasureWord() { return RemeasureWord; }
    void setRemeasureWord(bool value) { RemeasureWord = value; }
    virtual void format()
    {
        TextLayout.setRect(Position.Vector.X, Position.Vector.Y, Size.Vector.X, Size.Vector.Y);
        TextLayout.wrapText(RemeasureWord);
    }
    virtual void setSize(const t4Vector& value)
    {
        Size = value;
        TextLayout.setRect(Position.Vector.X, Position.Vector.Y, Size.Vector.X, Size.Vector.Y);
        TextLayout.wrapText(RemeasureWord);
    }
    virtual void moveBy(const t4Vector& value)
    {
        t4Vector offset = value;
        offset.Vector.W = 0;
        Position += offset;
        TextLayout.setRect(Position.Vector.X, Position.Vector.Y, Size.Vector.X, Size.Vector.Y);
    }
    // Descriptive name: whether there is no text.
    int isEmpty() { return TextLayout.Text[0] == 0; }
    // Descriptive name: sets the scale of the text.
    void setTextScale(float value) { TextLayout.setScale(value, TextLayout.getLineHeight()); }
    // Descriptive name: sets the height of the text's lines.
    void setLineHeight(float value) { TextLayout.setLineHeight(value); }
    // Descriptive name: Whether this is a text box; only cFE3DWText returns 1.
    virtual int isText() { return 1; }

    // Descriptive name: The font of the text.
    /* 0x110 */ cFont* Font;
    // Descriptive name: Whether the text has a shadow.
    /* 0x114 */ int Shadow;
    /* 0x118 */ int Alignment;
    /* 0x11C */ bool RemeasureWord;
    /* 0x120 */ int IsUnicode;
    /* 0x124 */ int TextID;
    /* 0x128 */ int Unknown128;
    // Descriptive name: The text broken into lines for its box.
    /* 0x12C */ cTextBlock TextLayout;
};

// A widget that draws one line of text, of 8-bit or 16-bit characters. It doesn't copy the text. Size 0x130.
class cFE3DWSingleLineText : public cFE3DWidget {
public:
    cFE3DWSingleLineText(cFE3DState* state, cFE3DWidget* parent, cFont* font);
    cFE3DWSingleLineText() {}
    virtual ~cFE3DWSingleLineText();
    virtual void renderText();
    virtual void update();
    virtual void getSize(t4Vector* out);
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
    // Descriptive name: Stores the flag that makes render draw a black copy 2 pixels off first.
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
    // Descriptive name, like getText: the same function twice, and nothing calls this one.
    const void* getRawText() { return Text; }
    // Descriptive name: the text, of either kind of characters (isUnicode).
    const void* getText() { return Text; }
    // Descriptive name: whether this is a line of text.
    virtual int isSingleLineText() { return 1; }

    // Descriptive name: The font of the text.
    /* 0x110 */ cFont* Font;
    // Descriptive name: Whether the text has a shadow.
    /* 0x114 */ bool Shadow;
    // Descriptive name: The scale of the text.
    /* 0x118 */ float TextScale;
    // Descriptive name: Whether the text has 16-bit characters.
    /* 0x11C */ int IsWideText;
    // Descriptive name: The ID of the string, -1 if the text was given directly.
    /* 0x120 */ int TextID;
    // Descriptive name: The text.
    /* 0x124 */ const void* Text;
};

// A line of text that keeps its own copy of the text. Size 0x330.
class cFE3DWBufferedSingleLineText : public cFE3DWSingleLineText {
public:
    cFE3DWBufferedSingleLineText()
        : cFE3DWSingleLineText(0, 0, 0)
    {
    }
    cFE3DWBufferedSingleLineText(cFE3DState* state, cFE3DWidget* parent, cFont* font)
        : cFE3DWSingleLineText(state, parent, font)
    {
        Buffer[0] = 0;
    }
    virtual ~cFE3DWBufferedSingleLineText() {}
    // Descriptive name: Stores the text, marks it as Unicode and clears the string ID.
    virtual void setUnicodeString(const unsigned short* text);
    // Descriptive name: Looks the string up by its ID, stores it with the ID and marks it as Unicode.
    virtual void setUnicodeStringByID(int id);
    // Descriptive name: Stores the text, marks it as not Unicode and clears the string ID.
    virtual void setAsciiString(const char* text);
    // Descriptive name: whether this is a line that keeps its text.
    virtual int isBufferedText() { return 1; }

    // Descriptive name: The copy of the text.
    /* 0x130 */ unsigned short Buffer[256];
};

// A line of text whose first word has a colour of its own. Size at least 0x144.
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
    // Descriptive name: returns the first word's colour.
    tARGB* getFirstWordColour() { return &FirstWordColour; }
    virtual void getSize(t4Vector* out);
    // Descriptive name: sets the first word's colour.
    void setFirstWordColour(tARGB value) { FirstWordColour = value; }

    // Descriptive name: finds the first space in the text.
    void findFirstSpace();
    virtual void format()
    {
        cFE3DWSingleLineText::format();
        findFirstSpace();
    }
    // Descriptive name: Whether this is a coloured text; only cFE3DWColouredText returns 1.
    virtual int isColouredText() { return 1; }

    // Descriptive name: The colour of the first word.
    /* 0x130 */ tARGB FirstWordColour;
    // Descriptive name: How many characters the first word has, -1 if there is no space.
    /* 0x140 */ int FirstWordLength;
};

// A widget that draws one icon. Size 0x120.
class cFE3DIcon : public cFE3DWidget {
public:
    cFE3DIcon() {}
    cFE3DIcon(cFE3DState* state, cFE3DWidget* parent)
        : cFE3DWidget(state, parent),
          Texture(-1),
          PictureFlags(0)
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
    void showPulsing(int icon, int duration, float x, float y);
    // Descriptive names: makes the icon an arrow that says there is an entry before or after this one.
    void showPreviousArrow();
    void showNextArrow();
    // Descriptive names: the same for arrows up and down. It is the arrow to the left, turned.
    void showUpArrow();
    void showDownArrow();
    // Descriptive name: Stores the number of the picture that render draws.
    void setTexture(int value) { Texture = value; }
    // Descriptive name: sets the flags that the picture is drawn with.
    void setPictureFlags(int value) { PictureFlags = value; }
    // Descriptive name: Whether this is an icon; 1 from cFE3DIcon down.
    virtual int isIcon() { return 1; }

    // Descriptive name: The number of the picture the icon shows, -1 for none.
    /* 0x110 */ int Texture;
    /* 0x114 */ int PictureFlags;
};

// An icon that is repeated over its area. Size at least 0x128.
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

// Descriptive name: the way a progress bar grows.
enum tBarDirection {
    kBar_Right = 0,
    kBar_Left = 1,
    kBar_Up = 2,
    kBar_Down = 3
};

// A bar that shows a value and lets the player change it. A limit of -9999 is none. Size 0x190.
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
    virtual int onInput(const cFE3DInput* message);
    cFE3DProgressBar(cFE3DState* state, cFE3DWidget* parent)
        : cFE3DWidget(state, parent),
          StartColour(1.0f, 1.0f, 1.0f, 0.0f),
          EndColour(1.0f, 1.0f, 1.0f, 0.0f),
          EmptyColour(1.0f, 0.2f, 0.2f, 0.2f),
          LimitColour(1.0f, 1.0f, 0.0f, 0.0f),
          Maximum(100.0f),
          Minimum(0.0f),
          UpperLimit(-9999.0f),
          LowerLimit(-9999.0f),
          Value(0.0f),
          Step(1.0f),
          Direction(kBar_Right),
          EmptyPicture(-1),
          EndPicture(-1),
          FilledPicture(-1),
          EmptyTileU(1.0f),
          EmptyTileV(1.0f),
          FilledTileU(1.0f),
          FilledTileV(1.0f),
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
    // Descriptive name: Returns the way the bar grows, a tBarDirection.
    int getDirection() { return Direction; }
    // Descriptive name: Returns the bar's width.
    float getWidth() { return Size.Vector.X; }
    // Descriptive name: Returns the bar's height.
    float getHeight() { return Size.Vector.Y; }
    // Descriptive names: the pictures of the empty bar, of its end and of the filled part.
    int getEmptyPicture() { return EmptyPicture; }
    int getEndPicture() { return EndPicture; }
    int getFilledPicture() { return FilledPicture; }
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
    void setStartColour(const tARGB& value) { StartColour = value; }
    // Descriptive name: Stores the colour that the bar has at its maximum.
    void setEndColour(const tARGB& value) { EndColour = value; }
    // Descriptive name: sets the colour of the empty bar.
    void setEmptyColour(const tARGB& value) { EmptyColour = value; }
    // Descriptive name: sets the colour of the part up to the upper limit.
    void setLimitColour(const tARGB& value) { LimitColour = value; }
    // Descriptive name: Stores the way the bar grows, a tBarDirection.
    void setDirection(int value) { Direction = value; }
    // Descriptive name: Sets the bar's width.
    void setWidth(float x) { setSize(x, Size.Vector.Y, 0.0f, 0.0f); }
    // Descriptive name: Sets the bar's height.
    void setHeight(float y) { setSize(Size.Vector.X, y, 0.0f, 0.0f); }
    // Descriptive names: set those pictures.
    void setEmptyPicture(int value) { EmptyPicture = value; }
    void setEndPicture(int value) { EndPicture = value; }
    void setFilledPicture(int value) { FilledPicture = value; }
    // Descriptive names: how often the pictures repeat across and down.
    void setEmptyTileUV(float x, float y)
    {
        EmptyTileU = x;
        EmptyTileV = y;
    }
    void setFilledTileUV(float x, float y)
    {
        FilledTileU = x;
        FilledTileV = y;
    }
    virtual void format() { placeArrows(); }
    // Descriptive name: Whether this is a progress bar; only cFE3DProgressBar returns 1.
    virtual int isProgressBar() { return 1; }

    // Descriptive name: The colour of the bar's start.
    /* 0x110 */ tARGB StartColour;
    // Descriptive name: The colour of the bar's end.
    /* 0x120 */ tARGB EndColour;
    /* 0x130 */ tARGB EmptyColour; // the empty bar's colour
    /* 0x140 */ tARGB LimitColour; // the colour of the part up to the upper limit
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
    // Descriptive name: The way the bar grows, a tBarDirection.
    /* 0x168 */ int Direction;
    /* 0x16C */ int EmptyPicture; // the empty bar's picture
    /* 0x170 */ int EndPicture; // the picture at the end of the bar, -1 for none
    /* 0x174 */ int FilledPicture; // the filled part's picture
    /* 0x178 */ float EmptyTileU; // how often the empty bar's picture repeats across
    /* 0x17C */ float EmptyTileV; // and down
    /* 0x180 */ float FilledTileU; // how often the filled part's picture repeats across
    /* 0x184 */ float FilledTileV; // and down
    // Descriptive name: The arrow at the end that lowers the value.
    /* 0x188 */ cFE3DWidget* DecreaseArrow;
    // Descriptive name: The arrow at the end that raises the value.
    /* 0x18C */ cFE3DWidget* IncreaseArrow;
};

// An entry of a menu: a widget and, beside it, a second one if there is one.
class cFE3DWEntry : public cFE3DWidget {
public:
    cFE3DWEntry() {}
    cFE3DWEntry(cFE3DState* state, cFE3DWidget* parent, int entryAlignment, int widgetAlignment)
        : cFE3DWidget(state, parent),
          Entry(0),
          Widget(0),
          Spacing(15.0f),
          EntryAlignment(entryAlignment),
          EntryBox(0.0f, 0.0f, 0.0f, 1.0f),
          WidgetAlignment(widgetAlignment),
          WidgetBox(0.0f, 0.0f, 0.0f, 1.0f)
    {
    }
    virtual ~cFE3DWEntry() { destroyListNode(); }
    virtual void destroyListNode();
    // Descriptive name: Stores the active flag that isActive returns; groups pass it on.
    virtual void setActive(int value);
    // Descriptive name: Stores the visible flag that isVisible returns.
    virtual void setVisible(bool value);
    virtual void setColour(const tARGB& value);
    virtual void renderText();
    // Descriptive name: Returns the pair's first widget.
    cFE3DWidget* getEntry() { return Entry; }
    virtual void moveBy(const t4Vector& value);
    // Descriptive name: Deletes the pair's old first widget and stores the new one.
    void setEntry(cFE3DWidget* value)
    {
        if (Entry) {
            delete Entry;
        }
        Entry = value;
    }
    virtual int onInput(const cFE3DInput* message);
    // Descriptive name: Stores the focus flag and updates the colour.
    virtual void setFocus(int value);
    // Descriptive name: Stores the enabled flag and updates the colour.
    virtual void setEnabled(int value);
    // Descriptive name: Sets the colour used while the widget is focused and enabled.
    virtual void setFocusedColour(const tARGB& value);
    // Descriptive name: Sets the colour used while the widget is enabled without the focus.
    virtual void setUnfocusedColour(const tARGB& value);
    // Descriptive name: Sets the colour used while the widget is disabled without the focus.
    virtual void setDisabledColour(const tARGB& value);
    // Descriptive name: Sets the colour used while the widget is disabled and focused.
    virtual void setDisabledFocusedColour(const tARGB& value);
    virtual void getExtent(t4Vector* min, t4Vector* max);
    virtual void getSize(t4Vector* out);
    virtual void format();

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
    int isEntryCentred() { return EntryAlignment == kAlignCentre; }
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
    int isWidgetCentred() { return WidgetAlignment == kAlignCentre; }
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

// Descriptive name: Replaces a text box's text with the string that has the ID.
void setTextByID(cFE3DWidget* widget, int id);
// Descriptive name: Replaces a text box's text with an 8-bit string.
void setText(cFE3DWidget* widget, const char* string);

// Descriptive name: The size of a cell in the front end's name entry. fe/fe3dstates_options defines it.
extern float kNameEntryCellSize;

#endif /* FE_FE3DWIDGETS_H */
