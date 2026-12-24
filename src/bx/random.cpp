#include "common.h"
#include "bx/bxobjnode.h"
#include "bx/bxutil.h"
#include "render/dmautil.h"
#include "string.h"
#include "eeregs.h"
#ifdef SKIP_ASM
#include "util/menu.h" // retail has cErrorMenu's type name at the end of .rodata (0x3A4A18)
#endif

// What the state starts with (SSX 3's name).
extern const unsigned int InitSeed[6] = { 0xF22D0E56, 0x883126E9, 0xC624DD2F, 0x0702C49C, 0x9E353F7D, 0x6FDF3B64 };

// VU1 microprogram entry points.
extern char D_130[];
extern char D_1E0[];

INCLUDE_ASM("bx/random", init__7cRandom);
#ifdef SKIP_ASM
void cRandom::init()
{
    MEM_copy(Seed, InitSeed, sizeof(Seed));
}
#endif

INCLUDE_ASM("bx/random", writeToReplayFrame__7cRandomP14cBxReplayFrame);
#ifdef SKIP_ASM
void cRandom::writeToReplayFrame(cBxReplayFrame* data)
{
    data->write(reinterpret_cast<const char*>(Seed), sizeof(Seed));
}
#endif

INCLUDE_ASM("bx/random", readFromReplayFrame__7cRandomP14cBxReplayFrame);
#ifdef SKIP_ASM
void cRandom::readFromReplayFrame(cBxReplayFrame* data)
{
    data->read(reinterpret_cast<char*>(Seed), sizeof(Seed));
}
#endif

INCLUDE_ASM("bx/random", random__7cRandom);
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

INCLUDE_ASM("bx/random", seed__7cRandomUi);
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

INCLUDE_ASM("bx/random", waitGifDma__Fv);
#ifdef SKIP_ASM
void waitGifDma()
{
    while (*D2_CHCR & DMA_BUSY) {
    }
    *GIF_MODE = 0;
}
#endif
