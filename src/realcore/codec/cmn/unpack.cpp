#include "common.h"

#ifdef SKIP_ASM
#include "filesys.h"
#include "filesys_internal.h"
#include "refpack.h"

// Descriptive name: an optional decoder for PACKTYPE_CUSTOM.
int (*gCustomDecoder)(const void* packed, void* dest) = 0;
#endif

INCLUDE_ASM("realcore/codec/cmn/unpack", REAL__unpack);
#ifdef SKIP_ASM
// Unpacks packed data into dest and returns the unpacked size, or 0 for a type it doesn't know. The first byte picks
// the decoder.
int REAL__unpack(const void* packed, void* dest)
{
    const unsigned char* header = static_cast<const unsigned char*>(packed);
    int size = 0;
    if (header[1] == PACK_SECONDBYTE) {
        switch (header[0] & 0xFE) {
        case PACKTYPE_REF:
        case PACKTYPE_REF | PACKTYPE_SIZE4:
            size = REF_decode(packed, dest, 1);
            break;
        case PACKTYPE_S3_18:
        case PACKTYPE_S3:
        case PACKTYPE_S3_1C:
        case PACKTYPE_S3_18 | PACKTYPE_SIZE4:
        case PACKTYPE_S3 | PACKTYPE_SIZE4:
        case PACKTYPE_S3_1C | PACKTYPE_SIZE4:
            size = S3_decompress(packed, dest, 1);
            break;
        case PACKTYPE_CUSTOM:
        case PACKTYPE_CUSTOM | PACKTYPE_SIZE4:
            if (gCustomDecoder != 0) {
                size = gCustomDecoder(packed, dest);
            }
            break;
        case PACKTYPE_HUFF:
        case PACKTYPE_HUFFDELTA:
        case PACKTYPE_HUFFDELTA2:
        case PACKTYPE_HUFF | PACKTYPE_SIZE4:
        case PACKTYPE_HUFFDELTA | PACKTYPE_SIZE4:
        case PACKTYPE_HUFFDELTA2 | PACKTYPE_SIZE4:
            size = HUFF_decompress(packed, dest, 1);
            break;
        case PACKTYPE_BTREE:
        case PACKTYPE_BTREE | PACKTYPE_SIZE4:
            size = BTREE_decompress(packed, dest, 1);
            break;
        }
    }
    return size;
}
#endif

INCLUDE_ASM("realcore/codec/cmn/unpack", REAL__unpack_wrapper_);
#ifdef SKIP_ASM
int REAL__unpack_wrapper_(const void* packed, void* dest)
{
    return REAL__unpack(packed, dest);
}
#endif

INCLUDE_ASM("realcore/codec/cmn/unpack", REAL__unpacksize);
#ifdef SKIP_ASM
// The unpacked size of packed data, from its header: a big-endian number of 3 bytes, or of 4 with
// PACKTYPE_SIZE4. Returns 0 for a type it doesn't know.
int REAL__unpacksize(const void* packed)
{
    const unsigned char* header = static_cast<const unsigned char*>(packed);
    int size = 0;
    if (header[1] == PACK_SECONDBYTE) {
        switch (header[0] & 0xFE) {
        case PACKTYPE_CUSTOM:
            if (gCustomDecoder == 0) {
                break;
            }
            // Falls through
        case PACKTYPE_REF:
        case PACKTYPE_S3_18:
        case PACKTYPE_S3:
        case PACKTYPE_HUFF:
        case PACKTYPE_HUFFDELTA:
        case PACKTYPE_HUFFDELTA2:
        case PACKTYPE_BTREE:
            size = getm(header + 2, 3);
            break;
        case PACKTYPE_CUSTOM | PACKTYPE_SIZE4:
            if (gCustomDecoder == 0) {
                break;
            }
            // Falls through
        case PACKTYPE_REF | PACKTYPE_SIZE4:
        case PACKTYPE_S3_18 | PACKTYPE_SIZE4:
        case PACKTYPE_S3 | PACKTYPE_SIZE4:
        case PACKTYPE_HUFF | PACKTYPE_SIZE4:
        case PACKTYPE_HUFFDELTA | PACKTYPE_SIZE4:
        case PACKTYPE_HUFFDELTA2 | PACKTYPE_SIZE4:
        case PACKTYPE_BTREE | PACKTYPE_SIZE4:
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
int REAL__unpacksize_wrapper_(const void* packed)
{
    return REAL__unpacksize(packed);
}
#endif
