#include "common.h"
#ifdef SKIP_ASM
#include "intersect/tree.h"
#include "util/courseresolve.h"
#include "util/menu.h"
#include "bx/appman.h"
#endif

#ifdef SKIP_ASM
#include "intersect/worldboarder.h"
#include "math/eamath.h"
#include "realmem.h"
#include "render/bxps2tex.h"
#include "render/graphicsman.h"
#endif

INCLUDE_ASM("intersect/bxtree", func_002391C8__Fb);
#ifdef SKIP_ASM
// An assertion's function in a release build: callers pass the condition.
void func_002391C8(bool)
{
}
#endif

INCLUDE_ASM("intersect/bxtree", _$_12bxSphereTree);
#ifdef SKIP_ASM
bxSphereTree::~bxSphereTree()
{
}
#endif

INCLUDE_ASM("intersect/bxtree", __as__12bxSphereTreeRC12bxSphereTree);
#ifdef SKIP_ASM
// Copies the transform and the info block, which treeInfo is pointed at; the worst case and sort
// axes aren't copied.
bxSphereTree& bxSphereTree::operator=(const bxSphereTree& other)
{
    for (int i = 0; i < 8; i++) {
        axis[i] = other.axis[i];
    }
    transCenter = other.transCenter;
    staticInfo = other.staticInfo;
    treeInfo = &staticInfo;
    return *this;
}
#endif

INCLUDE_ASM("intersect/bxtree", Load__12bxSphereTreePUci);
#ifdef SKIP_ASM
// Points the tree at its packed data: two sizes, the header fields, then the levels and the compressed tree.
int bxSphereTree::Load(unsigned char* data, int treeID)
{
    if (data == 0) {
        return 0;
    }
    treeInfo = &staticInfo;
    treeInfo->treeID = treeID;
    treeInfo->refCount = 1;
    treeInfo->lastBufID = 0;
    int compressedSize;
    int bitSize;
    MEM_copy(&compressedSize, data, 4);
    MEM_copy(&bitSize, data + 4, 4);
    MEM_copy(&treeInfo->isCompressed, data + 8, 4);
    MEM_copy(&treeInfo->depth, data + 0xC, 4);
    MEM_copy(&treeInfo->rootCenter, data + 0x10, sizeof(t3Vector));
    MEM_copy(&treeInfo->centerOfMass, data + 0x1C, sizeof(t3Vector));
    MEM_copy(&treeInfo->momentOfInertia, data + 0x28, sizeof(treeInfo->momentOfInertia));
    MEM_copy(&treeInfo->invMomentOfInertia, data + 0x4C, sizeof(treeInfo->invMomentOfInertia));
    // One cursor walks the variable part: the levels, the compressed tree, then to the end of the data.
    unsigned char* cursor = data + 0x70;
    treeInfo->levels = reinterpret_cast<tLevel*>(cursor);
    cursor += (treeInfo->depth + 1) * sizeof(tLevel);
    treeInfo->cmpTree = cursor;
    cursor += bitSize;
    cursor += compressedSize;
    if (treeInfo->isCompressed) {
        treeInfo->bitTree = 0;
    } else {
        treeInfo->bitTree = treeInfo->cmpTree;
    }
    transCenter = t4Vector(treeInfo->rootCenter, 1.0f);
    return cursor - data;
}
#endif

INCLUDE_ASM("intersect/bxtree", IsRiderTreeCollision__12bxSphereTreePC18cBoarderSphereTreeR8t4VectorT2);
#ifdef SKIP_ASM
bool bxSphereTree::IsRiderTreeCollision(const cBoarderSphereTree* rider, t4Vector& hitPos, t4Vector& hitNorm)
{
    if (treeInfo->isCompressed) {
        treeInfo->bitTree = AllocBuf(treeInfo);
    }
    if (!isSphereCollision(rider->boundCen, rider->boundRad, transCenter, 0, 0, hitPos, hitNorm)) {
        return false;
    }
    if (rider->Count == 0) {
        return true;
    }
    for (int i = 0; i < rider->Count; i++) {
        if (isSphereCollision(rider->Spheres[i].Center, rider->Spheres[i].Radius, transCenter, 0, 0, hitPos, hitNorm)) {
            return true;
        }
    }
    return false;
}
#endif

INCLUDE_ASM("intersect/bxtree", Is2SidedTriCollision__12bxSphereTreeRC8t4VectorT1T1T1R8t4VectorT5);
#ifdef SKIP_ASM
// IsTriCollision against the side of the triangle the tree's centre is on.
bool bxSphereTree::Is2SidedTriCollision(const t4Vector& a, const t4Vector& b, const t4Vector& c,
                                        const t4Vector& normal, t4Vector& hitPos, t4Vector& hitNorm)
{
    float dist = normal * (transCenter - a);
    if (EA::Math::fAbs(dist) > GetRadius()) {
        return false;
    }
    if (dist < 0.0f) {
        return IsTriCollision(a, b, c, -1.0f * normal, hitPos, hitNorm);
    }
    return IsTriCollision(a, b, c, normal, hitPos, hitNorm);
}
#endif

INCLUDE_ASM("intersect/bxtree", Draw__12bxSphereTree);
#ifdef SKIP_ASM
// Draws the tree's leaf spheres (debug).
void bxSphereTree::Draw()
{
    if (treeInfo->isCompressed) {
        treeInfo->bitTree = AllocBuf(treeInfo);
    }
    drawLeaves(treeInfo->depth, transCenter, 0, 0);
}
#endif

INCLUDE_ASM("intersect/bxtree", drawLeaves__12bxSphereTreeiRC8t4Vectorii);
#ifdef SKIP_ASM
// Debug drawing: walks the tree down to the given depth and draws each leaf's sphere (green) at its centre.
void bxSphereTree::drawLeaves(int depth, const t4Vector& center, int level, int node)
{
    if (level < depth) {
        float offset = treeInfo->levels[level + 1].cenOffset;
        for (int i = 0; i < 8; i++) {
            if ((treeInfo->bitTree[node] >> i) & 1) {
                t4Vector childCenter = center + axis[i] * offset;
                drawLeaves(depth, childCenter, level + 1, node + (i + 1) * treeInfo->levels[level].indexOffset);
            }
        }
    } else {
        cAppMan::TheAppMan->GraphicsMan->DrawSphere(center, treeInfo->levels[level].radius,
            tARGB(1.0f, 0.0f, 1.0f, 0.0f), 4);
    }
}
#endif

INCLUDE_RODATA("intersect/bxtree", D_003A4018);

INCLUDE_ASM("intersect/bxtree", __tf12bxSphereTree);

INCLUDE_ASM("intersect/bxtree", func_00239930__FRC8t4Vectorf);
