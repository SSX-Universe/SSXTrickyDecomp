#ifndef INTERSECT_WORLDBOARDER_H
#define INTERSECT_WORLDBOARDER_H

#include "intersect/worldinttypes.h"

// One of a boarder's collision spheres. Size 0x20.
struct tBoarderSphere {
    /* 0x00 */ t4Vector Center;
    /* 0x10 */ float Unknown10[4];
};

// The collision spheres of a boarder (SSX 3's cRiderSphereTree under Tricky's rename; the class has no RTTI, so the
// name is a guess). Size 0x270. Only what decompiled code uses is declared.
class cBoarderSphereTree {
public:
    ~cBoarderSphereTree();
    cBoarderSphereTree& operator=(const cBoarderSphereTree& tree);
    void ApplyTransform(const t4Matrix& matrix, float scale);

    /* 0x00 */ char Unknown00[0x20];
    /* 0x20 */ float boundRad;
    /* 0x24 */ int Unknown24;
    /* 0x28 */ int Count;
    /* 0x2C */ int Unknown2C;
    /* 0x30 */ tBoarderSphere Spheres[18];
};

// A boarder's collision spheres as a world intersection shape (RTTI name; SSX 3's cWorldRider in
// intersect/worldrider.cpp, which Tricky's functions follow). Size 0x320 or more. The vtable pointer is at 0x40, the
// members start at 0x50. The slot 3 override (0x002578C0), IsTriInt, Is2SidedTriInt, IsSphTreeInt and
// IsBoxInt use VU0 vector code and stay asm.
class cWorldBoarder : public cWorldIntersectType {
public:
    virtual void Transform(const t4Matrix& matrix, float scale);
    virtual void UnTransform();
    virtual float GetIdealParam() const;
    // The last slot: cWorldIntersectType has no virtual destructor.
    virtual ~cWorldBoarder();
    void func_00257C80(int value);
    void func_00257C88(const t4Vector& vector);

    /* 0x50 */ cBoarderSphereTree* st;
    /* 0x54 */ cBoarderSphereTree* origSt;
    /* 0x58 */ char Unknown58[8];
    /* 0x60 */ cBoarderSphereTree localTree;
    /* 0x2D0 */ int Unknown2D0;
    /* 0x2D4 */ char Unknown2D4[0xC];
    /* 0x2E0 */ t4Vector Unknown2E0;
    /* 0x2F0 */ int Unknown2F0;
};

#endif /* INTERSECT_WORLDBOARDER_H */
