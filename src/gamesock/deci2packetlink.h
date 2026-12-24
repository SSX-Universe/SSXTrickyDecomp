#ifndef GAMESOCK_DECI2PACKETLINK_H
#define GAMESOCK_DECI2PACKETLINK_H

#include "gamesock/deci2copydatacommdriver.h"

// Descriptive name: the head of a packet; its data follows it.
struct tCommPacket {
    /* 0x00 */ int Kind; // descriptive names; 0 or 1, the handler to call
    /* 0x04 */ int Unknown04;
    /* 0x08 */ unsigned int Checksum;
    /* 0x0C */ int Size; // of the data
    /* 0x10 */ int NeedsAnswer;
};

typedef void (*tCommPacketHandler)(tCommPacket* packet, char* data); // descriptive name

// Descriptive name: The buffer of the debug link packet being sent or received.
extern char* gCommPacketBuffer; // the packet being sent or received

// Sends and receives checked packets over the Deci2 link. Its name isn't known: it has the address of its constructor,
// and nothing in retail makes one. Size 0x1F4.
// Descriptive name: Sends and receives checked packets over the Deci2 link.
class cDeci2PacketLink {
public:
    cDeci2PacketLink(int size);
    ~cDeci2PacketLink();
    static int func_002B7B10(int, void*, int, void*);
    // Descriptive name: Whether the link is open.
    int isOpen();
    // Descriptive name: Sets the driver's callbacks and starts it.
    int open();
    static int func_002B7BE0(CCommDriver*, int, void*);
    static int func_002B7BE8(CCommDriver*, void*);
    static int func_002B7BF0(CCommDriver*, void*);
    int func_002B7C00();
    int func_002B7C08();
    int func_002B7C28();
    // Descriptive name: Stores the function that handles a kind of packet.
    void setHandler(tCommPacketHandler handler, int kind);
    // Descriptive name: Sends a packet with its checksum.
    int sendPacket(tCommPacket* packet, const void* data, int size);
    // Descriptive name: Receives a packet and answers whether the checksum fits.
    int receivePacket(tCommPacket* packet, void* data);
    // Descriptive name: Handles a packet if one is waiting.
    int poll();
    // Descriptive name: Receives a packet and passes it to the handler of its kind.
    int handlePacket();

    /* 0x000 */ int Unknown000[2];
    /* 0x008 */ CDeci2CopydataCommDriver Driver; // descriptive names
    /* 0x1E0 */ int Unknown1E0;
    /* 0x1E4 */ int BufferSize; // of the packet and its data
    /* 0x1E8 */ int Open;
    /* 0x1EC */ tCommPacketHandler Handlers[2];
};

// Descriptive name: Works out the checksum of a packet's data from a table.
unsigned int computeChecksum(const void* data, int size);

#endif /* GAMESOCK_DECI2PACKETLINK_H */
