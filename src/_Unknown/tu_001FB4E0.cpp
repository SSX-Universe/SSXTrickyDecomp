#include "common.h"
#ifdef SKIP_ASM
#include "bx/appman.h"
#include "render/bxps2tex.h"
#include "render/ps2graphicsman.h"
#include "render/unknown337fe8.h"
#include "ui/overlayrecord.h"
#include "ui/uidef.h"
#include <string.h>

// The orders of the 4 and 8 bit texture swizzles (SSX 3's kSwizzle4Order, kSwizzle8Order, and the block and column orders
// of each).
extern unsigned int D_00340B10[256];
extern unsigned int D_00340F10[128];
extern unsigned int D_00341110[32];
extern unsigned int D_00341190[32];
extern unsigned int D_00341210[32];
extern unsigned int D_00341290[32];

inline tVec4F operator*(const tVec4F& a, float scale)
{
    tVec4F result = a;
    result.X *= scale;
    result.Y *= scale;
    result.Z *= scale;
    result.W *= scale;
    return result;
}

inline tVec4F operator+(const tVec4F& a, const tVec4F& b)
{
    tVec4F result = a;
    result.X += b.X;
    result.Y += b.Y;
    result.Z += b.Z;
    result.W += b.W;
    return result;
}
#endif

INCLUDE_ASM("_Unknown/tu_001FB4E0", Swizzle4Block__10cPS2TexManPUcT1);
#ifdef SKIP_ASM
// Swizzles four 64-byte blocks of 4-bit texels through the D_00340B10 nibble order (the odd blocks use its
// second half), two nibbles per output byte (unnamed).
int cPS2TexMan::Swizzle4Block(unsigned char* src, unsigned char* dst)
{
    unsigned int n = 0;
    unsigned int i;
    unsigned char* block = src;
    for (i = 0; i < 4; i++) {
        unsigned int k = (i & 1) << 7;
        unsigned int j;
        for (j = 0; j < 16; j++) {
            unsigned int m;
            for (m = 0; m < 4; m++) {
                unsigned int index = D_00340B10[k++];
                int loShift = (index & 1) * 4;
                unsigned int byte = index >> 1;
                unsigned char* loSrc = &block[byte];
                index = D_00340B10[k++];
                int hiShift = (index & 1) * 4;
                byte = index >> 1;
                int lo = (*loSrc & (0xF << loShift)) >> loShift;
                unsigned char hi = (block[byte] & (0xF << hiShift)) >> hiShift;
                dst[n] = lo | ((hi * 0x10) & ~0xF);
                n++;
            }
        }
        block += 0x40;
    }
    return 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_001FB4E0", Swizzle8Block__10cPS2TexManPUcT1);
#ifdef SKIP_ASM
// Swizzles four 64-byte blocks through the D_00340F10 byte order (the odd blocks use its second half) (unnamed).
int cPS2TexMan::Swizzle8Block(unsigned char* src, unsigned char* dst)
{
    int n = 0;
    for (unsigned int i = 0; i < 4; i++) {
        unsigned int k = (i & 1) * 64;
        for (unsigned int j = 0; j < 16; j++) {
            for (unsigned int m = 0; m < 4; m++) {
                dst[n++] = src[D_00340F10[k++]];
            }
        }
        src += 64;
    }
    return 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_001FB4E0", Swizzle4Tile__10cPS2TexManiiPUcT3);
#ifdef SKIP_ASM
// A row of a swizzle block, copied whole (no source name).
struct tSwizzleRow16 {
    unsigned char b[16];
};

struct tTexRow32 {
    unsigned char b[32];
};

// Rearranges a 4-bit texture tile block by block: block (x, y) of the source goes through Swizzle4Block and lands in
// the slot the two tables give (unnamed). The row pitches are fixed (0x40 in, 0x100 out).
int cPS2TexMan::Swizzle4Tile(int width, int height, unsigned char* src, unsigned char* dst)
{
    int slotX[32];
    int slotY[32];
    unsigned char block[0x100];
    unsigned char out[0x100];
    int n = 0;
    int i;
    int j;
    int k;
    for (i = 0; i < 4; i++) {
        for (j = 0; j < 8; j++) {
            int slot = D_00341190[n++];
            slotX[slot] = j;
            slotY[slot] = i;
        }
    }
    int blocksX = width / 32;
    int blocksY = height / 16;
    int srcPitch = 0x40;
    int dstPitch = 0x100;
    memset(block, 0, 0x100);
    memset(out, 0, 0x100);
    for (i = 0; i < blocksY; i++) {
        for (j = 0; j < blocksX; j++) {
            int id = D_00341110[i * blocksX + j];
            tSwizzleRow16* srcRow = reinterpret_cast<tSwizzleRow16*>(src + (i * 16) * srcPitch + j * 16);
            tSwizzleRow16* blockRow = reinterpret_cast<tSwizzleRow16*>(block);
            for (k = 0; k < 16; k++) {
                *blockRow = *srcRow;
                blockRow++;
                srcRow += 4;
            }
            Swizzle4Block(block, out);
            tTexRow32* outRow = reinterpret_cast<tTexRow32*>(out);
            tTexRow32* dstRow = reinterpret_cast<tTexRow32*>(dst + (slotY[id] * 8) * dstPitch + slotX[id] * 32);
            for (k = 0; k < 8; k++) {
                *dstRow = *outRow;
                outRow++;
                dstRow += 8;
            }
        }
    }
    return 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_001FB4E0", Swizzle8Tile__10cPS2TexManiiPUcT3);
#ifdef SKIP_ASM
// Rearranges an 8-bit texture tile block by block: block (x, y) of the source goes through Swizzle8Block and lands in
// the slot the two tables give (unnamed). The row pitches are fixed (0x80 in, 0x100 out).
int cPS2TexMan::Swizzle8Tile(int width, int height, unsigned char* src, unsigned char* dst)
{
    int slotX[32];
    int slotY[32];
    unsigned char block[0x100];
    unsigned char out[0x100];
    int n = 0;
    int i;
    int j;
    int k;
    for (i = 0; i < 4; i++) {
        for (j = 0; j < 8; j++) {
            int slot = D_00341290[n++];
            slotX[slot] = j;
            slotY[slot] = i;
        }
    }
    int blocksX = width / 16;
    int blocksY = height / 16;
    int srcPitch = 0x80;
    int dstPitch = 0x100;
    memset(block, 0, 0x100);
    memset(out, 0, 0x100);
    for (i = 0; i < blocksY; i++) {
        for (j = 0; j < blocksX; j++) {
            int id = D_00341210[i * blocksX + j];
            tSwizzleRow16* srcRow = reinterpret_cast<tSwizzleRow16*>(src + (i * 16) * srcPitch + j * 16);
            tSwizzleRow16* blockRow = reinterpret_cast<tSwizzleRow16*>(block);
            for (k = 0; k < 16; k++) {
                *blockRow = *srcRow;
                blockRow++;
                srcRow += 8;
            }
            Swizzle8Block(block, out);
            tTexRow32* outRow = reinterpret_cast<tTexRow32*>(out);
            tTexRow32* dstRow = reinterpret_cast<tTexRow32*>(dst + (slotY[id] * 8) * dstPitch + slotX[id] * 32);
            for (k = 0; k < 8; k++) {
                *dstRow = *outRow;
                outRow++;
                dstRow += 8;
            }
        }
    }
    return 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_001FB4E0", Swizzle4__10cPS2TexManiiPUcT3);
#ifdef SKIP_ASM
// Rearranges a whole 4-bit texture in 128x128 tiles through Swizzle4Tile (unnamed; no caller). Returns -1 when a
// side is not a power of two up to 1024.
int cPS2TexMan::Swizzle4(int width, int height, unsigned char* src, unsigned char* dst)
{
    unsigned char tile[0x2000];
    unsigned char out[0x2000];
    int i;
    int j;
    int k;

    for (i = 0; i < 11; i++) {
        if (width == (0x400 >> i)) {
            break;
        }
    }
    if (i == 11) {
        return -1;
    }
    memset(tile, 0, 0x2000);
    memset(out, 0, 0x2000);
    for (i = 0; i < 11; i++) {
        if (height == (0x400 >> i)) {
            break;
        }
    }
    if (i == 11) {
        return -1;
    }

    int tilesX = (width - 1) / 128 + 1;
    int tilesY = (height - 1) / 128 + 1;
    int srcRowBytes;
    int srcRows;
    int dstRows;
    int dstRowBytes;
    if (tilesX == 1) {
        srcRowBytes = width / 2;
        dstRows = width / 4;
    } else {
        srcRowBytes = 0x40;
        dstRows = 0x20;
    }
    if (tilesY == 1) {
        srcRows = height;
        dstRowBytes = height * 2;
    } else {
        dstRowBytes = 0x100;
        srcRows = 0x80;
    }

    for (i = 0; i < tilesY; i++) {
        for (j = 0; j < tilesX; j++) {
            unsigned char* tileRow = tile;
            unsigned char* srcRow = src + srcRowBytes * i * 128 * tilesX + srcRowBytes * j;
            for (k = 0; k < srcRows; k++) {
                memcpy(tileRow, srcRow, srcRowBytes);
                srcRow += srcRowBytes * tilesX;
                tileRow += 0x40;
            }
            Swizzle4Tile(0x80, 0x80, tile, out);
            unsigned char* outRow = out;
            unsigned char* dstRow = dst + dstRowBytes * i * 32 * tilesX + dstRowBytes * j;
            for (k = 0; k < dstRows; k++) {
                memcpy(dstRow, outRow, dstRowBytes);
                dstRow += dstRowBytes * tilesX;
                outRow += 0x100;
            }
        }
    }
    return 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_001FB4E0", Swizzle8__10cPS2TexManiiPcT3);
#ifdef SKIP_ASM
// Rearranges a whole 8-bit texture in 128x64 tiles through Swizzle8Tile (unnamed). Returns -1 when a side is
// not a power of two up to 1024.
int cPS2TexMan::Swizzle8(int width, int height, char* buffer, char* data)
{
    unsigned char tile[0x2000];
    unsigned char out[0x2000];
    unsigned char* src = reinterpret_cast<unsigned char*>(buffer);
    unsigned char* dst = reinterpret_cast<unsigned char*>(data);
    int i;
    int j;
    int k;
    for (i = 0; i < 11; i++) {
        if (width == (0x400 >> i)) {
            break;
        }
    }
    if (i == 11) {
        return -1;
    }
    for (i = 0; i < 11; i++) {
        if (height == (0x400 >> i)) {
            break;
        }
    }
    if (i == 11) {
        return -1;
    }
    memset(tile, 0, 0x2000);
    memset(out, 0, 0x2000);
    int lastX = (width - 1) / 128;
    int tilesY = (height - 1) / 64 + 1;
    int tilesX = lastX + 1;
    int srcRowBytes;
    int dstRowBytes;
    int srcRows;
    int dstRows;
    if (lastX == 0) {
        srcRowBytes = width;
        dstRowBytes = srcRowBytes * 2;
    } else {
        srcRowBytes = 0x80;
        dstRowBytes = 0x100;
    }
    if (tilesY == 1) {
        srcRows = height;
        dstRows = height / 2;
    } else {
        srcRows = 0x40;
        dstRows = 0x20;
    }
    for (i = 0; i < tilesY; i++) {
        for (j = 0; j < tilesX; j++) {
            unsigned char* srcRow = src + srcRowBytes * i * 64 * tilesX + srcRowBytes * j;
            unsigned char* tileRow = tile;
            for (k = 0; k < srcRows; k++) {
                memcpy(tileRow, srcRow, srcRowBytes);
                srcRow += srcRowBytes * tilesX;
                tileRow += 0x80;
            }
            Swizzle8Tile(0x80, 0x40, tile, out);
            unsigned char* dstRow = dst + dstRowBytes * tilesX * (i * dstRows) + dstRowBytes * j;
            unsigned char* outRow = out;
            for (k = 0; k < dstRows; k++) {
                memcpy(dstRow, outRow, dstRowBytes);
                dstRow += dstRowBytes * tilesX;
                outRow += 0x100;
            }
        }
    }
    return 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_001FB4E0", func_001FC178__FPvffffi);
#ifdef SKIP_ASM
// Draws a texture's rectangle. The flags: 1 mirrors it, 2 turns it upside down, 4 and 8 put (x, y) at the bottom and at
// the right, 0x10 turns it on its side, 0x20 and 0x40 centre it.
void func_001FC178(void* object, float x, float y, float width, float height, int flags)
{
    tOverlayRecord* record = static_cast<tOverlayRecord*>(object);
    cPS2GraphicsMan* graphics = D_00337C58->Unknown724;
    graphics->SetTexture(record->Unknown00, 0);
    float drawX = x;
    float drawY = y;
    float top = record->Unknown0C;
    float left = record->Unknown10;
    float bottom = record->Unknown18;
    float right = record->Unknown14;
    float oldTop = top;
    float oldLeft = left;
    if (flags & 1) {
        left = right;
        right = oldLeft;
    }
    if (flags & 2) {
        top = bottom;
        bottom = oldTop;
    }
    if (flags & 4) {
        drawY -= (flags & 0x10) ? width : height;
    }
    if (flags & 8) {
        drawX -= (flags & 0x10) ? height : width;
    }
    if (flags & 0x60) {
        if (flags & 0x10) {
            if (flags & 0x20) {
                drawX -= height * 0.5f;
            }
            if (flags & 0x40) {
                drawY -= width * 0.5f;
            }
        } else {
            if (flags & 0x20) {
                drawX -= width * 0.5f;
            }
            if (flags & 0x40) {
                drawY -= height * 0.5f;
            }
        }
    }
    if (flags & 0x10) {
        D_00337FE8.func_0019BDF8(drawX, drawY, height, width, top, left, right, bottom);
    } else {
        D_00337FE8.func_0019B730(drawX, drawY, width, height, top, left, right, bottom);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_001FB4E0", func_001FC330__FPvffiffRC6tVec4FT6T6T6);
#ifdef SKIP_ASM
// The same with a colour for each corner.
void func_001FC330(void* object, float x, float y, int flags, float width, float height, const tVec4F& colour0,
                   const tVec4F& colour1, const tVec4F& colour2, const tVec4F& colour3)
{
    tOverlayRecord* record = static_cast<tOverlayRecord*>(object);
    cPS2GraphicsMan* graphics = D_00337C58->Unknown724;
    graphics->SetTexture(record->Unknown00, 0);
    float drawX = x;
    float drawY = y;
    float top = record->Unknown0C;
    float left = record->Unknown10;
    float bottom = record->Unknown18;
    float right = record->Unknown14;
    float oldTop = top;
    float oldLeft = left;
    tVec4F topLeft = colour0;
    tVec4F topRight = colour1;
    tVec4F bottomLeft = colour2;
    tVec4F bottomRight = colour3;
    if (flags & 1) {
        left = right;
        right = oldLeft;
        tVec4F colour = topLeft;
        topLeft = topRight;
        topRight = colour;
        colour = bottomLeft;
        bottomLeft = bottomRight;
        bottomRight = colour;
    }
    if (flags & 2) {
        top = bottom;
        bottom = oldTop;
        tVec4F colour = topLeft;
        topLeft = bottomLeft;
        bottomLeft = colour;
        colour = topRight;
        topRight = bottomRight;
        bottomRight = colour;
    }
    if (flags & 4) {
        drawY -= (flags & 0x10) ? width : height;
    }
    if (flags & 8) {
        drawX -= (flags & 0x10) ? height : width;
    }
    if (flags & 0x60) {
        if (flags & 0x10) {
            if (flags & 0x20) {
                drawX -= height * 0.5f;
            }
            if (flags & 0x40) {
                drawY -= width * 0.5f;
            }
        } else {
            if (flags & 0x20) {
                drawX -= width * 0.5f;
            }
            if (flags & 0x40) {
                drawY -= height * 0.5f;
            }
        }
    }
    if (flags & 0x10) {
        D_00337FE8.func_0019BF90(drawX, drawY, height, width, topLeft, topRight, bottomLeft, bottomRight, top, left, right, bottom);
    } else {
        D_00337FE8.func_0019B4D8(drawX, drawY, width, height, topLeft, topRight, bottomLeft, bottomRight, top, left, right, bottom);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_001FB4E0", func_001FC728__FPvffffiff);
#ifdef SKIP_ASM
// Fills a rectangle with tiles of a texture, tilesX by tilesY of them; the last ones are cut off. The flags are
// func_001FC178's.
void func_001FC728(void* object, float x, float y, float width, float height, int flags, float tilesX, float tilesY)
{
    tOverlayRecord* record = static_cast<tOverlayRecord*>(object);
    cPS2GraphicsMan* graphics = D_00337C58->Unknown724;
    graphics->SetTexture(record->Unknown00, 0);
    float drawX = x;
    float drawY = y;
    float top = record->Unknown0C;
    float left = record->Unknown10;
    float bottom = record->Unknown18;
    float right = record->Unknown14;
    float oldTop = top;
    float oldLeft = left;
    if (tilesX <= 0.0f || tilesY <= 0.0f) {
        return;
    }
    float tileWidth = width / tilesX;
    float tileHeight = height / tilesY;
    if (flags & 1) {
        left = right;
        right = oldLeft;
    }
    if (flags & 2) {
        top = bottom;
        bottom = oldTop;
    }
    if (flags & 4) {
        drawY -= height;
    }
    if (flags & 8) {
        drawX -= width;
    }
    if (flags & 0x20) {
        drawX -= width * 0.5f;
    }
    if (flags & 0x40) {
        drawY -= height * 0.5f;
    }
    int rows = static_cast<int>(tilesY);
    int columns = static_cast<int>(tilesX);
    float tileX;
    float tileY = drawY;
    int i;
    int j;
    if (rows) {
        for (i = 0; i < rows; i++) {
            tileX = drawX;
            if (flags & 0x10) {
                for (j = 0; j < columns; j++) {
                    D_00337FE8.func_0019BDF8(tileX, tileY, tileWidth, tileHeight, top, left, right, bottom);
                    tileX += tileWidth;
                }
                if (columns != tilesX) {
                    D_00337FE8.func_0019BDF8(tileX, tileY, drawX + width - tileX, tileHeight, top, left, right,
                                             top + (bottom - top) * (tilesX - columns));
                }
            } else {
                for (j = 0; j < columns; j++) {
                    D_00337FE8.func_0019B730(tileX, tileY, tileWidth, tileHeight, top, left, right, bottom);
                    tileX += tileWidth;
                }
                if (columns != tilesX) {
                    D_00337FE8.func_0019B730(tileX, tileY, drawX + width - tileX, tileHeight, top, left,
                                             left + (right - left) * (tilesX - columns), bottom);
                }
            }
            tileY += tileHeight;
        }
    }
    if (rows != tilesY) {
        tileX = drawX;
        if (flags & 0x10) {
            left += (right - left) * (1.0f - (tilesY - rows));
            tileHeight = drawY + height - tileY;
            for (j = 0; j < columns; j++) {
                D_00337FE8.func_0019BDF8(tileX, tileY, tileWidth, tileHeight, top, left, right, bottom);
                tileX += tileWidth;
            }
            if (columns != tilesX) {
                D_00337FE8.func_0019BDF8(tileX, tileY, drawX + width - tileX, tileHeight, top, left, right,
                                         top + (bottom - top) * (tilesX - columns));
            }
        } else {
            float lastBottom = top + (bottom - top) * (tilesY - rows);
            tileHeight = drawY + height - tileY;
            for (j = 0; j < columns; j++) {
                D_00337FE8.func_0019B730(tileX, tileY, tileWidth, tileHeight, top, left, right, lastBottom);
                tileX += tileWidth;
            }
            if (columns != tilesX) {
                D_00337FE8.func_0019B730(tileX, tileY, drawX + width - tileX, tileHeight, top, left,
                                         left + (right - left) * (tilesX - columns), lastBottom);
            }
        }
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_001FB4E0", func_001FCCC8__FPvffffiffRC6tVec4FT8T8T8);
#ifdef SKIP_ASM
// The same with a colour for each corner of the rectangle; the tiles' corners get colours in between.
void func_001FCCC8(void* object, float x, float y, float width, float height, int flags, float tilesX, float tilesY,
                   const tVec4F& colour0, const tVec4F& colour1, const tVec4F& colour2, const tVec4F& colour3)
{
    tOverlayRecord* record = static_cast<tOverlayRecord*>(object);
    cPS2GraphicsMan* graphics = D_00337C58->Unknown724;
    graphics->SetTexture(record->Unknown00, 0);
    float drawX = x;
    float drawY = y;
    float top = record->Unknown0C;
    float left = record->Unknown10;
    float bottom = record->Unknown18;
    float right = record->Unknown14;
    float oldTop = top;
    float oldLeft = left;
    tVec4F topLeft = colour0;
    tVec4F topRight = colour1;
    tVec4F bottomLeft = colour2;
    tVec4F bottomRight = colour3;
    if (tilesX <= 0.0f || tilesY <= 0.0f) {
        return;
    }
    float tileWidth = width / tilesX;
    float tileHeight = height / tilesY;
    if (flags & 1) {
        left = right;
        right = oldLeft;
        tVec4F colour = topLeft;
        topLeft = topRight;
        topRight = colour;
        colour = bottomLeft;
        bottomLeft = bottomRight;
        bottomRight = colour;
    }
    if (flags & 2) {
        top = bottom;
        bottom = oldTop;
        tVec4F colour = topLeft;
        topLeft = bottomLeft;
        bottomLeft = colour;
        colour = topRight;
        topRight = bottomRight;
        bottomRight = colour;
    }
    if (flags & 0x10) {
        tVec4F colour = topLeft;
        topLeft = topRight;
        topRight = bottomRight;
        bottomRight = bottomLeft;
        bottomLeft = colour;
    }
    if (flags & 4) {
        drawY -= height;
    }
    if (flags & 8) {
        drawX -= width;
    }
    if (flags & 0x20) {
        drawX -= width * 0.5f;
    }
    if (flags & 0x40) {
        drawY -= height * 0.5f;
    }
    int rows = static_cast<int>(tilesY);
    int columns = static_cast<int>(tilesX);
    float tileX;
    float tileY = drawY;
    int i;
    int j;
    if (rows) {
        tVec4F rowLeft = topLeft;
        tVec4F rowRight = topRight;
        tVec4F nextLeft;
        tVec4F nextRight;
        for (i = 0; i < rows; i++) {
            if (i + 1 == rows) {
                nextLeft = bottomLeft;
                nextRight = bottomRight;
            } else {
                float part = (i + 1) / tilesY;
                nextLeft = bottomLeft * part + topLeft * (1.0f - part);
                nextRight = bottomRight * part + topRight * (1.0f - part);
            }
            tVec4F leftTop;
            tVec4F leftBottom;
            tVec4F rightTop;
            tVec4F rightBottom;
            tileX = drawX;
            if (flags & 0x10) {
                leftTop = rowLeft;
                leftBottom = nextLeft;
                for (j = 0; j < columns; j++) {
                    if (j + 1 == columns) {
                        rightTop = rowRight;
                        rightBottom = nextRight;
                    } else {
                        float part = (j + 1) / tilesX;
                        rightTop = rowRight * part + rowLeft * (1.0f - part);
                        rightBottom = nextRight * part + nextLeft * (1.0f - part);
                    }
                    D_00337FE8.func_0019BF90(tileX, tileY, tileWidth, tileHeight, leftBottom, leftTop, rightBottom, rightTop, top, left, right, bottom);
                    tileX += tileWidth;
                    leftTop = rightTop;
                    leftBottom = rightBottom;
                }
                if (columns != tilesX) {
                    rightTop = rowRight;
                    rightBottom = nextRight;
                    D_00337FE8.func_0019BF90(tileX, tileY, drawX + width - tileX, tileHeight, leftBottom, leftTop, rightBottom, rightTop, top, left, right,
                                             top + (bottom - top) * (tilesX - columns));
                }
            } else {
                leftTop = rowLeft;
                leftBottom = nextLeft;
                for (j = 0; j < columns; j++) {
                    if (j + 1 == columns) {
                        rightTop = rowRight;
                        rightBottom = nextRight;
                    } else {
                        float part = (j + 1) / tilesX;
                        rightTop = rowRight * part + rowLeft * (1.0f - part);
                        rightBottom = nextRight * part + nextLeft * (1.0f - part);
                    }
                    D_00337FE8.func_0019B4D8(tileX, tileY, tileWidth, tileHeight, leftTop, rightTop, leftBottom, rightBottom, top, left, right, bottom);
                    tileX += tileWidth;
                    leftTop = rightTop;
                    leftBottom = rightBottom;
                }
                if (columns != tilesX) {
                    rightTop = rowRight;
                    rightBottom = nextRight;
                    D_00337FE8.func_0019B4D8(tileX, tileY, drawX + width - tileX, tileHeight, leftTop, rightTop, leftBottom, rightBottom, top, left, left + (right - left) * (tilesX - columns),
                                             bottom);
                }
            }
            tileY += tileHeight;
            rowLeft = nextLeft;
            rowRight = nextRight;
        }
        topLeft = nextLeft;
        topRight = nextRight;
    }
    if (rows != tilesY) {
        tVec4F leftTop = topLeft;
        tVec4F rightTop = topRight;
        tVec4F leftBottom = bottomLeft;
        tVec4F rightBottom = bottomRight;
        tileX = drawX;
        if (flags & 0x10) {
            float lastLeft = left + (right - left) * (1.0f - (tilesY - rows));
            float lastHeight = drawY + height - tileY;
            for (j = 0; j < columns; j++) {
                if (j + 1 == columns) {
                    rightTop = topRight;
                    rightBottom = bottomRight;
                } else {
                    float part = (j + 1) / tilesX;
                    rightTop = topRight * part + topLeft * (1.0f - part);
                    rightBottom = bottomRight * part + bottomLeft * (1.0f - part);
                }
                D_00337FE8.func_0019BF90(tileX, tileY, tileWidth, lastHeight, leftBottom, leftTop, rightBottom, rightTop, top, lastLeft, right, bottom);
                tileX += tileWidth;
                leftTop = rightTop;
                leftBottom = rightBottom;
            }
            if (columns != tilesX) {
                rightTop = topRight;
                rightBottom = bottomRight;
                D_00337FE8.func_0019BF90(tileX, tileY, drawX + width - tileX, lastHeight, leftBottom, leftTop, rightBottom, rightTop, top, lastLeft, right,
                                         top + (bottom - top) * (tilesX - columns));
            }
        } else {
            float lastBottom = top + (bottom - top) * (tilesY - rows);
            float lastHeight = drawY + height - tileY;
            for (j = 0; j < columns; j++) {
                if (j + 1 == columns) {
                    rightTop = topRight;
                    rightBottom = bottomRight;
                } else {
                    float part = (j + 1) / tilesX;
                    rightTop = topRight * part + topLeft * (1.0f - part);
                    rightBottom = bottomRight * part + bottomLeft * (1.0f - part);
                }
                D_00337FE8.func_0019B4D8(tileX, tileY, tileWidth, lastHeight, leftTop, rightTop, leftBottom, rightBottom, top, left, right, lastBottom);
                tileX += tileWidth;
                leftTop = rightTop;
                leftBottom = rightBottom;
            }
            if (columns != tilesX) {
                rightTop = topRight;
                rightBottom = bottomRight;
                D_00337FE8.func_0019B4D8(tileX, tileY, drawX + width - tileX, lastHeight, leftTop, rightTop, leftBottom, rightBottom, top, left, left + (right - left) * (tilesX - columns),
                                         lastBottom);
            }
        }
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_001FB4E0", func_001FEAF0__FPvfffiff);
#ifdef SKIP_ASM
// func_001FC178 turned by an angle.
void func_001FEAF0(void* object, float angle, float x, float y, int flags, float width, float height)
{
    tOverlayRecord* record = static_cast<tOverlayRecord*>(object);
    cPS2GraphicsMan* graphics = D_00337C58->Unknown724;
    graphics->SetTexture(record->Unknown00, 0);
    float drawX = x;
    float drawY = y;
    float top = record->Unknown0C;
    float left = record->Unknown10;
    float bottom = record->Unknown18;
    float right = record->Unknown14;
    float oldTop = top;
    float oldLeft = left;
    if (flags & 1) {
        left = right;
        right = oldLeft;
    }
    if (flags & 2) {
        top = bottom;
        bottom = oldTop;
    }
    if (flags & 4) {
        drawY -= (flags & 0x10) ? width : height;
    }
    if (flags & 8) {
        drawX -= (flags & 0x10) ? height : width;
    }
    if (flags & 0x60) {
        if (flags & 0x10) {
            if (flags & 0x20) {
                drawX -= height * 0.5f;
            }
            if (flags & 0x40) {
                drawY -= width * 0.5f;
            }
        } else {
            if (flags & 0x20) {
                drawX -= width * 0.5f;
            }
            if (flags & 0x40) {
                drawY -= height * 0.5f;
            }
        }
    }
    D_00337FE8.func_0019BB48(angle, drawX, drawY, width, height, top, left, right, bottom);
}
#endif

INCLUDE_ASM("_Unknown/tu_001FB4E0", func_001FEC90);
