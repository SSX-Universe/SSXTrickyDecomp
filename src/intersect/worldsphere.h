#ifndef INTERSECT_WORLDSPHERE_H
#define INTERSECT_WORLDSPHERE_H

#include "intersect/worldinttypes.h"

// A sphere test (SSX 3 name and layout, as far as Tricky's code shows it). Size 0x80.
class cWorldSphere : public cWorldIntersectType {
public:
    cWorldSphere(const t4Vector& center, float radius);
    virtual void Transform(const t4Matrix& matrix, float scale);
    virtual void UnTransform();
    virtual float GetIdealParam() const;
    virtual bool IsTriInt(const t4Vector& p0, const t4Vector& p1, const t4Vector& p2, const t4Vector& normal,
                          t4Vector& point, t4Vector& hitNormal, float& param) const;
    virtual bool Is2SidedTriInt(const t4Vector& p0, const t4Vector& p1, const t4Vector& p2, const t4Vector& normal,
                                t4Vector& point, t4Vector& hitNormal, float& param) const;
    virtual bool IsSphTreeInt(bxSphereTree* tree, t4Vector* point, t4Vector* hitNormal, float* param) const;
    virtual bool IsBoxInt(const t3Vector& bMin, const t3Vector& bMax, t4Vector* point, t4Vector* hitNormal,
                          float* param) const;

    /* 0x50 */ t4Vector cen;
    /* 0x60 */ float rad;
    /* 0x70 */ t4Vector origCen;
    /* 0x80 */ float origRad;
};

#endif /* INTERSECT_WORLDSPHERE_H */
