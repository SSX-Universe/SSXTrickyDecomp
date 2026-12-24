#include "common.h"
#ifdef SKIP_ASM
#include "gamevecdelete.h"
#include "bx/appman.h"
#include "ai/boarder.h"
#include "ui/resultsoverlay.h"
#endif
#include "math/eamath.h"
#include "render/2drender.h"
#include "util/bxustr.h"
#include "ui/textblock.h"
#include "realmem.h"
#include "ui/overlayman_callees.h"
#include "string.h"

// Descriptive name: a space as a wide string.
extern unsigned short kWideSpace[];

INCLUDE_RODATA("ui/textblock", D_0038AAD0);

INCLUDE_ASM("ui/textblock", __10cTextBlock);
#ifdef SKIP_ASM
#include "ui/overlaycolours.h"
#include "ui/overlaydefaults.h"
cTextBlock::cTextBlock()
{
    init();
}
#endif

INCLUDE_ASM("ui/textblock", draw__10cTextBlockii);
#ifdef SKIP_ASM
// Draws the lines from FirstLine on, up to count characters in all (-1: every one), with a blinking cursor after
// each line if asked.
void cTextBlock::draw(int count, int cursor)
{
    int drawn = 0;
    float y = Y;
    for (int i = FirstLine; i < kMaxLines && Lines[i]; i++) {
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
            gShapeRenderer.setColour(TextColour);
            gShapeRenderer.scaleAlpha(AlphaScale);
            if (cursor) {
                cCursorTextPrinter text;
                text.setFont(Font);
                text.drawTypedWithCursor(TEXT_LEFT, TextScale, x, y, Lines[i], n, HasShadow, 1);
            } else {
                cTextPrinter text;
                text.setFont(Font);
                text.drawTyped(TEXT_LEFT, TextScale, x, y, Lines[i], n, HasShadow, 1);
            }
            if (i == FirstLine) {
                FirstLineX = EA::Math::floatToInt(x);
                FirstLineY = EA::Math::floatToInt(y);
            }
        }
        y += LineHeight;
    }
}
#endif

INCLUDE_ASM("ui/textblock", draw__10cTextBlock);
#ifdef SKIP_ASM
// Draws the lines from FirstLine on through the font itself; one that starts with a tilde is drawn in red.
void cTextBlock::draw()
{
    float y = Y;
    for (int i = FirstLine; i < kMaxLines && Lines[i]; i++) {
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
                gShapeRenderer.setColour(TextColour);
            }
            Font->text(x, y, text, TextScale);
            if (i == FirstLine) {
                FirstLineX = EA::Math::floatToInt(x);
                FirstLineY = EA::Math::floatToInt(y);
            }
        }
        y += LineHeight;
    }
}
#endif

INCLUDE_ASM("ui/textblock", drawCentred__10cTextBlockii);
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

INCLUDE_ASM("ui/textblock", drawVCentred__10cTextBlockii);
#ifdef SKIP_ASM
// Draws the text ShiftX to the right, in the middle of its box from top to bottom.
void cTextBlock::drawVCentred(int count, int cursor)
{
    if (getNumLines()) {
        float y = Y;
        float x = X;
        float height = LineHeight * (getNumLines() - 1) + Font->MaxCharHeight;
        if (height < Height) {
            Y += (Height - height) * 0.5f;
        }
        X += ShiftX;
        draw(count, cursor);
        Y = y;
        X = x;
    } else {
        float x = X;
        X += ShiftX;
        draw(count, cursor);
        X = x;
    }
}
#endif

INCLUDE_ASM("ui/textblock", init__10cTextBlock);
#ifdef SKIP_ASM
void cTextBlock::init()
{
    SplitText[0] = 0;
    Text[0] = 0;
    Centred = 0;
    RightAligned = 0;
    TextColour = tARGB(1.0f, 1.0f, 1.0f, 1.0f);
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
    ShiftX = 0.0f;
    for (int i = 0; i < kMaxLines; i++) {
        Lines[i] = 0;
    }
}
#endif

INCLUDE_ASM("ui/textblock", clearText__10cTextBlock);
#ifdef SKIP_ASM
// Empties the text.
void cTextBlock::clearText()
{
    SplitText[0] = 0;
    Text[0] = 0;
    for (int i = 0; i < kMaxLines; i++) {
        Lines[i] = 0;
    }
}
#endif

INCLUDE_ASM("ui/textblock", setFont__10cTextBlockP5cFont);
#ifdef SKIP_ASM
// Sets the font, with lines three units higher than its characters.
void cTextBlock::setFont(cFont* font)
{
    Font = font;
    setLineHeight(font->MaxCharHeight + 3.0f);
    wrapText(0);
}
#endif

INCLUDE_ASM("ui/textblock", setRect__10cTextBlockffff);
#ifdef SKIP_ASM
void cTextBlock::setRect(float x, float y, float width, float height)
{
    X = x;
    Y = y;
    Width = width;
    Height = height;
}
#endif

INCLUDE_ASM("ui/textblock", addText__10cTextBlockPCUs);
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

