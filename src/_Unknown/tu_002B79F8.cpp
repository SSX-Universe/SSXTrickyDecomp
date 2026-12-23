#include "common.h"
#ifdef SKIP_ASM
#include "_Unknown/tu_002B79F8.h"
#endif

INCLUDE_ASM("_Unknown/tu_002B79F8", func_002B79F8);

INCLUDE_ASM("_Unknown/tu_002B79F8", __14cUnknown2B7A08i);
#ifdef SKIP_ASM
cUnknown2B7A08::cUnknown2B7A08(int size)
{
    BufferSize = size + sizeof(tCommPacket);
    Driver.unknownSlot9(func_002B7B10, 0);
    D_00348670 = new char[BufferSize];
}
#endif

INCLUDE_ASM("_Unknown/tu_002B79F8", func_002B7B10__14cUnknown2B7A08iPviT2);
#ifdef SKIP_ASM
int cUnknown2B7A08::func_002B7B10(int, void*, int, void*)
{
    return 1;
}
#endif

INCLUDE_ASM("_Unknown/tu_002B79F8", _$_14cUnknown2B7A08);
#ifdef SKIP_ASM
cUnknown2B7A08::~cUnknown2B7A08()
{
}
#endif

INCLUDE_ASM("_Unknown/tu_002B79F8", func_002B7B70__14cUnknown2B7A08);
#ifdef SKIP_ASM
int cUnknown2B7A08::func_002B7B70()
{
    return Open;
}
#endif

INCLUDE_ASM("_Unknown/tu_002B79F8", func_002B7B78__14cUnknown2B7A08);
#ifdef SKIP_ASM
// 98.5%, see doc/problematic_functions.md
int cUnknown2B7A08::func_002B7B78()
{
    Driver.unknownSlot11(func_002B7BE0, this, func_002B7BE8, this, func_002B7BF0, this);
    Driver.unknownSlot1();
    Open = 1;
    return 1;
}
#endif

INCLUDE_ASM("_Unknown/tu_002B79F8", func_002B7BE0__14cUnknown2B7A08P11CCommDriveriPv);
#ifdef SKIP_ASM
int cUnknown2B7A08::func_002B7BE0(CCommDriver*, int, void*)
{
    return 1;
}
#endif

INCLUDE_ASM("_Unknown/tu_002B79F8", func_002B7BE8__14cUnknown2B7A08P11CCommDriverPv);
#ifdef SKIP_ASM
int cUnknown2B7A08::func_002B7BE8(CCommDriver*, void*)
{
    return 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_002B79F8", func_002B7BF0__14cUnknown2B7A08P11CCommDriverPv);
#ifdef SKIP_ASM
int cUnknown2B7A08::func_002B7BF0(CCommDriver*, void*)
{
    return 1;
}
#endif

INCLUDE_ASM("_Unknown/tu_002B79F8", func_002B7BF8__Fv);
#ifdef SKIP_ASM
void func_002B7BF8()
{
}
#endif

INCLUDE_ASM("_Unknown/tu_002B79F8", func_002B7C00__14cUnknown2B7A08);
#ifdef SKIP_ASM
int cUnknown2B7A08::func_002B7C00()
{
    return 1;
}
#endif

INCLUDE_ASM("_Unknown/tu_002B79F8", func_002B7C08__14cUnknown2B7A08);
#ifdef SKIP_ASM
int cUnknown2B7A08::func_002B7C08()
{
    return Driver.unknownSlot6();
}
#endif

INCLUDE_ASM("_Unknown/tu_002B79F8", func_002B7C28__14cUnknown2B7A08);
#ifdef SKIP_ASM
int cUnknown2B7A08::func_002B7C28()
{
    return 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_002B79F8", func_002B7C30__14cUnknown2B7A08PFP11tCommPacketPc_vi);
#ifdef SKIP_ASM
void cUnknown2B7A08::func_002B7C30(tCommPacketHandler handler, int kind)
{
    if (kind < 2) {
        Handlers[kind] = handler;
    }
}
#endif

INCLUDE_ASM("_Unknown/tu_002B79F8", func_002B7C50__14cUnknown2B7A08P11tCommPacketPCvi);
#ifdef SKIP_ASM
// 95.4%, see doc/problematic_functions.md
// Sends a packet, and waits for the answer if it needs one.
int cUnknown2B7A08::func_002B7C50(tCommPacket* packet, const void* data, int size)
{
    char* buffer = D_00348670;
    packet->Checksum = func_002B7180(data, size);
    packet->Size = size;
    memcpy(buffer, packet, sizeof(tCommPacket));
    memcpy(buffer + sizeof(tCommPacket), data, size);
    Driver.unknownSlot2(buffer, size + sizeof(tCommPacket));
    int answer;
    if (packet->NeedsAnswer) {
        answer = Driver.unknownSlot6();
    } else {
        answer = 1;
    }
    return answer != 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_002B79F8", func_002B7D30__14cUnknown2B7A08P11tCommPacketPv);
#ifdef SKIP_ASM
// Takes the packet that is waiting, and answers whether its checksum is right if it needs an answer.
int cUnknown2B7A08::func_002B7D30(tCommPacket* packet, void* data)
{
    if (!Driver.func_002B7550(reinterpret_cast<tDeci2Packet*>(D_00348670))) {
        return 0;
    }
    memcpy(packet, D_00348670, sizeof(tCommPacket));
    if (BufferSize - static_cast<int>(sizeof(tCommPacket)) < packet->Size) {
        return 0;
    }
    memcpy(data, D_00348670 + sizeof(tCommPacket), packet->Size);
    if (packet->NeedsAnswer) {
        if (func_002B7180(data, packet->Size) == packet->Checksum) {
            Driver.unknownSlot5(0);
        } else {
            Driver.unknownSlot5(1);
        }
    }
    return 1;
}
#endif

INCLUDE_ASM("_Unknown/tu_002B79F8", func_002B7E30__14cUnknown2B7A08);
#ifdef SKIP_ASM
int cUnknown2B7A08::func_002B7E30()
{
    int waiting = func_002B7700();
    if (waiting) {
        func_002B7E78();
    }
    return waiting;
}
#endif

INCLUDE_ASM("_Unknown/tu_002B79F8", func_002B7E78__14cUnknown2B7A08);
#ifdef SKIP_ASM
// Takes a packet and calls the handler of its kind.
int cUnknown2B7A08::func_002B7E78()
{
    char* data = D_00348670 + sizeof(tCommPacket);
    func_002B7D30(reinterpret_cast<tCommPacket*>(D_00348670), data);
    tCommPacket* packet = reinterpret_cast<tCommPacket*>(D_00348670);
    if (packet->Kind < 2 && Handlers[packet->Kind]) {
        Handlers[packet->Kind](packet, data);
    }
    return 1;
}
#endif

INCLUDE_ASM("_Unknown/tu_002B79F8", __7CString);
#ifdef SKIP_ASM
CString::CString()
{
    Data = 0;
    Size = 0;
    Capacity = 0;
}
#endif

INCLUDE_ASM("_Unknown/tu_002B79F8", __7CStringc);
#ifdef SKIP_ASM
CString::CString(char value)
{
    Data = 0;
    Size = 0;
    Capacity = 0;
    func_002B8950(1);
    Data[0] = value;
}
#endif

// The unit's initialised data. It follows the functions: GCC names the static initialiser after the first global
// that a file defines, and retail's is named after a function.
char* D_00348670 = 0; // the packet being sent or received
