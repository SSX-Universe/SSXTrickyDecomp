#include "common.h"
#ifdef SKIP_ASM
#include "bx/appman.h"
#include "render/ps2bezierman.h"
#include "render/lightmangeneric.h"
#include "render/ps2lightman.h"
#include "render/ps2drawstate.h"
#include "render/bxps2tex.h"
#include "render/graphicsman.h"
#include "render/2drender.h"
#include "ui/overlayrecord.h"
#include <string.h>
#include "render/ps2screentint.h"

// Where the texels and blocks of a 4 or 8 bit texture go when it is swizzled, so that it can be sent as 32 bit data.
// Descriptive name.
extern unsigned int kSwizzle4Order[256];
// Descriptive name.
extern unsigned int kSwizzle8Order[128];
// Descriptive name.
extern unsigned int kSwizzleBlockOrderA[32];
// Descriptive name.
extern unsigned int kSwizzleColumnOrderA[32];
// Descriptive name.
extern unsigned int kSwizzleBlockOrderB[32];
// Descriptive name.
extern unsigned int kSwizzleColumnOrderB[32];

inline tARGB operator*(const tARGB& a, float scale)
{
    tARGB result = a;
    result.A *= scale;
    result.R *= scale;
    result.G *= scale;
    result.B *= scale;
    return result;
}

inline tARGB operator+(const tARGB& a, const tARGB& b)
{
    tARGB result = a;
    result.A += b.A;
    result.R += b.R;
    result.G += b.G;
    result.B += b.B;
    return result;
}
#endif

INCLUDE_ASM("render/ps2screentint", Swizzle4Block__10cPS2TexManPUcT1);
#ifdef SKIP_ASM
// Swizzles four 64-byte blocks of 4-bit texels through the kSwizzle4Order nibble order (the odd blocks use its
// second half), two nibbles per output byte.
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
                unsigned int index = kSwizzle4Order[k++];
                int loShift = (index & 1) * 4;
                unsigned int byte = index >> 1;
                unsigned char* loSrc = &block[byte];
                index = kSwizzle4Order[k++];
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

INCLUDE_ASM("render/ps2screentint", Swizzle8Block__10cPS2TexManPUcT1);
#ifdef SKIP_ASM
// Swizzles four 64-byte blocks through the kSwizzle8Order byte order (the odd blocks use its second half).
int cPS2TexMan::Swizzle8Block(unsigned char* src, unsigned char* dst)
{
    int n = 0;
    for (unsigned int i = 0; i < 4; i++) {
        unsigned int k = (i & 1) * 64;
        for (unsigned int j = 0; j < 16; j++) {
            for (unsigned int m = 0; m < 4; m++) {
                dst[n++] = src[kSwizzle8Order[k++]];
            }
        }
        src += 64;
    }
    return 0;
}
#endif

INCLUDE_ASM("render/ps2screentint", Swizzle4Tile__10cPS2TexManiiPUcT3);
#ifdef SKIP_ASM
// A row of a swizzle block, copied whole.
struct tSwizzleRow16 {
    unsigned char b[16];
};

struct tTexRow32 {
    unsigned char b[32];
};

// Rearranges a 4-bit texture tile block by block: block (x, y) of the source goes through Swizzle4Block and lands in
// the slot the two tables give. The row pitches are fixed (0x40 in, 0x100 out).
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
            int slot = kSwizzleColumnOrderA[n++];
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
            int id = kSwizzleBlockOrderA[i * blocksX + j];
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

INCLUDE_ASM("render/ps2screentint", Swizzle8Tile__10cPS2TexManiiPUcT3);
#ifdef SKIP_ASM
// Rearranges an 8-bit texture tile block by block: block (x, y) of the source goes through Swizzle8Block and lands in
// the slot the two tables give. The row pitches are fixed (0x80 in, 0x100 out).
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
            int slot = kSwizzleColumnOrderB[n++];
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
            int id = kSwizzleBlockOrderB[i * blocksX + j];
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

