#include "common.h"

#ifdef SKIP_ASM
#include "bx/appman.h"
#include "intersect/worldboarder.h"
#include "math/eamath.h"
#include "realmem.h"
#include "render/bxps2tex.h"
#include "render/ps2graphicsman.h"
#include "string.h"

extern const float D_003A3F68[18]; // the masses of a boarder's collision spheres

bool gIsPointInsideTri(const t4Vector& a, const t4Vector& b, const t4Vector& c, const t4Vector& point, float epsilon);
bool gIsBoxSphereInt(const t3Vector& bMin, const t3Vector& bMax, const t4Vector& cen, float rad, t4Vector& ipos,
                     t4Vector& inorm, float& param);
#endif

INCLUDE_ASM("intersect/riderspheretree", __18cBoarderSphereTree);
#ifdef SKIP_ASM
cBoarderSphereTree::cBoarderSphereTree()
{
}
#endif

INCLUDE_ASM("intersect/riderspheretree", __18cBoarderSphereTreeRC18cBoarderSphereTree);
#ifdef SKIP_ASM
cBoarderSphereTree::cBoarderSphereTree(const cBoarderSphereTree& other)
{
    *this = other;
}
#endif

INCLUDE_ASM("intersect/riderspheretree", func_00236050__18cBoarderSphereTreef);
#ifdef SKIP_ASM
// Sets the spheres' radii and turns them all on; the bounding sphere's radius is 100 times size.
void cBoarderSphereTree::func_00236050(float size)
{
    sphMask = 0xFFFFFFFF;
    Count = 18;
    MEM_fill(Spheres, 0, sizeof(Spheres));
    Spheres[0].Radius = 25.0f;
    Spheres[1].Radius = 20.0f;
    Spheres[2].Radius = 15.0f;
    Spheres[3].Radius = 15.0f;
    Spheres[4].Radius = 15.0f;
    Spheres[5].Radius = 15.0f;
    Spheres[6].Radius = 10.0f;
    Spheres[7].Radius = 10.0f;
    Spheres[8].Radius = 25.0f;
    Spheres[9].Radius = 25.0f;
    Spheres[10].Radius = 20.0f;
    Spheres[11].Radius = 20.0f;
    Spheres[12].Radius = 30.0f;
    Spheres[13].Radius = 30.0f;
    Spheres[14].Radius = 20.0f;
    Spheres[15].Radius = 20.0f;
    Spheres[16].Radius = 20.0f;
    Spheres[17].Radius = 20.0f;
    boundRad = size * 100.0f;
}
#endif

INCLUDE_ASM("intersect/riderspheretree", func_00236128__18cBoarderSphereTreeP8t4Matrix);
#ifdef SKIP_ASM
void cBoarderSphereTree::func_00236128(t4Matrix* bones)
{
    Bones = bones;
}
#endif

INCLUDE_ASM("intersect/riderspheretree", __as__18cBoarderSphereTreeRC18cBoarderSphereTree);
#ifdef SKIP_ASM
// Copies the bounding sphere and all 18 spheres.
cBoarderSphereTree& cBoarderSphereTree::operator=(const cBoarderSphereTree& other)
{
    Bones = other.Bones;
    boundRad = other.boundRad;
    boundCen = other.boundCen;
    Count = other.Count;
    sphMask = other.sphMask;
    MEM_copy(Spheres, other.Spheres, sizeof(Spheres));
    return *this;
}
#endif

INCLUDE_ASM("intersect/riderspheretree", _$_18cBoarderSphereTree);
#ifdef SKIP_ASM
cBoarderSphereTree::~cBoarderSphereTree()
{
}
#endif

INCLUDE_ASM("intersect/riderspheretree", Update__18cBoarderSphereTree);
#ifdef SKIP_ASM
// Moves the spheres to the bones; the last four lie on the line through spheres 12 and 13.
void cBoarderSphereTree::Update()
{
    Spheres[0].Center = getMatrixPosition(Bones[2]);
    Spheres[1].Center = getMatrixPosition(Bones[4]);
    Spheres[2].Center = getMatrixPosition(Bones[6]);
    Spheres[3].Center = getMatrixPosition(Bones[10]);
    Spheres[4].Center = getMatrixPosition(Bones[7]);
    Spheres[5].Center = getMatrixPosition(Bones[11]);
    Spheres[6].Center = getMatrixPosition(Bones[8]);
    Spheres[7].Center = getMatrixPosition(Bones[12]);
    Spheres[8].Center = getMatrixPosition(Bones[13]);
    Spheres[9].Center = getMatrixPosition(Bones[16]);
    Spheres[10].Center = getMatrixPosition(Bones[14]);
    Spheres[11].Center = getMatrixPosition(Bones[17]);
    Spheres[12].Center = getMatrixPosition(Bones[15]);
    Spheres[13].Center = getMatrixPosition(Bones[18]);
    boundCen = 0.5f * (Spheres[8].Center + Spheres[9].Center);
    t4Vector direction = !(Spheres[12].Center - Spheres[13].Center);
    t4Vector middle = 0.5f * (Spheres[12].Center + Spheres[13].Center);
    Spheres[14].Center = middle + 70.0f * direction;
    Spheres[15].Center = middle + -70.0f * direction;
    Spheres[16].Center = middle + 45.0f * direction;
    Spheres[17].Center = middle + -45.0f * direction;
    for (int i = 0; i < Count; i++) { // empty in retail too
    }
}
#endif

