#include "common.h"
#ifdef SKIP_ASM
#pragma implementation "deci2copydatacommdriver.h"
#include "gamesock/deci2copydatacommdriver.h"
#include "deci2_callees.h"
#include "snd2.h"
#include "string.h"

// descriptive name
struct tDeci2Header {
    /* 0x00 */ unsigned short Size;
    /* 0x02 */ unsigned short Unknown02;
    /* 0x04 */ unsigned short Protocol;
    /* 0x06 */ char Source;
    /* 0x07 */ char Dest;
    /* 0x08 */ int Unknown08;
};

// descriptive name
// The link's state, shared with DeciHandler, which Sony's Deci2 code calls while the driver runs. A member is volatile when
// both sides use it.
struct tDeci2State {
    // Descriptive name: The socket that sceDeci2 calls take.
    /* 0x00 */ int Socket; // the socket
    /* 0x04 */ volatile int Unknown04; // bytes left to send: the driver sets it, the handler counts it down
    // Descriptive name: The bytes received so far.
    /* 0x08 */ int BytesReceived; // bytes received so far (only the handler uses it)
    /* 0x0C */ char* Unknown0C; // what to send next
    /* 0x10 */ char* Unknown10; // where a whole packet is put
    /* 0x14 */ volatile int Unknown14; // size of the packet that is waiting, or 0: the handler sets it, the driver clears it
    /* 0x18 */ volatile int Unknown18; // its type, 0 = data, 1 = status: the handler sets it, the driver reads it
    /* 0x1C */ volatile int Unknown1C; // error: the handler sets it, the driver clears and reads it
    /* 0x20 */ volatile int Unknown20; // whether the send has ended: the driver clears it and waits until the handler sets it
};

// Descriptive name: The state of the debug link to the host.
static tDeci2State gDeci2State __attribute__((aligned(64)));
// Descriptive name: The debug link packet that is sent.
static char gDeci2SendBuffer[0x10000] __attribute__((aligned(64))); // sent from here
// Descriptive name: The last whole packet the debug link received.
static char gDeci2PacketBuffer[0x10000] __attribute__((aligned(64))); // the last whole packet
// Descriptive name: Where the debug link receives into.
static char gDeci2ReceiveBuffer[0x10000] __attribute__((aligned(64))); // received into here
// Descriptive name: The driver that receives the DECI2 data.
static CDeci2CopydataCommDriver* gpDeci2Driver;

// Descriptive name: Copies received data out, as much as fits.
int readData(void* buffer, int size);
int func_002B7848();

// Descriptive name: the uncached address of the same memory.
template <class T> inline T* uncached(T* address)
{
    return reinterpret_cast<T*>(reinterpret_cast<unsigned int>(address) | 0x20000000);
}
#endif

INCLUDE_ASM("gamesock/deci2copydatacommdriver", unknownSlot1__24CDeci2CopydataCommDriver);
#ifdef SKIP_ASM
// Opens the link.
void CDeci2CopydataCommDriver::unknownSlot1()
{
    memset(&gDeci2State, 0, sizeof(gDeci2State));
    gDeci2State.Unknown0C = uncached(gDeci2SendBuffer);
    gDeci2State.Unknown10 = uncached(gDeci2PacketBuffer);
    gDeci2State.Unknown14 = 0;
    gDeci2State.Socket = ps2sdk__sceDeci2Open(0xE001, &gDeci2State, CDeci2CopyDataDriver__DeciHandler);
    if (gDeci2State.Socket >= 0) {
        gpDeci2Driver = this;
        SYNCTASK_add(func_002B7848, 0, 0);
    }
}
#endif

INCLUDE_ASM("gamesock/deci2copydatacommdriver", unknownSlot2__24CDeci2CopydataCommDriverPCvi);
#ifdef SKIP_ASM
// Sends a data packet and waits for the answer.
bool CDeci2CopydataCommDriver::unknownSlot2(const void* data, int size)
{
    char* packet = uncached(gDeci2SendBuffer);
    gDeci2State.Unknown20 = 0;
    gDeci2State.Unknown0C = packet;
    gDeci2State.Unknown1C = 0;
    memcpy(packet + sizeof(tDeci2Header), data, size);
    int total = size + sizeof(tDeci2Header);
    gDeci2State.Unknown04 = total;
    fillHeader(reinterpret_cast<tDeci2Header*>(packet), static_cast<unsigned short>(gDeci2State.Unknown04), 0xE001, 'E', 'H', 0);
    if (sceDeci2ReqSend(gDeci2State.Socket, 'H') < 0) {
        return false;
    }
    while (!gDeci2State.Unknown20) {
    }
    if (gDeci2State.Unknown1C) {
        return false;
    }
    gDeci2State.Unknown0C -= total;
    return unknownSlot6();
}
#endif

