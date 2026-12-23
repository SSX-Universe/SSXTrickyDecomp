#ifndef UNKNOWN_TU_002B71D0_H
#define UNKNOWN_TU_002B71D0_H

// Inline functions have out-of-line copies in _Unknown/tu_002B71D0 (#pragma implementation in the .cpp).
#pragma interface

#include "_Unknown/tu_002B6AE0.h"

struct tDeci2Header;

// Descriptive name: what func_002B7550 reads. Only its size is known, from the length retail passes.
struct tDeci2Packet {
    /* 0x000 */ char Data[0x4D8];
};

// The comm driver over Sony's Deci2 link. Size 0x1D8.
class CDeci2CopydataCommDriver : public CCommDriver {
public:
    CDeci2CopydataCommDriver()
        : Unknown1CC(false),
          Unknown1D0(0),
          Unknown1D4(false)
    {
    }
    virtual ~CDeci2CopydataCommDriver();
    virtual void unknownSlot1();
    virtual bool unknownSlot2(const void* data, int size);
    virtual void unknownSlot5(int value);
    virtual bool unknownSlot6();
    virtual int unknownSlot7();
    virtual int unknownSlot8();
    int func_002B7550(tDeci2Packet* packet);
    void func_002B7530(tDeci2Header* header, int size, int protocol, int source, int dest, int value);
    int func_002B7570();

    // Nothing reads these. The first and last are bools (or pointers): retail's inlined constructor moves the middle store
    // past them, which the compiler doesn't do when all three are ints.
    /* 0x1CC */ bool Unknown1CC;
    /* 0x1D0 */ int Unknown1D0;
    /* 0x1D4 */ bool Unknown1D4;
};

int func_002B7700(); // whether a packet is waiting

#endif /* UNKNOWN_TU_002B71D0_H */
