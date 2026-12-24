Back in the source under bulletin 111: w16-spch-rest 6d528f82.

# UnpackStreamingShape

- Address: 0x002C2318
- Unit: _Unknown/tu_002C2088 (w16)
- Without: 91.5%; with: 100%.
- What it takes: a local `size` for the unpacked size, used once, so that it is computed before the name's address is
  loaded; and an inline helper for the mipmap count, so that the test shifts it out instead of masking it.
- Why it is not on the branch: the local is used once and the match depends on it (bulletin 104). The helper alone gives
  93.6%. It also moves func_002C2088 (same unit) from 96.5% to 99.3%.

```cpp
// The number of smaller images after the first one.
// Descriptive name: shapeMipmaps. Both functions here test the count this way (srl, not a mask).
static inline int shapeMipmaps(const SHAPE* shape)
{
    return shape->mipmaps;
}

void* UnpackStreamingShape(void* data)
{
    SHAPE* unpacked = static_cast<SHAPE*>(data);
    SHAPE* shape = unpacked;

    if (shape->type & 0x80) {
        unsigned int id = getm(shape + 1, 2);

        if ((id == 0x18FB || id == 0x28FB) && shapeMipmaps(shape) != 0) {
            unpacked = func_002C2088(shape);
        } else {
            int size = REAL__unpacksize_wrapper_(shape + 1) + 0x10;
            unpacked = static_cast<SHAPE*>(REAL__MEM_alloc("unshp", size, D_003BB978));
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

        unpacked = static_cast<SHAPE*>(REAL__MEM_alloc("undxt", size + 0x10, D_003BB978));
        MEM_copy(unpacked, shape, 0x10);
        ShapeUnpack(reinterpret_cast<unsigned char*>(shape + 1), reinterpret_cast<unsigned short*>(unpacked + 1),
                    shape->width, size, format);
        unpacked->type = SHAPE_type(0xF);
    }
    return unpacked;
}
```
