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

// The decoders REAL__unpack picks from (realcore/codec). Each takes the packed data with its header and returns the
// unpacked size. With unpack 0 they write nothing.
int REF_decode(const void* src, void* dest, int unpack);
int HUFF_decompress(const void* src, void* dest, int tables);
extern "C" {
// Descriptive names.
int S3_decompress(const void* src, void* dest, int unpack);    // DXT images
int BTREE_decompress(const void* src, void* dest, int unpack); // byte pairs
void BTREE_chase(unsigned char node);
}

#endif /* REFPACK_H */
