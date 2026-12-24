#ifndef UNKNOWN_TU_002B6AE0_H
#define UNKNOWN_TU_002B6AE0_H

// Inline functions have out-of-line copies in _Unknown/tu_002B6AE0 (#pragma implementation in the .cpp).
#pragma interface

#include "gamesock_libc.h"
#include "gamesock/string_.h"

// A stack of truth values that is resized for every value. Its name isn't known: it has that of its first function.
class cUnknown2B70C0 {
public:
    cUnknown2B70C0()
        : Count(0),
          Data(0)
    {
    }
    ~cUnknown2B70C0();
    // Descriptive name: Changes the number of values on the stack.
    void resize(int count); // resizes the stack
    // Descriptive name: Removes the last value.
    void pop(); // removes the last value
    // Descriptive name: Removes every value.
    void clear(); // removes every value
    // Descriptive names: the comm drivers have these two in line at every place that reads or adds a value.
    bool top() { return *Last; }
    void push(bool value)
    {
        resize(Count + 1);
        *Last = value;
    }

    /* 0x0 */ int Count;
    /* 0x4 */ bool* Data; // 4 bytes each
    /* 0x8 */ bool* Last;
};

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
    // Opens the link. No driver in the game uses the value.
    virtual void unknownSlot1(int value);
    virtual bool unknownSlot2(const void* data, int size) = 0;
    virtual int unknownSlot3(int* data, int size);
    virtual void unknownSlot4(int* value, int size);
    virtual void unknownSlot5(int value) = 0;
    virtual bool unknownSlot6();
    virtual int unknownSlot7() = 0;
    virtual int unknownSlot8();
    virtual void unknownSlot9(tCommHandler handler, void* context)
    {
        Unknown18 = handler;
        Unknown1C = context;
    }
    virtual tCommHandler unknownSlot10();
    virtual void unknownSlot11(tCommStart start, void* first, tCommCallback step, void* second, tCommCallback end, void* third)
    {
        Unknown20 = start;
        Unknown24 = first;
        Unknown28 = step;
        Unknown2C = second;
        Unknown30 = end;
        Unknown34 = third;
    }
    virtual int unknownSlot12(int* result);
    virtual int unknownSlot13(int value);
    virtual void unknownSlot14(const CString& name, const CString& value);
    virtual CString* unknownSlot15(const CString& name);
    // Descriptive name: Returns the stack of answers.
    cUnknown2B70C0* getAnswers();
    // Descriptive name: Returns the stack that tells which answers have come.
    cUnknown2B70C0* getAnswered();

    /* 0x00 */ cUnknown2B70C0 Unknown00; // whether the answer has come, for each slot 6 call under way
    /* 0x0C */ cUnknown2B70C0 Unknown0C; // the answers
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

#endif /* UNKNOWN_TU_002B6AE0_H */
