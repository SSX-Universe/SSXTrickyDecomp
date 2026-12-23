#ifndef UNKNOWN_TU_00167208_H
#define UNKNOWN_TU_00167208_H

#include "common.h"

struct tAIUnknownEntry;
struct tAIUnknownTableSlot;

// How one rider gets on with another. Size 0x10.
struct tAggressionRelation {
    /* 0x0 */ int Unknown0;
    /* 0x4 */ int Unknown4; // what the relation starts at
    /* 0x8 */ int Unknown8;
    /* 0xC */ int UnknownC; // 1 or 2 for one other rider each, 0 for the rest
};

// Named by its allocation tag "Aggression Manager" (0x379D40, in func_001617A0). Size 0x900.
class cAggressionManager {
public:
    void func_00167208(); // fills the table
    int func_00167DA0(int index, int rider);
    int func_00167DC0(int first, int second);
    int func_00167DE0(int first, int second);
    int func_00167E00(int first, int second); // how two riders get on (0 to 2)
    int func_00167E20(int rider);
    int func_00167E60(int rider);
    void func_00167EA0(int count, tAIUnknownEntry* entries, tAIUnknownTableSlot* slots);
    void func_00168028(int count, tAIUnknownEntry* entries);
    void func_00168180(int count, tAIUnknownEntry* entries);

    /* 0x000 */ tAggressionRelation Relations[12][12]; // by rider, then by the other rider (descriptive name)
};
extern cAggressionManager* D_003352B4;

#endif /* UNKNOWN_TU_00167208_H */
