#ifndef INTERSECT_WORLDINTTYPES_H
#define INTERSECT_WORLDINTTYPES_H

#include "common.h"
#include "intersect/inthint.h"
#include "math/matrix.h"
#include "math/vector.h"

#pragma interface

class bxSphereTree;
struct tAIFwdDiff;
struct tPatchRecord;

// A polygon collision mesh (SSX 3 name; Tricky's layout: int face indices, no bound boxes). Size 0x14.
struct tPolyModelMesh {
    /* 0x00 */ int NumFaces;
    /* 0x04 */ int NumVertices;
    /* 0x08 */ int (*Face)[3]; // three vertex indices per face
    /* 0x0C */ t4Vector* Vertex;
    /* 0x10 */ t4Vector* Normal;
};

// The base of a world object's intersection shape (SSX 3's names). Size 0x50: the vtable pointer sits at 0x40.
class cWorldIntersectType {
public:
    virtual void Transform(const t4Matrix& matrix) = 0;
    virtual void UnTransform() = 0;
    // The hit parameter this test prefers when several hits are found; negative for any hit.
    virtual float GetIdealParam() const = 0;
    // Descriptive name: whether a hit with this normal doesn't count.
    virtual bool IsIgnored(const t4Vector& normal, float t) { return false; }
    // The tests return the hit point, its normal and param: for a line how far along it the hit is, from 0 to 1, for the other
    // shapes how deep the two overlap.
    virtual bool IsTriInt(const t4Vector& p0, const t4Vector& p1, const t4Vector& p2, const t4Vector& normal,
                          t4Vector& point, t4Vector& hitNormal, float& param) const = 0;
    virtual bool Is2SidedTriInt(const t4Vector& p0, const t4Vector& p1, const t4Vector& p2, const t4Vector& normal,
                                t4Vector& point, t4Vector& hitNormal, float& param) const = 0;
    // Intersects a sphere tree (SSX 3 name; Tricky's has the hit point, normal and param as three outputs).
    virtual bool IsSphTreeInt(bxSphereTree* tree, t4Vector* point, t4Vector* hitNormal, float* param) const = 0;
    // Intersects the box bMin-bMax (SSX 3 name; Tricky's has the same three outputs as IsSphTreeInt).
    virtual bool IsBoxInt(const t3Vector& bMin, const t3Vector& bMax, t4Vector* point, t4Vector* hitNormal,
                          float* param) const = 0;
    // Intersects the test with a patch's cached triangles, trying the hint's cell first (SSX 3 name; Tricky's is a
    // virtual and does not return the (u, v) of the hit).
    virtual bool IsPatchInt(const tPatchRecord* patch, tAIFwdDiff* diff, t4Vector& point, t4Vector& normal, float& t,
                            tIntHint* hint);
    // Refines a hit on a patch from its (u, v) (SSX 3 name; Tricky's takes u and v by value).
    virtual void IntersectSubPatch(const tPatchRecord* patch, float u, float v, t4Vector& point, t4Vector& normal,
                                   float& t) const
    {
    }

    // Descriptive name: the same test as IsInBox. Nothing calls it.
    bool overlapsBox(const t4Vector& bMin, const t4Vector& bMax) const
    {
        const t4Vector& max = boxMax;
        if (max.Vector.X > bMin.Vector.X) {
            const t4Vector& min = boxMin;
            if (min.Vector.X < bMax.Vector.X && max.Vector.Y > bMin.Vector.Y && min.Vector.Y < bMax.Vector.Y &&
                max.Vector.Z > bMin.Vector.Z && min.Vector.Z < bMax.Vector.Z) {
                return true;
            }
        }
        return false;
    }
    // True when the shape's box overlaps the box bMin-bMax.
    bool IsInBox(const t4Vector& bMin, const t4Vector& bMax) const
    {
        bool inside = false;
        const t4Vector& max = boxMax;
        if (max.Vector.X > bMin.Vector.X) {
            const t4Vector& min = boxMin;
            if (min.Vector.X < bMax.Vector.X && max.Vector.Y > bMin.Vector.Y && min.Vector.Y < bMax.Vector.Y &&
                max.Vector.Z > bMin.Vector.Z && min.Vector.Z < bMax.Vector.Z) {
                inside = true;
            }
        }
        return inside;
    }
    bool IsInBox(const t3Vector& bMin, const t3Vector& bMax) const
    {
        bool inside = false;
        const t4Vector& max = boxMax;
        if (max.Vector.X > bMin.Vector.X) {
            const t4Vector& min = boxMin;
            if (min.Vector.X < bMax.Vector.X && max.Vector.Y > bMin.Vector.Y && min.Vector.Y < bMax.Vector.Y &&
                max.Vector.Z > bMin.Vector.Z && min.Vector.Z < bMax.Vector.Z) {
                inside = true;
            }
        }
        return inside;
    }
    // Descriptive name: Returns the centre of the test's bounding box.
    const t4Vector* getBoxCenter() const { return &boxCenter; }
    // Tests the faces of a mesh (SSX 3 name) and keeps the hit closest to the ideal parameter.
    bool IsMeshInt(const tPolyModelMesh* mesh, bool is2Sided, t4Vector* point, t4Vector* hitNormal, float* param);

    /* 0x00 */ tIntPrecision Precision;
    /* 0x04 */ int IsTransformed;
    /* 0x10 */ t4Vector boxMax;
    /* 0x20 */ t4Vector boxMin;
    /* 0x30 */ t4Vector boxCenter;
    // vtable pointer at 0x40
};

#endif /* INTERSECT_WORLDINTTYPES_H */