INCLUDE_ASM("render/ps2screentint", Swizzle4__10cPS2TexManiiPUcT3);
#ifdef SKIP_ASM
// Rearranges a whole 4-bit texture in 128x128 tiles through Swizzle4Tile (nothing calls it). Returns -1 when a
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

INCLUDE_ASM("render/ps2screentint", Swizzle8__10cPS2TexManiiPcT3);
#ifdef SKIP_ASM
// Rearranges a whole 8-bit texture in 128x64 tiles through Swizzle8Tile. Returns -1 when a side is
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

INCLUDE_ASM("render/ps2screentint", drawPictureSized__FPvffffi);
#ifdef SKIP_ASM
// Draws a picture; flags are ePictureFlags.
void drawPictureSized(void* object, float x, float y, float width, float height, int flags)
{
    tOverlayPicture* record = static_cast<tOverlayPicture*>(object);
    cGraphicsMan* graphics = cAppMan::TheAppMan->GraphicsMan;
    graphics->SetTexture(record->TextureId, 0);
    float drawX = x;
    float drawY = y;
    float top = record->TexTop;
    float left = record->TexLeft;
    float bottom = record->TexBottom;
    float right = record->TexRight;
    float oldTop = top;
    float oldLeft = left;
    if (flags & PICTURE_MIRRORED) {
        left = right;
        right = oldLeft;
    }
    if (flags & PICTURE_UPSIDE_DOWN) {
        top = bottom;
        bottom = oldTop;
    }
    if (flags & PICTURE_FROM_BOTTOM) {
        drawY -= (flags & PICTURE_ON_SIDE) ? width : height;
    }
    if (flags & PICTURE_FROM_RIGHT) {
        drawX -= (flags & PICTURE_ON_SIDE) ? height : width;
    }
    if (flags & (PICTURE_CENTRED_X | PICTURE_CENTRED_Y)) {
        if (flags & PICTURE_ON_SIDE) {
            if (flags & PICTURE_CENTRED_X) {
                drawX -= height * 0.5f;
            }
            if (flags & PICTURE_CENTRED_Y) {
                drawY -= width * 0.5f;
            }
        } else {
            if (flags & PICTURE_CENTRED_X) {
                drawX -= width * 0.5f;
            }
            if (flags & PICTURE_CENTRED_Y) {
                drawY -= height * 0.5f;
            }
        }
    }
    if (flags & PICTURE_ON_SIDE) {
        gShapeRenderer.drawRotRect(drawX, drawY, height, width, top, left, right, bottom);
    } else {
        gShapeRenderer.drawTexturedRect(drawX, drawY, width, height, top, left, right, bottom);
    }
}
#endif

