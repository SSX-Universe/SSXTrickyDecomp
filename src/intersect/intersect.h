#ifndef INTERSECT_INTERSECT_H
#define INTERSECT_INTERSECT_H

#include "common.h"
#include "math/vector.h"
#include "intersect/intersectinfo.h"

// Tricky's versions of SSX 3's intersect/intersect.cpp: intersection tests against the whole course.

struct tInstanceRecord;
class cCourseData;
class cWorldIntersectType;
class bxSphereTree;
struct tBoarderRenderVector;
struct tIntHint;

// The height, surface type and normal of the terrain at a point, which is looked for over the groups' whole height.
int getGroundHeight(cCourseData* table, const t4Vector& position, float* height, int* surface, t4Vector* normal);
// The nearest point on a rail of the inodes within 300 of a point: its position, direction and surface type. The third
// argument isn't read.
bool splineIntersect(cCourseData* table, const t4Vector& position, const t4Vector& direction, tIntersectInfo* info);
// The nearest hit on the terrain and on the instances with a surface type, or -1. hint is filled with the terrain
// patch that was hit.
float terrainIntersect(cCourseData* table, cWorldIntersectType* test, tIntersectInfo* info, tIntHint* hint);
// The first hit on an instance without a surface type, or -1.
float staticObjectIntersect(cCourseData* table, cWorldIntersectType* test, tIntersectInfo* info);
// The nearest hit on one instance, or -1.
float instanceIntersect(cCourseData* table, cWorldIntersectType* test, tIntersectInfo* info, tInstanceRecord* inst);
// Descriptive name: whether a test hits the terrain or a solid object.
bool hitsSolid(cCourseData* table, cWorldIntersectType* test, tIntersectInfo* info);
// Descriptive name: puts a light among the three brightest if it is brighter than one of them. values, colours and
// directions are in rising order of brightness.
void keepBrightestLights(float* values, tBoarderRenderVector* colours, t4Vector* directions, const t4Vector* direction,
                         const tBoarderRenderVector* colour);
// Descriptive name: puts a light's brightness in place of the lowest of four if it is higher. Returns its index, or -1.
int replaceDimmestLight(float* values, const tBoarderRenderVector* colour);

// Descriptive name: works out the ambient colour at a point, and the colours and directions of the three brightest lights.
void getLightsAt(cCourseData* table, const t4vect* position, tBoarderRenderVector* ambient, tBoarderRenderVector* colours,
                 tBoarderRenderVector* directions);

#endif /* INTERSECT_INTERSECT_H */
