#ifndef GAMESOCK_DECI2COPYDATACOMMDRIVER_H
#define GAMESOCK_DECI2COPYDATACOMMDRIVER_H

// Inline functions have out-of-line copies in gamesock/deci2copydatacommdriver (#pragma implementation in the .cpp).
#pragma interface

#include "gamesock/commdriver.h"

struct tDeci2Header;

// What receivePacket reads. Descriptive name.
struct tDeci2Packet {
    /* 0x000 */ char Data[0x4D8];
};

// The comm driver over Sony's Deci2 link. The names of its own functions are descriptive. Size 0x1D8.
class CDeci2CopydataCommDriver : public CCommDriver {
public:
    CDeci2CopydataCommDriver()
        : Unknown1CC(false),
          Unknown1D0(0),
          Unknown1D4(false)
    {
    }
    virtual ~CDeci2CopydataCommDriver();
    virtual void open();
    virtual bool send(const void* data, int size);
    virtual void sendStatus(int status);
    virtual bool waitForStatus();
    virtual int getTime();
    virtual int getTimeout();
    // Reads one packet into the caller's buffer.
    int receivePacket(tDeci2Packet* packet);
    // Fills the header of a DECI2 packet.
    void fillHeader(tDeci2Header* header, int size, int protocol, int source, int dest, int type);
    // Reads one packet into a buffer of its own.
    int readPacket();

    // Nothing reads these.
    /* 0x1CC */ bool Unknown1CC;
    /* 0x1D0 */ int Unknown1D0;
    /* 0x1D4 */ bool Unknown1D4;
};

int isDataWaiting(); // whether a packet is waiting; descriptive name

#endif /* GAMESOCK_DECI2COPYDATACOMMDRIVER_H */
