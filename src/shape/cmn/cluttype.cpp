#include "common.h"

#ifdef SKIP_ASM
#include "shape.h"
#endif

INCLUDE_ASM("shape/cmn/cluttype", SHAPE_cluttype);
#ifdef SKIP_ASM
int SHAPE_cluttype(int bpc)
{
    int type = 0;
    switch (bpc) {
    case 0xF:
    case 0x10:
        type = 0x20;
        break;
    case 0x12:
    case 0x18:
        type = 0;
        break;
    case 0x20:
        type = 0x21;
        break;
    }
    return type;
}
#endif
