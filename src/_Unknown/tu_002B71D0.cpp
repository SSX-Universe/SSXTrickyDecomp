#include "common.h"
#ifdef SKIP_ASM
#include "_Unknown/tu_002B6AE0.h"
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

// Descriptive name: what func_002B7550 reads. Only its size is known, from the length retail passes.
struct tDeci2Packet {
    /* 0x000 */ char Data[0x4D8];
};

// descriptive name
// The link's state, shared with DeciHandler, which Sony's Deci2 code calls while the driver runs. A member is volatile when
// both sides use it.
struct tDeci2State {
    /* 0x00 */ int Unknown00; // the socket
    /* 0x04 */ volatile int Unknown04; // bytes left to send: the driver sets it, the handler counts it down
    /* 0x08 */ int Unknown08; // bytes received so far (only the handler uses it)
    /* 0x0C */ char* Unknown0C; // what to send next
    /* 0x10 */ char* Unknown10; // where a whole packet is put
    /* 0x14 */ volatile int Unknown14; // size of the packet that is waiting, or 0: the handler sets it, the driver clears it
    /* 0x18 */ volatile int Unknown18; // its type, 0 = data, 1 = status: the handler sets it, the driver reads it
    /* 0x1C */ volatile int Unknown1C; // error: the handler sets it, the driver clears and reads it
    /* 0x20 */ volatile int Unknown20; // whether the send has ended: the driver clears it and waits until the handler sets it
};

class CDeci2CopydataCommDriver : public CCommDriver {
public:
    CDeci2CopydataCommDriver();
    virtual ~CDeci2CopydataCommDriver();
    virtual void unknownSlot1();
    virtual bool unknownSlot2(const void* data, int size);
    virtual void unknownSlot5(int value);
    virtual bool unknownSlot6();
    virtual int unknownSlot7();
    virtual int unknownSlot8();
    void func_002B7530(tDeci2Header* header, int size, int protocol, int source, int dest, int value);
    int func_002B7550(tDeci2Packet* packet);
    int func_002B7570();

    /* 0x1CC */ int Unknown1CC;
    /* 0x1D0 */ int Unknown1D0;
    /* 0x1D4 */ int Unknown1D4;
};

extern tDeci2State D_003D37C0;
extern char D_003D3800[0x10000]; // sent from here
extern char D_003E3800[0x10000]; // the last whole packet
extern char D_003F3800[0x10000]; // received into here
extern CDeci2CopydataCommDriver* D_00403800;

int func_002B7700();
int func_002B7718(void* buffer, int size);
int func_002B7848();

// Descriptive name: the uncached address of the same memory.
template <class T> inline T* uncached(T* address)
{
    return reinterpret_cast<T*>(reinterpret_cast<unsigned int>(address) | 0x20000000);
}
#endif

