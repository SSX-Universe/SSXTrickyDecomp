#include "common.h"
#ifdef SKIP_ASM
#include "gamevecdelete.h"
#include "filesys.h"
#include "render/font.h"
#include "_Unknown/tu_0017CC48.h"
#include "bx/appman.h"
#include "gamesock_libc.h"
#include "math/eamath.h"
#include "realmem.h"
#include "render/graphicsman.h"
#include "sound/bxaudio.h"
#include "ustr.h"
#include "util/menu.h"
#include <stdarg.h>
#include <string.h>
#include "ui/overlaycolours.h"
#include "render/unknown337fe8.h"

unsigned short* copyTextPart(unsigned short* out, const unsigned short* text, int count); // copies count characters
void narrowTextPart(char* out, const unsigned short* text, int count); // the same, narrowing them

// Descriptive name: Whether the blinking text cursor shows.
extern int gTextCursorVisible; // whether the cursor shows
// Descriptive name: Counts down the frames to the text cursor's next change.
extern int gTextCursorTimer; // counts down to the cursor's next change
#endif

INCLUDE_ASM("render/font", __5cFonti);
#ifdef SKIP_ASM
cFont::cFont(int memFlags)
{
    MemFlags = memFlags;
    TextureID = -1;
    Glyphs = 0;
    ScaleY = ScaleX = 1.0f;
    Unknown20 = 0;
    Unknown24 = 0;
}
#endif

INCLUDE_ASM("render/font", __5cFontPCci);
#ifdef SKIP_ASM
cFont::cFont(const char* fileName, int memFlags)
{
    Glyphs = 0;
    Unknown20 = 0;
    Unknown24 = 0;
    TextureID = -1;
    ScaleY = ScaleX = 1.0f;
    loadFont(fileName, 0);
}
#endif

INCLUDE_ASM("render/font", _$_5cFont);
#ifdef SKIP_ASM
cFont::~cFont()
{
    purge();
}
#endif

INCLUDE_ASM("render/font", loadFont__5cFontPCci);
#ifdef SKIP_ASM
void cFont::loadFont(const char* fileName, int memFlags)
{
    MemFlags = memFlags;
    char* data = static_cast<char*>(REAL__loadfileadr_(fileName, memFlags ? 0 : 0x10));
    linkFont(data, 0, 0);
    delete[] data;
    ScaleY = ScaleX = 1.0f;
}
#endif

INCLUDE_ASM("render/font", purge__5cFont);
#ifdef SKIP_ASM
void cFont::purge()
{
    delete[] Glyphs;
    Glyphs = 0;
    NumGlyphs = 0;
}
#endif

INCLUDE_RODATA("render/font", D_0038C9D8);

INCLUDE_ASM("render/font", linkFont__5cFontPCcii);
#ifdef SKIP_ASM
// Copies the file's glyph table, adding advance to every glyph's, then downloads its texture.
void cFont::linkFont(const char* data, int advance, int offsetY)
{
    const tFontFile* file = reinterpret_cast<const tFontFile*>(data);
    const char* table = data + file->GlyphTableOffset;
    int packed = file->Unknown08 < 200;

    OffsetX = file->OffsetX;
    OffsetY = file->OffsetY + offsetY;
    NumGlyphs = file->NumGlyphs;
    Glyphs = new ("Glyphs", MemFlags) tGlyph[NumGlyphs];

    if (packed) {
        const tPackedGlyph* src = reinterpret_cast<const tPackedGlyph*>(table);
        for (int i = 0; i < NumGlyphs; i++) {
            Glyphs[i].code = src[i].code[0] + (src[i].code[1] << 8);
            Glyphs[i].width = src[i].width;
            Glyphs[i].height = src[i].height;
            Glyphs[i].u = src[i].u[0] + (src[i].u[1] << 8);
            Glyphs[i].v = src[i].v[0] + (src[i].v[1] << 8);
            Glyphs[i].advance = src[i].advance + advance;
            Glyphs[i].xoffset = src[i].xoffset;
            Glyphs[i].yoffset = src[i].yoffset;
        }
    } else {
        const tGlyph* src = reinterpret_cast<const tGlyph*>(table);
        for (int i = 0; i < NumGlyphs; i++) {
            Glyphs[i].code = src[i].code;
            Glyphs[i].width = src[i].width;
            Glyphs[i].height = src[i].height;
            Glyphs[i].u = src[i].u;
            Glyphs[i].v = src[i].v;
            Glyphs[i].advance = src[i].advance + advance;
            Glyphs[i].xoffset = src[i].xoffset;
            Glyphs[i].yoffset = src[i].yoffset;
        }
    }

    LastLinearCode = FirstCode = Glyphs[0].code;
    MaxCharHeight = 0;
    for (int i = 0; i < NumGlyphs; i++) {
        int code = Glyphs[i].code;
        if (i != 0 && code == LastLinearCode + 1) {
            LastLinearCode = code;
        }
        int height = Glyphs[i].height + Glyphs[i].yoffset;
        if (MaxCharHeight < height) {
            MaxCharHeight = height;
        }
    }
    downloadTexture(reinterpret_cast<const SHAPE*>(data + file->ShapeOffset));
}
#endif

