#include "common.h"
#include "render/bxps2tex.h"

INCLUDE_ASM("render/bxps2ds", setScissor__9cGSPacketiiii);

INCLUDE_ASM("render/bxps2ds", func_001C03B8);

INCLUDE_ASM("render/bxps2ds", setAlpha__9cGSPacketiUci);
#ifdef SKIP_ASM
void cGSPacket::setAlpha(int mode, unsigned char fix, int context)
{
    int reg;
    switch (context) {
    case 1:
        reg = 0x42;
        break;
    case 2:
        reg = 0x43;
        break;
    default:
        reg = 0x42;
        break;
    }
    switch (mode) {
    case 0:
        *Next++ = 0x2A;
        *Next++ = reg;
        break;
    case 3:
        *Next++ = 0x44;
        *Next++ = reg;
        break;
    case 4:
        *Next++ = 0x46;
        *Next++ = reg;
        break;
    case 8:
        *Next++ = 0x49;
        *Next++ = reg;
        break;
    case 5:
        *Next++ = 0x48;
        *Next++ = reg;
        break;
    case 6:
        *Next++ = 0x81;
        *Next++ = reg;
        break;
    case 7:
        *Next++ = 0x42;
        *Next++ = reg;
        break;
    case 2:
        *Next++ = 0x89;
        *Next++ = reg;
        break;
    case 1:
        *Next++ = 0x6A;
        *Next++ = reg;
        break;
    case 9:
        *Next++ = static_cast<unsigned long>(fix) << 32 | 0x64;
        *Next++ = reg;
        break;
    case 10:
        *Next++ = static_cast<unsigned long>(fix) << 32 | 0x68;
        *Next++ = reg;
        break;
    }
    NumEntries++;
}
#endif

INCLUDE_ASM("render/bxps2ds", setClamp__9cGSPacketii);

INCLUDE_ASM("render/bxps2ds", setZBuffer__9cGSPacketUiUiii);

INCLUDE_ASM("render/bxps2ds", setTest__9cGSPacketiiii);

INCLUDE_ASM("render/bxps2ds", closeList__9cGSPacketRPUli);
