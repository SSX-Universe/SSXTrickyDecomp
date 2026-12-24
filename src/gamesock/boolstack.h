#ifndef GAMESOCK_BOOLSTACK_H
#define GAMESOCK_BOOLSTACK_H

#include "gamesock_libc.h"

// No #pragma interface here: each file that needs a copy of these inline functions has its own in retail.
// A stack of truth values that is resized for every value. Its name isn't known: it has that of its first function.
// Descriptive name: A stack of truth values.
class cBoolStack {
public:
    cBoolStack()
        : Count(0),
          Data(0)
    {
    }
    // Descriptive name: Removes every value.
    void clear() { resize(0); }
    ~cBoolStack() { clear(); }
    // Descriptive name: Removes the last value.
    void pop() { resize(Count - 1); }
    // Descriptive names: the comm drivers have these two in line at every place that reads or adds a value.
    bool top() { return *Last; }
    void push(bool value)
    {
        resize(Count + 1);
        *Last = value;
    }
    // Descriptive name: Changes the number of values on the stack.
    void resize(int count)
    {
        Data = static_cast<bool*>(libc__realloc(Data, count * sizeof(bool)));
        Count = count;
        Last = Data + count - 1;
    }

    /* 0x0 */ int Count;
    /* 0x4 */ bool* Data; // 4 bytes each
    /* 0x8 */ bool* Last;
};

#endif /* GAMESOCK_BOOLSTACK_H */
