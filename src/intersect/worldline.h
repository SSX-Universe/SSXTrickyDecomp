#ifndef INTERSECT_WORLDLINE_H
#define INTERSECT_WORLDLINE_H

#include "intersect/worldinttypes.h"

// A terrain patch (SSX 3 name). Only the members used here: the x, y, z and w control rows multiplied by the
// bicubic basis (SSX 3 names).
struct tPatchRecord {
    /* 0x000 */ char Unknown00[0x50];
    /* 0x050 */ t4Matrix m_fBm0;
    /* 0x090 */ t4Matrix m_fBm1;
    /* 0x0D0 */ t4Matrix m_fBm2;
    /* 0x110 */ t4Matrix m_fBm3;
    /* 0x150 */ t3Vector m_fvMin; // the bounding box
    /* 0x15C */ t3Vector m_fvMax;
    /* 0x168 */ char Unknown168[0x40];
    /* 0x1A8 */ int Unknown1A8; // the surface type
    /* 0x1AC */ int Unknown1AC;
};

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
