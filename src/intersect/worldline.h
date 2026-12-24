#ifndef INTERSECT_WORLDLINE_H
#define INTERSECT_WORLDLINE_H

#include "intersect/patchrecord.h"
#include "intersect/worldinttypes.h"

// A line segment test (SSX 3 name and layout, as far as Tricky's code shows it). Size 0xA0.
class cWorldLine : public cWorldIntersectType {
public:
    cWorldLine(const t4Vector& start, const t4Vector& end, float ideal, tIntPrecision precision);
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
    virtual void IntersectSubPatch(const tPatchRecord* patch, float u, float v, t4Vector& point, t4Vector& normal,
                                   float& t) const;

    /* 0x50 */ t4Vector p0;
    /* 0x60 */ t4Vector dp;
    /* 0x70 */ t4Vector origP0;
    /* 0x80 */ t4Vector origDp;
    /* 0x90 */ float idealParam;
};

#endif /* INTERSECT_WORLDLINE_H */
