#include "common.h"
#ifdef SKIP_ASM
#include "gamevecdelete.h"
#endif
#ifdef SKIP_ASM
#include "bx/bxobjnode.h"
#include "object/broadphasebox.h"
#endif

INCLUDE_ASM("_Unknown/tu_0014FA00", _$_12cAIUnknown30);
#ifdef SKIP_ASM
cAIUnknown30::~cAIUnknown30()
{
    if (Overlaps) {
        delete[] Overlaps;
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_0014FA00", addBox__12cAIUnknown30P14cBroadPhaseBox);
#ifdef SKIP_ASM
int cAIUnknown30::addBox(cBroadPhaseBox* box)
{
    for (int i = 0; i < 3; i++) { // retail has this empty loop too
    }
    int index = Indices.allocate();
    box->Index = index;
    for (int i = 0; i < 3; i++) {
        Edges[i].addLast(&box->Lower[i]);
        Edges[i].addLast(&box->Upper[i]);
    }
    updateBox(box);
    return index;
}
#endif

INCLUDE_ASM("_Unknown/tu_0014FA00", removeBox__12cAIUnknown30P14cBroadPhaseBox);
#ifdef SKIP_ASM
void cAIUnknown30::removeBox(cBroadPhaseBox* box)
{
    int index = box->Index;
    int place = index - 1;
    int step = Capacity - 2;
    for (int i = 0; i < index; i++) {
        if (Overlaps[place].Axes == 7) {
            cBroadPhasePair* pair = Pool.getPair(Overlaps[place].Pair);
            pair->getOther(box)->removePair(pair);
            removePair(Pool.getPair(Overlaps[place].Pair));
        }
        Overlaps[place].Axes = 0;
        place += step;
        step--;
    }
    for (int i = index + 1; i < Capacity; i++) {
        place++;
        if (Overlaps[place].Axes == 7) {
            cBroadPhasePair* pair = Pool.getPair(Overlaps[place].Pair);
            pair->getOther(box)->removePair(pair);
            removePair(Pool.getPair(Overlaps[place].Pair));
        }
        Overlaps[place].Axes = 0;
    }
    for (int i = 0; i < 3; i++) {
        Edges[i].remove(&box->Lower[i]);
        Edges[i].remove(&box->Upper[i]);
    }
    Indices.free(index);
}
#endif

INCLUDE_ASM("_Unknown/tu_0014FA00", removePair__12cAIUnknown30P15cBroadPhasePair);
#ifdef SKIP_ASM
void cAIUnknown30::removePair(cBroadPhasePair* pair)
{
    if (!pair->NextActive) {
        LastActive = pair->PreviousActive;
    } else {
        pair->NextActive->PreviousActive = pair->PreviousActive;
    }
    if (!pair->PreviousActive) {
        FirstActive = pair->NextActive;
    } else {
        pair->PreviousActive->NextActive = pair->NextActive;
    }
    Pool.free(pair);
}
#endif

INCLUDE_ASM("_Unknown/tu_0014FA00", addPair__12cAIUnknown30);
#ifdef SKIP_ASM
cBroadPhasePair* cAIUnknown30::addPair()
{
    cBroadPhasePair* pair = Pool.allocate();
    if (!LastActive) {
        FirstActive = pair;
        LastActive = pair;
        pair->PreviousActive = 0;
        pair->NextActive = 0;
    } else {
        LastActive->NextActive = pair;
        pair->NextActive = 0;
        pair->PreviousActive = LastActive;
        LastActive = pair;
    }
    return pair;
}
#endif

INCLUDE_ASM("_Unknown/tu_0014FA00", sortEdges__12cAIUnknown30);
#ifdef SKIP_ASM
void cAIUnknown30::sortEdges()
{
    for (int i = 0; i < 3; i++) {
        sortAxis(i);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_0014FA00", updateBox__12cAIUnknown30P14cBroadPhaseBox);
#ifdef SKIP_ASM
void cAIUnknown30::updateBox(cBroadPhaseBox* box)
{
    for (int i = 0; i < 3; i++) {
        updateBoxAxis(i, box);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_0014FA00", sortAxis__12cAIUnknown30i);
#ifdef SKIP_ASM
// Sorts the edges along an axis: an insertion sort from the back.
void cAIUnknown30::sortAxis(int axis)
{
    if (Edges[axis].Last) {
        tBroadPhaseEdge* previous;
        for (tBroadPhaseEdge* edge = Edges[axis].Last->Previous; edge; edge = previous) {
            previous = edge->Previous;
            while (edge->Next && *edge->Coord > *edge->Next->Coord) {
                if (edge->IsLower != edge->Next->IsLower) {
                    changeOverlap(axis, edge);
                }
                Edges[axis].swapWithNext(edge);
            }
        }
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_0014FA00", updateBoxAxis__12cAIUnknown30iP14cBroadPhaseBox);
#ifdef SKIP_ASM
// Moves the two edges of a box on an axis to their new places: first those that make it larger, then those that make
// it smaller.
void cAIUnknown30::updateBoxAxis(int axis, cBroadPhaseBox* box)
{
    tBroadPhaseEdge* upper = &box->Upper[axis];
    tBroadPhaseEdge* lower = &box->Lower[axis];
    while (upper->Next && *upper->Coord > *upper->Next->Coord) {
        if (upper->IsLower != upper->Next->IsLower) {
            changeOverlap(axis, upper);
        }
        Edges[axis].swapWithNext(upper);
    }
    while (lower->Previous && *lower->Coord < *lower->Previous->Coord) {
        if (lower->IsLower != lower->Previous->IsLower) {
            changeOverlap(axis, lower->Previous);
        }
        Edges[axis].swapWithNext(lower->Previous);
    }
    while (upper->Previous && *upper->Coord < *upper->Previous->Coord) {
        if (upper->IsLower != upper->Previous->IsLower) {
            changeOverlap(axis, upper->Previous);
        }
        Edges[axis].swapWithNext(upper->Previous);
    }
    while (lower->Next && *lower->Coord > *lower->Next->Coord) {
        if (lower->IsLower != lower->Next->IsLower) {
            changeOverlap(axis, lower);
        }
        Edges[axis].swapWithNext(lower);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_0014FA00", changeOverlap__12cAIUnknown30iP15tBroadPhaseEdge);
#ifdef SKIP_ASM
void cAIUnknown30::changeOverlap(int axis, tBroadPhaseEdge* edge)
{
    tBoxOverlap* overlap = getOverlap(edge->Box->Index, edge->Next->Box->Index);
    bool overlapped = overlap->Axes == 7;
    overlap->Axes ^= 1 << axis;
    if (overlapped) {
        cBroadPhasePair* pair = Pool.getPair(overlap->Pair);
        pair->Boxes[0]->removePair(pair);
        pair->Boxes[1]->removePair(pair);
        removePair(pair);
    } else if (overlap->Axes == 7) {
        cBroadPhasePair* pair = addPair();
        overlap->Pair = Pool.getIndex(pair);
        pair->Boxes[0] = edge->Box;
        pair->Boxes[1] = edge->Next->Box;
        edge->Box->addPair(pair);
        edge->Next->Box->addPair(pair);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_0014FA00", getOverlapIndex__12cAIUnknown30ii);
#ifdef SKIP_ASM
int cAIUnknown30::getOverlapIndex(int first, int second)
{
    return (Capacity - 1) * first - (first * first + first) / 2 + second - 1;
}
#endif

INCLUDE_ASM("_Unknown/tu_0014FA00", getOverlap__12cAIUnknown30ii);
#ifdef SKIP_ASM
tBoxOverlap* cAIUnknown30::getOverlap(int a, int b)
{
    return Overlaps + (a < b ? getOverlapIndex(a, b) : getOverlapIndex(b, a));
}
#endif

#ifdef SKIP_ASM
// Descriptive name: a pair's place in the order, the smaller sort index of its two nodes first.
static inline unsigned long getPairKey(cBroadPhasePair* pair)
{
    unsigned int first = pair->Boxes[0]->Owner->getSortIndex();
    unsigned int second = pair->Boxes[1]->Owner->getSortIndex();
    return first < second ? (static_cast<unsigned long>(first) << 32) + second
                          : (static_cast<unsigned long>(second) << 32) + first;
}
#endif

INCLUDE_ASM("_Unknown/tu_0014FA00", sortPairs__12cAIUnknown30);
#ifdef SKIP_ASM
void cAIUnknown30::sortPairs()
{
    for (tBroadPhaseEdge* edge = Edges[0].First; edge; edge = edge->Next) {
        if (edge->IsLower) {
            edge->Box->sortPairs();
        }
    }
    if (LastActive) {
        cBroadPhasePair* before;
        for (cBroadPhasePair* pair = LastActive->PreviousActive; pair; pair = before) {
            before = pair->PreviousActive;
            cBroadPhasePair* next = pair->NextActive;
            cBroadPhasePair* previous = before;
            unsigned long key = getPairKey(pair);
            while (next && getPairKey(next) < key) {
                cBroadPhasePair* after = next->NextActive;
                if (previous) {
                    previous->NextActive = next;
                } else {
                    FirstActive = next;
                }
                if (after) {
                    after->PreviousActive = pair;
                } else {
                    LastActive = pair;
                }
                pair->PreviousActive = next;
                pair->NextActive = after;
                next->PreviousActive = previous;
                next->NextActive = pair;
                previous = next;
                next = after;
            }
        }
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_0014FA00", func_001505F0);

INCLUDE_ASM("_Unknown/tu_0014FA00", func_00150630);
