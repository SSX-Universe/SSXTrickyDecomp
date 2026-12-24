#ifndef AI_AGGRESSIONMANAGER_H
#define AI_AGGRESSIONMANAGER_H

#include "common.h"

class tRosterEntry;
class tPlayerSlot;

// How one rider gets on with another. Size 0x10.
struct tAggressionRelation {
    /* 0x0 */ int Unknown0;
    /* 0x4 */ int Unknown4; // what the relation starts at
    /* 0x8 */ int Unknown8;
    /* 0xC */ int UnknownC; // 1 or 2 for one other rider each, 0 for the rest
};

// Named by its allocation tag "Aggression Manager" (0x379D40, in init). Size 0x900.
class cAggressionManager {
public:
    // Descriptive name: sets how the twelve riders get on with each other at the start.
    void initRelations(); // fills the table
    // Descriptive name: the opinion one rider starts with of another, its lowest value.
    int getBaseOpinion(int index, int rider);
    int func_00167DC0(int first, int second);
    int func_00167DE0(int first, int second);
    // Descriptive name: what kind of relation a rider has with another: 1 or 2 for a special one.
    int getRelation(int first, int second); // how two riders get on (0 to 2)
    int func_00167E20(int rider);
    int func_00167E60(int rider);
    // Descriptive name: fills in how each rider of the roster gets on with the others.
    void setupRoster(int count, tRosterEntry* entries, tPlayerSlot* slots);
    void func_00168028(int count, tRosterEntry* entries);
    void func_00168180(int count, tRosterEntry* entries);

    /* 0x000 */ tAggressionRelation Relations[12][12]; // by rider, then by the other rider (descriptive name)
};
// Descriptive name: The one cAggressionManager, made with the text "Aggression Manager".
extern cAggressionManager* gpAggressionManager;

#endif /* AI_AGGRESSIONMANAGER_H */