INCLUDE_ASM("render/font", findChar__C5cFonti);
#ifdef SKIP_ASM
// Codes up to LastLinearCode index Glyphs directly; the rest are sorted and binary searched.
const tGlyph* cFont::findChar(int code) const
{
    if (code < FirstCode) {
        return 0;
    }
    if (code <= LastLinearCode) {
        return Glyphs + code - FirstCode;
    }
    int low = LastLinearCode - FirstCode;
    int high = NumGlyphs;
    do {
        int mid = (low + high) >> 1;
        const tGlyph* glyph = &Glyphs[mid];
        if (code == glyph->code) {
            return glyph;
        }
        if (code < glyph->code) {
            high = mid;
        } else {
            low = mid + 1;
        }
    } while (low < high);
    return 0;
}
#endif

INCLUDE_ASM("render/font", downloadTexture__5cFontPC5SHAPE);
#ifdef SKIP_ASM
// Uploads the font's 4-bit image to a square texture, with a white palette whose alpha ramps from clear to solid.
void cFont::downloadTexture(const SHAPE* shape)
{

    int size = 1;
    do {
        size <<= 1;
    } while (!(shape->height < size));
    TextureHeight = TextureWidth = shape->width < size ? size : shape->width;

    char* pixels = new ("FontTemp", MemFlags ? 0 : 0x10) char[TextureWidth * TextureHeight];
    char* palette = new ("FontPalTemp", MemFlags ? 0 : 0x10) char[0x400];
    MEM_fill(pixels, 0, TextureWidth * TextureHeight);
    MEM_fill(pixels, 0, 0x400); // the palette was probably meant

    const unsigned char* src = reinterpret_cast<const unsigned char*>(shape + 1);
    char* dest = pixels;
    for (int y = 0; y < shape->height; y++) {
        for (int x = 0; x < shape->width / 2; x++) {
            *dest = *src & 0xF;
            dest++;
            *dest = *src >> 4;
            dest++;
            src++;
        }
        dest += TextureWidth - shape->width;
    }

    for (int i = 0; i < 16; i++) {
        palette[i * 4 + 1] = 0x80;
        palette[i * 4 + 2] = 0x80;
        palette[i * 4 + 0] = 0x80;
        palette[i * 4 + 3] = (i << 7) / 15;
    }

    TextureID =
        cAppMan::TheAppMan->GraphicsMan->AddTexture(pixels, "font", TextureWidth, TextureHeight, 0, 4, 1, palette,
                                                   GM_TEXTYPE_DYNAMIC);
    delete[] pixels;
    delete[] palette;
}
#endif

INCLUDE_ASM("render/font", text__5cFontffPCcf);
#ifdef SKIP_ASM
// Draws str at (x, y).
void cFont::text(float x, float y, const char* str, float scale)
{
    cGraphicsMan* graphics = cAppMan::TheAppMan->GraphicsMan;
    float scaleX = scale * ScaleX;
    float scaleY = scale * ScaleY;
    graphics->SetBlendMode(3);
    graphics->SetTextureClamp(1, 0);
    graphics->SetTexture(TextureID, 0);
    x += OffsetX * scaleX;
    y += OffsetY * scaleY;
    graphics->DrawString3D(*this, x + Unknown20, y + Unknown24, str, scaleX, scaleY, 1.0f / TextureWidth,
                           1.0f / TextureHeight, gShapeRenderer.Colour, gShapeRenderer.Unknown10);
}
#endif

