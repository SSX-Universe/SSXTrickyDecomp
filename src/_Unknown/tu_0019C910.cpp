#include "common.h"
#ifdef SKIP_ASM
#include "_Unknown/tu_0019C910.h"
#include "bx/appman.h"
#include "font_libc.h"
#include "realmem.h"
#include "render/ps2graphicsman.h"
#endif

INCLUDE_ASM("_Unknown/tu_0019C910", linkFont__5cFontPCcii);
#ifdef SKIP_ASM
// 97%, see doc/problematic_functions.md
// Copies the file's glyph table, adding advance to every glyph's, then downloads its texture.
void cFont::linkFont(const char* data, int advance, int offsetY)
{
    const tFontFile* file = reinterpret_cast<const tFontFile*>(data);
    const char* table = data + file->GlyphTableOffset;
    int packed = file->Unknown08 < 200;

    OffsetX = file->OffsetX;
    OffsetY = file->OffsetY + offsetY;
    NumGlyphs = file->NumGlyphs;
    Glyphs = new ("Glyphs", Unknown00) tGlyph[NumGlyphs];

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

INCLUDE_ASM("_Unknown/tu_0019C910", findChar__C5cFonti);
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

INCLUDE_ASM("_Unknown/tu_0019C910", downloadTexture__5cFontPC5SHAPE);
#ifdef SKIP_ASM
// 74%, see doc/problematic_functions.md
// Uploads the font's 4-bit image to a square texture, with a white palette whose alpha ramps from clear to solid.
void cFont::downloadTexture(const SHAPE* shape)
{
    const unsigned char* src = reinterpret_cast<const unsigned char*>(shape + 1);
    int size = 1;
    do {
        size <<= 1;
    } while (!(shape->height < size));
    Unknown34 = Unknown30 = shape->width < size ? size : shape->width;

    char* pixels = new ("FontTemp", Unknown00 ? 0 : 0x10) char[Unknown30 * Unknown34];
    char* palette = new ("FontPalTemp", Unknown00 ? 0 : 0x10) char[0x400];
    MEM_fill(pixels, 0, Unknown30 * Unknown34);
    MEM_fill(pixels, 0, 0x400); // the palette was probably meant

    char* dest = pixels;
    for (int y = 0; y < shape->height; y++) {
        for (int x = 0; x < shape->width / 2; x++) {
            *dest = *src & 0xF;
            dest++;
            *dest = *src >> 4;
            dest++;
            src++;
        }
        dest += Unknown30 - shape->width;
    }

    char* entry = palette;
    for (int i = 0; i < 16; i++) {
        entry[0] = 0x80;
        entry[1] = 0x80;
        entry[2] = 0x80;
        entry[3] = (i << 7) / 15;
        entry += 4;
    }

    TextureID = D_00337C58->Unknown724->AddTexture(pixels, "font", Unknown30, Unknown34, 0, 4, 1, palette,
                                                   GM_TEXTYPE_DYNAMIC);
    delete[] pixels;
    delete[] palette;
}
#endif

INCLUDE_ASM("_Unknown/tu_0019C910", text__5cFontfffPCc);
#ifdef SKIP_ASM
// 94%, see doc/problematic_functions.md
// Draws str at (x, y).
void cFont::text(float x, float y, float scale, const char* str)
{
    cPS2GraphicsMan* graphics = D_00337C58->Unknown724;
    float scaleX = scale * ScaleX;
    float scaleY = scale * ScaleY;
    graphics->func_001E9418(3);
    graphics->func_001E9338(1, 0);
    graphics->SetTexture(TextureID, 0);
    x += OffsetX * scaleX;
    y += OffsetY * scaleY;
    graphics->DrawString3D(*this, x + Unknown20, y + Unknown24, str, scaleX, scaleY, 1.0f / Unknown30,
                           1.0f / Unknown34, D_00337FE8.Colour, D_00337FE8.Z);
}
#endif

INCLUDE_ASM("_Unknown/tu_0019C910", text__5cFontfffPCUs);
#ifdef SKIP_ASM
// 94%, see doc/problematic_functions.md
void cFont::text(float x, float y, float scale, const unsigned short* str)
{
    cPS2GraphicsMan* graphics = D_00337C58->Unknown724;
    float scaleX = scale * ScaleX;
    float scaleY = scale * ScaleY;
    graphics->func_001E9418(3);
    graphics->func_001E9338(1, 0);
    graphics->SetTexture(TextureID, 0);
    x += OffsetX * scaleX;
    y += OffsetY * scaleY;
    graphics->DrawString3D(*this, x + Unknown20, y + Unknown24, str, scaleX, scaleY, 1.0f / Unknown30,
                           1.0f / Unknown34, D_00337FE8.Colour, D_00337FE8.Z);
}
#endif

INCLUDE_ASM("_Unknown/tu_0019C910", centertext__5cFontfffPCc);
#ifdef SKIP_ASM
void cFont::centertext(float x, float y, float scale, const char* str)
{
    unsigned short buffer[200];
    func_0017CCB8(buffer, str);
    centertext(x, y, scale, buffer);
}
#endif

INCLUDE_ASM("_Unknown/tu_0019C910", centertext__5cFontfffPCUs);

INCLUDE_ASM("_Unknown/tu_0019C910", righttext__5cFontfffPCc);
#ifdef SKIP_ASM
void cFont::righttext(float x, float y, float scale, const char* str)
{
    unsigned short buffer[200];
    func_0017CCB8(buffer, str);
    righttext(x, y, scale, buffer);
}
#endif

INCLUDE_ASM("_Unknown/tu_0019C910", righttext__5cFontfffPCUs);

INCLUDE_ASM("_Unknown/tu_0019C910", func_0019D3F0__5cFontfffPCce);
#ifdef SKIP_ASM
// Draws the formatted text over a black copy of itself two units down and to the right, one draw layer below.
void cFont::func_0019D3F0(float scale, float x, float y, const char* format, ...)
{
    char buffer[0x800];
    va_list args;
    va_start(args, format);
    vsprintf(buffer, format, args);

    int layer = D_00337C58->Unknown724->func_001E9448() - 1;
    tARGB colour = D_00337FE8.Colour;
    D_00337FE8.Colour.R = 0.0f;
    D_00337FE8.Colour.G = 0.0f;
    D_00337FE8.Colour.B = 0.0f;
    if (layer < 0) {
        layer = 0;
    }
    D_00337C58->Unknown724->func_001E9458(layer);
    text(x + 2.0f, y + 2.0f, scale, buffer);
    D_00337FE8.Colour.R = colour.R;
    D_00337FE8.Colour.G = colour.G;
    D_00337FE8.Colour.B = colour.B;
    D_00337C58->Unknown724->func_001E9458(layer + 1);
    text(x, y, scale, buffer);
}
#endif

INCLUDE_ASM("_Unknown/tu_0019C910", func_0019D568__FiPCUsfff);

INCLUDE_ASM("_Unknown/tu_0019C910", func_0019D6E0);

INCLUDE_ASM("_Unknown/tu_0019C910", func_0019D770__FiPCUsfff);

INCLUDE_ASM("_Unknown/tu_0019C910", func_0019D800__5cFontfffPCc);
#ifdef SKIP_ASM
void cFont::func_0019D800(float scale, float x, float y, const char* str)
{
    unsigned short buffer[200];
    func_0017CCB8(buffer, str);
    func_0019D868(scale, x, y, buffer);
}
#endif

INCLUDE_ASM("_Unknown/tu_0019C910", func_0019D868__5cFontfffPCUs);

INCLUDE_ASM("_Unknown/tu_0019C910", textf__5cFontfffPCce);
#ifdef SKIP_ASM
void cFont::textf(float scale, float x, float y, const char* format, ...)
{
    char buffer[0x800];
    va_list args;
    va_start(args, format);
    vsprintf(buffer, format, args);
    text(x, y, scale, buffer);
}
#endif

INCLUDE_ASM("_Unknown/tu_0019C910", func_0019D960);

INCLUDE_ASM("_Unknown/tu_0019C910", charAdvance__C5cFontc);
#ifdef SKIP_ASM
// How far ch moves the position on, 0 when the font doesn't have it.
int cFont::charAdvance(char ch) const
{
    const tGlyph* glyph = findChar(static_cast<unsigned char>(ch));
    return glyph ? glyph->advance : 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_0019C910", charAdvance__C5cFontUs);
#ifdef SKIP_ASM
int cFont::charAdvance(unsigned short ch) const
{
    const tGlyph* glyph = findChar(ch);
    return glyph ? glyph->advance : 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_0019C910", func_0019DA30__FP9tFE3DFontPCcP8t4Vectorf);

INCLUDE_ASM("_Unknown/tu_0019C910", func_0019DC78__FP9tFE3DFontPCUsP8t4Vectorf);

INCLUDE_ASM("_Unknown/tu_0019C910", __14cUnknown19DEC0);
#ifdef SKIP_ASM
cUnknown19DEC0::cUnknown19DEC0()
{
    Unknown04 = 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_0019C910", _$_14cUnknown19DEC0);
#ifdef SKIP_ASM
cUnknown19DEC0::~cUnknown19DEC0()
{
}
#endif

INCLUDE_ASM("_Unknown/tu_0019C910", func_0019DEF0__14cUnknown19DEC0iPCcfffii);
#ifdef SKIP_ASM
void cUnknown19DEC0::func_0019DEF0(int align, const char* text, float scale, float x, float y, int count, int shadow)
{
    unsigned short buffer[176];
    func_0017CCB8(buffer, text);
    func_0019DF90(align, buffer, scale, x, y, count, shadow, 1);
}
#endif

INCLUDE_ASM("_Unknown/tu_0019C910", func_0019DF90__14cUnknown19DEC0iPCUsfffiii);

INCLUDE_ASM("_Unknown/tu_0019C910", func_0019E380__14cUnknown19DEC0P5cFont);
#ifdef SKIP_ASM
void cUnknown19DEC0::func_0019E380(cFont* font)
{
    Unknown00 = font;
}
#endif

INCLUDE_ASM("_Unknown/tu_0019C910", __14cUnknown19E388);
#ifdef SKIP_ASM
cUnknown19E388::cUnknown19E388()
{
}
#endif

INCLUDE_ASM("_Unknown/tu_0019C910", _$_14cUnknown19E388);
#ifdef SKIP_ASM
cUnknown19E388::~cUnknown19E388()
{
}
#endif

INCLUDE_ASM("_Unknown/tu_0019C910", func_0019E3B8__14cUnknown19E388iPCcfffiii);
#ifdef SKIP_ASM
void cUnknown19E388::func_0019E3B8(int align, const char* text, float scale, float x, float y, int count,
                                   int shadow, int cursor)
{
    unsigned short buffer[176];
    func_0017CCB8(buffer, text);
    func_0019E460(align, buffer, scale, x, y, count, shadow, cursor);
}
#endif

INCLUDE_ASM("_Unknown/tu_0019C910", func_0019E460__14cUnknown19E388iPCUsfffiii);
