#ifndef AI_AGGRESSIONMANAGER_H
#define AI_AGGRESSIONMANAGER_H

#include "common.h"
#include "main/raceopening.h"

class tRosterEntry;
class tPlayerSlot;

// Descriptive names: how one rider gets on with another. Size 0x10.
struct tAggressionRelation {
    /* 0x0 */ int AngerLimit; // how much annoyance he takes before he gets angry
    /* 0x4 */ int StartAnger; // how angry he is before the first race, 0 to 100
    /* 0x8 */ int MaxAnger;   // the most he can get to
    /* 0xC */ tRelation Relation;
};

// Named by its allocation tag "Aggression Manager". Size 0x900.
class cAggressionManager {
public:
    // Descriptive names, all of these.
    void initRelations(); // sets how the riders get on with each other before the first race
    int getStartAnger(int rider, int other);
    int getAngerLimit(int rider, int other);
    int getMaxAnger(int rider, int other);
    tRelation getRelation(int rider, int other);
    int getFriend(int rider);              // the rider's friend, RIDER_COUNT for none
    int getRival(int rider);               // the rider's rival, RIDER_COUNT for none
    // Fills in how each rider of the roster gets on with the others.
    void setupRoster(int count, tRosterEntry* entries, tPlayerSlot* slots);
    // The riders calm down a little between two races.
    void coolRoster(int count, tRosterEntry* entries);
    void coolRosterFirstRace(int count, tRosterEntry* entries); // the same before an event's first race

    /* 0x000 */ tAggressionRelation Relations[RIDER_COUNT][RIDER_COUNT]; // by rider, then by the other rider
};
// Descriptive name: The one cAggressionManager, made with the text "Aggression Manager".
extern cAggressionManager* gpAggressionManager;

#endif /* AI_AGGRESSIONMANAGER_H */
