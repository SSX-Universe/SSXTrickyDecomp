// MATCH (4d318b64), but powerOfTwo is there only to add an instruction (bulletin 143).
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