INCLUDE_ASM("render/ps2screentint", drawPicture__FPvffiffRC5tARGBT6T6T6);
#ifdef SKIP_ASM
// The same with a colour for each corner.
// Descriptive name: Draws an overlay picture with a colour for each corner.
void drawPicture(void* object, float x, float y, int flags, float width, float height, const tARGB& colour0,
                   const tARGB& colour1, const tARGB& colour2, const tARGB& colour3)
{
    tOverlayPicture* record = static_cast<tOverlayPicture*>(object);
    cGraphicsMan* graphics = cAppMan::TheAppMan->GraphicsMan;
    graphics->SetTexture(record->TextureId, 0);
    float drawX = x;
    float drawY = y;
    float top = record->TexTop;
    float left = record->TexLeft;
    float bottom = record->TexBottom;
    float right = record->TexRight;
    float oldTop = top;
    float oldLeft = left;
    tARGB topLeft = colour0;
    tARGB topRight = colour1;
    tARGB bottomLeft = colour2;
    tARGB bottomRight = colour3;
    if (flags & PICTURE_MIRRORED) {
        left = right;
        right = oldLeft;
        tARGB colour = topLeft;
        topLeft = topRight;
        topRight = colour;
        colour = bottomLeft;
        bottomLeft = bottomRight;
        bottomRight = colour;
    }
    if (flags & PICTURE_UPSIDE_DOWN) {
        top = bottom;
        bottom = oldTop;
        tARGB colour = topLeft;
        topLeft = bottomLeft;
        bottomLeft = colour;
        colour = topRight;
        topRight = bottomRight;
        bottomRight = colour;
    }
    if (flags & PICTURE_FROM_BOTTOM) {
        drawY -= (flags & PICTURE_ON_SIDE) ? width : height;
    }
    if (flags & PICTURE_FROM_RIGHT) {
        drawX -= (flags & PICTURE_ON_SIDE) ? height : width;
    }
    if (flags & (PICTURE_CENTRED_X | PICTURE_CENTRED_Y)) {
        if (flags & PICTURE_ON_SIDE) {
            if (flags & PICTURE_CENTRED_X) {
                drawX -= height * 0.5f;
            }
            if (flags & PICTURE_CENTRED_Y) {
                drawY -= width * 0.5f;
            }
        } else {
            if (flags & PICTURE_CENTRED_X) {
                drawX -= width * 0.5f;
            }
            if (flags & PICTURE_CENTRED_Y) {
                drawY -= height * 0.5f;
            }
        }
    }
    if (flags & PICTURE_ON_SIDE) {
        gShapeRenderer.drawRotRect(drawX, drawY, height, width, topLeft, topRight, bottomLeft, bottomRight, top, left,
            right, bottom);
    } else {
        gShapeRenderer.drawTexturedRect(drawX, drawY, width, height, topLeft, topRight, bottomLeft, bottomRight, top,
            left, right, bottom);
    }
}
#endif

INCLUDE_ASM("render/ps2screentint", drawPictureTiled__FPvffffiff);
#ifdef SKIP_ASM
// Fills a rectangle with tiles of a texture, tilesX by tilesY of them; the last ones are cut off. The flags are
// drawPictureSized's.
void drawPictureTiled(void* object, float x, float y, float width, float height, int flags, float tilesX, float tilesY)
{
    tOverlayPicture* record = static_cast<tOverlayPicture*>(object);
    cGraphicsMan* graphics = cAppMan::TheAppMan->GraphicsMan;
    graphics->SetTexture(record->TextureId, 0);
    float drawX = x;
    float drawY = y;
    float top = record->TexTop;
    float left = record->TexLeft;
    float bottom = record->TexBottom;
    float right = record->TexRight;
    float oldTop = top;
    float oldLeft = left;
    if (tilesX <= 0.0f || tilesY <= 0.0f) {
        return;
    }
    float tileWidth = width / tilesX;
    float tileHeight = height / tilesY;
    if (flags & PICTURE_MIRRORED) {
        left = right;
        right = oldLeft;
    }
    if (flags & PICTURE_UPSIDE_DOWN) {
        top = bottom;
        bottom = oldTop;
    }
    if (flags & PICTURE_FROM_BOTTOM) {
        drawY -= height;
    }
    if (flags & PICTURE_FROM_RIGHT) {
        drawX -= width;
    }
    if (flags & PICTURE_CENTRED_X) {
        drawX -= width * 0.5f;
    }
    if (flags & PICTURE_CENTRED_Y) {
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
            if (flags & PICTURE_ON_SIDE) {
                for (j = 0; j < columns; j++) {
                    gShapeRenderer.drawRotRect(tileX, tileY, tileWidth, tileHeight, top, left, right, bottom);
                    tileX += tileWidth;
                }
                if (columns != tilesX) {
                    gShapeRenderer.drawRotRect(tileX, tileY, drawX + width - tileX, tileHeight, top, left, right,
                                             top + (bottom - top) * (tilesX - columns));
                }
            } else {
                for (j = 0; j < columns; j++) {
                    gShapeRenderer.drawTexturedRect(tileX, tileY, tileWidth, tileHeight, top, left, right, bottom);
                    tileX += tileWidth;
                }
                if (columns != tilesX) {
                    gShapeRenderer.drawTexturedRect(tileX, tileY, drawX + width - tileX, tileHeight, top, left,
                                             left + (right - left) * (tilesX - columns), bottom);
                }
            }
            tileY += tileHeight;
        }
    }
    if (rows != tilesY) {
        tileX = drawX;
        if (flags & PICTURE_ON_SIDE) {
            left += (right - left) * (1.0f - (tilesY - rows));
            tileHeight = drawY + height - tileY;
            for (j = 0; j < columns; j++) {
                gShapeRenderer.drawRotRect(tileX, tileY, tileWidth, tileHeight, top, left, right, bottom);
                tileX += tileWidth;
            }
            if (columns != tilesX) {
                gShapeRenderer.drawRotRect(tileX, tileY, drawX + width - tileX, tileHeight, top, left, right,
                                         top + (bottom - top) * (tilesX - columns));
            }
        } else {
            float lastBottom = top + (bottom - top) * (tilesY - rows);
            tileHeight = drawY + height - tileY;
            for (j = 0; j < columns; j++) {
                gShapeRenderer.drawTexturedRect(tileX, tileY, tileWidth, tileHeight, top, left, right, lastBottom);
                tileX += tileWidth;
            }
            if (columns != tilesX) {
                gShapeRenderer.drawTexturedRect(tileX, tileY, drawX + width - tileX, tileHeight, top, left,
                                         left + (right - left) * (tilesX - columns), lastBottom);
            }
        }
    }
}
#endif