INCLUDE_ASM("gamesock/deci2copydatacommdriver", unknownSlot5__24CDeci2CopydataCommDriveri);
#ifdef SKIP_ASM
// Sends a status packet.
void CDeci2CopydataCommDriver::unknownSlot5(int value)
{
    char* packet = uncached(gDeci2SendBuffer);
    gDeci2State.Unknown20 = 0;
    gDeci2State.Unknown1C = 0;
    gDeci2State.Unknown0C = packet;
    gDeci2State.Unknown04 = sizeof(tDeci2Header) + sizeof(int);
    fillHeader(reinterpret_cast<tDeci2Header*>(packet), static_cast<unsigned short>(gDeci2State.Unknown04), 0xE001, 'E', 'H', 1);
    *reinterpret_cast<int*>(packet + sizeof(tDeci2Header)) = value;
    if (sceDeci2ReqSend(gDeci2State.Socket, 'H') < 0) {
        return;
    }
    while (!gDeci2State.Unknown20) {
    }
    if (gDeci2State.Unknown1C) {
        return;
    }
    DIntr();
    gDeci2State.Unknown0C -= sizeof(tDeci2Header) + sizeof(int);
    EIntr();
}
#endif

INCLUDE_ASM("gamesock/deci2copydatacommdriver", unknownSlot6__24CDeci2CopydataCommDriver);
#ifdef SKIP_ASM
// Waits for an answer, reading packets meanwhile.
bool CDeci2CopydataCommDriver::unknownSlot6()
{
    Unknown00.push(false);
    Unknown0C.push(false);
    while (!Unknown00.top()) {
        readPacket();
    }
    Unknown00.pop();
    bool answer = Unknown0C.top();
    Unknown0C.pop();
    return answer;
}
#endif

INCLUDE_ASM("gamesock/deci2copydatacommdriver", unknownSlot7__24CDeci2CopydataCommDriver);
#ifdef SKIP_ASM
int CDeci2CopydataCommDriver::unknownSlot7()
{
    return 0;
}
#endif

INCLUDE_ASM("gamesock/deci2copydatacommdriver", fillHeader__24CDeci2CopydataCommDriverP12tDeci2Headeriiiii);
#ifdef SKIP_ASM
void CDeci2CopydataCommDriver::fillHeader(tDeci2Header* header, int size, int protocol, int source, int dest, int value)
{
    header->Size = size;
    header->Unknown02 = 0;
    header->Protocol = protocol;
    header->Source = source;
    header->Dest = dest;
    header->Unknown08 = value;
}
#endif

INCLUDE_ASM("gamesock/deci2copydatacommdriver", receivePacket__24CDeci2CopydataCommDriverP12tDeci2Packet);
#ifdef SKIP_ASM
// See doc/problematic_functions.md: retail also reserves room for a packet on the stack.
// Reads one packet of a fixed size into the caller's buffer. receivePacket calls it.
int CDeci2CopydataCommDriver::receivePacket(tDeci2Packet* packet)
{
    return readData(packet, sizeof(tDeci2Packet));
}
#endif

INCLUDE_ASM("gamesock/deci2copydatacommdriver", readPacket__24CDeci2CopydataCommDriver);
#ifdef SKIP_ASM
// Reads one packet.
int CDeci2CopydataCommDriver::readPacket()
{
    char buffer[0x2800];
    return readData(buffer, sizeof(buffer));
}
#endif

