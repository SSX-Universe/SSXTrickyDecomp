#ifndef INTERSECT_WORLDSPHTREE_H
#define INTERSECT_WORLDSPHTREE_H

#include "intersect/tree.h"
#include "intersect/worldinttypes.h"

// A sphere tree used as a world object's intersection shape (SSX 3 name; Tricky keeps a copy of the tree inline at
// 0x60, SSX 3 a pointer). Only what decompiled code uses is declared.
class cWorldSphTree : public cWorldIntersectType {
public:
    cWorldSphTree(bxSphereTree* tree, bool); // the second parameter is not used
    virtual void Transform(const t4Matrix& matrix);
    virtual void UnTransform();
    virtual float GetIdealParam() const;
    virtual bool IsTriInt(const t4Vector& p0, const t4Vector& p1, const t4Vector& p2, const t4Vector& normal,
                          t4Vector& point, t4Vector& hitNormal, float& param) const;
    virtual bool Is2SidedTriInt(const t4Vector& p0, const t4Vector& p1, const t4Vector& p2, const t4Vector& normal,
                                t4Vector& point, t4Vector& hitNormal, float& param) const;
    virtual bool IsSphTreeInt(bxSphereTree* tree, t4Vector* point, t4Vector* hitNormal, float* param) const;
    virtual bool IsBoxInt(const t3Vector& bMin, const t3Vector& bMax, t4Vector* point, t4Vector* hitNormal,
                          float* param) const;
    // The last slot: cWorldIntersectType has no virtual destructor.
    virtual ~cWorldSphTree();

    /* 0x50 */ bxSphereTree* st;
    /* 0x54 */ bxSphereTree* origSt;
    /* 0x60 */ bxSphereTree localTree;
};

#endif /* INTERSECT_WORLDSPHTREE_H */
