#include "common.h"
#ifdef SKIP_ASM
#pragma implementation "deci2copydatacommdriver.h"
#include "gamesock/deci2copydatacommdriver.h"
#include "deci2_callees.h"
#include "snd2.h"
#include "string.h"

// The protocol number of the link. Descriptive name.
#define DECI2PROTOCOL 0xE001

// What a packet's number stands for: tDeci2Header::Type. Descriptive names.
#define PACKET_DATA 0
#define PACKET_STATUS 1 // the answer to a data packet, an int

// tDeci2State::Error, when it isn't one of Sony's. Descriptive names.
#define LINKERROR_OVERFLOW -100
#define LINKERROR_NOTALLSENT -102

// The nodes of the link.
#define NODE_EE 'E'
#define NODE_HOST 'H'

// descriptive name
struct tDeci2Header {
    /* 0x00 */ unsigned short Size;
    /* 0x02 */ unsigned short Reserved;
    /* 0x04 */ unsigned short Protocol;
    /* 0x06 */ char Source;
    /* 0x07 */ char Dest;
    /* 0x08 */ int Type; // PACKET_...
};

// The link's state (descriptive names), shared with DeciHandler, which Sony's Deci2 code calls while the driver runs. A
// member is volatile when both sides use it, and BytesReceived as retail loads it again each time (0x2B75F8).
struct tDeci2State {
    /* 0x00 */ int Socket;
    /* 0x04 */ volatile int BytesToSend; // the driver sets it, the handler counts it down
    /* 0x08 */ volatile int BytesReceived; // of the packet that is arriving
    /* 0x0C */ char* SendNext;
    /* 0x10 */ char* Packet;             // the last whole packet
    /* 0x14 */ volatile int PacketSize;  // 0 when none is waiting: the handler sets it, the driver clears it
    /* 0x18 */ volatile int PacketType;  // PACKET_...: the handler sets it, the driver reads it
    /* 0x1C */ volatile int Error;       // the handler sets it, the driver clears and reads it
    /* 0x20 */ volatile int SendDone;    // the driver clears it and waits until the handler sets it
};

// The link's state and its three buffers: what is sent, the last whole packet and the one that is arriving. Descriptive
// names, also that of the driver.
static tDeci2State gDeci2State __attribute__((aligned(64)));
static char gDeci2SendBuffer[0x10000] __attribute__((aligned(64)));
static char gDeci2PacketBuffer[0x10000] __attribute__((aligned(64)));
static char gDeci2ReceiveBuffer[0x10000] __attribute__((aligned(64)));
static CDeci2CopydataCommDriver* gpDeci2Driver;

// Descriptive name: Copies received data out, as much as fits.
int readData(void* buffer, int size);
int checkDataTask(); // descriptive name

// Descriptive name: the uncached address of the same memory.
template <class T> inline T* uncached(T* address)
{
    return reinterpret_cast<T*>(reinterpret_cast<unsigned int>(address) | 0x20000000);
}
#endif

INCLUDE_ASM("gamesock/deci2copydatacommdriver", open__24CDeci2CopydataCommDriver);
#ifdef SKIP_ASM
// Opens the link.
void CDeci2CopydataCommDriver::open()
{
    memset(&gDeci2State, 0, sizeof(gDeci2State));
    gDeci2State.SendNext = uncached(gDeci2SendBuffer);
    gDeci2State.Packet = uncached(gDeci2PacketBuffer);
    gDeci2State.PacketSize = 0;
    gDeci2State.Socket = ps2sdk__sceDeci2Open(DECI2PROTOCOL, &gDeci2State, CDeci2CopyDataDriver__DeciHandler);
    if (gDeci2State.Socket >= 0) {
        gpDeci2Driver = this;
        SYNCTASK_add(checkDataTask, 0, 0);
    }
}
#endif

INCLUDE_ASM("gamesock/deci2copydatacommdriver", send__24CDeci2CopydataCommDriverPCvi);
#ifdef SKIP_ASM
// Sends a data packet and waits for the answer.
bool CDeci2CopydataCommDriver::send(const void* data, int size)
{
    char* packet = uncached(gDeci2SendBuffer);
    gDeci2State.SendDone = 0;
    gDeci2State.SendNext = packet;
    gDeci2State.Error = 0;
    memcpy(packet + sizeof(tDeci2Header), data, size);
    int total = size + sizeof(tDeci2Header);
    gDeci2State.BytesToSend = total;
    fillHeader(reinterpret_cast<tDeci2Header*>(packet), static_cast<unsigned short>(gDeci2State.BytesToSend),
               DECI2PROTOCOL, NODE_EE, NODE_HOST, PACKET_DATA);
    if (sceDeci2ReqSend(gDeci2State.Socket, NODE_HOST) < 0) {
        return false;
    }
    while (!gDeci2State.SendDone) {
    }
    if (gDeci2State.Error) {
        return false;
    }
    gDeci2State.SendNext -= total;
    return waitForStatus();
}
#endif

INCLUDE_ASM("gamesock/deci2copydatacommdriver", sendStatus__24CDeci2CopydataCommDriveri);
#ifdef SKIP_ASM
// Sends a status packet.
void CDeci2CopydataCommDriver::sendStatus(int status)
{
    char* packet = uncached(gDeci2SendBuffer);
    gDeci2State.SendDone = 0;
    gDeci2State.Error = 0;
    gDeci2State.SendNext = packet;
    gDeci2State.BytesToSend = sizeof(tDeci2Header) + sizeof(int);
    fillHeader(reinterpret_cast<tDeci2Header*>(packet), static_cast<unsigned short>(gDeci2State.BytesToSend),
               DECI2PROTOCOL, NODE_EE, NODE_HOST, PACKET_STATUS);
    *reinterpret_cast<int*>(packet + sizeof(tDeci2Header)) = status;
    if (sceDeci2ReqSend(gDeci2State.Socket, NODE_HOST) < 0) {
        return;
    }
    while (!gDeci2State.SendDone) {
    }
    if (gDeci2State.Error) {
        return;
    }
    DIntr();
    gDeci2State.SendNext -= sizeof(tDeci2Header) + sizeof(int);
    EIntr();
}
#endif