INCLUDE_ASM("render/font", text__5cFontffPCUsf);
#ifdef SKIP_ASM
void cFont::text(float x, float y, const unsigned short* str, float scale)
{
    cGraphicsMan* graphics = cAppMan::TheAppMan->GraphicsMan;
    float scaleX = scale * ScaleX;
    float scaleY = scale * ScaleY;
    graphics->SetBlendMode(3);
    graphics->SetTextureClamp(1, 0);
    graphics->SetTexture(TextureID, 0);
    x += OffsetX * scaleX;
    y += OffsetY * scaleY;
    graphics->DrawString3D(*this, x + Unknown20, y + Unknown24, str, scaleX, scaleY, 1.0f / TextureWidth,
                           1.0f / TextureHeight, gShapeRenderer.Colour, gShapeRenderer.Unknown10);
}
#endif

INCLUDE_ASM("render/font", centertext__5cFontffPCcf);
#ifdef SKIP_ASM
void cFont::centertext(float x, float y, const char* str, float scale)
{
    unsigned short buffer[200];
    widenText(buffer, str);
    centertext(x, y, buffer, scale);
}
#endif

INCLUDE_ASM("render/font", centertext__5cFontffPCUsf);
#ifdef SKIP_ASM
void cFont::centertext(float x, float y, const unsigned short* str, float scale)
{
    tRect bounds;
    textExtent(str, &bounds, scale);
    text(x - bounds.W * 0.5f, y, str, scale);
}
#endif

INCLUDE_ASM("render/font", righttext__5cFontffPCcf);
#ifdef SKIP_ASM
void cFont::righttext(float x, float y, const char* str, float scale)
{
    unsigned short buffer[200];
    widenText(buffer, str);
    righttext(x, y, buffer, scale);
}
#endif

INCLUDE_ASM("render/font", righttext__5cFontffPCUsf);
#ifdef SKIP_ASM
void cFont::righttext(float x, float y, const unsigned short* str, float scale)
{
    text(x - textExtent(str, 0, scale), y, str, scale);
}
#endif

INCLUDE_ASM("render/font", textShadowed__5cFontfffPCce);
#ifdef SKIP_ASM
// Draws the formatted text over a black copy of itself two units down and to the right, one draw layer below.
void cFont::textShadowed(float scale, float x, float y, const char* format, ...)
{
    char buffer[0x800];
    va_list args;
    va_start(args, format);
    vsprintf(buffer, format, args);

    int layer = cAppMan::TheAppMan->GraphicsMan->GetDrawLayer() - 1;
    tARGB colour = gShapeRenderer.Colour;
    gShapeRenderer.Colour.R = 0.0f;
    gShapeRenderer.Colour.G = 0.0f;
    gShapeRenderer.Colour.B = 0.0f;
    if (layer < 0) {
        layer = 0;
    }
    cAppMan::TheAppMan->GraphicsMan->SetDrawLayer(layer);
    text(x + 2.0f, y + 2.0f, buffer, scale);
    gShapeRenderer.Colour.R = colour.R;
    gShapeRenderer.Colour.G = colour.G;
    gShapeRenderer.Colour.B = colour.B;
    cAppMan::TheAppMan->GraphicsMan->SetDrawLayer(layer + 1);
    text(x, y, buffer, scale);
}
#endif

INCLUDE_ASM("render/font", textShadowed__5cFontfffPCUse);
#ifdef SKIP_ASM
void cFont::textShadowed(float scale, float x, float y, const unsigned short* format, ...)
{
    unsigned short buffer[0x800];
    va_list args;
    va_start(args, format);
    USTR_vsprintf(buffer, format, args);

    int layer = cAppMan::TheAppMan->GraphicsMan->GetDrawLayer() - 1;
    tARGB colour = gShapeRenderer.Colour;
    gShapeRenderer.Colour.R = 0.0f;
    gShapeRenderer.Colour.G = 0.0f;
    gShapeRenderer.Colour.B = 0.0f;
    if (layer < 0) {
        layer = 0;
    }
    cAppMan::TheAppMan->GraphicsMan->SetDrawLayer(layer);
    text(x + 2.0f, y + 2.0f, buffer, scale);
    gShapeRenderer.Colour.R = colour.R;
    gShapeRenderer.Colour.G = colour.G;
    gShapeRenderer.Colour.B = colour.B;
    cAppMan::TheAppMan->GraphicsMan->SetDrawLayer(layer + 1);
    text(x, y, buffer, scale);
}
#endif

