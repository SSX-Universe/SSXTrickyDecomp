#ifndef UNKNOWN_TU_002B79F8_H
#define UNKNOWN_TU_002B79F8_H

#include "_Unknown/tu_002B71D0.h"

// Descriptive name: the head of a packet; its data follows it.
struct tCommPacket {
    /* 0x00 */ int Kind; // descriptive names; 0 or 1, the handler to call
    /* 0x04 */ int Unknown04;
    /* 0x08 */ unsigned int Checksum;
    /* 0x0C */ int Size; // of the data
    /* 0x10 */ int NeedsAnswer;
};

typedef void (*tCommPacketHandler)(tCommPacket* packet, char* data); // descriptive name

extern char* D_00348670; // the packet being sent or received

// Sends and receives checked packets over the Deci2 link. Its name isn't known: it has the address of its constructor,
// and nothing in retail makes one. Size 0x1F4.
class cUnknown2B7A08 {
public:
    cUnknown2B7A08(int size);
    ~cUnknown2B7A08();
    static int func_002B7B10(int, void*, int, void*);
    int func_002B7B70();
    int func_002B7B78();
    static int func_002B7BE0(CCommDriver*, int, void*);
    static int func_002B7BE8(CCommDriver*, void*);
    static int func_002B7BF0(CCommDriver*, void*);
    int func_002B7C00();
    int func_002B7C08();
    int func_002B7C28();
    void func_002B7C30(tCommPacketHandler handler, int kind);
    int func_002B7C50(tCommPacket* packet, const void* data, int size);
    int func_002B7D30(tCommPacket* packet, void* data);
    int func_002B7E30();
    int func_002B7E78();

    /* 0x000 */ int Unknown000[2];
    /* 0x008 */ CDeci2CopydataCommDriver Driver; // descriptive names
    /* 0x1E0 */ int Unknown1E0;
    /* 0x1E4 */ int BufferSize; // of the packet and its data
    /* 0x1E8 */ int Open;
    /* 0x1EC */ tCommPacketHandler Handlers[2];
};

unsigned int func_002B7180(const void* data, int size);

#endif /* UNKNOWN_TU_002B79F8_H */
