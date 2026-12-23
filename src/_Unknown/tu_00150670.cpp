#include "common.h"
#ifdef SKIP_ASM
#include "_Unknown/tu_00150670.h"
#include "ai/ai.h"
#include "input/padcache.h"
#include "object/broadphasebox.h"
#include "replay/replay.h"

// SSX 3's name: clamps x to [lo, hi].
static inline float bracket(float lo, float x, float hi)
{
    return x < lo ? lo : hi < x ? hi : x;
}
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

INCLUDE_ASM("_Unknown/tu_00150670", func_001506D8__14cBroadPhaseBoxP15cBroadPhasePair);
#ifdef SKIP_ASM
void cBroadPhaseBox::func_001506D8(cBroadPhasePair* pair)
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

INCLUDE_ASM("_Unknown/tu_00150670", func_00150740__14cBroadPhaseBoxP15cBroadPhasePair);
#ifdef SKIP_ASM
void cBroadPhaseBox::func_00150740(cBroadPhasePair* pair)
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

INCLUDE_ASM("_Unknown/tu_00150670", func_001507E8__FPvP6t4vectT1);

INCLUDE_ASM("_Unknown/tu_00150670", func_00150818__14cBroadPhaseBoxPC6t3vectT1);
#ifdef SKIP_ASM
void cBroadPhaseBox::func_00150818(const t3vect* min, const t3vect* max)
{
    Lower[0].Coord = &min->Vector.X;
    Upper[0].Coord = &max->Vector.X;
    Lower[1].Coord = &min->Vector.Y;
    Upper[1].Coord = &max->Vector.Y;
    Lower[2].Coord = &min->Vector.Z;
    Upper[2].Coord = &max->Vector.Z;
}
#endif

INCLUDE_ASM("_Unknown/tu_00150670", func_00150848__14cBroadPhaseBox);
#ifdef SKIP_ASM
void cBroadPhaseBox::func_00150848()
{
    if (LastPair) {
        cBroadPhasePair* before;
        for (cBroadPhasePair* pair = LastPair->Previous[LastPair->func_00110838(this)]; pair; pair = before) {
            cBroadPhasePair* next = pair->Next[pair->func_00110838(this)];
            before = pair->Previous[pair->func_00110838(this)];
            cBroadPhasePair* previous = before;
            unsigned int key = pair->getOther(this)->Owner->getSortIndex();
            while (next && next->getOther(this)->Owner->getSortIndex() < key) {
                cBroadPhasePair* after = next->Next[next->func_00110838(this)];
                if (previous) {
                    previous->Next[previous->func_00110838(this)] = next;
                } else {
                    Pairs = next;
                }
                if (after) {
                    after->Previous[after->func_00110838(this)] = pair;
                } else {
                    LastPair = pair;
                }
                pair->Next[pair->func_00110838(this)] = after;
                pair->Previous[pair->func_00110838(this)] = next;
                next->Next[next->func_00110838(this)] = pair;
                next->Previous[next->func_00110838(this)] = previous;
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

INCLUDE_ASM("_Unknown/tu_00150670", func_00150A80__14cUnknown150A70RC8t4VectorT1);
#ifdef SKIP_ASM
// A hit against a surface: the faster it is, the longer the small motor runs.
void cUnknown150A70::func_00150A80(const t4Vector& velocity, const t4Vector& normal)
{
    float level = bracket(0.0f, velocity * normal * -1.3888888f, 2.0f);
    if (level > 0.3f && !(D_00337C58->Unknown730->Unknown40 && D_00337C58->Unknown730->Unknown40->isPlayback())) {
        Pad->func_0017AA58(1, static_cast<int>(bracket(0.02f, level * 1.6666666f, 0.1f) * 60.0f));
    }
    if (Unknown4 < level) {
        Unknown4 = level;
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_00150670", func_00150BE8__14cUnknown150A70f);
#ifdef SKIP_ASM
void cUnknown150A70::func_00150BE8(float amount)
{
    if (amount > 0.5f && !(D_00337C58->Unknown730->Unknown40 && D_00337C58->Unknown730->Unknown40->isPlayback())) {
        Pad->func_0017AA58(1, static_cast<int>(bracket(0.02f, amount * 1.6666666f, 0.1f) * 60.0f));
    }
    Unknown4 = bracket(Unknown4, amount + 0.8f, 2.0f);
}
#endif

INCLUDE_ASM("_Unknown/tu_00150670", func_00150D18__14cUnknown150A70);
#ifdef SKIP_ASM
void cUnknown150A70::func_00150D18()
{
    if (Unknown4 > 0.0f && !(D_00337C58->Unknown730->Unknown40 && D_00337C58->Unknown730->Unknown40->isPlayback())) {
        Pad->func_0017AA60(2, Unknown4 > 1.0f ? 1.0f : Unknown4);
        Unknown4 = Unknown4 * 0.98333335f - 0.025f;
        if (Unknown4 <= 0.0f) {
            Pad->func_0017AA60(-1, 0.0f);
        }
    } else {
        Pad->func_0017AA60(-1, 0.0f);
    }
}
#endif
