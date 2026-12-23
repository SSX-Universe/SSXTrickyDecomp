#include "common.h"
#ifdef SKIP_ASM
#include "intersect/worldsphere.h"
#endif

INCLUDE_ASM("_Unknown/tu_00261120", __12cWorldSphereRC8t4Vectorf);
#ifdef SKIP_ASM
// The box is the sphere's bounds (SSX 3's body).
cWorldSphere::cWorldSphere(const t4Vector& center, float radius)
{
    Precision = kIntPrecision_Low;
    cen = origCen = center;
    rad = radius;
    IsTransformed = 0;
    boxMax.Vector.X = center.Vector.X + radius;
    boxMax.Vector.Y = center.Vector.Y + radius;
    boxMax.Vector.Z = center.Vector.Z + radius;
    boxMax.Vector.W = 1.0f;
    boxMin.Vector.X = center.Vector.X - radius;
    boxMin.Vector.Y = center.Vector.Y - radius;
    boxMin.Vector.Z = center.Vector.Z - radius;
    boxMin.Vector.W = 1.0f;
    boxCenter = center;
}
#endif

INCLUDE_RODATA("_Unknown/tu_00261120", _vt$12cWorldSphere);

