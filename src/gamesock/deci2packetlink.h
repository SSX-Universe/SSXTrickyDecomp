#ifndef GAMESOCK_DECI2PACKETLINK_H
#define GAMESOCK_DECI2PACKETLINK_H

#include "gamesock/deci2copydatacommdriver.h"

#define NUMPACKETKINDS 2 // descriptive name

// The head of a packet; its data follows it. Descriptive names.
struct tCommPacket {
    /* 0x00 */ int Kind; // the number of its handler
    /* 0x04 */ int Unknown04; // nothing uses it
    /* 0x08 */ unsigned int Checksum;
    /* 0x0C */ int Size; // of the data
    /* 0x10 */ int NeedsAnswer;
};

typedef void (*tCommPacketHandler)(tCommPacket* packet, char* data); // descriptive name

extern char* gCommPacketBuffer; // the packet being sent or received; descriptive name

// Sends and receives packets with a checksum over the Deci2 link. Nothing makes one. The names are descriptive.
// Size 0x1F4.
class cDeci2PacketLink {
public:
    cDeci2PacketLink(int dataSize);
    ~cDeci2PacketLink();
    static int acceptData(int, void*, int, void*);
    int isOpen();
    // Sets the driver's callbacks and starts it.
    int open();
    static int onStart(CCommDriver*, int, void*);
    static int onStep(CCommDriver*, void*);
    static int onEnd(CCommDriver*, void*);
    int func_002B7C00();
    int waitForStatus();
    int func_002B7C28();
    // Stores the function that handles a kind of packet.
    void setHandler(tCommPacketHandler handler, int kind);
    // Sends a packet with its checksum.
    int sendPacket(tCommPacket* packet, const void* data, int size);
    // Takes the packet that is waiting, and answers whether its checksum is right if it needs an answer.
    int receivePacket(tCommPacket* packet, void* data);
    // Handles a packet if one is waiting.
    int poll();
    // Receives a packet and passes it to the handler of its kind.
    int handlePacket();

    /* 0x000 */ int Unknown000[2]; // nothing uses it
    /* 0x008 */ CDeci2CopydataCommDriver Driver;
    /* 0x1E0 */ int Unknown1E0; // nothing uses it
    /* 0x1E4 */ int BufferSize; // of the packet and its data
    /* 0x1E8 */ int Open;
    /* 0x1EC */ tCommPacketHandler Handlers[NUMPACKETKINDS];
};

unsigned int computeChecksum(const void* data, int size); // descriptive name

#endif /* GAMESOCK_DECI2PACKETLINK_H */
