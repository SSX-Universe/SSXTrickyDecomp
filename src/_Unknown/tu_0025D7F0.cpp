#include "common.h"
#ifdef SKIP_ASM
#include "intersect/worldline.h"
#endif

INCLUDE_ASM("_Unknown/tu_0025D7F0", __10cWorldLineRC8t4VectorT1f13tIntPrecision);
#ifdef SKIP_ASM
// The box is the segment's bounds (SSX 3's body).
cWorldLine::cWorldLine(const t4Vector& start, const t4Vector& end, float ideal, tIntPrecision precision)
{
    Precision = precision;
    p0 = origP0 = start;
    dp = origDp = end - start;
    idealParam = ideal;
    IsTransformed = 0;
    boxMax.Vector.X = end.Vector.X < start.Vector.X ? start.Vector.X : end.Vector.X;
    boxMax.Vector.Y = end.Vector.Y < start.Vector.Y ? start.Vector.Y : end.Vector.Y;
    boxMax.Vector.Z = end.Vector.Z < start.Vector.Z ? start.Vector.Z : end.Vector.Z;
    boxMax.Vector.W = 1.0f;
    boxMin.Vector.X = start.Vector.X < end.Vector.X ? start.Vector.X : end.Vector.X;
    boxMin.Vector.Y = start.Vector.Y < end.Vector.Y ? start.Vector.Y : end.Vector.Y;
    boxMin.Vector.Z = start.Vector.Z < end.Vector.Z ? start.Vector.Z : end.Vector.Z;
    boxMin.Vector.W = 1.0f;
    boxCenter = (boxMin + boxMax) / 2.0f;
}
#endif

INCLUDE_RODATA("_Unknown/tu_0025D7F0", _vt$10cWorldLine);

