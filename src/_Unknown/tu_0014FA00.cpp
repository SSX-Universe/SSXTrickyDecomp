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

INCLUDE_ASM("_Unknown/tu_0014FA00", func_0014FA70__12cAIUnknown30P14cBroadPhaseBox);
#ifdef SKIP_ASM
int cAIUnknown30::func_0014FA70(cBroadPhaseBox* box)
{
    for (int i = 0; i < 3; i++) { // retail has this empty loop too
    }
    int index = Indices.func_0014F920();
    box->Index = index;
    for (int i = 0; i < 3; i++) {
        Edges[i].func_0014F780(&box->Lower[i]);
        Edges[i].func_0014F780(&box->Upper[i]);
    }
    func_0014FE68(box);
    return index;
}
#endif

INCLUDE_ASM("_Unknown/tu_0014FA00", func_0014FB38__12cAIUnknown30P14cBroadPhaseBox);
#ifdef SKIP_ASM
void cAIUnknown30::func_0014FB38(cBroadPhaseBox* box)
{
    int index = box->Index;
    int place = index - 1;
    int step = Capacity - 2;
    for (int i = 0; i < index; i++) {
        if (Overlaps[place].Axes == 7) {
            cBroadPhasePair* pair = Pool.func_0014F760(Overlaps[place].Pair);
            pair->getOther(box)->func_00150740(pair);
            func_0014FD80(Pool.func_0014F760(Overlaps[place].Pair));
        }
        Overlaps[place].Axes = 0;
        place += step;
        step--;
    }
    for (int i = index + 1; i < Capacity; i++) {
        place++;
        if (Overlaps[place].Axes == 7) {
            cBroadPhasePair* pair = Pool.func_0014F760(Overlaps[place].Pair);
            pair->getOther(box)->func_00150740(pair);
            func_0014FD80(Pool.func_0014F760(Overlaps[place].Pair));
        }
        Overlaps[place].Axes = 0;
    }
    for (int i = 0; i < 3; i++) {
        Edges[i].func_0014F7A8(&box->Lower[i]);
        Edges[i].func_0014F7A8(&box->Upper[i]);
    }
    Indices.func_0014F940(index);
}
#endif

INCLUDE_ASM("_Unknown/tu_0014FA00", func_0014FD80__12cAIUnknown30P15cBroadPhasePair);
#ifdef SKIP_ASM
void cAIUnknown30::func_0014FD80(cBroadPhasePair* pair)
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
    Pool.func_0014F740(pair);
}
#endif

INCLUDE_ASM("_Unknown/tu_0014FA00", func_0014FDB8__12cAIUnknown30);
#ifdef SKIP_ASM
cBroadPhasePair* cAIUnknown30::func_0014FDB8()
{
    cBroadPhasePair* pair = Pool.func_0014F720();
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

INCLUDE_ASM("_Unknown/tu_0014FA00", func_0014FE18__12cAIUnknown30);
#ifdef SKIP_ASM
void cAIUnknown30::func_0014FE18()
{
    for (int i = 0; i < 3; i++) {
        func_0014FEC8(i);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_0014FA00", func_0014FE68__12cAIUnknown30P14cBroadPhaseBox);
#ifdef SKIP_ASM
void cAIUnknown30::func_0014FE68(cBroadPhaseBox* box)
{
    for (int i = 0; i < 3; i++) {
        func_0014FFC8(i, box);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_0014FA00", func_0014FEC8__12cAIUnknown30i);
#ifdef SKIP_ASM
// Sorts the edges along an axis: an insertion sort from the back.
void cAIUnknown30::func_0014FEC8(int axis)
{
    if (Edges[axis].Last) {
        tBroadPhaseEdge* previous;
        for (tBroadPhaseEdge* edge = Edges[axis].Last->Previous; edge; edge = previous) {
            previous = edge->Previous;
            while (edge->Next && *edge->Coord > *edge->Next->Coord) {
                if (edge->IsLower != edge->Next->IsLower) {
                    func_00150248(axis, edge);
                }
                Edges[axis].func_0014F7E0(edge);
            }
        }
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_0014FA00", func_0014FFC8__12cAIUnknown30iP14cBroadPhaseBox);
#ifdef SKIP_ASM
// Moves the two edges of a box on an axis to their new places: first those that make it larger, then those that make
// it smaller.
void cAIUnknown30::func_0014FFC8(int axis, cBroadPhaseBox* box)
{
    tBroadPhaseEdge* upper = &box->Upper[axis];
    tBroadPhaseEdge* lower = &box->Lower[axis];
    while (upper->Next && *upper->Coord > *upper->Next->Coord) {
        if (upper->IsLower != upper->Next->IsLower) {
            func_00150248(axis, upper);
        }
        Edges[axis].func_0014F7E0(upper);
    }
    while (lower->Previous && *lower->Coord < *lower->Previous->Coord) {
        if (lower->IsLower != lower->Previous->IsLower) {
            func_00150248(axis, lower->Previous);
        }
        Edges[axis].func_0014F7E0(lower->Previous);
    }
    while (upper->Previous && *upper->Coord < *upper->Previous->Coord) {
        if (upper->IsLower != upper->Previous->IsLower) {
            func_00150248(axis, upper->Previous);
        }
        Edges[axis].func_0014F7E0(upper->Previous);
    }
    while (lower->Next && *lower->Coord > *lower->Next->Coord) {
        if (lower->IsLower != lower->Next->IsLower) {
            func_00150248(axis, lower);
        }
        Edges[axis].func_0014F7E0(lower);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_0014FA00", func_00150248__12cAIUnknown30iP15tBroadPhaseEdge);
#ifdef SKIP_ASM
void cAIUnknown30::func_00150248(int axis, tBroadPhaseEdge* edge)
{
    tBoxOverlap* overlap = func_001503E0(edge->Box->Index, edge->Next->Box->Index);
    bool overlapped = overlap->Axes == 7;
    overlap->Axes ^= 1 << axis;
    if (overlapped) {
        cBroadPhasePair* pair = Pool.func_0014F760(overlap->Pair);
        pair->Boxes[0]->func_00150740(pair);
        pair->Boxes[1]->func_00150740(pair);
        func_0014FD80(pair);
    } else if (overlap->Axes == 7) {
        cBroadPhasePair* pair = func_0014FDB8();
        overlap->Pair = Pool.func_0014F770(pair);
        pair->Boxes[0] = edge->Box;
        pair->Boxes[1] = edge->Next->Box;
        edge->Box->func_001506D8(pair);
        edge->Next->Box->func_001506D8(pair);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_0014FA00", func_001503B0__12cAIUnknown30ii);
#ifdef SKIP_ASM
int cAIUnknown30::func_001503B0(int first, int second)
{
    return (Capacity - 1) * first - (first * first + first) / 2 + second - 1;
}
#endif

INCLUDE_ASM("_Unknown/tu_0014FA00", func_001503E0__12cAIUnknown30ii);
#ifdef SKIP_ASM
tBoxOverlap* cAIUnknown30::func_001503E0(int a, int b)
{
    return Overlaps + (a < b ? func_001503B0(a, b) : func_001503B0(b, a));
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

INCLUDE_ASM("_Unknown/tu_0014FA00", func_00150428__12cAIUnknown30);
#ifdef SKIP_ASM
void cAIUnknown30::func_00150428()
{
    for (tBroadPhaseEdge* edge = Edges[0].First; edge; edge = edge->Next) {
        if (edge->IsLower) {
            edge->Box->func_00150848();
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
