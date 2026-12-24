// Descriptive file name (the real one isn't known).
#include "common.h"
#ifdef SKIP_ASM
#include "util/menu.h"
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
    Unknown2D0 = 0;
    Unknown2F0 = 0;
}
#endif

INCLUDE_ASM("intersect/worldboarder", func_0025D7A8__13cWorldBoarderRC8t4Vectorf);
#ifdef SKIP_ASM
bool cWorldBoarder::func_0025D7A8(const t4Vector& normal, float t)
{
    return Unknown2D0 != 0 && normal * Unknown2E0 > 0.8f;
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
    t4Vector offset;
    bool hit;
    if (Unknown2F0) {
        hit = st->func_00237480(p0, p1, p2, normal, offset, point);
    } else {
        hit = st->IsTriCollision(p0, p1, p2, normal, offset, point);
    }
    if (hit) {
        param = ~offset;
        hitNormal = offset / param;
    }
    return hit;
}
#endif

INCLUDE_ASM("intersect/worldboarder", Is2SidedTriInt__C13cWorldBoarderRC8t4VectorT1T1T1R8t4VectorT5Rf);
#ifdef SKIP_ASM
bool cWorldBoarder::Is2SidedTriInt(const t4Vector& p0, const t4Vector& p1, const t4Vector& p2,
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

INCLUDE_ASM("intersect/worldboarder", IsSphTreeInt__C13cWorldBoarderP12bxSphereTreeP8t4VectorT2Pf);
#ifdef SKIP_ASM
bool cWorldBoarder::IsSphTreeInt(bxSphereTree* tree, t4Vector* point, t4Vector* hitNormal, float* param) const
{
    t4Vector offset;
    bool hit = tree->IsRiderTreeCollision(st, offset, *point);
    if (hit) {
        *param = ~offset;
        *hitNormal = offset / *param;
    }
    return hit;
}
#endif

INCLUDE_ASM("intersect/worldboarder", IsBoxInt__C13cWorldBoarderRC8t3VectorT1P8t4VectorT3Pf);
#ifdef SKIP_ASM
bool cWorldBoarder::IsBoxInt(const t3Vector& bMin, const t3Vector& bMax, t4Vector* point, t4Vector* hitNormal,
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

INCLUDE_ASM("intersect/worldboarder", GetIdealParam__C13cWorldBoarder);
#ifdef SKIP_ASM
float cWorldBoarder::GetIdealParam() const
{
    return Precision != 0 ? st->boundRad * 2.0f : -1.0f;
}
#endif

INCLUDE_ASM("intersect/worldboarder", func_00257C80__13cWorldBoarderi);
#ifdef SKIP_ASM
void cWorldBoarder::func_00257C80(int value)
{
    Unknown2F0 = value;
}
#endif

INCLUDE_ASM("intersect/worldboarder", func_00257C88__13cWorldBoarderRC8t4Vector);
#ifdef SKIP_ASM
void cWorldBoarder::func_00257C88(const t4Vector& vector)
{
    Unknown2D0 = 1;
    Unknown2E0 = vector;
}
#endif

INCLUDE_ASM("intersect/worldboarder", _$_13cWorldBoarder);
#ifdef SKIP_ASM
cWorldBoarder::~cWorldBoarder()
{
}
#endif

INCLUDE_RODATA("intersect/worldboarder", _vt$13cWorldBoarder);

INCLUDE_ASM("intersect/worldboarder", __tf13cWorldBoarder);

INCLUDE_ASM("intersect/worldboarder", func_00257D50__FRC8t4Vectorf);
#ifdef SKIP_ASM
// This unit's out-of-line copy of the operator.
t4Vector func_00257D50(const t4Vector& v, float scale)
{
    return v * scale;
}
#endif

INCLUDE_ASM("intersect/worldboarder", func_00257D80__FPv);
#ifdef SKIP_ASM
// Frees a block: back to the game's pool if it came from there, otherwise to REAL.
void func_00257D80(void* block)
{
    if (isInPool(&gBlockMan, block)) {
        func_0023D420(&gBlockMan, block);
    } else {
        REAL__MEM_free(block);
    }
}
#endif
