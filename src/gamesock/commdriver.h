#ifndef GAMESOCK_COMMDRIVER_H
#define GAMESOCK_COMMDRIVER_H

// No #pragma interface: with one the compiler writes the destructor's copy first in gamesock/commdriver, retail has it among
// the other copies at the end.

#include "gamesock_libc.h"
#include "gamesock/boolstack.h"
#include "gamesock/string_.h"

class CCommDriver;
// descriptive names
typedef int (*tCommHandler)(int, void*, int, void*);
typedef int (*tCommStart)(CCommDriver*, int, void*);
typedef int (*tCommCallback)(CCommDriver*, void*);

// Sends and receives packets over a link to the development host. Size 0x1CC.
class CCommDriver {
public:
    CCommDriver()
        : Unknown18(0),
          Unknown20(0),
          Unknown30(0)
    {
    }
    virtual ~CCommDriver() {}
    virtual void unknownSlot1() {}
    virtual bool unknownSlot2(const void* data, int size) = 0;
    virtual int unknownSlot3(int* data, int size);
    virtual void unknownSlot4(int* value, int size);
    virtual void unknownSlot5(int value) = 0;
    virtual bool unknownSlot6();
    virtual int unknownSlot7() = 0;
    virtual int unknownSlot8() { return 5; }
    virtual void unknownSlot9(tCommHandler handler, void* context)
    {
        Unknown18 = handler;
        Unknown1C = context;
    }
    virtual tCommHandler unknownSlot10() { return Unknown18; }
    virtual void unknownSlot11(tCommStart start, void* first, tCommCallback step, void* second, tCommCallback end, void* third)
    {
        Unknown20 = start;
        Unknown24 = first;
        Unknown28 = step;
        Unknown2C = second;
        Unknown30 = end;
        Unknown34 = third;
    }
    virtual int unknownSlot12(int* result)
    {
        *result = 1;
        return 0;
    }
    virtual int unknownSlot13(int value);
    virtual void unknownSlot14(const CString& name, const CString& value);
    virtual CString* unknownSlot15(const CString& name);
    // Descriptive name: Returns the stack that tells which answers have come.
    cBoolStack* getAnswered() { return &Unknown00; }
    // Descriptive name: Returns the stack of answers.
    cBoolStack* getAnswers() { return &Unknown0C; }

    /* 0x00 */ cBoolStack Unknown00; // whether the answer has come, for each slot 6 call under way
    /* 0x0C */ cBoolStack Unknown0C; // the answers
    /* 0x18 */ tCommHandler Unknown18;
    /* 0x1C */ void* Unknown1C;
    /* 0x20 */ tCommStart Unknown20;
    /* 0x24 */ void* Unknown24;
    /* 0x28 */ tCommCallback Unknown28;
    /* 0x2C */ void* Unknown2C;
    /* 0x30 */ tCommCallback Unknown30;
    /* 0x34 */ void* Unknown34;
    /* 0x38 */ CString Unknown38[10]; // names
    /* 0x100 */ CString Unknown100[10]; // their values
};

#endif /* GAMESOCK_COMMDRIVER_H */
