#include "common.h"

#ifdef SKIP_ASM
#include "shape.h"
#endif

INCLUDE_ASM("shape/cmn/shptype", SHAPE_type);
#ifdef SKIP_ASM
int SHAPE_type(int format)
{
    int type = 0;
    switch (format) {
    case 4:
        type = SHAPE_TYPE_4BIT;
        break;
    case 8:
        type = SHAPE_TYPE_8BIT;
        break;
    case 0xF:
        type = SHAPE_TYPE_16BIT;
        break;
    case 0x10:
    case 0x22B:
    case 0x235:
    case 0x613:
        type = SHAPE_TYPE_16BIT;
        break;
    case 0x18:
    case 0x378:
        type = SHAPE_TYPE_24BIT;
        break;
    case 0x20:
    case 0x22B8:
        type = SHAPE_TYPE_32BIT;
        break;
    case 0x115C:
        break;
    }
    return type;
}
#endif