INCLUDE_ASM("gamesock/deci2copydatacommdriver", waitForStatus__24CDeci2CopydataCommDriver);
#ifdef SKIP_ASM
// Waits for an answer, reading packets meanwhile.
bool CDeci2CopydataCommDriver::waitForStatus()
{
    Answered.push(false);
    Answers.push(false);
    while (!Answered.top()) {
        readPacket();
    }
    Answered.pop();
    bool answer = Answers.top();
    Answers.pop();
    return answer;
}
#endif

INCLUDE_ASM("gamesock/deci2copydatacommdriver", getTime__24CDeci2CopydataCommDriver);
#ifdef SKIP_ASM
int CDeci2CopydataCommDriver::getTime()
{
    return 0;
}
#endif

INCLUDE_ASM("gamesock/deci2copydatacommdriver", fillHeader__24CDeci2CopydataCommDriverP12tDeci2Headeriiiii);
#ifdef SKIP_ASM
void CDeci2CopydataCommDriver::fillHeader(tDeci2Header* header, int size, int protocol, int source, int dest, int type)
{
    header->Size = size;
    header->Reserved = 0;
    header->Protocol = protocol;
    header->Source = source;
    header->Dest = dest;
    header->Type = type;
}
#endif

INCLUDE_ASM("gamesock/deci2copydatacommdriver", receivePacket__24CDeci2CopydataCommDriverP12tDeci2Packet);
#ifdef SKIP_ASM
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
// Sony's Deci2 code calls this for every event of the link.
void CDeci2CopyDataDriver__DeciHandler(int event, int parameter, void* context)
{
    tDeci2State* state = static_cast<tDeci2State*>(context);
    int count;
    switch (event) {
    case SCE_DECI2_READ: // data has arrived
        if (state->BytesReceived + parameter > sizeof(gDeci2ReceiveBuffer)) {
            state->Error = LINKERROR_OVERFLOW;
            break;
        }
        count = sceDeci2ExRecv(state->Socket, gDeci2ReceiveBuffer + state->BytesReceived, parameter);
        if (count < 0) {
            state->Error = count;
            break;
        }
        state->BytesReceived += count;
        break;
    case SCE_DECI2_READDONE: { // the packet is complete
        tDeci2Header* header = reinterpret_cast<tDeci2Header*>(uncached(gDeci2ReceiveBuffer));
        int size = header->Size - sizeof(tDeci2Header);
        memcpy(state->Packet, uncached(gDeci2ReceiveBuffer + sizeof(tDeci2Header)), size);
        state->PacketSize = size;
        state->PacketType = header->Type;
        state->BytesReceived = 0;
        break;
    }
    case SCE_DECI2_WRITE: // ready to send
        count = sceDeci2ExSend(state->Socket, state->SendNext, state->BytesToSend);
        if (count < 0) {
            state->Error = count;
            break;
        }
        state->SendNext += count;
        state->BytesToSend -= count;
        break;
    case SCE_DECI2_WRITEDONE: // the send has ended
        if (state->BytesToSend) {
            state->Error = LINKERROR_NOTALLSENT;
        }
        state->SendDone = 1;
        break;
    case SCE_DECI2_CHSTATUS:
        break;
    case SCE_DECI2_ERROR:
    default:
        state->Error = parameter;
        break;
    }
}
#endif

INCLUDE_ASM("gamesock/deci2copydatacommdriver", isDataWaiting__Fv);
#ifdef SKIP_ASM
int isDataWaiting()
{
    return gDeci2State.PacketSize > 0;
}
#endif

INCLUDE_ASM("gamesock/deci2copydatacommdriver", readData__FPvi);
#ifdef SKIP_ASM
// Takes the packet that is waiting, if any, and hands it to the driver. Returns its size.
int readData(void* buffer, int size)
{
    if (gDeci2State.PacketSize <= 0) {
        return 0;
    }
    if (gDeci2State.Error) {
        return 0;
    }
    int count = gDeci2State.PacketSize;
    if (size < count) {
        count = size;
    }
    memcpy(buffer, gDeci2State.Packet, count);
    DIntr();
    gDeci2State.PacketSize = 0;
    EIntr();
    if (gDeci2State.PacketType == PACKET_DATA) {
        printf("Received a data packet (size = %d bytes)\n", count);
        gpDeci2Driver->sendStatus(gpDeci2Driver->handleData(static_cast<int*>(buffer), count));
    } else if (gDeci2State.PacketType == PACKET_STATUS) {
        printf("Received a status packet (value = %d)\n", *static_cast<int*>(buffer));
        gpDeci2Driver->handleStatus(static_cast<int*>(buffer), count);
    }
    return count;
}
#endif

INCLUDE_ASM("gamesock/deci2copydatacommdriver", checkDataTask__Fv);
#ifdef SKIP_ASM
int checkDataTask()
{
    return isDataWaiting() != 0;
}
#endif

INCLUDE_ASM("gamesock/deci2copydatacommdriver", getTimeout__24CDeci2CopydataCommDriver);
#ifdef SKIP_ASM
int CDeci2CopydataCommDriver::getTimeout()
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
