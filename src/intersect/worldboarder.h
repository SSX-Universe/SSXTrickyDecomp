#ifndef INTERSECT_WORLDBOARDER_H
#define INTERSECT_WORLDBOARDER_H

#include "intersect/worldinttypes.h"

// One of a boarder's collision spheres. Size 0x20.
struct tBoarderSphere {
    tBoarderSphere() {}

    /* 0x00 */ t4Vector Center;
    /* 0x10 */ float Radius;
    /* 0x14 */ int Unknown14[3];
};

// Descriptive name.
enum { NUM_BOARDER_SPHERES = 18 };

// The collision spheres of a boarder (SSX 3's cRiderSphereTree under Tricky's rename; the class has no RTTI, so the
// name is a guess). Size 0x270.
class cBoarderSphereTree {
public:
    cBoarderSphereTree();
    cBoarderSphereTree(const cBoarderSphereTree& other);
    ~cBoarderSphereTree();
    void setSphMask(unsigned int mask) { sphMask = mask; }
    cBoarderSphereTree& operator=(const cBoarderSphereTree& other);
    // Descriptive name: Clears the body spheres and sets their radii.
    void init(float size);
    // Descriptive name: Stores the pointer to the bone matrices.
    void setBones(t4Matrix* bones);
    void Update();
    void ApplyOffset(const t4Vector& offset);
    void ApplyTransform(const t4Matrix& matrix);
    void GetBoundBox(tBoundBox& box) const; // around every sphere
    void GetMaskBoundBox(t4Vector& min, t4Vector& max) const; // around the active spheres
    bool IsRiderCollision(const cBoarderSphereTree& other, t4Vector& direction, t4Vector& position);
    // Tests against the active spheres; they fill in the overlap and the contact position (SSX 3 names).
    bool IsTriCollision(const t4Vector& a, const t4Vector& b, const t4Vector& c, const t4Vector& n, t4Vector& overlap,
                        t4Vector& ipos);
    // Descriptive name: IsTriCollision, but only when the tree's centre is in front of the triangle.
    bool IsTriFrontCollision(const t4Vector& a, const t4Vector& b, const t4Vector& c, const t4Vector& n, t4Vector& overlap,
                       t4Vector& ipos);
    bool Is2SidedTriCollision(const t4Vector& a, const t4Vector& b, const t4Vector& c, const t4Vector& n,
                              t4Vector& overlap, t4Vector& ipos);
    bool IsBoxCollision(const t3Vector& bMin, const t3Vector& bMax, t4Vector& overlap, t4Vector& ipos);
    // Descriptive name: the first active sphere that the given sphere touches.
    bool IsSphereCollision(const t4Vector& center, float radius, t4Vector& overlap, t4Vector& position);
    void Draw() const;

    /* 0x00 */ const t4Matrix* Bones;
    /* 0x10 */ t4Vector boundCen;
    /* 0x20 */ float boundRad;
    /* 0x24 */ unsigned int sphMask; // a bit for each active sphere
    /* 0x28 */ int Count;
    /* 0x2C */ int Unknown2C;
    /* 0x30 */ tBoarderSphere Spheres[NUM_BOARDER_SPHERES];
};

// A boarder's collision spheres as a world intersection shape (RTTI name; SSX 3's cWorldRider in
// intersect/worldrider.cpp, which Tricky's functions follow). Size 0x320 or more. The vtable pointer is at 0x40, the
// members start at 0x50.
class cWorldBoarder : public cWorldIntersectType {
public:
    cWorldBoarder(cBoarderSphereTree* tree, bool isLow); // SSX 3's cWorldRider constructor
    virtual void Transform(const t4Matrix& matrix);
    virtual void UnTransform();
    virtual float GetIdealParam() const;
    virtual bool IsIgnored(const t4Vector& normal, float t);
    virtual bool IsTriInt(const t4Vector& p0, const t4Vector& p1, const t4Vector& p2, const t4Vector& normal,
                          t4Vector& point, t4Vector& hitNormal, float& param) const;
    virtual bool Is2SidedTriInt(const t4Vector& p0, const t4Vector& p1, const t4Vector& p2, const t4Vector& normal,
                                t4Vector& point, t4Vector& hitNormal, float& param) const;
    virtual bool IsSphTreeInt(bxSphereTree* tree, t4Vector* point, t4Vector* hitNormal, float* param) const;
    virtual bool IsBoxInt(const t3Vector& bMin, const t3Vector& bMax, t4Vector* point, t4Vector* hitNormal,
                          float* param) const;
    // The last slot: cWorldIntersectType has no virtual destructor.
    virtual ~cWorldBoarder() {}
    // Descriptive names, as the members they set.
    void setIgnoredNormal(const t4Vector& vector)
    {
        HasIgnoredNormal = true;
        IgnoredNormal = vector;
    }
    void setFrontOnly(int value) { FrontOnly = value; }

    /* 0x50 */ cBoarderSphereTree* st;
    /* 0x54 */ cBoarderSphereTree* origSt;
    /* 0x58 */ char Unknown58[8];
    /* 0x60 */ cBoarderSphereTree localTree;
    // Descriptive names, from here on.
    /* 0x2D0 */ int HasIgnoredNormal;
    /* 0x2D4 */ char Unknown2D4[0xC];
    /* 0x2E0 */ t4Vector IgnoredNormal; // surfaces that face about this way don't count: the ground a rider stands on
    /* 0x2F0 */ int FrontOnly;          // hit triangles only when the rider's middle is in front of them
};

#endif /* INTERSECT_WORLDBOARDER_H */
