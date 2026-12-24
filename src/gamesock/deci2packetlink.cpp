#include "common.h"
#ifdef SKIP_ASM
#include "gamesock/deci2packetlink.h"
#endif

INCLUDE_ASM("gamesock/deci2packetlink", __16cDeci2PacketLinki);
#ifdef SKIP_ASM
cDeci2PacketLink::cDeci2PacketLink(int size)
{
    BufferSize = size + sizeof(tCommPacket);
    Driver.unknownSlot9(func_002B7B10, 0);
    gCommPacketBuffer = new char[BufferSize];
}
#endif

INCLUDE_ASM("gamesock/deci2packetlink", func_002B7B10__16cDeci2PacketLinkiPviT2);
#ifdef SKIP_ASM
int cDeci2PacketLink::func_002B7B10(int, void*, int, void*)
{
    return 1;
}
#endif

INCLUDE_ASM("gamesock/deci2packetlink", _$_16cDeci2PacketLink);
#ifdef SKIP_ASM
cDeci2PacketLink::~cDeci2PacketLink()
{
}
#endif

INCLUDE_ASM("gamesock/deci2packetlink", isOpen__16cDeci2PacketLink);
#ifdef SKIP_ASM
int cDeci2PacketLink::isOpen()
{
    return Open;
}
#endif

INCLUDE_ASM("gamesock/deci2packetlink", open__16cDeci2PacketLink);
#ifdef SKIP_ASM
// 98.5%, see doc/problematic_functions.md
int cDeci2PacketLink::open()
{
    Driver.unknownSlot11(func_002B7BE0, this, func_002B7BE8, this, func_002B7BF0, this);
    Driver.unknownSlot1();
    Open = 1;
    return 1;
}
#endif

INCLUDE_ASM("gamesock/deci2packetlink", func_002B7BE0__16cDeci2PacketLinkP11CCommDriveriPv);
#ifdef SKIP_ASM
int cDeci2PacketLink::func_002B7BE0(CCommDriver*, int, void*)
{
    return 1;
}
#endif

INCLUDE_ASM("gamesock/deci2packetlink", func_002B7BE8__16cDeci2PacketLinkP11CCommDriverPv);
#ifdef SKIP_ASM
int cDeci2PacketLink::func_002B7BE8(CCommDriver*, void*)
{
    return 0;
}
#endif

INCLUDE_ASM("gamesock/deci2packetlink", func_002B7BF0__16cDeci2PacketLinkP11CCommDriverPv);
#ifdef SKIP_ASM
int cDeci2PacketLink::func_002B7BF0(CCommDriver*, void*)
{
    return 1;
}
#endif

INCLUDE_ASM("gamesock/deci2packetlink", func_002B7BF8__Fv);
#ifdef SKIP_ASM
void func_002B7BF8()
{
}
#endif

INCLUDE_ASM("gamesock/deci2packetlink", func_002B7C00__16cDeci2PacketLink);
#ifdef SKIP_ASM
int cDeci2PacketLink::func_002B7C00()
{
    return 1;
}
#endif

INCLUDE_ASM("gamesock/deci2packetlink", func_002B7C08__16cDeci2PacketLink);
#ifdef SKIP_ASM
int cDeci2PacketLink::func_002B7C08()
{
    return Driver.unknownSlot6();
}
#endif

INCLUDE_ASM("gamesock/deci2packetlink", func_002B7C28__16cDeci2PacketLink);
#ifdef SKIP_ASM
int cDeci2PacketLink::func_002B7C28()
{
    return 0;
}
#endif

INCLUDE_ASM("gamesock/deci2packetlink", setHandler__16cDeci2PacketLinkPFP11tCommPacketPc_vi);
#ifdef SKIP_ASM
void cDeci2PacketLink::setHandler(tCommPacketHandler handler, int kind)
{
    if (kind < 2) {
        Handlers[kind] = handler;
    }
}
#endif

INCLUDE_ASM("gamesock/deci2packetlink", sendPacket__16cDeci2PacketLinkP11tCommPacketPCvi);
#ifdef SKIP_ASM
// 95.4%, see doc/problematic_functions.md
// Sends a packet, and waits for the answer if it needs one.
int cDeci2PacketLink::sendPacket(tCommPacket* packet, const void* data, int size)
{
    char* buffer = gCommPacketBuffer;
    packet->Checksum = computeChecksum(data, size);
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

INCLUDE_ASM("gamesock/deci2packetlink", receivePacket__16cDeci2PacketLinkP11tCommPacketPv);
#ifdef SKIP_ASM
// Takes the packet that is waiting, and answers whether its checksum is right if it needs an answer.
int cDeci2PacketLink::receivePacket(tCommPacket* packet, void* data)
{
    if (!Driver.receivePacket(reinterpret_cast<tDeci2Packet*>(gCommPacketBuffer))) {
        return 0;
    }
    memcpy(packet, gCommPacketBuffer, sizeof(tCommPacket));
    if (BufferSize - static_cast<int>(sizeof(tCommPacket)) < packet->Size) {
        return 0;
    }
    memcpy(data, gCommPacketBuffer + sizeof(tCommPacket), packet->Size);
    if (packet->NeedsAnswer) {
        if (computeChecksum(data, packet->Size) == packet->Checksum) {
            Driver.unknownSlot5(0);
        } else {
            Driver.unknownSlot5(1);
        }
    }
    return 1;
}
#endif

INCLUDE_ASM("gamesock/deci2packetlink", poll__16cDeci2PacketLink);
#ifdef SKIP_ASM
int cDeci2PacketLink::poll()
{
    int waiting = isDataWaiting();
    if (waiting) {
        handlePacket();
    }
    return waiting;
}
#endif

INCLUDE_ASM("gamesock/deci2packetlink", handlePacket__16cDeci2PacketLink);
#ifdef SKIP_ASM
// Takes a packet and calls the handler of its kind.
int cDeci2PacketLink::handlePacket()
{
    char* data = gCommPacketBuffer + sizeof(tCommPacket);
    receivePacket(reinterpret_cast<tCommPacket*>(gCommPacketBuffer), data);
    tCommPacket* packet = reinterpret_cast<tCommPacket*>(gCommPacketBuffer);
    if (packet->Kind < 2 && Handlers[packet->Kind]) {
        Handlers[packet->Kind](packet, data);
    }
    return 1;
}
#endif

// The unit's initialised data. It follows the functions: GCC names the static initialiser after the first global
// that a file defines, and retail's is named after a function.
char* gCommPacketBuffer = 0; // the packet being sent or received
