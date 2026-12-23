#ifndef INTERSECT_WORLDINTTYPES_H
#define INTERSECT_WORLDINTTYPES_H

#include "common.h"
#include "math/matrix.h"
#include "math/vector.h"

struct bxSphereTree;

// A polygon collision mesh (SSX 3 name; Tricky's layout: int face indices, no bound boxes). Size 0x14.
struct tPolyModelMesh {
    /* 0x00 */ int NumFaces;
    /* 0x04 */ int Unknown04;
    /* 0x08 */ int (*Face)[3]; // three vertex indices per face
    /* 0x0C */ t4Vector* Vertex;
    /* 0x10 */ t4Vector* Normal;
};

// The base of a world object's intersection shape (names from the SSX 3 decomp's PSP build). Size 0x50: the vtable
// pointer sits at 0x40 and the derived classes' members start at 0x50. Only what decompiled code uses is named.
class cWorldIntersectType {
public:
    // The vtable slots follow retail's order (slot 0 first, the type-info entry not counted).
    virtual void Transform(const t4Matrix& matrix, float scale) = 0;
    virtual void UnTransform() = 0;
    // The hit parameter this test prefers when several hits are found; negative for any hit.
    virtual float GetIdealParam() const = 0;
    virtual bool func_0025D7A8(const t4Vector& vector);
    virtual bool IsTriInt(const t4Vector& p0, const t4Vector& p1, const t4Vector& p2, const t4Vector& normal,
                          t4Vector& point, t4Vector& hitNormal, float& param) const = 0;
    virtual bool Is2SidedTriInt(const t4Vector& p0, const t4Vector& p1, const t4Vector& p2, const t4Vector& normal,
                                t4Vector& point, t4Vector& hitNormal, float& param) const = 0;
    // Intersects a sphere tree (SSX 3 name; Tricky's takes the hit point, normal and distance as three outputs).
    virtual bool IsSphTreeInt(bxSphereTree* tree, t4Vector* point, t4Vector* hitNormal, float* param) const = 0;
    // Intersects the box bMin-bMax (SSX 3 name; Tricky's has the same three outputs as IsSphTreeInt).
    virtual bool IsBoxInt(const t3Vector& bMin, const t3Vector& bMax, t4Vector* point, t4Vector* hitNormal,
                          float* param) const = 0;
    virtual int func_0025C7C8();
    virtual void func_0025D7A0();

    // True when the shape's box overlaps the box bMin-bMax.
    bool IsInBox(const t3Vector& bMin, const t3Vector& bMax) const;
    bool IsInBox(const t4Vector& bMin, const t4Vector& bMax) const;
    // The same test as IsInBox, instruction for instruction (nothing in the split asm refers to it).
    bool func_0025D700(const t4Vector& bMin, const t4Vector& bMax) const;
    const t4Vector* func_0025D5B8() const;
    // Tests the faces of a mesh and keeps the hit closest to the ideal parameter.
    bool func_0025D3D8(const tPolyModelMesh* mesh, bool is2Sided, t4Vector* point, t4Vector* hitNormal, float* param);

    /* 0x00 */ int Precision;
    /* 0x04 */ int IsTransformed;
    /* 0x08 */ int Unknown08[2];
    /* 0x10 */ t4Vector boxMax;
    /* 0x20 */ t4Vector boxMin;
    /* 0x30 */ t4Vector boxCenter;
    // vtable pointer at 0x40
};

#endif /* INTERSECT_WORLDINTTYPES_H */