INCLUDE_ASM("_Unknown/tu_002B71D0", unknownSlot1__24CDeci2CopydataCommDriver);
#ifdef SKIP_ASM
// Opens the link.
void CDeci2CopydataCommDriver::unknownSlot1()
{
    memset(&D_003D37C0, 0, sizeof(D_003D37C0));
    D_003D37C0.Unknown0C = uncached(D_003D3800);
    D_003D37C0.Unknown10 = uncached(D_003E3800);
    D_003D37C0.Unknown14 = 0;
    D_003D37C0.Unknown00 = ps2sdk__sceDeci2Open(0xE001, &D_003D37C0, CDeci2CopyDataDriver__DeciHandler);
    if (D_003D37C0.Unknown00 >= 0) {
        D_00403800 = this;
        SYNCTASK_add(func_002B7848, 0, 0);
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_002B71D0", unknownSlot2__24CDeci2CopydataCommDriverPCvi);
#ifdef SKIP_ASM
// Sends a data packet and waits for the answer.
bool CDeci2CopydataCommDriver::unknownSlot2(const void* data, int size)
{
    char* packet = uncached(D_003D3800);
    D_003D37C0.Unknown20 = 0;
    D_003D37C0.Unknown0C = packet;
    D_003D37C0.Unknown1C = 0;
    memcpy(packet + sizeof(tDeci2Header), data, size);
    int total = size + sizeof(tDeci2Header);
    D_003D37C0.Unknown04 = total;
    func_002B7530(reinterpret_cast<tDeci2Header*>(packet), static_cast<unsigned short>(D_003D37C0.Unknown04), 0xE001, 'E', 'H', 0);
    if (sceDeci2ReqSend(D_003D37C0.Unknown00, 'H') < 0) {
        return false;
    }
    while (!D_003D37C0.Unknown20) {
    }
    if (D_003D37C0.Unknown1C) {
        return false;
    }
    D_003D37C0.Unknown0C -= total;
    return unknownSlot6();
}
#endif

INCLUDE_ASM("_Unknown/tu_002B71D0", unknownSlot5__24CDeci2CopydataCommDriveri);
#ifdef SKIP_ASM
// Sends a status packet.
void CDeci2CopydataCommDriver::unknownSlot5(int value)
{
    char* packet = uncached(D_003D3800);
    D_003D37C0.Unknown20 = 0;
    D_003D37C0.Unknown1C = 0;
    D_003D37C0.Unknown0C = packet;
    D_003D37C0.Unknown04 = sizeof(tDeci2Header) + sizeof(int);
    func_002B7530(reinterpret_cast<tDeci2Header*>(packet), static_cast<unsigned short>(D_003D37C0.Unknown04), 0xE001, 'E', 'H', 1);
    *reinterpret_cast<int*>(packet + sizeof(tDeci2Header)) = value;
    if (sceDeci2ReqSend(D_003D37C0.Unknown00, 'H') < 0) {
        return;
    }
    while (!D_003D37C0.Unknown20) {
    }
    if (D_003D37C0.Unknown1C) {
        return;
    }
    DIntr();
    D_003D37C0.Unknown0C -= sizeof(tDeci2Header) + sizeof(int);
    EIntr();
}
#endif

INCLUDE_ASM("_Unknown/tu_002B71D0", unknownSlot6__24CDeci2CopydataCommDriver);
#ifdef SKIP_ASM
// Waits for an answer, reading packets meanwhile.
bool CDeci2CopydataCommDriver::unknownSlot6()
{
    Unknown00.push(false);
    Unknown0C.push(false);
    while (!Unknown00.top()) {
        func_002B7570();
    }
    Unknown00.func_002B7118();
    bool answer = Unknown0C.top();
    Unknown0C.func_002B7118();
    return answer;
}
#endif

INCLUDE_ASM("_Unknown/tu_002B71D0", unknownSlot7__24CDeci2CopydataCommDriver);
#ifdef SKIP_ASM
int CDeci2CopydataCommDriver::unknownSlot7()
{
    return 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_002B71D0", func_002B7530__24CDeci2CopydataCommDriverP12tDeci2Headeriiiii);
#ifdef SKIP_ASM
void CDeci2CopydataCommDriver::func_002B7530(tDeci2Header* header, int size, int protocol, int source, int dest, int value)
{
    header->Size = size;
    header->Unknown02 = 0;
    header->Protocol = protocol;
    header->Source = source;
    header->Dest = dest;
    header->Unknown08 = value;
}
#endif

INCLUDE_ASM("_Unknown/tu_002B71D0", func_002B7550__24CDeci2CopydataCommDriverP12tDeci2Packet);
#ifdef SKIP_ASM
// See doc/problematic_functions.md: retail also reserves room for a packet on the stack.
// Reads one packet of a fixed size into the caller's buffer. Nothing in retail calls it.
int CDeci2CopydataCommDriver::func_002B7550(tDeci2Packet* packet)
{
    return func_002B7718(packet, sizeof(tDeci2Packet));
}
#endif

INCLUDE_ASM("_Unknown/tu_002B71D0", func_002B7570__24CDeci2CopydataCommDriver);
#ifdef SKIP_ASM
// Reads one packet.
int CDeci2CopydataCommDriver::func_002B7570()
{
    char buffer[0x2800];
    return func_002B7718(buffer, sizeof(buffer));
}
#endif

INCLUDE_ASM("_Unknown/tu_002B71D0", CDeci2CopyDataDriver__DeciHandler);
#ifdef SKIP_ASM
// 90.3%, see doc/problematic_functions.md
// Sony's Deci2 code calls this for every event of the link.
void CDeci2CopyDataDriver__DeciHandler(int event, int parameter, void* context)
{
    tDeci2State* state = static_cast<tDeci2State*>(context);
    int count;
    switch (event) {
    case 1: // data has arrived
        if (state->Unknown08 + parameter > sizeof(D_003F3800)) {
            state->Unknown1C = -100;
            break;
        }
        count = sceDeci2ExRecv(state->Unknown00, D_003F3800 + state->Unknown08, parameter);
        if (count < 0) {
            state->Unknown1C = count;
            break;
        }
        state->Unknown08 += count;
        break;
    case 2: { // the packet is complete
        tDeci2Header* header = reinterpret_cast<tDeci2Header*>(uncached(D_003F3800));
        int size = header->Size - sizeof(tDeci2Header);
        memcpy(state->Unknown10, uncached(D_003F3800 + sizeof(tDeci2Header)), size);
        state->Unknown14 = size;
        state->Unknown18 = header->Unknown08;
        state->Unknown08 = 0;
        break;
    }
    case 3: // ready to send
        count = sceDeci2ExSend(state->Unknown00, state->Unknown0C, state->Unknown04);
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

INCLUDE_ASM("_Unknown/tu_002B71D0", func_002B7700__Fv);
#ifdef SKIP_ASM
int func_002B7700()
{
    return D_003D37C0.Unknown14 > 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_002B71D0", func_002B7718__FPvi);
#ifdef SKIP_ASM
// Takes the packet that is waiting, if any, and hands it to the driver. Returns its size.
int func_002B7718(void* buffer, int size)
{
    if (D_003D37C0.Unknown14 <= 0) {
        return 0;
    }
    if (D_003D37C0.Unknown1C) {
        return 0;
    }
    int count = D_003D37C0.Unknown14;
    if (size < count) {
        count = size;
    }
    memcpy(buffer, D_003D37C0.Unknown10, count);
    DIntr();
    D_003D37C0.Unknown14 = 0;
    EIntr();
    if (D_003D37C0.Unknown18 == 0) {
        printf("Received a data packet (size = %d bytes)\n", count);
        D_00403800->unknownSlot5(D_00403800->unknownSlot3(static_cast<int*>(buffer), count));
    } else if (D_003D37C0.Unknown18 == 1) {
        printf("Received a status packet (value = %d)\n", *static_cast<int*>(buffer));
        D_00403800->unknownSlot4(static_cast<int*>(buffer), count);
    }
    return count;
}
#endif

INCLUDE_ASM("_Unknown/tu_002B71D0", func_002B7848__Fv);
#ifdef SKIP_ASM
int func_002B7848()
{
    return func_002B7700() != 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_002B71D0", unknownSlot8__24CDeci2CopydataCommDriver);
#ifdef SKIP_ASM
int CDeci2CopydataCommDriver::unknownSlot8()
{
    return 10000;
}
#endif

INCLUDE_ASM("_Unknown/tu_002B71D0", _$_24CDeci2CopydataCommDriver);
#ifdef SKIP_ASM
CDeci2CopydataCommDriver::~CDeci2CopydataCommDriver()
{
}
#endif

INCLUDE_ASM("_Unknown/tu_002B71D0", __24CDeci2CopydataCommDriver);
#ifdef SKIP_ASM
CDeci2CopydataCommDriver::CDeci2CopydataCommDriver()
    : Unknown1CC(0),
      Unknown1D0(0),
      Unknown1D4(0)
{
}
#endif

INCLUDE_ASM("_Unknown/tu_002B71D0", __tf24CDeci2CopydataCommDriver);

INCLUDE_ASM("_Unknown/tu_002B71D0", func_002B79A0);
