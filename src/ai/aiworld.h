#ifndef AI_AIWORLD_H
#define AI_AIWORLD_H

// The inline members have out-of-line copies in ai/aiworld.cpp (#pragma implementation there).
#pragma interface

#include "ai/ai.h"
#include "ai/airefman.h"
#include "object/objunknown346488.h"

void func_00260060(cAIUnknownRefMan* man, void* object);
void func_0025FED0(cAIUnknownRefMan* man, void* object);
void func_00260108(cAIUnknownRefMan* man, void* object);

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

    void func_00115DF0(); // clears both arrays
    void func_001160F8(const t4vect& position);
    void func_001162C0();
    void func_001162F8();
    void func_001163A0();
    void func_00116420(int id);

    /* 0x00C */ tAIWorldEntry Entries[0x6C];
    /* 0x36C */ int Slots[0x6C]; // the id of each entry's object (-1 for none)
};

void func_00149A88(); // clears a 0x600-byte table
void func_00115DB8(cAIWorld* world); // the same as func_00115DF0
// Called with a cAIWorld, which it doesn't use.
void func_00115FE8(cAIWorld* world);
// Clears the entries, then calls func_00115FE8; func_00116648 forwards to it.
void func_00115DC0(cAIWorld* world);
void func_00115DE8(cAIWorld* world);
void func_00116648(cAIWorld* world);

#endif /* AI_AIWORLD_H */
