#ifndef REFPACK_H
#define REFPACK_H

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

// The decoders REAL__unpack picks from (realcore/codec). Each takes the packed data with its header and returns the
// unpacked size. REAL__unpack passes 1 as the third argument.
int REF_decode(const void* src, void* dest, int); // RefPack
int HUFF_decompress(const void* src, void* dest, int tables); // Huffman
extern "C" {
int func_002C2D18(const void* src, void* dest, int);
int func_002C3540(const void* src, void* dest, int);
void func_002C34D8(unsigned char node); // the part of func_002C3540 that writes a byte out
}

#endif /* REFPACK_H */
