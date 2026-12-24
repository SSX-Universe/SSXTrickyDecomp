#include "common.h"

#ifdef SKIP_ASM
#include "filesys.h"
#include "filesys_state.h"
#include "realmem.h"
#include "realstream.h"
#include "refpack.h"
#include "string.h"

// Writes a big-endian number of the given width.
// Descriptive name: putm (the counterpart of getm).
static inline void putm(void* dest, unsigned int value, int bytes)
{
    unsigned char* d = static_cast<unsigned char*>(dest);

    value <<= (4 - bytes) * 8;
    for (; bytes != 0; bytes--) {
        *d++ = value >> 24;
        value <<= 8;
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_002C2088", func_002C2088);
#ifdef SKIP_ASM
// Descriptive name: how many smaller images follow the first one. Both functions test the count through it: retail
// shifts the bits out there; our compiler masks them when the test is written in place.
static inline int shapeMipmaps(const SHAPE* shape)
{
    return shape->mipmaps;
}

// Descriptive name: a power of two. With the shifts written in place, two stack slots of func_002C2088 are swapped.
static inline int powerOfTwo(int exponent)
{
    return 1 << exponent;
}

// Unpacks a shape with its mipmaps into a block of its own. The smaller images have no header of their own: each
// gets the first one's, with its sizes divided, in place of the 8 bytes before its data.
SHAPE* func_002C2088(SHAPE* shape)
{
    unsigned char header[8];
    unsigned char saved[8];
    SHAPE* packed = shape;
    int size = REAL__unpacksize_wrapper_(packed + 1) + 0x10;
    if (shapeMipmaps(packed) != 0) {
        size *= 2;
    }
    shape = static_cast<SHAPE*>(REAL__MEM_alloc("unshp", size, mb_default));
    MEM_copy(shape, packed, 0x10);
    MEM_copy(header, packed + 1, 8);
    REAL__unpack_wrapper_(packed + 1, shape + 1);
    unsigned char* dest = reinterpret_cast<unsigned char*>(shape) + (REAL__unpacksize_wrapper_(packed + 1) + 0x10);
    unsigned char* next = reinterpret_cast<unsigned char*>(packed + 1) + REAL__unpacksize_wrapper_(packed + 1) / 4 + 8;
    for (int i = 1; i <= packed->mipmaps; i++) {
        unsigned char* mip = next - 8;

        MEM_copy(saved, mip, 8);
        MEM_copy(mip, header, 8);
        putm(mip + 6, getm(header + 6, 2) / powerOfTwo(i), 2);
        putm(mip + 2, getm(header + 2, 3) / powerOfTwo(i * 2), 3);
        REAL__unpack_wrapper_(mip, dest);
        dest += REAL__unpacksize_wrapper_(mip);
        next += REAL__unpacksize_wrapper_(mip) / 4;
        MEM_copy(mip, saved, 4);
    }
    return shape;
}
#endif

INCLUDE_ASM("_Unknown/tu_002C2088", UnpackStreamingShape);
#ifdef SKIP_ASM
void* UnpackStreamingShape(void* data)
{
    SHAPE* unpacked = static_cast<SHAPE*>(data);
    SHAPE* shape = unpacked;

    if (shape->type & 0x80) {
        unsigned int id = getm(shape + 1, 2);

        if ((id == 0x18FB || id == 0x28FB) && shapeMipmaps(shape) != 0) {
            unpacked = func_002C2088(shape);
        } else {
            // The match needs this name (93.6% without): the size is worked out before the block's name is loaded.
            int size = REAL__unpacksize_wrapper_(shape + 1) + 0x10;
            unpacked = static_cast<SHAPE*>(REAL__MEM_alloc("unshp", size, mb_default));
            MEM_copy(unpacked, shape, 0x10);
            REAL__unpack_wrapper_(shape + 1, unpacked + 1);
            if (getm(shape + 1, 2) == 0x1AFB) {
                unpacked->type = SHAPE_type(0xF);
            }
        }
        unpacked->type &= 0x7F;
        if (*reinterpret_cast<int*>(shape) & 0xFFFFFF00) {
            *reinterpret_cast<int*>(unpacked) = unpacked->type;
        }
    } else {
        int format = 0;
        int bits = 0;

        if (shape->type == 0x60) {
            format = 1;
            bits = 16;
        } else if (shape->type == 0x61) {
            format = 3;
            bits = 32;
        } else if (shape->type == 0x62) {
            format = 5;
            bits = 32;
        }
        if (format == 0) {
            return unpacked;
        }
        int size = (shape->width * bits / 8) * shape->height;

        unpacked = static_cast<SHAPE*>(REAL__MEM_alloc("undxt", size + 0x10, mb_default));
        MEM_copy(unpacked, shape, 0x10);
        ShapeUnpack(reinterpret_cast<unsigned char*>(shape + 1), reinterpret_cast<unsigned short*>(unpacked + 1),
                    shape->width, size, format);
        unpacked->type = SHAPE_type(0xF);
    }
    return unpacked;
}
#endif
