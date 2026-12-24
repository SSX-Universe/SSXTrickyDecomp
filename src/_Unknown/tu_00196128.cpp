#include "common.h"
#ifdef SKIP_ASM
#include "gamevecdelete.h"
#include "bx/appman.h"
#include "ai/boarder.h"
#include "ui/resultsoverlay.h"
#endif
#include "math/eamath.h"
#include "render/unknown337fe8.h"
#include "_Unknown/tu_0017CC48.h"
#include "_Unknown/tu_00196128.h"
#include "realmem.h"
#include "ui/overlayman_callees.h"
#include "string.h"

// Adds src to the end of dest (a 16-bit strcat).
void appendText(unsigned short* dest, const unsigned short* src);
// Descriptive name: A space as a wide string.
extern unsigned short kWideSpace[];

INCLUDE_RODATA("_Unknown/tu_00196128", D_0038AAD0);

INCLUDE_ASM("_Unknown/tu_00196128", __10cTextBlock);
#ifdef SKIP_ASM
#include "ui/overlaycolours.h"
#include "ui/overlaydefaults.h"
cTextBlock::cTextBlock()
{
    init();
}
#endif

INCLUDE_ASM("_Unknown/tu_00196128", draw__10cTextBlockii);
#ifdef SKIP_ASM
// Draws the lines from FirstLine on, up to count characters in all (-1: every one), with a blinking cursor after
// each line if asked.
void cTextBlock::draw(int count, int cursor)
{
    int drawn = 0;
    float y = Y;
    for (int i = FirstLine; i < 0x80 && Lines[i]; i++) {
        float x = X;
        if (Centred) {
            x += Width * 0.5f - LineWidths[i] * 0.5f;
        } else if (RightAligned) {
            x += Width - LineWidths[i];
        } else if (i) {
            x += LineIndent;
        }
        if (*Lines[i]) {
            int length = textLength(Lines[i]);
            int n;
            if (count == -1) {
                drawn += length;
                n = -1;
            } else {
                int left = count - drawn;
                if (left < length) {
                    n = left;
                    drawn += n;
                } else {
                    n = length;
                    drawn += n;
                }
            }
            gShapeRenderer.setColour(reinterpret_cast<const tARGB&>(TextColour));
            gShapeRenderer.scaleAlpha(AlphaScale);
            if (cursor) {
                cCursorTextPrinter text;
                text.setFont(Font);
                text.drawTypedWithCursor(0, TextScale, x, y, Lines[i], n, HasShadow, 1);
            } else {
                cTextPrinter text;
                text.setFont(Font);
                text.drawTyped(0, TextScale, x, y, Lines[i], n, HasShadow, 1);
            }
            if (i == FirstLine) {
                FirstLineX = EA::Math::floatToInt(x);
                Unknown30 = EA::Math::floatToInt(y);
            }
        }
        y += LineHeight;
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00196128", draw__10cTextBlock);
#ifdef SKIP_ASM
// Draws the lines from FirstLine on through the font itself; one that starts with a tilde is drawn in red.
void cTextBlock::draw()
{
    float y = Y;
    for (int i = FirstLine; i < 0x80 && Lines[i]; i++) {
        float x = X;
        if (Centred) {
            x += Width * 0.5f - LineWidths[i] * 0.5f;
        } else if (RightAligned) {
            x += Width - LineWidths[i];
        } else if (i) {
            x += LineIndent;
        }
        const unsigned short* line = Lines[i];
        if (*line) {
            bool marked = *line == '~';
            const unsigned short* text = marked ? line + 1 : line;
            if (HasShadow) {
                gShapeRenderer.setColour(ShadowColour);
                Font->text(x + 2.0f, y + 2.0f, text, TextScale);
            }
            if (marked) {
                HeadingColour = tARGB(1.0f, 0.0f, 0.0f, 1.0f);
                gShapeRenderer.setColour(HeadingColour);
            } else {
                gShapeRenderer.setColour(reinterpret_cast<const tARGB&>(TextColour));
            }
            Font->text(x, y, text, TextScale);
            if (i == FirstLine) {
                FirstLineX = EA::Math::floatToInt(x);
                Unknown30 = EA::Math::floatToInt(y);
            }
        }
        y += LineHeight;
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00196128", drawCentred__10cTextBlockii);
#ifdef SKIP_ASM
// Draws the text in the middle of its box.
void cTextBlock::drawCentred(int count, int cursor)
{
    if (getNumLines()) {
        float y = Y;
        float x = X;
        float height = LineHeight * (getNumLines() - 1) + Font->MaxCharHeight;
        if (height < Height) {
            Y += (Height - height) * 0.5f;
        }
        float width = getWidth();
        if (!Centred && !RightAligned && width < Width) {
            X += (Width - width) * 0.5f;
        }
        draw(count, cursor);
        Y = y;
        X = x;
    } else {
        draw(count, cursor);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00196128", drawVCentred__10cTextBlockii);
#ifdef SKIP_ASM
// Draws the text Unknown34 to the right, in the middle of its box from top to bottom.
void cTextBlock::drawVCentred(int count, int cursor)
{
    if (getNumLines()) {
        float y = Y;
        float x = X;
        float height = LineHeight * (getNumLines() - 1) + Font->MaxCharHeight;
        if (height < Height) {
            Y += (Height - height) * 0.5f;
        }
        X += Unknown34;
        draw(count, cursor);
        Y = y;
        X = x;
    } else {
        float x = X;
        X += Unknown34;
        draw(count, cursor);
        X = x;
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00196128", init__10cTextBlock);
#ifdef SKIP_ASM
void cTextBlock::init()
{
    SplitText[0] = 0;
    Text[0] = 0;
    Centred = 0;
    RightAligned = 0;
    TextColour = tVec4F(1.0f, 1.0f, 1.0f, 1.0f);
    ShadowColour = tARGB(1.0f, 0.0f, 0.0f, 0.0f);
    HasShadow = 1;
    X = 0.0f;
    Y = 0.0f;
    Width = 100.0f;
    Height = 100.0f;
    setLineHeight(9.0f);
    FirstLine = 0;
    TextScale = 1.0f;
    AlphaScale = 1.0f;
    LineIndent = 0.0f;
    Unknown34 = 0.0f;
    for (int i = 0; i < 0x80; i++) {
        Lines[i] = 0;
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00196128", clearText__10cTextBlock);
#ifdef SKIP_ASM
// Empties the text.
void cTextBlock::clearText()
{
    SplitText[0] = 0;
    Text[0] = 0;
    for (int i = 0; i < 0x80; i++) {
        Lines[i] = 0;
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00196128", setFont__10cTextBlockP5cFont);
#ifdef SKIP_ASM
// Sets the font, with lines three units higher than its characters.
void cTextBlock::setFont(cFont* font)
{
    Font = font;
    setLineHeight(font->MaxCharHeight + 3.0f);
    wrapText(0);
}
#endif

INCLUDE_ASM("_Unknown/tu_00196128", setRect__10cTextBlockffff);
#ifdef SKIP_ASM
void cTextBlock::setRect(float x, float y, float width, float height)
{
    X = x;
    Y = y;
    Width = width;
    Height = height;
}
#endif

INCLUDE_ASM("_Unknown/tu_00196128", addText__10cTextBlockPCUs);
#ifdef SKIP_ASM
// Adds to the text, after a space unless it ends with a backslash (which starts a new line).
int cTextBlock::addText(const unsigned short* text)
{
    if (Text[0]) {
        if (Text[textLength(Text) - 1] != '\\') {
            appendText(Text, kWideSpace);
        }
        appendText(Text, text);
    } else {
        copyText(Text, text);
    }
    FirstLine = 0;
    return wrapText(0);
}
#endif

INCLUDE_ASM("_Unknown/tu_00196128", addText__10cTextBlockPCc);
#ifdef SKIP_ASM
// Sets the text from a string of bytes; the copy has no room for the terminator.
int cTextBlock::addText(const char* text)
{
    int length = func_002FD260(text);
    if (length <= 0) {
        return wrapText(0);
    }
    unsigned short* wide = new ("temp", 0x10) unsigned short[length];
    widenText(wide, text);
    int result = addText(wide);
    delete[] wide;
    return result;
}
#endif

INCLUDE_ASM("_Unknown/tu_00196128", setLineHeight__10cTextBlockf);
#ifdef SKIP_ASM
// Sets the height of a line.
void cTextBlock::setLineHeight(float value)
{
    LineHeight = value;
}
#endif

INCLUDE_ASM("_Unknown/tu_00196128", setScale__10cTextBlockff);
#ifdef SKIP_ASM
// Sets the text's scale, and the height of a line as a part of the font's.
void cTextBlock::setScale(float scale, float height)
{
    TextScale = scale;
    setLineHeight((Font->MaxCharHeight + 3.0f) * height);
}
#endif

INCLUDE_ASM("_Unknown/tu_00196128", wrapText__10cTextBlocki);
#ifdef SKIP_ASM
// Splits the text into lines that fit the box and gives how many there are.
int cTextBlock::wrapText(int value)
{
    FirstLine = 0;
    for (int j = 0; j < 0x80; j++) {
        Lines[j] = 0;
    }
    copyText(SplitText, Text);
    if (SplitText[0]) {
        unsigned short* p = SplitText;
        unsigned short* start = p;
        unsigned short* space = p;
        bool end = false;
        int width = Width;
        for (int i = 0; !end && i < 0x80; p++) {
            end = *p == 0;
            bool newLine = *p == '\\';
            bool blank = *p == ' ';
            if (blank || end || newLine) {
                unsigned short saved = *p;
                *p = 0;
                LineWidths[i] = Font->textExtent(start, 0, TextScale);
                float indent = 0.0f;
                if (i) {
                    indent = LineIndent;
                }
                if (width < LineWidths[i] + indent || newLine) {
                    if (*space == ' ' && !newLine) {
                        *space = 0;
                        LineWidths[i] = Font->textExtent(start, 0, TextScale);
                        Lines[i] = start;
                        i++;
                        space++;
                        *p = saved;
                        start = space;
                        if (value) {
                            p = space;
                        }
                        if (end && i < 0x80) {
                            LineWidths[i] = Font->textExtent(space, 0, TextScale);
                            Lines[i] = space;
                            i++;
                        }
                    } else {
                        Lines[i] = start;
                        i++;
                        space = p + 1;
                        start = p + 1;
                    }
                } else if (end) {
                    Lines[i] = start;
                    i++;
                } else {
                    *p = saved;
                    space = p;
                }
            }
        }
    }
    return getNumLines();
}
#endif

INCLUDE_ASM("_Unknown/tu_00196128", getNumLines__10cTextBlock);
#ifdef SKIP_ASM
int cTextBlock::getNumLines()
{
    int i;
    for (i = 0; i < 0x80 && Lines[i]; i++) {
    }
    return i;
}
#endif

INCLUDE_ASM("_Unknown/tu_00196128", getWidth__10cTextBlock);
#ifdef SKIP_ASM
// The width of the longest line.
int cTextBlock::getWidth()
{
    int longest = 0;
    for (int i = 0; i < 0x80 && Lines[i]; i++) {
        if (longest < LineWidths[i]) {
            longest = LineWidths[i];
        }
    }
    return longest;
}
#endif

INCLUDE_ASM("_Unknown/tu_00196128", getHeight__10cTextBlock);
#ifdef SKIP_ASM
// The height of all the lines.
int cTextBlock::getHeight()
{
    int lines = getNumLines();
    if (lines) {
        int height = LineHeight * (lines - 1);
        return height + Font->MaxCharHeight * TextScale;
    }
    return 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_00196128", scrollUp__10cTextBlock);
#ifdef SKIP_ASM
// Drops the first line.
void cTextBlock::scrollUp()
{
    for (int i = 1; i < 0x80; i++) {
        Lines[i - 1] = Lines[i];
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00196128", _GLOBAL_$I$__10cTextBlock);

INCLUDE_ASM("_Unknown/tu_00196128", func_00196690__14cUnknown337FE8RC5tARGB);

INCLUDE_ASM("_Unknown/tu_00196128", func_001966A8__FPv);

INCLUDE_ASM("_Unknown/tu_00196128", func_001966E8__14cUnknown337FE8ffff);

// The unit's initialised data. It follows the functions: GCC names the static initialiser after the first global
// that a file defines, and retail's is named after a function.

// Five wide strings. The first two are read by the front end's texts; nothing refers to the last two.
unsigned short kHeadingMark[] = { '~', 0 }; // starts a heading, and a question on the DVD content screen
// Descriptive name: The character that starts a line the scrolling text leaves empty.
unsigned short kBlankLineMark[] = { '-', 0 }; // starts a line that the scrolling text leaves empty
unsigned short kWideSpace[] = { ' ', 0 };
unsigned short D_00337E60[] = { '\\', 0 };
unsigned short D_00337E68[] = { 0 };
