#ifndef UI_TEXTBLOCK_H
#define UI_TEXTBLOCK_H

#include "math/vector.h"
#include "render/bxps2tex.h"
#include "render/font.h"

// A laid-out line of text: a font, the box it is drawn in and a 16-bit string, 0x1470 bytes. The class is named after
// its first function; no name for it is known. Its functions are out of line in the asm of bx/.
// Descriptive name: A text broken into lines for its box.
class cTextBlock {
public:
    cTextBlock();
    // Descriptive name: no symbol is known for it. cFE3DWText::setAlign has it inlined three times: retail stores
    // both members through this+0x12C, the embedded object's address, instead of offsets from the widget.
    void setLineFlags(int first, int second)
    {
        Centred = first;
        RightAligned = second;
    }
    ~cTextBlock() {}
    // Descriptive name: sets the two flags setAlign sets. Every caller passes true. Written in place, or through
    // setLineFlags, cStartScreenSingle::unknownSlot7 is 94.4%: retail stores RightAligned first.
    void setCentred(bool centred)
    {
        RightAligned = !centred;
        Centred = centred;
    }
    // Descriptive name. draw centres each line if Centred is set and aligns it right if RightAligned is.
    // Retail stores 0 and then 1 to Centred (0x001B778C, 0x001B7794 and 0x001BB5C4, 0x001BB5D8): it's inlined.
    void setAlign(int align)
    {
        Centred = 0;
        RightAligned = 0;
        if (align == 1) {
            Centred = 1;
        } else if (align == 2) {
            RightAligned = 1;
        }
    }
    // Descriptive name. Inlined where the overlays set it (renderFront of cHiScoreRecordOverlay and of
    // cPointDistributionOverlay): retail stores through the address of the object.
    void setUnknown6C(bool value) { HasShadow = value; }
    // Descriptive name: Resets the text, the scale and the line height.
    void init(); // sets every member to its default
    // Descriptive name: Returns the number of lines of the text.
    int getNumLines(); // how many lines the text has
    // Descriptive name: Draws the given number of characters, with a cursor if asked.
    void draw(int count, int cursor); // draws up to count characters (-1: all of them)
    // Descriptive name: Draws the text in its rectangle.
    void draw();
    // Descriptive name: Draws the text in the middle of its rectangle.
    void drawCentred(int count, int cursor);
    // Descriptive name: Draws the text centred between the top and bottom.
    void drawVCentred(int count, int cursor);
    // Descriptive name: Drops the first line and moves the rest up by one.
    void scrollUp();
    // Descriptive name: Empties the text.
    void clearText();
    // Descriptive name: Sets the font of the text box.
    void setFont(cFont* font);
    // Descriptive name: Sets the rectangle the text is wrapped to.
    void setRect(float x, float y, float width, float height);
    // Descriptive name: Adds the text to the box and wraps it.
    int addText(const unsigned short* text);
    // Descriptive name: Adds the text to the box and wraps it.
    int addText(const char* text); // widens the string first
    // Descriptive name: Sets the height of a line.
    void setLineHeight(float value);
    // Descriptive name: returns the height of a line. Inlined in cFE3DWText::func_002B4CC8: retail reads the member through the
    // object's address.
    float getLineHeight() { return LineHeight; }
    // Descriptive name: Sets the scale of the text.
    void setScale(float scale, float height);
    // Descriptive name: Splits the text into lines that fit the rectangle.
    int wrapText(int value);
    // Descriptive name: Returns the width of the widest line.
    int getWidth();
    // Descriptive name: Returns the height of all lines.
    int getHeight();

    // Descriptive name: The font of the text.
    /* 0x00 */ cFont* Font;
    // Descriptive name: The left edge of the box.
    /* 0x04 */ float X;
    // Descriptive name: The top edge of the box.
    /* 0x08 */ float Y;
    // Descriptive name: The width of the box.
    /* 0x0C */ float Width;
    // Descriptive name: The height of the box.
    /* 0x10 */ float Height;
    // Descriptive name: The height of a line.
    /* 0x14 */ float LineHeight;
    // Descriptive name: The scale of the text.
    /* 0x18 */ float TextScale;
    // Descriptive name: The first line that is drawn.
    /* 0x1C */ int FirstLine;
    // Descriptive name: Whether the lines are centred.
    /* 0x20 */ bool Centred;
    // Descriptive name: Whether the lines end at the right edge.
    /* 0x24 */ bool RightAligned;
    // Descriptive name: How far every line but the first starts to the right.
    /* 0x28 */ float LineIndent; // how far every line but the first starts to the right
    // Descriptive name: Where the first line was drawn.
    /* 0x2C */ int FirstLineX; // where the first line was drawn
    /* 0x30 */ int Unknown30;
    /* 0x34 */ float Unknown34; // how far to the right drawVCentred draws the text
    // Descriptive name: Multiplies the alpha.
    /* 0x38 */ float AlphaScale; // multiplies the alpha
    // Descriptive name: The text's colour.
    /* 0x3C */ tVec4F TextColour; // the colour (cFE3DWText slot 9 sets it)
    // Descriptive name: The colour of a line that starts with a tilde.
    /* 0x4C */ tARGB HeadingColour; // the colour of a line that starts with a tilde
    // Descriptive name: The shadow's colour.
    /* 0x5C */ tARGB ShadowColour; // the shadow's colour
    // Descriptive name: Whether the text has a shadow.
    /* 0x6C */ bool HasShadow; // whether the text has a shadow
    /* 0x70 */ unsigned short* Lines[0x80]; // descriptive name: the start of each line in Unknown270
    // Descriptive name: The text, split into lines.
    /* 0x270 */ unsigned short SplitText[0x400]; // the string, split into lines
    // Descriptive name: The text as it was given.
    /* 0xA70 */ unsigned short Text[0x400]; // the string
    // Size 0x1470: draw reads a word per line here, and in drawCardWarning__12cSaveOverlay the next local
    // after an object at sp+0 is at sp+0x1470.
    // Descriptive name: The width of each line.
    /* 0x1270 */ int LineWidths[0x80]; // the width of each line
};

// Descriptive name: The character that starts a heading in the scrolling text ('~').
extern unsigned short kHeadingMark[];

// Descriptive name: The character that starts a line the scrolling text leaves empty ('-').
extern unsigned short kBlankLineMark[];

#endif
