#include "common.h"

#ifdef SKIP_ASM
#include "filesys.h"
#include "filesys_state.h"
#include "realmem.h"
#include "realstream.h"
#include "refpack.h"
#include "string.h"

// Writes a big-endian number of the given width. Descriptive name: the counterpart of getm.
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

INCLUDE_ASM("shape/cmn/unpackstream", unpackMipmaps);
#ifdef SKIP_ASM
// Descriptive name: how many smaller images follow the first one.
static inline int shapeMipmaps(const SHAPE* shape)
{
    return shape->mipmaps;
}

// Unpacks a shape with its mipmaps into a block of its own. The smaller images have no header of their own: each
// gets the first one's, with its sizes divided, in place of the 8 bytes before its data.
SHAPE* unpackMipmaps(SHAPE* shape) // descriptive name
{
    unsigned char header[8];
    unsigned char saved[8];
    SHAPE* packed = shape;
    int size = REAL__unpacksize_wrapper_(packed + 1) + sizeof(SHAPE);
    if (shapeMipmaps(packed) != 0) {
        size *= 2;
    }
    shape = static_cast<SHAPE*>(REAL__MEM_alloc("unshp", size, mb_default));
    MEM_copy(shape, packed, sizeof(SHAPE));
    MEM_copy(header, packed + 1, 8);
    REAL__unpack_wrapper_(packed + 1, shape + 1);
    unsigned char* dest = reinterpret_cast<unsigned char*>(shape) + (REAL__unpacksize_wrapper_(packed + 1) + sizeof(SHAPE));
    unsigned char* next = reinterpret_cast<unsigned char*>(packed + 1) + REAL__unpacksize_wrapper_(packed + 1) / 4 + 8;
    for (int i = 1; i <= packed->mipmaps; i++) {
        unsigned char* mip = next - 8;

        MEM_copy(saved, mip, 8);
        MEM_copy(mip, header, 8);
        putm(mip + 6, getm(header + 6, 2) / (1 << i), 2);
        putm(mip + 2, getm(header + 2, 3) / (1 << (i * 2)), 3);
        REAL__unpack_wrapper_(mip, dest);
        dest += REAL__unpacksize_wrapper_(mip);
        next += REAL__unpacksize_wrapper_(mip) / 4;
        MEM_copy(mip, saved, 4);
    }
    return shape;
}
#endif

INCLUDE_ASM("shape/cmn/unpackstream", UnpackStreamingShape);
#ifdef SKIP_ASM
// Returns a shape as 16 or 32-bit pixels in a new block if it is packed or DXT, otherwise the shape itself.
void* UnpackStreamingShape(void* streamedShape)
{
    SHAPE* unpacked = static_cast<SHAPE*>(streamedShape);
    SHAPE* shape = unpacked;

    if (shape->type & SHAPETYPE_PACKED) {
        unsigned int id = getm(shape + 1, 2);

        if ((id == (PACKTYPE_S3_18 << 8 | PACK_SECONDBYTE) || id == 0x28FB) && shapeMipmaps(shape) != 0) {
            unpacked = unpackMipmaps(shape);
        } else {
            int size = REAL__unpacksize_wrapper_(shape + 1) + sizeof(SHAPE);
            unpacked = static_cast<SHAPE*>(REAL__MEM_alloc("unshp", size, mb_default));
            MEM_copy(unpacked, shape, sizeof(SHAPE));
            REAL__unpack_wrapper_(shape + 1, unpacked + 1);
            if (getm(shape + 1, 2) == (PACKTYPE_S3 << 8 | PACK_SECONDBYTE)) {
                unpacked->type = SHAPE_type(15);
            }
        }
        unpacked->type &= ~SHAPETYPE_PACKED;
        if (*reinterpret_cast<int*>(shape) & 0xFFFFFF00) { // the copy has none of the attached blocks
            *reinterpret_cast<int*>(unpacked) = unpacked->type;
        }
    } else {
        int format = 0;
        int bits = 0;

        if (shape->type == SHAPETYPE_DXT1) {
            format = 1;
            bits = 16;
        } else if (shape->type == SHAPETYPE_DXT3) {
            format = 3;
            bits = 32;
        } else if (shape->type == SHAPETYPE_DXT5) {
            format = 5;
            bits = 32;
        }
        if (format == 0) {
            return unpacked;
        }
        int size = (shape->width * bits / 8) * shape->height;

        unpacked = static_cast<SHAPE*>(REAL__MEM_alloc("undxt", size + sizeof(SHAPE), mb_default));
        MEM_copy(unpacked, shape, sizeof(SHAPE));
        ShapeUnpack(reinterpret_cast<unsigned char*>(shape + 1), reinterpret_cast<unsigned short*>(unpacked + 1),
                    shape->width, size, format);
        unpacked->type = SHAPE_type(15);
    }
    return unpacked;
}
#endif
