#ifndef INTERSECT_RIDERSPHERETREE_H
#define INTERSECT_RIDERSPHERETREE_H

#include "math/vector.h"

class cBoarderSphereTree;

// What intersect/riderspheretree gives other files; the class is in intersect/worldboarder.h.

// Descriptive name: adds up a rider's collision spheres: their mass, its centre and the inertia matrix about it.
void getMassProperties(const cBoarderSphereTree* spheres, float& mass, t4Vector& center, float* inertia);

#endif /* INTERSECT_RIDERSPHERETREE_H */
