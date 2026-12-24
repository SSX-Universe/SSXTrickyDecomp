#ifndef UI_TEXTBLOCK_H
#define UI_TEXTBLOCK_H

#include "math/vector.h"
#include "render/bxps2tex.h"
#include "render/font.h"

// Descriptive name: A text broken into lines for its box.
class cTextBlock {
public:
    cTextBlock();
    // Descriptive name: sets both flags of the lines' place, where setAlign takes one number.
    void setLineFlags(int first, int second)
    {
        Centred = first;
        RightAligned = second;
    }
    ~cTextBlock() {}
    // Descriptive name: centres the lines, or aligns them right. Every caller passes true.
    void setCentred(bool centred)
    {
        RightAligned = !centred;
        Centred = centred;
    }
    // Descriptive name: sets where the lines are: 1 centred, 2 at the right edge, else at the left edge.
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
    // Descriptive name: sets whether the text has a shadow.
    void setShadow(bool value) { HasShadow = value; }
    // Descriptive name: Resets the text, the scale and the line height.
    void init();
    // Descriptive name: Returns the number of lines of the text.
    int getNumLines();
    // Descriptive name: Draws the given number of characters, with a cursor if asked.
    void draw(int count, int cursor);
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
    int addText(const char* text);
    // Descriptive name: Sets the height of a line.
    void setLineHeight(float value);
    // Descriptive name: returns the height of a line.
    float getLineHeight() { return LineHeight; }
    // Descriptive name: Sets the scale of the text.
    void setScale(float scale, float height);
    // Descriptive name: Splits the text into lines that fit the rectangle. A word that goes to the next line can be measured
    // again there, before the words behind it.
    int wrapText(int remeasureWord);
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
    /* 0x28 */ float LineIndent;
    // Descriptive name: Where the first line was drawn.
    /* 0x2C */ int FirstLineX;
    /* 0x30 */ int FirstLineY;
    // Descriptive name: How far to the right drawVCentred draws the text.
    /* 0x34 */ float ShiftX;
    // Descriptive name: Multiplies the alpha.
    /* 0x38 */ float AlphaScale;
    // Descriptive name: The text's colour.
    /* 0x3C */ tARGB TextColour;
    // Descriptive name: The colour of a line that starts with a tilde.
    /* 0x4C */ tARGB HeadingColour;
    // Descriptive name: The shadow's colour.
    /* 0x5C */ tARGB ShadowColour;
    // Descriptive name: Whether the text has a shadow.
    /* 0x6C */ bool HasShadow;
    /* 0x70 */ unsigned short* Lines[0x80]; // descriptive name: the start of each line in SplitText
    // Descriptive name: The text, split into lines.
    /* 0x270 */ unsigned short SplitText[0x400];
    // Descriptive name: The text as it was given.
    /* 0xA70 */ unsigned short Text[0x400];
    // Descriptive name: The width of each line.
    /* 0x1270 */ int LineWidths[0x80];
};

// Descriptive name: The character that starts a heading in the scrolling text ('~').
extern unsigned short kHeadingMark[];

// Descriptive name: The character that starts a line the scrolling text leaves empty ('-').
extern unsigned short kBlankLineMark[];

#endif
