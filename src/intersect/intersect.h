#ifndef INTERSECT_INTERSECT_H
#define INTERSECT_INTERSECT_H

#include "common.h"
#include "math/vector.h"

// Tricky's versions of SSX 3's intersect/intersect.cpp: intersection tests against the whole course.

class cAIUnknownRefItem;
class cCourseData;
class cWorldIntersectType;
class bxSphereTree;
struct tBoarderRenderVector;
struct tInstanceRecord;
struct tIntHint;

// What a line hit. The names are SSX 3's, but for ANIMATED, which is descriptive (SSX 3 has no such value).
enum eHitType {
    kHITTYPE_TERRAIN = 0, // the terrain, or an instance with a surface type
    kHITTYPE_MODEL = 1, // an instance without a surface type
    kHITTYPE_ANIMATED = 2, // an animated mesh with a surface type
    kHITTYPE_NONE = 3
};

// What an intersection hit (SSX 3 name; Tricky's is smaller). Size 0x40.
struct tIntersectInfo {
    /* 0x00 */ eHitType HitType;
    /* 0x10 */ t4Vector Ipos;
    /* 0x20 */ t4Vector Inorm;
    /* 0x30 */ bxSphereTree* SphTree;
    /* 0x34 */ int Stype; // the surface type
    /* 0x38 */ tInstanceRecord* Inst;
};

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
// Whether anything solid is hit.
// Descriptive name: whether a test hits the terrain or a solid object.
bool hitsSolid(cCourseData* table, cWorldIntersectType* test, tIntersectInfo* info);
// Keeps the three brightest lights: values, colours and directions are in rising order of brightness.
// Descriptive name: puts a light among the three brightest if it is brighter than one of them.
void keepBrightestLights(float* values, tBoarderRenderVector* colours, t4Vector* directions, const t4Vector* direction,
                   const tBoarderRenderVector* colour);
// Puts a light's brightness in place of the lowest of four if it is higher: the index of it, or -1.
// Descriptive name: puts a light's brightness in place of the lowest of four if it is higher.
int replaceDimmestLight(float* values, const tBoarderRenderVector* colour);

// The course's light at a point: the ambient colour, and the colours and directions of the three brightest lights.
// Descriptive name: works out the ambient light and the three brightest lights at a point.
void getLightsAt(cCourseData* table, const t4vect* position, tBoarderRenderVector* ambient, tBoarderRenderVector* colours,
                 tBoarderRenderVector* directions);

#endif /* INTERSECT_INTERSECT_H */
