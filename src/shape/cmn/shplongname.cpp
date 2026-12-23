#include "common.h"

#ifdef SKIP_ASM
#include "shape.h"

struct tShapeHeader {
    /* 0x00 */ char Unknown00[8];
    /* 0x08 */ int Count;
};
#endif

INCLUDE_ASM("shape/cmn/shplongname", SHAPE_longname);

INCLUDE_ASM("shape/cmn/shplongname", func_002C2660);
#ifdef SKIP_ASM
int func_002C2660(const void* header)
{
    return static_cast<const tShapeHeader*>(header)->Count;
}
#endif
