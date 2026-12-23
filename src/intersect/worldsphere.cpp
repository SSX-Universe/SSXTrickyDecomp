#include "intersect/worldsphere.h"

bool gIsBoxSphereInt(const t3Vector& bMin, const t3Vector& bMax, const t4Vector& cen, float rad, t4Vector& ipos,
                     t4Vector& inorm, float& param);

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

INCLUDE_ASM("intersect/worldsphere", IsBoxInt__C12cWorldSphereRC8t3VectorT1P8t4VectorT3Pf);
#ifdef SKIP_ASM
bool cWorldSphere::IsBoxInt(const t3Vector& bMin, const t3Vector& bMax, t4Vector* point, t4Vector* hitNormal,
                            float* param) const
{
    return gIsBoxSphereInt(bMin, bMax, cen, rad, *point, *hitNormal, *param);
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
