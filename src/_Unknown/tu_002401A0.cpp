#include "common.h"
#include "bx/bxobjnode.h"
#include "bx/bxutil.h"
#include "render/dmautil.h"
#include "string.h"
#include "eeregs.h"
#ifdef SKIP_ASM
#include "util/menu.h" // retail has cErrorMenu's type name at the end of .rodata (0x3A4A18)
#endif

// SSX 3's InitSeed.
extern const unsigned int InitSeed[6] = { 0xF22D0E56, 0x883126E9, 0xC624DD2F, 0x0702C49C, 0x9E353F7D, 0x6FDF3B64 };

// VU1 microprogram entry points.
extern char D_130[];
extern char D_1E0[];

INCLUDE_ASM("_Unknown/tu_002401A0", init__7cRandom);
#ifdef SKIP_ASM
void cRandom::init()
{
    MEM_copy(Seed, InitSeed, sizeof(Seed));
}
#endif

INCLUDE_ASM("_Unknown/tu_002401A0", func_002401B0__7cRandomP14cBxReplayFrame);
#ifdef SKIP_ASM
void cRandom::func_002401B0(cBxReplayFrame* data)
{
    data->write(reinterpret_cast<const char*>(Seed), sizeof(Seed));
}
#endif

INCLUDE_ASM("_Unknown/tu_002401A0", func_002401C8__7cRandomP14cBxReplayFrame);
#ifdef SKIP_ASM
void cRandom::func_002401C8(cBxReplayFrame* data)
{
    data->read(reinterpret_cast<char*>(Seed), sizeof(Seed));
}
#endif

INCLUDE_ASM("_Unknown/tu_002401A0", random__7cRandom);
#ifdef SKIP_ASM
// Adds the state to itself shifted by one word (carrying from word to word), then increments the
// state as a 192-bit counter.
unsigned int cRandom::random()
{
    unsigned int ax;
    unsigned int c = 0;

    ax = Seed[5] + Seed[4] + c;
    c = (ax < Seed[5] || ax < Seed[4]) ? 1 : 0;
    Seed[4] = ax;
    ax = ax + Seed[3] + c;
    c = ax < Seed[3];
    Seed[3] = ax;
    ax = ax + Seed[2] + c;
    c = ax < Seed[2];
    Seed[2] = ax;
    ax = ax + Seed[1] + c;
    c = ax < Seed[1];
    Seed[1] = ax;
    ax = ax + Seed[0] + c;
    c = ax < Seed[0];
    Seed[0] = ax;

    if (++Seed[5] == 0 && ++Seed[4] == 0 && ++Seed[3] == 0 && ++Seed[2] == 0 && ++Seed[1] == 0) {
        ++Seed[0];
        ++ax;
    }
    return ax;
}
#endif

INCLUDE_ASM("_Unknown/tu_002401A0", seed__7cRandomUi);
#ifdef SKIP_ASM
void cRandom::seed(unsigned int seed)
{
    unsigned long ax = seed;

    ax += 0xF22D0E56;
    Seed[0] = ax;
    ax += 0x96041893;
    Seed[1] = ax;
    ax += 0x3DF3B646;
    Seed[2] = ax;
    ax += 0x40DDE76D;
    Seed[3] = ax;
    ax += 0x97327AE1;
    Seed[4] = ax;
    ax += 0xD1A9FBE7;
    Seed[5] = ax;
}
#endif

INCLUDE_ASM("_Unknown/tu_002401A0", func_00240370__Fv);
#ifdef SKIP_ASM
void func_00240370()
{
    while (*D2_CHCR & 0x100) {
    }
    *GIF_MODE = 0;
}
#endif
