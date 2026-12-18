#include "intersect/worldline.h"

INCLUDE_ASM("intersect/worldline", func_0025D948);

INCLUDE_ASM("intersect/worldline", UnTransform__10cWorldLine);
#ifdef SKIP_ASM
void cWorldLine::UnTransform()
{
    p0 = origP0;
    dp = origDp;
    IsTransformed = 0;
}
#endif

INCLUDE_ASM("intersect/worldline", func_0025D9E0);

INCLUDE_ASM("intersect/worldline", func_0025DB18);

INCLUDE_ASM("intersect/worldline", IsSphTreeInt__C10cWorldLineP12bxSphereTreeP8t4VectorT2Pf);
#ifdef SKIP_ASM
bool cWorldLine::IsSphTreeInt(bxSphereTree* tree, t4Vector* point, t4Vector* hitNormal, float* param) const
{
    return false;
}
#endif

INCLUDE_ASM("intersect/worldline", func_0025DC48);

INCLUDE_ASM("intersect/worldline", func_0025DF50);

INCLUDE_ASM("intersect/worldline", GetIdealParam__C10cWorldLine);
#ifdef SKIP_ASM
float cWorldLine::GetIdealParam() const
{
    return idealParam;
}
#endif
