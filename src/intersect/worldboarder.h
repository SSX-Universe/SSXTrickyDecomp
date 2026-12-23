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
    cBoarderSphereTree();
    ~cBoarderSphereTree();
    void func_00236050(float value);
    void func_00236128(t4Matrix* matrices);
    cBoarderSphereTree& operator=(const cBoarderSphereTree& tree);
    void ApplyTransform(const t4Matrix& matrix);
    // Tests against the active spheres; they fill in the overlap and the contact position (SSX 3 names).
    bool IsTriCollision(const t4Vector& a, const t4Vector& b, const t4Vector& c, const t4Vector& normal,
                        t4Vector& overlap, t4Vector& position);
    bool func_00237480(const t4Vector& a, const t4Vector& b, const t4Vector& c, const t4Vector& normal,
                       t4Vector& overlap, t4Vector& position);
    bool Is2SidedTriCollision(const t4Vector& a, const t4Vector& b, const t4Vector& c, const t4Vector& normal,
                              t4Vector& overlap, t4Vector& position);
    bool IsBoxCollision(const t3Vector& boxMin, const t3Vector& boxMax, t4Vector& overlap, t4Vector& position);

    /* 0x00 */ t4Matrix* Unknown00; // the matrices the spheres follow
    /* 0x04 */ char Unknown04[0x1C];
    /* 0x20 */ float boundRad;
    /* 0x24 */ int Unknown24;
    /* 0x28 */ int Count;
    /* 0x2C */ int Unknown2C;
    /* 0x30 */ tBoarderSphere Spheres[18];
};

// A boarder's collision spheres as a world intersection shape (RTTI name; SSX 3's cWorldRider in
// intersect/worldrider.cpp, which Tricky's functions follow). Size 0x320 or more. The vtable pointer is at 0x40, the
// members start at 0x50.
class cWorldBoarder : public cWorldIntersectType {
public:
    cWorldBoarder(cBoarderSphereTree* tree, bool isLow); // SSX 3's cWorldRider constructor
    virtual void Transform(const t4Matrix& matrix, float scale);
    virtual void UnTransform();
    virtual float GetIdealParam() const;
    virtual bool func_0025D7A8(const t4Vector& vector);
    virtual bool IsTriInt(const t4Vector& p0, const t4Vector& p1, const t4Vector& p2, const t4Vector& normal,
                          t4Vector& point, t4Vector& hitNormal, float& param) const;
    virtual bool Is2SidedTriInt(const t4Vector& p0, const t4Vector& p1, const t4Vector& p2, const t4Vector& normal,
                                t4Vector& point, t4Vector& hitNormal, float& param) const;
    virtual bool IsSphTreeInt(bxSphereTree* tree, t4Vector* point, t4Vector* hitNormal, float* param) const;
    virtual bool IsBoxInt(const t3Vector& bMin, const t3Vector& bMax, t4Vector* point, t4Vector* hitNormal,
                          float* param) const;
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
