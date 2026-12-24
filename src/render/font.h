#ifndef RENDER_FONT_H
#define RENDER_FONT_H

#include "common.h"

struct SHAPE;
struct tRect;

// One character of a font texture (SSX 3's name and members). Size 0xC.
struct tGlyph {
    /* 0x0 */ unsigned short code;
    /* 0x2 */ unsigned char width;
    /* 0x3 */ unsigned char height;
    /* 0x4 */ unsigned short u;
    /* 0x6 */ unsigned short v;
    /* 0x8 */ signed char advance;
    /* 0x9 */ signed char xoffset;
    /* 0xA */ signed char yoffset;
    /* 0xB */ unsigned char pad;
};

// A character in font files older than version 200, not aligned (descriptive name; the members are tGlyph's). Size 0xB.
struct tPackedGlyph {
    /* 0x0 */ unsigned char code[2];
    /* 0x2 */ unsigned char width;
    /* 0x3 */ unsigned char height;
    /* 0x4 */ unsigned char u[2];
    /* 0x6 */ unsigned char v[2];
    /* 0x8 */ unsigned char advance;
    /* 0x9 */ unsigned char xoffset;
    /* 0xA */ unsigned char yoffset;
};

// The header of a font file in memory (SSX 3's stand-in). Only the fields linkFont reads are named.
struct tFontFile {
    /* 0x00 */ char Unknown00[0x8];
    /* 0x08 */ short Unknown08; // the file's version: before 200 the glyphs are packed to 11 bytes
    /* 0x0A */ short NumGlyphs;
    /* 0x0C */ char Unknown0C[0x4];
    /* 0x10 */ signed char OffsetX;
    /* 0x11 */ signed char OffsetY;
    /* 0x12 */ char Unknown12[0x2];
    /* 0x14 */ int GlyphTableOffset;
    /* 0x18 */ char Unknown18[0x4];
    /* 0x1C */ int ShapeOffset;
};

// A bitmap font (SSX 3's cFont; Tricky's keeps its offset and scale in its own order). The
// application's title font and menu font are two of them. Size 0x3C.
class cFont {
public:
    cFont(int memFlags = 0);
    cFont(const char* fileName, int memFlags);
    ~cFont();
    void loadFont(const char* fileName, int memFlags);
    void purge();
    void linkFont(const char* data, int advance, int offsetY);
    const tGlyph* findChar(int code) const;
    void downloadTexture(const SHAPE* shape);
    void text(float x, float y, const char* str, float scale);
    void text(float x, float y, const unsigned short* str, float scale);
    void centertext(float x, float y, const char* str, float scale);
    void centertext(float x, float y, const unsigned short* str, float scale);
    void righttext(float x, float y, const char* str, float scale);
    void righttext(float x, float y, const unsigned short* str, float scale);
    // Descriptive name: Draws the text with a shadow.
    void textShadowed(float scale, float x, float y, const char* format, ...); // textf with a black shadow
    // Descriptive name: Draws the text with a shadow.
    void textShadowed(float scale, float x, float y, const unsigned short* format, ...);
    // Descriptive name: Draws the shadowed text centred on x.
    void textCentred(float scale, float x, float y, const char* str); // centred on x, with a shadow
    // Descriptive name: Draws the shadowed text centred on x.
    void textCentred(float scale, float x, float y, const unsigned short* str);
    // Descriptive name: Draws the shadowed text so that it ends at x.
    void textRight(float scale, float x, float y, const char* str);
    // Descriptive name: Draws the shadowed text so that it ends at x.
    void textRight(float scale, float x, float y, const unsigned short* str); // right-aligned, with a shadow
    void textf(float scale, float x, float y, const char* format, ...);
    // Descriptive name. An inline, as retail reads the scale before the call it is multiplied with (getWidth).
    float getScaleX() const { return ScaleX; }
    void textf(float scale, float x, float y, const unsigned short* format, ...);
    int textExtent(const char* str, tRect* rect, float scale) const; // the width, and the bounds if rect isn't 0
    int textExtent(const unsigned short* str, tRect* rect, float scale) const;
    int charAdvance(char ch) const;
    int charAdvance(unsigned short ch) const;

    // Descriptive name: The memory flags the font was loaded with.
    /* 0x00 */ int MemFlags; // the memory flags it was loaded with
    /* 0x04 */ int NumGlyphs;
    /* 0x08 */ tGlyph* Glyphs;
    /* 0x0C */ int MaxCharHeight;
    /* 0x10 */ int OffsetX;
    /* 0x14 */ int OffsetY;
    /* 0x18 */ float ScaleX;
    /* 0x1C */ float ScaleY;
    /* 0x20 */ float Unknown20; // added to the position after scaling
    /* 0x24 */ float Unknown24;
    /* 0x28 */ int FirstCode;
    /* 0x2C */ int LastLinearCode;
    // Descriptive name: The texture's width.
    /* 0x30 */ int TextureWidth; // the texture's width and height
    // Descriptive name: The texture's height.
    /* 0x34 */ int TextureHeight;
    /* 0x38 */ int TextureID;
};

// What draws a line of text with a font, all of it or its first count characters (named after its first function).
// Descriptive name: What draws a line of text with a font.
class cTextPrinter {
public:
    cTextPrinter();
    ~cTextPrinter();
    // Descriptive name: draws the first characters of a text, the next one at half the alpha.
    void drawTyped(int align, const char* text, float scale, float x, float y, int count, int shadow);
    // Descriptive name: draws the first characters of a text, the next one at half the alpha.
    void drawTyped(int align, float scale, float x, float y, const unsigned short* text, int count, int shadow,
                       int unknown);
    // Descriptive name: sets the font to draw with.
    void setFont(cFont* font);
    // Descriptive name: whether the characters typed play a sound. renderFront__16cUnlockedOverlay has it inlined:
    // it writes the member through a kept address of the object, where a direct write uses the stack pointer.
    void setSound(int value) { Unknown04 = value; }

    /* 0x0 */ cFont* Unknown00;
    /* 0x4 */ int Unknown04; // set: each character typed plays a sound
};

// The same with a blinking cursor after the text (named after its first function).
// Descriptive name: What draws a line of text with a blinking cursor after it.
class cCursorTextPrinter : public cTextPrinter {
public:
    cCursorTextPrinter();
    ~cCursorTextPrinter();
    // Descriptive name: draws the first characters of a text and a blinking cursor after them.
    void drawTypedWithCursor(int align, const char* text, float scale, float x, float y, int count, int shadow,
        int cursor);
    // Descriptive name: draws the first characters of a text and a blinking cursor after them.
    void drawTypedWithCursor(int align, float scale, float x, float y, const unsigned short* text, int count,
        int shadow,
                       int cursor);
};

#endif /* RENDER_FONT_H */
