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
    // Descriptive names. The first five stand before isSecond, so GCC keeps real calls to it there, as retail has (each file
    // that calls it has its own copy: 0x110838, 0x126908, 0x149EF8, 0x150A60); getOther behind it has it in line.
    cBroadPhasePair* getNext(cBroadPhaseBox* box) { return Next[isSecond(box)]; }         // the next pair in the box's list
    cBroadPhasePair* getPrevious(cBroadPhaseBox* box) { return Previous[isSecond(box)]; } // the one before it
    void setNext(cBroadPhaseBox* box, cBroadPhasePair* pair) { Next[isSecond(box)] = pair; }
    void setPrevious(cBroadPhaseBox* box, cBroadPhasePair* pair) { Previous[isSecond(box)] = pair; }
    int getOtherIndex(cBroadPhaseBox* box) { return !isSecond(box); }
    int isSecond(cBroadPhaseBox* box) { return Boxes[1] == box; }
    // The box that isn't this one.
    cBroadPhaseBox* getOther(cBroadPhaseBox* box) { return Boxes[!isSecond(box)]; }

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
    // Descriptive name: adds a pair to the box's list.
    void addPair(cBroadPhasePair* pair); // adds a pair at the end of its list
    // Descriptive name: takes a pair out of the box's list of pairs.
    void removePair(cBroadPhasePair* pair); // takes a pair out of its list
    // Points the six edges at the instance's bounding box min and max.
    // Descriptive name: sets the corners the box takes its six ends from.
    void setBounds(const t3vect* min, const t3vect* max);
    void setBounds(const t4vect* min, const t4vect* max); // the same (0x1507E8)
    // Descriptive name: sorts the box's pairs by the sort numbers of the other boxes' nodes.
    void sortPairs(); // sorts its pairs by the sort index of the other box's node

    void setOwner(cBxSortObjNode* node) { Owner = node; }

    void func_00123098(t4vect* box) { setBounds(box, box + 1); }

    /* 0x00 */ cBroadPhasePair* Pairs;
    /* 0x04 */ cBroadPhasePair* LastPair;
    /* 0x08 */ tBroadPhaseEdge Lower[3]; // x, y, z
    /* 0x44 */ tBroadPhaseEdge Upper[3];
    /* 0x80 */ int Index; // what the list returned when the box was added
    /* 0x84 */ cBxSortObjNode* Owner;
};

// The pairs, allocated as one block.
class tOverlapPool {
public:
    tOverlapPool(int count);
    ~tOverlapPool();
    // Descriptive name: takes a pair out of the pool.
    cBroadPhasePair* allocate();
    // Descriptive name: puts a pair back into the pool.
    void free(cBroadPhasePair* item);
    // Descriptive name: the pair with a number.
    cBroadPhasePair* getPair(int index);
    // Descriptive name: the number of a pair.
    int getIndex(cBroadPhasePair* item);

    /* 0x00 */ int Capacity;
    /* 0x04 */ int Used;
    /* 0x08 */ cBroadPhasePair* Items;
    /* 0x0C */ cBroadPhasePair* Free;
};

// The edges along one axis.
class tOverlapList {
public:
    // Descriptive name: adds an edge at the end of the list.
    void addLast(tBroadPhaseEdge* item); // adds one at the end
    // Descriptive name: takes an edge out of the list.
    void remove(tBroadPhaseEdge* item); // takes one out
    // Descriptive name: makes an edge and the one after it change places.
    void swapWithNext(tBroadPhaseEdge* item); // swaps one with the next

    /* 0x00 */ tBroadPhaseEdge* First;
    /* 0x04 */ tBroadPhaseEdge* Last;
};

// The free box indices.
class tOverlapIndexPool {
public:
    tOverlapIndexPool(int count);
    ~tOverlapIndexPool();
    // Descriptive name: takes a free box number.
    int allocate();
    // Descriptive name: gives a box number back.
    void free(int index);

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
    // Descriptive name: adds a box: gives it a number, enters its edges and finds what it overlaps.
    int addBox(cBroadPhaseBox* box);    // adds a node's box to the list (returns its index)
    // Descriptive name: takes out a box, with its edges and its pairs.
    void removeBox(cBroadPhaseBox* box);   // removes it
    // Descriptive name: takes a pair out of the active ones and frees it.
    void removePair(cBroadPhasePair* pair); // frees a pair
    // Descriptive name: takes a new pair and puts it at the end of the active ones.
    cBroadPhasePair* addPair();          // makes one, at the end of the active ones
    // Descriptive name: sorts the edges along all three axes.
    void sortEdges();                      // sorts all edges again
    // Descriptive name: moves a box's edges to their new places on all three axes.
    void updateBox(cBroadPhaseBox* box);   // sorts a box again after it moved
    // Descriptive name: sorts the edges along one axis.
    void sortAxis(int axis);
    // Descriptive name: moves a box's two edges to their new places on one axis.
    void updateBoxAxis(int axis, cBroadPhaseBox* box);
    // Descriptive name: notes that two boxes start or stop overlapping on an axis, and makes or removes their pair.
    void changeOverlap(int axis, tBroadPhaseEdge* edge); // an edge and its next one pass each other
    // Descriptive name: where the overlap of two boxes is in the table, the smaller number first.
    int getOverlapIndex(int first, int second);            // the place of two boxes in Overlaps, first < second
    // Descriptive name: the overlap of two boxes.
    tBoxOverlap* getOverlap(int a, int b);
    // Descriptive name: sorts the active pairs, and every box's own, by the sort numbers of their nodes.
    void sortPairs(); // sorts the pairs of every box, then the active ones

    /* 0x00 */ int Capacity;
    /* 0x04 */ tOverlapIndexPool Indices;
    /* 0x10 */ tOverlapPool Pool;
    /* 0x20 */ cBroadPhasePair* FirstActive;
    /* 0x24 */ cBroadPhasePair* LastActive;
    /* 0x28 */ tBoxOverlap* Overlaps;
    /* 0x2C */ tOverlapList Edges[3];
};

#endif /* OBJECT_BROADPHASEBOX_H */