INCLUDE_ASM("render/ps2screentint", drawPictureTiled__FPvffffiRC5tARGBT6T6T6ff);
#ifdef SKIP_ASM
// The same with a colour for each corner of the rectangle; the tiles' corners get colours in between.
// Descriptive name: Draws an overlay picture as tiles with a colour for each corner.
void drawPictureTiled(void* object, float x, float y, float width, float height, int flags, const tARGB& colour0,
                   const tARGB& colour1, const tARGB& colour2, const tARGB& colour3, float tilesX, float tilesY)
{
    tOverlayPicture* record = static_cast<tOverlayPicture*>(object);
    cGraphicsMan* graphics = cAppMan::TheAppMan->GraphicsMan;
    graphics->SetTexture(record->TextureId, 0);
    float drawX = x;
    float drawY = y;
    float top = record->TexTop;
    float left = record->TexLeft;
    float bottom = record->TexBottom;
    float right = record->TexRight;
    float oldTop = top;
    float oldLeft = left;
    tARGB topLeft = colour0;
    tARGB topRight = colour1;
    tARGB bottomLeft = colour2;
    tARGB bottomRight = colour3;
    if (tilesX <= 0.0f || tilesY <= 0.0f) {
        return;
    }
    float tileWidth = width / tilesX;
    float tileHeight = height / tilesY;
    if (flags & PICTURE_MIRRORED) {
        left = right;
        right = oldLeft;
        tARGB colour = topLeft;
        topLeft = topRight;
        topRight = colour;
        colour = bottomLeft;
        bottomLeft = bottomRight;
        bottomRight = colour;
    }
    if (flags & PICTURE_UPSIDE_DOWN) {
        top = bottom;
        bottom = oldTop;
        tARGB colour = topLeft;
        topLeft = bottomLeft;
        bottomLeft = colour;
        colour = topRight;
        topRight = bottomRight;
        bottomRight = colour;
    }
    if (flags & PICTURE_ON_SIDE) {
        tARGB colour = topLeft;
        topLeft = topRight;
        topRight = bottomRight;
        bottomRight = bottomLeft;
        bottomLeft = colour;
    }
    if (flags & PICTURE_FROM_BOTTOM) {
        drawY -= height;
    }
    if (flags & PICTURE_FROM_RIGHT) {
        drawX -= width;
    }
    if (flags & PICTURE_CENTRED_X) {
        drawX -= width * 0.5f;
    }
    if (flags & PICTURE_CENTRED_Y) {
        drawY -= height * 0.5f;
    }
    int rows = static_cast<int>(tilesY);
    int columns = static_cast<int>(tilesX);
    float tileX;
    float tileY = drawY;
    if (rows) {
        tARGB rowLeft = topLeft;
        tARGB rowRight = topRight;
        tARGB nextLeft;
        tARGB nextRight;
        for (int i = 0; i < rows; i++) {
            if (i + 1 == rows) {
                nextLeft = bottomLeft;
                nextRight = bottomRight;
            } else {
                float part = (i + 1) / tilesY;
                nextLeft = bottomLeft * part + topLeft * (1.0f - part);
                nextRight = bottomRight * part + topRight * (1.0f - part);
            }
            tARGB leftTop;
            tARGB leftBottom;
            tARGB rightTop;
            tARGB rightBottom;
            tileX = drawX;
            if (flags & PICTURE_ON_SIDE) {
                leftTop = rowLeft;
                leftBottom = nextLeft;
                for (int j = 0; j < columns; j++) {
                    if (j + 1 == columns) {
                        rightTop = rowRight;
                        rightBottom = nextRight;
                    } else {
                        float part = (j + 1) / tilesX;
                        rightTop = rowRight * part + rowLeft * (1.0f - part);
                        rightBottom = nextRight * part + nextLeft * (1.0f - part);
                    }
                    gShapeRenderer.drawRotRect(tileX, tileY, tileWidth, tileHeight, leftBottom, leftTop, rightBottom,
                        rightTop, top, left, right, bottom);
                    tileX += tileWidth;
                    leftTop = rightTop;
                    leftBottom = rightBottom;
                }
                if (columns != tilesX) {
                    rightTop = rowRight;
                    rightBottom = nextRight;
                    gShapeRenderer.drawRotRect(tileX, tileY, drawX + width - tileX, tileHeight, leftBottom, leftTop,
                        rightBottom, rightTop, top, left, right,
                                             top + (bottom - top) * (tilesX - columns));
                }
            } else {
                leftTop = rowLeft;
                leftBottom = nextLeft;
                for (int j = 0; j < columns; j++) {
                    if (j + 1 == columns) {
                        rightTop = rowRight;
                        rightBottom = nextRight;
                    } else {
                        float part = (j + 1) / tilesX;
                        rightTop = rowRight * part + rowLeft * (1.0f - part);
                        rightBottom = nextRight * part + nextLeft * (1.0f - part);
                    }
                    gShapeRenderer.drawTexturedRect(tileX, tileY, tileWidth, tileHeight, leftTop, rightTop, leftBottom,
                        rightBottom, top, left, right, bottom);
                    tileX += tileWidth;
                    leftTop = rightTop;
                    leftBottom = rightBottom;
                }
                if (columns != tilesX) {
                    rightTop = rowRight;
                    rightBottom = nextRight;
                    gShapeRenderer.drawTexturedRect(tileX, tileY, drawX + width - tileX, tileHeight, leftTop, rightTop,
                        leftBottom, rightBottom, top, left, left + (right - left) * (tilesX - columns),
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
        tARGB leftTop = topLeft;
        tARGB rightTop = topRight;
        tARGB leftBottom = bottomLeft;
        tARGB rightBottom = bottomRight;
        tileX = drawX;
        if (flags & PICTURE_ON_SIDE) {
            float lastLeft = left + (right - left) * (1.0f - (tilesY - rows));
            float lastHeight = drawY + height - tileY;
            for (int j = 0; j < columns; j++) {
                if (j + 1 == columns) {
                    rightTop = topRight;
                    rightBottom = bottomRight;
                } else {
                    float part = (j + 1) / tilesX;
                    rightTop = topRight * part + topLeft * (1.0f - part);
                    rightBottom = bottomRight * part + bottomLeft * (1.0f - part);
                }
                gShapeRenderer.drawRotRect(tileX, tileY, tileWidth, lastHeight, leftBottom, leftTop, rightBottom,
                    rightTop, top, lastLeft, right, bottom);
                tileX += tileWidth;
                leftTop = rightTop;
                leftBottom = rightBottom;
            }
            if (columns != tilesX) {
                rightTop = topRight;
                rightBottom = bottomRight;
                gShapeRenderer.drawRotRect(tileX, tileY, drawX + width - tileX, lastHeight, leftBottom, leftTop,
                    rightBottom, rightTop, top, lastLeft, right,
                                         top + (bottom - top) * (tilesX - columns));
            }
        } else {
            float lastBottom = top + (bottom - top) * (tilesY - rows);
            float lastHeight = drawY + height - tileY;
            for (int j = 0; j < columns; j++) {
                if (j + 1 == columns) {
                    rightTop = topRight;
                    rightBottom = bottomRight;
                } else {
                    float part = (j + 1) / tilesX;
                    rightTop = topRight * part + topLeft * (1.0f - part);
                    rightBottom = bottomRight * part + bottomLeft * (1.0f - part);
                }
                gShapeRenderer.drawTexturedRect(tileX, tileY, tileWidth, lastHeight, leftTop, rightTop, leftBottom,
                    rightBottom, top, left, right, lastBottom);
                tileX += tileWidth;
                leftTop = rightTop;
                leftBottom = rightBottom;
            }
            if (columns != tilesX) {
                rightTop = topRight;
                rightBottom = bottomRight;
                gShapeRenderer.drawTexturedRect(tileX, tileY, drawX + width - tileX, lastHeight, leftTop, rightTop,
                    leftBottom, rightBottom, top, left, left + (right - left) * (tilesX - columns),
                                         lastBottom);
            }
        }
    }
}
#endif

INCLUDE_ASM("render/ps2screentint", drawPictureRotated__FPvfffiff);
#ifdef SKIP_ASM
// drawPictureSized turned by an angle.
// Descriptive name: Draws an overlay picture turned by an angle.
void drawPictureRotated(void* object, float angle, float x, float y, int flags, float width, float height)
{
    tOverlayPicture* record = static_cast<tOverlayPicture*>(object);
    cGraphicsMan* graphics = cAppMan::TheAppMan->GraphicsMan;
    graphics->SetTexture(record->TextureId, 0);
    float drawX = x;
    float drawY = y;
    float top = record->TexTop;
    float left = record->TexLeft;
    float bottom = record->TexBottom;
    float right = record->TexRight;
    float oldTop = top;
    float oldLeft = left;
    if (flags & PICTURE_MIRRORED) {
        left = right;
        right = oldLeft;
    }
    if (flags & PICTURE_UPSIDE_DOWN) {
        top = bottom;
        bottom = oldTop;
    }
    if (flags & PICTURE_FROM_BOTTOM) {
        drawY -= (flags & PICTURE_ON_SIDE) ? width : height;
    }
    if (flags & PICTURE_FROM_RIGHT) {
        drawX -= (flags & PICTURE_ON_SIDE) ? height : width;
    }
    if (flags & (PICTURE_CENTRED_X | PICTURE_CENTRED_Y)) {
        if (flags & PICTURE_ON_SIDE) {
            if (flags & PICTURE_CENTRED_X) {
                drawX -= height * 0.5f;
            }
            if (flags & PICTURE_CENTRED_Y) {
                drawY -= width * 0.5f;
            }
        } else {
            if (flags & PICTURE_CENTRED_X) {
                drawX -= width * 0.5f;
            }
            if (flags & PICTURE_CENTRED_Y) {
                drawY -= height * 0.5f;
            }
        }
    }
    gShapeRenderer.drawRotatedTexturedRect(angle, drawX, drawY, width, height, top, left, right, bottom);
}
#endif

#ifdef SKIP_ASM
static tOverlayPicture D_003D20F0; // nothing refers to it
#endif

INCLUDE_ASM("render/ps2screentint", _GLOBAL_$I$Swizzle4Block__10cPS2TexManPUcT1);

unsigned int kSwizzle4Order[256] = {
    0x00, 0x44, 0x08, 0x4C, 0x10, 0x54, 0x18, 0x5C,
    0x01, 0x45, 0x09, 0x4D, 0x11, 0x55, 0x19, 0x5D,
    0x02, 0x46, 0x0A, 0x4E, 0x12, 0x56, 0x1A, 0x5E,
    0x03, 0x47, 0x0B, 0x4F, 0x13, 0x57, 0x1B, 0x5F,
    0x04, 0x40, 0x0C, 0x48, 0x14, 0x50, 0x1C, 0x58,
    0x05, 0x41, 0x0D, 0x49, 0x15, 0x51, 0x1D, 0x59,
    0x06, 0x42, 0x0E, 0x4A, 0x16, 0x52, 0x1E, 0x5A,
    0x07, 0x43, 0x0F, 0x4B, 0x17, 0x53, 0x1F, 0x5B,
    0x20, 0x64, 0x28, 0x6C, 0x30, 0x74, 0x38, 0x7C,
    0x21, 0x65, 0x29, 0x6D, 0x31, 0x75, 0x39, 0x7D,
    0x22, 0x66, 0x2A, 0x6E, 0x32, 0x76, 0x3A, 0x7E,
    0x23, 0x67, 0x2B, 0x6F, 0x33, 0x77, 0x3B, 0x7F,
    0x24, 0x60, 0x2C, 0x68, 0x34, 0x70, 0x3C, 0x78,
    0x25, 0x61, 0x2D, 0x69, 0x35, 0x71, 0x3D, 0x79,
    0x26, 0x62, 0x2E, 0x6A, 0x36, 0x72, 0x3E, 0x7A,
    0x27, 0x63, 0x2F, 0x6B, 0x37, 0x73, 0x3F, 0x7B,
    0x04, 0x40, 0x0C, 0x48, 0x14, 0x50, 0x1C, 0x58,
    0x05, 0x41, 0x0D, 0x49, 0x15, 0x51, 0x1D, 0x59,
    0x06, 0x42, 0x0E, 0x4A, 0x16, 0x52, 0x1E, 0x5A,
    0x07, 0x43, 0x0F, 0x4B, 0x17, 0x53, 0x1F, 0x5B,
    0x00, 0x44, 0x08, 0x4C, 0x10, 0x54, 0x18, 0x5C,
    0x01, 0x45, 0x09, 0x4D, 0x11, 0x55, 0x19, 0x5D,
    0x02, 0x46, 0x0A, 0x4E, 0x12, 0x56, 0x1A, 0x5E,
    0x03, 0x47, 0x0B, 0x4F, 0x13, 0x57, 0x1B, 0x5F,
    0x24, 0x60, 0x2C, 0x68, 0x34, 0x70, 0x3C, 0x78,
    0x25, 0x61, 0x2D, 0x69, 0x35, 0x71, 0x3D, 0x79,
    0x26, 0x62, 0x2E, 0x6A, 0x36, 0x72, 0x3E, 0x7A,
    0x27, 0x63, 0x2F, 0x6B, 0x37, 0x73, 0x3F, 0x7B,
    0x20, 0x64, 0x28, 0x6C, 0x30, 0x74, 0x38, 0x7C,
    0x21, 0x65, 0x29, 0x6D, 0x31, 0x75, 0x39, 0x7D,
    0x22, 0x66, 0x2A, 0x6E, 0x32, 0x76, 0x3A, 0x7E,
    0x23, 0x67, 0x2B, 0x6F, 0x33, 0x77, 0x3B, 0x7F
};
unsigned int kSwizzle8Order[128] = {
    0x00, 0x24, 0x08, 0x2C, 0x01, 0x25, 0x09, 0x2D,
    0x02, 0x26, 0x0A, 0x2E, 0x03, 0x27, 0x0B, 0x2F,
    0x04, 0x20, 0x0C, 0x28, 0x05, 0x21, 0x0D, 0x29,
    0x06, 0x22, 0x0E, 0x2A, 0x07, 0x23, 0x0F, 0x2B,
    0x10, 0x34, 0x18, 0x3C, 0x11, 0x35, 0x19, 0x3D,
    0x12, 0x36, 0x1A, 0x3E, 0x13, 0x37, 0x1B, 0x3F,
    0x14, 0x30, 0x1C, 0x38, 0x15, 0x31, 0x1D, 0x39,
    0x16, 0x32, 0x1E, 0x3A, 0x17, 0x33, 0x1F, 0x3B,
    0x04, 0x20, 0x0C, 0x28, 0x05, 0x21, 0x0D, 0x29,
    0x06, 0x22, 0x0E, 0x2A, 0x07, 0x23, 0x0F, 0x2B,
    0x00, 0x24, 0x08, 0x2C, 0x01, 0x25, 0x09, 0x2D,
    0x02, 0x26, 0x0A, 0x2E, 0x03, 0x27, 0x0B, 0x2F,
    0x14, 0x30, 0x1C, 0x38, 0x15, 0x31, 0x1D, 0x39,
    0x16, 0x32, 0x1E, 0x3A, 0x17, 0x33, 0x1F, 0x3B,
    0x10, 0x34, 0x18, 0x3C, 0x11, 0x35, 0x19, 0x3D,
    0x12, 0x36, 0x1A, 0x3E, 0x13, 0x37, 0x1B, 0x3F
};
unsigned int kSwizzleBlockOrderA[32] = {
    0x00, 0x02, 0x08, 0x0A, 0x01, 0x03, 0x09, 0x0B,
    0x04, 0x06, 0x0C, 0x0E, 0x05, 0x07, 0x0D, 0x0F,
    0x10, 0x12, 0x18, 0x1A, 0x11, 0x13, 0x19, 0x1B,
    0x14, 0x16, 0x1C, 0x1E, 0x15, 0x17, 0x1D, 0x1F
};
unsigned int kSwizzleColumnOrderA[32] = {
    0x00, 0x01, 0x04, 0x05, 0x10, 0x11, 0x14, 0x15,
    0x02, 0x03, 0x06, 0x07, 0x12, 0x13, 0x16, 0x17,
    0x08, 0x09, 0x0C, 0x0D, 0x18, 0x19, 0x1C, 0x1D,
    0x0A, 0x0B, 0x0E, 0x0F, 0x1A, 0x1B, 0x1E, 0x1F
};
unsigned int kSwizzleBlockOrderB[32] = {
    0x00, 0x01, 0x04, 0x05, 0x10, 0x11, 0x14, 0x15,
    0x02, 0x03, 0x06, 0x07, 0x12, 0x13, 0x16, 0x17,
    0x08, 0x09, 0x0C, 0x0D, 0x18, 0x19, 0x1C, 0x1D,
    0x0A, 0x0B, 0x0E, 0x0F, 0x1A, 0x1B, 0x1E, 0x1F
};
unsigned int kSwizzleColumnOrderB[32] = {
    0x00, 0x01, 0x04, 0x05, 0x10, 0x11, 0x14, 0x15,
    0x02, 0x03, 0x06, 0x07, 0x12, 0x13, 0x16, 0x17,
    0x08, 0x09, 0x0C, 0x0D, 0x18, 0x19, 0x1C, 0x1D,
    0x0A, 0x0B, 0x0E, 0x0F, 0x1A, 0x1B, 0x1E, 0x1F
};
unsigned int D_00341310 = 1; // nothing refers to it

INCLUDE_RODATA("render/ps2screentint", D_0039AE10);