INCLUDE_ASM("gamesock/deci2copydatacommdriver", CDeci2CopyDataDriver__DeciHandler);
#ifdef SKIP_ASM
// 90.3%, see doc/problematic_functions.md
// Sony's Deci2 code calls this for every event of the link.
void CDeci2CopyDataDriver__DeciHandler(int event, int parameter, void* context)
{
    tDeci2State* state = static_cast<tDeci2State*>(context);
    int count;
    switch (event) {
    case 1: // data has arrived
        if (state->BytesReceived + parameter > sizeof(gDeci2ReceiveBuffer)) {
            state->Unknown1C = -100;
            break;
        }
        count = sceDeci2ExRecv(state->Socket, gDeci2ReceiveBuffer + state->BytesReceived, parameter);
        if (count < 0) {
            state->Unknown1C = count;
            break;
        }
        state->BytesReceived += count;
        break;
    case 2: { // the packet is complete
        tDeci2Header* header = reinterpret_cast<tDeci2Header*>(uncached(gDeci2ReceiveBuffer));
        int size = header->Size - sizeof(tDeci2Header);
        memcpy(state->Unknown10, uncached(gDeci2ReceiveBuffer + sizeof(tDeci2Header)), size);
        state->Unknown14 = size;
        state->Unknown18 = header->Unknown08;
        state->BytesReceived = 0;
        break;
    }
    case 3: // ready to send
        count = sceDeci2ExSend(state->Socket, state->Unknown0C, state->Unknown04);
        if (count < 0) {
            state->Unknown1C = count;
            break;
        }
        state->Unknown0C += count;
        state->Unknown04 -= count;
        break;
    case 4: // the send has ended
        if (state->Unknown04) {
            state->Unknown1C = -102;
        }
        state->Unknown20 = 1;
        break;
    case 5:
        break;
    case 6:
    default:
        state->Unknown1C = parameter;
        break;
    }
}
#endif

INCLUDE_ASM("gamesock/deci2copydatacommdriver", isDataWaiting__Fv);
#ifdef SKIP_ASM
int isDataWaiting()
{
    return gDeci2State.Unknown14 > 0;
}
#endif

INCLUDE_ASM("gamesock/deci2copydatacommdriver", readData__FPvi);
#ifdef SKIP_ASM
// Takes the packet that is waiting, if any, and hands it to the driver. Returns its size.
int readData(void* buffer, int size)
{
    if (gDeci2State.Unknown14 <= 0) {
        return 0;
    }
    if (gDeci2State.Unknown1C) {
        return 0;
    }
    int count = gDeci2State.Unknown14;
    if (size < count) {
        count = size;
    }
    memcpy(buffer, gDeci2State.Unknown10, count);
    DIntr();
    gDeci2State.Unknown14 = 0;
    EIntr();
    if (gDeci2State.Unknown18 == 0) {
        printf("Received a data packet (size = %d bytes)\n", count);
        gpDeci2Driver->unknownSlot5(gpDeci2Driver->unknownSlot3(static_cast<int*>(buffer), count));
    } else if (gDeci2State.Unknown18 == 1) {
        printf("Received a status packet (value = %d)\n", *static_cast<int*>(buffer));
        gpDeci2Driver->unknownSlot4(static_cast<int*>(buffer), count);
    }
    return count;
}
#endif

INCLUDE_ASM("gamesock/deci2copydatacommdriver", func_002B7848__Fv);
#ifdef SKIP_ASM
int func_002B7848()
{
    return isDataWaiting() != 0;
}
#endif

INCLUDE_ASM("gamesock/deci2copydatacommdriver", unknownSlot8__24CDeci2CopydataCommDriver);
#ifdef SKIP_ASM
int CDeci2CopydataCommDriver::unknownSlot8()
{
    return 10000;
}
#endif

INCLUDE_ASM("gamesock/deci2copydatacommdriver", _$_24CDeci2CopydataCommDriver);
#ifdef SKIP_ASM
CDeci2CopydataCommDriver::~CDeci2CopydataCommDriver()
{
}
#endif

INCLUDE_ASM("gamesock/deci2copydatacommdriver", __24CDeci2CopydataCommDriver);

INCLUDE_RODATA("gamesock/deci2copydatacommdriver", _vt$24CDeci2CopydataCommDriver);

INCLUDE_ASM("gamesock/deci2copydatacommdriver", __tf24CDeci2CopydataCommDriver);

INCLUDE_ASM("gamesock/deci2copydatacommdriver", func_002B79A0);

INCLUDE_ASM("gamesock/deci2copydatacommdriver", func_002B79F8);
