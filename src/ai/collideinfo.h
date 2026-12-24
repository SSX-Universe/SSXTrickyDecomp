// Descriptive file name.
#ifndef AI_COLLIDEINFO_H
#define AI_COLLIDEINFO_H

#include "math/vector.h"

// A hit of a rider: on another rider, an instance, a node or the ground (SSX 3's struct, with the PSP names).
struct tCollideInfo {
    /* 0x00 */ t4Vector Pos;
    /* 0x10 */ t4Vector Direct; // the way the rider moves
    /* 0x20 */ t4Vector Reflect; // the normal of what is hit
    /* 0x30 */ float Vel;
};

#endif /* AI_COLLIDEINFO_H */
