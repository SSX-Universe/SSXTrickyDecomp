#ifndef UNKNOWN_TU_00196128_H
#define UNKNOWN_TU_00196128_H

#include "math/vector.h"
#include "render/bxps2tex.h"
#include "render/font.h"

// A laid-out line of text: a font, the box it is drawn in and a 16-bit string, 0x1470 bytes. The class is named after
// its first function; no name for it is known. Its functions are out of line in the asm of bx/.
class cUnknown195FF0 {
public:
    cUnknown195FF0();
    // Descriptive name: no symbol is known for it. cFE3DWText::func_002B4E60 has it inlined three times: retail stores
    // both members through this+0x12C, the embedded object's address, instead of offsets from the widget.
    void setLineFlags(int first, int second)
    {
        Unknown20 = first;
        Unknown24 = second;
    }
    ~cUnknown195FF0() {}
    // Descriptive name: sets the two flags setAlign sets. Every caller passes true. Written in place, or through
    // setLineFlags, cStartScreenSingle::unknownSlot7 is 94.4%: retail stores Unknown24 first.
    void setCentred(bool centred)
    {
        Unknown24 = !centred;
        Unknown20 = centred;
    }
    // Descriptive name. draw centres each line if Unknown20 is set and aligns it right if Unknown24 is.
    // Retail stores 0 and then 1 to Unknown20 (0x001B778C, 0x001B7794 and 0x001BB5C4, 0x001BB5D8): it's inlined.
    void setAlign(int align)
    {
        Unknown20 = 0;
        Unknown24 = 0;
        if (align == 1) {
            Unknown20 = 1;
        } else if (align == 2) {
            Unknown24 = 1;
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
    float getLineHeight() { return Unknown14; }
    // Descriptive name: Sets the scale of the text.
    void setScale(float scale, float height);
    // Descriptive name: Splits the text into lines that fit the rectangle.
    int wrapText(int value);
    // Descriptive name: Returns the width of the widest line.
    int getWidth();
    // Descriptive name: Returns the height of all lines.
    int getHeight();

    /* 0x00 */ cFont* Unknown00;
    /* 0x04 */ float Unknown04;
    /* 0x08 */ float Unknown08;
    /* 0x0C */ float Unknown0C;
    /* 0x10 */ float Unknown10;
    /* 0x14 */ float Unknown14;
    /* 0x18 */ float Unknown18;
    /* 0x1C */ int Unknown1C;
    /* 0x20 */ bool Unknown20;
    /* 0x24 */ bool Unknown24;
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
    // Size 0x1470: draw reads a word per line here, and in func_001D3A88__12cSaveOverlay the next local
    // after an object at sp+0 is at sp+0x1470.
    // Descriptive name: The width of each line.
    /* 0x1270 */ int LineWidths[0x80]; // the width of each line
};

#endif
