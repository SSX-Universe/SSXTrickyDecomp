#include "common.h"
#include "math/eamath.h"
#include "render/unknown337fe8.h"
#include "_Unknown/tu_0017CC48.h"
#include "_Unknown/tu_00196128.h"
#include "realmem.h"
#include "ui/overlayman_callees.h"
#include "string.h"

// Adds src to the end of dest (a 16-bit strcat).
void appendText(unsigned short* dest, const unsigned short* src);
extern unsigned short D_00337E58[];

INCLUDE_RODATA("_Unknown/tu_00196128", D_0038AAD0);

INCLUDE_ASM("_Unknown/tu_00196128", __14cUnknown195FF0);
#ifdef SKIP_ASM
#include "ui/overlaycolours.h"
#include "ui/overlaydefaults.h"
cUnknown195FF0::cUnknown195FF0()
{
    init();
}
#endif

INCLUDE_ASM("_Unknown/tu_00196128", draw__14cUnknown195FF0ii);
#ifdef SKIP_ASM
// Draws the lines from Unknown1C on, up to count characters in all (-1: every one), with a blinking cursor after
// each line if asked.
void cUnknown195FF0::draw(int count, int cursor)
{
    int drawn = 0;
    float y = Unknown08;
    for (int i = Unknown1C; i < 0x80 && Lines[i]; i++) {
        float x = Unknown04;
        if (Unknown20) {
            x += Unknown0C * 0.5f - LineWidths[i] * 0.5f;
        } else if (Unknown24) {
            x += Unknown0C - LineWidths[i];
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
            D_00337FE8.setColour(reinterpret_cast<const tARGB&>(TextColour));
            D_00337FE8.scaleAlpha(AlphaScale);
            if (cursor) {
                cUnknown19E388 text;
                text.func_0019E380(Unknown00);
                text.func_0019E460(0, Unknown18, x, y, Lines[i], n, HasShadow, 1);
            } else {
                cUnknown19DEC0 text;
                text.func_0019E380(Unknown00);
                text.func_0019DF90(0, Unknown18, x, y, Lines[i], n, HasShadow, 1);
            }
            if (i == Unknown1C) {
                FirstLineX = EA::Math::floatToInt(x);
                Unknown30 = EA::Math::floatToInt(y);
            }
        }
        y += Unknown14;
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00196128", draw__14cUnknown195FF0);
#ifdef SKIP_ASM
// Draws the lines from Unknown1C on through the font itself; one that starts with a tilde is drawn in red.
void cUnknown195FF0::draw()
{
    float y = Unknown08;
    for (int i = Unknown1C; i < 0x80 && Lines[i]; i++) {
        float x = Unknown04;
        if (Unknown20) {
            x += Unknown0C * 0.5f - LineWidths[i] * 0.5f;
        } else if (Unknown24) {
            x += Unknown0C - LineWidths[i];
        } else if (i) {
            x += LineIndent;
        }
        const unsigned short* line = Lines[i];
        if (*line) {
            bool marked = *line == '~';
            const unsigned short* text = marked ? line + 1 : line;
            if (HasShadow) {
                D_00337FE8.setColour(ShadowColour);
                Unknown00->text(x + 2.0f, y + 2.0f, text, Unknown18);
            }
            if (marked) {
                HeadingColour = tARGB(1.0f, 0.0f, 0.0f, 1.0f);
                D_00337FE8.setColour(HeadingColour);
            } else {
                D_00337FE8.setColour(reinterpret_cast<const tARGB&>(TextColour));
            }
            Unknown00->text(x, y, text, Unknown18);
            if (i == Unknown1C) {
                FirstLineX = EA::Math::floatToInt(x);
                Unknown30 = EA::Math::floatToInt(y);
            }
        }
        y += Unknown14;
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00196128", drawCentred__14cUnknown195FF0ii);
#ifdef SKIP_ASM
// Draws the text in the middle of its box.
void cUnknown195FF0::drawCentred(int count, int cursor)
{
    if (getNumLines()) {
        float y = Unknown08;
        float x = Unknown04;
        float height = Unknown14 * (getNumLines() - 1) + Unknown00->MaxCharHeight;
        if (height < Unknown10) {
            Unknown08 += (Unknown10 - height) * 0.5f;
        }
        float width = getWidth();
        if (!Unknown20 && !Unknown24 && width < Unknown0C) {
            Unknown04 += (Unknown0C - width) * 0.5f;
        }
        draw(count, cursor);
        Unknown08 = y;
        Unknown04 = x;
    } else {
        draw(count, cursor);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00196128", drawVCentred__14cUnknown195FF0ii);
#ifdef SKIP_ASM
// Draws the text Unknown34 to the right, in the middle of its box from top to bottom.
void cUnknown195FF0::drawVCentred(int count, int cursor)
{
    if (getNumLines()) {
        float y = Unknown08;
        float x = Unknown04;
        float height = Unknown14 * (getNumLines() - 1) + Unknown00->MaxCharHeight;
        if (height < Unknown10) {
            Unknown08 += (Unknown10 - height) * 0.5f;
        }
        Unknown04 += Unknown34;
        draw(count, cursor);
        Unknown08 = y;
        Unknown04 = x;
    } else {
        float x = Unknown04;
        Unknown04 += Unknown34;
        draw(count, cursor);
        Unknown04 = x;
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00196128", init__14cUnknown195FF0);
#ifdef SKIP_ASM
void cUnknown195FF0::init()
{
    SplitText[0] = 0;
    Text[0] = 0;
    Unknown20 = 0;
    Unknown24 = 0;
    TextColour = tVec4F(1.0f, 1.0f, 1.0f, 1.0f);
    ShadowColour = tARGB(1.0f, 0.0f, 0.0f, 0.0f);
    HasShadow = 1;
    Unknown04 = 0.0f;
    Unknown08 = 0.0f;
    Unknown0C = 100.0f;
    Unknown10 = 100.0f;
    setLineHeight(9.0f);
    Unknown1C = 0;
    Unknown18 = 1.0f;
    AlphaScale = 1.0f;
    LineIndent = 0.0f;
    Unknown34 = 0.0f;
    for (int i = 0; i < 0x80; i++) {
        Lines[i] = 0;
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00196128", clearText__14cUnknown195FF0);
#ifdef SKIP_ASM
// Empties the text.
void cUnknown195FF0::clearText()
{
    SplitText[0] = 0;
    Text[0] = 0;
    for (int i = 0; i < 0x80; i++) {
        Lines[i] = 0;
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00196128", setFont__14cUnknown195FF0P5cFont);
#ifdef SKIP_ASM
// Sets the font, with lines three units higher than its characters.
void cUnknown195FF0::setFont(cFont* font)
{
    Unknown00 = font;
    setLineHeight(font->MaxCharHeight + 3.0f);
    wrapText(0);
}
#endif

INCLUDE_ASM("_Unknown/tu_00196128", setRect__14cUnknown195FF0ffff);
#ifdef SKIP_ASM
void cUnknown195FF0::setRect(float x, float y, float width, float height)
{
    Unknown04 = x;
    Unknown08 = y;
    Unknown0C = width;
    Unknown10 = height;
}
#endif

INCLUDE_ASM("_Unknown/tu_00196128", addText__14cUnknown195FF0PCUs);
#ifdef SKIP_ASM
// Adds to the text, after a space unless it ends with a backslash (which starts a new line).
int cUnknown195FF0::addText(const unsigned short* text)
{
    if (Text[0]) {
        if (Text[textLength(Text) - 1] != '\\') {
            appendText(Text, D_00337E58);
        }
        appendText(Text, text);
    } else {
        copyText(Text, text);
    }
    Unknown1C = 0;
    return wrapText(0);
}
#endif

INCLUDE_ASM("_Unknown/tu_00196128", addText__14cUnknown195FF0PCc);
#ifdef SKIP_ASM
// Sets the text from a string of bytes; the copy has no room for the terminator.
int cUnknown195FF0::addText(const char* text)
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

INCLUDE_ASM("_Unknown/tu_00196128", setLineHeight__14cUnknown195FF0f);
#ifdef SKIP_ASM
// Sets the height of a line.
void cUnknown195FF0::setLineHeight(float value)
{
    Unknown14 = value;
}
#endif

INCLUDE_ASM("_Unknown/tu_00196128", setScale__14cUnknown195FF0ff);
#ifdef SKIP_ASM
// Sets the text's scale, and the height of a line as a part of the font's.
void cUnknown195FF0::setScale(float scale, float height)
{
    Unknown18 = scale;
    setLineHeight((Unknown00->MaxCharHeight + 3.0f) * height);
}
#endif

INCLUDE_ASM("_Unknown/tu_00196128", wrapText__14cUnknown195FF0i);
#ifdef SKIP_ASM
// Splits the text into lines that fit the box and gives how many there are.
int cUnknown195FF0::wrapText(int value)
{
    Unknown1C = 0;
    for (int j = 0; j < 0x80; j++) {
        Lines[j] = 0;
    }
    copyText(SplitText, Text);
    if (SplitText[0]) {
        unsigned short* p = SplitText;
        unsigned short* start = p;
        unsigned short* space = p;
        bool end = false;
        int width = Unknown0C;
        for (int i = 0; !end && i < 0x80; p++) {
            end = *p == 0;
            bool newLine = *p == '\\';
            bool blank = *p == ' ';
            if (blank || end || newLine) {
                unsigned short saved = *p;
                *p = 0;
                LineWidths[i] = Unknown00->textExtent(start, 0, Unknown18);
                float indent = 0.0f;
                if (i) {
                    indent = LineIndent;
                }
                if (width < LineWidths[i] + indent || newLine) {
                    if (*space == ' ' && !newLine) {
                        *space = 0;
                        LineWidths[i] = Unknown00->textExtent(start, 0, Unknown18);
                        Lines[i] = start;
                        i++;
                        space++;
                        *p = saved;
                        start = space;
                        if (value) {
                            p = space;
                        }
                        if (end && i < 0x80) {
                            LineWidths[i] = Unknown00->textExtent(space, 0, Unknown18);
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

INCLUDE_ASM("_Unknown/tu_00196128", getNumLines__14cUnknown195FF0);
#ifdef SKIP_ASM
int cUnknown195FF0::getNumLines()
{
    int i;
    for (i = 0; i < 0x80 && Lines[i]; i++) {
    }
    return i;
}
#endif

INCLUDE_ASM("_Unknown/tu_00196128", getWidth__14cUnknown195FF0);
#ifdef SKIP_ASM
// The width of the longest line.
int cUnknown195FF0::getWidth()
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

INCLUDE_ASM("_Unknown/tu_00196128", getHeight__14cUnknown195FF0);
#ifdef SKIP_ASM
// The height of all the lines.
int cUnknown195FF0::getHeight()
{
    int lines = getNumLines();
    if (lines) {
        int height = Unknown14 * (lines - 1);
        return height + Unknown00->MaxCharHeight * Unknown18;
    }
    return 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_00196128", scrollUp__14cUnknown195FF0);
#ifdef SKIP_ASM
// Drops the first line.
void cUnknown195FF0::scrollUp()
{
    for (int i = 1; i < 0x80; i++) {
        Lines[i - 1] = Lines[i];
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00196128", _GLOBAL_$I$__14cUnknown195FF0);

INCLUDE_ASM("_Unknown/tu_00196128", func_00196690__14cUnknown337FE8RC5tARGB);
#ifdef SKIP_ASM
// The same code as setColour.
void cUnknown337FE8::func_00196690(const tARGB& colour)
{
    func_0014F5F0(colour.A, colour.R, colour.G, colour.B);
}
#endif

INCLUDE_ASM("_Unknown/tu_00196128", func_001966A8__FPv);
#ifdef SKIP_ASM
// The same code as operator delete.
void func_001966A8(void* block)
{
    int offset = (int)block - gBlockMan.Start;
    int inPool = 0;
    if (offset > 0) {
        inPool = offset < gBlockMan.Size;
    }
    if (inPool) {
        func_0023D420(&gBlockMan, block);
    } else {
        REAL__MEM_free(block);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00196128", func_001966E8__14cUnknown337FE8ffff);
#ifdef SKIP_ASM
// The same code as func_0014F5F0.
void cUnknown337FE8::func_001966E8(float a, float r, float g, float b)
{
    Colour.A = a;
    Colour.R = r;
    Colour.G = g;
    Colour.B = b;
}
#endif

// The unit's initialised data. It follows the functions: GCC names the static initialiser after the first global
// that a file defines, and retail's is named after a function.

// Five wide strings. The first two are read by the front end's texts; nothing refers to the last two.
unsigned short D_00337E48[] = { '~', 0 }; // starts a heading, and a question on the DVD content screen
unsigned short D_00337E50[] = { '-', 0 }; // starts a line that the scrolling text leaves empty
unsigned short D_00337E58[] = { ' ', 0 };
unsigned short D_00337E60[] = { '\\', 0 };
unsigned short D_00337E68[] = { 0 };
