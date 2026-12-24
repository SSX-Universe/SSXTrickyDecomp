#ifndef UI_TEXTBLOCK_H
#define UI_TEXTBLOCK_H

#include "math/vector.h"
#include "render/bxps2tex.h"
#include "render/font.h"

// A text broken into lines for its box. The class's name and those of its members are descriptive.
class cTextBlock {
public:
    enum { kMaxLines = 128, kMaxLength = 1024 };

    cTextBlock();
    // Sets both flags of the lines' place, where setAlign takes one number.
    void setLineFlags(int first, int second)
    {
        Centred = first;
        RightAligned = second;
    }
    ~cTextBlock() {}
    // Centres the lines, or aligns them right. Every caller passes true.
    void setCentred(bool centred)
    {
        RightAligned = !centred;
        Centred = centred;
    }
    // Sets where the lines are: 1 centred, 2 at the right edge, else at the left edge.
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
    // Sets whether the text has a shadow.
    void setShadow(bool shadow) { HasShadow = shadow; }
    // Resets the text, the scale and the line height.
    void init();
    // Returns the number of lines of the text.
    int getNumLines();
    // Draws the given number of characters, with a cursor if asked.
    void draw(int count, int cursor);
    // Draws the text in its rectangle.
    void draw();
    // Draws the text in the middle of its rectangle.
    void drawCentred(int count, int cursor);
    // Draws the text centred between the top and bottom.
    void drawVCentred(int count, int cursor);
    // Drops the first line and moves the rest up by one.
    void scrollUp();
    // Empties the text.
    void clearText();
    // Sets the font of the text box.
    void setFont(cFont* font);
    // Sets the rectangle the text is wrapped to.
    void setRect(float x, float y, float width, float height);
    // Adds the text to the box and wraps it.
    int addText(const unsigned short* text);
    // Adds the text to the box and wraps it.
    int addText(const char* text);
    // Sets the height of a line.
    void setLineHeight(float height);
    // Returns the height of a line.
    float getLineHeight() { return LineHeight; }
    // Sets the scale of the text.
    void setScale(float scale, float height);
    // Splits the text into lines that fit the rectangle. A word that goes to the next line can be measured
    // again there, before the words behind it.
    int wrapText(int remeasureWord);
    // Returns the width of the widest line.
    int getWidth();
    // Returns the height of all lines.
    int getHeight();

    // The font of the text.
    /* 0x00 */ cFont* Font;
    // The left edge of the box.
    /* 0x04 */ float X;
    // The top edge of the box.
    /* 0x08 */ float Y;
    // The width of the box.
    /* 0x0C */ float Width;
    // The height of the box.
    /* 0x10 */ float Height;
    // The height of a line.
    /* 0x14 */ float LineHeight;
    // The scale of the text.
    /* 0x18 */ float TextScale;
    // The first line that is drawn.
    /* 0x1C */ int FirstLine;
    // Whether the lines are centred.
    /* 0x20 */ bool Centred;
    // Whether the lines end at the right edge.
    /* 0x24 */ bool RightAligned;
    // How far every line but the first starts to the right.
    /* 0x28 */ float LineIndent;
    // Where the first line was drawn.
    /* 0x2C */ int FirstLineX;
    /* 0x30 */ int FirstLineY;
    // How far to the right drawVCentred draws the text.
    /* 0x34 */ float ShiftX;
    // Multiplies the alpha.
    /* 0x38 */ float AlphaScale;
    // The text's colour.
    /* 0x3C */ tARGB TextColour;
    // The colour of a line that starts with a tilde.
    /* 0x4C */ tARGB HeadingColour;
    // The shadow's colour.
    /* 0x5C */ tARGB ShadowColour;
    // Whether the text has a shadow.
    /* 0x6C */ bool HasShadow;
    /* 0x70 */ unsigned short* Lines[kMaxLines]; // the start of each line in SplitText
    // The text, split into lines.
    /* 0x270 */ unsigned short SplitText[kMaxLength];
    // The text as it was given.
    /* 0xA70 */ unsigned short Text[kMaxLength];
    // The width of each line.
    /* 0x1270 */ int LineWidths[kMaxLines];
};

// Descriptive name: The character that starts a heading in the scrolling text ('~').
extern unsigned short kHeadingMark[];

// Descriptive name: The character that starts a line the scrolling text leaves empty ('-').
extern unsigned short kBlankLineMark[];

#endif
