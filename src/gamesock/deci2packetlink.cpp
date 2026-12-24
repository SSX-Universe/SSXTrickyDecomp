#include "common.h"
#ifdef SKIP_ASM
#include "gamesock/deci2packetlink.h"
#endif

INCLUDE_ASM("gamesock/deci2packetlink", __16cDeci2PacketLinki);
#ifdef SKIP_ASM
cDeci2PacketLink::cDeci2PacketLink(int size)
{
    BufferSize = size + sizeof(tCommPacket);
    Driver.setHandler(acceptData, 0);
    gCommPacketBuffer = new char[BufferSize];
}
#endif

INCLUDE_ASM("gamesock/deci2packetlink", acceptData__16cDeci2PacketLinkiPviT2);
#ifdef SKIP_ASM
int cDeci2PacketLink::acceptData(int, void*, int, void*)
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
int cDeci2PacketLink::open()
{
    Driver.setCallbacks(onStart, this, onStep, this, onEnd, this);
    Driver.open();
    Open = 1;
    return 1;
}
#endif

INCLUDE_ASM("gamesock/deci2packetlink", onStart__16cDeci2PacketLinkP11CCommDriveriPv);
#ifdef SKIP_ASM
int cDeci2PacketLink::onStart(CCommDriver*, int, void*)
{
    return 1;
}
#endif

INCLUDE_ASM("gamesock/deci2packetlink", onStep__16cDeci2PacketLinkP11CCommDriverPv);
#ifdef SKIP_ASM
int cDeci2PacketLink::onStep(CCommDriver*, void*)
{
    return 0;
}
#endif

INCLUDE_ASM("gamesock/deci2packetlink", onEnd__16cDeci2PacketLinkP11CCommDriverPv);
#ifdef SKIP_ASM
int cDeci2PacketLink::onEnd(CCommDriver*, void*)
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

INCLUDE_ASM("gamesock/deci2packetlink", waitForStatus__16cDeci2PacketLink);
#ifdef SKIP_ASM
int cDeci2PacketLink::waitForStatus()
{
    return Driver.waitForStatus();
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
    if (kind < NUMPACKETKINDS) {
        Handlers[kind] = handler;
    }
}
#endif

INCLUDE_ASM("gamesock/deci2packetlink", sendPacket__16cDeci2PacketLinkP11tCommPacketPCvi);
#ifdef SKIP_ASM
// Sends a packet, and waits for the answer if it needs one.
int cDeci2PacketLink::sendPacket(tCommPacket* packet, const void* data, int size)
{
    char* buffer = gCommPacketBuffer;
    packet->Checksum = computeChecksum(data, size);
    packet->Size = size;
    memcpy(buffer, packet, sizeof(tCommPacket));
    memcpy(buffer + sizeof(tCommPacket), data, size);
    Driver.send(buffer, size + sizeof(tCommPacket));
    int answer;
    if (packet->NeedsAnswer) {
        answer = Driver.waitForStatus();
    } else {
        answer = 1;
    }
    return answer != 0;
}
#endif

INCLUDE_ASM("gamesock/deci2packetlink", receivePacket__16cDeci2PacketLinkP11tCommPacketPv);
#ifdef SKIP_ASM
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
            Driver.sendStatus(0);
        } else {
            Driver.sendStatus(1);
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
int cDeci2PacketLink::handlePacket()
{
    char* data = gCommPacketBuffer + sizeof(tCommPacket);
    receivePacket(reinterpret_cast<tCommPacket*>(gCommPacketBuffer), data);
    tCommPacket* packet = reinterpret_cast<tCommPacket*>(gCommPacketBuffer);
    if (packet->Kind < NUMPACKETKINDS && Handlers[packet->Kind]) {
        Handlers[packet->Kind](packet, data);
    }
    return 1;
}
#endif

// The unit's initialised data. It follows the functions: GCC names the static initialiser after the first global
// that a file defines, and retail's is named after a function.
char* gCommPacketBuffer = 0; // the packet being sent or received
