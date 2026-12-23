#include "common.h"

#ifdef SKIP_ASM
#include "bx/appman.h"
#include "intersect/worldboarder.h"
#include "math/eamath.h"
#include "realmem.h"
#include "render/bxps2tex.h"
#include "render/ps2graphicsman.h"

bool gIsPointInsideTri(const t4Vector& a, const t4Vector& b, const t4Vector& c, const t4Vector& point, float epsilon);
bool gIsBoxSphereInt(const t3Vector& bMin, const t3Vector& bMax, const t4Vector& cen, float rad, t4Vector& ipos,
                     t4Vector& inorm, float& param);
#endif

INCLUDE_ASM("_Unknown/tu_00236758", GetBoundBox__C18cBoarderSphereTreeR9tBoundBox);
#ifdef SKIP_ASM
void cBoarderSphereTree::GetBoundBox(tBoundBox& box) const
{
    box.MinPoint = box.MaxPoint = boundCen;
    int count = Count;
    for (int i = 0; i < count; i++) {
        const tBoarderSphere* s = &Spheres[i];
        float r = s->Radius;
        float v;
        if ((v = s->Center.Vector.X - r) < box.MinPoint.Vector.X) {
            box.MinPoint.Vector.X = v;
        }
        if ((v = s->Center.Vector.Y - r) < box.MinPoint.Vector.Y) {
            box.MinPoint.Vector.Y = v;
        }
        if ((v = s->Center.Vector.Z - r) < box.MinPoint.Vector.Z) {
            box.MinPoint.Vector.Z = v;
        }
        if (box.MaxPoint.Vector.X < (v = s->Center.Vector.X + r)) {
            box.MaxPoint.Vector.X = v;
        }
        if (box.MaxPoint.Vector.Y < (v = s->Center.Vector.Y + r)) {
            box.MaxPoint.Vector.Y = v;
        }
        if (box.MaxPoint.Vector.Z < (v = s->Center.Vector.Z + r)) {
            box.MaxPoint.Vector.Z = v;
        }
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00236758", GetMaskBoundBox__C18cBoarderSphereTreeR8t4VectorT1);
#ifdef SKIP_ASM
// The box around the masked spheres (or the bounding sphere when no mask is set).
void cBoarderSphereTree::GetMaskBoundBox(t4Vector& min, t4Vector& max) const
{
    min.x() = 1e10f;
    min.y() = 1e10f;
    min.z() = 1e10f;
    min.w() = 1.0f;
    max.x() = -1e10f;
    max.y() = -1e10f;
    max.z() = -1e10f;
    max.w() = 1.0f;
    if (sphMask == 0) {
        min = boundCen - t4Vector(boundRad, boundRad, boundRad, 0.0f);
        max = boundCen + t4Vector(boundRad, boundRad, boundRad, 0.0f);
        return;
    }
    for (int i = 0; i < Count; i++) {
        if (!(sphMask & (1 << i))) {
            continue;
        }
        t4Vector v(Spheres[i].Radius, Spheres[i].Radius, Spheres[i].Radius, 1.0f);
        t4Vector lo = Spheres[i].Center - v;
        if (lo.Vector.X < min.x()) {
            min.x() = lo.Vector.X;
        }
        if (lo.Vector.Y < min.y()) {
            min.y() = lo.Vector.Y;
        }
        if (lo.Vector.Z < min.z()) {
            min.z() = lo.Vector.Z;
        }
        lo = Spheres[i].Center + v;
        if (lo.Vector.X > max.x()) {
            max.x() = lo.Vector.X;
        }
        if (lo.Vector.Y > max.y()) {
            max.y() = lo.Vector.Y;
        }
        if (lo.Vector.Z > max.z()) {
            max.z() = lo.Vector.Z;
        }
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00236758", IsRiderCollision__18cBoarderSphereTreeRC18cBoarderSphereTreeR8t4VectorT2);
#ifdef SKIP_ASM
// Tests the bounding spheres, then each of this tree's spheres against each of the other's. On the first overlap,
// direction gets the push out of it and position the contact point.
bool cBoarderSphereTree::IsRiderCollision(const cBoarderSphereTree& other, t4Vector& direction, t4Vector& position)
{
    t4Vector diff;
    float rad = other.boundRad + boundRad;
    diff = other.boundCen - boundCen;
    float distSq = diff * diff;
    float radSq = rad * rad;
    if (distSq < radSq) {
        for (int i = 0; i < Count; i++) {
            for (int j = 0; j < other.Count; j++) {
                rad = other.Spheres[j].Radius + Spheres[i].Radius;
                diff = other.Spheres[j].Center - Spheres[i].Center;
                distSq = diff * diff;
                radSq = rad * rad;
                if (distSq < radSq) {
                    t4Vector normal = !diff;
                    float depth = rad - EA::Math::fSqrt(distSq);
                    direction = normal * depth;
                    position = Spheres[i].Center - normal * (Spheres[i].Radius - depth);
                    return true;
                }
            }
        }
    }
    return false;
}
#endif

INCLUDE_ASM("_Unknown/tu_00236758", IsTriCollision__18cBoarderSphereTreeRC8t4VectorT1T1T1R8t4VectorT5);
#ifdef SKIP_ASM
// Descriptive name: whether the sphere (squared radius radSq) reaches the segment from p along edge: v is the sphere's centre
// relative to p and vv its squared length.
static inline bool EdgeHitsSphere(const t4Vector& v, float vv, const t4Vector& edge, float radSq)
{
    float length = ~edge;
    float t = (v * edge) / length;
    if (t < 0.0f) {
        return false;
    }
    float perpSq = vv - t * t;
    if (radSq < perpSq) {
        return false;
    }
    if (length < t - EA::Math::fSqrt(radSq - perpSq)) {
        return false;
    }
    return true;
}

// Descriptive name: whether the sphere at centre with radius touches the triangle a, b, c: point (the centre dropped onto the plane)
// is inside it, the corner a is within the radius, or one of the three edges is.
static inline int SphereTouchesTri(const t4Vector& centre, float radius, const t4Vector& a, const t4Vector& b,
                                   const t4Vector& c, const t4Vector& point)
{
    if (gIsPointInsideTri(a, b, c, point, 0.0001f)) {
        return 1;
    }
    float radSq = radius * radius;
    t4Vector v = centre - a;
    float vv = v * v;
    if (vv < radSq) {
        return 1;
    }
    if (EdgeHitsSphere(v, vv, b - a, radSq)) {
        return 1;
    }
    if (EdgeHitsSphere(v, vv, c - a, radSq)) {
        return 1;
    }
    t4Vector w = centre - b;
    if (EdgeHitsSphere(w, w * w, c - b, radSq)) {
        return 1;
    }
    return 0;
}

// Tests the active spheres against a one-sided triangle; reports the deepest overlap (PSP name and signature).
bool cBoarderSphereTree::IsTriCollision(const t4Vector& a, const t4Vector& b, const t4Vector& c, const t4Vector& n,
                                      t4Vector& overlap, t4Vector& ipos)
{
    float dist = n * (boundCen - a);
    float radius = boundRad;
    if (radius < EA::Math::fAbs(dist)) {
        return false;
    }
    t4Vector point = boundCen - n * dist;
    if (!SphereTouchesTri(boundCen, radius, a, b, c, point)) {
        return false;
    }
    if (sphMask == 0) {
        overlap = n * (radius - dist);
        ipos = point;
        return true;
    }
    float best = 1.0e10f;
    for (int i = 0; i < Count; i++) {
        if (!(sphMask & (1 << i))) {
            continue;
        }
        dist = n * (Spheres[i].Center - a);
        radius = Spheres[i].Radius;
        if (dist < radius && dist < best) {
            point = Spheres[i].Center - n * dist;
            if (SphereTouchesTri(Spheres[i].Center, radius, a, b, c, point)) {
                overlap = n * (radius - dist);
                ipos = point;
                best = dist;
            }
        }
    }
    return best != 1.0e10f;
}
#endif

INCLUDE_ASM("_Unknown/tu_00236758", func_00237480__18cBoarderSphereTreeRC8t4VectorT1T1T1R8t4VectorT5);
#ifdef SKIP_ASM
// IsTriCollision for a tree whose centre must be in front of the triangle.
bool cBoarderSphereTree::func_00237480(const t4Vector& a, const t4Vector& b, const t4Vector& c, const t4Vector& n,
                                      t4Vector& overlap, t4Vector& ipos)
{
    float dist = n * (boundCen - a);
    float radius = boundRad;
    if (dist < 0.0f) {
        return false;
    }
    if (radius < dist) {
        return false;
    }
    t4Vector point = boundCen - n * dist;
    if (!SphereTouchesTri(boundCen, radius, a, b, c, point)) {
        return false;
    }
    if (sphMask == 0) {
        overlap = n * (radius - dist);
        ipos = point;
        return true;
    }
    float best = 1.0e10f;
    for (int i = 0; i < Count; i++) {
        if (!(sphMask & (1 << i))) {
            continue;
        }
        dist = n * (Spheres[i].Center - a);
        radius = Spheres[i].Radius;
        if (dist < radius && dist < best) {
            point = Spheres[i].Center - n * dist;
            if (SphereTouchesTri(Spheres[i].Center, radius, a, b, c, point)) {
                overlap = n * (radius - dist);
                ipos = point;
                best = dist;
            }
        }
    }
    return best != 1.0e10f;
}
#endif

INCLUDE_ASM("_Unknown/tu_00236758", Is2SidedTriCollision__18cBoarderSphereTreeRC8t4VectorT1T1T1R8t4VectorT5);
#ifdef SKIP_ASM
// Tests the active spheres against a triangle from either side (the normal is flipped when the bound sphere is
// behind it); reports the deepest overlap (PSP name and signature).
bool cBoarderSphereTree::Is2SidedTriCollision(const t4Vector& a, const t4Vector& b, const t4Vector& c,
                                              const t4Vector& n, t4Vector& overlap, t4Vector& ipos)
{
    t4Vector flipped = n;
    float dist = flipped * (boundCen - a);
    float radius = boundRad;
    if (radius < EA::Math::fAbs(dist)) {
        return false;
    }
    if (dist < 0.0f) {
        dist = -dist;
        flipped = -1.0f * flipped;
    }
    t4Vector point = boundCen - flipped * dist;
    if (!SphereTouchesTri(boundCen, radius, a, b, c, point)) {
        return false;
    }
    if (sphMask == 0) {
        overlap = flipped * (radius - dist);
        ipos = point;
        return true;
    }
    float best = 1.0e10f;
    for (int i = 0; i < Count; i++) {
        if (!(sphMask & (1 << i))) {
            continue;
        }
        dist = flipped * (Spheres[i].Center - a);
        radius = Spheres[i].Radius;
        if (dist < radius && dist < best) {
            point = Spheres[i].Center - flipped * dist;
            if (SphereTouchesTri(Spheres[i].Center, radius, a, b, c, point)) {
                overlap = flipped * (radius - dist);
                ipos = point;
                best = dist;
            }
        }
    }
    return best != 1.0e10f;
}
#endif

INCLUDE_ASM("_Unknown/tu_00236758", IsBoxCollision__18cBoarderSphereTreeRC8t3VectorT1R8t4VectorT3);
#ifdef SKIP_ASM
// Tests the box against the bounding sphere, then once more for each active sphere (retail passes the bounding
// sphere again each time), keeping the deepest hit.
bool cBoarderSphereTree::IsBoxCollision(const t3Vector& bMin, const t3Vector& bMax, t4Vector& overlap, t4Vector& ipos)
{
    t4Vector position;
    t4Vector normal;
    float depth;
    if (!gIsBoxSphereInt(bMin, bMax, boundCen, boundRad, position, normal, depth)) {
        return false;
    }
    if (sphMask == 0) {
        overlap = depth * normal;
        ipos = position;
        return true;
    }
    float best = -1.0f;
    for (int i = 0; i < Count; i++) {
        if (!(sphMask & (1 << i))) {
            continue;
        }
            if (gIsBoxSphereInt(bMin, bMax, boundCen, boundRad, position, normal, depth) && depth > best) {
                overlap = depth * normal;
                ipos = position;
                best = depth;
            }
    }
    return best != -1.0f;
}
#endif

INCLUDE_ASM("_Unknown/tu_00236758", func_002387D8__18cBoarderSphereTreeRC8t4VectorfR8t4VectorT3);
#ifdef SKIP_ASM
// The first active sphere the given sphere touches; overlap gets the push out of it and position the contact point.
bool cBoarderSphereTree::func_002387D8(const t4Vector& center, float radius, t4Vector& overlap, t4Vector& position)
{
    t4Vector diff;
    float rad = radius + boundRad;
    diff = center - boundCen;
    float distSq = diff * diff;
    float radSq = rad * rad;
    if (distSq < radSq) {
        for (int i = 0; i < Count; i++) {
            if (!(sphMask & (1 << i))) {
                continue;
            }
            rad = radius + Spheres[i].Radius;
            diff = center - Spheres[i].Center;
            distSq = diff * diff;
            radSq = rad * rad;
            if (distSq < radSq) {
                t4Vector normal = !diff;
                float depth = rad - EA::Math::fSqrt(distSq);
                overlap = normal * depth;
                position = Spheres[i].Center - normal * (Spheres[i].Radius - depth);
                return true;
            }
        }
    }
    return false;
}
#endif

INCLUDE_ASM("_Unknown/tu_00236758", Draw__C18cBoarderSphereTree);
#ifdef SKIP_ASM
// Draws the bounding sphere (blue) and the active spheres (red).
void cBoarderSphereTree::Draw() const
{
    cPS2GraphicsMan* graphics = D_00337C58->Unknown724;
    graphics->DrawSphere(boundCen, boundRad, tARGB(1.0f, 0.0f, 0.0f, 1.0f), -1);
    for (int i = 0; i < Count; i++) {
        if (sphMask & (1 << i)) {
            graphics->DrawSphere(Spheres[i].Center, Spheres[i].Radius, tARGB(1.0f, 1.0f, 0.0f, 0.0f), -1);
        }
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00236758", func_00238A80__FRC8t4Vectorf);
#ifdef SKIP_ASM
// The unit's own copy of operator*(const t4Vector&, float), which is at 0x102F50; nothing calls it.
t4Vector func_00238A80(const t4Vector& a, float scale)
{
    return a * scale;
}
#endif

INCLUDE_ASM("_Unknown/tu_00236758", func_00238AB0__FPv);
#ifdef SKIP_ASM
// The same code as operator delete.
void func_00238AB0(void* block)
{
    int offset = reinterpret_cast<int>(block) - D_00345E48.Start;
    int inPool = 0;
    if (offset > 0) {
        inPool = offset < D_00345E48.Size;
    }
    if (inPool) {
        func_0023D420(&D_00345E48, block);
    } else {
        REAL__MEM_free(block);
    }
}
#endif
