#ifndef INTERSECT_WORLDSPHTREE_H
#define INTERSECT_WORLDSPHTREE_H

#include "intersect/worldinttypes.h"

// A sphere tree used as a world object's intersection shape (SSX 3 name; Tricky keeps a copy of the tree inline at
// 0x60, SSX 3 a pointer). Only what decompiled code uses is declared.
class cWorldSphTree : public cWorldIntersectType {
public:
    virtual void Transform(const t4Matrix& matrix, float scale);
    virtual void UnTransform();

    /* 0x50 */ bxSphereTree* st;
    /* 0x54 */ bxSphereTree* origSt;
};

#endif /* INTERSECT_WORLDSPHTREE_H */
