#ifndef INTERSECT_INTERSECTINFO_H
#define INTERSECT_INTERSECTINFO_H

#include "common.h"
#include "math/vector.h"

struct tInstanceRecord;
class bxSphereTree;

// A hit: a rider, a roller or a rider's falling body meets another one, the ground or an instance.
struct tCollideInfo {
    /* 0x00 */ t4Vector Pos;
    /* 0x10 */ t4Vector Direct; // the way it was moving; the normal again for cControllerNode::bump and a fall on the ground
    /* 0x20 */ t4Vector Reflect; // the normal of what was hit; between two riders, the direction to the other one
    /* 0x30 */ float Vel; // the speed: all of it or the part along the normal, which can be negative
};

// What a test hit. Descriptive name: ANIMATED.
enum eHitType {
    kHITTYPE_TERRAIN = 0, // the terrain, or an instance with a surface type
    kHITTYPE_MODEL = 1, // an instance without a surface type
    kHITTYPE_ANIMATED = 2, // an animated mesh with a surface type
    kHITTYPE_NONE = 3
};

// What an intersection hit.
struct tIntersectInfo {
    /* 0x00 */ eHitType HitType;
    /* 0x10 */ t4Vector Ipos;
    /* 0x20 */ t4Vector Inorm;
    /* 0x30 */ bxSphereTree* SphTree;
    /* 0x34 */ int Stype; // the surface type
    /* 0x38 */ tInstanceRecord* Inst;
};

#endif /* INTERSECT_INTERSECTINFO_H */