INCLUDE_ASM("render/font", textCentred__5cFontfffPCc);
#ifdef SKIP_ASM
void cFont::textCentred(float scale, float x, float y, const char* str)
{
    tRect bounds;
    textExtent(str, &bounds, scale);
    textShadowed(scale, x - bounds.W * 0.5f, y, str);
}
#endif

INCLUDE_ASM("render/font", textCentred__5cFontfffPCUs);
#ifdef SKIP_ASM
void cFont::textCentred(float scale, float x, float y, const unsigned short* str)
{
    tRect bounds;
    textExtent(str, &bounds, scale);
    textShadowed(scale, x - bounds.W * 0.5f, y, str);
}
#endif

INCLUDE_ASM("render/font", textRight__5cFontfffPCc);
#ifdef SKIP_ASM
void cFont::textRight(float scale, float x, float y, const char* str)
{
    unsigned short buffer[200];
    widenText(buffer, str);
    textRight(scale, x, y, buffer);
}
#endif

INCLUDE_ASM("render/font", textRight__5cFontfffPCUs);
#ifdef SKIP_ASM
void cFont::textRight(float scale, float x, float y, const unsigned short* str)
{
    textShadowed(scale, x - textExtent(str, 0, scale), y, str);
}
#endif

INCLUDE_ASM("render/font", textf__5cFontfffPCce);
#ifdef SKIP_ASM
void cFont::textf(float scale, float x, float y, const char* format, ...)
{
    char buffer[0x800];
    va_list args;
    va_start(args, format);
    vsprintf(buffer, format, args);
    text(x, y, buffer, scale);
}
#endif

INCLUDE_ASM("render/font", textf__5cFontfffPCUse);
#ifdef SKIP_ASM
void cFont::textf(float scale, float x, float y, const unsigned short* format, ...)
{
    unsigned short buffer[0x800];
    va_list args;
    va_start(args, format);
    USTR_vsprintf(buffer, format, args);
    text(x, y, buffer, scale);
}
#endif

INCLUDE_ASM("render/font", charAdvance__C5cFontc);
#ifdef SKIP_ASM
// How far ch moves the position on, 0 when the font doesn't have it.
int cFont::charAdvance(char ch) const
{
    const tGlyph* glyph = findChar(static_cast<unsigned char>(ch));
    return glyph ? glyph->advance : 0;
}
#endif

INCLUDE_ASM("render/font", charAdvance__C5cFontUs);
#ifdef SKIP_ASM
int cFont::charAdvance(unsigned short ch) const
{
    const tGlyph* glyph = findChar(ch);
    return glyph ? glyph->advance : 0;
}
#endif

INCLUDE_ASM("render/font", textExtent__C5cFontPCcP5tRectf);
#ifdef SKIP_ASM
// The bounds of str at the given scale; returns the width.
int cFont::textExtent(const char* str, tRect* rect, float scale) const
{
    tRect bounds;
    tRect* box = rect ? rect : &bounds;
    box->X = 0;
    box->Y = 0;
    box->W = 0;
    box->H = 0;
    float scaleX = scale * ScaleX;
    float scaleY = scale * ScaleY;
    float x = OffsetX * scaleX;
    float y = OffsetY * scaleY;
    for (; *str; str++) {
        const tGlyph* glyph = findChar(static_cast<unsigned char>(*str));
        if (glyph) {
            int left = box->X;
            int glyphLeft = static_cast<int>(EA::Math::fFloor(x + glyph->xoffset * scaleX));
            box->X = left < glyphLeft ? left : glyphLeft;
            int top = box->Y;
            int glyphTop = static_cast<int>(EA::Math::fFloor(y + (glyph->yoffset + glyph->height) * scaleY));
            box->Y = top < glyphTop ? top : glyphTop;
            int right = box->W;
            int glyphRight = static_cast<int>(EA::Math::fCeil(x + (glyph->xoffset + glyph->width) * scaleX));
            box->W = right > glyphRight ? right : glyphRight;
            int bottom = box->H;
            int glyphBottom = static_cast<int>(EA::Math::fCeil(y + glyph->yoffset * scaleY));
            box->H = bottom > glyphBottom ? bottom : glyphBottom;
            x += glyph->advance * scaleX;
        }
    }
    box->W -= box->X;
    box->H -= box->Y;
    return box->W;
}
#endif

