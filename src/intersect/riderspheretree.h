#ifndef INTERSECT_RIDERSPHERETREE_H
#define INTERSECT_RIDERSPHERETREE_H

#include "math/vector.h"

class cBoarderSphereTree;

// What intersect/riderspheretree gives other files; the class is in intersect/worldboarder.h.

// Adds up a boarder's collision spheres: their mass, its centre and the inertia matrix about it.
// Descriptive name: adds up the mass, the centre and the inertia of a rider's spheres.
void getMassProperties(const cBoarderSphereTree* spheres, float& mass, t4Vector& center, float* inertia);

#endif /* INTERSECT_RIDERSPHERETREE_H */
