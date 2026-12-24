#ifndef INTERSECT_INTERSECTINFO_H
#define INTERSECT_INTERSECTINFO_H

#include "common.h"
#include "math/vector.h"

struct tInstanceRecord;
class bxSphereTree;

// A hit of something that moves: where, which way and how fast it went, and the direction it is pushed back in.
struct tCollideInfo {
    /* 0x00 */ t4Vector Pos;
    /* 0x10 */ t4Vector Direct;
    /* 0x20 */ t4Vector Reflect;
    /* 0x30 */ float Vel;
};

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

#endif /* INTERSECT_INTERSECTINFO_H */
