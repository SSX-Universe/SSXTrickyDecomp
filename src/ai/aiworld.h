#ifndef AI_AIWORLD_H
#define AI_AIWORLD_H

#include "ai/ai.h"

// The game's table of reference-counted objects (unnamed; the global D_00346488): its first member leads to a
// block whose pointer at 0x4C is the array objects are looked up in by id.
class cAIUnknownRefTable {
public:
    /* 0x00 */ char Unknown00[0x4C];
    /* 0x4C */ void** Objects;
};
// An entry of the table the header at 0x4 points to: 0x100 bytes (unnamed).
class cAIUnknownRefItem {
public:
    /* 0x00 */ char Unknown00[0xE4];
    /* 0xE4 */ cBxObjNode* UnknownE4;
    /* 0xE8 */ int UnknownE8;
    /* 0xEC */ char UnknownEC[0x14];
};
class cAIUnknownRefHeader {
public:
    /* 0x00 */ char Unknown00[0xC];
    /* 0x0C */ int Count;
    /* 0x10 */ char Unknown10[0x38];
    /* 0x48 */ cAIUnknownRefItem* Items;
};
class cAIUnknownRefMan {
public:
    cAIUnknownRefItem* func_00254A28(int index);

    /* 0x00 */ cAIUnknownRefTable* Table;
    /* 0x04 */ cAIUnknownRefHeader* Header;
};
extern cAIUnknownRefMan D_00346488;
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
    virtual ~cAIWorld();
    virtual void update();
    virtual void writeToReplayFrame(cBxReplayFrame* data);
    virtual void readFromReplayFrame(cBxReplayFrame* data);

    void func_001162C0();
    void func_001162F8();
    void func_001163A0();
    void func_00116420(int id);

    /* 0x00C */ tAIWorldEntry Entries[0x6C];
    /* 0x36C */ int Slots[0x6C]; // the id of each entry's object (-1 for none)
};

void func_00149A88(); // clears a 0x600-byte table
// Called with a cAIWorld, which it doesn't use.
void func_00115FE8(cAIWorld* world);
// Clears the entries, then calls func_00115FE8; func_00116648 forwards to it.
void func_00115DC0(cAIWorld* world);
void func_00116648(cAIWorld* world);

#endif /* AI_AIWORLD_H */
