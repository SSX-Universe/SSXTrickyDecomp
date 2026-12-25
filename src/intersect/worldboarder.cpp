// Descriptive file name (the real one isn't known).
#include "common.h"
#ifdef SKIP_ASM
#include "gamedelete.h"
#include "bx/appman.h"
#include "object/objunknown346488.h"
#endif
#include "intersect/worldboarder.h"
#include "intersect/tree.h"
#include "realmem.h"

INCLUDE_ASM("intersect/worldboarder", __13cWorldBoarderP18cBoarderSphereTreeb);
#ifdef SKIP_ASM
// The test's box is the tree's bounds (SSX 3's body).
cWorldBoarder::cWorldBoarder(cBoarderSphereTree* tree, bool isLow)
{
    st = origSt = tree;
    IsTransformed = 0;
    Precision = isLow ? kIntPrecision_Low : kIntPrecision_Med;
    tree->GetMaskBoundBox(boxMin, boxMax);
    boxCenter = 0.5f * (boxMin + boxMax);
    HasIgnoredNormal = false;
    FrontOnly = false;
}
#endif

INCLUDE_ASM("intersect/worldboarder", IsIgnored__13cWorldBoarderRC8t4Vectorf);
#ifdef SKIP_ASM
bool cWorldBoarder::IsIgnored(const t4Vector& normal, float t)
{
    return HasIgnoredNormal != 0 && normal * IgnoredNormal > 0.8f;
}
#endif

INCLUDE_ASM("intersect/worldboarder", Transform__13cWorldBoarderRC8t4Matrix);
#ifdef SKIP_ASM
void cWorldBoarder::Transform(const t4Matrix& matrix)
{
    localTree = *st;
    st = &localTree;
    localTree.ApplyTransform(matrix);
    IsTransformed = 1;
}
#endif

INCLUDE_ASM("intersect/worldboarder", UnTransform__13cWorldBoarder);
#ifdef SKIP_ASM
void cWorldBoarder::UnTransform()
{
    st = origSt;
    IsTransformed = 0;
}
#endif

INCLUDE_ASM("intersect/worldboarder", IsTriInt__C13cWorldBoarderRC8t4VectorT1T1T1R8t4VectorT5Rf);
#ifdef SKIP_ASM
bool cWorldBoarder::IsTriInt(const t4Vector& p0, const t4Vector& p1, const t4Vector& p2,
                             const t4Vector& normal, t4Vector& point, t4Vector& hitNormal, float& param) const
{
    t4Vector overlap;
    bool hit;
    if (FrontOnly) {
        hit = st->IsTriFrontCollision(p0, p1, p2, normal, overlap, point);
    } else {
        hit = st->IsTriCollision(p0, p1, p2, normal, overlap, point);
    }
    if (hit) {
        param = ~overlap;
        hitNormal = overlap / param;
    }
    return hit;
}
#endif

INCLUDE_ASM("intersect/worldboarder", Is2SidedTriInt__C13cWorldBoarderRC8t4VectorT1T1T1R8t4VectorT5Rf);
#ifdef SKIP_ASM
bool cWorldBoarder::Is2SidedTriInt(const t4Vector& p0, const t4Vector& p1, const t4Vector& p2,
                                   const t4Vector& normal, t4Vector& point, t4Vector& hitNormal, float& param) const
{
    t4Vector overlap;
    bool hit = st->Is2SidedTriCollision(p0, p1, p2, normal, overlap, point);
    if (hit) {
        param = ~overlap;
        hitNormal = overlap / param;
    }
    return hit;
}
#endif

INCLUDE_ASM("intersect/worldboarder", IsSphTreeInt__C13cWorldBoarderP12bxSphereTreeP8t4VectorT2Pf);
#ifdef SKIP_ASM
bool cWorldBoarder::IsSphTreeInt(bxSphereTree* tree, t4Vector* point, t4Vector* hitNormal, float* param) const
{
    t4Vector overlap;
    bool hit = tree->IsRiderTreeCollision(st, overlap, *point);
    if (hit) {
        *param = ~overlap;
        *hitNormal = overlap / *param;
    }
    return hit;
}
#endif

INCLUDE_ASM("intersect/worldboarder", IsBoxInt__C13cWorldBoarderRC8t3VectorT1P8t4VectorT3Pf);
#ifdef SKIP_ASM
bool cWorldBoarder::IsBoxInt(const t3Vector& bMin, const t3Vector& bMax, t4Vector* point, t4Vector* hitNormal,
                             float* param) const
{
    t4Vector overlap;
    bool hit = st->IsBoxCollision(bMin, bMax, overlap, *point);
    if (hit) {
        *param = ~overlap;
        *hitNormal = overlap / *param;
    }
    return hit;
}
#endif

INCLUDE_ASM("intersect/worldboarder", GetIdealParam__C13cWorldBoarder);
#ifdef SKIP_ASM
float cWorldBoarder::GetIdealParam() const
{
    return Precision != kIntPrecision_Low ? st->boundRad * 2.0f : -1.0f;
}
#endif

INCLUDE_ASM("intersect/worldboarder", setFrontOnly__13cWorldBoarderi);

INCLUDE_ASM("intersect/worldboarder", setIgnoredNormal__13cWorldBoarderRC8t4Vector);

INCLUDE_ASM("intersect/worldboarder", _$_13cWorldBoarder);

INCLUDE_RODATA("intersect/worldboarder", _vt$13cWorldBoarder);

INCLUDE_ASM("intersect/worldboarder", __tf13cWorldBoarder);

INCLUDE_ASM("intersect/worldboarder", func_00257D50__FRC8t4Vectorf);

INCLUDE_ASM("intersect/worldboarder", func_00257D80__FPv);
