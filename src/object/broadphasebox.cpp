#include "common.h"
#ifdef SKIP_ASM
#include "bx/bxobjnode.h"
#include "object/broadphasebox.h"
#endif

INCLUDE_ASM("object/broadphasebox", __14cBroadPhaseBox);
#ifdef SKIP_ASM
cBroadPhaseBox::cBroadPhaseBox()
{
    LastPair = 0;
    Pairs = 0;
    for (int i = 0; i < 3; i++) {
        Lower[i].Box = this;
        Upper[i].Box = this;
        Lower[i].IsLower = 1;
        Upper[i].IsLower = 0;
        Lower[i].Coord = 0;
        Upper[i].Coord = 0;
    }
}
#endif

INCLUDE_ASM("object/broadphasebox", addPair__14cBroadPhaseBoxP15cBroadPhasePair);
#ifdef SKIP_ASM
void cBroadPhaseBox::addPair(cBroadPhasePair* pair)
{
    int second = pair->Boxes[1] == this;
    pair->Previous[second] = LastPair;
    pair->Next[second] = 0;
    if (LastPair) {
        int secondInLast = LastPair->Boxes[1] == this;
        LastPair->Next[secondInLast] = pair;
    } else {
        Pairs = pair;
    }
    LastPair = pair;
}
#endif

INCLUDE_ASM("object/broadphasebox", removePair__14cBroadPhaseBoxP15cBroadPhasePair);
#ifdef SKIP_ASM
void cBroadPhaseBox::removePair(cBroadPhasePair* pair)
{
    const int second = pair->isSecond(this);
    if (pair->Previous[second]) {
        pair->Previous[second]->Next[pair->Previous[second]->isSecond(this)] = pair->Next[second];
    } else {
        Pairs = pair->Next[second];
    }
    if (pair->Next[second]) {
        pair->Next[second]->Previous[pair->Next[second]->isSecond(this)] = pair->Previous[second];
    } else {
        LastPair = pair->Previous[second];
    }
}
#endif

INCLUDE_ASM("object/broadphasebox", setBounds__14cBroadPhaseBoxPC6t4vectT1);
#ifdef SKIP_ASM
void cBroadPhaseBox::setBounds(const t4vect* min, const t4vect* max)
{
    Lower[0].Coord = &min->Vector.X;
    Upper[0].Coord = &max->Vector.X;
    Lower[1].Coord = &min->Vector.Y;
    Upper[1].Coord = &max->Vector.Y;
    Lower[2].Coord = &min->Vector.Z;
    Upper[2].Coord = &max->Vector.Z;
}
#endif

INCLUDE_ASM("object/broadphasebox", setBounds__14cBroadPhaseBoxPC6t3vectT1);
#ifdef SKIP_ASM
void cBroadPhaseBox::setBounds(const t3vect* min, const t3vect* max)
{
    Lower[0].Coord = &min->Vector.X;
    Upper[0].Coord = &max->Vector.X;
    Lower[1].Coord = &min->Vector.Y;
    Upper[1].Coord = &max->Vector.Y;
    Lower[2].Coord = &min->Vector.Z;
    Upper[2].Coord = &max->Vector.Z;
}
#endif

INCLUDE_ASM("object/broadphasebox", sortPairs__14cBroadPhaseBox);
#ifdef SKIP_ASM
void cBroadPhaseBox::sortPairs()
{
    if (LastPair) {
        cBroadPhasePair* before;
        for (cBroadPhasePair* pair = LastPair->getPrevious(this); pair; pair = before) {
            cBroadPhasePair* next = pair->getNext(this);
            before = pair->getPrevious(this);
            cBroadPhasePair* previous = before;
            unsigned int key = pair->getOther(this)->Owner->getSortIndex();
            while (next && next->getOther(this)->Owner->getSortIndex() < key) {
                cBroadPhasePair* after = next->getNext(this);
                if (previous) {
                    previous->setNext(this, next);
                } else {
                    Pairs = next;
                }
                if (after) {
                    after->setPrevious(this, pair);
                } else {
                    LastPair = pair;
                }
                pair->setNext(this, after);
                pair->setPrevious(this, next);
                next->setNext(this, pair);
                next->setPrevious(this, previous);
                previous = next;
                next = after;
            }
        }
    }
}
#endif

INCLUDE_ASM("object/broadphasebox", func_00150A60);
