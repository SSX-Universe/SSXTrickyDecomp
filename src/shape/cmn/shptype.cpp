#include "common.h"

#ifdef SKIP_ASM
#include "shape.h"
#endif

INCLUDE_ASM("shape/cmn/shptype", SHAPE_type);
#ifdef SKIP_ASM
// The type for a pixel format: the bits a pixel, or the bits of each colour as decimal digits. 4444 isn't supported.
int SHAPE_type(int format)
{
    int type = 0;
    switch (format) {
    case 4:
        type = SHAPETYPE_4BIT;
        break;
    case 8:
        type = SHAPETYPE_8BIT;
        break;
    case 15:
        type = SHAPETYPE_16BIT;
        break;
    case 16:
    case 555:
    case 565:
    case 1555:
        type = SHAPETYPE_16BIT;
        break;
    case 24:
    case 888:
        type = SHAPETYPE_24BIT;
        break;
    case 32:
    case 8888:
        type = SHAPETYPE_32BIT;
        break;
    case 4444:
        break;
    }
    return type;
}
#endif
