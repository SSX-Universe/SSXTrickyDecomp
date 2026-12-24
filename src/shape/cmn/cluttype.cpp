#include "common.h"

#ifdef SKIP_ASM
#include "shape.h"
#endif

INCLUDE_ASM("shape/cmn/cluttype", SHAPE_cluttype);
#ifdef SKIP_ASM
// The type of a palette with bpc bits a colour. 18 and 24 bits aren't supported.
int SHAPE_cluttype(int bpc)
{
    int type = 0;
    switch (bpc) {
    case 15:
    case 16:
        type = SHAPETYPE_CLUT16;
        break;
    case 18:
    case 24:
        type = 0;
        break;
    case 32:
        type = SHAPETYPE_CLUT32;
        break;
    }
    return type;
}
#endif