INCLUDE_ASM("render/font", textExtent__C5cFontPCUsP5tRectf);
#ifdef SKIP_ASM
// The bounds of str at the given scale; returns the width.
int cFont::textExtent(const unsigned short* str, tRect* rect, float scale) const
{
    tRect bounds;
    tRect* box = rect ? rect : &bounds;
    box->X = 0;
    box->Y = 0;
    box->W = 0;
    box->H = 0;
    float scaleX = scale * ScaleX;
    float scaleY = scale * ScaleY;
    float x = OffsetX * scaleX;
    float y = OffsetY * scaleY;
    for (; *str; str++) {
        const tGlyph* glyph = findChar(*str);
        if (glyph) {
            int left = box->X;
            int glyphLeft = static_cast<int>(EA::Math::fFloor(x + glyph->xoffset * scaleX));
            box->X = left < glyphLeft ? left : glyphLeft;
            int top = box->Y;
            int glyphTop = static_cast<int>(EA::Math::fFloor(y + (glyph->yoffset + glyph->height) * scaleY));
            box->Y = top < glyphTop ? top : glyphTop;
            int right = box->W;
            int glyphRight = static_cast<int>(EA::Math::fCeil(x + (glyph->xoffset + glyph->width) * scaleX));
            box->W = right > glyphRight ? right : glyphRight;
            int bottom = box->H;
            int glyphBottom = static_cast<int>(EA::Math::fCeil(y + glyph->yoffset * scaleY));
            box->H = bottom > glyphBottom ? bottom : glyphBottom;
            x += glyph->advance * scaleX;
        }
    }
    box->W -= box->X;
    box->H -= box->Y;
    return box->W;
}
#endif

INCLUDE_ASM("render/font", __12cTextPrinter);
#ifdef SKIP_ASM
cTextPrinter::cTextPrinter()
{
    Unknown04 = 0;
}
#endif

INCLUDE_ASM("render/font", _$_12cTextPrinter);
#ifdef SKIP_ASM
cTextPrinter::~cTextPrinter()
{
}
#endif

INCLUDE_ASM("render/font", drawTyped__12cTextPrinteriPCcfffii);
#ifdef SKIP_ASM
void cTextPrinter::drawTyped(int align, const char* text, float scale, float x, float y, int count, int shadow)
{
    unsigned short buffer[176];
    widenText(buffer, text);
    drawTyped(align, scale, x, y, buffer, count, shadow, 1);
}
#endif

INCLUDE_ASM("render/font", drawTyped__12cTextPrinterifffPCUsiii);
#ifdef SKIP_ASM
// Draws the first count characters of text (-1 for all of it) and the one after them at half the alpha.
void cTextPrinter::drawTyped(int align, float scale, float x, float y, const unsigned short* text, int count,
                                   int shadow, int unknown)
{
    float alpha = gShapeRenderer.Colour.A;
    if (count == -1) {
        switch (align) {
        case 0:
            if (shadow) {
                Unknown00->textShadowed(scale, x, y, text);
            } else {
                Unknown00->text(x, y, text, scale);
            }
            break;
        case 1:
            if (shadow) {
                Unknown00->textCentred(scale, x, y, text);
            } else {
                Unknown00->text(x, y, text, scale);
            }
            break;
        case 2:
            if (shadow) {
                Unknown00->textRight(scale, x, y, text);
            } else {
                Unknown00->righttext(x, y, text, scale);
            }
            break;
        }
        return;
    }
    int length = textLength(text);
    unsigned short typed[176];
    unsigned short next[2];
    next[0] = 0;
    copyTextPart(typed, text, count);
    if (count > 0 && count < length) {
        next[1] = 0;
        next[0] = text[count];
    }
    switch (align) {
    case 0:
        if (shadow) {
            Unknown00->textShadowed(scale, x, y, typed);
        } else {
            Unknown00->text(x, y, typed, scale);
        }
        break;
    case 1:
        if (shadow) {
            Unknown00->textCentred(scale, x, y, typed);
        } else {
            Unknown00->text(x, y, typed, scale);
        }
        break;
    case 2:
        if (shadow) {
            Unknown00->textRight(scale, x, y, typed);
        } else {
            Unknown00->righttext(x, y, typed, scale);
        }
        break;
    }
    float width = Unknown00->textExtent(typed, 0, scale);
    if (count > 0 && typed[count - 1] == ' ') {
        width += scale * 6.0f;
    }
    gShapeRenderer.Colour.A *= 0.5f;
    text = next;
    switch (align) {
    case 0:
        if (shadow) {
            Unknown00->textShadowed(scale, x + width, y, text);
        } else {
            Unknown00->text(x + width, y, text, scale);
        }
        break;
    case 1:
        if (shadow) {
            Unknown00->textCentred(scale, x + width, y, text);
        } else {
            Unknown00->text(x + width, y, text, scale);
        }
        break;
    case 2:
        if (shadow) {
            Unknown00->textRight(scale, x + width, y, text);
        } else {
            Unknown00->righttext(x + width, y, text, scale);
        }
        break;
    }
    Unknown00->textExtent(text, 0, scale);
    gShapeRenderer.Colour.A = alpha;
}
#endif

