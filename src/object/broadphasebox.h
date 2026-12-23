#ifndef OBJECT_BROADPHASEBOX_H
#define OBJECT_BROADPHASEBOX_H

#include "common.h"
#include "math/vector.h"

class cBxSortObjNode;

// descriptive names (the real ones aren't known; the SSX 3 decomp has no equivalent, it keeps its objects in a
// nash octree instead): the object at 0x30 of the game (cAIUnknown30) keeps a sorted list of box edges per axis,
// as a broad phase for the nodes of object/railmannode. Each node embeds one box: three lower and three upper
// edges that point at an instance's bounding box floats.

// One edge of a box on one axis. Size 0x14.
struct tBroadPhaseEdge {
    /* 0x00 */ class cBroadPhaseBox* Box; // the box it belongs to
    /* 0x04 */ const float* Coord;        // the instance's bound it follows
    /* 0x08 */ int IsLower;               // 1 for a lower bound, 0 for an upper one
    /* 0x0C */ int Unknown0C;
    /* 0x10 */ int Unknown10;
};

// Two boxes that overlap (descriptive name). Each box has a list of the pairs it is in.
class cBroadPhasePair {
public:
    int func_00110838(cBroadPhaseBox* box); // 1 if the box is the second one

    /* 0x00 */ cBroadPhaseBox* Boxes[2];
    /* 0x08 */ cBroadPhasePair* Next[2]; // the next pair in each box's list
};

// A box a node keeps in the game's broad phase list (descriptive name); a rider has one too. Size 0x88.
class cBroadPhaseBox {
public:
    cBroadPhaseBox();
    // Points the six edges at the instance's bounding box min and max (descriptive name).
    void func_00150818(const t3vect* min, const t3vect* max);
    void func_00123098(t4vect* box); // in ai/boarder

    void setOwner(cBxSortObjNode* node) { Owner = node; }

    /* 0x00 */ cBroadPhasePair* Pairs;
    /* 0x04 */ int Unknown04;
    /* 0x08 */ tBroadPhaseEdge Lower[3]; // x, y, z
    /* 0x44 */ tBroadPhaseEdge Upper[3];
    /* 0x80 */ int Index; // what the list returned when the box was added
    /* 0x84 */ cBxSortObjNode* Owner;
};

#endif /* OBJECT_BROADPHASEBOX_H */
