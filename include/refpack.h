#ifndef REFPACK_H
#define REFPACK_H

// Reads a big-endian number of the given width.
static inline unsigned int getm(const void* src, int bytes)
{
    const unsigned char* s = static_cast<const unsigned char*>(src);
    unsigned int value = 0;

    while (bytes--) {
        value = (value << 8) + *s++;
    }
    return value;
}

// The first byte of packed data, before 0xFB; with bit 0 set the packed size comes before the
// unpacked one. Descriptive names.
#define PACKTYPE_REF 0x10
#define PACKTYPE_S3_18 0x18
#define PACKTYPE_S3 0x1A
#define PACKTYPE_S3_1C 0x1C
#define PACKTYPE_CUSTOM 0x1E // for gCustomDecoder
#define PACKTYPE_HUFF 0x30
#define PACKTYPE_HUFFDELTA 0x32  // of the differences between the bytes
#define PACKTYPE_HUFFDELTA2 0x34 // and of the differences between those
#define PACKTYPE_BTREE 0x46
#define PACKTYPE_SIZE4 0x80 // bit: the unpacked size takes 4 bytes, not 3
#define PACK_SECONDBYTE 0xFB

// The decoders REAL__unpack picks from (realcore/codec). Each takes the packed data with its header and returns the
// unpacked size. With unpack 0 they write nothing.
int REF_decode(const void* src, void* dest, int unpack);
int HUFF_decompress(const void* src, void* dest, int tables);
extern "C" {
// Descriptive names.
int S3_decompress(const void* packed, void* dest, int unpack);    // DXT images
int BTREE_decompress(const void* src, void* dest, int unpack); // byte pairs
void BTREE_chase(unsigned char node);
}

#endif /* REFPACK_H */
