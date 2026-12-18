#include "intersect/worldsphere.h"

// Tricky's box-sphere overlap test (SSX 3's gIsBoxSphereInt has more outputs).
bool func_0023B6E8(const t3Vector& boxMin, const t3Vector& boxMax, const t4Vector& center, float radius);

INCLUDE_ASM("intersect/worldsphere", func_002611B0);

INCLUDE_ASM("intersect/worldsphere", UnTransform__12cWorldSphere);
#ifdef SKIP_ASM
void cWorldSphere::UnTransform()
{
    cen = origCen;
    IsTransformed = 0;
}
#endif

INCLUDE_ASM("intersect/worldsphere", func_00261208);

INCLUDE_ASM("intersect/worldsphere", func_00261328);

INCLUDE_ASM("intersect/worldsphere", func_002614A8);

INCLUDE_ASM("intersect/worldsphere", IsInBoxTransformed__C12cWorldSphereRC8t3VectorT1);
#ifdef SKIP_ASM
bool cWorldSphere::IsInBoxTransformed(const t3Vector& bMin, const t3Vector& bMax) const
{
    return func_0023B6E8(bMin, bMax, cen, rad);
}
#endif

INCLUDE_ASM("intersect/worldsphere", GetIdealParam__C12cWorldSphere);
#ifdef SKIP_ASM
float cWorldSphere::GetIdealParam() const
{
    if (Precision != 0) {
        return rad + rad;
    }
    return -1.0f;
}
#endif