INCLUDE_ASM("render/font", setFont__12cTextPrinterP5cFont);
#ifdef SKIP_ASM
void cTextPrinter::setFont(cFont* font)
{
    Unknown00 = font;
}
#endif

INCLUDE_ASM("render/font", __18cCursorTextPrinter);
#ifdef SKIP_ASM
cCursorTextPrinter::cCursorTextPrinter()
{
}
#endif

INCLUDE_ASM("render/font", _$_18cCursorTextPrinter);
#ifdef SKIP_ASM
cCursorTextPrinter::~cCursorTextPrinter()
{
}
#endif

INCLUDE_ASM("render/font", drawTypedWithCursor__18cCursorTextPrinteriPCcfffiii);
#ifdef SKIP_ASM
void cCursorTextPrinter::drawTypedWithCursor(int align, const char* text, float scale, float x, float y, int count,
                                   int shadow, int cursor)
{
    unsigned short buffer[176];
    widenText(buffer, text);
    drawTypedWithCursor(align, scale, x, y, buffer, count, shadow, cursor);
}
#endif

INCLUDE_ASM("render/font", drawTypedWithCursor__18cCursorTextPrinterifffPCUsiii);
#ifdef SKIP_ASM
void cCursorTextPrinter::drawTypedWithCursor(int align, float scale, float x, float y, const unsigned short* text,
    int count,
                                   int shadow, int cursor)
{
    if (count == -1) {
        if (shadow) {
            Unknown00->textShadowed(scale, x, y, text);
        } else {
            Unknown00->text(x, y, text, scale);
        }
        return;
    }
    int length = textLength(text);
    char typed[176];
    strcpy(typed, "");
    narrowTextPart(typed, text, count);
    drawTyped(align, scale, x, y, text, count, shadow, 0);
    if (--gTextCursorTimer < 0) {
        gTextCursorTimer = 70;
        gTextCursorVisible ^= 1;
    }
    float width = Unknown00->textExtent(typed, 0, scale);
    if (count > 0 && count < length && typed[count - 1] == ' ') {
        width += scale * 6.0f;
    }
    float height = Unknown00->MaxCharHeight * scale;
    cAppMan::TheAppMan->GraphicsMan->SetTexture(-1, 0);
    if (gTextCursorVisible && cursor) {
        gShapeRenderer.drawRect(x + width + 3.0f, y, 10.0f, height);
    }
    if (count > 0 && length >= count && Unknown04) {
        gpBXAudio->func_00214DD0();
    }
}
#endif

INCLUDE_ASM("render/font", _GLOBAL_$I$__5cFonti);

INCLUDE_ASM("render/font", func_0019E720__FPv);

INCLUDE_ASM("render/font", func_0019E760__FPv);

INCLUDE_RODATA("render/font", D_0038CA18);

// The unit's .data, at the end of the file (doc/data_sections.md).
int gTextCursorTimer = 70;
