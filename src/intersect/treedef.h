#ifndef INTERSECT_TREEDEF_H
#define INTERSECT_TREEDEF_H

#include "math/vector.h"

// What intersect/treedef gives other files (SSX 3's names).

// Whether point lies inside the triangle a, b, c. epsilon isn't used.
bool gIsPointInsideTri(const t4Vector& a, const t4Vector& b, const t4Vector& c, const t4Vector& point, float epsilon);
// Whether a sphere touches a box from the inside of one of its slabs. Gives the point on the nearest face, its outward
// normal and the depth.
bool gIsBoxSphereInt(const t3Vector& bMin, const t3Vector& bMax, const t4Vector& cen, float rad, t4Vector& ipos,
                     t4Vector& inorm, float& param);

// The eight starting axes (PSP name): the corners of a cube.
extern const t4Vector gSphTreeAlignAxis[8];

#endif /* INTERSECT_TREEDEF_H */
