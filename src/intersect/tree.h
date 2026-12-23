#ifndef INTERSECT_TREE_H
#define INTERSECT_TREE_H

#include "math/matrix.h"
#include "math/vector.h"

class cBoarderSphereTree;

// A tree of bounding spheres (RTTI name; the file and method names are SSX 3's). It's all in assembly still
// (asm/bx/text_002391D0.s). Size 0xD0; only what decompiled code uses is declared.
class SphereTree {
public:
    float GetRadius() const;
    void func_00239D18(const t4Vector& offset); // SSX 3's MoveOffset
    void func_00239D60(const t4Matrix& matrix); // SSX 3's TransformAbs
    void TransformRel(const t4Matrix& matrix);
    bool IsSphereCollision(const t4Vector& center, float radius, t4Vector& hitPos, t4Vector& hitNorm);
    bool IsBoxCollision(const t3Vector& boxMin, const t3Vector& boxMax, t4Vector& hitPos, t4Vector& hitNorm);
    bool IsTriCollision(const t4Vector& a, const t4Vector& b, const t4Vector& c, const t4Vector& normal,
                        t4Vector& hitPos, t4Vector& hitNorm);
    bool IsTreeCollision(SphereTree& other, t4Vector& hitPos, t4Vector& hitNorm);

    /* 0x00 */ void* VTable; // retail's destructor is virtual
    /* 0x10 */ t4Vector axis[8];
    /* 0x90 */ t4Vector transCenter;
    /* 0xA0 */ void* treeInfo;
    /* 0xA4 */ char Unknown0A4[0x2C];
};

// A sphere tree with its own copy of the tree's information (RTTI name). Size 0x150.
class bxSphereTree : public SphereTree {
public:
    ~bxSphereTree();
    bxSphereTree& operator=(const bxSphereTree& other);
    // Whether a boarder's collision spheres touch the tree.
    bool IsRiderTreeCollision(const cBoarderSphereTree* rider, t4Vector& hitPos, t4Vector& hitNorm);
    bool Is2SidedTriCollision(const t4Vector& a, const t4Vector& b, const t4Vector& c, const t4Vector& normal,
                              t4Vector& hitPos, t4Vector& hitNorm);

    /* 0xD0 */ char staticInfo[0x80];
};

#endif /* INTERSECT_TREE_H */
