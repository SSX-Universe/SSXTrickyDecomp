#include "intersect/worldsphtree.h"
#include "realmem.h"

INCLUDE_ASM("intersect/worldsphtree", __13cWorldSphTreeP12bxSphereTreeb);
#ifdef SKIP_ASM
// The test's box is the one around the tree's largest sphere. The precision is always low.
cWorldSphTree::cWorldSphTree(bxSphereTree* tree, bool)
{
    Precision = kIntPrecision_Low;
    st = origSt = tree;
    IsTransformed = 0;
    t4Vector center = tree->GetCenter();
    float radius = tree->GetRadius();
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

INCLUDE_ASM("intersect/worldsphtree", Transform__13cWorldSphTreeRC8t4Matrix);
#ifdef SKIP_ASM
void cWorldSphTree::Transform(const t4Matrix& matrix)
{
    localTree = *st;
    st = &localTree;
    localTree.TransformRel(matrix);
    IsTransformed = 1;
}
#endif

INCLUDE_ASM("intersect/worldsphtree", UnTransform__13cWorldSphTree);
#ifdef SKIP_ASM
void cWorldSphTree::UnTransform()
{
    st = origSt;
    IsTransformed = 0;
}
#endif

INCLUDE_ASM("intersect/worldsphtree", IsTriInt__C13cWorldSphTreeRC8t4VectorT1T1T1R8t4VectorT5Rf);
#ifdef SKIP_ASM
bool cWorldSphTree::IsTriInt(const t4Vector& p0, const t4Vector& p1, const t4Vector& p2, const t4Vector& normal,
                             t4Vector& point, t4Vector& hitNormal, float& param) const
{
    t4Vector offset;
    bool hit = st->IsTriCollision(p0, p1, p2, normal, offset, point);
    if (hit) {
        param = ~offset;
        hitNormal = offset / param;
    }
    return hit;
}
#endif

INCLUDE_ASM("intersect/worldsphtree", Is2SidedTriInt__C13cWorldSphTreeRC8t4VectorT1T1T1R8t4VectorT5Rf);
#ifdef SKIP_ASM
bool cWorldSphTree::Is2SidedTriInt(const t4Vector& p0, const t4Vector& p1, const t4Vector& p2,
                                   const t4Vector& normal, t4Vector& point, t4Vector& hitNormal, float& param) const
{
    t4Vector offset;
    bool hit = st->Is2SidedTriCollision(p0, p1, p2, normal, offset, point);
    if (hit) {
        param = ~offset;
        hitNormal = offset / param;
    }
    return hit;
}
#endif

INCLUDE_ASM("intersect/worldsphtree", IsSphTreeInt__C13cWorldSphTreeP12bxSphereTreeP8t4VectorT2Pf);
#ifdef SKIP_ASM
bool cWorldSphTree::IsSphTreeInt(bxSphereTree* tree, t4Vector* point, t4Vector* hitNormal, float* param) const
{
    t4Vector offset;
    bool hit = st->IsTreeCollision(*tree, offset, *point);
    if (hit) {
        *param = ~offset;
        *hitNormal = offset / *param;
    }
    return hit;
}
#endif

INCLUDE_ASM("intersect/worldsphtree", IsBoxInt__C13cWorldSphTreeRC8t3VectorT1P8t4VectorT3Pf);
#ifdef SKIP_ASM
bool cWorldSphTree::IsBoxInt(const t3Vector& bMin, const t3Vector& bMax, t4Vector* point, t4Vector* hitNormal,
                             float* param) const
{
    t4Vector offset;
    bool hit = st->IsBoxCollision(bMin, bMax, offset, *point);
    if (hit) {
        *param = ~offset;
        *hitNormal = offset / *param;
    }
    return hit;
}
#endif

INCLUDE_ASM("intersect/worldsphtree", GetIdealParam__C13cWorldSphTree);
#ifdef SKIP_ASM
float cWorldSphTree::GetIdealParam() const
{
    return Precision != 0 ? st->GetRadius() * 2.0f : -1.0f;
}
#endif

INCLUDE_ASM("intersect/worldsphtree", _$_13cWorldSphTree);
#ifdef SKIP_ASM
cWorldSphTree::~cWorldSphTree()
{
}
#endif

INCLUDE_RODATA("intersect/worldsphtree", _vt$13cWorldSphTree);

INCLUDE_ASM("intersect/worldsphtree", __tf13cWorldSphTree);

INCLUDE_ASM("intersect/worldsphtree", func_00261AF8__FPv);
#ifdef SKIP_ASM
// Frees a block: back to the game's pool if it came from there, otherwise to REAL.
void func_00261AF8(void* block)
{
    if (isInPool(&D_00345E48, block)) {
        func_0023D420(&D_00345E48, block);
    } else {
        REAL__MEM_free(block);
    }
}
#endif
