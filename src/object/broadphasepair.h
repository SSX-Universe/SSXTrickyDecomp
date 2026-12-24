// Descriptive file name (the real one isn't known).
#ifndef OBJECT_BROADPHASEPAIR_H
#define OBJECT_BROADPHASEPAIR_H

#include "common.h"
#include "math/quat.h"

class cBroadPhaseBox;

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

#endif /* OBJECT_BROADPHASEPAIR_H */
