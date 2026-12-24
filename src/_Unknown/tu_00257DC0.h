#ifndef UNKNOWN_TU_00257DC0_H
#define UNKNOWN_TU_00257DC0_H

#include "common.h"
#include "math/vector.h"

// Tricky's versions of SSX 3's intersect/intersect.cpp: intersection tests against the whole course.

class cAIUnknownRefItem;
class cObjUnknown346488;
class cWorldIntersectType;
struct bxSphereTree;
struct tBoarderRenderVector;
struct tInstanceRecord;
struct tIntHint;

// Kinds of what was hit (unnamed): of the terrain or an instance with a surface type (0), an instance without one (1),
// an animated mesh (2), nothing (3).
enum tUnknown2E0 { tUnknown2E0_0, tUnknown2E0_1, tUnknown2E0_2, tUnknown2E0_3 };

// What an intersection hit (SSX 3 name; Tricky's is smaller). Size 0x40.
struct tIntersectInfo {
    /* 0x00 */ tUnknown2E0 HitType;
    /* 0x10 */ t4Vector Ipos;
    /* 0x20 */ t4Vector Inorm;
    /* 0x30 */ bxSphereTree* SphTree;
    /* 0x34 */ int Stype; // the surface type
    /* 0x38 */ tInstanceRecord* Inst;
};

// The height, surface type and normal of the terrain at a point, which is looked for over the groups' whole height.
int getGroundHeight(cObjUnknown346488* table, const t4Vector& position, float* height, int* surface, t4Vector* normal);
// The nearest point on a rail of the inodes within 300 of a point: its position, direction and surface type. The third
// argument isn't read.
bool splineIntersect(cObjUnknown346488* table, const t4Vector& position, const t4Vector& direction, tIntersectInfo* info);
// The nearest hit on the terrain and on the instances with a surface type, or -1. hint is filled with the terrain
// patch that was hit.
float terrainIntersect(cObjUnknown346488* table, cWorldIntersectType* test, tIntersectInfo* info, tIntHint* hint);
// The first hit on an instance without a surface type, or -1.
float staticObjectIntersect(cObjUnknown346488* table, cWorldIntersectType* test, tIntersectInfo* info);
// The nearest hit on one instance, or -1.
float instanceIntersect(cObjUnknown346488* table, cWorldIntersectType* test, tIntersectInfo* info, tInstanceRecord* inst);
// Whether anything solid is hit.
// Descriptive name: whether a test hits the terrain or a solid object.
bool hitsSolid(cObjUnknown346488* table, cWorldIntersectType* test, tIntersectInfo* info);
// Keeps the three brightest lights: values, colours and directions are in rising order of brightness.
// Descriptive name: puts a light among the three brightest if it is brighter than one of them.
void keepBrightestLights(float* values, tBoarderRenderVector* colours, t4Vector* directions, const t4Vector* direction,
                   const tBoarderRenderVector* colour);
// Puts a light's brightness in place of the lowest of four if it is higher: the index of it, or -1.
// Descriptive name: puts a light's brightness in place of the lowest of four if it is higher.
int replaceDimmestLight(float* values, const tBoarderRenderVector* colour);

#endif /* UNKNOWN_TU_00257DC0_H */
