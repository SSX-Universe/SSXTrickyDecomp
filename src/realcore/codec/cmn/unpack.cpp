#include "common.h"

#ifdef SKIP_ASM
#include "filesys.h"
#include "filesys_internal.h"
#include "refpack.h"

extern int (*D_003BB928)(const void* data, void* dest); // an optional decoder for types 0x1E and 0x9E

// A big-endian number of the given width (SSX 3's name).
static inline unsigned int getm(const void* src, int bytes)
{
    const unsigned char* s = static_cast<const unsigned char*>(src);
    unsigned int value = 0;

    while (bytes--) {
        value = (value << 8) + *s++;
    }
    return value;
}
#endif

INCLUDE_ASM("realcore/codec/cmn/unpack", REAL__unpack);
#ifdef SKIP_ASM
// Unpacks packed data into dest and returns the unpacked size, or 0 for a type it doesn't know. The first byte picks
// the decoder.
int REAL__unpack(const void* data, void* dest)
{
    const unsigned char* header = static_cast<const unsigned char*>(data);
    int size = 0;
    if (header[1] == 0xFB) {
        switch (header[0] & 0xFE) {
        case 0x10:
        case 0x90:
            size = REF_decode(data, dest, 1);
            break;
        case 0x18:
        case 0x1A:
        case 0x1C:
        case 0x98:
        case 0x9A:
        case 0x9C:
            size = func_002C2D18(data, dest, 1);
            break;
        case 0x1E:
        case 0x9E:
            if (D_003BB928 != 0) {
                size = D_003BB928(data, dest);
            }
            break;
        case 0x30:
        case 0x32:
        case 0x34:
        case 0xB0:
        case 0xB2:
        case 0xB4:
            size = func_002C3730(data, dest, 1);
            break;
        case 0x46:
        case 0xC6:
            size = func_002C3540(data, dest, 1);
            break;
        }
    }
    return size;
}
#endif

INCLUDE_ASM("realcore/codec/cmn/unpack", REAL__unpack_wrapper_);
#ifdef SKIP_ASM
int REAL__unpack_wrapper_(const void* data, void* dest)
{
    return REAL__unpack(data, dest);
}
#endif

INCLUDE_ASM("realcore/codec/cmn/unpack", REAL__unpacksize);
#ifdef SKIP_ASM
// The unpacked size of packed data, from its header: a big-endian number of 3 bytes, or of 4 for the types with bit
// 0x80. Returns 0 for a type it doesn't know.
int REAL__unpacksize(const void* data)
{
    const unsigned char* header = static_cast<const unsigned char*>(data);
    int size = 0;
    if (header[1] == 0xFB) {
        switch (header[0] & 0xFE) {
        case 0x1E:
            if (D_003BB928 == 0) {
                break;
            }
            // Falls through: the size is stored as for 0x10.
        case 0x10:
        case 0x18:
        case 0x1A:
        case 0x30:
        case 0x32:
        case 0x34:
        case 0x46:
            size = getm(header + 2, 3);
            break;
        case 0x9E:
            if (D_003BB928 == 0) {
                break;
            }
            // Falls through: the size is stored as for 0x90.
        case 0x90:
        case 0x98:
        case 0x9A:
        case 0xB0:
        case 0xB2:
        case 0xB4:
        case 0xC6:
            size = getm(header + 2, 4);
            break;
        case 0xC0:
            break;
        }
    }
    return size;
}
#endif

INCLUDE_ASM("realcore/codec/cmn/unpack", REAL__unpacksize_wrapper_);
#ifdef SKIP_ASM
int REAL__unpacksize_wrapper_(const void* data)
{
    return REAL__unpacksize(data);
}
#endif
