#include "intersect/worldsphtree.h"

INCLUDE_ASM("intersect/worldsphtree", func_00261700);

INCLUDE_ASM("intersect/worldsphtree", UnTransform__13cWorldSphTree);
#ifdef SKIP_ASM
void cWorldSphTree::UnTransform()
{
    st = origSt;
    IsTransformed = 0;
}
#endif

INCLUDE_ASM("intersect/worldsphtree", func_00261770);

INCLUDE_ASM("intersect/worldsphtree", func_00261818);

INCLUDE_ASM("intersect/worldsphtree", func_002618C0);

INCLUDE_ASM("intersect/worldsphtree", func_00261968);

INCLUDE_ASM("intersect/worldsphtree", func_00261A10);

INCLUDE_ASM("intersect/worldsphtree", func_00261A48);
