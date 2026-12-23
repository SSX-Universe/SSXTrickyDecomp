#include "common.h"

#ifdef SKIP_ASM
#include "intersect/tree.h"
#include "math/vector.h"
#include "math/vu0micro.h"

bool gIsBoxSphereInt(const t3Vector& bMin, const t3Vector& bMax, const t4Vector& cen, float rad, t4Vector& ipos,
                     t4Vector& inorm, float& param);

// The eight starting axes (PSP name).
extern const t4Vector gSphTreeAlignAxis[8];
#endif

INCLUDE_ASM("intersect/treedef", func_0023B5F8__FRC8t3VectorT0T0T0f);
#ifdef SKIP_ASM
bool gIsPointInsideTri(const t4Vector& a, const t4Vector& b, const t4Vector& c, const t4Vector& point, float epsilon);

// gIsPointInsideTri for t3Vectors.
bool func_0023B5F8(const t3Vector& a, const t3Vector& b, const t3Vector& c, const t3Vector& d, float epsilon)
{
    return gIsPointInsideTri(t4Vector(a.Vector.X, a.Vector.Y, a.Vector.Z, 1.0f),
                         t4Vector(b.Vector.X, b.Vector.Y, b.Vector.Z, 1.0f),
                         t4Vector(c.Vector.X, c.Vector.Y, c.Vector.Z, 1.0f),
                         t4Vector(d.Vector.X, d.Vector.Y, d.Vector.Z, 1.0f), epsilon);
}
#endif

INCLUDE_ASM("intersect/treedef", gIsPointInsideTri__FRC8t4VectorT0T0T0f);
#ifdef SKIP_ASM
// Whether point lies inside the triangle a, b, c. epsilon isn't passed on to the micro code.
bool gIsPointInsideTri(const t4Vector& a, const t4Vector& b, const t4Vector& c, const t4Vector& point, float epsilon)
{
    return vu0Micro570(a, b, c, point) != 0;
}
#endif

INCLUDE_ASM("intersect/treedef", gIsBoxSphereInt__FRC8t3VectorT0RC8t4VectorfR8t4VectorT4Rf);
#ifdef SKIP_ASM
// Whether a sphere touches a box from the inside of one of its slabs: for each axis on which the centre lies within the
// box's other two extents, takes the nearer face the sphere reaches. Returns the point on that face, its outward normal
// and the depth (SSX 3 name and parameters).
bool gIsBoxSphereInt(const t3Vector& bMin, const t3Vector& bMax, const t4Vector& cen, float rad, t4Vector& ipos,
                     t4Vector& inorm, float& param)
{
    const float kBoxSphereInfinity = 1e30f;
    float minP;
    float maxP;
    param = kBoxSphereInfinity;
    if (cen.Vector.Y >= bMin.Vector.Y && cen.Vector.Y <= bMax.Vector.Y &&
        cen.Vector.Z >= bMin.Vector.Z && cen.Vector.Z <= bMax.Vector.Z) {
        minP = cen.Vector.X - bMin.Vector.X + rad;
        maxP = bMax.Vector.X - cen.Vector.X + rad;
        if (minP >= 0.0f && maxP >= 0.0f) {
            if (minP < param) {
                ipos = cen;
                ipos.Vector.X = bMin.Vector.X;
                param = minP;
                inorm = t4Vector(-1.0f, 0.0f, 0.0f, 0.0f);
            }
            if (maxP < param) {
                ipos = cen;
                ipos.Vector.X = bMax.Vector.X;
                param = maxP;
                inorm = t4Vector(1.0f, 0.0f, 0.0f, 0.0f);
            }
        }
    }
    if (cen.Vector.X >= bMin.Vector.X && cen.Vector.X <= bMax.Vector.X &&
        cen.Vector.Z >= bMin.Vector.Z && cen.Vector.Z <= bMax.Vector.Z) {
        minP = cen.Vector.Y - bMin.Vector.Y + rad;
        maxP = bMax.Vector.Y - cen.Vector.Y + rad;
        if (minP >= 0.0f && maxP >= 0.0f) {
            if (minP < param) {
                ipos = cen;
                ipos.Vector.Y = bMin.Vector.Y;
                param = minP;
                inorm = t4Vector(0.0f, -1.0f, 0.0f, 0.0f);
            }
            if (maxP < param) {
                ipos = cen;
                ipos.Vector.Y = bMax.Vector.Y;
                param = maxP;
                inorm = t4Vector(0.0f, 1.0f, 0.0f, 0.0f);
            }
        }
    }
    if (cen.Vector.Y >= bMin.Vector.Y && cen.Vector.Y <= bMax.Vector.Y &&
        cen.Vector.X >= bMin.Vector.X && cen.Vector.X <= bMax.Vector.X) {
        minP = cen.Vector.Z - bMin.Vector.Z + rad;
        maxP = bMax.Vector.Z - cen.Vector.Z + rad;
        if (minP >= 0.0f && maxP >= 0.0f) {
            if (minP < param) {
                ipos = cen;
                ipos.Vector.Z = bMin.Vector.Z;
                param = minP;
                inorm = t4Vector(0.0f, 0.0f, -1.0f, 0.0f);
            }
            if (maxP < param) {
                ipos = cen;
                ipos.Vector.Z = bMax.Vector.Z;
                param = maxP;
                inorm = t4Vector(0.0f, 0.0f, 1.0f, 0.0f);
            }
        }
    }
    return param != kBoxSphereInfinity;
}
#endif

INCLUDE_ASM("intersect/treedef", _GLOBAL_$I$func_0023B5F8__FRC8t3VectorT0T0T0f);
#ifdef SKIP_ASM
// The eight corners of a cube.
const t4Vector gSphTreeAlignAxis[8] = {
    t4Vector(-1.0f, -1.0f, -1.0f, 0.0f), t4Vector(-1.0f, -1.0f, 1.0f, 0.0f),
    t4Vector(-1.0f, 1.0f, -1.0f, 0.0f), t4Vector(-1.0f, 1.0f, 1.0f, 0.0f),
    t4Vector(1.0f, -1.0f, -1.0f, 0.0f), t4Vector(1.0f, -1.0f, 1.0f, 0.0f),
    t4Vector(1.0f, 1.0f, -1.0f, 0.0f), t4Vector(1.0f, 1.0f, 1.0f, 0.0f),
};
#endif
