#ifndef OBJECT_BROADPHASEBOX_H
#define OBJECT_BROADPHASEBOX_H

#include "common.h"
#include "math/vector.h"

class cBxSortObjNode;

// Descriptive names (the real ones aren't known; the SSX 3 decomp has no equivalent, it keeps its objects in a nash
// octree instead). The object at 0x30 of the game (cAIUnknown30) is a sweep and prune broad phase for the nodes of
// object/railmannode and the riders: it keeps the edges of all boxes sorted along each axis. Two edges that pass each
// other flip the axis's bit of their pair of boxes; boxes that overlap on all three axes get a pair in both boxes'
// lists.
class cBroadPhaseBox;

// One edge of a box on one axis. Size 0x14.
struct tBroadPhaseEdge {
    /* 0x00 */ cBroadPhaseBox* Box;   // the box it belongs to
    /* 0x04 */ const float* Coord;    // the instance's bound it follows
    /* 0x08 */ int IsLower;           // 1 for a lower bound, 0 for an upper one
    /* 0x0C */ tBroadPhaseEdge* Next; // the next one along the axis
    /* 0x10 */ tBroadPhaseEdge* Previous;
};

// Two boxes that overlap. Each box has a list of the pairs it is in. Size 0x20.
class cBroadPhasePair {
public:
    int func_00110838(cBroadPhaseBox* box); // 1 if the box is the second one
    int getIndex(cBroadPhaseBox* box) { return Boxes[1] == box; }
    // The box that isn't this one.
    cBroadPhaseBox* getOther(cBroadPhaseBox* box) { return Boxes[!getIndex(box)]; }

    /* 0x00 */ cBroadPhaseBox* Boxes[2];
    /* 0x08 */ cBroadPhasePair* Next[2]; // the next pair in each box's list
    /* 0x10 */ cBroadPhasePair* Previous[2];
    /* 0x18 */ cBroadPhasePair* NextActive; // in the broad phase's own list, or the next free one of the pool
    /* 0x1C */ cBroadPhasePair* PreviousActive;
};

// A box a node keeps in the game's broad phase list; a rider has one too. Size 0x88.
class cBroadPhaseBox {
public:
    cBroadPhaseBox();
    void func_001506D8(cBroadPhasePair* pair); // adds a pair at the end of its list
    void func_00150740(cBroadPhasePair* pair); // takes a pair out of its list
    // Points the six edges at the instance's bounding box min and max.
    void func_00150818(const t3vect* min, const t3vect* max);
    void func_00123098(t4vect* box); // in ai/boarder
    void func_00150848(); // sorts its pairs by the sort index of the other box's node

    void setOwner(cBxSortObjNode* node) { Owner = node; }

    /* 0x00 */ cBroadPhasePair* Pairs;
    /* 0x04 */ cBroadPhasePair* LastPair;
    /* 0x08 */ tBroadPhaseEdge Lower[3]; // x, y, z
    /* 0x44 */ tBroadPhaseEdge Upper[3];
    /* 0x80 */ int Index; // what the list returned when the box was added
    /* 0x84 */ cBxSortObjNode* Owner;
};

void func_001507E8(void* object, t4vect* first, t4vect* second);

// The pairs, allocated as one block.
class tOverlapPool {
public:
    tOverlapPool(int count);
    ~tOverlapPool();
    cBroadPhasePair* func_0014F720();
    void func_0014F740(cBroadPhasePair* item);
    cBroadPhasePair* func_0014F760(int index);
    int func_0014F770(cBroadPhasePair* item);

    /* 0x00 */ int Capacity;
    /* 0x04 */ int Used;
    /* 0x08 */ cBroadPhasePair* Items;
    /* 0x0C */ cBroadPhasePair* Free;
};

// The edges along one axis.
class tOverlapList {
public:
    void func_0014F780(tBroadPhaseEdge* item); // adds one at the end
    void func_0014F7A8(tBroadPhaseEdge* item); // takes one out
    void func_0014F7E0(tBroadPhaseEdge* item); // swaps one with the next

    /* 0x00 */ tBroadPhaseEdge* First;
    /* 0x04 */ tBroadPhaseEdge* Last;
};

// The free box indices.
class tOverlapIndexPool {
public:
    tOverlapIndexPool(int count);
    ~tOverlapIndexPool();
    int func_0014F920();
    void func_0014F940(int index);

    /* 0x00 */ int Capacity;
    /* 0x04 */ int Used;
    /* 0x08 */ int* Indices;
};

// How two boxes overlap.
struct tBoxOverlap {
    unsigned int Axes : 3;  // one bit for each axis they overlap on
    unsigned int Pair : 13; // their pair's index in the pool when they overlap on all three
};

// What the game keeps at 0x30 (unnamed): the broad phase of up to 256 boxes.
class cAIUnknown30 {
public:
    cAIUnknown30();
    ~cAIUnknown30();
    int func_0014FA70(cBroadPhaseBox* box);    // adds a node's box to the list (returns its index)
    void func_0014FB38(cBroadPhaseBox* box);   // removes it
    void func_0014FD80(cBroadPhasePair* pair); // frees a pair
    cBroadPhasePair* func_0014FDB8();          // makes one, at the end of the active ones
    void func_0014FE18();                      // sorts all edges again
    void func_0014FE68(cBroadPhaseBox* box);   // sorts a box again after it moved
    void func_0014FEC8(int axis);
    void func_0014FFC8(int axis, cBroadPhaseBox* box);
    void func_00150248(int axis, tBroadPhaseEdge* edge); // an edge and its next one pass each other
    int func_001503B0(int first, int second);            // the place of two boxes in Overlaps, first < second
    tBoxOverlap* func_001503E0(int a, int b);
    void func_00150428(); // sorts the pairs of every box, then the active ones

    /* 0x00 */ int Capacity;
    /* 0x04 */ tOverlapIndexPool Indices;
    /* 0x10 */ tOverlapPool Pool;
    /* 0x20 */ cBroadPhasePair* FirstActive;
    /* 0x24 */ cBroadPhasePair* LastActive;
    /* 0x28 */ tBoxOverlap* Overlaps;
    /* 0x2C */ tOverlapList Edges[3];
};

#endif /* OBJECT_BROADPHASEBOX_H */
