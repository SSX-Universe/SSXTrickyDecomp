#ifndef AI_AIWORLD_H
#define AI_AIWORLD_H

// The inline members have out-of-line copies in ai/aiworld: it defines cAIWorld::update, the first virtual function that is not inline.

#include "ai/ai.h"
#include "ai/airefman.h"
#include "object/objunknown346488.h"

// Descriptive name: marks a group's instances as active without starting anything.
void markGroupActive(cAIUnknownRefMan* man, void* object);
// Descriptive name: marks a group's instances as active and starts their scripts.
void activateGroup(cAIUnknownRefMan* man, void* object);
// Descriptive name: marks a group's instances as inactive and runs their end scripts.
void deactivateGroup(cAIUnknownRefMan* man, void* object);

class cAIWorld;

// Clears the entries, then calls resetObjects; restartWorld forwards to it.
// Descriptive name: forgets every loaded part of the course and puts its objects back as they were.
void resetWorld(cAIWorld* world);

// A slot of cAIWorld's table: the object, how many updates it has left, and a flag.
struct tAIWorldEntry {
    /* 0x0 */ void* Object;
    /* 0x4 */ short Count;
    /* 0x6 */ short Flag;
};

// RTTI name; the node that keeps the objects the AI cars react to alive. Slot 1 is its update. Only what
// decompiled code uses is declared.
class cAIWorld : public cBxObjNode {
public:
    cAIWorld(int bucket) : cBxObjNode(bucket) {}
    virtual ~cAIWorld() {}
    virtual void update();
    virtual void writeToReplayFrame(cBxReplayFrame* data);
    virtual void readFromReplayFrame(cBxReplayFrame* data);

    // Descriptive name: forgets every loaded part of the course.
    void clear(); // clears both arrays
    // Descriptive name: asks for the cells of the AI world around a position.
    void requestCellsAround(const t4vect& position);
    // Descriptive name: counts every loaded part of the course down.
    void ageEntries();
    void func_001162F8();
    // Descriptive name: drops every loaded part of the course.
    void dropAll();
    // Descriptive name: asks for a part of the course by its number.
    void request(int id);
    // Descriptive name: forgets every loaded part of the course and puts its objects back as they were. A member: retail has it out
    // of line only in ai/aiworld, although main/game calls it.
    void restartWorld() { resetWorld(this); }

    /* 0x00C */ tAIWorldEntry Entries[0x6C];
    /* 0x36C */ int Slots[0x6C]; // the id of each entry's object (-1 for none)
};

void func_00115DB8(cAIWorld* world); // the same as clear
// Called with a cAIWorld, which it doesn't use.
// Descriptive name: puts the course's objects back as they were, and frees what was made for them.
void resetObjects(cAIWorld* world);
void func_00115DE8(cAIWorld* world);

#endif /* AI_AIWORLD_H */
