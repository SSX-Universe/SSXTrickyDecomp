#include "common.h"

#ifdef SKIP_ASM
#include "refpack.h"
#include "shape.h"
#endif

INCLUDE_ASM("shape/cmn/unpackf", s3DecodeRow);
#ifdef SKIP_ASM
// Turns a 565 colour into 1555 (red and blue swapped, top bit set); 0 stays 0. Descriptive name.
static inline unsigned short convertColour(unsigned short c)
{
    if (c != 0) {
        int g = ((c >> 1) & 0x3E0) | static_cast<short>(0x8000);
        c = ((c & 0x1F) << 10) | g | (c >> 11);
    }
    return c;
}

// Decodes 4x4 pixels: two 565 colours, two mixed from them (or one and nothing), then 2 bits a pixel that pick one of the
// four. 0 means no pixel, so a black that isn't is made nearly black.
void s3DecodeRow(unsigned short* dst, int stride, const unsigned char* src)
{
    unsigned short palette[4];
    unsigned short c0 = reinterpret_cast<const unsigned short*>(src)[0];
    unsigned short c1 = reinterpret_cast<const unsigned short*>(src)[1];
    palette[0] = c0;
    palette[1] = c1;
    if (c0 > c1) {
        int r0 = c0 & 0xF800;
        int r1 = c1 & 0xF800;
        int g0 = c0 & 0x7E0;
        int g1 = c1 & 0x7E0;
        int b0 = c0 & 0x1F;
        int b1 = c1 & 0x1F;
        palette[2] = (((r0 * 5 + r1 * 3) >> 3) & 0xF800) | (((g0 * 5 + g1 * 3) >> 3) & 0x7E0) |
                     (((b0 * 5 + b1 * 3) >> 3) & 0x1F);
        palette[3] = (((r0 * 3 + r1 * 5) >> 3) & 0xF800) | (((g0 * 3 + g1 * 5) >> 3) & 0x7E0) |
                     (((b0 * 3 + b1 * 5) >> 3) & 0x1F);
    } else {
        palette[2] = ((((c0 & 0xF800u) + (c1 & 0xF800u)) >> 1) & 0xF800) | ((((c0 & 0x7E0u) + (c1 & 0x7E0u)) >> 1) & 0x7E0) |
                     (((c0 & 0x1Fu) + (c1 & 0x1Fu)) >> 1);
        palette[3] = 0;
    }
    if (palette[0] == 0) {
        palette[0] = 1;
    }
    if (palette[1] == 0) {
        palette[1] = 1;
    }
    palette[0] = convertColour(palette[0]);
    palette[1] = convertColour(palette[1]);
    palette[2] = convertColour(palette[2]);
    palette[3] = convertColour(palette[3]);
    unsigned int index;
    index = src[4];
    dst[0] = palette[index & 3];
    dst[1] = palette[(index >> 2) & 3];
    dst[2] = palette[(index >> 4) & 3];
    dst[3] = palette[index >> 6];
    dst = reinterpret_cast<unsigned short*>(reinterpret_cast<char*>(dst) + stride);
    index = src[5];
    dst[0] = palette[index & 3];
    dst[1] = palette[(index >> 2) & 3];
    dst[2] = palette[(index >> 4) & 3];
    dst[3] = palette[index >> 6];
    dst = reinterpret_cast<unsigned short*>(reinterpret_cast<char*>(dst) + stride);
    index = src[6];
    dst[0] = palette[index & 3];
    dst[1] = palette[(index >> 2) & 3];
    dst[2] = palette[(index >> 4) & 3];
    dst[3] = palette[index >> 6];
    dst = reinterpret_cast<unsigned short*>(reinterpret_cast<char*>(dst) + stride);
    index = src[7];
    dst[0] = palette[index & 3];
    dst[1] = palette[(index >> 2) & 3];
    dst[2] = palette[(index >> 4) & 3];
    dst[3] = palette[index >> 6];
}
#endif

INCLUDE_ASM("shape/cmn/unpackf", S3_unpacksize);
#ifdef SKIP_ASM
int S3_unpacksize(const unsigned char* src)
{
    return getm(src + 2, 3);
}
#endif

INCLUDE_ASM("shape/cmn/unpackf", S3_format);
#ifdef SKIP_ASM
// The format for ShapeUnpack: 100 for PACKTYPE_S3 and 0 for the others, which both mean DXT1 to it.
int S3_format(const unsigned char* src)
{
    return getm(src, 2) == (PACKTYPE_S3 << 8 | PACK_SECONDBYTE) ? 100 : 0;
}
#endif

INCLUDE_ASM("shape/cmn/unpackf", ShapeUnpack);
#ifdef SKIP_ASM
// Decodes DXT blocks (format 3 or 5, any other is DXT1) until size bytes are written. Formats 3 and 5 have 8 bytes of
// alpha before each colour block; it is skipped.
void ShapeUnpack(const unsigned char* src, unsigned short* dst, int width, int size, int format)
{
    if (format == 3 || format == 5) {
        for (int done = 0; done < size; done += width * 8) {
            for (int x = 0; x < width; x += 4) {
                s3DecodeRow(dst, width * 2, src + 8);
                dst += 4;
                src += 16;
            }
            dst += width * 3;
        }
    } else {
        for (int done = 0; done < size; done += width * 8) {
            for (int x = 0; x < width; x += 4) {
                s3DecodeRow(dst, width * 2, src);
                dst += 4;
                src += 8;
            }
            dst += width * 3;
        }
    }
}
#endif

INCLUDE_ASM("shape/cmn/unpackf", S3_decompress);
#ifdef SKIP_ASM
// Unpacks DXT data with a pack header: its type, the size in 3 bytes, a byte and the width. Writes nothing when unpack is
// 0. Returns the unpacked size.
int S3_decompress(const void* data, void* dest, int unpack)
{
    const unsigned char* src = static_cast<const unsigned char*>(data);
    int size = getm(src + 2, 3);
    int width = getm(src + 6, 2);
    if (unpack) {
        int format = S3_format(src);
        ShapeUnpack(src + 8, static_cast<unsigned short*>(dest), width, size, format);
    }
    return size;
}
#endif