INCLUDE_ASM("intersect/riderspheretree", ApplyOffset__18cBoarderSphereTreeRC8t4Vector);
#ifdef SKIP_ASM
void cBoarderSphereTree::ApplyOffset(const t4Vector& offset)
{
    boundCen += offset;
    for (int i = 0; i < Count; i++) {
        Spheres[i].Center += offset;
    }
}
#endif

INCLUDE_ASM("intersect/riderspheretree", ApplyTransform__18cBoarderSphereTreeRC8t4Matrix);
#ifdef SKIP_ASM
// Moves the bounding sphere and every collision sphere by a matrix.
void cBoarderSphereTree::ApplyTransform(const t4Matrix& matrix)
{
    boundCen = matrix * boundCen;
    for (int i = 0; i < Count; i++) {
        Spheres[i].Center = matrix * Spheres[i].Center;
    }
}
#endif

INCLUDE_ASM("intersect/riderspheretree", func_00236530__FPC18cBoarderSphereTreeRfR8t4VectorPf);
#ifdef SKIP_ASM
// Adds up a boarder's collision spheres: their mass, its centre and the inertia matrix about it.
void func_00236530(const cBoarderSphereTree* spheres, float& mass, t4Vector& center, float* inertia)
{
    mass = 0.0f;
    center = t4Vector(0.0f, 0.0f, 0.0f, 0.0f);
    MEM_fill(inertia, 0, 9 * sizeof(float));
    for (int i = 0; i < spheres->Count; i++) {
        mass += D_003A3F68[i];
        center += spheres->Spheres[i].Center * D_003A3F68[i];
    }
    center /= mass;
    for (int i = 0; i < spheres->Count; i++) {
        float weight = D_003A3F68[i];
        t3vect at;
        t4Vector offset = spheres->Spheres[i].Center - center;
        at = *reinterpret_cast<const t3vect*>(&offset);
        inertia[0] += weight * (at.Vector.Y * at.Vector.Y + at.Vector.Z * at.Vector.Z);
        inertia[4] += weight * (at.Vector.Z * at.Vector.Z + at.Vector.X * at.Vector.X);
        inertia[8] += weight * (at.Vector.X * at.Vector.X + at.Vector.Y * at.Vector.Y);
        inertia[3] -= weight * (at.Vector.X * at.Vector.Y);
        inertia[6] -= weight * (at.Vector.X * at.Vector.Z);
        inertia[1] -= weight * (at.Vector.X * at.Vector.Y);
        inertia[7] -= weight * (at.Vector.Y * at.Vector.Z);
        inertia[2] -= weight * (at.Vector.X * at.Vector.Z);
        inertia[5] -= weight * (at.Vector.Y * at.Vector.Z);
    }
}
#endif

INCLUDE_RODATA("intersect/riderspheretree", D_003A3F68);

INCLUDE_ASM("intersect/riderspheretree", GetBoundBox__C18cBoarderSphereTreeR9tBoundBox);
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

INCLUDE_ASM("intersect/riderspheretree", GetMaskBoundBox__C18cBoarderSphereTreeR8t4VectorT1);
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

INCLUDE_ASM("intersect/riderspheretree", IsRiderCollision__18cBoarderSphereTreeRC18cBoarderSphereTreeR8t4VectorT2);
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

INCLUDE_ASM("intersect/riderspheretree", IsTriCollision__18cBoarderSphereTreeRC8t4VectorT1T1T1R8t4VectorT5);
#ifdef SKIP_ASM
// Descriptive name: whether the sphere (squared radius radSq) reaches the segment from p along edge: v is the sphere's
// centre relative to p and vv its squared length.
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

// Descriptive name: whether the sphere at centre with radius touches the triangle a, b, c: point (the centre dropped
// onto the plane) is inside it, the corner a is within the radius, or one of the three edges is.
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

INCLUDE_ASM("intersect/riderspheretree", func_00237480__18cBoarderSphereTreeRC8t4VectorT1T1T1R8t4VectorT5);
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

INCLUDE_ASM("intersect/riderspheretree", Is2SidedTriCollision__18cBoarderSphereTreeRC8t4VectorT1T1T1R8t4VectorT5);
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

INCLUDE_ASM("intersect/riderspheretree", IsBoxCollision__18cBoarderSphereTreeRC8t3VectorT1R8t4VectorT3);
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

INCLUDE_ASM("intersect/riderspheretree", func_002387D8__18cBoarderSphereTreeRC8t4VectorfR8t4VectorT3);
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

INCLUDE_ASM("intersect/riderspheretree", Draw__C18cBoarderSphereTree);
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

INCLUDE_ASM("intersect/riderspheretree", func_00238A80__FRC8t4Vectorf);
#ifdef SKIP_ASM
// The unit's own copy of operator*(const t4Vector&, float), which is at 0x102F50; nothing calls it.
t4Vector func_00238A80(const t4Vector& a, float scale)
{
    return a * scale;
}
#endif

INCLUDE_ASM("intersect/riderspheretree", func_00238AB0__FPv);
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
