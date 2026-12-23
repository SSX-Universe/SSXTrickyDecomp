#include "common.h"
#ifdef SKIP_ASM
#include "_Unknown/tu_002B6AE0.h"

extern const unsigned short D_00348470[256];
#endif

INCLUDE_ASM("_Unknown/tu_002B7118", func_002B7118__14cUnknown2B70C0);
#ifdef SKIP_ASM
void cUnknown2B70C0::func_002B7118()
{
    func_002B70C0(Count - 1);
}
#endif

INCLUDE_ASM("_Unknown/tu_002B7118", _$_14cUnknown2B70C0);
#ifdef SKIP_ASM
cUnknown2B70C0::~cUnknown2B70C0()
{
    func_002B7178();
}
#endif

INCLUDE_ASM("_Unknown/tu_002B7118", func_002B7178__14cUnknown2B70C0);
#ifdef SKIP_ASM
void cUnknown2B70C0::func_002B7178()
{
    func_002B70C0(0);
}
#endif

INCLUDE_ASM("_Unknown/tu_002B7118", func_002B7180__FPCvi);
#ifdef SKIP_ASM
// The checksum of a packet (a 16-bit CRC by table).
unsigned int func_002B7180(const void* data, int size)
{
    const unsigned char* next = static_cast<const unsigned char*>(data);
    const unsigned char* end = next + size;
    unsigned int crc = 0xFBEA;
    while (next < end) {
        crc = D_00348470[(*next++ ^ crc) & 0xFF] ^ (crc >> 8);
    }
    return crc;
}
#endif
