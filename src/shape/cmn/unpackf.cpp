#include "common.h"

#ifdef SKIP_ASM
#include "shape.h"
#endif

INCLUDE_ASM("shape/cmn/unpackf", s3DecodeRow);

INCLUDE_ASM("shape/cmn/unpackf", func_002C2B80);
#ifdef SKIP_ASM
int func_002C2B80(const unsigned char* src)
{
    int size = 0;
    src += 2;
    for (int i = 2; i >= 0; i--) {
        size = (size << 8) + *src++;
    }
    return size;
}
#endif

INCLUDE_ASM("shape/cmn/unpackf", func_002C2BB8);
#ifdef SKIP_ASM
int func_002C2BB8(const unsigned char* src)
{
    int magic = 0;
    for (int i = 1; i >= 0; i--) {
        magic = (magic << 8) + *src++;
    }
    return magic == 0x1AFB ? 100 : 0;
}
#endif

INCLUDE_ASM("shape/cmn/unpackf", ShapeUnpack);

INCLUDE_ASM("shape/cmn/unpackf", func_002C2D18);
