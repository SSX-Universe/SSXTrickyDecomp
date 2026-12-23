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
        type = 1;
        break;
    case 8:
        type = 2;
        break;
    case 0xF:
        type = 3;
        break;
    case 0x10:
    case 0x22B:
    case 0x235:
    case 0x613:
        type = 3;
        break;
    case 0x18:
    case 0x378:
        type = 4;
        break;
    case 0x20:
    case 0x22B8:
        type = 5;
        break;
    case 0x115C:
        break;
    }
    return type;
}
#endif
