#ifndef OBJECT_BROADPHASEBOX_H
#define OBJECT_BROADPHASEBOX_H

#include "common.h"
#include "math/vector.h"
#include "object/broadphasepair.h"
#include "object/rigidbody.h"

class cBxSortObjNode;

// Descriptive names. The game's OverlapMan finds which of the script's objects and the riders
// may touch each other: it keeps the edges of all boxes sorted along each axis. Two edges that pass each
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

// A box a node keeps in the game's broad phase list; a rider has one too. Size 0x88.
class cBroadPhaseBox {
public:
    cBroadPhaseBox();
    // Descriptive name: adds a pair to the box's list.
    void addPair(cBroadPhasePair* pair);
    // Descriptive name: takes a pair out of the box's list of pairs.
    void removePair(cBroadPhasePair* pair);
    // Descriptive name: sets the corners that the box takes its six edges from.
    void setBounds(const t3vect* min, const t3vect* max);
    void setBounds(const t4vect* min, const t4vect* max);
    // Descriptive name: sorts the box's pairs by the sort numbers of the other boxes' nodes.
    void sortPairs();

    void setOwner(cBxSortObjNode* node) { Owner = node; }

    // Descriptive name: the same, for two corners one after the other.
    void setBox(t4vect* box) { setBounds(box, box + 1); }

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
    void addLast(tBroadPhaseEdge* item);
    // Descriptive name: takes an edge out of the list.
    void remove(tBroadPhaseEdge* item);
    // Descriptive name: makes an edge and the one after it change places.
    void swapWithNext(tBroadPhaseEdge* item);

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

// Descriptive names: the bits of tBoxOverlap::Axes when two boxes overlap on every axis, and how many boxes there can be.
enum { OVERLAP_ALL_AXES = 7, MAX_BROAD_PHASE_BOXES = 256 };

// How two boxes overlap.
struct tBoxOverlap {
    unsigned int Axes : 3;  // one bit for each axis they overlap on
    unsigned int Pair : 13; // their pair's index in the pool when they overlap on all three
};

// The broad phase of up to MAX_BROAD_PHASE_BOXES boxes.
class cOverlapMan {
public:
    cOverlapMan();
    ~cOverlapMan();
    // Descriptive name: adds a box: gives it a number, enters its edges and finds what it overlaps.
    int addBox(cBroadPhaseBox* box);
    // Descriptive name: takes out a box, with its edges and its pairs.
    void removeBox(cBroadPhaseBox* box);
    // Descriptive name: takes a pair out of the active ones and frees it.
    void removePair(cBroadPhasePair* pair);
    // Descriptive name: takes a new pair and puts it at the end of the active ones.
    cBroadPhasePair* addPair();
    // Descriptive name: sorts the edges along all three axes.
    void sortEdges();
    // Descriptive name: moves a box's edges to their new places on all three axes.
    void updateBox(cBroadPhaseBox* box);
    // Descriptive name: sorts the edges along one axis.
    void sortAxis(int axis);
    // Descriptive name: moves a box's two edges to their new places on one axis.
    void updateBoxAxis(int axis, cBroadPhaseBox* box);
    // Descriptive name: notes that two boxes start or stop overlapping on an axis, and makes or removes their pair.
    void changeOverlap(int axis, tBroadPhaseEdge* edge);
    // Descriptive name: where the overlap of two boxes is in the table, the smaller number first.
    int getOverlapIndex(int first, int second);
    // Descriptive name: the overlap of two boxes.
    tBoxOverlap* getOverlap(int a, int b);
    // Descriptive name: sorts the active pairs, and every box's own, by the sort numbers of their nodes.
    void sortPairs();

    /* 0x00 */ int Capacity;
    /* 0x04 */ tOverlapIndexPool Indices;
    /* 0x10 */ tOverlapPool Pool;
    /* 0x20 */ cBroadPhasePair* FirstActive;
    /* 0x24 */ cBroadPhasePair* LastActive;
    /* 0x28 */ tBoxOverlap* Overlaps;
    /* 0x2C */ tOverlapList Edges[3];
};

#endif /* OBJECT_BROADPHASEBOX_H */
