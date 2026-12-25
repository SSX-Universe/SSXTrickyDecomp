#ifndef GAMESOCK_COMMDRIVER_H
#define GAMESOCK_COMMDRIVER_H

// No #pragma interface: with one the compiler writes the destructor's copy first in gamesock/commdriver, retail has it among
// the other copies at the end.

#include "gamesock_libc.h"
#include "gamesock/boolstack.h"
#include "gamesock/string_.h"

class CCommDriver;
// Descriptive names, of these and of what is in the class.
typedef int (*tCommHandler)(int, void*, int, void*);
typedef int (*tCommStart)(CCommDriver*, int, void*);
typedef int (*tCommCallback)(CCommDriver*, void*);

#define NUMCOMMVALUES 10 // descriptive name

// Sends and receives packets over a link to the development host. The other side answers a data packet with a status
// packet. Size 0x1CC.
class CCommDriver {
public:
    CCommDriver()
        : Handler(0),
          Start(0),
          End(0)
    {
    }
    virtual ~CCommDriver() {}
    virtual void open() {}
    virtual bool send(const void* data, int size) = 0;
    // Passes a data packet to the handler and returns its answer.
    virtual int handleData(int* data, int size);
    // Takes the status that the newest waitForStatus waits for.
    virtual void handleStatus(int* status, int size);
    virtual void sendStatus(int status) = 0;
    virtual bool waitForStatus();
    virtual int getTime() = 0;
    virtual int getTimeout() { return 5; }
    virtual void setHandler(tCommHandler handler, void* context)
    {
        Handler = handler;
        HandlerContext = context;
    }
    virtual tCommHandler getHandler() { return Handler; }
    virtual void setCallbacks(tCommStart start, void* startContext, tCommCallback step, void* stepContext,
                              tCommCallback end, void* endContext)
    {
        Start = start;
        StartContext = startContext;
        Step = step;
        StepContext = stepContext;
        End = end;
        EndContext = endContext;
    }
    // Whether run has to go on, or else its result.
    virtual int isRunning(int* result)
    {
        *result = 1;
        return 0;
    }
    // Calls the start callback, the step callback as long as isRunning says so, and the end callback.
    virtual int run(int startValue); // hands startValue to the start callback
    virtual void setValue(const CString& name, const CString& value);
    virtual CString* getValue(const CString& name);
    cBoolStack* getAnswered() { return &Answered; }
    cBoolStack* getAnswers() { return &Answers; }

    /* 0x00 */ cBoolStack Answered; // whether the status has come, for each waitForStatus under way
    /* 0x0C */ cBoolStack Answers;  // the statuses
    /* 0x18 */ tCommHandler Handler;
    /* 0x1C */ void* HandlerContext;
    /* 0x20 */ tCommStart Start;
    /* 0x24 */ void* StartContext;
    /* 0x28 */ tCommCallback Step;
    /* 0x2C */ void* StepContext;
    /* 0x30 */ tCommCallback End;
    /* 0x34 */ void* EndContext;
    /* 0x38 */ CString Names[NUMCOMMVALUES];
    /* 0x100 */ CString Values[NUMCOMMVALUES];
};

#endif /* GAMESOCK_COMMDRIVER_H */