INCLUDE_ASM("ui/textblock", addText__10cTextBlockPCc);
#ifdef SKIP_ASM
// Adds a text of 8-bit characters; the copy has no room for the terminator.
int cTextBlock::addText(const char* text)
{
    int length = libc__strlen(text);
    if (length <= 0) {
        return wrapText(0);
    }
    unsigned short* wide = new ("temp", MEMF_FROMTOP) unsigned short[length];
    widenText(wide, text);
    int result = addText(wide);
    delete[] wide;
    return result;
}
#endif

INCLUDE_ASM("ui/textblock", setLineHeight__10cTextBlockf);
#ifdef SKIP_ASM
// Sets the height of a line.
void cTextBlock::setLineHeight(float height)
{
    LineHeight = height;
}
#endif

INCLUDE_ASM("ui/textblock", setScale__10cTextBlockff);
#ifdef SKIP_ASM
// Sets the text's scale, and the height of a line as a part of the font's.
void cTextBlock::setScale(float scale, float height)
{
    TextScale = scale;
    setLineHeight((Font->MaxCharHeight + 3.0f) * height);
}
#endif

INCLUDE_ASM("ui/textblock", wrapText__10cTextBlocki);
#ifdef SKIP_ASM
// Splits the text into lines that fit the box and gives how many there are.
int cTextBlock::wrapText(int remeasureWord)
{
    FirstLine = 0;
    for (int j = 0; j < kMaxLines; j++) {
        Lines[j] = 0;
    }
    copyText(SplitText, Text);
    if (SplitText[0]) {
        unsigned short* pos = SplitText;
        unsigned short* start = pos;
        unsigned short* space = pos;
        bool end = false;
        int width = Width;
        for (int i = 0; !end && i < kMaxLines; pos++) {
            end = *pos == 0;
            bool newLine = *pos == '\\';
            bool blank = *pos == ' ';
            if (blank || end || newLine) {
                // A word ends here: does the line still fit with it?
                unsigned short saved = *pos;
                *pos = 0;
                LineWidths[i] = Font->textExtent(start, 0, TextScale);
                float indent = 0.0f;
                if (i) {
                    indent = LineIndent;
                }
                if (width < LineWidths[i] + indent || newLine) {
                    if (*space == ' ' && !newLine) {
                        // No: the line ends at the space before the word.
                        *space = 0;
                        LineWidths[i] = Font->textExtent(start, 0, TextScale);
                        Lines[i] = start;
                        i++;
                        space++;
                        *pos = saved;
                        start = space;
                        if (remeasureWord) {
                            pos = space;
                        }
                        if (end && i < kMaxLines) {
                            LineWidths[i] = Font->textExtent(space, 0, TextScale);
                            Lines[i] = space;
                            i++;
                        }
                    } else {
                        Lines[i] = start;
                        i++;
                        space = pos + 1;
                        start = pos + 1;
                    }
                } else if (end) {
                    Lines[i] = start;
                    i++;
                } else {
                    *pos = saved;
                    space = pos;
                }
            }
        }
    }
    return getNumLines();
}
#endif

INCLUDE_ASM("ui/textblock", getNumLines__10cTextBlock);
#ifdef SKIP_ASM
int cTextBlock::getNumLines()
{
    int i;
    for (i = 0; i < kMaxLines && Lines[i]; i++) {
    }
    return i;
}
#endif

INCLUDE_ASM("ui/textblock", getWidth__10cTextBlock);
#ifdef SKIP_ASM
// The width of the longest line.
int cTextBlock::getWidth()
{
    int longest = 0;
    for (int i = 0; i < kMaxLines && Lines[i]; i++) {
        if (longest < LineWidths[i]) {
            longest = LineWidths[i];
        }
    }
    return longest;
}
#endif

INCLUDE_ASM("ui/textblock", getHeight__10cTextBlock);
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

INCLUDE_ASM("ui/textblock", scrollUp__10cTextBlock);
#ifdef SKIP_ASM
// Drops the first line.
void cTextBlock::scrollUp()
{
    for (int i = 1; i < kMaxLines; i++) {
        Lines[i - 1] = Lines[i];
    }
}
#endif

INCLUDE_ASM("ui/textblock", _GLOBAL_$I$__10cTextBlock);

INCLUDE_ASM("ui/textblock", func_00196690__9c2DRenderRC5tARGB);

INCLUDE_ASM("ui/textblock", func_001966A8__FPv);

INCLUDE_ASM("ui/textblock", func_001966E8__9c2DRenderffff);

// The file's variables with values. They have to follow the functions (doc/decomp_workflow.md).

// Five wide strings. The first two are read by the front end's texts; nothing refers to the last two.
unsigned short kHeadingMark[] = { '~', 0 }; // starts a heading, and a question on the DVD content screen
// Descriptive name: the character that starts a line the scrolling text leaves empty.
unsigned short kBlankLineMark[] = { '-', 0 };
unsigned short kWideSpace[] = { ' ', 0 };
// Descriptive name: a backslash as a wide string; nothing refers to it.
unsigned short kWideBackslash[] = { '\\', 0 };
// Descriptive name: the empty wide string; nothing refers to it.
unsigned short kWideEmptyString[] = { 0 };
