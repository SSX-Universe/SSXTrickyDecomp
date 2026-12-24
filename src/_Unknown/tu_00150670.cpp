#include "common.h"
#ifdef SKIP_ASM
#include "_Unknown/tu_00150670.h"
#include "ai/ai.h"
#include "input/padcache.h"
#include "object/broadphasebox.h"
#include "replay/replay.h"
#endif

INCLUDE_ASM("_Unknown/tu_00150670", __14cBroadPhaseBox);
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

INCLUDE_ASM("_Unknown/tu_00150670", addPair__14cBroadPhaseBoxP15cBroadPhasePair);
#ifdef SKIP_ASM
void cBroadPhaseBox::addPair(cBroadPhasePair* pair)
{
    int second = pair->Boxes[1] == this;
    pair->Previous[second] = LastPair;
    pair->Next[second] = 0;
    if (LastPair) {
        int last = LastPair->Boxes[1] == this;
        LastPair->Next[last] = pair;
    } else {
        Pairs = pair;
    }
    LastPair = pair;
}
#endif

INCLUDE_ASM("_Unknown/tu_00150670", removePair__14cBroadPhaseBoxP15cBroadPhasePair);
#ifdef SKIP_ASM
void cBroadPhaseBox::removePair(cBroadPhasePair* pair)
{
    const int second = pair->getIndex(this);
    if (pair->Previous[second]) {
        pair->Previous[second]->Next[pair->Previous[second]->getIndex(this)] = pair->Next[second];
    } else {
        Pairs = pair->Next[second];
    }
    if (pair->Next[second]) {
        pair->Next[second]->Previous[pair->Next[second]->getIndex(this)] = pair->Previous[second];
    } else {
        LastPair = pair->Previous[second];
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00150670", setBounds__14cBroadPhaseBoxPC6t4vectT1);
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

INCLUDE_ASM("_Unknown/tu_00150670", setBounds__14cBroadPhaseBoxPC6t3vectT1);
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

INCLUDE_ASM("_Unknown/tu_00150670", sortPairs__14cBroadPhaseBox);
#ifdef SKIP_ASM
void cBroadPhaseBox::sortPairs()
{
    if (LastPair) {
        cBroadPhasePair* before;
        for (cBroadPhasePair* pair = LastPair->Previous[LastPair->isSecond(this)]; pair; pair = before) {
            cBroadPhasePair* next = pair->Next[pair->isSecond(this)];
            before = pair->Previous[pair->isSecond(this)];
            cBroadPhasePair* previous = before;
            unsigned int key = pair->getOther(this)->Owner->getSortIndex();
            while (next && next->getOther(this)->Owner->getSortIndex() < key) {
                cBroadPhasePair* after = next->Next[next->isSecond(this)];
                if (previous) {
                    previous->Next[previous->isSecond(this)] = next;
                } else {
                    Pairs = next;
                }
                if (after) {
                    after->Previous[after->isSecond(this)] = pair;
                } else {
                    LastPair = pair;
                }
                pair->Next[pair->isSecond(this)] = after;
                pair->Previous[pair->isSecond(this)] = next;
                next->Next[next->isSecond(this)] = pair;
                next->Previous[next->isSecond(this)] = previous;
                previous = next;
                next = after;
            }
        }
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00150670", func_00150A60);

INCLUDE_ASM("_Unknown/tu_00150670", __14cUnknown150A70P10cPadDevice);
#ifdef SKIP_ASM
cUnknown150A70::cUnknown150A70(cPadDevice* pad)
{
    Pad = pad;
    Unknown4 = 0.0f;
}
#endif

INCLUDE_ASM("_Unknown/tu_00150670", addHit__14cUnknown150A70RC8t4VectorT1);
#ifdef SKIP_ASM
// A hit against a surface: the faster it is, the longer the small motor runs.
void cUnknown150A70::addHit(const t4Vector& velocity, const t4Vector& normal)
{
    float level = bracket(0.0f, velocity * normal * -1.3888888f, 2.0f);
    if (level > 0.3f && !(cAppMan::TheAppMan->Unknown730->Unknown40 && cAppMan::TheAppMan->Unknown730->Unknown40->isPlayback())) {
        Pad->setSmallMotor(1, static_cast<int>(bracket(0.02f, level * 1.6666666f, 0.1f) * 60.0f));
    }
    if (Unknown4 < level) {
        Unknown4 = level;
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00150670", addAmount__14cUnknown150A70f);
#ifdef SKIP_ASM
void cUnknown150A70::addAmount(float amount)
{
    if (amount > 0.5f && !(cAppMan::TheAppMan->Unknown730->Unknown40 && cAppMan::TheAppMan->Unknown730->Unknown40->isPlayback())) {
        Pad->setSmallMotor(1, static_cast<int>(bracket(0.02f, amount * 1.6666666f, 0.1f) * 60.0f));
    }
    Unknown4 = bracket(Unknown4, amount + 0.8f, 2.0f);
}
#endif

INCLUDE_ASM("_Unknown/tu_00150670", update__14cUnknown150A70);
#ifdef SKIP_ASM
void cUnknown150A70::update()
{
    if (Unknown4 > 0.0f && !(cAppMan::TheAppMan->Unknown730->Unknown40 && cAppMan::TheAppMan->Unknown730->Unknown40->isPlayback())) {
        Pad->setLargeMotor(2, Unknown4 > 1.0f ? 1.0f : Unknown4);
        Unknown4 = Unknown4 * 0.98333335f - 0.025f;
        if (Unknown4 <= 0.0f) {
            Pad->setLargeMotor(-1, 0.0f);
        }
    } else {
        Pad->setLargeMotor(-1, 0.0f);
    }
}
#endif
